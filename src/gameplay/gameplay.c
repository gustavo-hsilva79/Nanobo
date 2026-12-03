#include "gameplay.h"

#define _USE_MATH_DEFINES
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../entities/entities.h"
#include "boss.h"
#include "items.h"
#include "level.h"
#include "puzzle.h"
#include "score.h"

// anuncios do 3.0: fila curta de falas, teto por orgao e conversas na transicao
#define BARK_QUEUE_SIZE 4
#define BARK_REPEAT_CAP 2
#define CONVERSATION_QUEUE_SIZE 16
#define CONVERSATION_ID_SIZE 32
#define BARK_LOW_VITALS_AT 30.0f

// a entrada do orgao so e pedida no primeiro quadro do GAME, nao no menu
static char entrance_id[CONVERSATION_ID_SIZE];
static bool entrance_pending = false;

// divisao nas salas do 3.0 (QA de 01/12): cada bacteria se divide no maximo
// uma vez por visita e a sala aceita ROOM_DIVISION_CAP divisoes; a filha nasce
// com a vez gasta, entao nao se divide
#define ROOM_DIVISION_CAP 2
static bool division_spent[MAX_AGENTS];
static int room_divisions = 0;
static void reset_division_budget(void);

// avisos de estado que so disparam na borda (F2c)
static bool low_vitals_warned = false;
static bool room_lock_warned = false;

// posto da sala 2: uma recarga por visita (a visita acaba ao trocar de sala)
static int rest_station_room = -2;
static bool rest_station_used = false;

// a invulnerabilidade precisa existir para o dano nao virar por quadro
_Static_assert(INVULNERABILITY_TIME > 0.0, "invulnerabilidade precisa ser positiva");

// o tratamento e de duas doses: o feedback fala em "primeira dose" (#215)
_Static_assert(BACTERIA_RESISTANCE == 2, "o tratamento assume duas doses");

// tempo da partida em segundos, so conta dentro do estado GAME
double match_time = 0;

// tempo somado da run, preservado entre fases (#M4)
double run_time = 0;

// pontos da partida atual: so a neutralizacao de uma ameaca soma (#66)
int score = 0;

// pontos que o ultimo abate rendeu: 10 ou 0 (filha, broto, esporo, colonia germinada)
static int last_kill_pts = 0;

// vitais do paciente: so a run nova enche; entre as fases ha o piso de 60 (#234)
float patient_vitals = PATIENT_VITALS_MAX;

// quantos agentes a fase atual colocou no mundo (#M4)
static int agents_count = 0;

// quantos agentes a sala atual tinha ao nascer: filhas, brotos e colonias
// germinadas nascem em indices >= ele e nao pontuam
static int room_initial_agents = 0;

// aviso de objetivo: re-arma na entrada do chefe (Task 7)
static bool objective_armed = true;
static float objective_left = 0.0f;
static float objective_since = 0.0f;

// ameacas colocadas nas salas que travam (combate/chefe): a composicao, as
// filhas da divisao e os virus que caem da rajada (#19, #217, #86)
static int phase_threats = 0;

// ameacas efetivamente neutralizadas no orgao: so sobe no acerto que mata
static int phase_kills = 0;

// abates por sala: o HUD mostra a sala atual (com as filhas e os lacaios que
// nascem nela), e os Resultados/Game Over mostram o orgao (QA de 02/12)
static int room_kills[LEVEL_MAX_ROOMS];

// membros do orgao que sairam de cena sem leitura: bitmask pelo indice do
// membro, para a mesma especie lida em salas diferentes nao contar duas vezes
static unsigned int bonus_excluded_mask = 0;

// ameacas identificadas no orgao: o HUD, os resultados e o game over contam so
// as ameacas, sem as celulas do paciente (QA de 01/12)
static int identified_threats_count = 0;

// hipnozoitos dormentes vivos no orgao: a contagem sobrevive a troca de sala
// (so a sala atual roda) e alimenta a recaida do chefe da malaria (Task 8)
static int hypnozoites_alive = 0;
static int hypnozoite_room = -2;
static bool hypnozoite_warned = false;

// indice da fase corrente: 0 = Fase 1 (#M4)
static int phase_index = 0;

// tiros errados dos orgaos anteriores do caso: a microbiota inicial do
// intestino desconta o uso de antibiotico da partida inteira (spec §8.2.5)
static int case_wrong_before = 0;

// orgao ainda sem salas (Tasks 10/11): a fase conclui como no 2.x, sem mapa
static bool legacy_placeholder = false;

// rota pelo corpo (D8c): indices das fases na ordem jogada, o passo atual nela
// e se o jogador escolheu (sem escolha fica a ordem de hoje, sem custo de espera)
#define PHASE_VIRUSES 1
#define PHASE_FUNGI 2

// orgaos de um caso (3.0): o Leo joga 4 (sangue, a rota entre vias aereas e
// pulmao, intestino por ultimo); malaria, Chagas e TB jogam 1 (cases[])
#define RUN_MAX_ORGANS 4
#define PHASE_INTESTINE 3

_Static_assert(PHASE_COUNT > PHASE_INTESTINE, "a tabela de fases cobre o Leo");

static int phase_order[RUN_MAX_ORGANS] = { 0, PHASE_VIRUSES, PHASE_FUNGI, PHASE_INTESTINE };
static int run_length = RUN_MAX_ORGANS;
static int phase_step = 0;
static bool route_chosen = false;

// o primeiro orgao do caso recebe o balanceamento de entrada (02/12): dano de
// contato pela metade, divisao mais lenta e inimigos a 80% da velocidade
static bool first_organ_of_case(void)
{
    return phase_position(phase_index) == 1;
}

// fator de velocidade dos inimigos no primeiro orgao do caso (02/12)
static float enemy_speed_factor(void)
{
    return first_organ_of_case() ? ENEMY_SPEED_FIRST_ORGAN : 1.0f;
}

// caso da partida: reset_match repete o ultimo escolhido (o Leo no comeco)
static CaseId run_case = CASE_LEO;

// contadores do resumo educativo: zerados no reset_match, so memoria (#200)
MatchProgress progress = { 0 };

// totais da run inteira: pontuacao, tempo e estes contadores atravessam fases (#M4)
RunProgress run_progress = { 0 };

// foto dos totais antes do orgao atual: o continue restaura e recomeca o orgao
// sem somar de novo o que a tentativa abandonada ja tinha somado (task 6)
static RunProgress organ_run_snapshot = { 0 };

// cooldown de invulnerabilidade
static double invulnerability_timer = 0.0;

// janela ativa da defesa e a recarga dela (#17)
static double defense_timer = 0.0;
static double defense_cooldown_timer = 0.0;

// intervalo entre disparos (#64)
static double attack_cooldown_timer = 0.0;

// trava do disparo depois de arma errada (RF-06)
static double fire_lock_timer = 0.0;

// cargas de Reserva que restam na fase atual (#216)
static int reserve_left = RESERVE_CHARGES;

// ultimo evento de audio e quantos ja sairam: o main toca um som por id (#31)
static unsigned int sfx_event_count = 0;
static SfxEvent sfx_event_last = SFX_EVENT_NONE;

// lugar do ultimo evento no mundo, para a resposta visual (#221)
static float sfx_event_x = 0.0f;
static float sfx_event_y = 0.0f;

// ultimo alvo lido pelo scanner: o painel do HUD mostra so ele
static int scan_target = -1;

// ultimo ponto que o jogador mirou (clique de scan ou tiro): o merozoito se
// esconde quando o cursor ou o scanner esta em cima dele (02/12)
static float aim_point_x = 0.0f;
static float aim_point_y = 0.0f;
static bool aim_point_set = false;

// guarda o ponto de mira para os ataques que reagem a ele (02/12)
static void remember_aim(float x, float y)
{
    aim_point_x = x;
    aim_point_y = y;
    aim_point_set = true;
}

// agente com a dica "botao direito: escanear"; -1 com a dica escondida (#219)
static int hint_target = -1;

// bacteria do tutorial: espera parada ate o primeiro scan; -1 fora da Fase 1 (#219)
static int tutorial_index = -1;

// fase concluida: vira true uma vez e so o reset_match desliga (#26)
static bool phase_finished = false;

// bonus de identificacao pago na conclusao, lido pela tela de resultados (#67)
static bool bonus_awarded = false;

// pontos dos vitais pagos na conclusao, lidos pela tela de resultados (#218)
static int vitals_bonus = 0;

// mensagem educacional da ultima decisao e o tempo que ela ainda fica na tela (#178)
static const char* feedback = NULL;
static double feedback_timer = 0.0;

// aviso das salas esperando a mensagem da vez sair da tela (D8a)
static const char* feedback_next = NULL;

// teclas seguradas agora, quem escreve nelas e o handle_key_down/handle_key_up
bool key_up = false;
bool key_down = false;
bool key_left = false;
bool key_right = false;

// aproxima value de target sem passar dele, pelo passo maximo (#179)
static float approach(float value, float target, float step)
{
    if (value < target)
    {
        value = value + step;

        if (value > target)
        {
            value = target;
        }
    }
    else if (value > target)
    {
        value = value - step;

        if (value < target)
        {
            value = target;
        }
    }

    return value;
}

// distancia ao quadrado entre dois pontos, evita a raiz quadrada
static float squared_distance(float ax, float ay, float bx, float by)
{
    float dx = ax - bx;
    float dy = ay - by;

    return dx * dx + dy * dy;
}

bool species_is_bacterium(Species species)
{
    // C. difficile e a micobacteria sao bacterias como as da Fase 1: a tabela
    // de efeito (items.c) e quem diz qual arma age em cada uma
    return species == SPECIES_GRAM_POSITIVE || species == SPECIES_GRAM_NEGATIVE
        || species == SPECIES_CDIFF || species == SPECIES_MYCOBACTERIUM;
}

bool species_is_fungus(Species species)
{
    return species == SPECIES_YEAST || species == SPECIES_MOLD || species == SPECIES_SPORE;
}

// raio de colisao de cada especie, em escala biologica: virus < bacteria < celula (#235)
float agent_radius(int index)
{
    if (agents[index].species == SPECIES_VIRUS)
    {
        return (float)VIRUS_RADIUS;
    }

    if (agents[index].species == SPECIES_CELL)
    {
        return (float)CELL_RADIUS;
    }

    if (agents[index].species == SPECIES_YEAST)
    {
        return (float)YEAST_RADIUS;
    }

    if (agents[index].species == SPECIES_MOLD)
    {
        return (float)MOLD_RADIUS;
    }

    if (agents[index].species == SPECIES_SPORE
        || agents[index].species == SPECIES_CDIFF_SPORE)
    {
        return (float)SPORE_RADIUS;
    }

    // o merozoito e menor que a bacteria: 2*7+2 = 16 px, o tamanho do sprite
    if (agents[index].species == SPECIES_PLASMODIUM)
    {
        return 7.0f;
    }

    // macrofago e uma celula de defesa: 2*15+2 = 32 px, o tamanho do sprite
    if (agents[index].species == SPECIES_MACROPHAGE)
    {
        return 15.0f;
    }

    return (float)BACTERIA_RADIUS;
}

// parasita escondido no hospedeiro: o virus lisogenico, o esquizonte na
// hemacia, o ninho na celula do musculo e o bacilo no macrofago. Dormente nao
// entra: o hipnozoito e lido e tratado no figado (Task 11)
bool virus_inside(int index)
{
    if (agents[index].species == SPECIES_VIRUS)
    {
        return agents[index].virus_state != VIRUS_FREE;
    }

    return agents[index].stage == STAGE_HIDDEN && agents[index].host_cell >= 0;
}

// parasita que esta dentro da celula; -1 quando ela esta saudavel (#85)
int cell_virus(int cell)
{
    int i;

    for (i = 0; i < agents_count; i++)
    {
        if (agents[i].active && virus_inside(i) && agents[i].host_cell == cell)
        {
            return i;
        }
    }

    return -1;
}

// declaradas antes dos arquetipos da Task 11, que as usam
static void reset_agent(int index);
static bool phase_room_counts_threats(int room);
static int macrophage_bacillus(int macrophage);

// hospedeiro vivo mais perto do ponto; macrofago para o bacilo e celula para
// os parasitas do sangue e do musculo. Hospedeiro sem parasita vem antes, para
// dois ninhos nao caírem na mesma celula (Task 11)
static int nearest_host(int parasite, float x, float y)
{
    int wanted = parasite == SPECIES_MYCOBACTERIUM ? SPECIES_MACROPHAGE : SPECIES_CELL;
    int best = -1;
    float best_d = 0.0f;
    bool best_free = false;
    int i;

    for (i = 0; i < agents_count; i++)
    {
        float d;
        bool free_host;

        if (!agents[i].active || agents[i].species != wanted)
        {
            continue;
        }

        free_host = wanted == SPECIES_MACROPHAGE ? macrophage_bacillus(i) == -1
            : cell_virus(i) == -1;
        d = squared_distance(x, y, agents[i].x, agents[i].y);

        if (best == -1 || (free_host && !best_free)
            || (free_host == best_free && d < best_d))
        {
            best = i;
            best_d = d;
            best_free = free_host;
        }
    }

    return best;
}

// bacilo escondido neste macrofago; -1 quando ele esta saudavel (Task 11)
static int macrophage_bacillus(int macrophage)
{
    int i;

    for (i = 0; i < agents_count; i++)
    {
        if (agents[i].active && agents[i].species == SPECIES_MYCOBACTERIUM
            && agents[i].stage == STAGE_HIDDEN && agents[i].host_cell == macrophage)
        {
            return i;
        }
    }

    return -1;
}

// amastigota escondida neste macrofago (spec 01/12 §3); -1 sem parasita
static int macrophage_trypanosoma(int macrophage)
{
    int i;

    for (i = 0; i < agents_count; i++)
    {
        if (agents[i].active && agents[i].species == SPECIES_TRYPANOSOMA
            && agents[i].stage == STAGE_HIDDEN && agents[i].host_cell == macrophage)
        {
            return i;
        }
    }

    return -1;
}

// cria um parasita livre numa vaga de fora da composicao; devolve a vaga ou -1
static int spawn_parasite(Species species, float x, float y)
{
    int slot = spawn_agent_slot();
    const char* name = species == SPECIES_PLASMODIUM ? "Merozoíto"
        : species == SPECIES_TRYPANOSOMA ? "Tripomastigota" : "Bacilo de Koch";

    if (slot == -1)
    {
        return -1;
    }

    memset(&agents[slot], 0, sizeof(Agent));
    agents[slot].name = name;
    agents[slot].id = 100 + slot;
    agents[slot].species = species;
    agents[slot].shape = species == SPECIES_MYCOBACTERIUM ? SHAPE_BACILLUS : SHAPE_NONE;
    reset_agent(slot);
    agents[slot].stage = STAGE_FREE;
    agents[slot].stage_timer = 0.0f;
    agents[slot].host_cell = -1;
    agents[slot].x = x;
    agents[slot].y = y;
    push_out_of_solids(&agents[slot].x, &agents[slot].y, agent_radius(slot));

    if (phase_room_counts_threats(level_current_room()))
    {
        phase_threats = phase_threats + 1;
        run_progress.threats = run_progress.threats + 1;
    }

    return slot;
}

// o Ataque T destruiu o macrofago: os bacilos guardados saem livres e viram
// ameacas que o tratamento combinado precisa alcancar (Task 11)
static void release_macrophage_bacilli(int macrophage)
{
    int i;

    for (i = 0; i < agents_count; i++)
    {
        if (!agents[i].active || agents[i].species != SPECIES_MYCOBACTERIUM
            || agents[i].host_cell != macrophage)
        {
            continue;
        }

        agents[i].stage = STAGE_FREE;
        agents[i].stage_timer = 0.0f;
        agents[i].host_cell = -1;
        agents[i].ai_state = AI_WANDER;
        agents[i].direction_timer = 0.0f;
        agents[i].x = agents[macrophage].x;
        agents[i].y = agents[macrophage].y;
        push_out_of_solids(&agents[i].x, &agents[i].y, agent_radius(i));
    }
}

// hospedeiro morto: o que estava escondido nele sai para o chao (o virus tem a
// regra propria do ciclo litico; aqui ficam os parasitas da Task 11)
static void detach_parasites_of_host(int host)
{
    int i;

    for (i = 0; i < agents_count; i++)
    {
        if (!agents[i].active || agents[i].species == SPECIES_VIRUS
            || agents[i].stage == STAGE_DORMANT || agents[i].host_cell != host)
        {
            continue;
        }

        agents[i].stage = STAGE_FREE;
        agents[i].stage_timer = 0.0f;
        agents[i].host_cell = -1;
        agents[i].ai_state = AI_WANDER;
        agents[i].direction_timer = 0.0f;
        agents[i].x = agents[host].x;
        agents[i].y = agents[host].y;
        push_out_of_solids(&agents[i].x, &agents[i].y, agent_radius(i));
    }
}

// declaradas aqui porque o hit_agent, que vem antes, ja as usa (#237)
static void set_feedback(const char* text);
static void queue_card(ConceptCard card);
static int species_resistance(Species species);

// primeiro tiro neste agente? o combo so sobe na decisao inicial; a segunda
// dose do mesmo tratamento nao e uma decisao nova (spec 4.4, "arma certa no
// primeiro tiro"), mas um tiro errado zera o combo; o MDR pede seis doses em
// vez das quatro do bacilo comum (spec 01/12 §3)
static bool agent_untouched(int index)
{
    int full = agents[index].mdr ? MDR_DOSES : species_resistance(agents[index].species);

    return agents[index].dose_timer <= 0.0f && !agents[index].resistant
        && agents[index].resistance == full;
}

// zera as falas e as conversas de uma run nova (F2c)
static void reset_announcements(void);

// a rajada do virus usa o mesmo array dos projeteis inimigos (#86)
static int fire_enemy_shot(EnemyShotKind kind, float x, float y, float dx, float dy,
    float speed, float damage);

// a hifa aponta para a celula mais perto; o start_phase ja a usa (#229)
static void aim_hypha(int index);

// o place_room_agents devolve a vaga ao estado de nascer antes da definicao
static void reset_agent(int index);

// a sala atual entra na conta de ameacas (combate ou chefe)
static bool phase_room_counts_threats(int room);
static void burst_cell(int index);

// arquetipos do 3.0 (Task 11): estagios, hospedeiro e o estouro do parasita
static void update_parasites(int index, double dt);
static int spawn_parasite(Species species, float x, float y);
static int nearest_host(int parasite, float x, float y);
static int macrophage_bacillus(int macrophage);
static void release_macrophage_bacilli(int macrophage);
static void detach_parasites_of_host(int host);

// centro do segmento k da hifa: a base mais a direcao vezes a distancia dele (#229)
void hypha_segment(int index, int k, float* x, float* y)
{
    float d = (float)MOLD_RADIUS + HYPHA_GAP + HYPHA_STEP * (float)(k - 1);

    *x = agents[index].x + agents[index].hypha_dx * d;
    *y = agents[index].y + agents[index].hypha_dy * d;
}

// bolor vivo com um segmento de hifa tocando o circulo; devolve o bolor e o
// segmento em seg, ou -1 sem nenhum (#229)
static int hypha_touching(float x, float y, float radius, int* seg)
{
    int i;
    int k;
    float reach = radius + (float)HYPHA_RADIUS;

    for (i = 0; i < agents_count; i++)
    {
        if (!agents[i].active || agents[i].species != SPECIES_MOLD)
        {
            continue;
        }

        for (k = 1; k <= agents[i].hypha_len; k++)
        {
            float sx;
            float sy;

            hypha_segment(i, k, &sx, &sy);

            if (squared_distance(x, y, sx, sy) <= reach * reach)
            {
                *seg = k;
                return i;
            }
        }
    }

    return -1;
}

// perigo novo numa vaga livre; devolve a vaga ou -1 (#237)
static int spawn_hazard(HazardKind kind, float x, float y, float radius, float life, int owner)
{
    int i;

    for (i = 0; i < MAX_HAZARDS; i++)
    {
        if (!hazards[i].active)
        {
            hazards[i].active = true;
            hazards[i].kind = kind;
            hazards[i].x = x;
            hazards[i].y = y;
            hazards[i].radius = radius;
            hazards[i].life = life;
            hazards[i].owner = owner;
            return i;
        }
    }

    return -1;
}

// o ponto esta dentro de um perigo desse tipo? (#237)
static bool inside_hazard(HazardKind kind, float x, float y)
{
    int i;

    for (i = 0; i < MAX_HAZARDS; i++)
    {
        if (hazards[i].active && hazards[i].kind == kind
            && squared_distance(x, y, hazards[i].x, hazards[i].y) <= hazards[i].radius * hazards[i].radius)
        {
            return true;
        }
    }

    return false;
}

#ifdef _DEBUG
// so no Debug: perigos ao lado do nanobo para conferir o desenho (#237)
void qa_spawn_hazards(void)
{
    spawn_hazard(HAZARD_BIOFILM, player.x - 110.0f, player.y, BIOFILM_RADIUS, BIOFILM_LINGER, -1);
    spawn_hazard(HAZARD_ENDOTOXIN, player.x + 90.0f, player.y, ENDOTOXIN_RADIUS, ENDOTOXIN_TIME, -1);
}
#endif

float player_slow_factor(void)
{
    return inside_hazard(HAZARD_BIOFILM, player.x, player.y) ? BIOFILM_SLOW : 1.0f;
}

// registra o evento de audio do quadro; o main toca e zera a pendencia (#31)
static void emit_sfx(SfxEvent kind)
{
    sfx_event_count = sfx_event_count + 1;
    sfx_event_last = kind;
    sfx_event_x = player.x;
    sfx_event_y = player.y;
}

// evento num agente: a resposta visual aparece em cima dele (#221)
static void emit_sfx_at(SfxEvent kind, float x, float y)
{
    emit_sfx(kind);
    sfx_event_x = x;
    sfx_event_y = y;
}

void sfx_event_position(float* x, float* y)
{
    *x = sfx_event_x;
    *y = sfx_event_y;
}

float invulnerability_left(void)
{
    return (float)invulnerability_timer;
}

unsigned int sfx_event_id(void)
{
    return sfx_event_count;
}

SfxEvent sfx_event_kind(void)
{
    return sfx_event_last;
}

// bulhas e sopro (02/12) tem canal proprio: tocam a cada batida e, na vaga
// unica dos eventos, apagariam o som do acerto ou do scan do mesmo quadro
static unsigned int heart_sfx_count = 0;
static SfxEvent heart_sfx_last = SFX_EVENT_NONE;

unsigned int heart_sfx_id(void)
{
    return heart_sfx_count;
}

SfxEvent heart_sfx_kind(void)
{
    return heart_sfx_last;
}

// 3.0: a sala e os tiles pedem um evento de audio sem incluir Allegro
void gameplay_sfx(SfxEvent kind)
{
    if (kind == SFX_EVENT_S1 || kind == SFX_EVENT_S2 || kind == SFX_EVENT_MURMUR)
    {
        heart_sfx_count = heart_sfx_count + 1;
        heart_sfx_last = kind;
        return;
    }

    emit_sfx(kind);
}

// camada 1: so a forma da bacteria, sem cor nem nome que entreguem o grupo (#214)
const char* layer_one_text(int index)
{
    static char text[96];
    Species species = agents[index].species;

    if (species == SPECIES_CELL)
    {
        int v = cell_virus(index);

        // celula infectada: a leitura mostra o estado e o tempo do parasita (#87).
        // no puzzle do ciclo quem conta o tempo e o ciclo da sala, nao o parasita
        if (v != -1 && agents[v].species == SPECIES_PLASMODIUM)
        {
            int seconds = (int)ceilf(agents[v].stage_timer);

            if (puzzle_is(PUZZLE_CYCLE))
            {
                seconds = (int)ceilf((1.0f - puzzle_cycle_progress())
                    * PLASMODIUM_CYCLE_TIME);
            }

            snprintf(text, sizeof(text), "hemácia infectada · esquizonte · %d s", seconds);
            return text;
        }

        if (v != -1 && agents[v].species == SPECIES_TRYPANOSOMA)
        {
            snprintf(text, sizeof(text), "célula do músculo com ninho · %d s",
                (int)ceilf(agents[v].stage_timer));
            return text;
        }

        if (v != -1 && agents[v].virus_state == VIRUS_ECLIPSE)
        {
            return "célula infectada · eclipse: vai romper";
        }

        if (v != -1)
        {
            snprintf(text, sizeof(text), "célula infectada · vírus lisogênico · %d s",
                (int)ceilf(agents[v].lysogenic_timer));
            return text;
        }

        return "célula do paciente · eucarionte";
    }

    // o virus nao tem coloracao de Gram nem motor: a camada 1 diz o que ele e (#87)
    if (species == SPECIES_VIRUS)
    {
        return "vírus livre · deriva no muco";
    }

    if (species == SPECIES_YEAST)
    {
        return "forma: levedura (arredondada, brota)";
    }

    // bolor e esporo pousado (#229)
    if (species == SPECIES_MOLD)
    {
        return "forma: bolor (filamentos)";
    }

    if (species == SPECIES_SPORE)
    {
        return "esporo de bolor · vai germinar";
    }

    // 3.0: aliados e o esporo dormente do C. difficile (spec 8.1)
    if (species == SPECIES_MICROBIOTA)
    {
        return "aliado: microbiota do intestino";
    }

    if (species == SPECIES_MACROPHAGE)
    {
        // macrofago infectado: a camada 1 revela as amastigotas de dentro
        // (spec 01/12 §3)
        if (macrophage_trypanosoma(index) != -1)
        {
            return "macrófago infectado · amastigotas no interior";
        }

        return "aliado: macrófago do sistema imune";
    }

    if (species == SPECIES_CDIFF_SPORE)
    {
        return "esporo dormente · resiste ao antibiótico";
    }

    // casos 2 a 4 (Task 11)
    if (species == SPECIES_PLASMODIUM)
    {
        if (agents[index].stage == STAGE_GAMETOCYTE)
        {
            return "gametócito · forma sexual, arredondada";
        }

        if (agents[index].stage == STAGE_DORMANT)
        {
            return "hipnozoíto dormente · sem relógio";
        }

        return agents[index].stage == STAGE_HIDDEN
            ? "esquizonte dentro da hemácia" : "forma: protozoário · merozoíto";
    }

    if (species == SPECIES_TRYPANOSOMA)
    {
        return agents[index].stage == STAGE_HIDDEN
            ? "ninho de amastigotas na célula do músculo" : "forma: protozoário · tripomastigota";
    }

    if (species == SPECIES_MYCOBACTERIUM)
    {
        return "forma: bacilo (bastão)";
    }

    if (agents[index].shape == SHAPE_BACILLUS)
    {
        return "forma: bacilo (bastão)";
    }

    return "forma: coco (esférica)";
}

// camada 2: coloracao de Gram, estrutura do envoltorio e o nome (#214)
// a interpretacao e do jogador: o scanner nao recomenda arma
const char* layer_two_text(int index)
{
    static char text[96];
    Species species = agents[index].species;

    if (species == SPECIES_GRAM_POSITIVE)
    {
        // a estacao de Gram com alcool demais descolore a Gram+ e o resultado
        // sai errado ate uma nova leitura do scanner (Task 9)
        if (agents[index].misread)
        {
            snprintf(text, sizeof(text), "<r:Gram-> · leitura da estação: álcool demais · %s",
                agents[index].name);
            return text;
        }

        snprintf(text, sizeof(text), "<p:Gram+> · parede grossa, sem membrana externa · %s",
            agents[index].name);
        return text;
    }

    if (species == SPECIES_GRAM_NEGATIVE)
    {
        snprintf(text, sizeof(text), "<r:Gram-> · parede fina sob membrana externa · %s",
            agents[index].name);
        return text;
    }

    // 3.0: aliados e C. difficile (o esporo dormente e o bacilo que germina)
    if (species == SPECIES_MACROPHAGE && boss_macrophage_carrier(index))
    {
        return "aliado · carrega bacilo da TB";
    }

    if (species == SPECIES_MICROBIOTA)
    {
        return "aliado: não é alvo · o tiro nele custa vitais";
    }

    // macrofago da TB: o Ziehl-Neelsen revela o bacilo escondido (Task 11)
    if (species == SPECIES_MACROPHAGE)
    {
        int bacillus = macrophage_bacillus(index);

        // macrofago infectado do Chagas: a camada 1 ja mostrou as amastigotas
        // (spec 01/12 §3)
        if (macrophage_trypanosoma(index) != -1)
        {
            return "macrófago com amastigotas no interior: não é saudável";
        }

        // o Ziehl-Neelsen e um modulo do scanner: com o item, a leitura do
        // macrofago revela o BAAR escondido, mesmo sem a estacao (Task 11)
        if (bacillus != -1
            && (agents[bacillus].layers > 0 || case_has_item(ITEM_ZIEHL)))
        {
            return "macrófago com BAAR no interior: não é saudável";
        }

        return "aliado: não é alvo · o tiro nele custa vitais";
    }

    if (species == SPECIES_CDIFF)
    {
        if (agents[index].misread)
        {
            snprintf(text, sizeof(text), "<r:Gram-> · leitura da estação: álcool demais · %s",
                agents[index].name);
            return text;
        }

        snprintf(text, sizeof(text), "<p:Gram+> · bacilo formador de esporo · %s",
            agents[index].name);
        return text;
    }

    if (species == SPECIES_CDIFF_SPORE)
    {
        return "esporo dormente · resiste ao antibiótico";
    }

    // casos 2 a 4 (Task 11)
    if (species == SPECIES_PLASMODIUM)
    {
        if (agents[index].stage == STAGE_GAMETOCYTE)
        {
            return "gametócito · a forma que o mosquito ingere";
        }

        if (agents[index].stage == STAGE_DORMANT)
        {
            return "hipnozoíto · dormente no fígado · só a <wR:Cura radical>";
        }

        if (agents[index].stage == STAGE_HIDDEN)
        {
            return "esquizonte · ciclo no sangue · o esquizonticida age nele";
        }

        return "merozoíto · parasita do sangue · o ciclo estoura a hemácia";
    }

    if (species == SPECIES_TRYPANOSOMA)
    {
        if (agents[index].stage == STAGE_HIDDEN)
        {
            return "ninho de amastigotas · a célula do músculo se rompe";
        }

        return "tripomastigota · não se divide no sangue";
    }

    if (species == SPECIES_MYCOBACTERIUM)
    {
        // antes do item, o Gram nao conclui: a TB e BAAR (spec §8.6)
        if (!case_has_item(ITEM_ZIEHL))
        {
            return "Gram inconclusivo · cora mal pelo Gram";
        }

        // o MDR so se revela na camada 2, depois do Ziehl (spec 01/12 §3)
        if (agents[index].mdr)
        {
            snprintf(text, sizeof(text), "BAAR multirresistente · %s",
                agents[index].name);
            return text;
        }

        snprintf(text, sizeof(text), "BAAR · álcool-ácido-resistente · %s",
            agents[index].name);
        return text;
    }

    if (species == SPECIES_VIRUS)
    {
        return "acelular: sem parede, ribossomos nem metabolismo próprios";
    }

    // o esporo pousado le como a levedura; a colonia lembra onde mirar (#229)
    if (species == SPECIES_YEAST || species == SPECIES_SPORE)
    {
        return "eucarionte · parede de quitina · membrana com ergosterol";
    }

    if (species == SPECIES_MOLD)
    {
        return "eucarionte · parede de quitina · corte a base da colônia";
    }

    // celula infectada: o ciclo do parasita, sem recomendar a ferramenta (#87)
    if (cell_virus(index) != -1)
    {
        int v = cell_virus(index);

        if (agents[v].species == SPECIES_PLASMODIUM)
        {
            return "esquizonte no sangue · o ciclo rompe a hemácia";
        }

        if (agents[v].species == SPECIES_TRYPANOSOMA)
        {
            return "ninho de amastigotas · o Ataque T destrói a célula";
        }

        if (agents[v].virus_state == VIRUS_ECLIPSE)
        {
            return "eclipse · o vírus fez cópias dentro da célula";
        }

        snprintf(text, sizeof(text), "lisogênico · %d s · o vírus espera dentro da célula",
            (int)ceilf(agents[v].lysogenic_timer));
        return text;
    }

    return "núcleo guarda o DNA · mitocôndrias · não atacar";
}

// segunda linha da camada 2: o que a celula e (#214)
// procarionte x eucarionte e o conteudo da linha; nenhuma recomendacao de arma
const char* layer_two_reason(int index)
{
    Species species = agents[index].species;

    if (species == SPECIES_MICROBIOTA)
    {
        return "procarionte · membro da microbiota: não atacar";
    }

    if (species == SPECIES_MACROPHAGE)
    {
        if (macrophage_trypanosoma(index) != -1)
        {
            return "eucarionte · o parasita vive dentro do macrófago";
        }

        return "eucarionte · célula de defesa do corpo: não atacar";
    }

    if (species == SPECIES_MYCOBACTERIUM)
    {
        // sem o Ziehl-Neelsen, o BAAR ainda nao foi revelado: nada de entregar
        // a resposta na sala 1, onde o Gram falha de proposito (spec §8.5)
        if (!case_has_item(ITEM_ZIEHL))
        {
            return "procarionte · sem núcleo: DNA solto no nucleoide";
        }

        return "procarionte · BAAR: parede com ácidos micólicos";
    }

    if (species_is_bacterium(species))
    {
        return "procarionte · sem núcleo: DNA solto no nucleoide";
    }

    if (species == SPECIES_PLASMODIUM)
    {
        if (agents[index].stage == STAGE_GAMETOCYTE)
        {
            // camada 2: o que a forma sexual significa, sem repetir a camada 1
            return "forma sexual: só a <wR:Cura radical> elimina";
        }

        return agents[index].stage == STAGE_DORMANT
            ? "eucarionte · dormente no fígado: a recaída da malária"
            : "eucarionte · parasita do sangue, não é bactéria";
    }

    if (species == SPECIES_TRYPANOSOMA)
    {
        return agents[index].stage == STAGE_HIDDEN
            ? "eucarionte · ninho no músculo: o coração sofre"
            : "eucarionte · flagelado no sangue, não é bactéria";
    }

    if (species == SPECIES_VIRUS)
    {
        return "só se multiplica dentro de uma célula";
    }

    if (cell_virus(index) != -1)
    {
        int v = cell_virus(index);

        if (agents[v].species == SPECIES_PLASMODIUM)
        {
            return "no ciclo a hemácia se rompe e solta merozoítos";
        }

        if (agents[v].species == SPECIES_TRYPANOSOMA)
        {
            return "o ninho se rompe e solta tripomastigotas";
        }

        return "no lítico a célula se rompe e solta novos vírus";
    }

    // o fungo tambem e eucarionte, mas nao e celula do corpo (FB-08b)
    if (species_is_fungus(species))
    {
        return "eucarionte: fungo, núcleo e parede de quitina";
    }

    return "eucarionte: tem núcleo, como as células do corpo";
}

// agente valido mais perto, -1 quando ninguem esta no alcance
int pick_target(float x, float y)
{
    int target = -1;
    int i;
    float best = 0;

    for (i = 0; i < agents_count; i++)
    {
        float dist;

        // agente neutralizado nao e candidato do scanner; o virus de dentro se
        // le pela celula (#87); o merozoito escondido some do scanner (02/12)
        if (!agents[i].active || virus_inside(i) || agents[i].hidden_timer > 0.0f)
        {
            continue;
        }

        dist = squared_distance(agents[i].x, agents[i].y, x, y);

        if (dist > SCAN_RANGE * SCAN_RANGE)
        {
            continue;
        }

        if (target == -1 || dist < best)
        {
            best = dist;
            target = i;
        }
    }

    return target;
}

// agente que o nanobo esta encostando, -1 quando nenhum
// contato e sobreposicao de circulos; a consulta e pura, quem trata o tempo e a #11
int touching_agent()
{
    float reach;
    int i;

    for (i = 0; i < agents_count; i++)
    {
        // agente neutralizado nao encosta mais no nanobo; a celula do paciente
        // nao fere o nanobo, entao nao conta como contato (#235); o virus de
        // dentro da celula tambem nao (#85)
        // o esporo pousado tambem nao fere ao toque (decisao do dono, 25/11)
        // o aliado nao e alvo e nao fere; o dormente espera a microbiota cair;
        // o macrofago (mesmo o infectado) e celula do corpo e nao fere ao toque
        if (!agents[i].active || agents[i].species == SPECIES_CELL
            || agents[i].species == SPECIES_MACROPHAGE || virus_inside(i)
            || agents[i].species == SPECIES_SPORE || agents[i].ally
            || agents[i].stage == STAGE_DORMANT || agents[i].hidden_timer > 0.0f)
        {
            continue;
        }

        reach = (float)PLAYER_RADIUS + agent_radius(i);

        if (squared_distance(agents[i].x, agents[i].y, player.x, player.y) <= reach * reach)
        {
            return i;
        }
    }

    return -1;
}

// um acerto valido no agente tira 1 de resistencia e neutraliza quando ela zera
// (#49); devolve true so no acerto que neutralizou, o evento unico que a #66 pontua
bool hit_agent(int index)
{
    if (index < 0 || index >= MAX_AGENTS)
    {
        return false;
    }

    // agente ja neutralizado nao leva mais acerto
    if (!agents[index].active)
    {
        return false;
    }

    // celula saudavel nao tem resistencia de combate: um acerto nunca a remove (#14)
    if (agents[index].species == SPECIES_CELL)
    {
        return false;
    }

    // dentro do biofilme a bacteria pede uma dose a mais, uma vez (#237);
    // a Reserva chega com a resistencia ja em 1 e nao passa por aqui
    if (species_is_bacterium(agents[index].species)
        && agents[index].resistance == BACTERIA_RESISTANCE && !agents[index].biofilm_extra
        && inside_hazard(HAZARD_BIOFILM, agents[index].x, agents[index].y))
    {
        agents[index].resistance = agents[index].resistance + 1;
        agents[index].biofilm_extra = true;
        set_feedback("o biofilme protege a bactéria: ela pede mais uma dose");
        bark_emit(BARK_BIOFILM);
    }

    agents[index].resistance = agents[index].resistance - 1;

    if (agents[index].resistance <= 0)
    {
        agents[index].active = false;
        agents[index].dose_timer = 0.0f;
        phase_kills = phase_kills + 1;

        // o HUD conta a sala atual, e a sala guarda os abates dela entre visitas
        if (level_current_room() >= 0 && level_current_room() < LEVEL_MAX_ROOMS)
        {
            room_kills[level_current_room()] = room_kills[level_current_room()] + 1;
        }

        // hipnozoito tratado (ou eliminado): nao volta como recaida (Task 11)
        if (agents[index].species == SPECIES_PLASMODIUM
            && agents[index].stage == STAGE_DORMANT && hypnozoites_alive > 0)
        {
            hypnozoites_alive = hypnozoites_alive - 1;
        }

        // a Gram- que se rompe solta o LPS da membrana externa: nuvem de endotoxina (#237)
        if (agents[index].species == SPECIES_GRAM_NEGATIVE)
        {
            spawn_hazard(HAZARD_ENDOTOXIN, agents[index].x, agents[index].y,
                ENDOTOXIN_RADIUS, ENDOTOXIN_TIME, -1);
            bark_emit(BARK_ENDOTOXIN);
        }

        // o acerto que neutralizou e o unico evento que pontua (#66); o esporo
        // conta como ameaca eliminada, mas nao da pontos (decisao do dono, 25/11);
        // a colonia germinada, a filha da divisao e o broto de levedura tambem nao
        // (27/11); so o virus da rajada, nascido depois dos iniciais, continua valendo
        // o combo do 3.0 multiplica os pontos ate x4 (spec 4.4)
        last_kill_pts = 0;
        if (!agents[index].ally && agents[index].species != SPECIES_SPORE
            && agents[index].species != SPECIES_CDIFF_SPORE
            && (index < agents_initial() || agents[index].species == SPECIES_VIRUS))
        {
            last_kill_pts = score_add_kill(SCORE_PER_THREAT);
        }

        run_progress.neutralized = run_progress.neutralized + 1;

        // relatorio da TB: quantos bacilos multirresistentes caíram (02/12)
        if (agents[index].mdr)
        {
            progress.mdr_treated = progress.mdr_treated + 1;
        }

        return true;
    }

    // primeira dose numa bacteria: liga o prazo da segunda (#215)
    if (species_is_bacterium(agents[index].species))
    {
        agents[index].dose_timer = (float)INCOMPLETE_TIME;
    }

    return false;
}

// dano de contato: no primeiro orgao do caso e mais leve, para o jogador lento
// aprender a sala sem morrer; nos outros orgaos pesa 20% a mais (02/12)
static float contact_damage_amount(void)
{
    return first_organ_of_case()
        ? CONTACT_DAMAGE * CONTACT_FIRST_ORGAN : CONTACT_DAMAGE * CONTACT_LATER_ORGAN;
}

// tipo de ameaca do orgao atual, para o aviso de tiro na celula do paciente
// (02/12): o texto cita o paciente do caso e a ameaca da fase, nao so bacteria
static const char* organ_threat_reason(void)
{
    if (phase_has_fungi())
    {
        return "fungo";
    }

    if (phase_has_viruses())
    {
        return "vírus";
    }

    if (phase_index == 6 || phase_index == 9)
    {
        return "bacilo";
    }

    if (phase_index >= 4 && phase_index <= 8)
    {
        return "protozoário";
    }

    return "bactéria";
}

// dano na integridade do nanobo, respeitando a invulnerabilidade da #11;
// devolve se o dano aconteceu (#218, #234)
static bool damage_player(float amount)
{
    if (player.health <= 0)
    {
        return false;
    }

    if (invulnerability_timer > 0.0)
    {
        return false;
    }

    player.health = player.health - amount;

    if (player.health < 0.0f)
    {
        player.health = 0.0f;
    }

    // no primeiro orgao do caso o respiro depois de um dano e maior, para o
    // jogador lento nao morrer parado na sala de combate (02/12)
    invulnerability_timer = first_organ_of_case()
        ? (double)INVULNERABILITY_TIME * INVULNERABILITY_FIRST_ORGAN
        : (double)INVULNERABILITY_TIME;
    emit_sfx(SFX_EVENT_DAMAGE);

    return true;
}

// guarda a mensagem da decisao que acabou de acontecer, sem mexer em nenhum estado (#178)
static void set_feedback(const char* text)
{
    feedback = text;
    feedback_timer = FEEDBACK_TIME;
}

// as salas (dungeon.c) avisam pelo mesmo feedback (D8a); com uma mensagem na
// tela, o aviso espera ela sair, para nao apagar o que a decisao ensinou
void show_feedback(const char* text)
{
    if (feedback == NULL)
    {
        set_feedback(text);
    }
    else
    {
        feedback_next = text;
    }
}

// mensagem atual, NULL quando o tempo dela ja passou (#178)
const char* feedback_text()
{
    return feedback;
}

// sair da fase zera o aviso e o que esperava a vez: a tela seguinte nao herda
// a placa da sala (QA de 01/12)
void feedback_clear(void)
{
    feedback = NULL;
    feedback_next = NULL;
    feedback_timer = 0.0;
}

// cards da run: cada um aparece uma vez por partida, na ordem em que acontece (#222)
static bool card_shown[CARD_COUNT];
static bool card_waiting[CARD_COUNT];

// numero da anotacao na ordem em que abre na partida; interludio fica em 0
static int card_note[CARD_COUNT];
static int card_notes_given;

// interludio no hospital: vem antes das anotacoes e nao leva numero (D8c)
static bool card_is_interlude(int card)
{
    return card == CARD_INTERLUDE_2 || card == CARD_INTERLUDE_3
        || card == CARD_INTERLUDE_2_LATE || card == CARD_INTERLUDE_3_EARLY;
}

// id fixo do conceito no fichario: o numero da anotacao nao depende da ordem
// de descoberta (o import v1 do diario usa a mesma tabela: enum 2..10 -> 1..9)
int card_concept_number(ConceptCard card)
{
    if (card == CARD_GRAM)
    {
        return 1;
    }

    if (card == CARD_RESISTANCE)
    {
        return 2;
    }

    if (card == CARD_FLAGELLUM)
    {
        return 3;
    }

    if (card == CARD_BIOFILM)
    {
        return 4;
    }

    if (card == CARD_ENDOTOXIN)
    {
        return 5;
    }

    if (card == CARD_VIRUS)
    {
        return 6;
    }

    if (card == CARD_CYCLE)
    {
        return 7;
    }

    if (card == CARD_WEAKENED)
    {
        return 8;
    }

    if (card == CARD_FUNGUS)
    {
        return 9;
    }

    return 0;
}

static void queue_card(ConceptCard card)
{
    char id[CONVERSATION_ID_SIZE];
    int concept;

    if (card_shown[card])
    {
        return;
    }

    card_shown[card] = true;

    // o card espera a vez e congela a partida ate ser lido (contrato §1.7);
    // sem esta linha ele nasce marcado como ja mostrado e nunca aparece
    card_waiting[card] = true;

    // o card congela a partida ate ser lido (contrato §1.7, 02/12); a fila
    // toca na vez e o fichario registra a pagina pelo id do conceito
    if (!card_is_interlude(card))
    {
        card_notes_given = card_notes_given + 1;
        card_note[card] = card_notes_given;

        // o cabecalho usa a ordem de descoberta, mas o id e o do conceito;
        // o card ja mostra o texto, entao ele nao abre a conversa de novo
        concept = card_concept_number(card);

        if (concept > 0)
        {
            snprintf(id, sizeof(id), "anotacao_%d", concept);
            codex_hear(id);
        }
    }

    bark_emit(BARK_CARD);
}

// QA de 02/12: poe um card na fila para os testes de t3 sem depender de uma
// leitura no mundo; a fila nao abre na hora, entao o teste ve o card esperar
void qa_queue_card(ConceptCard card)
{
    if (card < 0 || card >= CARD_COUNT)
    {
        return;
    }

    queue_card(card);
}

// a sala esta em combate? a mesma definicao que segura as conversas (contrato
// §9.2); a fase concluida ja nao e combate, mesmo com a sala travada no ultimo
// quadro (02/12)
static bool room_in_combat(void)
{
    return level_room_locked(level_current_room()) && !phase_completed();
}

ConceptCard pending_card(void)
{
    int i;

    // o interludio passa na frente: os da rota trocada ficam no fim do enum
    for (i = 0; i < CARD_COUNT; i++)
    {
        if (card_waiting[i] && card_is_interlude(i))
        {
            return (ConceptCard)i;
        }
    }

    // a anotacao espera a sala sair do combate (02/12): ela nao congela a
    // partida no meio de uma luta; a fila abre uma por vez assim que a sala cai
    if (room_in_combat())
    {
        return CARD_NONE;
    }

    for (i = 0; i < CARD_COUNT; i++)
    {
        if (card_waiting[i])
        {
            // a anotacao ganha o numero ao virar a da vez, na ordem em que aparece
            if (card_note[i] == 0)
            {
                card_notes_given = card_notes_given + 1;
                card_note[i] = card_notes_given;
            }

            return (ConceptCard)i;
        }
    }

    return CARD_NONE;
}

// numero da anotacao: 0 para interludio ou para a que ainda nao abriu
int card_note_number(ConceptCard card)
{
    if (card < 0 || card >= CARD_COUNT || card_is_interlude(card))
    {
        return 0;
    }

    return card_note[card];
}

void dismiss_card(void)
{
    ConceptCard card = pending_card();

    if (card != CARD_NONE)
    {
        card_waiting[card] = false;

        // lido: fica no diario do menu (D8f)
        diary_unlock(card);
    }
}

// caixa de dialogo: so logica, o main desenha e le o toque
void dialog_open(DialogState* d, int pages, const int page_chars[4])
{
    int i;

    // de 1 a DIALOG_MAX_PAGES paginas: fora disso o indice sairia do vetor
    if (pages < 1)
    {
        pages = 1;
    }
    else if (pages > DIALOG_MAX_PAGES)
    {
        pages = DIALOG_MAX_PAGES;
    }

    d->pages = pages;
    d->page = 0;
    d->shown = 0.0f;
    d->page_age = 0.0f;
    d->open = true;

    for (i = 0; i < DIALOG_MAX_PAGES; i++)
    {
        d->page_chars[i] = page_chars[i];
    }
}

void dialog_tick(DialogState* d, float dt)
{
    float total = (float)d->page_chars[d->page];

    d->shown = d->shown + DIALOG_CHARS_PER_SECOND * dt;

    if (d->shown > total)
    {
        d->shown = total;
    }

    d->page_age = d->page_age + dt;
}

bool dialog_page_complete(const DialogState* d)
{
    return d->shown >= (float)d->page_chars[d->page];
}

bool dialog_last_page(const DialogState* d)
{
    return d->page >= d->pages - 1;
}

void dialog_press(DialogState* d)
{
    if (d->page_age < DIALOG_DEBOUNCE)
    {
        return;
    }

    if (!dialog_page_complete(d))
    {
        d->shown = (float)d->page_chars[d->page];
    }
    else if (!dialog_last_page(d))
    {
        d->page = d->page + 1;
        d->shown = 0.0f;
        d->page_age = 0.0f;
    }
    else
    {
        d->open = false;
    }
}

// indice do membro da fase que originou o agente, pelo id estavel da composicao
static int agent_member_index(int index)
{
    int m;

    for (m = 0; m < phases[phase_index].count; m++)
    {
        if (phases[phase_index].members[m].id == agents[index].id)
        {
            return m;
        }
    }

    return -1;
}

// agente inicial que sai de cena sem identificacao sai da meta do bonus (#86, #88)
static void exclude_from_goal(int index)
{
    int member;

    if (index < 0 || index >= agents_initial() || agents[index].identified)
    {
        return;
    }

    member = agent_member_index(index);

    if (member >= 0 && member < 32)
    {
        bonus_excluded_mask = bonus_excluded_mask | (1u << member);
    }
}

// Lise: a celula infectada sai de cena sem romper; o virus de dentro vai junto
// e conta como ameaca eliminada; o paciente perde LYSE_VITALS (#88)
static void lyse_cell(int cell, int v, Laser laser)
{
    exclude_from_goal(cell);
    exclude_from_goal(v);
    hit_agent(v);
    agents[cell].active = false;
    patient_vitals = fmaxf(patient_vitals - LYSE_VITALS, 0.0f);
    progress.correct_decisions = progress.correct_decisions + 1;
    progress.cells_lysed = progress.cells_lysed + 1;
    emit_sfx_at(SFX_EVENT_NEUTRALIZED, agents[cell].x, agents[cell].y);

    if (laser == LASER_SCHIZONTICIDE)
    {
        set_feedback("esquizonticida: a célula infectada saiu sem romper: <x:-5 vitais>");
    }
    else
    {
        set_feedback("<wT:Ataque T>: a célula infectada saiu sem romper: <x:-5 vitais>");
    }
}

// tratamento combinado (TB): quatro doses com intervalo minimo de 1,5 s; a
// pausa de 6 s (update_dose) torna o bacilo resistente e so a Reserva o elimina
static void tb_combined_hit(int index)
{
    Agent* a = &agents[index];

    if (a->resistant)
    {
        set_feedback("bacilo resistente: o combinado não age mais; use a <wS:Reserva>");
        emit_sfx_at(SFX_EVENT_WRONG, a->x, a->y);
        return;
    }

    // ainda dentro dos 1,5 s da dose anterior: a dose nao conta
    if (a->doses_taken > 0 && TB_DOSE_DEADLINE - a->dose_timer < TB_DOSE_INTERVAL)
    {
        set_feedback("espere 1,5 s entre as doses do tratamento combinado");
        emit_sfx_at(SFX_EVENT_WRONG, a->x, a->y);
        return;
    }

    a->doses_needed = a->mdr ? MDR_DOSES : MYCOBACTERIUM_DOSES;
    a->doses_taken = a->doses_taken + 1;
    progress.correct_decisions = progress.correct_decisions + 1;

    if (agent_untouched(index))
    {
        combo_register(true);
    }

    emit_sfx_at(SFX_EVENT_HIT, a->x, a->y);

    if (hit_agent(index))
    {
        progress.treatments_completed = progress.treatments_completed + 1;
        set_feedback("tratamento combinado completo: o bacilo de Koch caiu");
        return;
    }

    {
        char text[96];

        snprintf(text, sizeof(text), "dose %d de %d do tratamento combinado",
            a->doses_taken, a->doses_needed);
        set_feedback(text);
    }
}

// anticorpos e Lise (#88): a Neutralizacao prende o virus livre e nao fere a
// celula; a Lise tira a celula infectada ja lida, antes de ela romper
static void virus_tool_hit(Laser laser, int j)
{
    int v = agents[j].species == SPECIES_CELL ? cell_virus(j) : -1;

    // Ataque T no macrofago: o infectado do Chagas leva as amastigotas de dentro
    // (spec 01/12 §3); o que carrega BAAR solta os bacilos; o saudavel custa
    // vitais e morre como qualquer aliado (spec §8.5, Task 11)
    if (laser == LASER_LYSE && agents[j].species == SPECIES_MACROPHAGE)
    {
        int parasite = macrophage_trypanosoma(j);
        int bacillus = macrophage_bacillus(j);

        if (parasite != -1)
        {
            // o remedio age nas amastigotas; a celula que as guardava sai de
            // cena, como na celula infectada (lyse_cell)
            progress.correct_decisions = progress.correct_decisions + 1;
            combo_register(true);
            hit_agent(parasite);
            agents[j].active = false;
            patient_vitals = fmaxf(patient_vitals - LYSE_VITALS, 0.0f);
            emit_sfx_at(SFX_EVENT_NEUTRALIZED, agents[j].x, agents[j].y);
            set_feedback("macrófago infectado destruído: <x:-5 vitais>");
        }
        // o certo e o macrofago que carrega o BAAR; o saudavel custa vitais
        else if (bacillus != -1)
        {
            progress.correct_decisions = progress.correct_decisions + 1;
            combo_register(true);
            release_macrophage_bacilli(j);
            agents[j].active = false;
            emit_sfx_at(SFX_EVENT_NEUTRALIZED, agents[j].x, agents[j].y);
            set_feedback("macrófago com BAAR destruído: os bacilos saíram livres");
        }
        else
        {
            progress.wrong_decisions = progress.wrong_decisions + 1;
            combo_register(false);
            patient_vitals = fmaxf(patient_vitals - CELL_SHOT_VITALS, 0.0f);
            agents[j].active = false;
            emit_sfx_at(SFX_EVENT_WRONG, agents[j].x, agents[j].y);
            set_feedback("você destruiu um macrófago saudável: <x:-15 vitais>");
            bark_emit(BARK_ALLY_HIT);
        }

        return;
    }

    if (laser == LASER_NEUTRALIZE)
    {
        if (agents[j].species == SPECIES_VIRUS)
        {
            progress.correct_decisions = progress.correct_decisions + 1;
            progress.viruses_neutralized = progress.viruses_neutralized + 1;
            combo_register(true);
            hit_agent(j);
            queue_card(CARD_VIRUS);
            emit_sfx_at(SFX_EVENT_NEUTRALIZED, agents[j].x, agents[j].y);
            set_feedback("anticorpos prenderam o vírus: <g:+10 pontos>");
        }
        else if (v != -1)
        {
            progress.wrong_decisions = progress.wrong_decisions + 1;
            progress.antibody_on_cell = progress.antibody_on_cell + 1;
            combo_register(false);
            emit_sfx_at(SFX_EVENT_WRONG, agents[j].x, agents[j].y);
            set_feedback("o vírus está dentro da célula: use o <wT:Ataque T>");
            bark_emit(BARK_WRONG_WEAPON);
        }
        else
        {
            progress.antibody_on_cell = progress.antibody_on_cell + 1;
            combo_register(false);
            emit_sfx_at(SFX_EVENT_WRONG, agents[j].x, agents[j].y);
            set_feedback("anticorpos não se prendem à célula do paciente");
            bark_emit(BARK_WRONG_WEAPON);
        }

        return;
    }

    if (v != -1 && agents[j].layers > 0)
    {
        combo_register(true);
        lyse_cell(j, v, laser);
        return;
    }

    // a sala das celulas escondidas cobra a carga em celula saudavel (Task 9)
    {
        bool hidden_cost = false;

        if (laser == LASER_LYSE && agents[j].species == SPECIES_CELL)
        {
            hidden_cost = puzzle_lyse_hit(j);
        }

        combo_register(false);
        emit_sfx_at(SFX_EVENT_WRONG, agents[j].x, agents[j].y);
        bark_emit(BARK_WRONG_WEAPON);

        // o custo da sala escondida e a mensagem da vez; o aviso generico nao
        // pode apagar o -15 vitais (Task 9, fix round 1)
        if (hidden_cost)
        {
            return;
        }
    }

    if (v != -1)
    {
        // a mensagem acompanha a arma do caso: o Esquizonticida nao e o Ataque T
        set_feedback(laser == LASER_SCHIZONTICIDE
            ? "leia a célula antes de usar."
            : "leia a célula antes do <wT:Ataque T>");
    }
    else if (agents[j].species == SPECIES_VIRUS)
    {
        progress.wrong_decisions = progress.wrong_decisions + 1;
        set_feedback("o <wT:Ataque T> age na célula infectada, não no vírus livre");
    }
    else if (laser == LASER_SCHIZONTICIDE)
    {
        set_feedback("o esquizonticida só age na célula infectada");
    }
    else
    {
        set_feedback("o <wT:Ataque T> só age em célula infectada");
    }
}

// tiro que toca a hifa e nao a base: a Perfuracao corta o segmento da ponta,
// sem pontos; antibiotico na hifa e a quitina de novo, como no corpo (#229)
static void hit_hypha(int p)
{
    int k = 0;
    int m = hypha_touching(projectiles[p].x, projectiles[p].y, (float)PROJECTILE_RADIUS, &k);
    float sx;
    float sy;

    if (m == -1)
    {
        return;
    }

    hypha_segment(m, k, &sx, &sy);
    projectiles[p].active = false;

    // levar tiro na hifa tambem acorda a colonia
    if (agents[m].ai_state == AI_WANDER)
    {
        agents[m].ai_state = AI_ALERT;
        agents[m].lost_timer = 0.0f;
    }

    // Perfuracao e Bisturi cortam a ponta da hifa; o corte nao e uma decisao
    // de combate e nao sobe o combo (task 6, fix 1)
    if (projectiles[p].laser == LASER_PERFORATE
        || projectiles[p].laser == LASER_SCALPEL)
    {
        agents[m].hypha_len = agents[m].hypha_len - 1;
        emit_sfx_at(SFX_EVENT_HIT, sx, sy);
        set_feedback("corte a base da colônia");
        return;
    }

    progress.wrong_decisions = progress.wrong_decisions + 1;
    progress.antibiotic_on_fungus = progress.antibiotic_on_fungus + 1;
    combo_register(false);
    queue_card(CARD_FUNGUS);
    fire_lock_timer = FIRE_LOCK_TIME;
    emit_sfx_at(SFX_EVENT_WRONG, sx, sy);
    set_feedback("a parede do fungo é de quitina: antibiótico não age");
    bark_emit(BARK_NO_EFFECT);
}

// Bisturi num TILE_CUTTABLE: a fibrina/coagulo vira chao (contrato level_cut,
// task 6 fix 1); sem salas (mundo de faixas) nao ha tile e nada acontece
static bool cut_tile(int p)
{
    float x = projectiles[p].x;
    float y = projectiles[p].y;
    int room;
    int row;
    int col;

    if (level_tile_at(x, y) != TILE_CUTTABLE)
    {
        return false;
    }

    room = level_room_at(x, y);

    if (room < 0)
    {
        return false;
    }

    col = (int)((x - level_room_origin_x(room)) / (float)TILE);
    row = (int)((y - level_room_origin_y(room)) / (float)TILE);

    if (col < 0 || col >= ROOM_COLS || row < 0 || row >= ROOM_ROWS)
    {
        return false;
    }

    level_cut(room, row, col);
    projectiles[p].active = false;
    emit_sfx_at(SFX_EVENT_HIT, x, y);
    set_feedback("o <wR:Bisturi> cortou a fibrina");
    return true;
}

// alerta compartilhado: o atingido acorda os da mesma especie perto dele;
// respeita a calma do comeco, a bacteria segurada e o virus dentro da celula
static void alert_kin(int index)
{
    int k;
    float x = agents[index].x;
    float y = agents[index].y;

    if (match_time < AI_GRACE_TIME)
    {
        return;
    }

    for (k = 0; k < agents_count; k++)
    {
        if (k == index || !agents[k].active || virus_inside(k)
            || agents[k].species != agents[index].species
            || agents[k].ai_state != AI_WANDER)
        {
            continue;
        }

        if (squared_distance(x, y, agents[k].x, agents[k].y) <= SHARED_ALERT_RANGE * SHARED_ALERT_RANGE)
        {
            agents[k].ai_state = AI_ALERT;
            agents[k].lost_timer = 0.0f;
        }
    }
}

// credita a uma arma os acertos e erros que os contadores ganharam desde o
// valor guardado (a roda usa isso para a linha do mecanismo)
static void wheel_hint_credit(Laser laser, int correct_before, int wrong_before)
{
    int k;

    if (laser == LASER_NONE)
    {
        return;
    }

    for (k = correct_before; k < progress.correct_decisions; k++)
    {
        wheel_hint_record(laser, true);
    }

    for (k = wrong_before; k < progress.wrong_decisions; k++)
    {
        wheel_hint_record(laser, false);
    }
}

// um projetil contra os agentes: o primeiro que cruzar leva o acerto e o projetil some (#49)
static void hit_projectiles()
{
    int i;
    int j;
    float reach;
    ShotEffect effect;
    static char cell_hit_text[128];
    Laser credit_laser = LASER_NONE;
    int credit_correct = progress.correct_decisions;
    int credit_wrong = progress.wrong_decisions;

    for (i = 0; i < MAX_PROJECTILES; i++)
    {
        // o que mudou nos contadores desde o projetil anterior e dele: a linha
        // do mecanismo da roda credita acerto e erro a arma que o causou
        wheel_hint_credit(credit_laser, credit_correct, credit_wrong);
        credit_laser = projectiles[i].active ? projectiles[i].laser : LASER_NONE;
        credit_correct = progress.correct_decisions;
        credit_wrong = progress.wrong_decisions;

        if (!projectiles[i].active)
        {
            continue;
        }

        // o chefe da sala leva o tiro antes dos agentes (Task 7)
        if (boss_hit(projectiles[i].laser, projectiles[i].x, projectiles[i].y))
        {
            projectiles[i].active = false;
            continue;
        }

        for (j = 0; j < agents_count; j++)
        {
            // o virus de dentro da celula nao leva tiro: quem leva e a celula (#88);
            // o merozoito escondido tambem nao (02/12)
            if (!agents[j].active || virus_inside(j) || agents[j].hidden_timer > 0.0f)
            {
                continue;
            }

            reach = (float)PROJECTILE_RADIUS + agent_radius(j);

            if (squared_distance(projectiles[i].x, projectiles[i].y, agents[j].x, agents[j].y) > reach * reach)
            {
                continue;
            }

            // a muralha do granuloma (Task 8): o Ataque T no macrofago com
            // bacilo e consumido pelo chefe; o macrofago saudavel segue a
            // regra de aliado e cobra os vitais
            if (boss_agent_hit(j, projectiles[i].laser))
            {
                projectiles[i].active = false;
                break;
            }

            // o ninho do interceptar fica no centro da celula: o tiro nele tem
            // prioridade sobre a celula que o cobre (Task 9, fix round 1)
            if (agents[j].species == SPECIES_CELL)
            {
                int nest = puzzle_intercept_nest_on_cell(j);

                if (nest != -1)
                {
                    j = nest;
                }
            }

            // o combinado da TB alcanca o bacilo escondido no macrofago: o
            // tratamento age no BAAR, nao no aliado que o guarda (Task 11)
            if (agents[j].species == SPECIES_MACROPHAGE
                && projectiles[i].laser == LASER_COMBINED)
            {
                int bacillus = macrophage_bacillus(j);

                if (bacillus != -1)
                {
                    j = bacillus;
                }
            }

            // a tabela de items.c decide o efeito da arma nesta especie e estagio
            // (dose, eliminacao, corte ou nada); a resistencia do tratamento
            // incompleto ja entra nela (spec 6.1)
            effect = laser_effect(projectiles[i].laser, agents[j].species, agents[j].stage,
                agents[j].resistant);

            // tiro num invasor sem leitura: a dica do scan volta, presa a ele (#219);
            // aliado e esporo dormente nao sao alvo de combate
            if (!agents[j].ally && agents[j].stage != STAGE_DORMANT
                && agents[j].species != SPECIES_CELL && agents[j].layers == 0)
            {
                hint_target = j;
            }

            // levar tiro acorda o invasor que vagava (#235)
            if (!agents[j].ally && agents[j].stage != STAGE_DORMANT
                && agents[j].species != SPECIES_CELL && agents[j].ai_state == AI_WANDER)
            {
                agents[j].ai_state = AI_ALERT;
                agents[j].lost_timer = 0.0f;
            }

            if (!agents[j].ally && agents[j].stage != STAGE_DORMANT
                && agents[j].species != SPECIES_CELL)
            {
                alert_kin(j);
            }

            // Fase 2: anticorpos e Lise tem regra propria (#88); o
            // esquizonticida trata a hemacia infectada, dentro ou fora do
            // ciclo sincronizado (Task 9, Task 11)
            if (projectiles[i].laser == LASER_NEUTRALIZE || projectiles[i].laser == LASER_LYSE
                || (projectiles[i].laser == LASER_SCHIZONTICIDE
                    && agents[j].species == SPECIES_CELL && cell_virus(j) != -1))
            {
                virus_tool_hit(projectiles[i].laser, j);
            }
            // atacar a celula do paciente com antibiotico custa vitais do paciente;
            // a integridade do nanobo nao muda (#14, #234)
            else if (agents[j].species == SPECIES_CELL)
            {
                const CaseInfo* info = &cases[current_case()];

                progress.cell_attacks = progress.cell_attacks + 1;
                combo_register(false);
                patient_vitals = fmaxf(patient_vitals - CELL_SHOT_VITALS, 0.0f);
                emit_sfx_at(SFX_EVENT_WRONG, agents[j].x, agents[j].y);
                // o aviso nomeia o paciente do caso e a ameaca do orgao (02/12)
                snprintf(cell_hit_text, sizeof(cell_hit_text),
                    "você <x:feriu> uma célula d%s %s: é célula do corpo, não é %s",
                    info->article, info->first_name, organ_threat_reason());
                set_feedback(cell_hit_text);

                bark_emit(BARK_WRONG_WEAPON);
            }
            // gametócito: só a Cura radical o elimina; as outras armas dão o
            // aviso padrão (spec 01/12 §3). O Radical cai na tabela (EFFECT_KILL)
            else if (agents[j].species == SPECIES_PLASMODIUM
                && agents[j].stage == STAGE_GAMETOCYTE && effect == EFFECT_NONE)
            {
                progress.wrong_decisions = progress.wrong_decisions + 1;
                combo_register(false);
                emit_sfx_at(SFX_EVENT_WRONG, agents[j].x, agents[j].y);
                set_feedback("essa arma não age aqui");
                bark_emit(BARK_NO_EFFECT);
            }
            // macrófago (saudável ou infectado): o tiro que não é o Ataque T
            // custa vitais, como hoje; o infectado só cai pelo Ataque T, que o
            // virus_tool_hit trata acima (spec 01/12 §3)
            else if (agents[j].species == SPECIES_MACROPHAGE)
            {
                // o Espectro estreito atravessa o aliado, como antes (spec 6.1)
                if (projectiles[i].laser == LASER_NARROW && agents[j].ally)
                {
                    continue;
                }

                progress.wrong_decisions = progress.wrong_decisions + 1;
                combo_register(false);
                patient_vitals = fmaxf(patient_vitals - CELL_SHOT_VITALS, 0.0f);
                bark_emit(BARK_ALLY_HIT);
                emit_sfx_at(SFX_EVENT_WRONG, agents[j].x, agents[j].y);
                set_feedback("você <x:feriu> um macrófago: <x:-15 vitais>");
            }
            // aliado: nao e alvo, mas o tiro nele custa como o tiro numa celula
            // (-15 vitais); o Espectro estreito atravessa, que e a vantagem dele
            // (spec 6.1, 8.1)
            else if (agents[j].ally)
            {
                if (projectiles[i].laser == LASER_NARROW)
                {
                    continue;
                }

                progress.wrong_decisions = progress.wrong_decisions + 1;
                combo_register(false);
                patient_vitals = fmaxf(patient_vitals - CELL_SHOT_VITALS, 0.0f);
                bark_emit(BARK_ALLY_HIT);
                emit_sfx_at(SFX_EVENT_WRONG, agents[j].x, agents[j].y);
                set_feedback("você <x:feriu> um aliado: <x:-15 vitais>");

                if (effect == EFFECT_KILL)
                {
                    // macrofago morto solta os bacilos que guardava
                    release_macrophage_bacilli(j);
                    agents[j].active = false;
                }
            }
            else if (projectiles[i].laser == LASER_RESERVE
                && species_is_bacterium(agents[j].species))
            {
                bool was_resistant = agents[j].resistant;

                // o relatorio separa a Reserva bem usada da gasta numa comum (#223)
                if (was_resistant)
                {
                    progress.reserve_on_resistant = progress.reserve_on_resistant + 1;
                }
                else
                {
                    progress.reserve_on_common = progress.reserve_on_common + 1;
                }

                // Reserva: uma dose elimina qualquer bacteria, resistente ou nao;
                // gasta numa comum, o feedback lembra o uso racional (#216)
                progress.correct_decisions = progress.correct_decisions + 1;

                // a Reserva bem usada na resistente e decisao certa; na comum e
                // desperdicio e nao sobe o combo (spec 4.4, task 6 fix 1)
                if (was_resistant)
                {
                    combo_register(true);
                }

                agents[j].resistance = 1;
                hit_agent(j);
                emit_sfx_at(SFX_EVENT_NEUTRALIZED, agents[j].x, agents[j].y);

                if (was_resistant)
                {
                    // filha da divisao nao pontua (27/11): o feedback nao promete pontos
                    if (j >= agents_initial())
                    {
                        set_feedback("a <wS:Reserva> eliminou a resistente: sem pontos");
                    }
                    else
                    {
                        set_feedback("a <wS:Reserva> eliminou a resistente: <g:+10 pontos>");
                    }
                }
                else
                {
                    set_feedback("<wS:Reserva> numa bactéria comum: guarde para a resistente");
                    bark_emit(BARK_NO_EFFECT);
                }
            }
            // tratamento combinado da TB: serie de quatro doses espacadas
            else if (projectiles[i].laser == LASER_COMBINED
                && agents[j].species == SPECIES_MYCOBACTERIUM)
            {
                tb_combined_hit(j);
            }
            else if (agents[j].resistant && species_is_bacterium(agents[j].species)
                && laser_effect(projectiles[i].laser, agents[j].species, agents[j].stage,
                    false) == EFFECT_DOSE)
            {
                // resistente: o antibiotico do tratamento incompleto nao age mais (#215)
                combo_register(false);
                emit_sfx_at(SFX_EVENT_WRONG, agents[j].x, agents[j].y);

                if (agents[j].species == SPECIES_GRAM_POSITIVE
                    || agents[j].species == SPECIES_CDIFF)
                {
                    set_feedback("<x:resistente> à <wR:Ruptura>: use a <wS:Reserva>");
                }
                else
                {
                    set_feedback("<x:resistente> à <wD:Dissolução>: use a <wS:Reserva>");
                }

                bark_emit(BARK_RESISTANT);
            }
            // Bisturi no bolor: corta um segmento da hifa, sem a trava do
            // antibiotico errado e sem subir o combo (spec 6.1, fix 1)
            else if (effect == EFFECT_CUT)
            {
                if (agents[j].hypha_len > 0)
                {
                    agents[j].hypha_len = agents[j].hypha_len - 1;
                    set_feedback("corte a base da colônia");
                }
                else
                {
                    set_feedback("o <wR:Bisturi> só corta hifa e fibrina");
                }

                emit_sfx_at(SFX_EVENT_HIT, agents[j].x, agents[j].y);
            }
            else if (effect == EFFECT_DOSE || effect == EFFECT_KILL)
            {
                progress.correct_decisions = progress.correct_decisions + 1;

                // o combo so sobe no primeiro tiro do agente: a segunda dose do
                // mesmo tratamento nao e uma decisao nova (spec 4.4)
                if (agent_untouched(j))
                {
                    combo_register(true);
                }

                // um efeito de eliminação (Cura radical no hipnozoíto, Ataque T no
                // macrófago) nao espera a segunda dose
                if (effect == EFFECT_KILL)
                {
                    agents[j].resistance = 1;
                }

                if (hit_agent(j))
                {
                    emit_sfx_at(SFX_EVENT_NEUTRALIZED, agents[j].x, agents[j].y);

                    // duas doses do antibiotico certo: tratamento completo (#223)
                    if (agents[j].species != SPECIES_VIRUS)
                    {
                        progress.treatments_completed = progress.treatments_completed + 1;
                    }

                    // o relatorio da Fase 3 conta levedura e colonia eliminadas (#232)
                    if (agents[j].species == SPECIES_YEAST)
                    {
                        progress.yeasts_eliminated = progress.yeasts_eliminated + 1;
                    }
                    else if (agents[j].species == SPECIES_MOLD)
                    {
                        progress.molds_eliminated = progress.molds_eliminated + 1;
                    }

                    // o esporo nao da pontos: o feedback nao promete nada (25/11)
                    if (agents[j].species == SPECIES_SPORE)
                    {
                        set_feedback("esporo destruído");
                    }
                    // a colonia germinada tambem nao da pontos (25/11)
                    else if (agents[j].species == SPECIES_MOLD && j >= agents_initial())
                    {
                        set_feedback("colônia germinada destruída: sem pontos");
                    }
                    // filha da divisao, broto de levedura e parasita que o chefe
                    // ou o estouro soltou tambem nao pontuam (27/11, Task 11)
                    else if (j >= agents_initial()
                        && (species_is_bacterium(agents[j].species)
                            || agents[j].species == SPECIES_PLASMODIUM
                            || agents[j].species == SPECIES_TRYPANOSOMA))
                    {
                        set_feedback("filha eliminada: sem pontos");
                    }
                    else if (agents[j].species == SPECIES_YEAST && j >= agents_initial())
                    {
                        set_feedback("broto eliminado: sem pontos");
                    }
                    // sem identificacao a ameaca inicial sai da cena e o bonus de 9/9 fica
                    // impossivel; filhas e brotos nao contam para o bonus
                    else if (agents[j].identified || j >= agents_initial())
                    {
                        set_feedback("ameaça <g:eliminada>: <g:+10 pontos>");
                    }
                    else
                    {
                        set_feedback("<g:eliminada> sem identificar: o bônus de 9/9 se perdeu");
                    }
                }
                else
                {
                    // primeira dose: o anel do prazo comeca a esvaziar (#215)
                    emit_sfx_at(SFX_EVENT_HIT, agents[j].x, agents[j].y);

                    // a levedura diz quantas doses faltam: 2 ou 1
                    if (agents[j].species == SPECIES_YEAST && agents[j].resistance >= 2)
                    {
                        set_feedback("cápsula enfraquecida: faltam 2 doses");
                    }
                    else if (agents[j].species == SPECIES_YEAST)
                    {
                        set_feedback("cápsula enfraquecida: falta 1 dose");
                    }
                    else
                    {
                        set_feedback("primeira dose: complete o tratamento");
                    }
                }
            }
            else
            {
                progress.wrong_decisions = progress.wrong_decisions + 1;
                combo_register(false);

                // antibiotico errado nao muda a bacteria: nem dose, nem resistencia;
                // o custo e a trava do disparo (#215)
                fire_lock_timer = FIRE_LOCK_TIME;
                emit_sfx_at(SFX_EVENT_WRONG, agents[j].x, agents[j].y);

                // o Bisturi nao e remedio: nao entra no aviso de antibiotico no
                // fungo; tenta cortar hifa/fibrina e o resto e sem efeito
                if (projectiles[i].laser == LASER_SCALPEL)
                {
                    set_feedback("o <wR:Bisturi> só corta hifa e fibrina");
                }
                // antibiotico em virus: ele nao tem parede nem metabolismo (#88)
                else if (agents[j].species == SPECIES_VIRUS)
                {
                    queue_card(CARD_VIRUS);
                    set_feedback("antibiótico não age em vírus");
                    bark_emit(BARK_NO_EFFECT);
                }
                // esporo dormente do C. difficile: o antibiotico nao o acorda (spec 8.1)
                else if (agents[j].species == SPECIES_CDIFF_SPORE
                    && agents[j].stage == STAGE_DORMANT)
                {
                    set_feedback("o esporo dormente resiste: elimine a microbiota primeiro");
                }
                // hipnozoito: sem relogio, so a Cura radical o alcanca (Task 11)
                else if (agents[j].species == SPECIES_PLASMODIUM
                    && agents[j].stage == STAGE_DORMANT)
                {
                    set_feedback("hipnozoíto dormente: só a <wR:Cura radical>");
                    bark_emit(BARK_NO_EFFECT);
                }
                else if (projectiles[i].laser == LASER_RADICAL)
                {
                    set_feedback("a <wR:Cura radical> só age no hipnozoíto dormente");
                    bark_emit(BARK_NO_EFFECT);
                }
                // antibiotico em fungo: a parede e de quitina, nao de peptideoglicano
                else if (species_is_fungus(agents[j].species))
                {
                    progress.antibiotic_on_fungus = progress.antibiotic_on_fungus + 1;
                    queue_card(CARD_FUNGUS);
                    set_feedback("a parede do fungo é de quitina: antibiótico não age");
                    bark_emit(BARK_NO_EFFECT);
                }
                // o bacilo de Koch e BAAR: o Gram nao conclui e o antibiotico
                // comum nao age; a pista e a coloracao de Ziehl-Neelsen (§8.6)
                else if (agents[j].species == SPECIES_MYCOBACTERIUM)
                {
                    set_feedback("Gram inconclusivo: o bacilo de Koch cora mal pelo Gram");
                    bark_emit(BARK_NO_EFFECT);
                }
                // quem leu so a forma chutou o grupo: o feedback aponta a coloracao (#215)
                else if (agents[j].layers == 1)
                {
                    progress.shape_guesses = progress.shape_guesses + 1;
                    set_feedback("a forma não define o grupo: veja a coloração");
                    bark_emit(BARK_WRONG_WEAPON);
                }
                else if (agents[j].species == SPECIES_GRAM_NEGATIVE)
                {
                    set_feedback("a membrana externa barrou a <wR:Ruptura>");
                    bark_emit(BARK_WRONG_WEAPON);
                }
                else
                {
                    set_feedback("a <p:Gram+> não tem membrana externa para a <wD:Dissolução>");
                    bark_emit(BARK_WRONG_WEAPON);
                }
            }

            projectiles[i].active = false;
            break;
        }

        // sem agente no caminho, o Bisturi ainda corta o pilus do plasmidio
        // (Task 9) ou um tile cortavel (task 6)
        if (projectiles[i].active && projectiles[i].laser == LASER_SCALPEL
            && puzzle_scalpel_cut(projectiles[i].x, projectiles[i].y))
        {
            projectiles[i].active = false;
        }

        if (projectiles[i].active && projectiles[i].laser == LASER_SCALPEL)
        {
            cut_tile(i);
        }

        // sem agente no caminho, o tiro ainda pode tocar a hifa de um bolor (#229)
        if (projectiles[i].active)
        {
            hit_hypha(i);
        }
    }

    wheel_hint_credit(credit_laser, credit_correct, credit_wrong);
}

// projetis andam em linha reta e somem ao sair do mundo (#63)
static void update_projectiles(double dt)
{
    int i;

    for (i = 0; i < MAX_PROJECTILES; i++)
    {
        if (!projectiles[i].active)
        {
            continue;
        }

        projectiles[i].x += (float)(projectiles[i].dx * PROJECTILE_SPEED * dt);
        projectiles[i].y += (float)(projectiles[i].dy * PROJECTILE_SPEED * dt);

        // a parede, o pilar e a porta fechada seguram o tiro (D8a)
        if (point_in_solid(projectiles[i].x, projectiles[i].y))
        {
            projectiles[i].active = false;
        }
    }

    hit_projectiles();
}

// a leitura conta como ameaca? celula saudavel, aliado e dormente sem relogio
// ficam de fora, como na trava da sala (QA de 01/12)
static bool agent_is_threat(int index)
{
    return agents[index].species != SPECIES_CELL && !agents[index].ally
        && agents[index].stage != STAGE_DORMANT;
}

// soma uma ameaca identificada no contador do orgao, ate a meta
static void count_identified_threat(void)
{
    if (identified_threats_count < identification_threat_goal())
    {
        identified_threats_count = identified_threats_count + 1;
    }
}

// revela a proxima camada do alvo e identifica quando as duas apareceram (#60, #61)
static void reveal_layer(int index)
{
    // com card na tela o scanner espera (#222)
    if (pending_card() != CARD_NONE)
    {
        return;
    }

    // o painel do HUD relembra o ultimo alvo, mesmo depois de andar
    scan_target = index;

    // a leitura de novo corrige a coloracao errada da estacao (Task 9): a
    // Gram+ volta a aparecer como Gram+ e o resultado falso sai da ficha
    if (agents[index].misread)
    {
        agents[index].misread = false;
        set_feedback("a coloração certa: <p:Gram+> de novo");
    }

    // quem escaneou ja sabe o gesto: a dica some (#219)
    hint_target = -1;

    if (agents[index].layers < MAX_LAYERS)
    {
        agents[index].layers = agents[index].layers + 1;
        emit_sfx_at(SFX_EVENT_SCAN, agents[index].x, agents[index].y);

        // a 1a camada abre a ficha do bicho no fichario (spec de conteudo,
        // 01/12): o nome e a chave do codex.c, em toda especie e todo caso
        if (agents[index].layers == 1)
        {
            codex_note(agents[index].name, 1);
        }
    }

    // a primeira leitura de virus e de celula infectada abre os cards da Fase 2 (#87)
    if (agents[index].species == SPECIES_VIRUS)
    {
        queue_card(CARD_VIRUS);
    }
    else if (agents[index].species == SPECIES_CELL && cell_virus(index) != -1)
    {
        queue_card(CARD_CYCLE);
    }

    if (agents[index].layers == MAX_LAYERS && agents[index].identified == false)
    {
        agents[index].identified = true;

        // a primeira leitura completa de bacteria abre o card da coloracao (#222)
        if (species_is_bacterium(agents[index].species))
        {
            queue_card(CARD_GRAM);
        }

        // a primeira leitura completa de fungo abre o card do fungo (#232)
        if (species_is_fungus(agents[index].species))
        {
            queue_card(CARD_FUNGUS);
        }

        // a filha da divisao fica identificada, mas so os agentes iniciais
        // contam para o bonus e para o resumo (#217); a meta nao passa do total
        // do orgao, mesmo lendo de novo os mesmos modelos nas outras salas
        if (index >= agents_initial())
        {
            return;
        }

        if (identified_count < identification_goal())
        {
            identified_count = identified_count + 1;
            run_progress.identified = run_progress.identified + 1;
        }

        // o contador do HUD conta so as ameacas, nunca a celula (QA de 01/12)
        if (agent_is_threat(index))
        {
            count_identified_threat();
        }

        // a celula infectada lida ate o fim identifica o virus da fase que esta
        // dentro dela: ele nao se le sozinho (#87)
        if (agents[index].species == SPECIES_CELL)
        {
            int v = cell_virus(index);

            if (v != -1 && v < agents_initial() && !agents[v].identified)
            {
                agents[v].identified = true;

                if (identified_count < identification_goal())
                {
                    identified_count = identified_count + 1;
                    run_progress.identified = run_progress.identified + 1;
                }

                count_identified_threat();
            }
        }

        // o macrofago infectado lido ate o fim identifica a amastigota que
        // guarda, pelo mesmo motivo (spec 01/12 §3)
        if (agents[index].species == SPECIES_MACROPHAGE)
        {
            int p = macrophage_trypanosoma(index);

            if (p != -1 && p < agents_initial() && !agents[p].identified)
            {
                agents[p].identified = true;

                if (identified_count < identification_goal())
                {
                    identified_count = identified_count + 1;
                    run_progress.identified = run_progress.identified + 1;
                }

                count_identified_threat();
            }
        }

        // o resumo conta leitura de agente Gram+ e Gram-, uma vez por agente (#200)
        if (agents[index].species == SPECIES_GRAM_POSITIVE)
        {
            progress.scans_gram_positive = progress.scans_gram_positive + 1;
        }
        else if (agents[index].species == SPECIES_GRAM_NEGATIVE)
        {
            progress.scans_gram_negative = progress.scans_gram_negative + 1;
        }
    }
}

// a estacao de coloracao revela a camada 2 de toda bacteria da sala (Task 9):
// o Gram vem do resultado; com alcool demais, a Gram+ sai marcada como Gram- e
// so uma nova leitura do scanner corrige
void puzzle_apply_gram(bool overdone)
{
    int i;

    for (i = 0; i < agents_count; i++)
    {
        Species species = agents[i].species;

        if (!agents[i].active)
        {
            continue;
        }

        if (species != SPECIES_GRAM_POSITIVE && species != SPECIES_GRAM_NEGATIVE
            && species != SPECIES_CDIFF)
        {
            continue;
        }

        if (agents[i].layers < MAX_LAYERS)
        {
            agents[i].layers = MAX_LAYERS;
        }

        if (!agents[i].identified)
        {
            agents[i].identified = true;

            if (i < agents_initial() && identified_count < identification_goal())
            {
                identified_count = identified_count + 1;
                run_progress.identified = run_progress.identified + 1;
            }

            if (i < agents_initial() && agent_is_threat(i))
            {
                count_identified_threat();
            }
        }

        if (overdone && (species == SPECIES_GRAM_POSITIVE || species == SPECIES_CDIFF))
        {
            agents[i].misread = true;
        }
    }
}

// Ziehl-Neelsen revela os BAAR da sala, mesmo os que estao dentro do macrofago
void puzzle_apply_zn(void)
{
    int i;

    for (i = 0; i < agents_count; i++)
    {
        bool hosted;

        if (agents[i].species != SPECIES_MYCOBACTERIUM)
        {
            continue;
        }

        // o bacilo pode estar inativo dentro do macrofago aliado; a relacao do
        // contrato e stage + host_cell (Task 11), entao a estacao revela os dois
        hosted = agents[i].host_cell >= 0 && agents[i].host_cell < agents_count
            && agents[agents[i].host_cell].species == SPECIES_MACROPHAGE;

        if (!agents[i].active && !(hosted && agents[i].stage == STAGE_HIDDEN))
        {
            continue;
        }

        agents[i].layers = MAX_LAYERS;

        if (!agents[i].identified)
        {
            agents[i].identified = true;

            if (i < agents_initial() && identified_count < identification_goal())
            {
                identified_count = identified_count + 1;
                run_progress.identified = run_progress.identified + 1;
            }

            if (i < agents_initial() && agent_is_threat(i))
            {
                count_identified_threat();
            }
        }
    }
}

// a hemacia infectada estoura no ciclo sincronizado (Task 9): sai de cena,
// custa os vitais da celula e solta merozoitos, que continuam sendo ameaca
void puzzle_cycle_burst(int cell)
{
    int v = cell_virus(cell);
    int k;
    float cx;
    float cy;

    if (v == -1)
    {
        return;
    }

    cx = agents[cell].x;
    cy = agents[cell].y;

    exclude_from_goal(v);
    agents[v].active = false;
    agents[v].host_cell = -1;
    lose_patient_cell(cell);
    progress.cells_burst = progress.cells_burst + 1;

    for (k = 0; k < 2; k++)
    {
        int slot = spawn_agent_slot();

        if (slot == -1)
        {
            break;
        }

        memset(&agents[slot], 0, sizeof(Agent));
        agents[slot].species = SPECIES_PLASMODIUM;
        agents[slot].name = "Merozoíto";
        agents[slot].x = cx + (k == 0 ? 18.0f : -18.0f);
        agents[slot].y = cy + (k == 0 ? 14.0f : -14.0f);
        reset_agent(slot);
        agents[slot].host_cell = -1;
        agents[slot].stage = STAGE_FREE;
        agents[slot].virus_state = VIRUS_FREE;
        push_out_of_solids(&agents[slot].x, &agents[slot].y, agent_radius(slot));
    }

    emit_sfx_at(SFX_EVENT_WARNING, cx, cy);
}

// foto dos contadores no comeco do puzzle: o recomeco da sala nao pode deixar
// leitura, abate ou pontuacao da tentativa que falhou (fix round 1)
static int puzzle_saved_identified = 0;
static int puzzle_saved_identified_threats = 0;
static RunProgress puzzle_saved_run;
static MatchProgress puzzle_saved_progress;
static ScoreSnapshot puzzle_saved_score;
static int puzzle_saved_total = 0;
static int puzzle_saved_kills = 0;
static int puzzle_saved_last_kill = 0;

void puzzle_counters_checkpoint(void)
{
    puzzle_saved_identified = identified_count;
    puzzle_saved_identified_threats = identified_threats_count;
    puzzle_saved_run = run_progress;
    puzzle_saved_progress = progress;
    score_snapshot(&puzzle_saved_score);
    puzzle_saved_total = score;
    puzzle_saved_kills = phase_kills;
    puzzle_saved_last_kill = last_kill_pts;
}

void puzzle_counters_restore(void)
{
    identified_count = puzzle_saved_identified;
    identified_threats_count = puzzle_saved_identified_threats;
    run_progress = puzzle_saved_run;
    progress = puzzle_saved_progress;
    score_restore(&puzzle_saved_score);
    score = puzzle_saved_total;
    phase_kills = puzzle_saved_kills;
    last_kill_pts = puzzle_saved_last_kill;
}

// um pulso do scanner a partir do nanobo, revela a proxima camada do alvo
void use_scanner()
{
    int target = pick_target(player.x, player.y);

    if (target == -1)
    {
        return;
    }

    reveal_layer(target);
}

// agente sob o cursor: tolerancia de 24 px do clique e alcance de 130 px do nanobo (#198)
int pick_target_at(float x, float y)
{
    int target = -1;
    int i;
    float best = 0;

    // o clique tambem e o ponto de mira do merozoito (02/12)
    remember_aim(x, y);

    for (i = 0; i < agents_count; i++)
    {
        float dist_cursor;
        float dist_player;
        float tolerance;

        // agente neutralizado nao e candidato do scanner; o virus de dentro se
        // le pela celula (#87); o merozoito escondido some do scanner (02/12)
        if (!agents[i].active || virus_inside(i) || agents[i].hidden_timer > 0.0f)
        {
            continue;
        }

        dist_cursor = squared_distance(agents[i].x, agents[i].y, x, y);

        // a celula grande aceita o clique em toda a area dela (#235)
        tolerance = fmaxf(CURSOR_SCAN_TOLERANCE, agent_radius(i) + 8.0f);

        if (dist_cursor > tolerance * tolerance)
        {
            continue;
        }

        // o alcance continua sendo medido do nanobo, nao do cursor
        dist_player = squared_distance(agents[i].x, agents[i].y, player.x, player.y);

        if (dist_player > SCAN_RANGE * SCAN_RANGE)
        {
            continue;
        }

        if (target == -1 || dist_cursor < best)
        {
            best = dist_cursor;
            target = i;
        }
    }

    return target;
}

// escaneia o agente sob o ponto do mundo, nao o mais perto do nanobo (#198)
void scan_at(float x, float y)
{
    int target;

    // o chefe e lido primeiro: o corpo grande cobre os agentes do fundo (Task 7)
    if (boss_scan(x, y))
    {
        return;
    }

    target = pick_target_at(x, y);

    if (target == -1)
    {
        return;
    }

    reveal_layer(target);
}

// ultimo alvo lido pelo scanner, -1 antes da primeira leitura
int last_scan_target()
{
    return scan_target;
}

// aperta a defesa: so ativa quando ela esta pronta (#17)
void activate_defense()
{
    // a tela deslizando segura a defesa, como segura o tiro (Review Focus 2)
    if (level_transition_active())
    {
        return;
    }

    if (player.health <= 0)
    {
        return;
    }

    // durante a janela ativa ou a recarga o aperto nao faz nada
    if (defense_timer > 0.0 || defense_cooldown_timer > 0.0)
    {
        return;
    }

    defense_timer = DEFENSE_DURATION;
    emit_sfx(SFX_EVENT_DEFENSE);
}

// 1 = defesa ativa, 2 = recarregando, 0 = pronta; o main desenha o anel com isso
int defense_state()
{
    if (defense_timer > 0.0)
    {
        return 1;
    }

    if (defense_cooldown_timer > 0.0)
    {
        return 2;
    }

    return 0;
}

// primeiro agente no caminho de um tiro que sai do nanobo; -1 sem nenhum (#88)
static int first_agent_on_ray(float dx, float dy)
{
    int i;
    int best = -1;
    float best_t = 0.0f;

    for (i = 0; i < agents_count; i++)
    {
        float ax;
        float ay;
        float t;
        float side2;
        float reach;

        if (!agents[i].active || virus_inside(i))
        {
            continue;
        }

        ax = agents[i].x - player.x;
        ay = agents[i].y - player.y;
        t = ax * dx + ay * dy;

        if (t < 0.0f)
        {
            continue;
        }

        side2 = ax * ax + ay * ay - t * t;
        reach = agent_radius(i) + (float)PROJECTILE_RADIUS;

        if (side2 > reach * reach)
        {
            continue;
        }

        if (best == -1 || t < best_t)
        {
            best = i;
            best_t = t;
        }
    }

    return best;
}

// dispara um projetil na direcao (dx, dy) ja normalizada, respeitando defesa e cooldown (#63, #64)
static void fire(float dx, float dy)
{
    int i;
    int free_slot = -1;
    float offset = (float)(PLAYER_RADIUS + PROJECTILE_RADIUS);

    // com a tela deslizando a simulacao esta parada: nada de tiro (Review Focus 2)
    if (level_transition_active())
    {
        return;
    }

    if (player.health <= 0)
    {
        return;
    }

    // com card na tela nao ha disparo (#222)
    if (pending_card() != CARD_NONE)
    {
        return;
    }

    // ataque e defesa nao acontecem juntos (#17)
    if (defense_timer > 0.0)
    {
        return;
    }

    // arma errada trava o disparo, mesmo com a recarga pronta (RF-06)
    if (fire_lock_timer > 0.0)
    {
        return;
    }

    if (attack_cooldown_timer > 0.0)
    {
        return;
    }

    // Reserva sem carga nao dispara: avisa e nao gasta a recarga (#216)
    if (player.laser == LASER_RESERVE && reserve_left <= 0)
    {
        set_feedback("<wS:Reserva> esgotada");
        emit_sfx(SFX_EVENT_WRONG);
        return;
    }

    // a Lise so dispara contra a celula infectada ja lida, a primeira coisa no
    // caminho do tiro; numa celula saudavel ela nao dispara (#88). na sala das
    // celulas escondidas o tiro sai em qualquer celula: errar custa vitais (Task 9).
    // na sala do chefe o alvo e o corpo do chefe: o ninho de amastigotas nao
    // tem celula infectada no caminho, e o tiro precisa sair. o macrofago
    // infectado do Chagas tambem e alvo do Ataque T (spec 01/12 §3)
    {
        const RoomDef* room = level_room(level_current_room());
        bool boss_room = room != NULL && room->type == ROOM_BOSS;

        if (player.laser == LASER_LYSE && !puzzle_is(PUZZLE_HIDDEN) && !boss_room)
        {
            int first = first_agent_on_ray(dx, dy);
            int v = (first != -1 && agents[first].species == SPECIES_CELL) ? cell_virus(first) : -1;
            bool macrophage = first != -1 && agents[first].species == SPECIES_MACROPHAGE;

            if (v == -1 && !macrophage)
            {
                set_feedback("o <wT:Ataque T> só age em célula infectada");
                emit_sfx(SFX_EVENT_WRONG);
                return;
            }

            if (v != -1 && agents[first].layers == 0)
            {
                set_feedback("leia a célula antes do <wT:Ataque T>");
                emit_sfx(SFX_EVENT_WRONG);
                return;
            }
        }
    }

    for (i = 0; i < MAX_PROJECTILES; i++)
    {
        if (!projectiles[i].active)
        {
            free_slot = i;
            break;
        }
    }

    // sem espaco livre o disparo nao acontece, e o cooldown nao e gasto
    if (free_slot == -1)
    {
        return;
    }

    // a sala escondida recusa o Ataque T sem carga: nao nasce projetil nenhum
    // e a recarga nao e gasta (Task 9, fix round 1)
    if (player.laser == LASER_LYSE && !puzzle_lyse_fired())
    {
        set_feedback("o Ataque T está sem cargas nesta sala");
        emit_sfx(SFX_EVENT_WRONG);
        return;
    }

    projectiles[free_slot].active = true;
    projectiles[free_slot].laser = player.laser;

    // nasce encostado no nanobo para nao parecer deslocado
    projectiles[free_slot].x = player.x + dx * offset;
    projectiles[free_slot].y = player.y + dy * offset;
    projectiles[free_slot].dx = dx;
    projectiles[free_slot].dy = dy;

    attack_cooldown_timer = ATTACK_COOLDOWN;
    emit_sfx(SFX_EVENT_SHOT);

    // a carga e a dose: sai no disparo, acerte ou nao (#216)
    if (player.laser == LASER_RESERVE)
    {
        reserve_left = reserve_left - 1;
        run_progress.reserve_spent = run_progress.reserve_spent + 1;
    }
}

// dispara na direcao do facing, o caminho que o teclado usava (#63, #64)
void shoot()
{
    if (player.facing == PLAYER_FACING_UP)
    {
        fire(0.0f, -1.0f);
    }
    else if (player.facing == PLAYER_FACING_DOWN)
    {
        fire(0.0f, 1.0f);
    }
    else if (player.facing == PLAYER_FACING_LEFT)
    {
        fire(-1.0f, 0.0f);
    }
    else
    {
        fire(1.0f, 0.0f);
    }
}

// mira livre: dispara na direcao do ponto do mundo escolhido pelo cursor (#198)
void shoot_toward(float x, float y)
{
    float dx = x - player.x;
    float dy = y - player.y;
    float dist = sqrtf(dx * dx + dy * dy);

    // o ponto mirado fica guardado para os ataques que reagem a mira (02/12)
    remember_aim(x, y);

    // cursor colado no nanobo: usa a direcao em que ele olha
    if (dist < AIM_DEAD_ZONE)
    {
        shoot();
        return;
    }

    fire(dx / dist, dy / dist);
}

// fase com virus: as ferramentas sao os anticorpos e a Lise (#88)
bool phase_has_viruses(void)
{
    int i;

    for (i = 0; i < phases[phase_index].count; i++)
    {
        if (phases[phase_index].members[i].species == SPECIES_VIRUS)
        {
            return true;
        }
    }

    return false;
}

// fase com fungos: levedura e bolor (Fase 3)
bool phase_has_fungi(void)
{
    int i;

    for (i = 0; i < phases[phase_index].count; i++)
    {
        Species s = phases[phase_index].members[i].species;

        if (s == SPECIES_YEAST || s == SPECIES_MOLD)
        {
            return true;
        }
    }

    return false;
}

// a arma do item do orgao ja esta disponivel? pega no pedestal, o caso a
// carrega entre orgaos; no mundo de faixas (sem salas) o item do orgao atual
// vale sem pedestal, senao a Fase 2 nao se vence (contrato, regra transitoria)
static bool item_laser_available(int organ)
{
    if (organ < 0 || organ >= PHASE_COUNT)
    {
        return false;
    }

    if (phases[organ].item == ITEM_NONE || phases[organ].item_laser == LASER_NONE)
    {
        return false;
    }

    return case_has_item(phases[organ].item) || level_room_count() == 0;
}

// armas que as teclas alcancam agora: as da fase nas vagas 1 a 3 e o item do
// orgao (com os herdados) a partir da vaga 4; as vagas vazias ficam LASER_NONE
// para a tecla nao pegar a arma de outra posicao (02/12)
#define TOOL_SLOTS 6
#define TOOL_PHASE_SLOTS 3
static bool list_has_laser(const Laser* list, int n, Laser laser)
{
    int i;

    for (i = 0; i < n; i++)
    {
        if (list[i] == laser)
        {
            return true;
        }
    }

    return false;
}

static int build_tools(Laser list[TOOL_SLOTS])
{
    const Phase* phase = &phases[phase_index];
    int n = TOOL_PHASE_SLOTS;
    int o;
    int slot;

    for (slot = 0; slot < TOOL_SLOTS; slot++)
    {
        list[slot] = LASER_NONE;
    }

    for (o = 0; o < phase->tool_count && o < TOOL_PHASE_SLOTS; o++)
    {
        if (!list_has_laser(list, o, phase->tools[o]))
        {
            list[o] = phase->tools[o];
        }
    }

    if (item_laser_available(phase_index) && n < TOOL_SLOTS
        && !list_has_laser(list, n, phase->item_laser))
    {
        list[n] = phase->item_laser;
        n = n + 1;
    }

    // no mundo de faixas so o item do orgao atual, para a rota de hoje seguir
    // como antes; com as salas, os itens dos orgaos ja jogados tambem entram
    // (sem repetir a mesma arma: o Ataque T e item de mais de um caso)
    if (level_room_count() > 0)
    {
        for (o = 0; o < PHASE_COUNT && n < TOOL_SLOTS; o++)
        {
            if (o == phase_index || !item_laser_available(o)
                || list_has_laser(list, n, phases[o].item_laser))
            {
                continue;
            }

            list[n] = phases[o].item_laser;
            n = n + 1;
        }
    }

    // toda arma alcancavel ja foi obtida: o fichario guarda a marca
    for (o = 0; o < n; o++)
    {
        const char* id = laser_codex_id(list[o]);

        if (id != NULL)
        {
            codex_hear(id);
        }
    }

    return n;
}

// chave do fichario de cada arma; a aba Armas so mostra o nome das que o caso
// ja entregou (02/12)
const char* laser_codex_id(Laser laser)
{
    switch (laser)
    {
        case LASER_GRAM_POSITIVE:
            return "arma_ruptura";
        case LASER_GRAM_NEGATIVE:
            return "arma_dissolucao";
        case LASER_RESERVE:
            return "arma_reserva";
        case LASER_NEUTRALIZE:
            return "arma_neutralizacao";
        case LASER_LYSE:
            return "arma_ataque_t";
        case LASER_PERFORATE:
            return "arma_perfuracao";
        case LASER_SCALPEL:
            return "arma_bisturi";
        case LASER_NARROW:
            return "arma_espectro";
        case LASER_SCHIZONTICIDE:
            return "arma_esquizonticida";
        case LASER_RADICAL:
            return "arma_cura_radical";
        case LASER_TRYPANOCIDE:
            return "arma_tripanocida";
        case LASER_COMBINED:
            return "arma_combinado";
        default:
            return NULL;
    }
}

// a arma ja foi obtida? a marca entra no fichario junto com a ferramenta
bool laser_obtained(Laser laser)
{
    const char* id = laser_codex_id(laser);

    return id != NULL && codex_heard(id);
}

// teclas 1, 2 e 3 escolhem a ferramenta da fase e a tecla 4 o item do orgao
// (#216, #88, task 6, 02/12): a vaga vazia nao troca a arma atual
void select_tool(int slot)
{
    Laser list[TOOL_SLOTS];
    int n = build_tools(list);

    if (slot >= 0 && slot < n && list[slot] != LASER_NONE)
    {
        player.laser = list[slot];
    }
}

// quantas teclas da fase (1 a 3) tem arma agora, para a pausa anunciar so as
// que existem no orgao (02/12)
int phase_tool_keys(void)
{
    Laser list[TOOL_SLOTS];
    int n = build_tools(list);
    int keys = 0;
    int i;

    for (i = 0; i < TOOL_PHASE_SLOTS && i < n; i++)
    {
        if (list[i] != LASER_NONE)
        {
            keys = keys + 1;
        }
    }

    return keys;
}

// a tecla 4 tem o item do orgao (o herdado tambem vale) neste momento (02/12)
bool organ_item_key_available(void)
{
    Laser list[TOOL_SLOTS];

    build_tools(list);
    return list[TOOL_PHASE_SLOTS] != LASER_NONE;
}

// roda do mouse passa para a proxima ferramenta alcancavel, pulando as vagas
// vazias das teclas 1 a 3 (#198, #216, 02/12)
void toggle_module()
{
    Laser list[TOOL_SLOTS];
    Laser reachable[TOOL_SLOTS];
    int n = build_tools(list);
    int count = 0;
    int current = -1;
    int i;

    for (i = 0; i < n; i++)
    {
        if (list[i] != LASER_NONE)
        {
            reachable[count] = list[i];
            count = count + 1;
        }
    }

    if (count <= 0)
    {
        return;
    }

    for (i = 0; i < count; i++)
    {
        if (reachable[i] == player.laser)
        {
            current = i;
        }
    }

    player.laser = reachable[(current + 1) % count];
}

// a Reserva e ferramenta da Fase 1: so aparece onde ha bacteria (#216)
bool reserve_available(void)
{
    return phase_has_bacteria();
}

int reserve_charges_left(void)
{
    return reserve_left;
}

// selos do protocolo: so leem contadores que ja alimentam o relatorio
bool seal_achieved(int k)
{
    if (k < 0 || k >= SEAL_COUNT)
    {
        return false;
    }

    if (phase_has_fungi())
    {
        return k == 0 ? progress.antibiotic_on_fungus == 0
            : k == 1 ? progress.spore_bursts == 0
            : progress.cell_attacks == 0;
    }

    if (phase_has_viruses())
    {
        return k == 0 ? progress.cells_burst == 0
            : k == 1 ? progress.antibody_on_cell == 0
            : progress.new_infections == 0;
    }

    return k == 0 ? progress.resistances == 0
        : k == 1 ? progress.cells_lost == 0
        : reserve_charges_left() == RESERVE_CHARGES;
}

// sorteio inteiro de -range a +range px
static float random_offset(int range)
{
    return (float)(rand() % (2 * range + 1) - range);
}

// membro do modelo marcado pelo nome (spec 01/12 §3): a especie sozinha nao
// distingue o gametócito do merozoíto, o macrófago infectado do aliado nem o
// MDR do bacilo comum
static bool member_named(const PhaseAgent* member, const char* name)
{
    return member->name != NULL && strcmp(member->name, name) == 0;
}

// especie do membro com o id dado; -1 quando nenhum membro tem o id
static int member_species_by_id(const Phase* phase, int id)
{
    int k;

    for (k = 0; k < phase->count; k++)
    {
        if (phase->members[k].id == id)
        {
            return (int)phase->members[k].species;
        }
    }

    return -1;
}

// papel do membro m na fase: bacteria pela forma, celula infectada se algum
// virus a hospeda; -1 no virus, que nasce dentro da hospedeira
static int member_role(const Phase* phase, int m)
{
    const PhaseAgent* member = &phase->members[m];
    int k;

    // aliados e esporo dormente tem papel proprio no modelo (3.0)
    if (member->species == SPECIES_MICROBIOTA)
    {
        return ROLE_ALLY;
    }

    if (member->species == SPECIES_MACROPHAGE)
    {
        // o macrofago infectado do Chagas e o Trojan horse do modelo H/I
        return member_named(member, infected_macrophage_name)
            ? ROLE_INFECTED_MACROPHAGE : ROLE_MACROPHAGE;
    }

    if (member->species == SPECIES_CDIFF_SPORE)
    {
        return ROLE_SPORE_DORMANT;
    }

    // casos 2 a 4 (Task 11): o host negativo marca o hipnozoito dormente;
    // positivo, o parasita escondido no hospedeiro; zero, o parasita livre
    if (member->species == SPECIES_PLASMODIUM)
    {
        if (member_named(member, gametocyte_name))
        {
            return ROLE_GAMETOCYTE;
        }

        if (member->host < 0)
        {
            return ROLE_SPORE_DORMANT;
        }

        return member->host != 0 ? ROLE_HOST_PARASITE : ROLE_PARASITE_FREE;
    }

    if (member->species == SPECIES_TRYPANOSOMA)
    {
        // a amastigota que mora no macrofago do Chagas viaja com ele: nao ocupa
        // vaga de ninho em celula do musculo (spec 01/12 §3)
        if (member->host != 0
            && member_species_by_id(phase, member->host) == SPECIES_MACROPHAGE)
        {
            return -1;
        }

        return member->host != 0 ? ROLE_HOST_PARASITE : ROLE_PARASITE_FREE;
    }

    // a micobacteria e bacteria, mas o papel proprio vem antes do de bacilo
    if (member->species == SPECIES_MYCOBACTERIUM)
    {
        if (member_named(member, mdr_bacillus_name))
        {
            return ROLE_MDR;
        }

        return member->host != 0 ? ROLE_HOST_PARASITE : ROLE_PARASITE_FREE;
    }

    if (species_is_bacterium(member->species))
    {
        return member->shape == SHAPE_BACILLUS ? ROLE_BACILLUS : ROLE_COCCUS;
    }

    if (member->species == SPECIES_YEAST)
    {
        return ROLE_YEAST;
    }

    if (member->species == SPECIES_MOLD)
    {
        return ROLE_MOLD;
    }

    if (member->species == SPECIES_CELL)
    {
        for (k = 0; k < phase->count; k++)
        {
            if (phase->members[k].host != 0 && phase->members[k].host == member->id)
            {
                return ROLE_INFECTED_CELL;
            }
        }

        return ROLE_CELL;
    }

    return -1;
}

// membro da fase com o papel pedido; usa cada membro uma vez por sala (para a
// composicao bater com a da fase) e so repete quando a sala pede mais vagas
static int find_member(const Phase* phase, int role, const bool used[])
{
    int first_unused = -1;
    int first_any = -1;
    int k;

    for (k = 0; k < phase->count; k++)
    {
        if (member_role(phase, k) != role)
        {
            continue;
        }

        if (first_any == -1)
        {
            first_any = k;
        }

        if (used != NULL && used[k])
        {
            continue;
        }

        if (first_unused == -1)
        {
            first_unused = k;
        }

        if (rand() % 2 == 0)
        {
            return k;
        }
    }

    return first_unused != -1 ? first_unused : first_any;
}

// preenche a vaga com o membro do modelo e devolve o agente ao estado de nascer
static void init_room_agent(int index, const Phase* phase, int member)
{
    agents[index].name = phase->members[member].name;
    agents[index].id = phase->members[member].id;
    agents[index].species = phase->members[member].species;
    agents[index].shape = phase->members[member].shape;
    agents[index].stage = STAGE_FREE;
    agents[index].stage_timer = 0.0f;
    agents[index].mdr = false;
    agents[index].ally = false;
    agents[index].doses_needed = 0;
    agents[index].doses_taken = 0;
    reset_agent(index);
    agents[index].host_cell = -1;
}

// posicao livre dentro da sala: a ancora mais o deslocamento do modelo, presa
// na margem e empurrada para fora de parede, porta fechada ou cortavel
static void place_agent_at(int index, float x, float y, float ox, float oy)
{
    float r = agent_radius(index);
    float margin = r + 2.0f;
    int tries;

    for (tries = 0; tries < 8; tries++)
    {
        x = fminf(fmaxf(x, ox + margin), ox + (float)ROOM_PX_W - margin);
        y = fminf(fmaxf(y, oy + margin), oy + (float)ROOM_PX_H - margin);

        if (!circle_hits_solid(x, y, r))
        {
            break;
        }

        x = x + random_offset(12);
        y = y + random_offset(12);
    }

    push_out_of_solids(&x, &y, r);
    agents[index].x = x;
    agents[index].y = y;
}

// sala do chefe (Task 7): acorda o chefe do orgao no ponto B da grade
static void start_room_boss(int room, const RoomDef* def)
{
    float ox;
    float oy;
    int row;
    int col;

    if (def == NULL || def->type != ROOM_BOSS || boss.active || boss.defeated)
    {
        return;
    }

    // pulou o pedestal? o chefe pede a arma do item: entrega agora
    grant_organ_item();

    ox = level_room_origin_x(room);
    oy = level_room_origin_y(room);

    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            if (def->grid[row][col] == 'B')
            {
                boss_start(phases[phase_index].boss,
                    ox + (float)col * (float)TILE + (float)TILE / 2.0f,
                    oy + (float)row * (float)TILE + (float)TILE / 2.0f);

                // o aviso da fase ja pode ter expirado: re-arma para mostrar
                // "derrote o chefe" na entrada da sala (Task 7)
                objective_armed = true;
                objective_left = 0.0f;
                objective_since = 0.0f;
                return;
            }
        }
    }

    boss_start(phases[phase_index].boss, ox + (float)ROOM_PX_W / 2.0f,
        oy + (float)ROOM_PX_H / 2.0f);
    objective_armed = true;
    objective_left = 0.0f;
    objective_since = 0.0f;
}

// parasita escondido no hospedeiro: nao anda, nao encosta e nao leva tiro
// separado; o estagio e o relogio mudam por especie (Task 11)
static void hide_in_host(int index, int host)
{
    agents[index].stage = STAGE_HIDDEN;
    agents[index].host_cell = host;
    agents[index].x = agents[host].x;
    agents[index].y = agents[host].y;
    agents[index].virus_state = VIRUS_FREE;
    agents[index].ai_state = AI_HOLD;
    agents[index].dx = 0.0f;
    agents[index].dy = 0.0f;

    if (agents[index].species == SPECIES_PLASMODIUM)
    {
        agents[index].stage_timer = PLASMODIUM_CYCLE_TIME;
    }
    else if (agents[index].species == SPECIES_TRYPANOSOMA)
    {
        agents[index].stage_timer = TRYPANOSOMA_NEST_TIME;
    }
    else
    {
        agents[index].stage_timer = 0.0f;
    }
}

// celula com o nome dado mais perto do ponto; -1 quando nao existe
static int nearest_cell_named(const char* cell_name, float x, float y)
{
    int best = -1;
    float best_d = 0.0f;
    int i;

    for (i = 0; i < agents_count; i++)
    {
        float d;

        if (!agents[i].active || agents[i].species != SPECIES_CELL
            || agents[i].name == NULL || strcmp(agents[i].name, cell_name) != 0)
        {
            continue;
        }

        d = squared_distance(x, y, agents[i].x, agents[i].y);

        if (best == -1 || d < best_d)
        {
            best = i;
            best_d = d;
        }
    }

    return best;
}

// hipnozoito: dormente sem relogio, preso ao hepatocito; nao conta para a trava
static void hide_dormant(int index, int host)
{
    // o hipnozoito mora no figado: prefere o hepatocito; sem nenhum na sala,
    // aceita a celula que o nearest_host achou (Task 11)
    if (agents[index].species == SPECIES_PLASMODIUM)
    {
        int hepatocyte = nearest_cell_named(hepatocyte_name,
            agents[index].x, agents[index].y);

        if (hepatocyte != -1)
        {
            host = hepatocyte;
        }
    }

    agents[index].stage = STAGE_DORMANT;
    agents[index].host_cell = host;
    agents[index].stage_timer = 0.0f;
    agents[index].virus_state = VIRUS_FREE;
    agents[index].ai_state = AI_HOLD;
    agents[index].dx = 0.0f;
    agents[index].dy = 0.0f;

    if (host >= 0)
    {
        agents[index].x = agents[host].x;
        agents[index].y = agents[host].y;
    }

    if (agents[index].species == SPECIES_PLASMODIUM)
    {
        hypnozoites_alive = hypnozoites_alive + 1;
    }
}

// membros da composicao que moram no hospedeiro recem-colocado (virus,
// esquizonte, ninho e bacilo): entram escondidos na mesma vaga da hospedeira
static void attach_hosted_parasites(int host_index, const Phase* phase, int host_member,
    bool member_used[], int* count, int* virus_stagger)
{
    int v;

    for (v = 0; v < phase->count && *count < MAX_AGENTS; v++)
    {
        Species species = phase->members[v].species;

        if (member_used[v] || phase->members[v].host != phase->members[host_member].id
            || (species != SPECIES_VIRUS && species != SPECIES_PLASMODIUM
                && species != SPECIES_TRYPANOSOMA && species != SPECIES_MYCOBACTERIUM))
        {
            continue;
        }

        member_used[v] = true;
        init_room_agent(*count, phase, v);

        if (species == SPECIES_VIRUS)
        {
            agents[*count].virus_state = VIRUS_LYSOGENIC;
            agents[*count].lysogenic_timer = LYSOGENIC_TIME
                + (float)*virus_stagger * LYSOGENIC_STAGGER;
            agents[*count].stage = STAGE_HIDDEN;
            agents[*count].host_cell = host_index;
            agents[*count].x = agents[host_index].x;
            agents[*count].y = agents[host_index].y;
            *virus_stagger = *virus_stagger + 1;
        }
        else
        {
            hide_in_host(*count, host_index);
        }

        *count = *count + 1;
    }
}

// alcance da sala (QA de 01/12): celula, macrofago e bolor parados sao solidos
// para o nanobo e, com os deslocamentos do modelo de encontro, podem fechar um
// corredor de 64 px. a grade espelha a do harness (4 px, raio do jogador): toda
// porta e todo ponto P, H, S e B que o chao alcanca sem agentes tem de
// continuar alcancavel depois de cada agente parado que nasce
#define REACH_STEP 4
#define REACH_COLS (ROOM_PX_W / REACH_STEP)
#define REACH_ROWS (ROOM_PX_H / REACH_STEP)
#define REACH_MAX_TARGETS 64
#define REACH_START_WINDOW 8
#define REACH_GOAL_WINDOW 4
#define REACH_RING_GAP 12.0f
#define REACH_RINGS 12
#define REACH_RING_POINTS 16

static unsigned char reach_floor[REACH_ROWS][REACH_COLS];
static unsigned char reach_seen[REACH_ROWS][REACH_COLS];
static short reach_queue[REACH_ROWS * REACH_COLS][2];
static float reach_ox;
static float reach_oy;
static bool reach_active = false;
static float reach_entry_x;
static float reach_entry_y;
static int reach_target_count;
static float reach_target_x[REACH_MAX_TARGETS];
static float reach_target_y[REACH_MAX_TARGETS];
// ancora de encontro: o proprio bicho do encontro pode nascer em cima dela
static bool reach_target_anchor[REACH_MAX_TARGETS];
static bool reach_base_ok[REACH_MAX_TARGETS];
static bool reach_now_ok[REACH_MAX_TARGETS];
static int reach_solid_count;
static float reach_solid_x[MAX_AGENTS];
static float reach_solid_y[MAX_AGENTS];
static float reach_solid_r[MAX_AGENTS];

static bool reach_is_solid_species(Species species)
{
    return species == SPECIES_CELL || species == SPECIES_MACROPHAGE
        || species == SPECIES_MOLD;
}

static float reach_sample_x(int col)
{
    return reach_ox + (float)col * (float)REACH_STEP + (float)REACH_STEP / 2.0f;
}

static float reach_sample_y(int row)
{
    return reach_oy + (float)row * (float)REACH_STEP + (float)REACH_STEP / 2.0f;
}

// amostra livre do nanobo: fora de parede e dos agentes parados ja postos
static bool reach_walkable(int row, int col)
{
    float x = reach_sample_x(col);
    float y = reach_sample_y(row);
    int i;

    if (!reach_floor[row][col])
    {
        return false;
    }

    for (i = 0; i < reach_solid_count; i++)
    {
        float dx = reach_solid_x[i] - x;
        float dy = reach_solid_y[i] - y;
        float reach = (float)PLAYER_RADIUS + reach_solid_r[i];

        if (dx * dx + dy * dy < reach * reach)
        {
            return false;
        }
    }

    return true;
}

// amostra livre mais perto do ponto, numa janela de amostras em volta dele
static bool reach_nearest(float x, float y, int window, int* row_out, int* col_out)
{
    int row0 = (int)floorf((y - reach_oy) / (float)REACH_STEP);
    int col0 = (int)floorf((x - reach_ox) / (float)REACH_STEP);
    float best = 1.0e30f;
    bool found = false;
    int row;
    int col;

    for (row = row0 - window; row <= row0 + window; row++)
    {
        for (col = col0 - window; col <= col0 + window; col++)
        {
            float dx;
            float dy;

            if (row < 0 || row >= REACH_ROWS || col < 0 || col >= REACH_COLS
                || !reach_walkable(row, col))
            {
                continue;
            }

            dx = reach_sample_x(col) - x;
            dy = reach_sample_y(row) - y;

            if (dx * dx + dy * dy < best)
            {
                best = dx * dx + dy * dy;
                *row_out = row;
                *col_out = col;
                found = true;
            }
        }
    }

    return found;
}

// enche reach_seen a partir da amostra, andando nas quatro direcoes
static void reach_flood(int start_row, int start_col)
{
    static const int dirs[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
    int head = 0;
    int tail = 0;

    memset(reach_seen, 0, sizeof(reach_seen));
    reach_seen[start_row][start_col] = 1;
    reach_queue[tail][0] = (short)start_row;
    reach_queue[tail][1] = (short)start_col;
    tail = tail + 1;

    while (head < tail)
    {
        int row = reach_queue[head][0];
        int col = reach_queue[head][1];
        int d;

        head = head + 1;

        for (d = 0; d < 4; d++)
        {
            int nr = row + dirs[d][0];
            int nc = col + dirs[d][1];

            if (nr < 0 || nr >= REACH_ROWS || nc < 0 || nc >= REACH_COLS
                || reach_seen[nr][nc] || !reach_walkable(nr, nc))
            {
                continue;
            }

            reach_seen[nr][nc] = 1;
            reach_queue[tail][0] = (short)nr;
            reach_queue[tail][1] = (short)nc;
            tail = tail + 1;
        }
    }
}

// a ancora coberta pelo corpo do proprio encontro vale pelo corpo: chega quem
// consegue encostar nele, de fora (02/12)
static bool reach_anchor_body_seen(int target)
{
    int i;

    for (i = 0; i < agents_total(); i++)
    {
        float gap;
        float reach;
        int row0;
        int row1;
        int col0;
        int col1;
        int row;
        int col;

        if (!agents[i].active || !reach_is_solid_species(agents[i].species))
        {
            continue;
        }

        gap = (float)PLAYER_RADIUS + agent_radius(i);

        if (squared_distance(agents[i].x, agents[i].y, reach_target_x[target],
            reach_target_y[target]) > gap * gap)
        {
            continue;
        }

        reach = gap + 24.0f;
        col0 = (int)floorf((agents[i].x - reach - reach_ox) / (float)REACH_STEP);
        col1 = (int)floorf((agents[i].x + reach - reach_ox) / (float)REACH_STEP);
        row0 = (int)floorf((agents[i].y - reach - reach_oy) / (float)REACH_STEP);
        row1 = (int)floorf((agents[i].y + reach - reach_oy) / (float)REACH_STEP);

        for (row = row0; row <= row1; row++)
        {
            for (col = col0; col <= col1; col++)
            {
                float dx;
                float dy;
                float d2;

                if (row < 0 || row >= REACH_ROWS || col < 0 || col >= REACH_COLS
                    || !reach_seen[row][col])
                {
                    continue;
                }

                dx = reach_sample_x(col) - agents[i].x;
                dy = reach_sample_y(row) - agents[i].y;
                d2 = dx * dx + dy * dy;

                if (d2 >= gap * gap && d2 <= reach * reach)
                {
                    return true;
                }
            }
        }
    }

    return false;
}

// calcula reach_now_ok com os agentes parados atuais; false se o nanobo nem
// tem onde ficar na porta de entrada
static bool reach_eval(void)
{
    int start_row = 0;
    int start_col = 0;
    int i;

    for (i = 0; i < reach_target_count; i++)
    {
        reach_now_ok[i] = false;
    }

    if (!reach_nearest(reach_entry_x, reach_entry_y, REACH_START_WINDOW, &start_row, &start_col))
    {
        return false;
    }

    reach_flood(start_row, start_col);

    for (i = 0; i < reach_target_count; i++)
    {
        int row = 0;
        int col = 0;

        reach_now_ok[i] = reach_nearest(reach_target_x[i], reach_target_y[i],
            REACH_GOAL_WINDOW, &row, &col) && reach_seen[row][col] != 0;

        // a ancora com o bicho do proprio encontro em cima vale pelo corpo:
        // chega quem chega ao lado dele (02/12)
        if (!reach_now_ok[i] && reach_target_anchor[i])
        {
            reach_now_ok[i] = reach_anchor_body_seen(i);
        }
    }

    return true;
}

// true se tudo que o chao sem agentes alcancava continua alcancavel
static bool reach_holds(void)
{
    int i;

    if (!reach_eval())
    {
        return false;
    }

    for (i = 0; i < reach_target_count; i++)
    {
        if (reach_base_ok[i] && !reach_now_ok[i])
        {
            return false;
        }
    }

    return true;
}


// o circulo do nanobo encosta numa porta: conta como fechada (conservador)
static bool reach_touches_door(const RoomDef* def, float x, float y, float r)
{
    int row0 = (int)floorf((y - r - reach_oy) / (float)TILE);
    int row1 = (int)floorf((y + r - reach_oy) / (float)TILE);
    int col0 = (int)floorf((x - r - reach_ox) / (float)TILE);
    int col1 = (int)floorf((x + r - reach_ox) / (float)TILE);
    int row;
    int col;

    for (row = row0; row <= row1; row++)
    {
        for (col = col0; col <= col1; col++)
        {
            float x0;
            float y0;
            float nx;
            float ny;

            if (row < 0 || row >= ROOM_ROWS || col < 0 || col >= ROOM_COLS
                || def->grid[row][col] != 'D')
            {
                continue;
            }

            x0 = reach_ox + (float)col * (float)TILE;
            y0 = reach_oy + (float)row * (float)TILE;
            nx = fminf(fmaxf(x, x0), x0 + (float)TILE);
            ny = fminf(fmaxf(y, y0), y0 + (float)TILE);

            if ((x - nx) * (x - nx) + (y - ny) * (y - ny) < r * r)
            {
                return true;
            }
        }
    }

    return false;
}

// prepara a checagem da sala (uma vez por entrada, so se ha agente parado):
// chao, pontos de alcance e o que ja era alcancavel sem agente nenhum. as
// ancoras de encontro entram so no passe de reparo, depois de a sala estar
// montada, para a colocacao normal nao mudar de comportamento (02/12)
static void reach_begin(const RoomDef* def, float ox, float oy, bool with_anchors)
{
    bool has_entry = false;
    int row;
    int col;

    reach_active = false;
    reach_ox = ox;
    reach_oy = oy;
    reach_solid_count = 0;
    reach_target_count = 0;

    if (def == NULL)
    {
        return;
    }

    // alvos como o harness: a porta vira o ponto de dentro; P, H, S e B, as
    // ancoras de encontro (1-9) e as de celula/aliado (c, a) ficam (02/12)
    for (row = 0; row < ROOM_ROWS && reach_target_count < REACH_MAX_TARGETS; row++)
    {
        for (col = 0; col < ROOM_COLS && reach_target_count < REACH_MAX_TARGETS; col++)
        {
            char tile = def->grid[row][col];
            int tr = row;
            int tc = col;
            bool anchor = tile == 'a' || tile == 'c' || (tile >= '1' && tile <= '9');

            if (tile == 'D')
            {
                if (row == 0)
                {
                    tr = row + 1;
                }
                else if (row == ROOM_ROWS - 1)
                {
                    tr = row - 1;
                }
                else if (col == 0)
                {
                    tc = col + 1;
                }
                else if (col == ROOM_COLS - 1)
                {
                    tc = col - 1;
                }

                if (!has_entry)
                {
                    has_entry = true;
                    reach_entry_x = ox + (float)tc * (float)TILE + (float)TILE / 2.0f;
                    reach_entry_y = oy + (float)tr * (float)TILE + (float)TILE / 2.0f;
                }
            }
            else if (tile != 'P' && tile != 'H' && tile != 'S' && tile != 'B'
                && (!with_anchors || (tile != 'a' && tile != 'c'
                    && (tile < '1' || tile > '9'))))
            {
                continue;
            }

            reach_target_x[reach_target_count] = ox + (float)tc * (float)TILE + (float)TILE / 2.0f;
            reach_target_y[reach_target_count] = oy + (float)tr * (float)TILE + (float)TILE / 2.0f;
            reach_target_anchor[reach_target_count] = anchor;
            reach_target_count = reach_target_count + 1;
        }
    }

    if (!has_entry)
    {
        return;
    }

    for (row = 0; row < REACH_ROWS; row++)
    {
        for (col = 0; col < REACH_COLS; col++)
        {
            float x = reach_sample_x(col);
            float y = reach_sample_y(row);

            reach_floor[row][col] = !circle_hits_solid(x, y, (float)PLAYER_RADIUS)
                && !reach_touches_door(def, x, y, (float)PLAYER_RADIUS);
        }
    }

    if (!reach_eval())
    {
        return;
    }

    for (row = 0; row < reach_target_count; row++)
    {
        reach_base_ok[row] = reach_now_ok[row];
    }

    reach_active = true;
}

// sem lugar que mantenha o alcance: o agente fica onde esta e a sala passa a
// exigir so o que ainda alcanca (nunca pior que o desenho dela)
static void reach_register(int index)
{
    int i;

    if (reach_solid_count >= MAX_AGENTS)
    {
        return;
    }

    reach_solid_x[reach_solid_count] = agents[index].x;
    reach_solid_y[reach_solid_count] = agents[index].y;
    reach_solid_r[reach_solid_count] = agent_radius(index);
    reach_solid_count = reach_solid_count + 1;

    if (reach_eval())
    {
        for (i = 0; i < reach_target_count; i++)
        {
            reach_base_ok[i] = reach_base_ok[i] && reach_now_ok[i];
        }
    }
}

// testa uma posicao para o agente parado; ao passar, ele fica nela e entra na
// lista dos parados
static bool reach_try(int index, float x, float y, float ox, float oy, bool strict)
{
    float r = agent_radius(index);
    float margin = r + 2.0f;
    int j;

    x = fminf(fmaxf(x, ox + margin), ox + (float)ROOM_PX_W - margin);
    y = fminf(fmaxf(y, oy + margin), oy + (float)ROOM_PX_H - margin);

    if (strict)
    {
        if (circle_hits_solid(x, y, r))
        {
            return false;
        }

        for (j = 0; j < reach_solid_count; j++)
        {
            float dx = reach_solid_x[j] - x;
            float dy = reach_solid_y[j] - y;
            float gap = r + reach_solid_r[j];

            if (dx * dx + dy * dy < gap * gap)
            {
                return false;
            }
        }
    }

    if (reach_solid_count >= MAX_AGENTS)
    {
        return false;
    }

    reach_solid_x[reach_solid_count] = x;
    reach_solid_y[reach_solid_count] = y;
    reach_solid_r[reach_solid_count] = r;
    reach_solid_count = reach_solid_count + 1;

    if (reach_holds())
    {
        agents[index].x = x;
        agents[index].y = y;
        return true;
    }

    reach_solid_count = reach_solid_count - 1;
    return false;
}

// agente parado recem-posto: fica onde esta se a sala segue alcancavel; senao
// tenta a ancora sem deslocamento e depois aneis de chao em volta dela
static bool reach_settle(int index, float anchor_x, float anchor_y, float ox, float oy)
{
    int ring;
    int k;

    if (!reach_active)
    {
        return true;
    }

    if (reach_try(index, agents[index].x, agents[index].y, ox, oy, false)
        || reach_try(index, anchor_x, anchor_y, ox, oy, true))
    {
        return true;
    }

    for (ring = 1; ring <= REACH_RINGS; ring++)
    {
        for (k = 0; k < REACH_RING_POINTS; k++)
        {
            float angle = (float)k * 6.2831853f / (float)REACH_RING_POINTS;

            if (reach_try(index, anchor_x + cosf(angle) * (float)ring * REACH_RING_GAP,
                anchor_y + sinf(angle) * (float)ring * REACH_RING_GAP, ox, oy, true))
            {
                return true;
            }
        }
    }

    return false;
}

// o membro leva um parasita preso (virus, plasmodio, tripanossomo, bacilo da
// TB): tirar o hospedeiro da sala tiraria a ameaca junto
static bool member_hosts_parasite(const Phase* phase, int member, const bool used[])
{
    int v;

    for (v = 0; v < phase->count; v++)
    {
        Species species = phase->members[v].species;

        if (!used[v] && phase->members[v].host == phase->members[member].id
            && (species == SPECIES_VIRUS || species == SPECIES_PLASMODIUM
                || species == SPECIES_TRYPANOSOMA || species == SPECIES_MYCOBACTERIUM))
        {
            return true;
        }
    }

    return false;
}

bool room_stays_reachable(const float* xs, const float* ys, int count, float radius)
{
    int room = level_current_room();
    int i;

    reach_begin(level_room(room), level_room_origin_x(room), level_room_origin_y(room), false);

    if (!reach_active)
    {
        return true;
    }

    for (i = 0; i < agents_total() && reach_solid_count < MAX_AGENTS; i++)
    {
        if (agents[i].active && reach_is_solid_species(agents[i].species))
        {
            reach_solid_x[reach_solid_count] = agents[i].x;
            reach_solid_y[reach_solid_count] = agents[i].y;
            reach_solid_r[reach_solid_count] = agent_radius(i);
            reach_solid_count = reach_solid_count + 1;
        }
    }

    for (i = 0; i < count && reach_solid_count < MAX_AGENTS; i++)
    {
        reach_solid_x[reach_solid_count] = xs[i];
        reach_solid_y[reach_solid_count] = ys[i];
        reach_solid_r[reach_solid_count] = radius;
        reach_solid_count = reach_solid_count + 1;
    }

    return reach_holds();
}

// coloca os encontros das ancoras da sala: cada digito da grade aponta para um
// modelo de phases[organ].encounters (A = 0). A celula infectada traz o virus
// da hospedeira junto, parado dentro dela. So a sala atual ganha agentes.
void place_room_agents(int room)
{
    const Phase* phase = &phases[phase_index];
    const RoomDef* def = level_room(room);
    float ox;
    float oy;
    bool member_used[MAX_AGENTS] = { false };
    int count = 0;
    int virus_stagger = 0;
    int first_bacterium = -1;
    bool reach_begun = false;
    int row;
    int col;

    agents_count = 0;
    reset_division_budget();

    if (def == NULL)
    {
        return;
    }

    if (phase->encounter_count <= 0)
    {
        start_room_boss(room, def);
        return;
    }

    ox = level_room_origin_x(room);
    oy = level_room_origin_y(room);

    for (row = 0; row < ROOM_ROWS && count < MAX_AGENTS; row++)
    {
        for (col = 0; col < ROOM_COLS && count < MAX_AGENTS; col++)
        {
            char tile = def->grid[row][col];
            int anchor;
            int model;
            const Encounter* encounter;
            float ax;
            float ay;
            int s;

            if (tile < '0' || tile > '9')
            {
                continue;
            }

            anchor = tile - '0';
            model = def->encounter_of_anchor[anchor];

            if (model < 0 || model >= phase->encounter_count)
            {
                continue;
            }

            encounter = &phase->encounters[model];
            ax = ox + (float)col * (float)TILE + (float)TILE / 2.0f;
            ay = oy + (float)row * (float)TILE + (float)TILE / 2.0f;

            for (s = 0; s < encounter->count && count < MAX_AGENTS; s++)
            {
                int role = (int)encounter->slots[s].role;
                int member = find_member(phase, role, member_used);
                int placed;

                if (member == -1)
                {
                    continue;
                }

                // parasita escondido nao se repete na mesma sala: cada vaga e
                // um hospedeiro (diferente da bacteria, que pode repetir)
                if ((role == ROLE_HOST_PARASITE || role == ROLE_SPORE_DORMANT)
                    && member_used[member])
                {
                    continue;
                }

                member_used[member] = true;
                init_room_agent(count, phase, member);
                place_agent_at(count, ax + encounter->slots[s].dx,
                    ay + encounter->slots[s].dy, ox, oy);

                // agente parado nao pode trancar a sala: acha outro lugar perto
                // da ancora; sem lugar, so a celula sem parasita sai da sala
                if (reach_is_solid_species(agents[count].species))
                {
                    if (!reach_begun)
                    {
                        reach_begin(def, ox, oy, false);
                        reach_begun = true;
                    }

                    if (!reach_settle(count, ax, ay, ox, oy))
                    {
                        if (agents[count].species != SPECIES_MOLD
                            && !member_hosts_parasite(phase, member, member_used))
                        {
                            agents[count].active = false;
                            continue;
                        }

                        reach_register(count);
                    }
                }

                if (first_bacterium == -1 && species_is_bacterium(agents[count].species))
                {
                    first_bacterium = count;
                }

                placed = count;
                count = count + 1;
                agents_count = count;

                // a vaga de parasita escondido prende o bicho no hospedeiro
                // vivo mais perto (hemacia, celula do musculo ou macrofago)
                if (role == ROLE_HOST_PARASITE)
                {
                    int host = nearest_host(agents[placed].species,
                        agents[placed].x, agents[placed].y);

                    if (host != -1)
                    {
                        if (agents[placed].species == SPECIES_VIRUS)
                        {
                            agents[placed].virus_state = VIRUS_LYSOGENIC;
                            agents[placed].lysogenic_timer = LYSOGENIC_TIME
                                + (float)virus_stagger * LYSOGENIC_STAGGER;
                            agents[placed].stage = STAGE_HIDDEN;
                            agents[placed].host_cell = host;
                            agents[placed].x = agents[host].x;
                            agents[placed].y = agents[host].y;
                            virus_stagger = virus_stagger + 1;
                        }
                        else
                        {
                            hide_in_host(placed, host);
                        }
                    }
                }
                else if (role == ROLE_SPORE_DORMANT
                    && agents[placed].species == SPECIES_PLASMODIUM)
                {
                    int host = nearest_host(SPECIES_PLASMODIUM,
                        agents[placed].x, agents[placed].y);

                    hide_dormant(placed, host);
                }
                else if (role == ROLE_PARASITE_FREE)
                {
                    agents[placed].stage = STAGE_FREE;
                    agents[placed].host_cell = -1;
                }
                else if (role == ROLE_GAMETOCYTE)
                {
                    // forma sexual da malaria: foge para a borda da sala
                    // (spec 01/12 §3); o STAGE_GAMETOCYTE e a tabela da Cura
                    // radical quem decide a arma
                    agents[placed].stage = STAGE_GAMETOCYTE;
                    agents[placed].stage_timer = 0.0f;
                    agents[placed].ai_state = AI_ALERT;
                }
                else if (role == ROLE_INFECTED_MACROPHAGE)
                {
                    // o macrofago com amastigota nao e aliado enquanto carrega
                    // o parasita; ao entregar o ninho, vira aliado de novo
                    agents[placed].ally = false;
                }
                else if (role == ROLE_MDR)
                {
                    // multirresistente: seis doses do combinado (spec 01/12 §3)
                    agents[placed].mdr = true;
                    agents[placed].resistance = MDR_DOSES;
                    agents[placed].doses_needed = MDR_DOSES;
                    agents[placed].doses_taken = 0;
                }

                // a celula infectada carrega o parasita que a composicao liga a
                // ela; o macrofago da TB carrega o bacilo do mesmo jeito
                if (agents[placed].species == SPECIES_CELL
                    || agents[placed].species == SPECIES_MACROPHAGE)
                {
                    attach_hosted_parasites(placed, phase, member, member_used,
                        &count, &virus_stagger);
                    agents_count = count;
                }
            }
        }
    }

    // cada 'c' e uma celula saudavel do paciente: o puzzle das escondidas conta
    // as celulas da sala e tres delas vem infectadas pelas ancoras de encontro
    for (row = 0; row < ROOM_ROWS && count < MAX_AGENTS; row++)
    {
        for (col = 0; col < ROOM_COLS && count < MAX_AGENTS; col++)
        {
            int member;

            if (def->grid[row][col] != 'c')
            {
                continue;
            }

            member = find_member(phase, ROLE_CELL, member_used);

            if (member == -1)
            {
                continue;
            }

            member_used[member] = true;
            init_room_agent(count, phase, member);
            place_agent_at(count, ox + (float)col * (float)TILE + (float)TILE / 2.0f,
                oy + (float)row * (float)TILE + (float)TILE / 2.0f, ox, oy);

            // a celula marcada no mapa tambem entra na conta do alcance
            if (reach_is_solid_species(agents[count].species))
            {
                if (!reach_begun)
                {
                    reach_begin(def, ox, oy, false);
                    reach_begun = true;
                }

                if (!reach_settle(count, agents[count].x, agents[count].y, ox, oy))
                {
                    reach_register(count);
                }
            }

            count = count + 1;
        }
    }

    {
        int allies = 0;
        int ally_limit = MAX_AGENTS;

        // a sala 1 do intestino nasce com a microbiota que sobrou do caso
        if (def->type == ROOM_ENTRY && phase_index == PHASE_INTESTINE)
        {
            ally_limit = microbiota_start(run_progress.reserve_spent, case_wrong_before);
        }

        for (row = 0; row < ROOM_ROWS && count < MAX_AGENTS; row++)
        {
            for (col = 0; col < ROOM_COLS && count < MAX_AGENTS; col++)
            {
                int member;

                if (def->grid[row][col] != 'a' || allies >= ally_limit)
                {
                    continue;
                }

                member = find_member(phase, ROLE_ALLY, member_used);

                if (member == -1)
                {
                    continue;
                }

                member_used[member] = true;
                init_room_agent(count, phase, member);
                place_agent_at(count, ox + (float)col * (float)TILE + (float)TILE / 2.0f,
                    oy + (float)row * (float)TILE + (float)TILE / 2.0f, ox, oy);
                allies = allies + 1;
                count = count + 1;
            }
        }
    }

    agents_count = count;
    room_initial_agents = count;

    // cada sala que trava acrescenta as suas ameacas ao total do orgao e do
    // relatorio; entrada, item, posto e recompensa ficam de fora
    run_progress.agents = run_progress.agents + count;

    if (phase_room_counts_threats(room))
    {
        phase_threats = phase_threats + threats_left();
        run_progress.threats = run_progress.threats + threats_left();
    }

    // a celula do paciente lembra de onde nasceu: deriva e foge sem sair do
    // raio de casa (02/12)
    for (row = 0; row < agents_count; row++)
    {
        if (agents[row].active && agents[row].species == SPECIES_CELL)
        {
            agents[row].home_x = agents[row].x;
            agents[row].home_y = agents[row].y;
            agents[row].home_set = true;
        }
    }

    // a hifa de cada colonia mira a celula mais perto da sala (D6)
    for (row = 0; row < agents_count; row++)
    {
        if (agents[row].active && agents[row].species == SPECIES_MOLD)
        {
            aim_hypha(row);
        }
    }

    // a dica do tutorial fica na primeira bacteria da sala de entrada (#219)
    hint_target = -1;
    tutorial_index = -1;

    if (phase_index == 0 && first_bacterium != -1 && def->type == ROOM_ENTRY)
    {
        // a bacteria da dica nasce a vista do nanobo, para ensinar o scan (#219)
        place_agent_at(first_bacterium, player.x + TUTORIAL_OFFSET_X,
            player.y + TUTORIAL_OFFSET_Y, ox, oy);
        hint_target = first_bacterium;
        tutorial_index = first_bacterium;
        agents[first_bacterium].ai_state = AI_HOLD;
        agents[first_bacterium].x = fminf(fmaxf(agents[first_bacterium].x,
            ox + agent_radius(first_bacterium)), ox + (float)ROOM_PX_W - agent_radius(first_bacterium));
        agents[first_bacterium].y = fminf(fmaxf(agents[first_bacterium].y,
            oy + agent_radius(first_bacterium)), oy + (float)ROOM_PX_H - agent_radius(first_bacterium));
    }

    start_room_boss(room, def);
}

// volta a sala guardada por level.c ao sair dela; count 0 limpa a sala
void room_agents_restore(const Agent* saved, int count, int initial)
{
    int i;

    if (count < 0)
    {
        count = 0;
    }

    if (count > MAX_AGENTS)
    {
        count = MAX_AGENTS;
    }

    for (i = 0; i < count; i++)
    {
        agents[i] = saved[i];
    }

    // o continue/recomeco nao pode herdar filha, broto ou esporo da tentativa
    // anterior nas vagas fora da sala
    for (i = count; i < MAX_AGENTS; i++)
    {
        agents[i].active = false;
    }

    agents_count = count;
    room_initial_agents = initial;
    scan_target = -1;
    hint_target = -1;
    tutorial_index = -1;

    // a visita comeca com as divisoes da sala todas disponiveis (QA de 01/12)
    reset_division_budget();
}

// a camera fica na origem da sala atual; na transicao ela desliza da origem da
// sala de saida ate a da sala de destino (spec §5.2)
static void update_camera()
{
    int from;
    int to;

    if (level_transition_active())
    {
        float p = level_transition_progress();

        from = level_transition_from();
        to = level_transition_to();
        camera.x = level_room_origin_x(from)
            + (level_room_origin_x(to) - level_room_origin_x(from)) * p;
        camera.y = level_room_origin_y(from)
            + (level_room_origin_y(to) - level_room_origin_y(from)) * p;
        return;
    }

    if (level_current_room() >= 0)
    {
        camera.x = level_room_origin_x(level_current_room());
        camera.y = level_room_origin_y(level_current_room());
        return;
    }

    // sem salas (so em teste), a camera volta a seguir o nanobo no mundo
    camera.x = fminf(fmaxf(player.x - (float)VIEW_W / 2.0f, 0.0f), (float)(WORLD_W - VIEW_W));
    camera.y = fminf(fmaxf(player.y - (float)VIEW_H / 2.0f, 0.0f), (float)(WORLD_H - VIEW_H));
}

// sorteia uma direcao unitaria nova e conta o tempo ate a proxima troca do agente
static void pick_new_direction(int index)
{
    float angle = ((float)rand() / ((float)RAND_MAX + 1.0f)) * 2.0f * (float)M_PI;

    agents[index].dx = cosf(angle);
    agents[index].dy = sinf(angle);
    agents[index].direction_timer = (float)(rand() % 5 + 1);
}

// defesa ativa empurra a bacteria que encosta: direcao do nanobo para o agente (#17)
static void repel_touching_agents()
{
    int i;
    float reach;

    if (defense_timer <= 0.0)
    {
        return;
    }

    for (i = 0; i < agents_count; i++)
    {
        float dx;
        float dy;
        float dist;

        if (!agents[i].active || virus_inside(i))
        {
            continue;
        }

        // a celula propria nao e empurrada: o comportamento dela e da #14
        if (agents[i].species == SPECIES_CELL)
        {
            continue;
        }

        reach = (float)PLAYER_RADIUS + agent_radius(i);
        dx = agents[i].x - player.x;
        dy = agents[i].y - player.y;
        dist = sqrtf(dx * dx + dy * dy);

        if (dist > reach)
        {
            continue;
        }

        // centro exato do nanobo: sorteia uma direcao para nao dividir por zero
        if (dist < 0.001f)
        {
            pick_new_direction(i);
        }
        else
        {
            agents[i].dx = dx / dist;
            agents[i].dy = dy / dist;
        }

        agents[i].impulse_timer = (float)DEFENSE_PUSH_TIME;

        // o empurrao arranca o coco da celula que ele colonizava (#235)
        agents[i].colonizing = false;
    }
}



// resistencia de combate que cada especie precisa para ser neutralizada (#49)
static int species_resistance(Species species)
{
    if (species == SPECIES_CELL)
    {
        return CELL_RESISTANCE;
    }

    if (species == SPECIES_VIRUS)
    {
        return VIRUS_RESISTANCE;
    }

    if (species == SPECIES_YEAST)
    {
        return YEAST_RESISTANCE;
    }

    // o esporo pousado cai com 1 dose, como a colonia (#229)
    if (species == SPECIES_MOLD || species == SPECIES_SPORE)
    {
        return MOLD_RESISTANCE;
    }

    // os protozoarios caem com uma dose da arma do caso (Task 11); o bacilo
    // de Koch pede a serie de quatro doses do tratamento combinado
    if (species == SPECIES_PLASMODIUM || species == SPECIES_TRYPANOSOMA
        || species == SPECIES_MACROPHAGE)
    {
        return 1;
    }

    if (species == SPECIES_MYCOBACTERIUM)
    {
        return MYCOBACTERIUM_DOSES;
    }

    return BACTERIA_RESISTANCE;
}

// velocidade de cada especie: a celula saudavel e mais lenta que a bacteria (#14)
static int species_speed(Species species)
{
    if (species == SPECIES_CELL)
    {
        return CELL_SPEED;
    }

    // o virus livre nao tem motor: so deriva devagar no muco (#85)
    if (species == SPECIES_VIRUS)
    {
        return VIRUS_DRIFT_SPEED;
    }

    if (species == SPECIES_YEAST)
    {
        return YEAST_SPEED;
    }

    // a colonia de bolor e o esporo pousado nao andam (#229); o esporo
    // dormente do C. difficile espera parado a microbiota cair
    if (species == SPECIES_MOLD || species == SPECIES_SPORE
        || species == SPECIES_CDIFF_SPORE)
    {
        return MOLD_SPEED;
    }

    // arquetipos da Task 11: o merozoito deriva, o bacilo de Koch anda devagar
    // e o macrofago aliado passeia sem pressa
    if (species == SPECIES_PLASMODIUM)
    {
        return PLASMODIUM_DRIFT_SPEED;
    }

    // a fuga do tripomastigota e 20% mais rapida desde 02/12
    if (species == SPECIES_TRYPANOSOMA)
    {
        return TRYPANOSOMA_SPEED;
    }

    if (species == SPECIES_MYCOBACTERIUM)
    {
        return MYCOBACTERIUM_SPEED;
    }

    if (species == SPECIES_MACROPHAGE)
    {
        return 10;
    }

    return AGENT_SPEED;
}

// fichas de conceito que nao tem bicho para escanear: abrem junto com o caso ou
// com o orgao que as apresenta, para nenhuma ficha ficar sem caminho (02/12)
static void unlock_case_concepts(CaseId c)
{
    if (c == CASE_MALARIA)
    {
        codex_note("Esporozoíto", 1);
    }
    else if (c == CASE_CHAGAS)
    {
        codex_note("Sinal de Romaña", 1);
    }
    else if (c == CASE_TB)
    {
        codex_note("BAAR", 1);
        codex_note("MDR e adesão", 1);
        codex_note("Complexo de Ghon", 1);
    }

    // o esporo do bolor aparece no pulmao e no terceiro orgao, se a rota trocar
    if (phase_has_fungi())
    {
        codex_note("Esporo de bolor", 1);
    }
}

// tempo ate a proxima divisao: DIVISION_TIME com o sorteio de DIVISION_JITTER
// (#217); no primeiro orgao do caso a bacteria divide mais devagar (02/12)
static float random_division_time(void)
{
    float unit = (float)rand() / ((float)RAND_MAX + 1.0f);
    float time = DIVISION_TIME - DIVISION_JITTER + 2.0f * DIVISION_JITTER * unit;

    return first_organ_of_case() ? time * DIVISION_FIRST_ORGAN : time;
}

// visita nova: cada bacteria da sala recupera a sua unica divisao
static void reset_division_budget(void)
{
    memset(division_spent, 0, sizeof(division_spent));
    room_divisions = 0;
}

// a sala trava? a divisao contida vale nas salas de combate, puzzle e chefe,
// onde o nanobo fica preso; entrada, item, posto e recompensa seguem o ritmo do
// 2.x, que o harness antigo mede (QA de 01/12)
static bool division_is_limited(void)
{
    const RoomDef* def = level_room(level_current_room());

    return def != NULL && (def->type == ROOM_COMBAT || def->type == ROOM_PUZZLE
        || def->type == ROOM_BOSS);
}

// tempo ate o proximo brotamento: YEAST_BUD_TIME com o sorteio de YEAST_BUD_JITTER (#228)
static float random_bud_time(void)
{
    float unit = (float)rand() / ((float)RAND_MAX + 1.0f);

    return YEAST_BUD_TIME - YEAST_BUD_JITTER + 2.0f * YEAST_BUD_JITTER * unit;
}

// tempo ate o proximo segmento da hifa: HYPHA_TIME com o sorteio de HYPHA_JITTER (#229)
static float random_hypha_time(void)
{
    float unit = (float)rand() / ((float)RAND_MAX + 1.0f);

    return HYPHA_TIME - HYPHA_JITTER + 2.0f * HYPHA_JITTER * unit;
}

// devolve o agente ao estado de partida nova: resistencia da especie, ativo de
// novo e direcao propria; a posicao de nascimento quem sorteia e o place_agents
static void reset_agent(int index)
{
    agents[index].resistance = species_resistance(agents[index].species);
    agents[index].speed = species_speed(agents[index].species);
    agents[index].active = true;
    agents[index].layers = 0;
    agents[index].identified = false;
    agents[index].impulse_timer = 0.0f;
    agents[index].dose_timer = 0.0f;
    agents[index].resistant = false;
    agents[index].division_timer = random_division_time();

    // a levedura brota em 20 +- 3 s, nao em 12 (#228)
    if (agents[index].species == SPECIES_YEAST)
    {
        agents[index].division_timer = random_bud_time();
    }

    // IA comeca vagando; a primeira investida ou toxina vem depois do intervalo (#235)
    agents[index].ai_state = AI_WANDER;
    agents[index].lost_timer = 0.0f;
    agents[index].attack_timer = BACILLUS_LUNGE_INTERVAL;
    agents[index].windup = 0.0f;
    agents[index].lunge_timer = 0.0f;

    // ataques assinatura (02/12): levedura e micobacteria tem ritmo proprio
    if (agents[index].species == SPECIES_YEAST)
    {
        agents[index].attack_timer = YEAST_SPIT_TIME;
    }
    else if (agents[index].species == SPECIES_MYCOBACTERIUM)
    {
        agents[index].attack_timer = MYCOBACTERIUM_SHOOT_TIME;
    }

    agents[index].windup_total = 0.0f;
    agents[index].recovery_timer = 0.0f;
    agents[index].special_timer = 0.0f;
    agents[index].special_cooldown = 0.0f;
    agents[index].hide_cell = -1;
    agents[index].hidden_timer = 0.0f;
    agents[index].zig_timer = 0.0f;
    agents[index].target_cell = -1;
    agents[index].colonizing = false;
    agents[index].colonize_time = 0.0f;
    agents[index].cell_health = CELL_HEALTH;
    agents[index].home_x = 0.0f;
    agents[index].home_y = 0.0f;
    agents[index].home_set = false;
    agents[index].press_timer = 0.0f;
    agents[index].nudging = false;
    agents[index].biofilm_extra = false;

    // arquetipos do 3.0: o aliado nao e alvo e o esporo do C. difficile nasce
    // dormente, esperando a microbiota cair para germinar (spec 8.1)
    agents[index].ally = agents[index].species == SPECIES_MICROBIOTA
        || agents[index].species == SPECIES_MACROPHAGE;
    agents[index].stage = agents[index].species == SPECIES_CDIFF_SPORE
        ? STAGE_DORMANT : STAGE_FREE;
    agents[index].stage_timer = 0.0f;
    agents[index].doses_needed = agents[index].species == SPECIES_MYCOBACTERIUM
        ? MYCOBACTERIUM_DOSES : 0;
    agents[index].doses_taken = 0;
    agents[index].misread = false;
    agents[index].mdr = false;

    // bolor nasce sem hifa, apontando para a direita ate o aim_hypha; o esporo
    // pousado nasce com a germinacao cheia; so o bolor sorteia, para nao mudar
    // o sorteio das outras fases (#229)
    agents[index].hypha_len = 0;
    agents[index].hypha_dx = 1.0f;
    agents[index].hypha_dy = 0.0f;
    agents[index].hypha_timer = HYPHA_TIME;
    agents[index].spore_timer = SPORE_INTERVAL;
    agents[index].germinate_timer = GERMINATE_TIME;

    if (agents[index].species == SPECIES_MOLD)
    {
        agents[index].hypha_timer = random_hypha_time();
    }

    // virus nasce lisogenico com o tempo cheio; quem nao e virus ignora (#84)
    agents[index].virus_state = VIRUS_LYSOGENIC;
    agents[index].lysogenic_timer = LYSOGENIC_TIME;
    agents[index].generation = 0;

    // cada agente sorteia o sprite quando nasce; o desenho so mostra depois
    // da camada 1, antes disso a bacteria e o disco cinza (#211)
    agents[index].variant = rand() % SPRITE_VARIANTS;

    pick_new_direction(index);
}

// virus lisogenico: parado, piscando e com tempo correndo (#84)
bool virus_is_lysogenic(int index)
{
    if (index < 0 || index >= agents_count)
    {
        return false;
    }

    return agents[index].species == SPECIES_VIRUS
        && agents[index].virus_state == VIRUS_LYSOGENIC;
}

// segundos que faltam do lisogenico; 0 quando nao e virus lisogenico (#84)
float virus_lysogenic_left(int index)
{
    if (!virus_is_lysogenic(index))
    {
        return 0.0f;
    }

    return agents[index].lysogenic_timer;
}

// nome do virus da fase, para o virus que cai da rajada (#86)
static const char* phase_virus_name(void)
{
    int i;

    for (i = 0; i < phases[phase_index].count; i++)
    {
        if (phases[phase_index].members[i].species == SPECIES_VIRUS)
        {
            return phases[phase_index].members[i].name;
        }
    }

    return "Vírus";
}

// vaga para um agente que nasce no meio da fase: reaproveita a primeira morta
// fora da composicao ou estende o array; -1 se estiver cheio (#228)
int spawn_agent_slot(void)
{
    int i;
    int slot;

    for (i = agents_initial(); i < agents_count; i++)
    {
        if (!agents[i].active)
        {
            // a vaga reciclada nao herda a casa de uma celula anterior (02/12)
            agents[i].home_set = false;
            return i;
        }
    }

    if (agents_count >= MAX_AGENTS)
    {
        return -1;
    }

    slot = agents_count;
    agents_count = agents_count + 1;
    agents[slot].home_set = false;
    return slot;
}

// prende um agente dentro da sala atual (so ela existe no 3.0)
static void clamp_agent_to_room(float* x, float* y, float r)
{
    int room = level_room_at(*x, *y);

    if (room == -1)
    {
        room = level_current_room();
    }

    if (room == -1)
    {
        *x = fminf(fmaxf(*x, r), (float)WORLD_W - r);
        *y = fminf(fmaxf(*y, r), (float)WORLD_H - r);
        return;
    }

    *x = fminf(fmaxf(*x, level_room_origin_x(room) + r),
        level_room_origin_x(room) + (float)ROOM_PX_W - r);
    *y = fminf(fmaxf(*y, level_room_origin_y(room) + r),
        level_room_origin_y(room) + (float)ROOM_PX_H - r);
}

// 02/12: a valvula aberta deixa passar nos dois sentidos; a fechada barra o
// agente e o tiro que entram nela (o tile continua solido para o nanobo)
static bool valve_blocks(float x, float y, float vx, float vy)
{
    (void)vx;
    (void)vy;

    return level_tile_at(x, y) == TILE_VALVE && point_in_solid(x, y);
}

// virus que caiu da rajada: entra livre no muco numa vaga de fora da composicao,
// ate o teto de virus da fase; acima do teto ele se perde (#86)
static void spawn_free_virus(float x, float y)
{
    int i;
    int alive = 0;
    int slot;

    for (i = 0; i < agents_count; i++)
    {
        if (agents[i].active && agents[i].species == SPECIES_VIRUS)
        {
            alive = alive + 1;
        }
    }

    if (alive >= VIRUS_CAP)
    {
        return;
    }

    slot = spawn_agent_slot();

    if (slot == -1)
    {
        return;
    }

    agents[slot].name = phase_virus_name();
    agents[slot].id = 100 + slot;
    agents[slot].species = SPECIES_VIRUS;
    agents[slot].shape = SHAPE_NONE;
    reset_agent(slot);
    agents[slot].virus_state = VIRUS_FREE;
    agents[slot].lysogenic_timer = 0.0f;
    agents[slot].host_cell = -1;
    agents[slot].generation = 1;
    agents[slot].x = x;
    agents[slot].y = y;
    clamp_agent_to_room(&agents[slot].x, &agents[slot].y, (float)VIRUS_RADIUS);

    // a vaga reaproveitada nao pode herdar a ultima leitura do painel
    if (scan_target == slot)
    {
        scan_target = -1;
    }

    // cada virus que cai e uma ameaca a mais na fase e na run
    if (phase_room_counts_threats(level_current_room()))
    {
        phase_threats = phase_threats + 1;
        run_progress.threats = run_progress.threats + 1;
    }
}

// esporo que pousou (D5): ameaca no chao numa vaga de fora da composicao, que
// germina em colonia depois de GERMINATE_TIME (#229); o nome e a chave do
// fichario, para a ficha do esporo abrir no scan
int spawn_ground_spore(float x, float y)
{
    int slot;

    // o ponto vem preso na sala atual antes de testar parede e porta
    clamp_agent_to_room(&x, &y, (float)SPORE_RADIUS);

    // esporo que pousaria numa parede ou pilar nao pousa (D8a)
    if (circle_hits_solid(x, y, (float)SPORE_RADIUS))
    {
        return -1;
    }

    slot = spawn_agent_slot();

    if (slot == -1)
    {
        return -1;
    }

    agents[slot].name = "Esporo de bolor";
    agents[slot].id = 100 + slot;
    agents[slot].species = SPECIES_SPORE;
    agents[slot].shape = SHAPE_NONE;
    reset_agent(slot);
    agents[slot].host_cell = -1;
    agents[slot].x = x;
    agents[slot].y = y;
    clamp_agent_to_room(&agents[slot].x, &agents[slot].y, (float)SPORE_RADIUS);

    // a vaga reaproveitada nao pode herdar a ultima leitura do painel
    if (scan_target == slot)
    {
        scan_target = -1;
    }

    // cada esporo que pousa e uma ameaca a mais na fase e na run
    if (phase_room_counts_threats(level_current_room()))
    {
        phase_threats = phase_threats + 1;
        run_progress.threats = run_progress.threats + 1;
    }

    return slot;
}

// virus livre que toca uma celula saudavel entra nela e fica lisogenico, com o
// tempo cheio; a celula precisa ser lida de novo (#85, revisao de 13/11)
static void infect_on_touch(int index)
{
    int c;

    for (c = 0; c < agents_count; c++)
    {
        float reach;

        if (!agents[c].active || agents[c].species != SPECIES_CELL || cell_virus(c) != -1)
        {
            continue;
        }

        reach = agent_radius(index) + agent_radius(c) + 1.0f;

        if (squared_distance(agents[index].x, agents[index].y, agents[c].x, agents[c].y) > reach * reach)
        {
            continue;
        }

        agents[index].virus_state = VIRUS_LYSOGENIC;
        agents[index].lysogenic_timer = LYSOGENIC_TIME;
        agents[index].host_cell = c;
        agents[index].x = agents[c].x;
        agents[index].y = agents[c].y;
        agents[index].impulse_timer = 0.0f;
        agents[c].layers = 0;

        if (scan_target == index)
        {
            scan_target = -1;
        }

        // a infeccao nova quebra o selo da fase de virus
        progress.new_infections = progress.new_infections + 1;
        emit_sfx_at(SFX_EVENT_WRONG, agents[c].x, agents[c].y);
        set_feedback("um vírus entrou numa célula: ela está infectada");
        return;
    }
}

// fim do eclipse: a celula rompe e solta a rajada radial. O virus de dentro vira
// a rajada, entao sai da conta, e cada virus da rajada entra quando cai livre (#86)
static void burst_cell(int index)
{
    int cell = agents[index].host_cell;
    float cx = agents[cell].x;
    float cy = agents[cell].y;
    float turn = ((float)rand() / ((float)RAND_MAX + 1.0f)) * 2.0f * (float)M_PI;
    int k;

    exclude_from_goal(cell);
    exclude_from_goal(index);
    agents[index].active = false;
    agents[index].host_cell = -1;
    if (phase_room_counts_threats(level_current_room()))
    {
        phase_threats = phase_threats - 1;
        run_progress.threats = run_progress.threats - 1;
    }
    progress.cells_burst = progress.cells_burst + 1;
    lose_patient_cell(cell);

    for (k = 0; k < BURST_COUNT; k++)
    {
        float a = turn + (float)k * 2.0f * (float)M_PI / (float)BURST_COUNT;
        int s = fire_enemy_shot(SHOT_VIRION, cx, cy, cosf(a), sinf(a), BURST_SPEED, VIRION_DAMAGE);

        if (s != -1)
        {
            enemy_shots[s].life = BURST_FLIGHT;
        }
    }

    queue_card(CARD_CYCLE);
    set_feedback("a célula se rompeu: 6 vírus livres (ciclo lítico)");
}

// centro do aglomerado de virus livres a VIRUS_CLUMP_RADIUS do ponto, contando
// o proprio; devolve quantos virus estao juntos (02/12)
static int virus_clump_neighbors(int index, float* cx, float* cy)
{
    int i;
    int n = 0;
    float sx = 0.0f;
    float sy = 0.0f;

    for (i = 0; i < agents_count; i++)
    {
        if (!agents[i].active || agents[i].species != SPECIES_VIRUS
            || agents[i].virus_state != VIRUS_FREE)
        {
            continue;
        }

        if (squared_distance(agents[i].x, agents[i].y, agents[index].x, agents[index].y)
            > VIRUS_CLUMP_RADIUS * VIRUS_CLUMP_RADIUS)
        {
            continue;
        }

        sx = sx + agents[i].x;
        sy = sy + agents[i].y;
        n = n + 1;
    }

    if (n > 0)
    {
        *cx = sx / (float)n;
        *cy = sy / (float)n;
    }

    return n;
}

// aglomerado de virus livres (02/12): tres ou mais a VIRUS_CLUMP_RADIUS, por
// VIRUS_CLUMP_TIME, pulsam (anel de VIRUS_CLUMP_PULSE) e soltam
// VIRUS_CLUMP_COUNT virions em cruz; os virions sao so tiros, o virus fica
static void virus_clump(int index, double dt)
{
    Agent* a = &agents[index];
    float cx = a->x;
    float cy = a->y;
    int i;
    int neighbors;

    if (a->special_cooldown > 0.0f)
    {
        a->special_cooldown -= (float)dt;
    }

    // pulso em curso: fecha o anel e, no fim, solta a cruz
    if (a->windup > 0.0f)
    {
        int k;

        a->windup -= (float)dt;

        if (a->windup > 0.0f)
        {
            return;
        }

        a->windup = 0.0f;
        a->windup_total = 0.0f;
        neighbors = virus_clump_neighbors(index, &cx, &cy);

        if (neighbors >= 3)
        {
            for (k = 0; k < VIRUS_CLUMP_COUNT; k++)
            {
                float angle = (float)k * 2.0f * (float)M_PI / (float)VIRUS_CLUMP_COUNT;

                fire_enemy_shot(SHOT_CLUMP, cx, cy, cosf(angle), sinf(angle),
                    VIRUS_CLUMP_SPEED, VIRION_DAMAGE);
            }
        }

        a->special_cooldown = VIRUS_CLUMP_COOLDOWN;
        return;
    }

    if (a->special_cooldown > 0.0f)
    {
        a->special_timer = 0.0f;
        return;
    }

    neighbors = virus_clump_neighbors(index, &cx, &cy);

    // o aglomerado so pulsa depois da calma do comeco da fase
    if (neighbors < 3 || match_time < AI_GRACE_TIME)
    {
        a->special_timer = 0.0f;
        return;
    }

    a->special_timer += (float)dt;

    if (a->special_timer < VIRUS_CLUMP_TIME)
    {
        return;
    }

    // um aviso por aglomerado: o primeiro virus a completar puxa o pulso e os
    // vizinhos entram em recarga para nao pulsarem junto
    a->special_timer = 0.0f;
    a->windup = VIRUS_CLUMP_PULSE;
    a->windup_total = VIRUS_CLUMP_PULSE;
    emit_sfx_at(SFX_EVENT_WARNING, a->x, a->y);

    for (i = 0; i < agents_count; i++)
    {
        if (i == index || !agents[i].active || agents[i].species != SPECIES_VIRUS
            || agents[i].virus_state != VIRUS_FREE)
        {
            continue;
        }

        if (squared_distance(agents[i].x, agents[i].y, a->x, a->y)
            <= VIRUS_CLUMP_RADIUS * VIRUS_CLUMP_RADIUS)
        {
            agents[i].special_cooldown = VIRUS_CLUMP_COOLDOWN;
            agents[i].special_timer = 0.0f;
        }
    }
}

// ciclo do virus da Fase 2 (#84, #85, #86): dentro da celula ele conta o
// lisogenico, depois o eclipse, e no fim do eclipse a celula rompe; livre, ele
// infecta a celula saudavel que tocar e se aglomera com os outros (02/12)
static void update_virus(int index, double dt)
{
    int cell;

    if (agents[index].species != SPECIES_VIRUS)
    {
        return;
    }

    if (agents[index].virus_state == VIRUS_FREE)
    {
        infect_on_touch(index);

        // enquanto livre, ele tambem se aglomera e pulsa (02/12)
        if (agents[index].active && agents[index].virus_state == VIRUS_FREE)
        {
            virus_clump(index, dt);
        }

        return;
    }

    cell = agents[index].host_cell;

    // sem celula viva em volta, o virus fica livre no muco
    if (cell < 0 || !agents[cell].active)
    {
        agents[index].virus_state = VIRUS_FREE;
        agents[index].host_cell = -1;
        agents[index].lysogenic_timer = 0.0f;
        return;
    }

    // dentro da celula ele acompanha a hospedeira
    agents[index].x = agents[cell].x;
    agents[index].y = agents[cell].y;
    agents[index].lysogenic_timer -= (float)dt;

    if (agents[index].lysogenic_timer > 0.0f)
    {
        return;
    }

    // fim do lisogenico: o eclipse abre uma vez so (#85)
    if (agents[index].virus_state == VIRUS_LYSOGENIC)
    {
        agents[index].virus_state = VIRUS_ECLIPSE;
        agents[index].lysogenic_timer = ECLIPSE_TIME;
        return;
    }

    burst_cell(index);
}

// a hemacia com esquizonte estoura no ciclo: a celula se perde e dois
// merozoitos saem livres (spec §8.3, Task 11)
static void plasmodium_burst(int index)
{
    int host = agents[index].host_cell;
    float x = agents[index].x;
    float y = agents[index].y;
    int k;

    exclude_from_goal(index);
    agents[index].active = false;
    agents[index].host_cell = -1;

    if (host >= 0 && host < agents_count && agents[host].active
        && agents[host].species == SPECIES_CELL)
    {
        lose_patient_cell(host);
    }

    progress.cells_burst = progress.cells_burst + 1;
    emit_sfx_at(SFX_EVENT_WARNING, x, y);

    for (k = 0; k < 2; k++)
    {
        spawn_parasite(SPECIES_PLASMODIUM, x + (k == 0 ? 18.0f : -18.0f),
            y + (k == 0 ? 14.0f : -14.0f));
    }

    set_feedback("o esquizonte estourou a hemácia: saíram 2 merozoítos");
}

// o ninho de amastigotas estoura em 10 s: a celula do musculo se perde e tres
// tripomastigotas saem livres (spec §8.4, Task 11)
static void trypanosoma_burst(int index)
{
    int host = agents[index].host_cell;
    float x = agents[index].x;
    float y = agents[index].y;
    int k;

    exclude_from_goal(index);
    agents[index].active = false;
    agents[index].host_cell = -1;
    agents[index].stage_timer = 0.0f;

    if (host >= 0 && host < agents_count && agents[host].active
        && agents[host].species == SPECIES_CELL)
    {
        lose_patient_cell(host);
    }

    progress.cells_burst = progress.cells_burst + 1;
    emit_sfx_at(SFX_EVENT_WARNING, x, y);

    for (k = 0; k < TRYPANOSOMA_BURST_COUNT; k++)
    {
        float angle = (float)k * 2.0f * (float)M_PI / (float)TRYPANOSOMA_BURST_COUNT;

        spawn_parasite(SPECIES_TRYPANOSOMA, x + cosf(angle) * 20.0f,
            y + sinf(angle) * 20.0f);
    }

    set_feedback("o ninho estourou: 3 tripomastigotas no músculo");
}

// estagios dos parasitas da Task 11: o escondido acompanha o hospedeiro e conta
// o relogio; o dormente espera sem relogio; quem perde o hospedeiro sai livre.
// Na sala do puzzle quem manda e o puzzle (Task 9), nao o relogio daqui
static void update_parasites(int index, double dt)
{
    Agent* a = &agents[index];
    int host;

    if (a->species != SPECIES_PLASMODIUM && a->species != SPECIES_TRYPANOSOMA
        && a->species != SPECIES_MYCOBACTERIUM)
    {
        return;
    }

    if (a->stage != STAGE_HIDDEN)
    {
        return;
    }

    host = a->host_cell;

    if (host < 0 || host >= agents_count || !agents[host].active)
    {
        a->stage = STAGE_FREE;
        a->stage_timer = 0.0f;
        a->host_cell = -1;
        a->ai_state = AI_WANDER;
        a->direction_timer = 0.0f;
        return;
    }

    a->x = agents[host].x;
    a->y = agents[host].y;

    if (a->species == SPECIES_MYCOBACTERIUM)
    {
        return;
    }

    // a amastigota no macrofago nao conta o relogio do ninho: o macrofago
    // infectado a leva ate a celula do musculo, e so la o ninho estoura
    // (spec 01/12 §3)
    if (a->species == SPECIES_TRYPANOSOMA && agents[host].species == SPECIES_MACROPHAGE)
    {
        return;
    }

    if (a->species == SPECIES_PLASMODIUM && puzzle_is(PUZZLE_CYCLE))
    {
        return;
    }

    if (a->species == SPECIES_TRYPANOSOMA && puzzle_is(PUZZLE_INTERCEPT))
    {
        return;
    }

    a->stage_timer -= (float)dt;

    if (a->stage_timer > 0.0f)
    {
        return;
    }

    a->stage_timer = 0.0f;

    if (a->species == SPECIES_PLASMODIUM)
    {
        plasmodium_burst(index);
    }
    else
    {
        trypanosoma_burst(index);
    }
}

// prazo da segunda dose: ao zerar, a bacteria fica resistente ao antibiotico
// que recebeu, e a dose dada se perde (#215); so a Reserva age nela (#216)
static void update_dose(int index, double dt)
{
    if (agents[index].dose_timer <= 0.0f)
    {
        return;
    }

    agents[index].dose_timer -= (float)dt;

    if (agents[index].dose_timer > 0.0f)
    {
        return;
    }

    agents[index].dose_timer = 0.0f;
    agents[index].resistant = true;
    agents[index].resistance = species_resistance(agents[index].species);

    // a primeira resistente abre o card da resistencia e da Reserva (#222)
    queue_card(CARD_RESISTANCE);
    progress.resistances = progress.resistances + 1;

    // relatorio da TB: o MDR que parou no meio do tratamento (02/12)
    if (agents[index].mdr)
    {
        progress.mdr_resistant = progress.mdr_resistant + 1;
    }

    combo_register(false);

    // resistencia criada custa pontos, sem deixar a pontuacao negativa (#215)
    score = score - RESISTANCE_PENALTY;

    if (score < 0)
    {
        score = 0;
    }

    emit_sfx_at(SFX_EVENT_WRONG, agents[index].x, agents[index].y);

    if (agents[index].species == SPECIES_MYCOBACTERIUM)
    {
        // a licao do tratamento longo: parar no meio cria TB resistente (§8.5)
        bark_emit(BARK_TB_STOPPED);
        set_feedback("tratamento interrompido: o bacilo ficou <x:resistente>; só a <wS:Reserva>");
    }
    else if (agents[index].species == SPECIES_GRAM_POSITIVE)
    {
        set_feedback("tratamento incompleto: <x:resistente> à <wR:Ruptura>");
    }
    else
    {
        set_feedback("tratamento incompleto: <x:resistente> à <wD:Dissolução>");
    }

    bark_emit(BARK_RESISTANT);
}

// virus da rajada e esporos do bolor ainda no ar: ja sao ameacas, e caem no
// chao no fim do voo (#86, #229)
static int threats_in_flight(void)
{
    int s;
    int n = 0;

    for (s = 0; s < MAX_ENEMY_SHOTS; s++)
    {
        if (enemy_shots[s].active
            && (enemy_shots[s].kind == SHOT_VIRION || enemy_shots[s].kind == SHOT_SPORE))
        {
            n = n + 1;
        }
    }

    return n;
}

// quantas ameacas ainda estao ativas: celula saudavel nao conta (#26); o virus
// da rajada e o esporo no ar contam (#86, #229); aliado e esporo dormente nao
// sao ameaca (3.0, spec 8.1)
int threats_left()
{
    int i;
    int total = threats_in_flight();

    for (i = 0; i < agents_count; i++)
    {
        // a dormente sem relogio nao segura a sala nem a conclusao (spec §5.1)
        if (agents[i].active && agents[i].species != SPECIES_CELL && !agents[i].ally
            && agents[i].stage != STAGE_DORMANT)
        {
            total = total + 1;
        }
    }

    return total;
}

// a sala atual entra na conta de ameacas? entrada, item, posto e recompensa
// nunca travam, entao o que sobrar nelas nao pesa no total nem na conclusao
static bool phase_room_counts_threats(int room)
{
    const RoomDef* def = level_room(room);

    return def != NULL && (def->type == ROOM_COMBAT || def->type == ROOM_BOSS);
}

// a sala atual entra na conta de ameacas? so combate e chefe travam (QA de 01/12)
bool room_counts_threats(void)
{
    return phase_room_counts_threats(level_current_room());
}

// total de ameacas colocadas nas salas que travam (#19); filhas, virus da
// rajada e esporos somam quando aparecem (#217, #86, #229)
int threats_total()
{
    int boss_threats = boss_threats_spawned();
    int placed = phase_threats + boss_threats;

    // o total nunca fica abaixo do que o jogador ja abateu, nem nas salas que
    // nao contam (um bicho da entrada morto tambem e um abate do orgao)
    if (phase_kills > placed)
    {
        placed = phase_kills;
    }

    // na sala que trava, o vivo entra: os lacaios limpos na derrota do chefe e
    // as salas puladas pelo QA nao podem encolher o total (02/12)
    if (phase_room_counts_threats(level_current_room()))
    {
        int seen = phase_kills + threats_left();

        if (seen > placed)
        {
            placed = seen;
        }
    }

    return placed;
}

// abates do orgao, somados em todas as salas
int threats_neutralized(void)
{
    return phase_kills;
}

// HUD (02/12): abates e total da sala atual; a sala inclui as filhas e os
// lacaios nascidos nela, e os abates dela sobrevivem a ida e volta
int room_threats_neutralized(void)
{
    int room = level_current_room();

    return room >= 0 && room < LEVEL_MAX_ROOMS ? room_kills[room] : 0;
}

int room_threats_total(void)
{
    return room_threats_neutralized() + threats_left();
}

// hipnozoitos dormentes ainda vivos no orgao (a recaida do chefe, Task 8):
// a contagem sobrevive a troca de sala; so cai quando o dormente e eliminado.
// A sala atual entra no maior valor, para o teste que monta o dormente na mao
int hypnozoites_left(void)
{
    int here = 0;
    int i;

    for (i = 0; i < agents_count; i++)
    {
        if (agents[i].active && agents[i].species == SPECIES_PLASMODIUM
            && agents[i].stage == STAGE_DORMANT)
        {
            here = here + 1;
        }
    }

    return here > hypnozoites_alive ? here : hypnozoites_alive;
}

// meta do bonus: os iniciais do orgao menos quem saiu de cena sem leitura (#86,
// #88); a sala atual entra com os seus e o total atravessa as salas
int identification_goal(void)
{
    unsigned int mask = bonus_excluded_mask;
    int excluded = 0;
    int goal;

    while (mask != 0)
    {
        excluded = excluded + (int)(mask & 1u);
        mask = mask >> 1;
    }

    goal = phases[phase_index].count - excluded;
    return goal < 0 ? 0 : goal;
}

// meta do contador de ameacas: os modelos do orgao que sao ameaca. celula,
// aliado e dormente ficam de fora, como na trava da sala (QA de 01/12)
int identification_threat_goal(void)
{
    const Phase* phase = &phases[phase_index];
    int goal = 0;
    int m;

    for (m = 0; m < phase->count; m++)
    {
        int role = member_role(phase, m);

        // o virus nao tem papel proprio no modelo: ele e lido pela hospedeira
        if (phase->members[m].species == SPECIES_VIRUS)
        {
            goal = goal + 1;
        }
        else if (role == ROLE_COCCUS || role == ROLE_BACILLUS || role == ROLE_YEAST
            || role == ROLE_MOLD || role == ROLE_HOST_PARASITE
            || role == ROLE_PARASITE_FREE || role == ROLE_GAMETOCYTE
            || role == ROLE_INFECTED_MACROPHAGE || role == ROLE_MDR)
        {
            goal = goal + 1;
        }
    }

    return goal;
}

// quantas ameacas do orgao ja foram lidas por completo (QA de 01/12)
int identified_threats(void)
{
    return identified_threats_count;
}

// o bonus de +15 foi pago nesta conclusao? a tela de resultados le isso (#67)
bool identification_bonus_awarded()
{
    return bonus_awarded;
}

// pontos que os vitais renderam na conclusao (#218)
int vitals_bonus_awarded(void)
{
    return vitals_bonus;
}

// o disparo esta liberado agora? o HUD usa para o indicador do ataque (#19)
bool attack_ready()
{
    if (player.health <= 0)
    {
        return false;
    }

    if (fire_lock_timer > 0.0)
    {
        return false;
    }

    if (defense_timer > 0.0)
    {
        return false;
    }

    return attack_cooldown_timer <= 0.0;
}

// fracao restante da recarga do ataque: 1 logo depois do disparo, 0 quando pronto
// (a defesa ativa tambem bloqueia o disparo, mas nao gasta a recarga)
float attack_cooldown_left()
{
    if (attack_cooldown_timer <= 0.0)
    {
        return 0.0f;
    }

    return (float)(attack_cooldown_timer / ATTACK_COOLDOWN);
}

// true enquanto a trava da arma errada segura o disparo (RF-06)
bool fire_locked()
{
    return fire_lock_timer > 0.0;
}

// fracao restante da trava: 1 logo depois do erro, 0 quando o disparo volta
float fire_lock_left()
{
    if (fire_lock_timer <= 0.0)
    {
        return 0.0f;
    }

    return (float)(fire_lock_timer / FIRE_LOCK_TIME);
}

// a fase ja foi concluida? a #70 le isso para entrar em Resultados (#26)
bool phase_completed()
{
    return phase_finished;
}

// barra em segmentos: multiplica antes de dividir para 30 de 100 dar 3, nao 4
int life_segments(float value, float max)
{
    int n;

    if (max <= 0.0f)
    {
        return 0;
    }

    n = (int)ceilf(value * (float)LIFE_SEGMENTS / max);

    if (n < 0)
    {
        return 0;
    }

    if (n > LIFE_SEGMENTS)
    {
        return LIFE_SEGMENTS;
    }

    return n;
}

// pulso do coracao: linear entre 0,4 s (vitais 0) e 1 s (vitais cheios)
float heart_period(float vitals)
{
    float t = vitals / PATIENT_VITALS_MAX;
    float period;

    if (t < 0.0f)
    {
        t = 0.0f;
    }

    if (t > 1.0f)
    {
        t = 1.0f;
    }

    period = HEART_PERIOD_EMPTY + (HEART_PERIOD_FULL - HEART_PERIOD_EMPTY) * t;

    // a vegetacao vencida limpa a valva: o ritmo do Leo desacelera pelo resto
    // do orgao (02/12); o boss_reset do proximo orgao/continue desfaz
    if (boss.kind == BOSS_VEGETATION && boss.defeated)
    {
        period = period * (1.0f + CARDIAC_SLOW);
    }

    return period;
}

// o sangue do Leo e o unico orgao com o ciclo cardiaco pesando no jogo
bool cardiac_blood_organ(void)
{
    const char* key;

    if (phase_index < 0 || phase_index >= PHASE_COUNT)
    {
        return false;
    }

    key = phases[phase_index].key;

    return key != NULL && strcmp(key, "leo_sangue") == 0;
}

// febre: a sala marcada roda 25% mais depressa enquanto houver ameaca viva (02/12)
static float cardiac_tachy(void)
{
    const RoomDef* def;

    if (!cardiac_blood_organ())
    {
        return 1.0f;
    }

    def = level_room(level_current_room());

    if (def == NULL || !def->fever || threats_left() <= 0)
    {
        return 1.0f;
    }

    return CARDIAC_TACHY;
}

// periodo do ciclo com a febre aplicada; a fase e o resto dele
static float cardiac_period(void)
{
    return heart_period(patient_vitals) / cardiac_tachy();
}

float cardiac_beat_period(void)
{
    return cardiac_period();
}

// fase do ciclo em [0,1): 0 e a virada para a sistole, 1/3 e o fim dela
float cardiac_phase(void)
{
    float period = cardiac_period();

    if (period <= 0.0f)
    {
        return 0.0f;
    }

    return (float)(fmod(match_time, (double)period) / (double)period);
}

bool cardiac_systole(void)
{
    return cardiac_phase() < CARDIAC_SYSTOLE_END;
}

// primeira valva de cada tipo fechando na cara do nanobo: a linha curta de
// consolidacao, uma vez por partida (02/12). O texto cabe na placa do aviso
void valve_consolidation(bool semilunar)
{
    static bool told[2] = { false, false };
    static double note_time = -1.0;
    int which = semilunar ? 1 : 0;

    // partida nova: match_time voltou a zero (reset_match nao limpa estaticos)
    if (match_time < note_time)
    {
        told[0] = false;
        told[1] = false;
    }

    note_time = match_time;

    if (told[which])
    {
        return;
    }

    told[which] = true;

    if (semilunar)
    {
        set_feedback("valva aórtica: abre quando o ventrículo contrai. entre na sístole");
    }
    else
    {
        set_feedback("valva mitral: abre quando o ventrículo relaxa. espere a diástole");
    }
}

// mira: travada quando o disparo nao vai sair, em recarga, ou pronta
AimFrame aim_frame(void)
{
    if (defense_state() == 1 || fire_locked()
        || (player.laser == LASER_RESERVE && reserve_charges_left() <= 0))
    {
        return AIM_LOCKED;
    }

    if (!attack_ready())
    {
        return AIM_RELOAD;
    }

    return AIM_READY;
}

// aviso de objetivo: a fase rearma o disparo e o update_match o conduz
static ObjectiveGoal objective_last = GOAL_PHASE;
static ObjectiveGoal objective_shown = GOAL_PHASE;

// so sobram bacterias resistentes, sem Reserva e sem ameaca no ar: a equipe as
// isola ao conter a sala, senao a fase ficaria sem fim (D1)
bool resistant_isolation_pending(void)
{
    int i;
    int found = 0;

    if (!phase_has_bacteria() || reserve_charges_left() != 0 || threats_in_flight() != 0)
    {
        return false;
    }

    for (i = 0; i < agents_count; i++)
    {
        if (!agents[i].active || agents[i].species == SPECIES_CELL)
        {
            continue;
        }

        if (!species_is_bacterium(agents[i].species) || !agents[i].resistant)
        {
            return false;
        }

        found = found + 1;
    }

    return found > 0;
}

ObjectiveGoal objective_goal(void)
{
    // sala do chefe: enquanto ele vive, a meta e derrubá-lo; a saida so vale
    // depois do abate (Task 7)
    if (boss_active() && !boss_defeated())
    {
        return GOAL_PHASE;
    }

    if (boss_defeated())
    {
        return GOAL_DESTINATION;
    }

    return (threats_left() == 0 || resistant_isolation_pending()) ? GOAL_DESTINATION : GOAL_PHASE;
}

float objective_notice_left(void)
{
    return objective_left;
}

ObjectiveGoal objective_notice_goal(void)
{
    return objective_shown;
}

// dispara no primeiro quadro e a cada virada; com card na tela o tempo nao corre
static void update_objective_notice(double dt)
{
    ObjectiveGoal goal = objective_goal();

    if (objective_armed)
    {
        objective_armed = false;
        objective_last = goal;
        objective_shown = goal;
        objective_left = OBJECTIVE_NOTICE_TIME;
        objective_since = 0.0f;
    }
    else if (goal != objective_last)
    {
        objective_last = goal;
        objective_shown = goal;

        // virada logo depois da outra so troca a meta: nao vira um segundo aviso
        if (objective_since >= OBJECTIVE_REPEAT_GAP)
        {
            objective_left = OBJECTIVE_NOTICE_TIME;
        }

        objective_since = 0.0f;
    }

    if (pending_card() != CARD_NONE)
    {
        return;
    }

    objective_since = objective_since + (float)dt;
    objective_left = objective_left - (float)dt;

    if (objective_left < 0.0f)
    {
        objective_left = 0.0f;
    }
}

// conclusao: sem ameacas e com o nanobo na saida do orgao, uma vez por partida (#26)
static void conclude_phase_if_ready()
{
    if (phase_finished || player.health <= 0 || patient_vitals <= 0.0f)
    {
        return;
    }

    // orgao ainda sem salas: conclui como o 2.x, sem mapa, para a run do Leo
    // nao travar antes da Task 10/11 (ver start_phase)
    if (!legacy_placeholder
        && (threats_left() > 0 || !level_exit_open() || !level_player_on_exit()))
    {
        return;
    }

    phase_finished = true;
    emit_sfx(SFX_EVENT_PHASE_DONE);

    // o paciente mais estavel rende mais: vitais x 0,5 no fim da fase (#218)
    vitals_bonus = (int)(patient_vitals * VITALS_BONUS_RATE);
    score = score + vitals_bonus;

    // bonus de identificacao completa, so na conclusao e so uma vez (#67); o
    // contador do HUD conta so as ameacas, entao ler todas elas ja paga o
    // bonus, como ler todos os agentes pagava (QA de 01/12)
    if (identified_count == identification_goal()
        || (identification_threat_goal() > 0
            && identified_threats() >= identification_threat_goal()))
    {
        score = score + IDENTIFICATION_BONUS;
        bonus_awarded = true;
    }
}

// vitais do paciente ao fim da fase anterior a de fungos, lidos antes do piso
// do interludio (#231); com a rota, essa fase pode ser a 1 ou a 2 (D8c)
static float vitals_before_fungi = 0.0f;

// esporos no chao com que a Fase 3 comecou (#231)
static int spore_load_applied = 0;

// parte deles que veio da espera da rota, nao da defesa fraca (D8c)
static int spore_wait_applied = 0;

// esporos extras da Fase 3 (D4): 1 se os vitais fecharam a fase anterior abaixo de 80,
// +1 se abaixo de 60, +1 por carga da Reserva gasta na run; teto 4
int spore_load(float vitals, int reserve_spent)
{
    int extras = (vitals < 80.0f ? 1 : 0) + (vitals < 60.0f ? 1 : 0) + reserve_spent;

    if (extras < 0)
    {
        extras = 0;
    }

    return extras > SPORE_LOAD_MAX ? SPORE_LOAD_MAX : extras;
}

int spore_load_current(void)
{
    return spore_load_applied;
}

int spore_wait_current(void)
{
    return spore_wait_applied;
}

// microbiota inicial do intestino (spec §8.2.5): seis aliados menos uma carga
// de Reserva gasta no caso e um a cada tres tiros errados, com piso de 2
int microbiota_start(int reserve_spent, int wrong_shots)
{
    int count;

    if (reserve_spent < 0)
    {
        reserve_spent = 0;
    }

    if (wrong_shots < 0)
    {
        wrong_shots = 0;
    }

    count = MICROBIOTA_START_MAX - (reserve_spent + wrong_shots / 3);

    if (count < MICROBIOTA_START_MIN)
    {
        count = MICROBIOTA_START_MIN;
    }

    return count;
}

// pousa um esporo no ponto se ele estiver livre: longe de todo agente vivo e do nanobo
static bool seed_spore_at(float px, float py)
{
    int i;

    for (i = 0; i < agents_count; i++)
    {
        if (agents[i].active
            && fabsf(agents[i].x - px) < SPORE_CLEARANCE
            && fabsf(agents[i].y - py) < SPORE_CLEARANCE)
        {
            return false;
        }
    }

    if (fabsf(player.x - px) < SPORE_CLEARANCE && fabsf(player.y - py) < SPORE_CLEARANCE)
    {
        return false;
    }

    return spawn_ground_spore(px, py) != -1;
}

// poe n esporos no chao da sala atual, a partir de um tile de chao sorteado (#231)
static void spore_seed_ground(int n)
{
    const RoomDef* def = level_room(level_current_room());
    float ox;
    float oy;
    int total = ROOM_ROWS * ROOM_COLS;
    int start;
    int placed = 0;
    int k;

    if (def == NULL)
    {
        spore_load_applied = 0;
        return;
    }

    ox = level_room_origin_x(level_current_room());
    oy = level_room_origin_y(level_current_room());
    start = rand() % total;

    for (k = 0; k < total && placed < n; k++)
    {
        int p = (start + k) % total;
        int row = p / ROOM_COLS;
        int col = p % ROOM_COLS;

        if (def->grid[row][col] != '.')
        {
            continue;
        }

        if (seed_spore_at(ox + (float)col * (float)TILE + (float)TILE / 2.0f,
            oy + (float)row * (float)TILE + (float)TILE / 2.0f))
        {
            placed = placed + 1;
        }
    }

    spore_load_applied = placed;
}

// sala e tile do @ da fase carregada; -1 quando nenhuma sala tem partida
static int find_start_tile(int* row, int* col)
{
    int r;
    int y;
    int x;

    for (r = 0; r < level_room_count(); r++)
    {
        const RoomDef* def = level_room(r);

        for (y = 0; y < ROOM_ROWS; y++)
        {
            for (x = 0; x < ROOM_COLS; x++)
            {
                if (def->grid[y][x] == '@')
                {
                    *row = y;
                    *col = x;
                    return r;
                }
            }
        }
    }

    return -1;
}

// comeca partida nova: o encontro e o nanobo voltam ao estado inicial
// zera o estado transitorio de uma fase e coloca os agentes dela no mundo (#M4)
static void start_phase(int index)
{
    int i;
    bool same_organ = phase_index >= 0 && index == phase_index;

    // ao trocar de orgao, os tiros errados do anterior entram na conta do caso
    // (a microbiota do intestino desconta esse total, spec §8.2.5)
    if (phase_index >= 0 && index != phase_index)
    {
        case_wrong_before = case_wrong_before + progress.wrong_decisions;
    }

    // a foto dos totais no comeco do orgao: o continue restaura e recomeca o
    // orgao sem contar duas vezes o que a tentativa abandonada somou (task 6)
    organ_run_snapshot = run_progress;

    phase_index = index;
    agents_count = 0;
    room_agents_restore(NULL, 0, 0);
    puzzle_reset();

    // cada orgao zera o teto das falas e guarda a conversa de entrada (F2c);
    // ela entra na fila no primeiro quadro do GAME, ja com a partida valendo.
    // o CONTINUAR recomeca o mesmo orgao e nao repete a abertura (QA de 01/12)
    bark_reset_organ();
    low_vitals_warned = false;
    room_lock_warned = false;

    if (!same_organ)
    {
        snprintf(entrance_id, sizeof(entrance_id), "entrada_%s", phases[index].key);
        entrance_pending = true;
    }

    // os tiros inimigos da run anterior saem antes da conta: esporo ou virus
    // ainda no ar nao pode somar ameaca na fase nova (#236, #229)
    for (i = 0; i < MAX_ENEMY_SHOTS; i++)
    {
        enemy_shots[i].active = false;
    }

    // ameacas da fase: cada sala que trava soma as suas quando e colocada
    phase_threats = 0;
    phase_kills = 0;
    memset(room_kills, 0, sizeof(room_kills));
    bonus_excluded_mask = 0;
    hypnozoites_alive = 0;
    hypnozoite_room = -2;
    hypnozoite_warned = false;

    player.x = PLAYER_START_X;
    player.y = PLAYER_START_Y;
    player.facing = PLAYER_FACING_DOWN;
    player.vx = 0.0f;
    player.vy = 0.0f;

    // a integridade do nanobo enche em cada fase; os vitais do paciente nao (#234)
    player.health = PLAYER_MAX_HEALTH;

    hint_target = -1;
    tutorial_index = -1;

    legacy_placeholder = phases[index].room_files == NULL || phases[index].room_count <= 0;

    if (legacy_placeholder)
    {
        // orgao ainda sem salas: limpa as salas do orgao anterior para nao
        // desenhar/simular o mapa errado enquanto a fase conclui
        level_unload();
    }
    else if (level_load_organ(index))
    {
        int start_row = 0;
        int start_col = 0;
        int start_room = find_start_tile(&start_row, &start_col);

        if (start_room != -1)
        {
            player.x = level_room_origin_x(start_room)
                + (float)start_col * (float)TILE + (float)TILE / 2.0f;
            player.y = level_room_origin_y(start_room)
                + (float)start_row * (float)TILE + (float)TILE / 2.0f;
            level_set_current_room(start_room);
        }
    }

    // deixados por ultimo na rota, os virus comecam ROUTE_WAIT_LYSOGENIC mais
    // curtos (D8c)
    if (phase_position(index) == 3)
    {
        for (i = 0; i < agents_count; i++)
        {
            if (agents[i].species == SPECIES_VIRUS && agents[i].host_cell != -1)
            {
                agents[i].lysogenic_timer = fmaxf(
                    agents[i].lysogenic_timer - ROUTE_WAIT_LYSOGENIC,
                    ROUTE_WAIT_LYSOGENIC_FLOOR);
            }
        }
    }

    // a Fase 3 abre com esporos no chao conforme o estado do paciente (#231, D4)
    spore_load_applied = 0;
    spore_wait_applied = 0;

    // interludio no hospital: entra na fila antes dos cards da fase (diario);
    // a rota trocada tem texto proprio: virus em 3o e fungos em 2o (D8c)
    if (phase_has_viruses())
    {
        queue_card(phase_position(index) == 3 ? CARD_INTERLUDE_2_LATE : CARD_INTERLUDE_2);
    }

    if (phase_has_fungi())
    {
        // o pulmao deixado por ultimo numa rota escolhida ganha esporo, no teto (D8c)
        int defense = spore_load(vitals_before_fungi, run_progress.reserve_spent);
        int load = defense;

        if (route_chosen && phase_position(index) == 3)
        {
            load = load + ROUTE_WAIT_SPORES;
        }

        if (load > SPORE_LOAD_MAX)
        {
            load = SPORE_LOAD_MAX;
        }

        queue_card(phase_position(index) == 2 ? CARD_INTERLUDE_3_EARLY : CARD_INTERLUDE_3);
        spore_seed_ground(load);

        // o que passou da carga da defesa fraca e a espera; sem ponto livre, a
        // espera e a primeira a ficar de fora
        spore_wait_applied = spore_load_applied > defense ? spore_load_applied - defense : 0;

        // a Fase 3 abre explicando por que o fungo aproveita o paciente fraco (#232)
        queue_card(CARD_WEAKENED);
    }

    // as fichas de conceito do caso entram sem depender de um bicho no mapa
    if (!same_organ)
    {
        unlock_case_concepts(phases[index].case_id);
    }

    key_up = false;
    key_down = false;
    key_left = false;
    key_right = false;

    identified_count = 0;
    identified_threats_count = 0;

    // contadores do resumo educativo voltam a zero a cada fase (#200)
    progress.scans_gram_positive = 0;
    progress.scans_gram_negative = 0;
    progress.correct_decisions = 0;
    progress.wrong_decisions = 0;
    progress.cell_attacks = 0;
    progress.treatments_completed = 0;
    progress.resistances = 0;
    progress.reserve_on_resistant = 0;
    progress.reserve_on_common = 0;
    progress.shape_guesses = 0;
    progress.viruses_neutralized = 0;
    progress.cells_lysed = 0;
    progress.cells_burst = 0;
    progress.yeasts_eliminated = 0;
    progress.molds_eliminated = 0;
    progress.antibiotic_on_fungus = 0;
    progress.resistants_isolated = 0;
    progress.cells_lost = 0;
    progress.antibody_on_cell = 0;
    progress.spore_bursts = 0;
    progress.new_infections = 0;
    progress.gametocytes_escaped = 0;
    progress.mdr_treated = 0;
    progress.mdr_resistant = 0;

    phase_finished = false;
    bonus_awarded = false;
    vitals_bonus = 0;
    feedback = NULL;
    feedback_next = NULL;
    feedback_timer = 0.0;
    match_time = 0;
    invulnerability_timer = 0.0;
    defense_timer = 0.0;
    defense_cooldown_timer = 0.0;
    attack_cooldown_timer = 0.0;
    fire_lock_timer = 0.0;

    // as cargas da Reserva voltam a cada fase; fora da Fase 1 ela nao existe (#216)
    reserve_left = RESERVE_CHARGES;

    // cada fase mostra so as suas ferramentas: a fonte e phases[index].tools
    // (task 6); a Fase 2 comeca nos anticorpos, a Fase 3 na Ruptura
    if (phases[index].tool_count > 0)
    {
        player.laser = phases[index].tools[0];
    }
    else
    {
        player.laser = LASER_GRAM_POSITIVE;
    }

    // as ferramentas com que o orgao comeca ja estao no fichario
    for (i = 0; i < phases[index].tool_count; i++)
    {
        const char* weapon_id = laser_codex_id(phases[index].tools[i]);

        if (weapon_id != NULL)
        {
            codex_hear(weapon_id);
        }
    }

    // fase nova comeca sem projetil na tela; os dos invasores ja sairam (#236)
    for (i = 0; i < MAX_PROJECTILES; i++)
    {
        projectiles[i].active = false;
    }

    // nem perigos no mapa (#237)
    for (i = 0; i < MAX_HAZARDS; i++)
    {
        hazards[i].active = false;
    }

    scan_target = -1;

    // o aviso de objetivo volta no primeiro quadro da fase
    objective_armed = true;
    objective_left = 0.0f;
    objective_since = 0.0f;
    objective_last = GOAL_PHASE;
    objective_shown = GOAL_PHASE;

    // 3.0: o orgao comeca com os coletaveis limpos, a Reserva e o Pulso cheios
    // e o combo zerado; o continue reaproveita este mesmo caminho
    items_start_organ(index);
    score_start_organ();

    // a nota do orgao olha o que este orgao rendeu contra o par dele; sem as
    // salas do 3.0, o alvo de tempo cai num valor de seguranca de 5 min
    {
        int max_points = phase_threats * SCORE_PER_THREAT + IDENTIFICATION_BONUS
            + (int)(PATIENT_VITALS_MAX * VITALS_BONUS_RATE);
        float target_time = 0.0f;
        int r;

        for (r = 0; r < level_room_count(); r++)
        {
            const RoomDef* room = level_room(r);

            if (room != NULL)
            {
                target_time = target_time + room->target_time;
            }
        }

        if (target_time <= 0.0f)
        {
            target_time = 300.0f;
        }

        score_set_organ_par(max_points, target_time);
    }

    // chefe e puzzle nao sobrevivem a troca de orgao nem ao continue (task 6)
    boss_reset();
    boss.active = false;
    boss.defeated = false;

    // a camera ja nasce no lugar certo do mundo novo
    update_camera();
}

// comeca uma run nova na Fase 1: pontuacao e tempo da run zerados (#M4)
void reset_match()
{
    // 3.0: partida nova zera combo, continues e itens do caso (task 6)
    score_reset_case();
    items_reset_case();

    score = 0;
    last_kill_pts = 0;
    run_time = 0;

    run_progress.threats = 0;
    run_progress.neutralized = 0;
    run_progress.agents = 0;
    run_progress.identified = 0;
    run_progress.reserve_spent = 0;
    vitals_before_fungi = 0.0f;
    spore_load_applied = 0;
    spore_wait_applied = 0;

    // os vitais do paciente so enchem numa run nova; entre as fases continuam (#218, #234)
    patient_vitals = PATIENT_VITALS_MAX;

    // cada card aparece uma vez por partida (#222)
    for (int c = 0; c < CARD_COUNT; c++)
    {
        card_shown[c] = false;
        card_waiting[c] = false;
        card_note[c] = 0;
    }

    card_notes_given = 0;

    // falas e conversas de uma run nova comecam limpas (F2c)
    reset_announcements();

    // a rota volta para a ordem de hoje e fica pendente ate o fim da Fase 1 (D8c);
    // os casos 2 a 4 tem dois orgaos e nenhuma rota (spec de conteudo, §1.1)
    phase_step = 0;
    route_chosen = false;
    case_wrong_before = 0;
    phase_index = -1;

    if (run_case == CASE_LEO)
    {
        phase_order[0] = 0;
        phase_order[1] = PHASE_VIRUSES;
        phase_order[2] = PHASE_FUNGI;
        phase_order[3] = PHASE_INTESTINE;
        run_length = cases[CASE_LEO].organ_count;

        if (run_length > RUN_MAX_ORGANS)
        {
            run_length = RUN_MAX_ORGANS;
        }
    }
    else
    {
        int second = cases[run_case].organ_second;

        phase_order[0] = cases[run_case].organ_first;
        phase_order[1] = second;
        run_length = second >= 0 ? 2 : 1;
    }

    start_phase(phase_order[0]);
}

// caso novo: a run zera, o Top 10 passa a ser o do caso e o primeiro orgao entra
void start_case(CaseId c)
{
    if (c < CASE_LEO || c >= CASE_COUNT)
    {
        return;
    }

    run_case = c;
    ranking_select_case(c);
    reset_match();
}

CaseId current_case(void)
{
    return run_case;
}

// comeca uma fase da run (o continue usa o mesmo caminho no fim do arquivo)

// quantas fases a partida tem e em qual delas o jogo esta
int phase_count()
{
    return run_length;
}

int current_phase()
{
    return phase_index + 1;
}

// agentes que a fase atual colocou no mundo: 9 na Fase 1, 6 na Fase 2 (#M4)
int agents_total()
{
    return agents_count;
}

// pontos do ultimo abate (0 para filha, broto e esporo)
int last_kill_points(void)
{
    return last_kill_pts;
}

// a composicao da sala atual, sem as filhas da divisao (#217)
int agents_initial(void)
{
    if (level_room_count() > 0)
    {
        return room_initial_agents;
    }

    return phases[phase_index].count;
}

// a dica some sozinha quando o agente dela sai de cena (#219)
int tutorial_hint_target(void)
{
    if (hint_target < 0 || hint_target >= agents_count || !agents[hint_target].active)
    {
        return -1;
    }

    return hint_target;
}

// a fase atual tem pelo menos uma bacteria
bool phase_has_bacteria()
{
    int i;

    for (i = 0; i < agents_count; i++)
    {
        if (species_is_bacterium(agents[i].species))
        {
            return true;
        }
    }

    return false;
}

// true quando os Resultados devem carregar outra fase (#M4); vale nas duas rotas
bool has_next_phase()
{
    return phase_step + 1 < run_length;
}

// Resultados (ou a rota) -> proxima fase na ordem: a pontuacao da run continua (#M4)
void start_next_phase()
{
    if (has_next_phase())
    {
        int next = phase_order[phase_step + 1];

        // guarda os vitais antes do piso: e deles que a fase de fungos tira a
        // carga, venha ela em 2o ou em 3o (#231, D8c)
        if (next == PHASE_FUNGI)
        {
            vitals_before_fungi = patient_vitals;
        }

        // o interludio recupera o paciente ate no minimo 60 (#218)
        if (patient_vitals < VITALS_MIN_BETWEEN)
        {
            patient_vitals = VITALS_MIN_BETWEEN;
        }

        phase_step = phase_step + 1;
        start_phase(next);
    }
}

// a rota so se escolhe na Fase 1, uma vez por partida (D8c)
bool route_choice_pending(void)
{
    return run_case == CASE_LEO && phase_step == 0 && !route_chosen;
}

// botao 0 da rota: vias aereas (virus); botao 1: pulmao (fungos)
int route_option(int k)
{
    if (k == 0)
    {
        return PHASE_VIRUSES;
    }

    if (k == 1)
    {
        return PHASE_FUNGI;
    }

    return -1;
}

// a fase escolhida vem em 2o e a outra fica por ultimo
void choose_route(int phase)
{
    if (!route_choice_pending() || (phase != PHASE_VIRUSES && phase != PHASE_FUNGI))
    {
        return;
    }

    phase_order[1] = phase;
    phase_order[2] = phase == PHASE_VIRUSES ? PHASE_FUNGI : PHASE_VIRUSES;
    route_chosen = true;
}

// 1, 2 ou 3 na ordem jogada; 0 para indice fora das fases
int phase_position(int phase)
{
    int i;

    for (i = 0; i < run_length; i++)
    {
        if (phase_order[i] == phase)
        {
            return i + 1;
        }
    }

    return 0;
}

// mantem o agente dentro da sala e inverte o sentido quando ele bate
static void bounce_agent_off_bounds(int index)
{
    float r = agent_radius(index);
    int room = level_room_at(agents[index].x, agents[index].y);
    float min_x;
    float max_x;
    float min_y;
    float max_y;

    if (room == -1)
    {
        room = level_current_room();
    }

    if (room == -1)
    {
        return;
    }

    min_x = level_room_origin_x(room) + r;
    max_x = level_room_origin_x(room) + (float)ROOM_PX_W - r;
    min_y = level_room_origin_y(room) + r;
    max_y = level_room_origin_y(room) + (float)ROOM_PX_H - r;

    if (agents[index].x < min_x)
    {
        agents[index].x = min_x;
        agents[index].dx = -agents[index].dx;
    }
    else if (agents[index].x > max_x)
    {
        agents[index].x = max_x;
        agents[index].dx = -agents[index].dx;
    }

    if (agents[index].y < min_y)
    {
        agents[index].y = min_y;
        agents[index].dy = -agents[index].dy;
    }
    else if (agents[index].y > max_y)
    {
        agents[index].y = max_y;
        agents[index].dy = -agents[index].dy;
    }

    // parede, pilar e porta fechada: sai pelo lado em que entrou e o sentido
    // que apontava para dentro vira (D8a)
    {
        float old_x = agents[index].x;
        float old_y = agents[index].y;

        push_out_of_solids(&agents[index].x, &agents[index].y, r);

        if ((agents[index].x - old_x) * agents[index].dx < 0.0f)
        {
            agents[index].dx = -agents[index].dx;
        }

        if ((agents[index].y - old_y) * agents[index].dy < 0.0f)
        {
            agents[index].dy = -agents[index].dy;
        }
    }
}

// a hifa e parede: o nanobo recua do segmento que toca; os agentes passam
// por ela e a celula nunca e movida (#229)
static void push_player_off_hypha(void)
{
    int i;
    int k;
    float reach = (float)(PLAYER_RADIUS + HYPHA_RADIUS);

    for (i = 0; i < agents_count; i++)
    {
        if (!agents[i].active || agents[i].species != SPECIES_MOLD)
        {
            continue;
        }

        for (k = 1; k <= agents[i].hypha_len; k++)
        {
            float sx;
            float sy;
            float dx;
            float dy;
            float dist;

            hypha_segment(i, k, &sx, &sy);
            dx = player.x - sx;
            dy = player.y - sy;

            if (dx * dx + dy * dy >= reach * reach)
            {
                continue;
            }

            dist = sqrtf(dx * dx + dy * dy);

            // centro exato do segmento: recua para o lado da hifa
            if (dist < 0.001f)
            {
                dx = -agents[i].hypha_dy;
                dy = agents[i].hypha_dx;
                dist = 1.0f;
            }

            // meio pixel alem do alcance: parado ao lado da parede, o toque
            // (que usa <=) nao fere de novo a cada segundo
            player.x = sx + dx / dist * (reach + 0.5f);
            player.y = sy + dy / dist * (reach + 0.5f);
        }
    }

}

// o corpo do chefe e solido: o nanobo recua ate a borda dele e o toque fere,
// com a mesma invulnerabilidade do contato com invasor (QA de 01/12)
static void collide_boss_body(void)
{
    float dx;
    float dy;
    float dist;
    float reach;

    if (!boss_active() || boss_defeated())
    {
        return;
    }

    reach = boss.radius + (float)PLAYER_RADIUS;
    dx = player.x - boss.x;
    dy = player.y - boss.y;

    if (dx * dx + dy * dy >= reach * reach)
    {
        return;
    }

    dist = sqrtf(dx * dx + dy * dy);

    if (dist < 0.001f)
    {
        dx = 1.0f;
        dy = 0.0f;
        dist = 1.0f;
    }

    // meio pixel alem do alcance: parado na borda, o toque nao fere a cada quadro
    player.x = boss.x + dx / dist * (reach + 0.5f);
    player.y = boss.y + dy / dist * (reach + 0.5f);

    if (damage_player(contact_damage_amount()))
    {
        set_feedback("o corpo do chefe fere: <x:perdi integridade>");
    }
}

// celulas do paciente (02/12): a celula e corpo fixo que cede no aperto e a
// saudavel deriva devagar e foge do inimigo; as duas correcoes do nanobo tem
// teto e nunca o jogam para o outro lado do centro de uma celula
#define CELL_COLLIDE_ITERATIONS 3
#define CELL_YIELD_STEP 2.0f
#define MOLD_TOUCH_MARGIN 0.5f
#define CELL_DRIFT_SPEED 10.0f
#define CELL_FLEE_SPEED 30.0f
#define CELL_FLEE_RANGE 90.0f
#define CELL_HOME_RADIUS 48.0f
#define CELL_MIN_GAP (2 * CELL_RADIUS + 2 * PLAYER_RADIUS + 8)
#define CELL_TURN_MIN 2.0f
#define CELL_TURN_MAX 4.0f

// folga da celula ate parede, porta fechada, valvula e pilar: o nanobo passa
// entre a celula e o solido (2 * PLAYER_RADIUS + 8); a casa que ja nasce mais
// perto fica presa a folga dela (spec de 02/12)
#define CELL_WALL_CLEARANCE (2.0f * PLAYER_RADIUS + 8.0f)

// nanobo preso contra a celula: depois de meio segundo empurrando ele desliza a
// celula de lado, ate 32 px da casa; a celula fixa volta a 10 px/s (02/12)
#define CELL_NUDGE_HOLD 0.5f
#define CELL_NUDGE_SPEED 20.0f
#define CELL_NUDGE_RADIUS 32.0f
#define CELL_NUDGE_MIN_SPEED 10.0f
#define CELL_NUDGE_DOT 0.35f
#define CELL_RETURN_SPEED 10.0f

// sobreposicao do nanobo com um corpo fixo (celula ou colonia de bolor); a
// normal vai do corpo para o nanobo e depth e o quanto ele invadiu
static bool player_hits_fixed_body(int index, float margin, float* nx, float* ny,
    float* depth)
{
    float reach;
    float dx;
    float dy;
    float d2;
    float dist;

    if (!agents[index].active || virus_inside(index))
    {
        return false;
    }

    if (agents[index].species != SPECIES_CELL && agents[index].species != SPECIES_MOLD)
    {
        return false;
    }

    reach = (float)PLAYER_RADIUS + agent_radius(index) + margin;
    dx = player.x - agents[index].x;
    dy = player.y - agents[index].y;
    d2 = dx * dx + dy * dy;

    if (d2 >= reach * reach)
    {
        return false;
    }

    dist = sqrtf(d2);

    if (dist < 0.001f)
    {
        *nx = 1.0f;
        *ny = 0.0f;
        dist = 1.0f;
    }
    else
    {
        *nx = dx / dist;
        *ny = dy / dist;
    }

    *depth = reach - dist;
    return true;
}

// nanobo contra celula e colonia: os empurroes de todos os corpos tocados somam
// e o resultado e aplicado de uma vez, ate tres vezes, cada volta reencostando
// na parede. o aperto que sobra faz a celula ceder 2 px por quadro, abrindo o
// bolsao entre duas celulas ou entre a celula e a parede (spec de 02/12)
static void resolve_player_fixed_bodies(void)
{
    bool touched[MAX_AGENTS];
    float touch_nx[MAX_AGENTS];
    float touch_ny[MAX_AGENTS];
    float touch_reach[MAX_AGENTS];
    int i;
    int iter;

    for (i = 0; i < agents_count; i++)
    {
        float nx = 0.0f;
        float ny = 0.0f;
        float depth = 0.0f;
        float margin = agents[i].species == SPECIES_MOLD ? MOLD_TOUCH_MARGIN : 0.0f;

        touched[i] = player_hits_fixed_body(i, margin, &nx, &ny, &depth);
        touch_nx[i] = nx;
        touch_ny[i] = ny;
        touch_reach[i] = (float)PLAYER_RADIUS + agent_radius(i) + margin;
    }

    for (iter = 0; iter < CELL_COLLIDE_ITERATIONS; iter++)
    {
        float push_x = 0.0f;
        float push_y = 0.0f;
        float length;
        float reach = 0.0f;
        bool any = false;

        for (i = 0; i < agents_count; i++)
        {
            float nx;
            float ny;
            float depth;
            float margin = agents[i].species == SPECIES_MOLD ? MOLD_TOUCH_MARGIN : 0.0f;
            float body_reach = (float)PLAYER_RADIUS + agent_radius(i) + margin;

            if (!player_hits_fixed_body(i, margin, &nx, &ny, &depth))
            {
                continue;
            }

            push_x = push_x + nx * depth;
            push_y = push_y + ny * depth;
            any = true;

            if (body_reach > reach)
            {
                reach = body_reach;
            }
        }

        if (!any)
        {
            break;
        }

        // um empurrao maior que o alcance viraria um salto para o outro lado da
        // celula: o teto da correcao do quadro e o proprio alcance
        length = sqrtf(push_x * push_x + push_y * push_y);

        if (length > reach && length > 0.001f)
        {
            push_x = push_x * reach / length;
            push_y = push_y * reach / length;
        }

        player.x = player.x + push_x;
        player.y = player.y + push_y;
        push_out_of_solids(&player.x, &player.y, (float)PLAYER_RADIUS);

        // o nanobo nao atravessa o centro de um corpo que ja tocava: volta para
        // a superficie do lado de onde veio (sem tunelamento)
        for (i = 0; i < agents_count; i++)
        {
            float dx;
            float dy;

            if (!touched[i])
            {
                continue;
            }

            dx = player.x - agents[i].x;
            dy = player.y - agents[i].y;

            if (dx * touch_nx[i] + dy * touch_ny[i] < 0.0f)
            {
                player.x = agents[i].x + touch_nx[i] * touch_reach[i];
                player.y = agents[i].y + touch_ny[i] * touch_reach[i];
            }
        }

        push_out_of_solids(&player.x, &player.y, (float)PLAYER_RADIUS);
    }

    // o aperto que tres voltas nao resolveram: a celula cede, ate 2 px no
    // quadro, e a parede decide se ela cabe ali; a colonia de bolor nao anda
    for (i = 0; i < agents_count; i++)
    {
        float nx;
        float ny;
        float depth;
        float step;

        if (agents[i].species != SPECIES_CELL
            || !player_hits_fixed_body(i, 0.0f, &nx, &ny, &depth))
        {
            continue;
        }

        step = fminf(depth, CELL_YIELD_STEP);
        agents[i].x = agents[i].x - nx * step;
        agents[i].y = agents[i].y - ny * step;
        push_out_of_solids(&agents[i].x, &agents[i].y, agent_radius(i));
    }
}

// separa agentes sobrepostos entre si e do nanobo
static void collide_agents()
{
    int i;
    int j;
    float min_dist;
    float player_reach;

    push_player_off_hypha();

    for (i = 0; i < agents_count; i++)
    {
        float dx;
        float dy;
        float dist;
        float nx;
        float ny;

        // o virus de dentro da celula nao colide: ele esta nela (#85)
        if (!agents[i].active || virus_inside(i))
        {
            continue;
        }

        // agente x nanobo: o nanobo e fixo, o agente recua a sobreposicao inteira;
        // a celula do paciente e fixa e quem recua e o nanobo (#235)
        player_reach = (float)PLAYER_RADIUS + agent_radius(i);
        dx = agents[i].x - player.x;
        dy = agents[i].y - player.y;

        if (dx * dx + dy * dy < player_reach * player_reach)
        {
            dist = sqrtf(dx * dx + dy * dy);

            if (dist < 0.001f)
            {
                nx = 1.0f;
                ny = 0.0f;
            }
            else
            {
                nx = dx / dist;
                ny = dy / dist;
            }

            // a celula e a colonia sao corpos fixos: quem recua e o nanobo, e
            // todos os toques do quadro somam na resolve_player_fixed_bodies
            if (agents[i].species != SPECIES_CELL && agents[i].species != SPECIES_MOLD)
            {
                agents[i].x += nx * (player_reach - dist);
                agents[i].y += ny * (player_reach - dist);

                // quem esta no empurrao da defesa mantem a direcao (#17)
                if (agents[i].impulse_timer <= 0.0f)
                {
                    agents[i].dx = nx;
                    agents[i].dy = ny;
                }

                bounce_agent_off_bounds(i);
            }
        }

        // agente x agente
        for (j = i + 1; j < agents_count; j++)
        {
            float push;

            if (!agents[j].active || virus_inside(j))
            {
                continue;
            }

            min_dist = agent_radius(i) + agent_radius(j);
            dx = agents[j].x - agents[i].x;
            dy = agents[j].y - agents[i].y;

            if (dx * dx + dy * dy >= min_dist * min_dist)
            {
                continue;
            }

            dist = sqrtf(dx * dx + dy * dy);

            if (dist < 0.001f)
            {
                nx = 1.0f;
                ny = 0.0f;
            }
            else
            {
                nx = dx / dist;
                ny = dy / dist;
            }

            push = min_dist - dist;

            // a colonia de bolor nao se move: so o outro recua
            if (agents[i].species == SPECIES_MOLD && agents[j].species == SPECIES_MOLD)
            {
                continue;
            }

            // celula e colonia sao fixas: sobrepostas, nenhuma se move
            if ((agents[i].species == SPECIES_MOLD && agents[j].species == SPECIES_CELL)
                || (agents[i].species == SPECIES_CELL && agents[j].species == SPECIES_MOLD))
            {
                continue;
            }

            // duas celulas do paciente tambem sao corpos fixos: sobrepostas,
            // nenhuma se move; quem resolve o aperto do nanobo e a soma dos
            // empurroes em resolve_player_fixed_bodies (02/12)
            if (agents[i].species == SPECIES_CELL && agents[j].species == SPECIES_CELL)
            {
                continue;
            }

            if (agents[i].species == SPECIES_MOLD)
            {
                agents[j].x += nx * push;
                agents[j].y += ny * push;
            }
            else if (agents[j].species == SPECIES_MOLD)
            {
                agents[i].x -= nx * push;
                agents[i].y -= ny * push;
            }
            // a celula do paciente e fixa: o outro recua a sobreposicao inteira (#235)
            else if (agents[i].species == SPECIES_CELL && agents[j].species != SPECIES_CELL)
            {
                agents[j].x += nx * push;
                agents[j].y += ny * push;
            }
            else if (agents[j].species == SPECIES_CELL && agents[i].species != SPECIES_CELL)
            {
                agents[i].x -= nx * push;
                agents[i].y -= ny * push;
            }
            else
            {
                agents[i].x -= nx * push / 2.0f;
                agents[i].y -= ny * push / 2.0f;
                agents[j].x += nx * push / 2.0f;
                agents[j].y += ny * push / 2.0f;
            }

            if (agents[i].impulse_timer <= 0.0f)
            {
                agents[i].dx = -nx;
                agents[i].dy = -ny;
            }

            if (agents[j].impulse_timer <= 0.0f)
            {
                agents[j].dx = nx;
                agents[j].dy = ny;
            }

            bounce_agent_off_bounds(i);
            bounce_agent_off_bounds(j);
        }
    }

    resolve_player_fixed_bodies();
}

// celula saudavel que aceita ser empurrada para o lado: fora da sala de puzzle
// e da do chefe, das hospedeiras de parasita e das que o coco ou o puzzle ja
// escolheram; na duvida, fica parada (spec de 02/12)
static bool cell_can_slide(int index)
{
    const RoomDef* def;
    int i;

    if (!agents[index].active || agents[index].species != SPECIES_CELL)
    {
        return false;
    }

    def = level_room(level_current_room());

    // na sala de puzzle e na do chefe a celula e peca da mecanica
    if (def != NULL && (def->type == ROOM_PUZZLE || def->type == ROOM_BOSS))
    {
        return false;
    }

    // hospedeira de virus, esquizonte, ninho ou bacilo
    if (cell_virus(index) != -1)
    {
        return false;
    }

    for (i = 0; i < agents_count; i++)
    {
        if (!agents[i].active || i == index)
        {
            continue;
        }

        // parasita escondido nela ou coco que a escolheu para colonizar
        if (agents[i].host_cell == index || agents[i].target_cell == index)
        {
            return false;
        }
    }

    // o ninho do interceptar cobre a celula
    if (puzzle_intercept_nest_on_cell(index) != -1)
    {
        return false;
    }

    return true;
}

// celula que deriva e foge: a Fase 1 e o endotelio que forra o vaso e as
// celulas de 64 px sao os alvos da colonizacao do coco (#235)
static bool cell_is_movable(int index)
{
    return phase_index != 0 && cell_can_slide(index);
}

// distancia do centro ao retangulo de solido mais perto, ate o teto da folga;
// o centro dentro de um solido vale 0 (spec de 02/12)
static float cell_solid_distance(float x, float y)
{
    float hi = (float)CELL_RADIUS + CELL_WALL_CLEARANCE;
    float lo = 0.0f;
    int i;

    if (!circle_hits_solid(x, y, hi))
    {
        return hi;
    }

    for (i = 0; i < 10; i++)
    {
        float mid = (lo + hi) * 0.5f;

        if (circle_hits_solid(x, y, mid))
        {
            hi = mid;
        }
        else
        {
            lo = mid;
        }
    }

    return hi;
}

// borda livre minima da celula: 44 px, ou a folga que a casa ja tinha quando
// nasceu mais perto de um solido (spec de 02/12)
static float cell_wall_limit(int index)
{
    float home_edge = cell_solid_distance(agents[index].home_x, agents[index].home_y)
        - (float)CELL_RADIUS;

    if (home_edge < CELL_WALL_CLEARANCE)
    {
        return home_edge < 0.0f ? 0.0f : home_edge;
    }

    return CELL_WALL_CLEARANCE;
}

// a celula nao encosta em parede, porta fechada, valvula nem pilar: a borda
// fica a CELL_WALL_CLEARANCE; a casa que ja nasce mais perto mantem a folga
// que tinha, nunca menor (spec de 02/12)
static bool cell_step_clears_walls(int index, float x, float y)
{
    float limit;
    float edge;

    if (!circle_hits_solid(x, y, (float)CELL_RADIUS + CELL_WALL_CLEARANCE))
    {
        return true;
    }

    limit = cell_wall_limit(index);
    edge = cell_solid_distance(x, y) - (float)CELL_RADIUS;

    return edge + 0.5f >= limit;
}

// valvula ou porta que fechou sobre a celula: sai do solido e, se preciso,
// recua ate a folga que a casa tinha (spec de 02/12)
static void cell_keep_clear_of_solids(int index)
{
    float limit = cell_wall_limit(index);
    float r = agent_radius(index);
    int iter;

    for (iter = 0; iter < 4; iter++)
    {
        float edge;
        float best_edge = -1.0e9f;
        float best_x = agents[index].x;
        float best_y = agents[index].y;
        int d;

        push_out_of_solids(&agents[index].x, &agents[index].y, r);
        edge = cell_solid_distance(agents[index].x, agents[index].y) - r;

        if (edge >= limit)
        {
            return;
        }

        for (d = 0; d < 8; d++)
        {
            static const float dirs[8][2] = { { 1.0f, 0.0f }, { 0.7071f, 0.7071f },
                { 0.0f, 1.0f }, { -0.7071f, 0.7071f }, { -1.0f, 0.0f },
                { -0.7071f, -0.7071f }, { 0.0f, -1.0f }, { 0.7071f, -0.7071f } };
            float x = agents[index].x + dirs[d][0] * 4.0f;
            float y = agents[index].y + dirs[d][1] * 4.0f;
            float e;

            if (circle_hits_solid(x, y, r))
            {
                continue;
            }

            e = cell_solid_distance(x, y) - r;

            if (e > best_edge)
            {
                best_edge = e;
                best_x = x;
                best_y = y;
            }
        }

        if (best_edge <= edge + 0.01f)
        {
            return;
        }

        agents[index].x = best_x;
        agents[index].y = best_y;
    }
}

// sorteia a direcao de deriva da celula: o mesmo sorteio uniforme dos outros
// agentes, com virada a cada 2 a 4 s
static void pick_cell_drift(int index)
{
    float angle = ((float)rand() / ((float)RAND_MAX + 1.0f)) * 2.0f * (float)M_PI;
    float unit = (float)rand() / ((float)RAND_MAX + 1.0f);

    agents[index].dx = cosf(angle);
    agents[index].dy = sinf(angle);
    agents[index].direction_timer = CELL_TURN_MIN + (CELL_TURN_MAX - CELL_TURN_MIN) * unit;
}

// passo da celula entre duas celulas moveis: 100 px entre centros, ou a
// distancia das casas quando elas ja nascem mais perto; so trava o passo que
// aproxima, para a deriva nao fechar um corredor (spec de 02/12)
static bool cell_step_is_clear(int index, float x, float y)
{
    int i;

    // parede, porta fechada, valvula e pilar: o passo que chega perto demais e
    // recusado, senao a deriva fecha a passagem do nanobo (spec de 02/12)
    if (!cell_step_clears_walls(index, x, y))
    {
        return false;
    }

    for (i = 0; i < agents_count; i++)
    {
        float need = (float)CELL_MIN_GAP;
        float home_dx;
        float home_dy;
        float home_dist;
        float dx;
        float dy;
        float now_x;
        float now_y;

        if (i == index || !agents[i].active || agents[i].species != SPECIES_CELL
            || !cell_is_movable(i))
        {
            continue;
        }

        home_dx = agents[index].home_x - agents[i].home_x;
        home_dy = agents[index].home_y - agents[i].home_y;
        home_dist = sqrtf(home_dx * home_dx + home_dy * home_dy);

        if (home_dist < need)
        {
            need = home_dist;
        }

        dx = x - agents[i].x;
        dy = y - agents[i].y;
        now_x = agents[index].x - agents[i].x;
        now_y = agents[index].y - agents[i].y;

        if (dx * dx + dy * dy < need * need
            && dx * dx + dy * dy < now_x * now_x + now_y * now_y)
        {
            return false;
        }
    }

    return true;
}

// celula saudavel: deriva devagar e foge do inimigo mais perto, sempre a ate
// CELL_HOME_RADIUS da casa e sem sair do chao livre (spec de 02/12)
static void update_cell(int index, float dt)
{
    float dir_x = agents[index].dx;
    float dir_y = agents[index].dy;
    float speed = CELL_DRIFT_SPEED;
    float home_x;
    float home_y;
    float home_dx;
    float home_dy;
    float home_dist;
    float nx;
    float ny;
    int near = -1;
    float near_dist = 0.0f;
    int i;

    // celula criada fora do place_room_agents (teste, vaga reciclada): a casa e
    // onde ela esta; uma casa a mais de dois raios dela nao veio da deriva
    // (que para em CELL_HOME_RADIUS), entao tambem vale a posicao atual
    home_dx = agents[index].x - agents[index].home_x;
    home_dy = agents[index].y - agents[index].home_y;

    if (!agents[index].home_set
        || sqrtf(home_dx * home_dx + home_dy * home_dy) > 2.0f * CELL_HOME_RADIUS)
    {
        agents[index].home_x = agents[index].x;
        agents[index].home_y = agents[index].y;
        agents[index].home_set = true;
    }

    home_x = agents[index].home_x;
    home_y = agents[index].home_y;

    // casa mais perto de parede que a folga: a deriva poderia fechar um vao que
    // a sala considera livre; na duvida, ela fica parada (spec de 02/12)
    if (cell_wall_limit(index) < CELL_WALL_CLEARANCE - 0.01f)
    {
        return;
    }

    agents[index].direction_timer = agents[index].direction_timer - dt;

    if (agents[index].direction_timer <= 0.0f)
    {
        pick_cell_drift(index);
        dir_x = agents[index].dx;
        dir_y = agents[index].dy;
    }

    // o inimigo mais perto dentro do alcance de fuga; celula, aliado, dormente,
    // parasita escondido e macrofago (celula de defesa, mesmo infectado, que
    // leva o ninho ate ela) nao contam
    for (i = 0; i < agents_count; i++)
    {
        float dx;
        float dy;
        float d2;

        if (i == index || !agents[i].active || agents[i].ally
            || agents[i].species == SPECIES_CELL
            || agents[i].species == SPECIES_MACROPHAGE || virus_inside(i)
            || agents[i].stage == STAGE_DORMANT)
        {
            continue;
        }

        dx = agents[index].x - agents[i].x;
        dy = agents[index].y - agents[i].y;
        d2 = dx * dx + dy * dy;

        if (d2 < CELL_FLEE_RANGE * CELL_FLEE_RANGE && (near == -1 || d2 < near_dist))
        {
            near = i;
            near_dist = d2;
        }
    }

    if (near != -1)
    {
        float dx = agents[index].x - agents[near].x;
        float dy = agents[index].y - agents[near].y;
        float dist = sqrtf(dx * dx + dy * dy);

        if (dist < 0.001f)
        {
            dir_x = 1.0f;
            dir_y = 0.0f;
        }
        else
        {
            dir_x = dx / dist;
            dir_y = dy / dist;
        }

        speed = CELL_FLEE_SPEED;
    }

    // fora do raio de casa ela volta: a fuga tambem respeita o raio
    home_dx = home_x - agents[index].x;
    home_dy = home_y - agents[index].y;
    home_dist = sqrtf(home_dx * home_dx + home_dy * home_dy);

    if (home_dist > CELL_HOME_RADIUS)
    {
        dir_x = home_dx / home_dist;
        dir_y = home_dy / home_dist;
        speed = CELL_FLEE_SPEED;
    }

    nx = agents[index].x + dir_x * speed * dt;
    ny = agents[index].y + dir_y * speed * dt;

    // o passo nao sai do raio de casa
    home_dx = nx - home_x;
    home_dy = ny - home_y;
    home_dist = sqrtf(home_dx * home_dx + home_dy * home_dy);

    if (home_dist > CELL_HOME_RADIUS)
    {
        nx = home_x + home_dx / home_dist * CELL_HOME_RADIUS;
        ny = home_y + home_dy / home_dist * CELL_HOME_RADIUS;
    }

    if (!cell_step_is_clear(index, nx, ny))
    {
        return;
    }

    agents[index].x = nx;
    agents[index].y = ny;
    clamp_agent_to_room(&agents[index].x, &agents[index].y, agent_radius(index));
    push_out_of_solids(&agents[index].x, &agents[index].y, agent_radius(index));

    // a parede pode ter empurrado a celula para fora do raio: volta ao circulo
    // da casa e reencosta no solido
    home_dx = agents[index].x - home_x;
    home_dy = agents[index].y - home_y;
    home_dist = sqrtf(home_dx * home_dx + home_dy * home_dy);

    if (home_dist > CELL_HOME_RADIUS)
    {
        agents[index].x = home_x + home_dx / home_dist * CELL_HOME_RADIUS;
        agents[index].y = home_y + home_dy / home_dist * CELL_HOME_RADIUS;
        push_out_of_solids(&agents[index].x, &agents[index].y, agent_radius(index));
    }
}

// quanto a celula anda na tangente antes de encostar num solido, ate 48 px
static float cell_free_along(int index, float tx, float ty)
{
    float free_len = 0.0f;
    float d;

    for (d = 8.0f; d <= 48.0f; d = d + 8.0f)
    {
        float x = agents[index].x + tx * d;
        float y = agents[index].y + ty * d;

        if (circle_hits_solid(x, y, agent_radius(index) + 1.0f))
        {
            break;
        }

        free_len = d;
    }

    return free_len;
}

// nanobo preso contra a celula: ela desliza para o lado com mais chao livre,
// 20 px/s, ate CELL_NUDGE_RADIUS da casa (spec de 02/12)
static void cell_slide(int index, float dt)
{
    float px = agents[index].x - player.x;
    float py = agents[index].y - player.y;
    float len = sqrtf(px * px + py * py);
    float tx;
    float ty;
    float free_a;
    float free_b;
    float step;
    float home_dx;
    float home_dy;
    float home_dist;
    float nx;
    float ny;

    // a celula que a deriva ja levou para longe da casa nao desliza: o teto de
    // 32 px nao pode puxa-la de volta de uma vez (spec de 02/12)
    home_dx = agents[index].x - agents[index].home_x;
    home_dy = agents[index].y - agents[index].home_y;

    if (sqrtf(home_dx * home_dx + home_dy * home_dy) > CELL_NUDGE_RADIUS)
    {
        return;
    }

    if (len < 0.001f)
    {
        px = 1.0f;
        py = 0.0f;
    }
    else
    {
        px = px / len;
        py = py / len;
    }

    tx = -py;
    ty = px;

    free_a = cell_free_along(index, tx, ty);
    free_b = cell_free_along(index, -tx, -ty);

    if (free_b > free_a)
    {
        tx = -tx;
        ty = -ty;
    }

    step = CELL_NUDGE_SPEED * dt;
    nx = agents[index].x + tx * step;
    ny = agents[index].y + ty * step;

    home_dx = nx - agents[index].home_x;
    home_dy = ny - agents[index].home_y;
    home_dist = sqrtf(home_dx * home_dx + home_dy * home_dy);

    if (home_dist > CELL_NUDGE_RADIUS)
    {
        nx = agents[index].home_x + home_dx / home_dist * CELL_NUDGE_RADIUS;
        ny = agents[index].home_y + home_dy / home_dist * CELL_NUDGE_RADIUS;
    }

    agents[index].x = nx;
    agents[index].y = ny;
    clamp_agent_to_room(&agents[index].x, &agents[index].y, agent_radius(index));
    push_out_of_solids(&agents[index].x, &agents[index].y, agent_radius(index));
}

// celula fixa saudavel empurrada volta para a casa a 10 px/s quando o nanobo
// solta (spec de 02/12)
static void cell_return_home(int index, float dt)
{
    float dx = agents[index].home_x - agents[index].x;
    float dy = agents[index].home_y - agents[index].y;
    float dist = sqrtf(dx * dx + dy * dy);
    float step;

    if (dist < 0.5f)
    {
        return;
    }

    step = CELL_RETURN_SPEED * dt;

    if (step >= dist)
    {
        agents[index].x = agents[index].home_x;
        agents[index].y = agents[index].home_y;
    }
    else
    {
        agents[index].x = agents[index].x + dx / dist * step;
        agents[index].y = agents[index].y + dy / dist * step;
    }

    clamp_agent_to_room(&agents[index].x, &agents[index].y, agent_radius(index));
    push_out_of_solids(&agents[index].x, &agents[index].y, agent_radius(index));
}

// o nanobo preso contra uma celula saudavel por mais de CELL_NUDGE_HOLD a
// empurra para o lado; enquanto ele continua encostado e apertando a celula
// segue deslizando, e quando ele solta a celula fixa volta para casa (02/12)
static void update_cell_nudge_state(float dir_x, float dir_y, float step_speed, float dt)
{
    float input_len = sqrtf(dir_x * dir_x + dir_y * dir_y);
    int i;

    for (i = 0; i < agents_count; i++)
    {
        float dx;
        float dy;
        float dist;
        float reach;
        float dot;
        bool pressing;

        if (!agents[i].active || agents[i].species != SPECIES_CELL
            || !cell_can_slide(i))
        {
            agents[i].nudging = false;
            agents[i].press_timer = 0.0f;
            continue;
        }

        reach = (float)PLAYER_RADIUS + agent_radius(i);
        dx = agents[i].x - player.x;
        dy = agents[i].y - player.y;
        dist = sqrtf(dx * dx + dy * dy);

        if (dist < 0.001f)
        {
            dx = 1.0f;
            dy = 0.0f;
            dist = 1.0f;
        }

        if (input_len < 0.001f)
        {
            dot = 0.0f;
        }
        else
        {
            dot = (dir_x * dx + dir_y * dy) / (input_len * dist);
        }

        pressing = dist <= reach + 2.0f && dot > CELL_NUDGE_DOT;

        if (!pressing)
        {
            agents[i].nudging = false;
            agents[i].press_timer = 0.0f;
            continue;
        }

        if (agents[i].nudging)
        {
            continue;
        }

        if (step_speed < CELL_NUDGE_MIN_SPEED)
        {
            agents[i].press_timer = agents[i].press_timer + dt;

            if (agents[i].press_timer > CELL_NUDGE_HOLD)
            {
                agents[i].nudging = true;
            }
        }
        else
        {
            agents[i].press_timer = 0.0f;
        }
    }
}

// a partida so anda no estado GAME; o mundo vem das constantes
// celula do paciente perdida (colonizada ate o fim, ou rompida pelo virus):
// ela some e os vitais do paciente caem (#234)
void lose_patient_cell(int index)
{
    if (index < 0 || index >= agents_count || !agents[index].active
        || agents[index].species != SPECIES_CELL)
    {
        return;
    }

    // a celula que sai de cena sem leitura tambem deixa de contar no bonus
    exclude_from_goal(index);

    // quem estava escondido nela sai livre (o virus tem a regra propria)
    detach_parasites_of_host(index);
    agents[index].active = false;

    // conta tambem o rompimento, que passa por aqui (burst_cell)
    progress.cells_lost = progress.cells_lost + 1;
    patient_vitals = fmaxf(patient_vitals - CELL_LOSS_VITALS, 0.0f);
    emit_sfx_at(SFX_EVENT_DAMAGE, agents[index].x, agents[index].y);
    set_feedback("uma célula do paciente foi <x:destruída>: <x:-20 vitais>");
}

// filha ou broto que cairia numa parede ou na outra sala nasce em cima da mae;
// a colisao entre agentes separa as duas no quadro seguinte (D8a)
static void keep_beside_mother(int slot, int index)
{
    if (circle_hits_solid(agents[slot].x, agents[slot].y, agent_radius(slot))
        || level_room_at(agents[slot].x, agents[slot].y)
            != level_room_at(agents[index].x, agents[index].y))
    {
        agents[slot].x = agents[index].x;
        agents[slot].y = agents[index].y;
    }
}

// divisao binaria: a filha nasce ao lado da mae, numa vaga nova do array, com a
// resistencia e as camadas lidas dela, mas sem a dose que a mae recebeu (#217);
// a vaga de filha morta nao volta: sao 15 divisoes por fase, e a calibracao
// da #238 conta com esse orcamento (dono, 27/11)
static void divide_bacteria(int index)
{
    int i;
    int alive = 0;
    int slot = agents_count;
    float angle;
    float offset = 2.0f * agent_radius(index);

    agents[index].division_timer = random_division_time();

    // na sala que trava a bacteria se divide uma vez por visita e a sala aceita
    // ROOM_DIVISION_CAP divisoes: sem isso a sala virava 16 em 40 s (QA de 01/12)
    if (division_is_limited() && index < MAX_AGENTS && division_spent[index])
    {
        return;
    }

    if (division_is_limited() && room_divisions >= ROOM_DIVISION_CAP)
    {
        return;
    }

    for (i = 0; i < agents_count; i++)
    {
        if (agents[i].active && species_is_bacterium(agents[i].species))
        {
            alive = alive + 1;
        }
    }

    // teto de bacterias vivas ou array cheio: a mae espera a proxima volta
    if (alive >= BACTERIA_CAP || slot >= MAX_AGENTS)
    {
        return;
    }

    agents[slot] = agents[index];
    agents[slot].resistance = species_resistance(agents[slot].species);
    agents[slot].dose_timer = 0.0f;
    agents[slot].impulse_timer = 0.0f;
    agents[slot].division_timer = random_division_time();
    agents[slot].host_cell = -1;

    // a filha nasce livre: vagando, sem celula e sem ataque em curso (#235)
    agents[slot].ai_state = AI_WANDER;
    agents[slot].target_cell = -1;
    agents[slot].colonizing = false;
    agents[slot].colonize_time = 0.0f;
    agents[slot].windup = 0.0f;
    agents[slot].lunge_timer = 0.0f;
    agents[slot].attack_timer = BACILLUS_LUNGE_INTERVAL;
    agents[slot].biofilm_extra = false;

    angle = ((float)rand() / ((float)RAND_MAX + 1.0f)) * 2.0f * (float)M_PI;
    agents[slot].x = agents[index].x + cosf(angle) * offset;
    agents[slot].y = agents[index].y + sinf(angle) * offset;
    clamp_agent_to_room(&agents[slot].x, &agents[slot].y, agent_radius(slot));
    keep_beside_mother(slot, index);
    pick_new_direction(slot);

    agents_count = agents_count + 1;

    // a mae gastou a vez e a filha nasce sem direito a divisao (QA de 01/12)
    if (division_is_limited())
    {
        division_spent[index] = true;
        division_spent[slot] = true;
        room_divisions = room_divisions + 1;
    }

    // a filha e uma ameaca a mais na fase e na run (#M4)
    if (phase_room_counts_threats(level_current_room()))
    {
        phase_threats = phase_threats + 1;
        run_progress.threats = run_progress.threats + 1;
    }

    set_feedback("uma bactéria se dividiu em duas");
}

// brotamento: a levedura viva gera outra ao lado, na vaga livre da fase, com a
// capsula cheia e sem leitura; ate YEAST_CAP vivas (#228)
static void bud_yeast(int index)
{
    int i;
    int alive = 0;
    int slot;
    float angle;
    float offset = 2.0f * agent_radius(index);

    agents[index].division_timer = random_bud_time();

    for (i = 0; i < agents_count; i++)
    {
        if (agents[i].active && agents[i].species == SPECIES_YEAST)
        {
            alive = alive + 1;
        }
    }

    if (alive >= YEAST_CAP)
    {
        return;
    }

    slot = spawn_agent_slot();

    if (slot == -1)
    {
        return;
    }

    agents[slot].name = agents[index].name;
    agents[slot].id = 100 + slot;
    agents[slot].species = SPECIES_YEAST;
    agents[slot].shape = SHAPE_NONE;
    reset_agent(slot);
    agents[slot].host_cell = -1;

    angle = ((float)rand() / ((float)RAND_MAX + 1.0f)) * 2.0f * (float)M_PI;
    agents[slot].x = agents[index].x + cosf(angle) * offset;
    agents[slot].y = agents[index].y + sinf(angle) * offset;
    clamp_agent_to_room(&agents[slot].x, &agents[slot].y, agent_radius(slot));
    keep_beside_mother(slot, index);

    // a vaga reaproveitada nao pode herdar a ultima leitura do painel
    if (scan_target == slot)
    {
        scan_target = -1;
    }

    // o broto e uma ameaca a mais na fase e na run
    if (phase_room_counts_threats(level_current_room()))
    {
        phase_threats = phase_threats + 1;
        run_progress.threats = run_progress.threats + 1;
    }

    // so avisa se nada mais importante estiver no quadro
    if (feedback == NULL)
    {
        set_feedback("a levedura brotou: nasceu outra");
    }
}

// conta o tempo de divisao de cada bacteria viva (#217) e o de brotamento da levedura
static void update_division(int index, double dt)
{
    if (agents[index].species == SPECIES_YEAST)
    {
        agents[index].division_timer -= (float)dt;

        if (agents[index].division_timer <= 0.0f)
        {
            bud_yeast(index);
        }

        return;
    }

    if (agents[index].species != SPECIES_GRAM_POSITIVE
        && agents[index].species != SPECIES_GRAM_NEGATIVE)
    {
        return;
    }

    // quem ja se dividiu (ou nasceu de uma divisao) nao conta o relogio de novo
    if (division_is_limited() && index < MAX_AGENTS && division_spent[index])
    {
        return;
    }

    // so a sala atual roda (spec §5.2): a divisao sempre corre no tempo normal
    agents[index].division_timer -= (float)dt;

    if (agents[index].division_timer <= 0.0f)
    {
        divide_bacteria(index);
    }
}

// a celula ja tem biofilme em volta? (#237)
static bool cell_has_biofilm(int cell)
{
    int i;

    for (i = 0; i < MAX_HAZARDS; i++)
    {
        if (hazards[i].active && hazards[i].kind == HAZARD_BIOFILM && hazards[i].owner == cell)
        {
            return true;
        }
    }

    return false;
}

// algum coco ainda coloniza essa celula? (#237)
static bool cell_colonized(int cell)
{
    int i;

    if (cell < 0 || !agents[cell].active)
    {
        return false;
    }

    for (i = 0; i < agents_count; i++)
    {
        if (agents[i].active && agents[i].colonizing && agents[i].target_cell == cell)
        {
            return true;
        }
    }

    return false;
}

// tempo de vida dos perigos e o dano da nuvem no nanobo (#237)
static double endotoxin_feedback_timer = 0.0;

static void update_hazards(double dt)
{
    int i;
    bool in_cloud = false;

    for (i = 0; i < MAX_HAZARDS; i++)
    {
        if (!hazards[i].active)
        {
            continue;
        }

        // o biofilme fica enquanto a colonia vive e dura BIOFILM_LINGER depois
        if (hazards[i].kind == HAZARD_BIOFILM && cell_colonized(hazards[i].owner))
        {
            hazards[i].life = BIOFILM_LINGER;
            continue;
        }

        hazards[i].life -= (float)dt;

        if (hazards[i].life <= 0.0f)
        {
            hazards[i].active = false;
            continue;
        }

        if (hazards[i].kind == HAZARD_ENDOTOXIN
            && squared_distance(player.x, player.y, hazards[i].x, hazards[i].y)
                <= hazards[i].radius * hazards[i].radius)
        {
            in_cloud = true;
        }
    }

    // os cards abrem quando o nanobo sente o perigo pela primeira vez (#237)
    if (player_slow_factor() < 1.0f)
    {
        queue_card(CARD_BIOFILM);
    }

    // a nuvem fere direto, sem invulnerabilidade; o aviso sai a cada meio segundo
    if (in_cloud && player.health > 0.0f)
    {
        queue_card(CARD_ENDOTOXIN);
        player.health = fmaxf(player.health - ENDOTOXIN_DPS * (float)dt, 0.0f);
        endotoxin_feedback_timer -= dt;

        if (endotoxin_feedback_timer <= 0.0)
        {
            endotoxin_feedback_timer = 0.5;
            emit_sfx(SFX_EVENT_DAMAGE);
            set_feedback("endotoxina da <r:Gram->: saia da nuvem");
        }
    }
    else
    {
        endotoxin_feedback_timer = 0.0;
    }
}

// canto de parede: com um vao de lado a menos de 8 px, o nanobo desliza para
// dentro dele em vez de ficar batendo no canto (entradas de alcova de 64 a 80
// px; QA de 01/12)
#define CORNER_SLIDE_RANGE 8
#define CORNER_SLIDE_SPEED 90.0f

static void nudge_into_opening(float dir_x, float dir_y, double dt)
{
    float r = (float)PLAYER_RADIUS;
    int d;
    int s;

    // so o eixo puro: na diagonal a parede ja divide o movimento
    if (dir_y != 0.0f && dir_x == 0.0f)
    {
        float py = player.y + dir_y * (float)CORNER_SLIDE_RANGE;

        if (!circle_hits_solid(player.x, py, r))
        {
            return;
        }

        for (d = 1; d <= CORNER_SLIDE_RANGE; d++)
        {
            for (s = -1; s <= 1; s += 2)
            {
                if (!circle_hits_solid(player.x + (float)s * (float)d, py, r))
                {
                    player.x += (float)s * CORNER_SLIDE_SPEED * (float)dt;
                    return;
                }
            }
        }
    }
    else if (dir_x != 0.0f && dir_y == 0.0f)
    {
        float px = player.x + dir_x * (float)CORNER_SLIDE_RANGE;

        if (!circle_hits_solid(px, player.y, r))
        {
            return;
        }

        for (d = 1; d <= CORNER_SLIDE_RANGE; d++)
        {
            for (s = -1; s <= 1; s += 2)
            {
                if (!circle_hits_solid(px, player.y + (float)s * (float)d, r))
                {
                    player.y += (float)s * CORNER_SLIDE_SPEED * (float)dt;
                    return;
                }
            }
        }
    }
}

// bulhas: S1 na virada para a sistole (a A fecha) e S2 no fim dela (a S fecha);
// so no sangue do Leo, e o update_match parado (card, conversa) nao chega aqui
static float cardiac_last_phase = -1.0f;
static double cardiac_last_time = -1.0;
static bool cardiac_started = false;

static void update_cardiac_beats(void)
{
    float phase;

    if (!cardiac_blood_organ() || level_room(level_current_room()) == NULL)
    {
        cardiac_last_phase = -1.0f;
        cardiac_last_time = match_time;
        return;
    }

    // partida nova: match_time voltou a zero e a fase antiga nao vale
    if (match_time < cardiac_last_time)
    {
        cardiac_last_phase = -1.0f;
        cardiac_started = false;
    }

    cardiac_last_time = match_time;
    phase = cardiac_phase();

    // o primeiro quadro do relogio ja e a virada para a sistole: a A fecha e
    // soa a bulha (02/12)
    if (!cardiac_started)
    {
        cardiac_started = true;
        cardiac_last_phase = phase;
        gameplay_sfx(SFX_EVENT_S1);
        return;
    }

    if (cardiac_last_phase >= 0.0f)
    {
        if (phase < cardiac_last_phase)
        {
            gameplay_sfx(SFX_EVENT_S1);
        }

        if (cardiac_last_phase < CARDIAC_SYSTOLE_END && phase >= CARDIAC_SYSTOLE_END)
        {
            gameplay_sfx(SFX_EVENT_S2);
        }
    }

    cardiac_last_phase = phase;
}

// a S aberta lanca o nanobo no sentido do fluxo da sala, uma vez por abertura
// (02/12): com 150 bpm ele nao precisa caber na janela da sistole
#define VALVE_LAUNCH_SPEED 260.0f
#define VALVE_LAUNCH_TIME 0.25f

static float valve_launch_timer = 0.0f;
static float valve_launch_dx = 0.0f;
static float valve_launch_dy = 0.0f;
static int valve_launch_beat = -1;
static double valve_launch_time = -1.0;

static void apply_valve_launch(float dt)
{
    float period = cardiac_period();
    int room;
    int row;
    int col;
    int beat;

    // partida nova: o numero da batida recomeca
    if (match_time < valve_launch_time)
    {
        valve_launch_beat = -1;
        valve_launch_timer = 0.0f;
    }

    valve_launch_time = match_time;

    // impulso ja dado: anda na direcao do fluxo, decaindo ate o fim
    if (valve_launch_timer > 0.0f)
    {
        float scale = valve_launch_timer / VALVE_LAUNCH_TIME;

        valve_launch_timer = valve_launch_timer - dt;

        if (valve_launch_timer < 0.0f)
        {
            valve_launch_timer = 0.0f;
        }

        player.x += valve_launch_dx * VALVE_LAUNCH_SPEED * scale * dt;
        player.y += valve_launch_dy * VALVE_LAUNCH_SPEED * scale * dt;
    }

    if (period <= 0.0f)
    {
        return;
    }

    room = level_room_at(player.x, player.y);

    if (room == -1)
    {
        return;
    }

    col = (int)floorf((player.x - level_room_origin_x(room)) / (float)TILE);
    row = (int)floorf((player.y - level_room_origin_y(room)) / (float)TILE);

    if (row < 0 || row >= ROOM_ROWS || col < 0 || col >= ROOM_COLS)
    {
        return;
    }

    if (level_room(room)->grid[row][col] != 'S' || !level_valve_open(room, row, col))
    {
        return;
    }

    // a batida da abertura: so um lancamento por sístole, mesmo que ele fique
    // em cima da valva
    beat = (int)floor(match_time / (double)period);

    if (beat == valve_launch_beat)
    {
        return;
    }

    level_room_flow(room, &valve_launch_dx, &valve_launch_dy);

    // remando contra o fluxo o jato nao arremessa: a valvula aberta continua
    // passavel nos dois sentidos, e o caminho de volta nao fecha (02/12)
    {
        float input_x = (key_right ? 1.0f : 0.0f) - (key_left ? 1.0f : 0.0f);
        float input_y = (key_down ? 1.0f : 0.0f) - (key_up ? 1.0f : 0.0f);

        if (input_x * valve_launch_dx + input_y * valve_launch_dy < -0.1f)
        {
            return;
        }
    }

    valve_launch_beat = beat;
    valve_launch_timer = VALVE_LAUNCH_TIME;
}

// relogio do coracao: as bulhas do ciclo (02/12) e o lancamento da S aberta.
// nada mais empurra ninguem: as correntezas das salas sairam do jogo
static void update_cardiac_rules(double dt)
{
    update_cardiac_beats();
    apply_valve_launch((float)dt);
}

// vagar: anda reto e troca de direcao quando o tempo do agente acaba
static void wander(int index, float dt)
{
    agents[index].direction_timer -= dt;

    if (agents[index].direction_timer <= 0.0f)
    {
        pick_new_direction(index);
    }
}

// celula do paciente ativa mais perto do agente; -1 quando nao sobrou nenhuma (#235)
static int nearest_cell(int index)
{
    int i;
    int best = -1;
    float best_d = 0.0f;

    for (i = 0; i < agents_count; i++)
    {
        float d;

        if (!agents[i].active || agents[i].species != SPECIES_CELL)
        {
            continue;
        }

        d = squared_distance(agents[i].x, agents[i].y, agents[index].x, agents[index].y);

        if (best == -1 || d < best_d)
        {
            best = i;
            best_d = d;
        }
    }

    return best;
}

// alerta: o nanobo a ALERT_RANGE acorda o invasor; longe de LOSE_RANGE por
// LOSE_TIME, ele volta a vagar (#235). ninguem acorda nos 2 s da entrada da
// sala (02/12), que e o tempo de ler o mapa e o aviso
static void update_alert(int index, float dist, float dt)
{
    if (match_time < AI_GRACE_TIME || level_room_calm())
    {
        return;
    }

    if (dist <= ALERT_RANGE)
    {
        agents[index].ai_state = AI_ALERT;
        agents[index].lost_timer = 0.0f;
        return;
    }

    if (agents[index].ai_state != AI_ALERT || dist <= LOSE_RANGE)
    {
        agents[index].lost_timer = 0.0f;
        return;
    }

    agents[index].lost_timer += dt;

    if (agents[index].lost_timer >= LOSE_TIME)
    {
        agents[index].ai_state = AI_WANDER;
        agents[index].lost_timer = 0.0f;
    }
}

// bacilo (tem flagelo): persegue o nanobo e da investidas, sempre com aviso;
// devolve a velocidade do quadro (#235)
static float bacillus_ai(int index, float dx, float dy, float dist, float dt)
{
    Agent* a = &agents[index];

    // recuperacao depois da investida (02/12): anda devagar e vira alvo facil
    if (a->recovery_timer > 0.0f)
    {
        a->recovery_timer -= dt;

        if (a->recovery_timer < 0.0f)
        {
            a->recovery_timer = 0.0f;
        }

        if (dist > 0.001f)
        {
            a->dx = dx / dist;
            a->dy = dy / dist;
        }

        return BACILLUS_CHASE_SPEED * BACILLUS_RECOVERY_SPEED;
    }

    if (a->lunge_timer > 0.0f)
    {
        a->lunge_timer -= dt;

        if (a->lunge_timer <= 0.0f)
        {
            a->lunge_timer = 0.0f;
            a->recovery_timer = BACILLUS_RECOVERY;
        }

        return BACILLUS_LUNGE_SPEED;
    }

    // aviso: o bacilo para antes da investida; a direcao do quadro do aviso fica
    // travada e a investida segue ela, entao da para desviar (02/12)
    if (a->windup > 0.0f)
    {
        a->windup -= dt;

        if (a->windup > 0.0f)
        {
            return 0.0f;
        }

        a->windup = 0.0f;
        a->windup_total = 0.0f;
        a->lunge_timer = BACILLUS_LUNGE_TIME;
        a->attack_timer = BACILLUS_LUNGE_INTERVAL;

        return BACILLUS_LUNGE_SPEED;
    }

    if (a->ai_state != AI_ALERT)
    {
        wander(index, dt);
        return (float)a->speed;
    }

    if (dist > 0.001f)
    {
        a->dx = dx / dist;
        a->dy = dy / dist;
    }

    a->attack_timer -= dt;

    if (a->attack_timer <= 0.0f)
    {
        // a primeira investida abre o card do flagelo (#235); a pista no chao
        // mostra a direcao travada enquanto o aviso dura (02/12). o primeiro
        // orgao do caso avisa por mais tempo (02/12)
        a->windup = first_organ_of_case() ? WINDUP_FIRST_ORGAN : WINDUP_TIME;
        a->windup_total = a->windup;
        if (a->species == SPECIES_GRAM_POSITIVE || a->species == SPECIES_GRAM_NEGATIVE)
        {
            queue_card(CARD_FLAGELLUM);
        }

        emit_sfx_at(SFX_EVENT_WARNING, a->x, a->y);
        return 0.0f;
    }

    return BACILLUS_CHASE_SPEED;
}

// coco (sem flagelo): deriva ate a celula do paciente mais perto, gruda nela
// e a destroi aos poucos; devolve a velocidade do quadro (#235)
static float coccus_ai(int index, float dt)
{
    Agent* a = &agents[index];
    int cell;
    float cx;
    float cy;
    float cd;

    if (a->colonizing)
    {
        cell = a->target_cell;

        if (cell >= 0 && agents[cell].active)
        {
            a->colonize_time += dt;
            agents[cell].cell_health -= COLONIZE_DAMAGE * dt;

            // colonia antiga forma biofilme em volta da celula, um por celula (#237)
            if (a->colonize_time >= BIOFILM_TIME && !cell_has_biofilm(cell))
            {
                spawn_hazard(HAZARD_BIOFILM, agents[cell].x, agents[cell].y,
                    BIOFILM_RADIUS, BIOFILM_LINGER, cell);
            }

            if (agents[cell].cell_health <= 0.0f)
            {
                agents[cell].cell_health = 0.0f;
                // celula perdida sem leitura sai da meta, como na Fase 2 (revisao de 27/11)
                exclude_from_goal(cell);
                lose_patient_cell(cell);
                a->colonizing = false;
                a->target_cell = -1;
                a->colonize_time = 0.0f;
            }

            return 0.0f;
        }

        a->colonizing = false;
        a->target_cell = -1;
        a->colonize_time = 0.0f;
    }

    cell = nearest_cell(index);

    if (cell == -1)
    {
        wander(index, dt);
        return (float)a->speed;
    }

    a->target_cell = cell;
    cx = agents[cell].x - a->x;
    cy = agents[cell].y - a->y;
    cd = sqrtf(cx * cx + cy * cy);

    if (cd <= agent_radius(index) + agent_radius(cell) + COLONIZE_REACH)
    {
        a->colonizing = true;
        a->colonize_time = 0.0f;
        return 0.0f;
    }

    a->dx = cx / cd;
    a->dy = cy / cd;
    return COCCUS_DRIFT_SPEED;
}

// projetil inimigo novo numa vaga livre; devolve a vaga, ou -1 quando nao ha
// vaga e o ataque se perde (#236)
static int fire_enemy_shot(EnemyShotKind kind, float x, float y, float dx, float dy,
    float speed, float damage)
{
    int i;

    for (i = 0; i < MAX_ENEMY_SHOTS; i++)
    {
        if (!enemy_shots[i].active)
        {
            enemy_shots[i].active = true;
            enemy_shots[i].kind = kind;
            enemy_shots[i].x = x;
            enemy_shots[i].y = y;
            enemy_shots[i].dx = dx;
            enemy_shots[i].dy = dy;

            // tiro de inimigo tambem corre a 80% no primeiro orgao do caso (02/12)
            enemy_shots[i].speed = speed * enemy_speed_factor();
            enemy_shots[i].damage = damage;
            enemy_shots[i].life = ENEMY_SHOT_LIFE;
            return i;
        }
    }

    return -1;
}

// leque de toxinas do coco (02/12): com o nanobo a TOXIN_RANGE, avisa por
// WINDUP_TIME e solta TOXIN_FAN_COUNT toxinas abertas TOXIN_FAN_SPREAD para
// cada lado; colonizando ou nao, o coco se defende assim (#236)
static void coccus_toxin(int index, float dx, float dy, float dist, float dt)
{
    Agent* a = &agents[index];

    if (a->windup > 0.0f)
    {
        a->windup -= dt;

        if (a->windup <= 0.0f)
        {
            a->windup = 0.0f;
            a->windup_total = 0.0f;
            a->attack_timer = TOXIN_INTERVAL;

            if (dist > 0.001f)
            {
                // antecipacao: mira onde o nanobo estara quando a toxina chegar,
                // so uma fracao do caminho (TOXIN_LEAD), para ainda dar para desviar
                float flight = dist / TOXIN_SPEED;
                float tx = dx + player.vx * flight * TOXIN_LEAD;
                float ty = dy + player.vy * flight * TOXIN_LEAD;
                float td = sqrtf(tx * tx + ty * ty);
                float aim;
                int k;

                if (td < 0.001f)
                {
                    tx = dx;
                    ty = dy;
                    td = dist;
                }

                aim = atan2f(ty, tx);

                for (k = 0; k < TOXIN_FAN_COUNT; k++)
                {
                    float spread = ((float)k - (float)(TOXIN_FAN_COUNT - 1) / 2.0f)
                        * TOXIN_FAN_SPREAD * (float)M_PI / 180.0f;
                    float angle = aim + spread;

                    fire_enemy_shot(SHOT_TOXIN, a->x, a->y, cosf(angle), sinf(angle),
                        TOXIN_SPEED, TOXIN_DAMAGE);
                }
            }
        }

        return;
    }

    if (a->ai_state != AI_ALERT || dist > TOXIN_RANGE)
    {
        return;
    }

    a->attack_timer -= dt;

    if (a->attack_timer <= 0.0f)
    {
        a->windup = WINDUP_TIME;
        a->windup_total = WINDUP_TIME;
    }
}

// projeteis inimigos andam em linha reta; acertam o nanobo, morrem no escudo
// da defesa, somem fora do mundo ou quando acaba o tempo (#236)
static void update_enemy_shots(double dt)
{
    int i;

    for (i = 0; i < MAX_ENEMY_SHOTS; i++)
    {
        float d2;

        if (!enemy_shots[i].active)
        {
            continue;
        }

        {
            float step_x;
            float step_y;

            // tiro teleguiado do bacilo de Koch: gira ate HOMING_SHOT_TURN por
            // segundo atras do nanobo, sem encostar na parede para virar (02/12)
            if (enemy_shots[i].kind == SHOT_HOMING)
            {
                float current = atan2f(enemy_shots[i].dy, enemy_shots[i].dx);
                float wanted = atan2f(player.y - enemy_shots[i].y,
                    player.x - enemy_shots[i].x);
                float turn = wanted - current;
                float limit = HOMING_SHOT_TURN * (float)M_PI / 180.0f * (float)dt;

                while (turn > (float)M_PI)
                {
                    turn = turn - 2.0f * (float)M_PI;
                }

                while (turn < -(float)M_PI)
                {
                    turn = turn + 2.0f * (float)M_PI;
                }

                if (turn > limit)
                {
                    turn = limit;
                }
                else if (turn < -limit)
                {
                    turn = -limit;
                }

                current = current + turn;
                enemy_shots[i].dx = cosf(current);
                enemy_shots[i].dy = sinf(current);
            }

            step_x = enemy_shots[i].dx * enemy_shots[i].speed * (float)dt;
            step_y = enemy_shots[i].dy * enemy_shots[i].speed * (float)dt;

            enemy_shots[i].x += step_x;
            enemy_shots[i].y += step_y;

            // valvula fechada: o tiro que entra nela para ali
            if (valve_blocks(enemy_shots[i].x, enemy_shots[i].y,
                enemy_shots[i].dx, enemy_shots[i].dy))
            {
                enemy_shots[i].x -= step_x;
                enemy_shots[i].y -= step_y;
                enemy_shots[i].active = false;
                continue;
            }
        }

        enemy_shots[i].life -= (float)dt;

        // tiro que entra na parede some ali: o virus nao cai livre e o esporo
        // nao pousa (D8a)
        if (point_in_solid(enemy_shots[i].x, enemy_shots[i].y))
        {
            enemy_shots[i].active = false;
            continue;
        }

        if (enemy_shots[i].life <= 0.0f)
        {
            // o virus da rajada termina o voo e cai livre no muco (#86)
            if (enemy_shots[i].kind == SHOT_VIRION)
            {
                spawn_free_virus(enemy_shots[i].x, enemy_shots[i].y);
            }
            // o esporo termina o voo e pousa, preso dentro do mundo (D5)
            else if (enemy_shots[i].kind == SHOT_SPORE)
            {
                spawn_ground_spore(enemy_shots[i].x, enemy_shots[i].y);
            }

            enemy_shots[i].active = false;
            continue;
        }

        d2 = squared_distance(enemy_shots[i].x, enemy_shots[i].y, player.x, player.y);

        // escudo da defesa ativa destroi o projetil antes de ele chegar (#236)
        if (defense_timer > 0.0
            && d2 <= (SHIELD_RADIUS + ENEMY_SHOT_RADIUS) * (SHIELD_RADIUS + ENEMY_SHOT_RADIUS))
        {
            enemy_shots[i].active = false;
            emit_sfx_at(SFX_EVENT_HIT, enemy_shots[i].x, enemy_shots[i].y);

            if (enemy_shots[i].kind == SHOT_VIRION)
            {
                set_feedback("a defesa destruiu o vírus da rajada");
            }
            else if (enemy_shots[i].kind == SHOT_SPORE)
            {
                set_feedback("a defesa destruiu o esporo");
            }
            else if (enemy_shots[i].kind == SHOT_CASEUM)
            {
                set_feedback("a defesa destruiu o cuspe caseoso");
            }
            else if (enemy_shots[i].kind == SHOT_BUD)
            {
                set_feedback("a defesa destruiu o broto da levedura");
            }
            else if (enemy_shots[i].kind == SHOT_HOMING)
            {
                set_feedback("a defesa destruiu o tiro do bacilo");
            }
            else if (enemy_shots[i].kind == SHOT_CLUMP)
            {
                set_feedback("a defesa destruiu o vírus do aglomerado");
            }
            else
            {
                set_feedback("a defesa destruiu a toxina");
            }

            continue;
        }

        if (d2 <= (float)((PLAYER_RADIUS + ENEMY_SHOT_RADIUS) * (PLAYER_RADIUS + ENEMY_SHOT_RADIUS)))
        {
            enemy_shots[i].active = false;

            // o esporo que bate no nanobo some sem pousar (D5)
            if (damage_player(enemy_shots[i].damage))
            {
                if (enemy_shots[i].kind == SHOT_VIRION)
                {
                    set_feedback("vírus da rajada: <x:-6 de integridade>");
                }
                else if (enemy_shots[i].kind == SHOT_SPORE)
                {
                    set_feedback("esporo do bolor: <x:-8 de integridade>");
                }
                else if (enemy_shots[i].kind == SHOT_CASEUM)
                {
                    set_feedback("cuspe caseoso: <x:-8 de integridade>");
                }
                else if (enemy_shots[i].kind == SHOT_BUD)
                {
                    set_feedback("broto da levedura: <x:-6 de integridade>");
                }
                else if (enemy_shots[i].kind == SHOT_HOMING)
                {
                    set_feedback("tiro do bacilo: <x:-6 de integridade>");
                }
                else if (enemy_shots[i].kind == SHOT_CLUMP)
                {
                    set_feedback("vírus do aglomerado: <x:-6 de integridade>");
                }
                else
                {
                    set_feedback("toxina do coco: <x:-8 de integridade>");
                }
            }

            // o virus que bate no nanobo continua sendo virus: cai livre ali (#86)
            if (enemy_shots[i].kind == SHOT_VIRION)
            {
                spawn_free_virus(enemy_shots[i].x, enemy_shots[i].y);
            }
        }
    }
}

// cada bacteria age pela forma: o bacilo ameaca o nanobo e o coco ameaca o
// paciente (#235)
static float update_bacteria_ai(int index, float dt)
{
    float dx = player.x - agents[index].x;
    float dy = player.y - agents[index].y;
    float dist = sqrtf(dx * dx + dy * dy);

    update_alert(index, dist, dt);

    if (agents[index].shape == SHAPE_COCCUS)
    {
        coccus_toxin(index, dx, dy, dist, dt);
        return coccus_ai(index, dt);
    }

    return bacillus_ai(index, dx, dy, dist, dt);
}

// levedura: acorda a 200 px, avanca devagar no nanobo e volta a vagar ao perder
// o alvo; o dano e o de contato, e a cada YEAST_SPIT_TIME ela incha e cospe um
// broto no nanobo (02/12)
static float yeast_ai(int index, float dt)
{
    Agent* a = &agents[index];
    float dx = player.x - a->x;
    float dy = player.y - a->y;
    float dist = sqrtf(dx * dx + dy * dy);

    update_alert(index, dist, dt);

    if (a->ai_state != AI_ALERT)
    {
        a->windup = 0.0f;
        a->windup_total = 0.0f;
        wander(index, dt);
        return (float)a->speed;
    }

    if (dist > 0.001f)
    {
        a->dx = dx / dist;
        a->dy = dy / dist;
    }

    // aviso do broto: a levedura incha e fica parada antes de cuspir
    if (a->windup > 0.0f)
    {
        a->windup -= dt;

        if (a->windup <= 0.0f)
        {
            a->windup = 0.0f;
            a->windup_total = 0.0f;
            a->attack_timer = YEAST_SPIT_TIME;

            if (dist > 0.001f)
            {
                fire_enemy_shot(SHOT_BUD, a->x, a->y, a->dx, a->dy,
                    YEAST_SPIT_SPEED, YEAST_SPIT_DAMAGE);
            }
        }

        return 0.0f;
    }

    a->attack_timer -= dt;

    if (a->attack_timer <= 0.0f && dist <= YEAST_SPIT_RANGE)
    {
        a->windup = TELEGRAPH_TIME;
        a->windup_total = TELEGRAPH_TIME;
        emit_sfx_at(SFX_EVENT_WARNING, a->x, a->y);
        return 0.0f;
    }

    return YEAST_ALERT_SPEED;
}

// direcao da hifa (D6): para a celula do paciente viva mais perto, fixada
// quando a colonia nasce; sem celula, para a direita (#229)
static void aim_hypha(int index)
{
    int cell = nearest_cell(index);
    float dx;
    float dy;
    float d;

    agents[index].hypha_dx = 1.0f;
    agents[index].hypha_dy = 0.0f;

    if (cell == -1)
    {
        return;
    }

    dx = agents[cell].x - agents[index].x;
    dy = agents[cell].y - agents[index].y;
    d = sqrtf(dx * dx + dy * dy);

    if (d > 0.001f)
    {
        agents[index].hypha_dx = dx / d;
        agents[index].hypha_dy = dy / d;
    }
}

// colonias de bolor vivas: o teto de MOLD_CAP nao conta os esporos (#229)
static int molds_alive(void)
{
    int i;
    int n = 0;

    for (i = 0; i < agents_count; i++)
    {
        if (agents[i].active && agents[i].species == SPECIES_MOLD)
        {
            n = n + 1;
        }
    }

    return n;
}

// a hifa cresce um segmento por vez ate HYPHA_MAX; cheia, o tempo para (#229)
static void update_hypha(int index, double dt)
{
    // na sala da corrida da hifa quem cresce e o puzzle, rumo ao vaso (Task 9)
    if (puzzle_controls_agent(index))
    {
        return;
    }

    if (agents[index].species != SPECIES_MOLD || agents[index].hypha_len >= HYPHA_MAX)
    {
        return;
    }

    agents[index].hypha_timer -= (float)dt;

    if (agents[index].hypha_timer <= 0.0f)
    {
        float nx;
        float ny;

        agents[index].hypha_timer = random_hypha_time();

        // a hifa para quando o proximo segmento cairia numa parede (D8a)
        hypha_segment(index, agents[index].hypha_len + 1, &nx, &ny);

        if (!point_in_solid(nx, ny))
        {
            agents[index].hypha_len = agents[index].hypha_len + 1;
        }
    }
}

// esporo pousado (D5): em GERMINATE_TIME vira colonia nova na mesma vaga, sem
// hifa e mirando pela D6; com MOLD_CAP colonias vivas ele espera a vaga (#229)
static void update_spore(int index, double dt)
{
    if (agents[index].species != SPECIES_SPORE)
    {
        return;
    }

    if (agents[index].germinate_timer > 0.0f)
    {
        agents[index].germinate_timer -= (float)dt;

        if (agents[index].germinate_timer > 0.0f)
        {
            return;
        }

        agents[index].germinate_timer = 0.0f;
    }

    if (molds_alive() >= MOLD_CAP)
    {
        return;
    }

    // a colonia nao nasce em cima da celula do paciente: com o esporo perto
    // dela, a germinacao espera; ele segue ameaca e pode ser destruido
    {
        int c;

        for (c = 0; c < agents_count; c++)
        {
            float reach;

            if (!agents[c].active || agents[c].species != SPECIES_CELL)
            {
                continue;
            }

            reach = (float)MOLD_RADIUS + agent_radius(c);

            if (squared_distance(agents[index].x, agents[index].y, agents[c].x, agents[c].y)
                < reach * reach)
            {
                return;
            }
        }
    }

    // a mesma ameaca muda de forma: o esporo vira a colonia, sem somar outra
    agents[index].species = SPECIES_MOLD;
    reset_agent(index);
    agents[index].host_cell = -1;
    aim_hypha(index);
}

// esporo dormente do C. difficile (spec 8.1): enquanto houver aliado vivo ele
// espera; quando a microbiota cai, germina na mesma vaga e vira ameaca
static void update_dormant_spore(int index)
{
    int i;

    if (agents[index].species != SPECIES_CDIFF_SPORE || agents[index].stage != STAGE_DORMANT)
    {
        return;
    }

    for (i = 0; i < agents_count; i++)
    {
        if (agents[i].active && (agents[i].species == SPECIES_MICROBIOTA
            || agents[i].species == SPECIES_MACROPHAGE))
        {
            return;
        }
    }

    agents[index].species = SPECIES_CDIFF;
    agents[index].shape = SHAPE_BACILLUS;
    reset_agent(index);
    agents[index].host_cell = -1;

    // a mesma vaga muda de forma: o esporo vira mais uma ameaca na fase
    phase_threats = phase_threats + 1;
    run_progress.threats = run_progress.threats + 1;

    emit_sfx_at(SFX_EVENT_HIT, agents[index].x, agents[index].y);
    set_feedback("a microbiota caiu: o esporo do C. difficile germinou");
}

// colonia de bolor: nao anda; com a hifa cheia e em alerta solta SPORE_COUNT
// esporos em leque a cada SPORE_INTERVAL, da ponta da hifa para o nanobo (#229)
static float mold_ai(int index, float dt)
{
    float dx = player.x - agents[index].x;
    float dy = player.y - agents[index].y;
    float tx;
    float ty;
    float aim;
    int k;

    // na corrida da hifa quem manda no crescimento e o puzzle (Task 9): a
    // colonia nao solta esporos durante o desafio
    if (puzzle_controls_agent(index))
    {
        return 0.0f;
    }

    update_alert(index, sqrtf(dx * dx + dy * dy), dt);

    if (agents[index].ai_state != AI_ALERT || agents[index].hypha_len < HYPHA_MAX)
    {
        return 0.0f;
    }

    agents[index].spore_timer -= dt;

    if (agents[index].spore_timer > 0.0f)
    {
        return 0.0f;
    }

    agents[index].spore_timer = SPORE_INTERVAL;
    hypha_segment(index, HYPHA_MAX, &tx, &ty);
    dx = player.x - tx;
    dy = player.y - ty;

    // nanobo em cima da ponta: o leque segue a hifa
    if (dx * dx + dy * dy > 0.000001f)
    {
        aim = atan2f(dy, dx);
    }
    else
    {
        aim = atan2f(agents[index].hypha_dy, agents[index].hypha_dx);
    }

    // um leque conta uma vez, nao um por esporo
    progress.spore_bursts = progress.spore_bursts + 1;

    for (k = 0; k < SPORE_COUNT; k++)
    {
        float a = aim + (float)(k - SPORE_COUNT / 2) * SPORE_SPREAD * (float)M_PI / 180.0f;
        int s = fire_enemy_shot(SHOT_SPORE, tx, ty, cosf(a), sinf(a), SPORE_SPEED, SPORE_DAMAGE);

        if (s != -1)
        {
            enemy_shots[s].life = SPORE_FLIGHT;
        }
    }

    return 0.0f;
}

// posto da sala 2: tocar no H uma vez por visita enche a Reserva, o Pulso e
// repara 30 de integridade (spec §5.1); a visita acaba ao trocar de sala
static void update_rest_station(void)
{
    int room = level_current_room();

    if (room != rest_station_room)
    {
        rest_station_room = room;
        rest_station_used = false;
    }

    if (rest_station_used || room < 0
        || level_tile_at(player.x, player.y) != TILE_REST)
    {
        return;
    }

    rest_station_used = true;

    // o aviso lista so o que o posto repoe de verdade (02/12): sem Reserva no
    // orgao ela nao entra, e o Pulso so aparece quando nasce a coleta
    {
        static char rest_text[96];
        bool health = player.health < PLAYER_MAX_HEALTH;
        bool refill_reserve = reserve_charges_left() < RESERVE_CHARGES;
        bool reserve = reserve_available() && refill_reserve;
        bool pulse = pulse_charges() < PULSE_CHARGES;

        player.health = fminf(player.health + REPAIR_AMOUNT, PLAYER_MAX_HEALTH);

        if (refill_reserve)
        {
            reserve_set(RESERVE_CHARGES);
        }

        // o Pulso volta por um coletavel no chao: a coleta ja toca o som e o feel
        if (pulse)
        {
            spawn_pickup(PICKUP_PULSE, player.x, player.y);
        }

        if (health && reserve && pulse)
        {
            snprintf(rest_text, sizeof(rest_text),
                "posto: recarreguei a integridade, a Reserva e o Pulso");
        }
        else if (health && reserve)
        {
            snprintf(rest_text, sizeof(rest_text),
                "posto: recarreguei a integridade e a Reserva");
        }
        else if (health && pulse)
        {
            snprintf(rest_text, sizeof(rest_text),
                "posto: recarreguei a integridade e o Pulso");
        }
        else if (reserve && pulse)
        {
            snprintf(rest_text, sizeof(rest_text),
                "posto: recarreguei a Reserva e o Pulso");
        }
        else if (health)
        {
            snprintf(rest_text, sizeof(rest_text), "posto: recarreguei a integridade");
        }
        else if (reserve)
        {
            snprintf(rest_text, sizeof(rest_text), "posto: recarreguei a Reserva");
        }
        else if (pulse)
        {
            snprintf(rest_text, sizeof(rest_text), "posto: recarreguei o Pulso");
        }
        else
        {
            snprintf(rest_text, sizeof(rest_text), "posto: nada a recarregar");
        }

        gameplay_sfx(SFX_EVENT_ITEM);
        set_feedback(rest_text);
    }
}

// celula do paciente saudavel mais perto de um ponto, dentro do alcance; -1
// quando nao ha hemacia livre por perto (02/12)
static int nearest_healthy_cell(float x, float y, float range)
{
    int i;
    int best = -1;
    float best_d = range * range;

    for (i = 0; i < agents_count; i++)
    {
        float d;

        if (!agents[i].active || agents[i].species != SPECIES_CELL || cell_virus(i) != -1)
        {
            continue;
        }

        d = squared_distance(x, y, agents[i].x, agents[i].y);

        if (d <= best_d)
        {
            best = i;
            best_d = d;
        }
    }

    return best;
}

// merozoito livre (02/12): deriva devagar; quando o jogador mira nele e ha uma
// hemacia saudavel a MEROZOITE_HIDE_RANGE, escorrega para a lateral dela, fica
// MEROZOITE_HIDE_TIME sem poder ser alvo e volta. No ciclo da malaria fica quieto
static float plasmodium_ai(int index, float dt)
{
    Agent* a = &agents[index];
    float dx = player.x - a->x;
    float dy = player.y - a->y;
    int cell;

    // em alerta como os outros invasores: o ataque so vale com o nanobo perto (02/12)
    update_alert(index, sqrtf(dx * dx + dy * dy), dt);

    // escondido: nao anda e nao pode ser alvo; ao sair, volta para o lado da celula
    if (a->hidden_timer > 0.0f)
    {
        a->hidden_timer -= dt;

        if (a->hidden_timer <= 0.0f)
        {
            a->hidden_timer = 0.0f;

            if (a->hide_cell >= 0 && agents[a->hide_cell].active)
            {
                push_out_of_solids(&a->x, &a->y, agent_radius(index));
            }

            a->hide_cell = -1;
            a->special_cooldown = MEROZOITE_HIDE_COOLDOWN;
        }

        return 0.0f;
    }

    // aviso do esconderijo: desliza para a lateral da celula durante o aviso
    if (a->windup > 0.0f)
    {
        float remaining;

        a->windup -= dt;
        cell = a->hide_cell;

        if (cell < 0 || !agents[cell].active || cell_virus(cell) != -1)
        {
            a->windup = 0.0f;
            a->windup_total = 0.0f;
            a->hide_cell = -1;
        }
        else
        {
            float ox = a->x - agents[cell].x;
            float oy = a->y - agents[cell].y;
            float od = sqrtf(ox * ox + oy * oy);
            float side = agent_radius(cell) + agent_radius(index) + 1.0f;
            float tx;
            float ty;
            float sdx;
            float sdy;
            float sd;

            if (od < 0.001f)
            {
                ox = 1.0f;
                oy = 0.0f;
                od = 1.0f;
            }

            tx = agents[cell].x + ox / od * side;
            ty = agents[cell].y + oy / od * side;

            if (a->windup <= 0.0f)
            {
                a->windup = 0.0f;
                a->windup_total = 0.0f;
                a->x = tx;
                a->y = ty;
                a->hidden_timer = MEROZOITE_HIDE_TIME;
                a->special_cooldown = MEROZOITE_HIDE_COOLDOWN;
                return 0.0f;
            }

            sdx = tx - a->x;
            sdy = ty - a->y;
            sd = sqrtf(sdx * sdx + sdy * sdy);
            remaining = a->windup > 0.001f ? a->windup : 0.001f;

            if (sd > 0.5f)
            {
                a->dx = sdx / sd;
                a->dy = sdy / sd;
                return sd / remaining;
            }

            return 0.0f;
        }
    }

    if (a->special_cooldown > 0.0f)
    {
        a->special_cooldown -= dt;
    }

    // no ciclo sincronizado ele fica quieto: o puzzle manda na sala (Task 9)
    if (a->special_cooldown <= 0.0f && a->ai_state == AI_ALERT
        && !puzzle_is(PUZZLE_CYCLE))
    {
        bool aimed = scan_target == index;

        if (!aimed && aim_point_set)
        {
            aimed = squared_distance(aim_point_x, aim_point_y, a->x, a->y)
                <= MEROZOITE_AIM_RANGE * MEROZOITE_AIM_RANGE;
        }

        if (aimed)
        {
            cell = nearest_healthy_cell(a->x, a->y, MEROZOITE_HIDE_RANGE);

            if (cell != -1)
            {
                a->hide_cell = cell;
                a->windup = TELEGRAPH_TIME;
                a->windup_total = TELEGRAPH_TIME;
                emit_sfx_at(SFX_EVENT_WARNING, a->x, a->y);
                return 0.0f;
            }
        }
    }

    wander(index, dt);
    return (float)a->speed;
}

// o gametócito encosta na borda de fora da sala quando esta a menos de um tile
// (a parede) mais o raio dele mais a folga da borda
static bool gametocyte_on_edge(int index, int room)
{
    float gap = (float)TILE + agent_radius(index) + GAMETOCYTE_EDGE_GAP;
    float x = agents[index].x;
    float y = agents[index].y;

    return x - level_room_origin_x(room) <= gap
        || level_room_origin_x(room) + (float)ROOM_PX_W - x <= gap
        || y - level_room_origin_y(room) <= gap
        || level_room_origin_y(room) + (float)ROOM_PX_H - y <= gap;
}

// o gametócito escapou: -10 vitais, -15 pontos, a fala e o aviso (spec 01/12 §3)
static void gametocyte_escape(int index)
{
    float x = agents[index].x;
    float y = agents[index].y;

    exclude_from_goal(index);
    agents[index].active = false;
    patient_vitals = fmaxf(patient_vitals - GAMETOCYTE_ESCAPE_VITALS, 0.0f);
    score = score - GAMETOCYTE_ESCAPE_POINTS;
    progress.gametocytes_escaped = progress.gametocytes_escaped + 1;

    if (score < 0)
    {
        score = 0;
    }

    emit_sfx_at(SFX_EVENT_WARNING, x, y);
    bark_emit(BARK_HYPNOZOITE_LEFT);
    set_feedback("o gametócito escapou para a borda: <x:-10 vitais>");
}

// gametócito: nao ataca e foge do nanobo rumo a borda mais perto; parado nela
// por 2 s, transmite ao mosquito e some da sala (spec 01/12 §3)
static float gametocyte_ai(int index, float dt)
{
    int room = level_room_at(agents[index].x, agents[index].y);
    float x = agents[index].x;
    float y = agents[index].y;
    float left;
    float right;
    float top;
    float bottom;
    float dx = 0.0f;
    float dy = 0.0f;
    float away_x = x - player.x;
    float away_y = y - player.y;
    float away = sqrtf(away_x * away_x + away_y * away_y);
    float len;

    if (room == -1)
    {
        room = level_current_room();
    }

    if (room == -1)
    {
        wander(index, dt);
        return (float)GAMETOCYTE_SPEED;
    }

    left = x - level_room_origin_x(room);
    right = level_room_origin_x(room) + (float)ROOM_PX_W - x;
    top = y - level_room_origin_y(room);
    bottom = level_room_origin_y(room) + (float)ROOM_PX_H - y;

    if (left <= right && left <= top && left <= bottom)
    {
        dx = -1.0f;
    }
    else if (right <= top && right <= bottom)
    {
        dx = 1.0f;
    }
    else if (top <= bottom)
    {
        dy = -1.0f;
    }
    else
    {
        dy = 1.0f;
    }

    // perto do nanobo, soma um empurrao para o lado contrario
    if (away > 0.001f && away < 80.0f)
    {
        dx = dx + away_x / away * 0.6f;
        dy = dy + away_y / away * 0.6f;
    }

    len = sqrtf(dx * dx + dy * dy);

    if (len > 0.001f)
    {
        agents[index].dx = dx / len;
        agents[index].dy = dy / len;
    }

    agents[index].stage_timer = gametocyte_on_edge(index, room)
        ? agents[index].stage_timer + dt : 0.0f;

    if (agents[index].stage_timer >= GAMETOCYTE_EDGE_TIME)
    {
        gametocyte_escape(index);
        return 0.0f;
    }

    return (float)GAMETOCYTE_SPEED;
}

// tripomastigota livre (02/12): zigue-zague de senoide de
// TRYPANOSOMA_ZIG_AMPLITUDE e periodo TRYPANOSOMA_ZIG_PERIOD rumo a celula do
// paciente mais perto (sem alerta) ou ao nanobo (em alerta); o dano e o contato
static float trypanosoma_ai(int index, float dt)
{
    Agent* a = &agents[index];
    float dx = player.x - a->x;
    float dy = player.y - a->y;
    float dist = sqrtf(dx * dx + dy * dy);
    float vx;
    float vy;
    float speed;
    float len;
    float lateral;
    float omega;
    int cell = -1;

    update_alert(index, dist, dt);

    // no puzzle de interceptar o movimento continua o de antes (raia ia, 02/12)
    if (puzzle_is(PUZZLE_INTERCEPT))
    {
        return bacillus_ai(index, dx, dy, dist, dt);
    }

    if (a->ai_state == AI_ALERT)
    {
        vx = dx;
        vy = dy;
        speed = BACILLUS_CHASE_SPEED;
    }
    else
    {
        cell = nearest_cell(index);

        // sem celula do paciente, ele vaga como antes
        if (cell == -1)
        {
            wander(index, dt);
            return (float)a->speed;
        }

        vx = agents[cell].x - a->x;
        vy = agents[cell].y - a->y;
        speed = TRYPANOSOMA_SPEED;
    }

    len = sqrtf(vx * vx + vy * vy);

    if (len < 0.001f)
    {
        wander(index, dt);
        return speed;
    }

    vx = vx / len;
    vy = vy / len;

    // a senoide e a posicao lateral: a velocidade lateral e a derivada dela
    a->zig_timer += dt;
    omega = 2.0f * (float)M_PI / TRYPANOSOMA_ZIG_PERIOD;
    lateral = TRYPANOSOMA_ZIG_AMPLITUDE * omega * cosf(omega * a->zig_timer);

    // perpendicular de (vx, vy) e (-vy, vx): a senoide entra somada ao rumo
    {
        float zx = vx * speed - vy * lateral;
        float zy = vy * speed + vx * lateral;

        len = sqrtf(zx * zx + zy * zy);

        if (len < 0.001f)
        {
            wander(index, dt);
            return speed;
        }

        a->dx = zx / len;
        a->dy = zy / len;
    }

    return len;
}

// bacilo de Koch livre: anda devagar; em alerta para por TELEGRAPH_TIME (anel)
// e solta um tiro teleguiado a cada MYCOBACTERIUM_SHOOT_TIME (02/12); o MDR usa
// o mesmo ataque, so muda o numero de doses
static float mycobacterium_ai(int index, float dt)
{
    Agent* a = &agents[index];
    float dx = player.x - a->x;
    float dy = player.y - a->y;
    float dist = sqrtf(dx * dx + dy * dy);

    update_alert(index, dist, dt);

    if (a->ai_state != AI_ALERT)
    {
        a->windup = 0.0f;
        a->windup_total = 0.0f;
        wander(index, dt);
        return (float)a->speed;
    }

    if (dist > 0.001f)
    {
        a->dx = dx / dist;
        a->dy = dy / dist;
    }

    // aviso: o bacilo para e o anel mostra o tiro chegando
    if (a->windup > 0.0f)
    {
        a->windup -= dt;

        if (a->windup <= 0.0f)
        {
            int s;

            a->windup = 0.0f;
            a->windup_total = 0.0f;
            a->attack_timer = MYCOBACTERIUM_SHOOT_TIME;

            s = fire_enemy_shot(SHOT_HOMING, a->x, a->y, a->dx, a->dy,
                HOMING_SHOT_SPEED, HOMING_SHOT_DAMAGE);

            if (s != -1)
            {
                enemy_shots[s].life = HOMING_SHOT_LIFE;
            }
        }

        return 0.0f;
    }

    a->attack_timer -= dt;

    if (a->attack_timer <= 0.0f && dist <= MYCOBACTERIUM_SHOOT_RANGE)
    {
        a->windup = TELEGRAPH_TIME;
        a->windup_total = TELEGRAPH_TIME;
        emit_sfx_at(SFX_EVENT_WARNING, a->x, a->y);
        return 0.0f;
    }

    return (float)a->speed;
}

// celula do musculo mais perto: o macrofago infectado procura a celula do
// musculo pelo nome; sem ela, aceita qualquer celula do corpo (spec 01/12 §3)
static int nearest_muscle_cell(float x, float y)
{
    int cell = nearest_cell_named("Célula do músculo", x, y);
    int best = -1;
    float best_d = 0.0f;
    int i;

    if (cell != -1)
    {
        return cell;
    }

    for (i = 0; i < agents_count; i++)
    {
        float d;

        if (!agents[i].active || agents[i].species != SPECIES_CELL)
        {
            continue;
        }

        d = squared_distance(x, y, agents[i].x, agents[i].y);

        if (best == -1 || d < best_d)
        {
            best = i;
            best_d = d;
        }
    }

    return best;
}

// o macrofago infectado entrega a amastigota a celula do musculo e vira um
// aliado comum (spec 01/12 §3)
static void deliver_amastigote(int macro, int parasite, int cell)
{
    agents[parasite].stage = STAGE_HIDDEN;
    agents[parasite].host_cell = cell;
    agents[parasite].stage_timer = TRYPANOSOMA_NEST_TIME;
    agents[parasite].x = agents[cell].x;
    agents[parasite].y = agents[cell].y;
    agents[macro].ally = true;
    emit_sfx_at(SFX_EVENT_WARNING, agents[macro].x, agents[macro].y);
    set_feedback("o macrófago entregou o ninho à célula do músculo");
}

// macrofago aliado: passeia devagar, sem atacar; o infectado anda ate a celula
// do musculo mais perto para entregar o ninho (spec 01/12 §3)
static float macrophage_ai(int index, float dt)
{
    int parasite = macrophage_trypanosoma(index);

    if (parasite != -1)
    {
        int cell = nearest_muscle_cell(agents[index].x, agents[index].y);

        if (cell != -1)
        {
            float dx = agents[cell].x - agents[index].x;
            float dy = agents[cell].y - agents[index].y;
            float dist = sqrtf(dx * dx + dy * dy);
            float reach = agent_radius(index) + agent_radius(cell) + 2.0f;

            if (dist <= reach)
            {
                deliver_amastigote(index, parasite, cell);
                return 0.0f;
            }

            if (dist > 0.001f)
            {
                agents[index].dx = dx / dist;
                agents[index].dy = dy / dist;
            }
        }

        return (float)INFECTED_MACROPHAGE_SPEED;
    }

    wander(index, dt);
    return (float)agents[index].speed;
}

void update_match(double dt)
{
    float dir_x = 0.0f;
    float dir_y = 0.0f;

    // a conversa de entrada do orgao entra na fila quando a partida comeca
    if (entrance_pending)
    {
        entrance_pending = false;
        conversation_request(entrance_id);
    }

    // o aviso dispara mesmo com card na tela; o tempo dele so corre sem card
    update_objective_notice(dt);

    // card de conceito na tela: a partida fica parada ate ele fechar (#222)
    if (pending_card() != CARD_NONE)
    {
        return;
    }

    // a transicao roda sozinha: a simulacao fica parada, a camera desliza e os
    // agentes da sala nova nascem no fim (spec §5.2, Review Focus 2)
    if (level_transition_active())
    {
        level_update((float)dt);
        update_camera();
        return;
    }

    // a estacao de coloracao aberta segura o mundo: so o tempo do alcool anda
    // enquanto o jogador pipeta (Task 9)
    if (station_active())
    {
        puzzle_update((float)dt);
        return;
    }

    for (int i = 0; i < agents_count; i++)
    {
        float speed_factor = 1.0f;
        float move_speed = 0.0f;

        if (!agents[i].active)
            continue;

        update_virus(i, dt);
        update_parasites(i, dt);
        update_dose(i, dt);
        update_division(i, dt);
        update_hypha(i, dt);
        update_spore(i, dt);
        update_dormant_spore(i);

        // o virus de dentro da celula nao anda: acompanha a hospedeira; a celula
        // pode ter rompido neste quadro (#85, #86)
        if (!agents[i].active || virus_inside(i))
        {
            continue;
        }

        // a celula saudavel deriva e foge devagar; no endotelio, na sala de
        // puzzle, na do chefe e como hospedeira ela fica parada (#235, 02/12).
        // presa pelo nanobo ela desliza de lado; a fixa volta para casa depois
        if (agents[i].species == SPECIES_CELL)
        {
            if (cell_can_slide(i))
            {
                cell_keep_clear_of_solids(i);
            }

            if (agents[i].nudging)
            {
                cell_slide(i, (float)dt);
            }
            else if (cell_is_movable(i))
            {
                update_cell(i, (float)dt);
            }
            else if (cell_can_slide(i))
            {
                cell_return_home(i, (float)dt);
            }

            continue;
        }

        // o esporo dormente tambem fica parado ate germinar (spec 8.1)
        if (agents[i].stage == STAGE_DORMANT)
        {
            continue;
        }

        // agente segurado: a bacteria do tutorial espera o primeiro scan;
        // o empurrao da defesa ainda move (#219, #235)
        if (agents[i].ai_state == AI_HOLD)
        {
            if (i == tutorial_index && agents[i].layers > 0)
            {
                agents[i].ai_state = AI_WANDER;
            }
            else if (agents[i].impulse_timer <= 0.0f)
            {
                continue;
            }
        }

        // durante o empurrao da defesa a direcao e a velocidade vem do impulso
        if (agents[i].impulse_timer > 0.0f)
        {
            agents[i].impulse_timer -= (float)dt;
            speed_factor = DEFENSE_PUSH_MULTIPLIER;
            move_speed = (float)agents[i].speed;

            if (agents[i].impulse_timer <= 0.0f)
            {
                agents[i].impulse_timer = 0.0f;
                pick_new_direction(i);
            }
        }
        // o tripomastigota do interceptar anda no puzzle_update (Task 9)
        else if (puzzle_controls_agent(i))
        {
            move_speed = 0.0f;
        }
        else if (agents[i].species == SPECIES_MYCOBACTERIUM)
        {
            move_speed = mycobacterium_ai(i, (float)dt);
        }
        else if (species_is_bacterium(agents[i].species))
        {
            move_speed = update_bacteria_ai(i, (float)dt);
        }
        else if (agents[i].species == SPECIES_PLASMODIUM)
        {
            // o gametócito foge para a borda; o merozoíto deriva (#85, spec §3)
            move_speed = agents[i].stage == STAGE_GAMETOCYTE
                ? gametocyte_ai(i, (float)dt) : plasmodium_ai(i, (float)dt);
        }
        else if (agents[i].species == SPECIES_TRYPANOSOMA)
        {
            move_speed = trypanosoma_ai(i, (float)dt);
        }
        else if (agents[i].species == SPECIES_MACROPHAGE)
        {
            move_speed = macrophage_ai(i, (float)dt);
        }
        else if (agents[i].species == SPECIES_YEAST)
        {
            move_speed = yeast_ai(i, (float)dt);
        }
        else if (agents[i].species == SPECIES_MOLD)
        {
            move_speed = mold_ai(i, (float)dt);
        }
        else
        {
            wander(i, (float)dt);
            move_speed = (float)agents[i].speed;
        }

        {
            float step_x = (float)(agents[i].dx * move_speed * speed_factor * dt);
            float step_y = (float)(agents[i].dy * move_speed * speed_factor * dt);

            // o primeiro orgao do caso corre a 80% (02/12)
            step_x = step_x * enemy_speed_factor();
            step_y = step_y * enemy_speed_factor();

            agents[i].x += step_x;
            agents[i].y += step_y;

            // valvula fechada: o agente que entra nela nao avanca
            if (valve_blocks(agents[i].x, agents[i].y, agents[i].dx, agents[i].dy))
            {
                agents[i].x -= step_x;
                agents[i].y -= step_y;
            }
        }

        bounce_agent_off_bounds(i);
    }

    match_time = match_time + dt;
    run_time = run_time + dt;

    if (invulnerability_timer > 0.0)
    {
        invulnerability_timer -= dt;

        if (invulnerability_timer < 0.0)
        {
            invulnerability_timer = 0.0;
        }
    }

    // fim da janela de defesa vira o inicio da recarga (#17)
    if (defense_timer > 0.0)
    {
        defense_timer -= dt;

        if (defense_timer <= 0.0)
        {
            defense_timer = 0.0;
            defense_cooldown_timer = DEFENSE_COOLDOWN;
        }
    }
    else if (defense_cooldown_timer > 0.0)
    {
        defense_cooldown_timer -= dt;

        if (defense_cooldown_timer < 0.0)
        {
            defense_cooldown_timer = 0.0;
        }
    }

    // cooldown do ataque (#64)
    if (attack_cooldown_timer > 0.0)
    {
        attack_cooldown_timer -= dt;

        if (attack_cooldown_timer < 0.0)
        {
            attack_cooldown_timer = 0.0;
        }
    }

    // trava do disparo depois de arma errada (RF-06)
    if (fire_lock_timer > 0.0)
    {
        fire_lock_timer -= dt;

        if (fire_lock_timer < 0.0)
        {
            fire_lock_timer = 0.0;
        }
    }

    // a mensagem educacional some sozinha e nunca bloqueia o jogo (#178)
    if (feedback_timer > 0.0)
    {
        feedback_timer -= dt;

        if (feedback_timer <= 0.0)
        {
            feedback_timer = 0.0;
            feedback = NULL;

            // o aviso da sala que esperava entra agora (D8a)
            if (feedback_next != NULL)
            {
                set_feedback(feedback_next);
                feedback_next = NULL;
            }
        }
    }


    // direcao pedida pelas teclas: a diagonal soma os dois eixos, como antes (#179)
    if (key_up)
    {
        dir_y -= 1.0f;
        player.facing = PLAYER_FACING_UP;
    }

    if (key_down)
    {
        dir_y += 1.0f;
        player.facing = PLAYER_FACING_DOWN;
    }

    if (key_left)
    {
        dir_x -= 1.0f;
        player.facing = PLAYER_FACING_LEFT;
    }

    if (key_right)
    {
        dir_x += 1.0f;
        player.facing = PLAYER_FACING_RIGHT;
    }

    // acelera enquanto a tecla esta apertada e freia quando ela solta (#179)
    nudge_into_opening(dir_x, dir_y, dt);

    player.vx = approach(player.vx, dir_x * player.speed,
        (dir_x != 0.0f ? PLAYER_ACCEL : PLAYER_DECEL) * (float)dt);
    player.vy = approach(player.vy, dir_y * player.speed,
        (dir_y != 0.0f ? PLAYER_ACCEL : PLAYER_DECEL) * (float)dt);

    // no biofilme o nanobo anda pela metade (#237)
    float step_start_x = player.x;
    float step_start_y = player.y;

    player.x = player.x + player.vx * player_slow_factor() * (float)dt;
    player.y = player.y + player.vy * player_slow_factor() * (float)dt;

    update_cardiac_rules(dt);

    // o nanobo nao entra em parede, pilar ou porta fechada (D8a); a porta
    // aberta deixa o centro cruzar a borda, e o level_update dispara o deslize
    push_out_of_solids(&player.x, &player.y, (float)PLAYER_RADIUS);

    // o posto da sala 2 responde ao toque antes dos coletaveis do quadro
    update_rest_station();

    // coletaveis por contato, com o raio do nanobo + 10 (task 6)
    items_update((float)dt);

    repel_touching_agents();
    boss_update((float)dt);
    update_projectiles(dt);
    update_enemy_shots(dt);
    update_hazards(dt);

    // puzzles da sala (Task 9): coloracao, celulas escondidas, hifa, plasmidio,
    // ciclo e interceptacao; roda depois dos tiros para a carga do Ataque T
    // resolver no mesmo quadro
    puzzle_update((float)dt);

    update_camera();

    int touched = touching_agent();

    if (touched != -1
        && agents[touched].species != SPECIES_CELL
        && defense_timer <= 0.0)
    {
        // contato a cada quadro nao pode reescrever a mensagem sem dano novo (#178)
        if (damage_player(contact_damage_amount()))
        {
            set_feedback("contato com invasor: <x:perdi integridade>");
        }
    }

    // a hifa fere ao toque, com a invulnerabilidade, mesmo com a defesa ativa (#229)
    {
        int seg = 0;

        if (hypha_touching(player.x, player.y, (float)PLAYER_RADIUS, &seg) != -1
            && damage_player(HYPHA_DAMAGE))
        {
            set_feedback("hifa: <x:-10 de integridade>");
        }
    }

    // o corpo do chefe empurra o nanobo como uma parede (QA de 01/12)
    collide_boss_body();
    collide_agents();

    // a celula e a hifa empurram o nanobo: ele continua fora dos solidos; a
    // rede de seguranca roda antes do level_update para um empurrao lateral nao
    // virar transicao de sala atraves da parede (QA de 01/12)
    push_out_of_solids(&player.x, &player.y, (float)PLAYER_RADIUS);

    // preso contra uma celula saudavel: meio segundo apertando faz a celula
    // deslizar de lado e abrir a passagem (spec de 02/12)
    {
        float moved_x = player.x - step_start_x;
        float moved_y = player.y - step_start_y;
        float moved = sqrtf(moved_x * moved_x + moved_y * moved_y);

        update_cell_nudge_state(dir_x, dir_y, moved / (float)dt, (float)dt);
    }

    level_keep_player_in_room();
    level_update((float)dt);

    // e de novo depois da valvula: o recuo dela tambem respeita parede
    level_keep_player_in_room();

    // sala do figado contida com hipnozoito dormindo: a recaida fica avisada
    {
        int room = level_current_room();

        if (room != hypnozoite_room)
        {
            hypnozoite_room = room;
            hypnozoite_warned = false;
        }

        if (!hypnozoite_warned && level_room_contained(room))
        {
            int h = 0;
            int i;

            for (i = 0; i < agents_count; i++)
            {
                if (agents[i].active && agents[i].species == SPECIES_PLASMODIUM
                    && agents[i].stage == STAGE_DORMANT)
                {
                    h = h + 1;
                }
            }

            if (h > 0)
            {
                hypnozoite_warned = true;
                bark_emit(BARK_HYPNOZOITE_LEFT);
            }
        }
    }

    // falas de estado: vitais baixos e a sala que fecha ou abre (F2c)
    if (patient_vitals < BARK_LOW_VITALS_AT)
    {
        if (!low_vitals_warned)
        {
            low_vitals_warned = true;
            bark_emit(BARK_LOW_VITALS);
        }
    }
    else
    {
        low_vitals_warned = false;
    }

    {
        bool locked = level_room_locked(level_current_room());

        if (locked != room_lock_warned)
        {
            room_lock_warned = locked;

            // a sala do chefe ja avisa pelo cartao de entrada; o toast empilhado
            // cobria o corpo dele (QA de 01/12)
            if (!(locked && boss_active()))
            {
                bark_emit(locked ? BARK_ROOM_LOCKED : BARK_ROOM_CLEARED);
            }
        }
    }

    conclude_phase_if_ready();
}

// entrada na sala do chefe: o nanobo nunca nasce dentro do corpo do chefe e
// ganha 1,5 s de folga no dano de contato (02/12)
void boss_entry_grace(void)
{
    float min_distance = boss.radius + BOSS_ENTRY_GAP;
    float dx;
    float dy;
    float dist;

    if (!boss.active || boss.defeated)
    {
        return;
    }

    dx = player.x - boss.x;
    dy = player.y - boss.y;
    dist = sqrtf(dx * dx + dy * dy);

    if (dist < min_distance)
    {
        // no centro do corpo nao ha direcao: sai para baixo, longe do portao
        if (dist < 0.001f)
        {
            dx = 0.0f;
            dy = 1.0f;
            dist = 1.0f;
        }

        player.x = boss.x + dx / dist * min_distance;
        player.y = boss.y + dy / dist * min_distance;
        player.vx = 0.0f;
        player.vy = 0.0f;
        push_out_of_solids(&player.x, &player.y, (float)PLAYER_RADIUS);
    }

    if (invulnerability_timer < (double)BOSS_CONTACT_GRACE)
    {
        invulnerability_timer = (double)BOSS_CONTACT_GRACE;
    }
}

#ifdef _DEBUG
// sala e tile da saida do orgao; false quando o orgao nao tem X
static bool find_exit_tile(int* room, int* row, int* col)
{
    int r;

    for (r = 0; r < level_room_count(); r++)
    {
        const RoomDef* def = level_room(r);
        int y;
        int x;

        for (y = 0; y < ROOM_ROWS; y++)
        {
            for (x = 0; x < ROOM_COLS; x++)
            {
                if (def->grid[y][x] == 'X')
                {
                    *room = r;
                    *row = y;
                    *col = x;
                    return true;
                }
            }
        }
    }

    return false;
}

void debug_complete_phase(bool identify)
{
    int exit_room = -1;
    int exit_row = 0;
    int exit_col = 0;
    int i;

    // a tecla F leva a sala da saida quando ela nao e a atual
    if (find_exit_tile(&exit_room, &exit_row, &exit_col)
        && exit_room != level_current_room())
    {
        level_set_current_room(exit_room);
    }

    if (identify)
    {
        for (i = 0; i < agents_count; i++)
        {
            agents[i].layers = MAX_LAYERS;
            agents[i].identified = true;
        }

        identified_count = agents_initial();
        identified_threats_count = identification_threat_goal();
    }

    for (i = 0; i < agents_count; i++)
    {
        if (agents[i].species != SPECIES_CELL)
        {
            // acertos validos ate o agente ficar inativo: a levedura tem 3 doses (#49)
            int n;

            for (n = 0; n < 8 && agents[i].active; n++)
            {
                hit_agent(i);
            }
        }
    }

    // virus da rajada ou esporo no ar seguraria a conclusao (#86, #229)
    for (i = 0; i < MAX_ENEMY_SHOTS; i++)
    {
        enemy_shots[i].active = false;
    }

    // a ficha do chefe nos Resultados e da luta vencida: a tecla F a vence
    // junto com o orgao (02/12)
    boss_debug_defeat();

    level_contain_room(level_current_room());

    if (exit_room != -1)
    {
        player.x = level_room_origin_x(exit_room)
            + (float)exit_col * (float)TILE + (float)TILE / 2.0f;
        player.y = level_room_origin_y(exit_room)
            + (float)exit_row * (float)TILE + (float)TILE / 2.0f;
        push_out_of_solids(&player.x, &player.y, (float)PLAYER_RADIUS);
    }
}

// sala de chefe de QA (Task 7): quando o orgao ainda nao tem a sala de chefe
// da Task 10, o B monta uma arena de uma sala com B, v e X
static const char* qa_boss_room_text =
    "sala: qa_chefe\n"
    "grade: 0 0\n"
    "tipo: chefe\n"
    "alvo: 90\n"
    "---\n"
    "########################################\n"
    "#......................................#\n"
    "#......................................#\n"
    "#........v.............................#\n"
    "#......................................#\n"
    "#......................................#\n"
    "#.............B........................#\n"
    "#......................................#\n"
    "#...................V..................#\n"
    "#...................V..................#\n"
    "#...................V..................#\n"
    "#...................V..................#\n"
    "#.......@P.............................#\n"
    "#......................................#\n"
    "#......................................#\n"
    "#......................................#\n"
    "#......................................#\n"
    "#......................................#\n"
    "#......................................#\n"
    "##################XXXX##################\n";

// QA B: o nanobo entra pela porta da sala do chefe, nunca em cima do corpo
// dele (QA de 01/12). sem porta, o @ da sala responde
static void place_player_at_room_door(int room, float from_x, float from_y)
{
    const RoomDef* def = level_room(room);
    float ox;
    float oy;
    float best = 1.0e30f;
    float bx = 0.0f;
    float by = 0.0f;
    bool found = false;
    int row;
    int col;

    if (def == NULL)
    {
        return;
    }

    ox = level_room_origin_x(room);
    oy = level_room_origin_y(room);

    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            float cx;
            float cy;
            float in_x = 0.0f;
            float in_y = 0.0f;
            float d;

            if (def->grid[row][col] != 'D')
            {
                continue;
            }

            cx = ox + (float)col * (float)TILE + (float)TILE / 2.0f;
            cy = oy + (float)row * (float)TILE + (float)TILE / 2.0f;

            if (row == 0)
            {
                in_y = 1.0f;
            }
            else if (row == ROOM_ROWS - 1)
            {
                in_y = -1.0f;
            }

            if (col == 0)
            {
                in_x = 1.0f;
            }
            else if (col == ROOM_COLS - 1)
            {
                in_x = -1.0f;
            }

            d = (cx - from_x) * (cx - from_x) + (cy - from_y) * (cy - from_y);

            if (found && d >= best)
            {
                continue;
            }

            found = true;
            best = d;

            // a sala do chefe empurra a entrada para dentro: o portao do chefe
            // fica longe da porta e da faixa de cima (QA de 01/12)
            if (def->type == ROOM_BOSS)
            {
                bx = cx + in_x * BOSS_ENTRY_DEPTH;
                by = cy + in_y * BOSS_ENTRY_DEPTH;
            }
            else
            {
                bx = cx + in_x * ((float)TILE + (float)PLAYER_RADIUS + 2.0f);
                by = cy + in_y * ((float)TILE + (float)PLAYER_RADIUS + 2.0f);
            }
        }
    }

    if (!found)
    {
        return;
    }

    // entrada lateral: o eixo da porta muda, o outro sobe para fora da faixa
    if (def->type == ROOM_BOSS)
    {
        float top = oy + BOSS_ENTRY_TOP;

        if (by < top)
        {
            by = top;
        }
    }

    player.x = bx;
    player.y = by;
    player.vx = 0.0f;
    player.vy = 0.0f;
    push_out_of_solids(&player.x, &player.y, (float)PLAYER_RADIUS);
}

// tecla de QA B: pula para a sala do chefe do orgao atual; sem sala de chefe
// (Task 10 ainda pendente), instala a arena de uma sala acima
void debug_jump_to_boss(void)
{
    int r;
    const char* texts[1];
    float from_x = player.x;
    float from_y = player.y;

    for (r = 0; r < level_room_count(); r++)
    {
        const RoomDef* def = level_room(r);

        if (def != NULL && def->type == ROOM_BOSS)
        {
            level_set_current_room(r);
            place_player_at_room_door(r, from_x, from_y);
            boss_entry_grace();
            return;
        }
    }

    texts[0] = qa_boss_room_text;

    if (level_load_rooms_from_text(texts, 1))
    {
        // o orgao legado concluiria sozinho no primeiro quadro; com a sala de
        // QA, a fase espera o chefe como um orgao de verdade
        legacy_placeholder = false;
        level_set_current_room(0);
        place_player_at_room_door(0, from_x, from_y);
        boss_entry_grace();
    }
}

void debug_add_layer(void)
{
    int i;

    for (i = 0; i < agents_count; i++)
    {
        if (agents[i].active && agents[i].layers < MAX_LAYERS)
        {
            agents[i].layers = agents[i].layers + 1;

            if (agents[i].layers == MAX_LAYERS && !agents[i].identified)
            {
                agents[i].identified = true;

                // so os agentes iniciais contam, como no scan real (#217)
                if (i < agents_initial() && identified_count < identification_goal())
                {
                    identified_count = identified_count + 1;
                }

                if (i < agents_initial())
                {
                    count_identified_threat();
                }
            }
        }
    }
}

// tecla de QA N: contem a sala atual sem esperar o combate inteiro, para o
// testador andar sala por sala
void debug_contain_room(void)
{
    int room = level_current_room();
    int i;

    if (room < 0 || room >= level_room_count())
    {
        return;
    }

    for (i = 0; i < agents_count; i++)
    {
        int n;

        if (!agents[i].active || agents[i].species == SPECIES_CELL || agents[i].ally
            || agents[i].stage == STAGE_DORMANT
            || level_room_at(agents[i].x, agents[i].y) != room)
        {
            continue;
        }

        for (n = 0; n < 8 && agents[i].active; n++)
        {
            hit_agent(i);
        }
    }

    // virus da rajada ou esporo no ar seguraria a trava (#86, #229)
    for (i = 0; i < MAX_ENEMY_SHOTS; i++)
    {
        if (enemy_shots[i].active
            && level_room_at(enemy_shots[i].x, enemy_shots[i].y) == room)
        {
            enemy_shots[i].active = false;
        }
    }

    level_contain_room(room);
}

void debug_short_lysogenic(void)
{
    int i;

    for (i = 0; i < agents_count; i++)
    {
        if (virus_is_lysogenic(i) && agents[i].lysogenic_timer > 1.0f)
        {
            agents[i].lysogenic_timer = 1.0f;
        }
    }
}
#endif

// falas de uma linha e conversas pedidas pelo jogo (contrato do 3.0, 29/11):
// fila curta com prioridade, teto por orgao e conversas que esperam a transicao
static BarkId bark_queue[BARK_QUEUE_SIZE];
static int bark_queued = 0;
static int bark_repeats[BARK_COUNT];

static char conversation_queue[CONVERSATION_QUEUE_SIZE][CONVERSATION_ID_SIZE];
static int conversation_queued = 0;
static char conversation_out[CONVERSATION_ID_SIZE];

// conversa so sai em sala nao travada; a transicao nao libera o combate
bool conversation_ready(bool combat_active, bool in_transition)
{
    (void)in_transition;

    return !combat_active;
}

void bark_emit(BarkId id)
{
    int i;
    int pos;

    if (id <= BARK_NONE || id >= BARK_COUNT)
    {
        return;
    }

    // no maximo 2 falas do mesmo id por orgao
    if (bark_repeats[id] >= BARK_REPEAT_CAP)
    {
        return;
    }

    if (bark_queued >= BARK_QUEUE_SIZE)
    {
        // fila cheia: sai a fala menos importante; a nova so entra se ganhar dela
        int worst = 0;

        for (i = 1; i < bark_queued; i++)
        {
            if (bark_queue[i] > bark_queue[worst])
            {
                worst = i;
            }
        }

        if (bark_queue[worst] <= id)
        {
            return;
        }

        bark_repeats[bark_queue[worst]] = bark_repeats[bark_queue[worst]] - 1;

        for (i = worst; i + 1 < bark_queued; i++)
        {
            bark_queue[i] = bark_queue[i + 1];
        }

        bark_queued = bark_queued - 1;
    }

    // ordenada por id: o menor (mais importante) sai primeiro
    pos = bark_queued;

    while (pos > 0 && bark_queue[pos - 1] > id)
    {
        bark_queue[pos] = bark_queue[pos - 1];
        pos = pos - 1;
    }

    bark_queue[pos] = id;
    bark_queued = bark_queued + 1;
    bark_repeats[id] = bark_repeats[id] + 1;
}

BarkId bark_take(void)
{
    BarkId id;
    int i;

    if (bark_queued <= 0)
    {
        return BARK_NONE;
    }

    id = bark_queue[0];

    for (i = 1; i < bark_queued; i++)
    {
        bark_queue[i - 1] = bark_queue[i];
    }

    bark_queued = bark_queued - 1;

    // o "bip" da fala sai pelo evento de som unico do gameplay
    emit_sfx(SFX_EVENT_BARK);

    return id;
}

void bark_reset_organ(void)
{
    int i;

    bark_queued = 0;

    for (i = 0; i < BARK_COUNT; i++)
    {
        bark_repeats[i] = 0;
    }
}

void conversation_request(const char* id)
{
    int i;

    if (id == NULL || id[0] == '\0')
    {
        return;
    }

    // o mesmo pedido nao entra duas vezes na fila
    for (i = 0; i < conversation_queued; i++)
    {
        if (strcmp(conversation_queue[i], id) == 0)
        {
            return;
        }
    }

    if (conversation_queued >= CONVERSATION_QUEUE_SIZE)
    {
        // fila cheia: sai a mais antiga, a nova ainda entra (F2c)
#ifdef _DEBUG
        printf("conversation queue full: dropping %s\n", conversation_queue[0]);
#endif

        for (i = 1; i < conversation_queued; i++)
        {
            memmove(conversation_queue[i - 1], conversation_queue[i], CONVERSATION_ID_SIZE);
        }

        conversation_queued = conversation_queued - 1;
    }

    snprintf(conversation_queue[conversation_queued], CONVERSATION_ID_SIZE, "%s", id);
    conversation_queued = conversation_queued + 1;
}

const char* conversation_take(void)
{
    int i;

    if (conversation_queued <= 0)
    {
        return NULL;
    }

    // em combate a conversa espera a transicao de sala (spec §9.2); a fase
    // concluida ja nao e combate, mesmo com a sala travada no ultimo quadro
    if (!conversation_ready(level_room_locked(level_current_room()) && !phase_completed(),
        level_transition_active()))
    {
        return NULL;
    }

    snprintf(conversation_out, sizeof(conversation_out), "%s", conversation_queue[0]);

    for (i = 1; i < conversation_queued; i++)
    {
        memmove(conversation_queue[i - 1], conversation_queue[i], CONVERSATION_ID_SIZE);
    }

    conversation_queued = conversation_queued - 1;

    return conversation_out;
}

// run nova: nenhum aviso pendente e nenhum estado de fala ligado
static void reset_announcements(void)
{
    conversation_queued = 0;
    entrance_pending = false;
    low_vitals_warned = false;
    room_lock_warned = false;
    bark_reset_organ();
}

// cargas da Reserva postas direto: o items.c enche o orgao e soma no coletavel
void reserve_set(int charges)
{
    reserve_left = charges < 0 ? 0 : charges;
}

// continue (task 6): recomeca o orgao atual da primeira sala, sem sobra de
// agente, tiro, chefe, coletavel ou puzzle; os pontos e os vitais ficam
void restart_organ(void)
{
    // a tentativa abandonada nao soma totais na run: volta a foto do comeco do
    // orgao e o start_phase soma o orgao uma vez so (task 6, fix round 1)
    run_progress = organ_run_snapshot;

    boss_reset();
    boss.active = false;
    boss.defeated = false;
    puzzle_reset();

    // o card que esperava o fim da luta em que o Nanobo caiu sai da fila e volta
    // a ser nao visto: na vida nova ele reaparece no mesmo evento, em contexto
    // (decisao do dono, 02/12); o interludio e os cards ja lidos ficam como estao
    for (int c = 0; c < CARD_COUNT; c++)
    {
        if (card_waiting[c] && !card_is_interlude((ConceptCard)c))
        {
            card_waiting[c] = false;
            card_shown[c] = false;
            card_note[c] = 0;
        }
    }

    start_phase(phase_index);
}

// a tela CONTINUAR (task 4) chama isto; use_continue corta os pontos pela
// metade, poe os vitais no piso de 60 e recomeca o orgao pelo restart_organ
void continue_organ(void)
{
    use_continue();
}

// dica do Pulso (raia ui1, 02/12): uma vez por partida, quando ha carga e o
// perigo aperta (3 tiros inimigos perto ou integridade abaixo de 40). Quem
// desenha consome a dica: a segunda chamada ja devolve falso
bool pulse_hint_due(void)
{
    static bool shown = false;
    static double last_time = 0.0;
    int near_shots = 0;
    int i;

    // match_time volta a zero na partida nova; o tempo andando para tras e a
    // unica marca de recomeco que o hud enxerga sem um reset proprio
    if (match_time < last_time)
    {
        shown = false;
    }

    last_time = match_time;

    if (shown || pulse_charges() <= 0)
    {
        return false;
    }

    for (i = 0; i < MAX_ENEMY_SHOTS; i++)
    {
        float dx;
        float dy;

        if (!enemy_shots[i].active)
        {
            continue;
        }

        dx = enemy_shots[i].x - player.x;
        dy = enemy_shots[i].y - player.y;

        if (dx * dx + dy * dy <= 160.0f * 160.0f)
        {
            near_shots = near_shots + 1;
        }
    }

    if (near_shots < 3 && player.health >= 40.0f)
    {
        return false;
    }

    shown = true;

    return true;
}

// ---------------------------------------------------------------------------
// roda de armas (02/12): fatia pela direcao do mouse, lista das armas do orgao,
// linha do mecanismo que some com o uso e memoria da arma anterior. Puro: sem
// Allegro, sem desenho e sem estado de tela.
// ---------------------------------------------------------------------------

// fatia da tecla 1 a 4 na direcao do vetor (0,0 no centro da roda); 0 quando o
// vetor ainda esta dentro da zona morta, para o toque no centro nao escolher
int wheel_slot_for_vector(float dx, float dy, float deadzone_px)
{
    if (dx * dx + dy * dy < deadzone_px * deadzone_px)
    {
        return WHEEL_NONE;
    }

    // o eixo maior decide; a tela tem o y para baixo, entao embaixo e a tecla 3
    if (fabsf(dx) > fabsf(dy))
    {
        return dx > 0.0f ? 2 : 4;
    }

    return dy > 0.0f ? 3 : 1;
}

// monta as fatias a partir da lista do build_tools: as teclas 1 a 3 pegam as
// armas da fase e a tecla 4 a arma do orgao, quando o caso ja a carrega
int wheel_build_slots(const Laser* tools, int tool_count, bool organ_present,
    Laser out[WHEEL_SLOTS])
{
    int count = 0;
    int i;

    for (i = 0; i < WHEEL_SLOTS; i++)
    {
        out[i] = LASER_NONE;
    }

    for (i = 0; i < WHEEL_PHASE_KEYS && tools != NULL && i < tool_count; i++)
    {
        out[i] = tools[i];
    }

    if (organ_present && tools != NULL && tool_count > WHEEL_PHASE_KEYS)
    {
        out[WHEEL_PHASE_KEYS] = tools[WHEEL_PHASE_KEYS];
    }

    for (i = 0; i < WHEEL_SLOTS; i++)
    {
        if (out[i] != LASER_NONE)
        {
            count = count + 1;
        }
    }

    return count;
}

// a roda do orgao de agora: as mesmas armas que as teclas alcancam
int wheel_slots_now(Laser out[WHEEL_SLOTS])
{
    Laser list[TOOL_SLOTS];
    int n = build_tools(list);

    return wheel_build_slots(list, n, organ_item_key_available(), out);
}

// proxima fatia presente na direcao step (+1 adianta, -1 volta), circulando;
// devolve a tecla 1 a 4 ou current quando nao ha nenhuma
int wheel_next_slot(const Laser slots[WHEEL_SLOTS], int current, int step)
{
    int i;

    if (step == 0)
    {
        return current;
    }

    for (i = 1; i <= WHEEL_SLOTS; i++)
    {
        int key = (current - 1) + (step > 0 ? i : -i);
        int slot;

        key = ((key % WHEEL_SLOTS) + WHEEL_SLOTS) % WHEEL_SLOTS;
        slot = slots == NULL ? LASER_NONE : slots[key];

        if (slot != LASER_NONE)
        {
            return key + 1;
        }
    }

    return current;
}

// nome da arma, uma fonte so para a roda, o fichario e o aviso da tecla 4 (02/12)
const char* laser_name(Laser laser)
{
    switch (laser)
    {
    case LASER_GRAM_POSITIVE:
        return "Ruptura";
    case LASER_GRAM_NEGATIVE:
        return "Dissolução";
    case LASER_RESERVE:
        return "Reserva";
    case LASER_NEUTRALIZE:
        return "Neutralização";
    case LASER_LYSE:
        return "Ataque T";
    case LASER_PERFORATE:
        return "Perfuração";
    case LASER_SCALPEL:
        return "Bisturi";
    case LASER_NARROW:
        return "Espectro estreito";
    case LASER_SCHIZONTICIDE:
        return "Esquizonticida";
    case LASER_RADICAL:
        return "Cura radical";
    case LASER_TRYPANOCIDE:
        return "Tripanocida";
    case LASER_COMBINED:
        return "Tratamento combinado";
    default:
        return "";
    }
}

// nome curto para quando o longo nao cabe: so o Combinado muda
const char* laser_short_name(Laser laser)
{
    if (laser == LASER_COMBINED)
    {
        return "Combinado";
    }

    return laser_name(laser);
}

// uma linha do mecanismo por arma, ate 34 caracteres e sem alvo nenhum: nada de
// Gram+, de especie, de celula ou de "funciona em"; so como a arma age (02/12)
const char* wheel_mechanism_text(Laser laser)
{
    switch (laser)
    {
        case LASER_GRAM_POSITIVE:
            return "rompe a parede";
        case LASER_GRAM_NEGATIVE:
            return "dissolve a membrana externa";
        case LASER_RESERVE:
            return "antibiótico de última linha";
        case LASER_NEUTRALIZE:
            return "anticorpos grudam e bloqueiam";
        case LASER_LYSE:
            return "rompe a membrana por dentro";
        case LASER_PERFORATE:
            return "abre poros na membrana";
        case LASER_SCALPEL:
            return "lâmina: corte físico";
        case LASER_NARROW:
            return "poupa a microbiota";
        case LASER_SCHIZONTICIDE:
            return "bloqueia a digestão do heme";
        case LASER_RADICAL:
            return "estresse oxidativo no parasita";
        case LASER_TRYPANOCIDE:
            return "gera radicais livres";
        case LASER_COMBINED:
            return "4 doses combinadas";
        default:
            return NULL;
    }
}

// estado da linha do mecanismo, por orgao e por arma: some depois de
// WHEEL_HINT_HITS acertos com aquela arma e volta depois de WHEEL_HINT_MISSES
// erros seguidos com ela (02/12); LASER_COMBINED e a ultima arma do enum
#define WHEEL_HINT_SLOTS ((int)LASER_COMBINED + 1)

static struct
{
    int organ;
    int hits[WHEEL_HINT_SLOTS];
    int miss_streak[WHEEL_HINT_SLOTS];
} wheel_hint = { -1, { 0 }, { 0 } };

// trocar de orgao zera tudo
static void wheel_hint_sync(void)
{
    if (phase_index != wheel_hint.organ)
    {
        int k;

        wheel_hint.organ = phase_index;

        for (k = 0; k < WHEEL_HINT_SLOTS; k++)
        {
            wheel_hint.hits[k] = 0;
            wheel_hint.miss_streak[k] = 0;
        }
    }
}

void wheel_hint_record(Laser laser, bool correct)
{
    if ((int)laser < 0 || (int)laser >= WHEEL_HINT_SLOTS)
    {
        return;
    }

    wheel_hint_sync();

    if (correct)
    {
        wheel_hint.hits[laser] = wheel_hint.hits[laser] + 1;
        wheel_hint.miss_streak[laser] = 0;
        return;
    }

    wheel_hint.miss_streak[laser] = wheel_hint.miss_streak[laser] + 1;

    if (wheel_hint.miss_streak[laser] >= WHEEL_HINT_MISSES)
    {
        wheel_hint.hits[laser] = 0;
        wheel_hint.miss_streak[laser] = 0;
    }
}

bool wheel_hint_visible(Laser laser)
{
    if ((int)laser < 0 || (int)laser >= WHEEL_HINT_SLOTS)
    {
        return false;
    }

    wheel_hint_sync();
    return wheel_hint.hits[laser] < WHEEL_HINT_HITS;
}

// memoria da arma anterior: cada troca de arma avisa a roda, que guarda a que
// saiu de cena para o toque em Tab
static Laser wheel_seen = LASER_NONE;
static Laser wheel_previous = LASER_NONE;

void wheel_observe(Laser current)
{
    if (current != wheel_seen)
    {
        wheel_previous = wheel_seen;
        wheel_seen = current;
    }
}

Laser wheel_quick_swap(Laser current)
{
    Laser back = wheel_previous;

    if (back == LASER_NONE || back == current)
    {
        return current;
    }

    wheel_previous = current;
    wheel_seen = back;
    return back;
}

void wheel_memory_reset(void)
{
    wheel_seen = LASER_NONE;
    wheel_previous = LASER_NONE;
}

// tempo do mundo com a roda aberta: 30% (desacelerar), parado (pausar) ou
// inteiro com a roda fechada
float wheel_time_scale(bool open, bool pause_mode)
{
    if (!open)
    {
        return 1.0f;
    }

    return pause_mode ? 0.0f : 0.3f;
}
