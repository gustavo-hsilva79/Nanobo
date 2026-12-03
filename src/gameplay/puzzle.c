// puzzles do orgao (contrato do 3.0, 29/11): a sala de coloracao, as celulas
// escondidas, a hifa, o plasmidio, o ciclo sincronizado e a interceptacao.
// regra pura, sem Allegro; o desenho mora em render/world.c e ui/hud.c
#include "puzzle.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "gameplay.h"
#include "level.h"

// cargas do Ataque T na sala das celulas escondidas (#F7a)
#define HIDDEN_CHARGES 3

// a celula saudavel atingida pelo Ataque T custa como o tiro em celula
#define HIDDEN_HEALTHY_COST 15.0f

// depois da ultima carga, o ultimo tiro pode cair; passado esse tempo a sala
// recomeca mesmo com projetil no ar (fix round 1)
#define HIDDEN_SETTLE_TIME 2.5f

// a ponte de plasmidio passa a resistencia neste tempo; a vizinha que a
// recebe pede essas doses a mais do antibiotico certo (03/12)
// 15 s: da tempo de ver o pilus, trocar para o Bisturi e mirar (03/12)
#define PLASMID_TIME 15.0f
#define PLASMID_EXTRA_DOSES 2

// ciclo sincronizado das hemacias: 8 s, com o termometro avisando nos ultimos 2
#define CYCLE_PERIOD 8.0f
#define CYCLE_WARNING 2.0f

// a hifa do puzzle cresce 1 segmento a cada 2 s, rumo ao vaso
#define HYPHA_PUZZLE_TIME 2.0f

// o tripomastigota corre para a celula do musculo
#define INTERCEPT_SPEED 55.0f

// o ninho formado e nenhum tripomastigota livre: um ninho rompe depois disso
#define INTERCEPT_NEST_RESET_TIME 3.0f

// a distancia do estouro ate a celula: fora do alcance do encosto, para o
// tripomastigota livre ter a volta inteira e o jogador poder interceptar (02/12)
#define INTERCEPT_ESCAPE 96.0f

// vitais que o paciente perde quando um ninho rompe sem tratamento
#define INTERCEPT_BURST_VITALS 10.0f

// a ponta do pilus e fina: o Bisturi precisa passar perto da linha
#define PILUS_CUT_RADIUS 8.0f

// alcool a mais que isso descolore a Gram+ e o resultado sai errado
#define STATION_HOLD_MIN 0.5f
#define STATION_HOLD_MAX 1.5f

static int active_room = -1;
static PuzzleKind active_kind = PUZZLE_NONE;
static bool solved = false;

// foto dos agentes ao entrar na sala: o recomeco do puzzle devolve a sala como
// ela nasceu, sem recolocar e sem contar ameaca duas vezes
static Agent snapshot[MAX_AGENTS];
static int snapshot_count = 0;
static int snapshot_initial = 0;

// estacao de coloracao (gram e zn)
static bool station_open_flag = false;
static int station_step_value = 0;
static bool station_holding = false;
static float station_hold_time = 0.0f;
static bool station_overdone_value = false;

// antibiograma da sala de Gram (03/12): as amostras colhidas, a ordem dos
// reagentes na tela (posicao -> reagente) e a placa de agar da vez
static int sample_agent[ANTIBIOGRAM_SAMPLES];
static bool sample_negative[ANTIBIOGRAM_SAMPLES];
static const char* sample_name[ANTIBIOGRAM_SAMPLES];
static int sample_count = 0;
static bool sample_restartable = false;
static int station_order[4] = { 0, 1, 2, 3 };
static bool plate_stage = false;
static int plate_index = 0;
static int plate_discs[ANTIBIOGRAM_DISCS];

// celulas escondidas
static int hidden_charges = 0;
static bool hidden_invalid = false;
static float hidden_spent_timer = 0.0f;

// o ninho do interceptar sem tripomastigota livre: tempo ate um ninho romper
static float intercept_nest_timer = 0.0f;

// idade de cada ninho (indice do agente): o mais antigo e o que rompe
static float intercept_nest_age[MAX_AGENTS];

// quem escapou do ninho que rompeu nao se aninha de novo por este tempo:
// sem isso ele reencostava logo e o estouro custava vitais em sequencia
#define INTERCEPT_ESCAPE_GRACE 2.0f
static float intercept_escape_timer[MAX_AGENTS];

// ponte de plasmidio
static int plasmid_donor = -1;
static int plasmid_neighbour[3];
static int plasmid_neighbours = 0;
static float plasmid_timer = 0.0f;
static bool plasmid_cut = false;
static bool plasmid_transferred = false;

// ciclo sincronizado
static float cycle_timer = 0.0f;
static bool cycle_invalid = false;

static int count_infected_cells(void)
{
    int i;
    int n = 0;

    for (i = 0; i < agents_total(); i++)
    {
        if (agents[i].active && agents[i].species == SPECIES_CELL && cell_virus(i) != -1)
        {
            n = n + 1;
        }
    }

    return n;
}

static bool lyse_in_flight(void)
{
    int i;

    for (i = 0; i < MAX_PROJECTILES; i++)
    {
        if (projectiles[i].active && projectiles[i].laser == LASER_LYSE)
        {
            return true;
        }
    }

    return false;
}

// ameacas vivas da sala, sem celula, aliado e dormente, como a trava do level
static int threats_alive(void)
{
    int i;
    int n = 0;

    for (i = 0; i < agents_total(); i++)
    {
        if (agents[i].active && agents[i].species != SPECIES_CELL && !agents[i].ally
            && agents[i].stage != STAGE_DORMANT)
        {
            n = n + 1;
        }
    }

    return n;
}

static void station_reset(void)
{
    int i;

    station_open_flag = false;
    station_step_value = 0;
    station_holding = false;
    station_hold_time = 0.0f;
    station_overdone_value = false;

    sample_count = 0;
    sample_restartable = false;
    plate_stage = false;
    plate_index = 0;

    for (i = 0; i < ANTIBIOGRAM_SAMPLES; i++)
    {
        sample_agent[i] = -1;
        sample_negative[i] = false;
        sample_name[i] = NULL;
    }

    for (i = 0; i < 4; i++)
    {
        station_order[i] = i;
    }

    for (i = 0; i < ANTIBIOGRAM_DISCS; i++)
    {
        plate_discs[i] = -1;
    }
}

static void plasmid_reset(void)
{
    int i;

    plasmid_donor = -1;
    plasmid_neighbours = 0;
    plasmid_timer = 0.0f;
    plasmid_cut = false;
    plasmid_transferred = false;

    for (i = 0; i < 3; i++)
    {
        plasmid_neighbour[i] = -1;
    }
}

void puzzle_reset(void)
{
    active_room = -1;
    active_kind = PUZZLE_NONE;
    solved = false;
    snapshot_count = 0;
    snapshot_initial = 0;
    hidden_charges = 0;
    hidden_invalid = false;
    hidden_spent_timer = 0.0f;
    intercept_nest_timer = 0.0f;

    {
        int i;

        for (i = 0; i < MAX_AGENTS; i++)
        {
            intercept_nest_age[i] = 0.0f;
            intercept_escape_timer[i] = 0.0f;
        }
    }

    cycle_timer = 0.0f;
    cycle_invalid = false;
    station_reset();
    plasmid_reset();
}

// termina o puzzle e abre a passagem; a mensagem entra antes da do level para
// o jogador ler a licao primeiro
static void solve_room(const char* message)
{
    if (solved)
    {
        return;
    }

    solved = true;
    station_open_flag = false;

    if (message != NULL)
    {
        show_feedback(message);
    }

    gameplay_sfx(SFX_EVENT_STAMP);
    level_set_puzzle_solved(active_room);
}

// devolve a sala ao estado em que o puzzle comecou: as cargas boas da hifa, as
// celulas escondidas de novo, o ciclo zerado
static void restart_room(const char* message, float vitals_cost)
{
    PuzzleKind kind = active_kind;
    int room = active_room;
    int i;

    if (vitals_cost > 0.0f)
    {
        patient_vitals = fmaxf(patient_vitals - vitals_cost, 0.0f);
    }

    if (snapshot_count > 0)
    {
        room_agents_restore(snapshot, snapshot_count, snapshot_initial);
    }

    for (i = 0; i < MAX_PROJECTILES; i++)
    {
        projectiles[i].active = false;
    }

    for (i = 0; i < MAX_ENEMY_SHOTS; i++)
    {
        enemy_shots[i].active = false;
    }

    for (i = 0; i < MAX_HAZARDS; i++)
    {
        hazards[i].active = false;
    }

    // leitura, abate e pontuacao da tentativa que falhou voltam ao comeco
    puzzle_counters_restore();
    puzzle_start(room, kind);

    if (message != NULL)
    {
        show_feedback(message);
    }
}

// ---------------------------------------------------------------
// estacao de coloracao (PUZZLE_GRAM e PUZZLE_ZN)
// ---------------------------------------------------------------

bool station_available(void)
{
    return !solved && (active_kind == PUZZLE_GRAM || active_kind == PUZZLE_ZN);
}

// centro do tile 'S' da sala atual: a porta de entrada da estacao para o E
bool station_tile_center(float* x, float* y)
{
    const RoomDef* room;
    int index = level_current_room();
    int row;
    int col;

    if (index < 0)
    {
        return false;
    }

    room = level_room(index);

    if (room == NULL)
    {
        return false;
    }

    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            float cx = level_room_origin_x(index) + (float)(col * TILE) + (float)TILE / 2.0f;
            float cy = level_room_origin_y(index) + (float)(row * TILE) + (float)TILE / 2.0f;

            if (room->grid[row][col] == 'S' && level_tile_at(cx, cy) == TILE_STATION)
            {
                *x = cx;
                *y = cy;
                return true;
            }
        }
    }

    return false;
}

// a estacao aceita E no tile dela e no tile logo a frente do Nanobo (fix 1 da
// revisao do mapa 1): o centro do jogador decide o tile, como no resto do nivel
bool station_player_near(void)
{
    float x;
    float y;
    int index = level_current_room();
    int prow;
    int pcol;
    int frow;
    int fcol;
    int srow;
    int scol;

    if (index < 0 || !station_tile_center(&x, &y))
    {
        return false;
    }

    prow = (int)floorf((player.y - level_room_origin_y(index)) / (float)TILE);
    pcol = (int)floorf((player.x - level_room_origin_x(index)) / (float)TILE);
    frow = prow;
    fcol = pcol;

    if (player.facing == PLAYER_FACING_UP)
    {
        frow--;
    }
    else if (player.facing == PLAYER_FACING_DOWN)
    {
        frow++;
    }
    else if (player.facing == PLAYER_FACING_LEFT)
    {
        fcol--;
    }
    else
    {
        fcol++;
    }

    srow = (int)floorf((y - level_room_origin_y(index)) / (float)TILE);
    scol = (int)floorf((x - level_room_origin_x(index)) / (float)TILE);

    if ((prow == srow && pcol == scol) || (frow == srow && fcol == scol))
    {
        return true;
    }

    // ate 1,5 tile do centro do S, olhando para qualquer lado (03/12)
    return (x - player.x) * (x - player.x) + (y - player.y) * (y - player.y)
        <= INTERACT_REACH * INTERACT_REACH;
}

// ---------------------------------------------------------------
// antibiograma da sala de Gram (03/12): colher, corar e ler a placa
// ---------------------------------------------------------------

// as bacterias que o Gram cora: a amostra e uma delas lida ate a camada 2
static bool gram_sample_species(Species species)
{
    return species == SPECIES_GRAM_POSITIVE || species == SPECIES_GRAM_NEGATIVE
        || species == SPECIES_CDIFF;
}

static bool is_sample(int index)
{
    int i;

    for (i = 0; i < sample_count; i++)
    {
        if (sample_agent[i] == index)
        {
            return true;
        }
    }

    return false;
}

// bacterias da sala que ainda podem virar amostra
static int sample_candidates(void)
{
    int i;
    int n = 0;

    for (i = 0; i < agents_total(); i++)
    {
        if (agents[i].active && gram_sample_species(agents[i].species) && !is_sample(i))
        {
            n = n + 1;
        }
    }

    return n;
}

// leitura completa vira amostra; a amostra colhida fica mesmo se a bacteria cair
static void collect_samples(void)
{
    int i;

    if (active_kind != PUZZLE_GRAM || solved || sample_count >= ANTIBIOGRAM_SAMPLES)
    {
        return;
    }

    for (i = 0; i < agents_total() && sample_count < ANTIBIOGRAM_SAMPLES; i++)
    {
        if (!agents[i].active || !gram_sample_species(agents[i].species)
            || agents[i].layers < MAX_LAYERS || is_sample(i))
        {
            continue;
        }

        sample_agent[sample_count] = i;
        sample_negative[sample_count] = agents[i].species == SPECIES_GRAM_NEGATIVE;
        sample_name[sample_count] = agents[i].name;
        sample_count = sample_count + 1;

        if (sample_count == ANTIBIOGRAM_SAMPLES)
        {
            show_feedback("amostras colhidas: leve-as à estação");
        }
    }
}

// embaralha (Fisher-Yates) com o rand do jogo
static void shuffle_ints(int* values, int count)
{
    int i;

    for (i = count - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        int keep = values[i];

        values[i] = values[j];
        values[j] = keep;
    }
}

// nova ordem dos reagentes a cada abertura; a tela nunca mostra a ordem certa,
// para a sequencia vir do fichario e nao das teclas 1 a 4
static void shuffle_reagents(void)
{
    int i;
    bool in_order = true;

    for (i = 0; i < 4; i++)
    {
        station_order[i] = i;
    }

    if (active_kind != PUZZLE_GRAM)
    {
        return;
    }

    shuffle_ints(station_order, 4);

    for (i = 0; i < 4; i++)
    {
        in_order = in_order && station_order[i] == i;
    }

    if (in_order)
    {
        for (i = 0; i < 4; i++)
        {
            station_order[i] = (i + 1) % 4;
        }
    }
}

// placa da amostra da vez: os 3 discos em ordem nova
static void plate_setup(void)
{
    plate_discs[0] = (int)LASER_GRAM_POSITIVE;
    plate_discs[1] = (int)LASER_GRAM_NEGATIVE;
    plate_discs[2] = (int)LASER_NEUTRALIZE;
    shuffle_ints(plate_discs, ANTIBIOGRAM_DISCS);
}

int puzzle_samples(void)
{
    if (active_kind != PUZZLE_GRAM || solved)
    {
        return -1;
    }

    return sample_count;
}

int station_slot_reagent(int slot)
{
    if (slot < 0 || slot > 3)
    {
        return -1;
    }

    return station_order[slot];
}

bool station_plate_stage(void)
{
    return plate_stage && !solved;
}

int station_plate_index(void)
{
    return station_plate_stage() ? plate_index : -1;
}

int station_plate_disc(int slot)
{
    if (!station_plate_stage() || slot < 0 || slot >= ANTIBIOGRAM_DISCS)
    {
        return -1;
    }

    return plate_discs[slot];
}

// o disco que age na amostra tem o halo grande: Ruptura na Gram+, Dissolucao
// na Gram-, pelo Gram verdadeiro (o alcool demais so engana a leitura da sala)
float station_plate_halo(int slot)
{
    int right;

    if (station_plate_disc(slot) < 0 || plate_index >= ANTIBIOGRAM_SAMPLES)
    {
        return 0.0f;
    }

    right = sample_negative[plate_index] ? (int)LASER_GRAM_NEGATIVE : (int)LASER_GRAM_POSITIVE;
    return plate_discs[slot] == right ? ANTIBIOGRAM_HALO_BIG : ANTIBIOGRAM_HALO_SMALL;
}

const char* station_plate_sample_name(void)
{
    if (!station_plate_stage() || plate_index >= ANTIBIOGRAM_SAMPLES)
    {
        return NULL;
    }

    return sample_name[plate_index];
}

bool station_active(void)
{
    return station_open_flag;
}

void station_open(void)
{
    if (!station_available())
    {
        return;
    }

    if (active_kind == PUZZLE_GRAM)
    {
        collect_samples();

        if (sample_count < ANTIBIOGRAM_SAMPLES)
        {
            show_feedback("faltam amostras: leia 2 bactérias da sala");
            return;
        }

        // a placa ja aberta volta como estava; a coloracao recomeca embaralhada
        if (!station_open_flag && !plate_stage)
        {
            shuffle_reagents();
        }
    }

    station_open_flag = true;

    // a sobreposicao segura o nanobo no lugar enquanto o jogador pipeta
    key_up = false;
    key_down = false;
    key_left = false;
    key_right = false;
}

void station_close(void)
{
    station_open_flag = false;
    station_holding = false;
    station_hold_time = 0.0f;

    // na placa a lamina ja esta corada: reabrir volta a placa da vez
    if (plate_stage)
    {
        return;
    }

    // fechar cancela a sequencia: reabrir a estacao recomeca do reagente 1
    station_step_value = 0;
    station_overdone_value = false;
}

bool station_is_zn(void)
{
    return active_kind == PUZZLE_ZN;
}

float station_hold_progress(void)
{
    if (!station_open_flag || station_step_value != 2 || !station_holding)
    {
        return 0.0f;
    }

    return fminf(station_hold_time / STATION_HOLD_MAX, 1.0f);
}

int station_step(void)
{
    return station_step_value;
}

bool station_overdone(void)
{
    return station_overdone_value;
}

static void station_wrong(void)
{
    station_step_value = 0;
    station_holding = false;
    station_hold_time = 0.0f;
    station_overdone_value = false;
    show_feedback("coloração errada: a sequência recomeça");
}

// as duas placas lidas: a sala recebe a leitura de Gram da coloracao, com o
// alcool demais marcando a Gram+ como Gram- como antes
static void plate_finish(void)
{
    station_open_flag = false;
    station_holding = false;

    if (station_overdone_value)
    {
        puzzle_apply_gram(true);
        solve_room("álcool demais: as Gram+ da sala vão parecer Gram-");
    }
    else
    {
        puzzle_apply_gram(false);
        solve_room("coloração de Gram pronta: as bactérias da sala estão lidas");
    }
}

static void station_solve(void)
{
    station_holding = false;

    // no Gram a coloracao abre a etapa da placa, com a estacao ainda aberta
    if (active_kind == PUZZLE_GRAM)
    {
        plate_stage = true;
        plate_index = 0;
        plate_setup();
        show_feedback("coloração pronta: escolha o disco de halo grande");
        return;
    }

    station_open_flag = false;
    puzzle_apply_zn();
    solve_room("Ziehl-Neelsen pronto: os BAAR da sala estão revelados");
}

void station_press(int reagent)
{
    if (!station_open_flag || solved || plate_stage || reagent < 0 || reagent > 3)
    {
        return;
    }

    if (station_step_value < 2)
    {
        if (reagent == station_step_value)
        {
            station_step_value = station_step_value + 1;
        }
        else
        {
            station_wrong();
        }

        return;
    }

    if (station_step_value == 2)
    {
        if (reagent == 2)
        {
            if (!station_holding)
            {
                station_holding = true;
                station_hold_time = 0.0f;
            }
        }
        else
        {
            station_wrong();
        }

        return;
    }

    if (reagent == 3)
    {
        station_solve();
    }
    else
    {
        station_wrong();
    }
}

void station_hold_decolor(bool held)
{
    if (!station_open_flag || solved || plate_stage)
    {
        return;
    }

    if (held)
    {
        if (station_step_value != 2)
        {
            // segurar o alcool fora da hora e reagente errado
            station_press(2);
            return;
        }

        if (!station_holding)
        {
            station_holding = true;
            station_hold_time = 0.0f;
        }

        return;
    }

    if (station_step_value != 2 || !station_holding)
    {
        return;
    }

    station_holding = false;

    // toque curto (02/12): mantem o passo do alcool e ensina a segurar, em vez
    // de recomecar a sequencia inteira
    if (station_hold_time < STATION_HOLD_MIN)
    {
        station_hold_time = 0.0f;

        // no Gram a tecla do alcool muda a cada abertura
        show_feedback(active_kind == PUZZLE_GRAM ? "segure o álcool por meio segundo"
            : "segure o 3 por meio segundo (álcool)");
        return;
    }

    if (station_hold_time > STATION_HOLD_MAX)
    {
        station_overdone_value = true;
    }

    station_step_value = 3;
}

// tecla 1..4 com a estacao aberta: na coloracao, o reagente da posicao (o do
// alcool segura); na placa, o disco da posicao
void station_key_down(int slot)
{
    int reagent;

    if (!station_open_flag || solved || slot < 0 || slot > 3)
    {
        return;
    }

    if (plate_stage)
    {
        station_pick_disc(slot);
        return;
    }

    reagent = station_order[slot];

    if (reagent == 2)
    {
        station_hold_decolor(true);
    }
    else
    {
        station_press(reagent);
    }
}

void station_key_up(int slot)
{
    if (!station_open_flag || plate_stage || slot < 0 || slot > 3)
    {
        return;
    }

    if (station_order[slot] == 2)
    {
        station_hold_decolor(false);
    }
}

// o halo grande e o remedio que age; o disco errado custa vitais e a placa fica
void station_pick_disc(int slot)
{
    if (!station_open_flag || solved || !plate_stage || slot < 0 || slot >= ANTIBIOGRAM_DISCS)
    {
        return;
    }

    if (station_plate_halo(slot) != ANTIBIOGRAM_HALO_BIG)
    {
        patient_vitals = fmaxf(patient_vitals - ANTIBIOGRAM_WRONG_VITALS, 0.0f);
        gameplay_sfx(SFX_EVENT_WRONG);
        show_feedback("halo pequeno: esse remédio não age nessa bactéria");
        return;
    }

    plate_index = plate_index + 1;

    if (plate_index >= ANTIBIOGRAM_SAMPLES)
    {
        plate_finish();
        return;
    }

    plate_setup();
    show_feedback("halo grande: esse remédio age; agora a placa 2");
}

// ---------------------------------------------------------------
// celulas escondidas (PUZZLE_HIDDEN)
// ---------------------------------------------------------------

int puzzle_hidden_charges(void)
{
    if (active_kind != PUZZLE_HIDDEN || solved)
    {
        return -1;
    }

    return hidden_charges;
}

bool puzzle_lyse_fired(void)
{
    if (active_kind != PUZZLE_HIDDEN || solved)
    {
        return true;
    }

    if (hidden_charges <= 0)
    {
        return false;
    }

    hidden_charges = hidden_charges - 1;
    return true;
}

bool puzzle_lyse_hit(int cell)
{
    if (active_kind != PUZZLE_HIDDEN || solved)
    {
        return false;
    }

    if (cell < 0 || cell >= agents_total() || !agents[cell].active)
    {
        return false;
    }

    if (agents[cell].species == SPECIES_CELL && cell_virus(cell) == -1)
    {
        patient_vitals = fmaxf(patient_vitals - HIDDEN_HEALTHY_COST, 0.0f);
        show_feedback("célula saudável: o Ataque T custa 15 vitais");
        return true;
    }

    return false;
}

// ---------------------------------------------------------------
// ponte de plasmidio (PUZZLE_PLASMID)
// ---------------------------------------------------------------

// distancia de um ponto ao segmento a-b, para o Bisturi cortar o pilus
static float point_segment_distance(float px, float py, float ax, float ay, float bx, float by)
{
    float dx = bx - ax;
    float dy = by - ay;
    float len = dx * dx + dy * dy;
    float t = 0.0f;
    float qx;
    float qy;

    if (len > 0.0001f)
    {
        t = ((px - ax) * dx + (py - ay) * dy) / len;

        if (t < 0.0f)
        {
            t = 0.0f;
        }
        else if (t > 1.0f)
        {
            t = 1.0f;
        }
    }

    qx = ax + t * dx;
    qy = ay + t * dy;

    return sqrtf((px - qx) * (px - qx) + (py - qy) * (py - qy));
}

static void plasmid_setup(void)
{
    int i;
    int k;
    bool used[MAX_AGENTS] = { false };

    plasmid_donor = -1;

    // a doadora e a primeira bacteria da sala: ela carrega o plasmidio
    for (i = 0; i < agents_total(); i++)
    {
        if (agents[i].active && species_is_bacterium(agents[i].species))
        {
            plasmid_donor = i;
            break;
        }
    }

    if (plasmid_donor == -1)
    {
        return;
    }

    used[plasmid_donor] = true;

    // as 3 vizinhas mais perto da doadora
    for (k = 0; k < 3; k++)
    {
        int best = -1;
        float best_d = 0.0f;

        for (i = 0; i < agents_total(); i++)
        {
            float dx;
            float dy;
            float d;

            if (!agents[i].active || used[i] || !species_is_bacterium(agents[i].species))
            {
                continue;
            }

            dx = agents[i].x - agents[plasmid_donor].x;
            dy = agents[i].y - agents[plasmid_donor].y;
            d = dx * dx + dy * dy;

            if (best == -1 || d < best_d)
            {
                best = i;
                best_d = d;
            }
        }

        if (best == -1)
        {
            break;
        }

        used[best] = true;
        plasmid_neighbour[plasmid_neighbours] = best;
        plasmid_neighbours = plasmid_neighbours + 1;
    }
}

int puzzle_pilus_count(void)
{
    if (active_kind != PUZZLE_PLASMID || solved || plasmid_cut || plasmid_transferred
        || plasmid_donor < 0)
    {
        return 0;
    }

    return plasmid_neighbours;
}

bool puzzle_pilus_pair(int i, float* x1, float* y1, float* x2, float* y2)
{
    int n;

    if (i < 0 || i >= plasmid_neighbours || plasmid_donor < 0)
    {
        return false;
    }

    n = plasmid_neighbour[i];

    if (n < 0 || n >= agents_total() || !agents[plasmid_donor].active || !agents[n].active)
    {
        return false;
    }

    *x1 = agents[plasmid_donor].x;
    *y1 = agents[plasmid_donor].y;
    *x2 = agents[n].x;
    *y2 = agents[n].y;
    return true;
}

float puzzle_pilus_left(void)
{
    if (puzzle_pilus_count() <= 0)
    {
        return 0.0f;
    }

    return fmaxf(PLASMID_TIME - plasmid_timer, 0.0f);
}

bool puzzle_scalpel_cut(float x, float y)
{
    int i;

    if (active_kind != PUZZLE_PLASMID || solved || plasmid_cut || plasmid_transferred
        || plasmid_donor < 0)
    {
        return false;
    }

    for (i = 0; i < plasmid_neighbours; i++)
    {
        int n = plasmid_neighbour[i];

        if (n < 0 || n >= agents_total() || !agents[n].active)
        {
            continue;
        }

        if (point_segment_distance(x, y, agents[plasmid_donor].x, agents[plasmid_donor].y,
            agents[n].x, agents[n].y) <= PILUS_CUT_RADIUS)
        {
            plasmid_cut = true;
            show_feedback("pilus cortado: a resistência não passa");
            return true;
        }
    }

    return false;
}

// ---------------------------------------------------------------
// ciclo sincronizado (PUZZLE_CYCLE)
// ---------------------------------------------------------------

float puzzle_cycle_progress(void)
{
    if (active_kind != PUZZLE_CYCLE || solved)
    {
        return -1.0f;
    }

    return cycle_timer / CYCLE_PERIOD;
}

float puzzle_cycle_warning(void)
{
    float t;

    if (active_kind != PUZZLE_CYCLE || solved)
    {
        return 0.0f;
    }

    t = cycle_timer - (CYCLE_PERIOD - CYCLE_WARNING);

    if (t <= 0.0f)
    {
        return 0.0f;
    }

    return fminf(t / CYCLE_WARNING, 1.0f);
}

// ---------------------------------------------------------------
// hifa rumo ao vaso (PUZZLE_HYPHA)
// ---------------------------------------------------------------

// centro do tile `v` mais perto do ponto; sem vaso, a celula mais perto
static bool hypha_target(int mold, float* tx, float* ty)
{
    const RoomDef* def = level_room(active_room);
    float ox = level_room_origin_x(active_room);
    float oy = level_room_origin_y(active_room);
    float best_d = 0.0f;
    int row;
    int col;
    int i;
    bool found = false;

    if (def != NULL)
    {
        for (row = 0; row < ROOM_ROWS; row++)
        {
            for (col = 0; col < ROOM_COLS; col++)
            {
                float x;
                float y;
                float dx;
                float dy;
                float d;

                if (def->grid[row][col] != 'v')
                {
                    continue;
                }

                x = ox + (float)col * (float)TILE + (float)TILE / 2.0f;
                y = oy + (float)row * (float)TILE + (float)TILE / 2.0f;
                dx = x - agents[mold].x;
                dy = y - agents[mold].y;
                d = dx * dx + dy * dy;

                if (!found || d < best_d)
                {
                    found = true;
                    best_d = d;
                    *tx = x;
                    *ty = y;
                }
            }
        }
    }

    if (found)
    {
        return true;
    }

    // sem vaso na sala: a celula do paciente mais perto, como a hifa normal
    for (i = 0; i < agents_total(); i++)
    {
        float dx;
        float dy;
        float d;

        if (!agents[i].active || agents[i].species != SPECIES_CELL)
        {
            continue;
        }

        dx = agents[i].x - agents[mold].x;
        dy = agents[i].y - agents[mold].y;
        d = dx * dx + dy * dy;

        if (!found || d < best_d)
        {
            found = true;
            best_d = d;
            *tx = agents[i].x;
            *ty = agents[i].y;
        }
    }

    return found;
}

// quantos segmentos a hifa precisa para chegar ao alvo
static int hypha_goal(int mold)
{
    float tx;
    float ty;
    float dx;
    float dy;
    float dist;
    int goal;

    if (!hypha_target(mold, &tx, &ty))
    {
        return HYPHA_MAX;
    }

    dx = tx - agents[mold].x;
    dy = ty - agents[mold].y;
    dist = sqrtf(dx * dx + dy * dy) - (float)MOLD_RADIUS - HYPHA_GAP;

    if (dist < 0.0f)
    {
        dist = 0.0f;
    }

    goal = (int)(dist / HYPHA_STEP) + 1;

    if (goal < 1)
    {
        goal = 1;
    }

    return goal;
}

static void hypha_setup(void)
{
    int i;

    for (i = 0; i < agents_total(); i++)
    {
        float tx;
        float ty;
        float dx;
        float dy;
        float dist;

        if (!agents[i].active || agents[i].species != SPECIES_MOLD)
        {
            continue;
        }

        agents[i].hypha_len = 0;
        agents[i].hypha_timer = HYPHA_PUZZLE_TIME;

        if (!hypha_target(i, &tx, &ty))
        {
            continue;
        }

        dx = tx - agents[i].x;
        dy = ty - agents[i].y;
        dist = sqrtf(dx * dx + dy * dy);

        if (dist > 0.001f)
        {
            agents[i].hypha_dx = dx / dist;
            agents[i].hypha_dy = dy / dist;
        }
    }
}

// ---------------------------------------------------------------
// interceptacao (PUZZLE_INTERCEPT)
// ---------------------------------------------------------------

int puzzle_nest_count(void)
{
    int i;
    int n = 0;

    if (active_kind != PUZZLE_INTERCEPT || solved)
    {
        return -1;
    }

    for (i = 0; i < agents_total(); i++)
    {
        if (agents[i].active && agents[i].species == SPECIES_TRYPANOSOMA
            && agents[i].stage == STAGE_HIDDEN)
        {
            n = n + 1;
        }
    }

    return n;
}

// ninho que ocupa a celula: o tiro nele tem prioridade sobre a celula (fix round 1)
int puzzle_intercept_nest_on_cell(int cell)
{
    int i;

    if (active_kind != PUZZLE_INTERCEPT || solved || cell < 0 || cell >= agents_total())
    {
        return -1;
    }

    for (i = 0; i < agents_total(); i++)
    {
        if (agents[i].active && agents[i].species == SPECIES_TRYPANOSOMA
            && agents[i].stage == STAGE_HIDDEN && agents[i].host_cell == cell)
        {
            return i;
        }
    }

    return -1;
}

static int nearest_cell_for(int index)
{
    int i;
    int best = -1;
    float best_d = 0.0f;

    for (i = 0; i < agents_total(); i++)
    {
        float dx;
        float dy;
        float d;

        if (!agents[i].active || agents[i].species != SPECIES_CELL)
        {
            continue;
        }

        dx = agents[i].x - agents[index].x;
        dy = agents[i].y - agents[index].y;
        d = dx * dx + dy * dy;

        if (best == -1 || d < best_d)
        {
            best = i;
            best_d = d;
        }
    }

    return best;
}

static void intercept_nest(int index, int cell)
{
    agents[index].stage = STAGE_HIDDEN;
    agents[index].host_cell = cell;
    agents[index].x = agents[cell].x;
    agents[index].y = agents[cell].y;
    agents[index].dx = 0.0f;
    agents[index].dy = 0.0f;
    agents[index].stage_timer = 10.0f;
    intercept_nest_age[index] = 0.0f;
    gameplay_sfx(SFX_EVENT_WARNING);
    show_feedback("um ninho se formou na célula do músculo");
}

// ninho sem nenhum livre: o mais antigo rompe e o tripomastigota dele escapa de
// novo, fora do alcance da celula, para o jogador interceptar. a sala nao
// recomeca (decisao do dono, 02/12)
static void burst_oldest_nest(void)
{
    int i;
    int oldest = -1;
    float x;
    float y;
    float radius;
    float escape_gap;
    int k;

    for (i = 0; i < agents_total(); i++)
    {
        if (!agents[i].active || agents[i].species != SPECIES_TRYPANOSOMA
            || agents[i].stage != STAGE_HIDDEN)
        {
            continue;
        }

        if (oldest == -1 || intercept_nest_age[i] > intercept_nest_age[oldest])
        {
            oldest = i;
        }
    }

    if (oldest == -1)
    {
        return;
    }

    x = agents[oldest].x;
    y = agents[oldest].y;
    radius = agent_radius(oldest);
    escape_gap = radius + (float)CELL_RADIUS + 4.0f;

    agents[oldest].stage = STAGE_FREE;
    agents[oldest].host_cell = -1;
    agents[oldest].stage_timer = 0.0f;
    agents[oldest].ai_state = AI_WANDER;
    agents[oldest].direction_timer = 0.0f;
    intercept_nest_age[oldest] = 0.0f;
    intercept_escape_timer[oldest] = INTERCEPT_ESCAPE_GRACE;

    for (k = 0; k < 8; k++)
    {
        float angle = (float)k * 0.7853982f;
        float ex = x + cosf(angle) * INTERCEPT_ESCAPE;
        float ey = y + sinf(angle) * INTERCEPT_ESCAPE;
        float cell_gap = 1.0e30f;
        int c;

        if (circle_hits_solid(ex, ey, radius))
        {
            continue;
        }

        // longe de toda celula: encostar de novo no mesmo quadro seria nao
        // ter escapado (a sala tem mais de uma celula)
        for (c = 0; c < agents_total(); c++)
        {
            float ddx;
            float ddy;
            float d;

            if (!agents[c].active || agents[c].species != SPECIES_CELL)
            {
                continue;
            }

            ddx = ex - agents[c].x;
            ddy = ey - agents[c].y;
            d = ddx * ddx + ddy * ddy;

            if (d < cell_gap)
            {
                cell_gap = d;
            }
        }

        if (cell_gap > escape_gap * escape_gap)
        {
            agents[oldest].x = ex;
            agents[oldest].y = ey;
            break;
        }
    }

    patient_vitals = fmaxf(patient_vitals - INTERCEPT_BURST_VITALS, 0.0f);
    gameplay_sfx(SFX_EVENT_WARNING);
    show_feedback("um ninho rompeu: um tripomastigota escapou de novo");
    intercept_nest_timer = 0.0f;
}

// ---------------------------------------------------------------
// entrada e atualizacao
// ---------------------------------------------------------------

void puzzle_start(int room, PuzzleKind kind)
{
    int i;

    puzzle_reset();

    if (kind == PUZZLE_NONE)
    {
        return;
    }

    active_room = room;
    active_kind = kind;

    snapshot_count = agents_total();

    if (snapshot_count > MAX_AGENTS)
    {
        snapshot_count = MAX_AGENTS;
    }

    for (i = 0; i < snapshot_count; i++)
    {
        snapshot[i] = agents[i];
    }

    snapshot_initial = agents_initial();
    puzzle_counters_checkpoint();

    if (kind == PUZZLE_HIDDEN)
    {
        hidden_charges = HIDDEN_CHARGES;
        hidden_invalid = count_infected_cells() == 0;

        // sala malformada: sem celula infectada nao ha o que tratar; a porta
        // fica fechada e o caso vai para o QA, nunca abre de graca (fix round 1)
        if (hidden_invalid)
        {
            printf("puzzle: hidden room %d has no infected cell\n", room);
        }
    }
    else if (kind == PUZZLE_CYCLE)
    {
        cycle_invalid = count_infected_cells() == 0;

        if (cycle_invalid)
        {
            printf("puzzle: cycle room %d has no infected cell\n", room);
        }
    }
    else if (kind == PUZZLE_PLASMID)
    {
        plasmid_setup();
    }
    else if (kind == PUZZLE_HYPHA)
    {
        hypha_setup();
    }
    else if (kind == PUZZLE_GRAM)
    {
        // a ordem da coloracao fica no fichario, nao na tela da estacao
        codex_note("Coloração de Gram", 4);

        // sala sem 2 bacterias ao nascer nao recomeca sozinha (vai para o QA)
        sample_restartable = sample_candidates() >= ANTIBIOGRAM_SAMPLES;

        if (!sample_restartable)
        {
            printf("puzzle: gram room %d has fewer than 2 bacteria\n", room);
        }
    }
}

bool puzzle_is(PuzzleKind kind)
{
    return active_kind == kind && !solved;
}

bool puzzle_solved(void)
{
    return solved;
}

bool puzzle_controls_agent(int index)
{
    if (solved || index < 0 || index >= agents_total())
    {
        return false;
    }

    if (active_kind == PUZZLE_HYPHA && agents[index].species == SPECIES_MOLD)
    {
        return true;
    }

    if (active_kind == PUZZLE_INTERCEPT && agents[index].species == SPECIES_TRYPANOSOMA)
    {
        return true;
    }

    return false;
}

static void update_station(float dt)
{
    if (active_kind == PUZZLE_GRAM && sample_count < ANTIBIOGRAM_SAMPLES)
    {
        collect_samples();

        // as bacterias cairam antes da leitura: sem amostra possivel a sala
        // recomeca, em vez de trancar para sempre
        if (sample_restartable && sample_count + sample_candidates() < ANTIBIOGRAM_SAMPLES)
        {
            restart_room("sem bactérias para colher: a sala recomeçou", 0.0f);
            return;
        }
    }

    if (station_holding && station_step_value == 2)
    {
        station_hold_time = station_hold_time + dt;
    }
}

static void update_hidden(float dt)
{
    if (hidden_invalid)
    {
        return;
    }

    if (count_infected_cells() == 0)
    {
        solve_room("as células infectadas saíram: a passagem abriu");
        return;
    }

    if (hidden_charges > 0)
    {
        hidden_spent_timer = 0.0f;
        return;
    }

    // sem carga nao nasce outro Ataque T; o ultimo tiro legitimo ainda pode
    // cair, mas depois do tempo de pouso a sala recomeca de qualquer jeito
    hidden_spent_timer = hidden_spent_timer + dt;

    if (!lyse_in_flight() || hidden_spent_timer >= HIDDEN_SETTLE_TIME)
    {
        restart_room("acabaram as cargas: a sala recomeçou", 0.0f);
    }
}

static void update_plasmid(float dt)
{
    int i;
    bool donor_alive = plasmid_donor >= 0 && plasmid_donor < agents_total()
        && agents[plasmid_donor].active
        && species_is_bacterium(agents[plasmid_donor].species);

    if (!donor_alive && !plasmid_cut)
    {
        // a doadora caiu antes de passar a resistencia: a ponte some
        plasmid_cut = true;
    }

    if (donor_alive && !plasmid_cut && !plasmid_transferred)
    {
        plasmid_timer = plasmid_timer + dt;

        if (plasmid_timer >= PLASMID_TIME)
        {
            plasmid_transferred = true;
            plasmid_timer = PLASMID_TIME;

            for (i = 0; i < plasmid_neighbours; i++)
            {
                int n = plasmid_neighbour[i];

                if (n >= 0 && n < agents_total() && agents[n].active
                    && species_is_bacterium(agents[n].species))
                {
                    agents[n].resistance = agents[n].resistance + PLASMID_EXTRA_DOSES;
                }
            }

            show_feedback("o pilus passou a resistência: as vizinhas pedem 2 doses a mais");
            gameplay_sfx(SFX_EVENT_WARNING);
        }
    }

    if (threats_alive() == 0)
    {
        solve_room("a sala está contida: sem resistentes");
    }
}

static void update_cycle(float dt)
{
    int i;

    if (cycle_invalid)
    {
        return;
    }

    // a sala so abre quando o jogador tratou as infectadas e nada mais sobrou
    // (o estouro do ciclo solta merozoitos e nao conta como solucao)
    if (count_infected_cells() == 0 && threats_alive() == 0)
    {
        solve_room("nenhuma célula infectada: o ciclo parou");
        return;
    }

    if (count_infected_cells() == 0)
    {
        // sobraram os merozoitos do estouro: o ciclo ja passou, mas a sala
        // continua trancada ate eles serem contidos
        return;
    }

    cycle_timer = cycle_timer + dt;

    if (cycle_timer < CYCLE_PERIOD)
    {
        return;
    }

    cycle_timer = 0.0f;

    // todas as hemacias infectadas estouram no mesmo instante
    for (i = 0; i < agents_total(); i++)
    {
        if (agents[i].active && agents[i].species == SPECIES_CELL && cell_virus(i) != -1)
        {
            puzzle_cycle_burst(i);
        }
    }

    gameplay_sfx(SFX_EVENT_WARNING);
    show_feedback("o ciclo rompeu as células juntas");
}

static void update_hypha(float dt)
{
    int i;
    bool any_mold = false;

    for (i = 0; i < agents_total(); i++)
    {
        int goal;

        if (!agents[i].active || agents[i].species != SPECIES_MOLD)
        {
            continue;
        }

        any_mold = true;
        goal = hypha_goal(i);
        agents[i].hypha_timer = agents[i].hypha_timer - dt;

        while (agents[i].hypha_timer <= 0.0f && agents[i].hypha_len < goal)
        {
            agents[i].hypha_len = agents[i].hypha_len + 1;
            agents[i].hypha_timer = agents[i].hypha_timer + HYPHA_PUZZLE_TIME;

            if (agents[i].hypha_len >= goal)
            {
                restart_room("a hifa alcançou o vaso: <x:-10 vitais>", HYPHA_DAMAGE);
                return;
            }
        }
    }

    if (!any_mold)
    {
        solve_room("a colônia caiu: a hifa parou");
    }
}

static void update_intercept(float dt)
{
    int i;
    int free_count = 0;
    int nest_count = 0;

    for (i = 0; i < agents_total(); i++)
    {
        int cell;
        float dx;
        float dy;
        float dist;

        if (!agents[i].active || agents[i].species != SPECIES_TRYPANOSOMA
            || agents[i].stage != STAGE_FREE)
        {
            continue;
        }

        // recem-escapado do ninho: foge livre ate a carencia acabar
        if (intercept_escape_timer[i] > 0.0f)
        {
            intercept_escape_timer[i] = intercept_escape_timer[i] - dt;
            continue;
        }

        cell = nearest_cell_for(i);

        if (cell == -1)
        {
            continue;
        }

        dx = agents[cell].x - agents[i].x;
        dy = agents[cell].y - agents[i].y;
        dist = sqrtf(dx * dx + dy * dy);

        if (dist <= agent_radius(i) + agent_radius(cell))
        {
            intercept_nest(i, cell);
            continue;
        }

        if (dist > 0.001f)
        {
            agents[i].x = agents[i].x + dx / dist * INTERCEPT_SPEED * dt;
            agents[i].y = agents[i].y + dy / dist * INTERCEPT_SPEED * dt;
        }

        dx = agents[cell].x - agents[i].x;
        dy = agents[cell].y - agents[i].y;
        dist = sqrtf(dx * dx + dy * dy);

        if (dist <= agent_radius(i) + agent_radius(cell))
        {
            intercept_nest(i, cell);
        }
    }

    // conta depois do movimento: um livre pode ter virado ninho neste quadro
    for (i = 0; i < agents_total(); i++)
    {
        if (!agents[i].active || agents[i].species != SPECIES_TRYPANOSOMA)
        {
            continue;
        }

        if (agents[i].stage == STAGE_HIDDEN)
        {
            nest_count = nest_count + 1;
            intercept_nest_age[i] = intercept_nest_age[i] + dt;
        }
        else if (agents[i].stage == STAGE_FREE)
        {
            free_count = free_count + 1;
        }
    }

    // ninho sem nenhum livre para tratar: o mais antigo rompe e um
    // tripomastigota escapa de novo; a sala nunca trava e nunca recomeca (02/12)
    if (free_count == 0 && nest_count > 0)
    {
        intercept_nest_timer = intercept_nest_timer + dt;

        if (intercept_nest_timer >= INTERCEPT_NEST_RESET_TIME)
        {
            burst_oldest_nest();
        }
    }
    else
    {
        intercept_nest_timer = 0.0f;
    }

    // a sala fecha quando nenhum tripomastigota sobrou, ninhos includos
    if (free_count == 0 && nest_count == 0 && threats_alive() == 0)
    {
        solve_room("as células do músculo estão livres");
    }
}

void puzzle_update(float dt)
{
    if (active_kind == PUZZLE_NONE || solved)
    {
        return;
    }

    if (level_current_room() != active_room)
    {
        return;
    }

    if (dt < 0.0f)
    {
        dt = 0.0f;
    }

    switch (active_kind)
    {
        case PUZZLE_GRAM:
        case PUZZLE_ZN:
            update_station(dt);
            break;
        case PUZZLE_HIDDEN:
            update_hidden(dt);
            break;
        case PUZZLE_PLASMID:
            update_plasmid(dt);
            break;
        case PUZZLE_CYCLE:
            update_cycle(dt);
            break;
        case PUZZLE_HYPHA:
            update_hypha(dt);
            break;
        case PUZZLE_INTERCEPT:
            update_intercept(dt);
            break;
        default:
            break;
    }
}
