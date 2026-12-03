// chefe do orgao (contrato do 3.0, 29/11): a Task 7 abre a interface e os
// quatro chefes do caso Leo; a Task 8 soma os outros tres no mesmo switch.
// sem Allegro: aqui moram as regras e os avisos, o desenho fica em
// src/render/boss_draw.c
#include "boss.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gameplay.h"
#include "items.h"
#include "level.h"
#include "score.h"

// corpo do chefe: o sprite de 96x96 tem uma area util de 40 px de raio
#define BOSS_RADIUS 40.0f
#define BOSS_HURT_FLASH 0.15f

// Vegetacao da endocardite: casca de fibrina, nucleo em biofilme, cocos e embolos
#define VEG_SHELL_HP 6.0f
#define VEG_CORE_HP 9.0f
#define VEG_COCCUS_TIME 8.0f
#define VEG_COCCUS_CAP 3
#define VEG_EMBOLUS_TIME 6.0f
#define VEG_COCCUS_WINDUP 0.6f
#define VEG_EMBOLUS_WINDUP 0.8f
#define EMBOLUS_SPEED 90.0f
#define EMBOLUS_VITALS 8.0f

// Sincicio: nucleos fracos, fusao com a celula vizinha e rajada radial
#define SYNC_NUCLEI 3
#define SYNC_NUCLEI_CAP 5
#define SYNC_FUSE_TIME 10.0f
#define SYNC_BURST_TIME 7.0f
#define SYNC_BURST_WINDUP 0.8f
#define SYNC_BURST_COUNT 6

// Aspergillus: amarras rumo ao vaso e leque de esporos
#define ASP_MOORINGS 3
#define ASP_MOORING_SEGMENTS 5
#define ASP_GROW_TIME 3.0f
#define ASP_SPORE_TIME 5.0f
#define ASP_SPORE_WINDUP 0.7f
#define ASP_SPORE_COUNT 5
#define ASP_VESSEL_WINDUP 0.8f
#define ASP_CORE_HP 6.0f
#define ASP_VESSEL_VITALS 15.0f

// Sincicio: so funde uma celula vizinha, a ate 160 px do corpo
#define SYNC_FUSE_RANGE 160.0f

// Pseudomembrana do C. difficile: manchas de toxina e esporos dormentes
#define PSEUDO_CORE_HP 6.0f
#define PSEUDO_TOXIN_TIME 6.0f
#define PSEUDO_TOXIN_WINDUP 0.6f
#define PSEUDO_TOXIN_RADIUS 36.0f
#define PSEUDO_TOXIN_LIFE 8.0f
#define PSEUDO_SPORES 3

// Esquizonte da malaria: ondas de merozoitos a cada 8 s e a recaida dos
// hipnozoitos esquecidos no figado (Task 8)
#define SCHIZ_CORE_HP 4.0f
#define SCHIZ_RELAPSE_HP 4.0f
#define SCHIZ_CYCLE 8.0f
#define SCHIZ_WARNING 2.0f
#define SCHIZ_WAVE_CELLS 2
#define SCHIZ_HIDDEN_TIME 8.0f
#define MEROZOITE_SPEED 25.0f

// Ninho de amastigotas: bate no ritmo do coracao e solta 3 tripomastigotas
// quando perde um terco do hp; depois de 90 s o Tripanocida vale metade
#define NEST_HP 6.0f
#define NEST_BEAT_WINDUP 0.6f
#define NEST_RELEASE_COUNT 3
#define NEST_CHRONIC_TIME 90.0f
#define TRYPOMASTIGOTE_SPEED 90.0f

// Granuloma da tuberculose: muralha de macrofagos, centro caseoso e a serie
// do Tratamento combinado (4 doses com pelo menos 1,5 s entre elas)
#define GRAN_MACROPHAGES 6
#define GRAN_CARRIERS 2
#define GRAN_RING_RADIUS 104.0f
#define GRAN_MACROPHAGE_RADIUS 15.0f
#define GRAN_WALL_TURN_STEP 10.0f
#define GRAN_WALL_TURNS 6
#define GRAN_OPEN_WINDUP 2.0f
#define GRAN_CORE_HP 4.0f
#define GRAN_BACILLI 4
#define GRAN_DOSE_GAP 1.5f
#define GRAN_STOP_TIME 6.0f

// Merossomo do figado (spec de conteudo de 01/12, §2): brota a cada 7 s e so
// abre a membrana por 3 s depois do brotamento
#define MERO_HP 10.0f
#define MERO_BUD_TIME 7.0f
#define MERO_BUD_WINDUP 0.8f
#define MERO_BUD_COUNT 3
#define MERO_MEROZOITE_CAP 6
#define MERO_OPEN_TIME 3.0f

// Chagoma de inoculacao: 3 nodulos pedem Ataque T, o nucleo pede Tripanocida,
// 2 tripomastigotas a cada 6 s e o anel de inchaco a cada 5 s
#define CHAGOMA_HP 9.0f
#define CHAGOMA_NODULES 3
#define CHAGOMA_NODULE_VITALS 5.0f
#define CHAGOMA_RELEASE_TIME 6.0f
#define CHAGOMA_RELEASE_COUNT 2
#define CHAGOMA_RELEASE_CAP 4
#define CHAGOMA_RELEASE_WINDUP 0.8f
#define CHAGOMA_SWELL_TIME 5.0f
#define CHAGOMA_SWELL_WINDUP 0.8f
#define CHAGOMA_SWELL_RADIUS 140.0f
#define CHAGOMA_SWELL_VITALS 8.0f

// Linfonodo caseoso: capsula 5 e nucleo 8, doses do Combinado em ritmo (1,5 a
// 6 s), drenagem de bacilos a cada 8 s e o cuspe caseoso a cada 6 s
#define NODE_CAPSULE_HP 5.0f
#define NODE_CORE_HP 8.0f
#define NODE_DOSE_GAP 1.5f
#define NODE_STOP_TIME 6.0f
#define NODE_DRAIN_TIME 8.0f
#define NODE_DRAIN_COUNT 2
#define NODE_DRAIN_CAP 4
#define NODE_DRAIN_WINDUP 0.8f
#define NODE_SPIT_TIME 6.0f
#define NODE_SPIT_WINDUP 0.8f
#define NODE_SPIT_VITALS 8.0f
#define NODE_SPIT_RANGE 180.0f
#define NODE_SPIT_SPEED 120.0f

// ataque em preparo, por chefe (campo boss.attack)
enum
{
    BOSS_ATTACK_NONE = 0,
    BOSS_ATTACK_COCCUS,
    BOSS_ATTACK_EMBOLUS,
    BOSS_ATTACK_BURST,
    BOSS_ATTACK_SPORES,
    BOSS_ATTACK_TOXIN,
    BOSS_ATTACK_VESSEL,
    BOSS_ATTACK_WAVE,
    BOSS_ATTACK_BEAT,
    BOSS_ATTACK_OPEN,
    BOSS_ATTACK_BUD,
    BOSS_ATTACK_RELEASE,
    BOSS_ATTACK_SWELL,
    BOSS_ATTACK_DRAIN,
    BOSS_ATTACK_SPIT
};

// identificador das conversas de chefe (chefe_<orgao>_inicio e _fim)
#define BOSS_ID_SIZE 64

Boss boss;

// estado interno de cada chefe: o contrato so expoe o comum
static float boss_fight_time;

// agentes que o chefe soltou nesta luta: saem de cena quando ele cai
static bool boss_agents[MAX_AGENTS];
// cocos e embolos contam como ameacas no total da fase
static int boss_threat_spawned;

static int veg_coccus_slots[VEG_COCCUS_CAP];
static int veg_embolus_slot;
static float veg_coccus_timer;
static float veg_embolus_timer;
static int veg_doses;
static float veg_dose_timer;
static bool veg_resistant;

// ciclo cardiaco do chefe (02/12): so na sala do chefe com valvula
static bool veg_cycle;
static bool veg_cover_told;
static float veg_jet_timer;
static float veg_jet_dx;
static float veg_jet_dy;
static float veg_last_phase;
static int veg_embolus_beat;
static int veg_last_fire_beat;
static double veg_last_fire_time;
static bool veg_embolus_armed;

// faixa do jato da valvula doente (02/12): comeca na coluna da valvula mais
// perto do chefe e vai contra o fluxo, cobrindo as linhas da valvula
static float veg_strip_x0;
static float veg_strip_y0;
static float veg_strip_x1;
static float veg_strip_y1;
static bool veg_strip_valid;

static bool sync_alive[SYNC_NUCLEI_CAP];
static bool sync_scanned[SYNC_NUCLEI_CAP];
static float sync_fuse_timer;
static float sync_burst_timer;
static float sync_burst_angle;

static int asp_moorings;
static int asp_segment[ASP_MOORINGS];
static float asp_segment_timer[ASP_MOORINGS];
static float asp_spore_timer;
static int asp_vessel_index;
static float asp_base_x;
static float asp_base_y;
static float asp_tip_x[ASP_MOORINGS];
static float asp_tip_y[ASP_MOORINGS];

static float pseudo_toxin_timer;

// esquizonte, ninho e granuloma: estado proprio de cada um
static float schiz_wave_timer;

static float nest_beat_timer;
static int nest_released; // tercos de hp ja cobrados (0, 1, 2)
static int nest_pending;  // ondas de 3 tripomastigotas esperando a batida
static bool nest_chronic;

static int gran_macrophages[GRAN_MACROPHAGES];
static int gran_macrophage_count;
static int gran_carriers[GRAN_CARRIERS];
static int gran_carrier_count;
static int gran_doses;
static float gran_last_dose;
static bool gran_resistant;

// merossomo: merozoitos do brotamento e o relogio da membrana aberta
static int mero_slots[MERO_MEROZOITE_CAP];
static float mero_bud_timer;
static float mero_open_timer;

// chagoma: nodulos, tripomastigotas do anel e o relogio do inchaco
static bool chagoma_nodule_alive[CHAGOMA_NODULES];
static bool chagoma_nodule_scanned[CHAGOMA_NODULES];
static int chagoma_slots[CHAGOMA_RELEASE_CAP];
static float chagoma_release_timer;
static float chagoma_swell_timer;

// linfonodo caseoso: a dose anterior (ritmo), a ultima regeneracao, a drenagem
// e o cuspe; o cuspe tem alcance para o aviso de 0,8 s valer (02/12)
static float node_last_dose;
static float node_last_regen;
static float node_drain_timer;
static float node_spit_timer;
static int node_slots[NODE_DRAIN_CAP];

// orgao da fase cujo chefe e este; -1 num tipo ainda sem orgao
static int organ_of_kind(BossKind kind)
{
    int i;

    for (i = 0; i < PHASE_COUNT; i++)
    {
        if (phases[i].boss == kind)
        {
            return i;
        }
    }

    return -1;
}

static float squared_distance(float ax, float ay, float bx, float by)
{
    float dx = bx - ax;
    float dy = by - ay;

    return dx * dx + dy * dy;
}

// sorteio inteiro de -range a +range px
static float boss_offset(int range)
{
    return (float)(rand() % (2 * range + 1) - range);
}

// aviso visivel antes de cada ataque: o windup nunca desce de 0,6 s
static void boss_begin_windup(int attack, float time)
{
    boss.attack = attack;
    boss.windup = time;
    gameplay_sfx(SFX_EVENT_WARNING);
}

// consome o windup; true no quadro em que o ataque dispara
static bool boss_windup_tick(float dt)
{
    if (boss.windup <= 0.0f)
    {
        return false;
    }

    boss.windup = boss.windup - dt;

    if (boss.windup > 0.0f)
    {
        return false;
    }

    boss.windup = 0.0f;
    return true;
}

// pede a conversa do orgao com o prefixo do contrato (chefe_<orgao>_inicio/_fim)
static void boss_request_conversation(const char* when)
{
    int organ = organ_of_kind(boss.kind);
    char id[BOSS_ID_SIZE];

    if (organ == -1)
    {
        return;
    }

    // os tres pedacos separados ficam no registro de textos
    snprintf(id, sizeof(id), "%s%s%s", "chefe_", phases[organ].key, when);
    conversation_request(id);
}

// um espaco livre no array de tiros inimigos
static void spawn_enemy_shot(EnemyShotKind kind, float x, float y, float dx, float dy,
    float speed, float damage, float life)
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
            enemy_shots[i].speed = speed;
            enemy_shots[i].damage = damage;
            enemy_shots[i].life = life;
            return;
        }
    }
}

// uma vaga livre em hazards para a mancha de toxina
static void spawn_toxin_patch(float x, float y)
{
    int i;

    for (i = 0; i < MAX_HAZARDS; i++)
    {
        if (!hazards[i].active)
        {
            hazards[i].active = true;
            hazards[i].kind = HAZARD_BIOFILM;
            hazards[i].x = x;
            hazards[i].y = y;
            hazards[i].radius = PSEUDO_TOXIN_RADIUS;
            hazards[i].life = PSEUDO_TOXIN_LIFE;
            hazards[i].owner = -1;
            return;
        }
    }
}

// agente que o chefe solta: coco, embolo, esporo ou aliado; os minions dos
// casos 2 a 4 passam nome, velocidade e resistencia proprios (Task 8)
static int spawn_boss_agent_named(Species species, const char* name, float x, float y,
    int stage, bool ally, int speed, int resistance)
{
    int slot = spawn_agent_slot();
    Agent* agent;

    if (slot < 0)
    {
        return -1;
    }

    agent = &agents[slot];
    memset(agent, 0, sizeof(*agent));
    agent->name = name;
    agent->id = 200 + slot;
    agent->species = species;
    agent->shape = species == SPECIES_MICROBIOTA || species == SPECIES_PLASMODIUM
        || species == SPECIES_TRYPANOSOMA || species == SPECIES_MACROPHAGE
        ? SHAPE_NONE
        : (species == SPECIES_MYCOBACTERIUM ? SHAPE_BACILLUS : SHAPE_COCCUS);
    agent->resistance = resistance;
    agent->x = x;
    agent->y = y;
    agent->dx = 0.0f;
    agent->dy = 0.0f;
    agent->speed = speed;
    agent->active = true;
    agent->virus_state = VIRUS_FREE;
    agent->host_cell = -1;
    agent->target_cell = -1;
    agent->variant = slot % SPRITE_VARIANTS;
    agent->ai_state = AI_WANDER;
    agent->stage = stage;
    agent->ally = ally;
    agent->cell_health = CELL_HEALTH;
    // mina nao se divide: a divisao do gameplay nao e a do chefe
    agent->division_timer = 9999.0f;
    agent->dose_timer = 0.0f;
    agent->impulse_timer = 0.0f;

    // o parasita escondido fica no centro da hemacia, sem empurrao
    if (stage != STAGE_HIDDEN)
    {
        push_out_of_solids(&agent->x, &agent->y, BACTERIA_RADIUS);
    }

    // o chefe guarda a vaga para limpar tudo o que soltou quando cair
    boss_agents[slot] = true;

    // o lacaio conta no total da run, como as filhas da divisao; os aliados da
    // muralha do granuloma ficam de fora (02/12)
    if (!ally)
    {
        run_progress.threats = run_progress.threats + 1;
    }

    return slot;
}

// agente que o chefe solta: coco, embolo, esporo ou aliado; o nome e a chave
// do fichario, para a ficha abrir no scan do minion (02/12)
static int spawn_boss_agent(Species species, float x, float y, int stage, bool ally)
{
    const char* name = species == SPECIES_MICROBIOTA ? "Microbiota do intestino"
        : species == SPECIES_CDIFF_SPORE ? "Esporo de C. difficile"
        : "Staphylococcus aureus";
    int resistance = species == SPECIES_MICROBIOTA ? 1 : BACTERIA_RESISTANCE;

    return spawn_boss_agent_named(species, name, x, y, stage, ally,
        AGENT_SPEED, resistance);
}

// tira de cena tudo o que o chefe soltou: a luta acaba sem embolo voando
static void clear_boss_agents(void)
{
    int i;

    for (i = 0; i < MAX_AGENTS; i++)
    {
        if (boss_agents[i])
        {
            if (i < agents_total())
            {
                agents[i].active = false;
            }

            boss_agents[i] = false;
        }
    }
}

// especie dos minions dos chefes dos casos 2 a 4; -1 nos chefes do Leo, que
// ja sao limpos pelas vagas marcadas em boss_agents
static int boss_minion_species(BossKind kind)
{
    if (kind == BOSS_SCHIZONT)
    {
        return (int)SPECIES_PLASMODIUM;
    }

    if (kind == BOSS_AMASTIGOTE_NEST)
    {
        return (int)SPECIES_TRYPANOSOMA;
    }

    if (kind == BOSS_GRANULOMA)
    {
        return (int)SPECIES_MYCOBACTERIUM;
    }

    if (kind == BOSS_MEROSOME)
    {
        return (int)SPECIES_PLASMODIUM;
    }

    if (kind == BOSS_CHAGOMA)
    {
        return (int)SPECIES_TRYPANOSOMA;
    }

    if (kind == BOSS_CASEOUS_NODE)
    {
        return (int)SPECIES_MYCOBACTERIUM;
    }

    return -1;
}

// limpa os minions pela especie e pela sala atual: o estouro da hemacia ou do
// ninho solta merozoitos/tripomastigotas fora das vagas que o chefe marcou
static void clear_boss_minions_in_room(void)
{
    int species = boss_minion_species(boss.kind);
    int room = level_current_room();
    int i;

    if (species < 0)
    {
        return;
    }

    for (i = 0; i < agents_total(); i++)
    {
        if (!agents[i].active || (int)agents[i].species != species)
        {
            continue;
        }

        if (room < 0 || level_room_at(agents[i].x, agents[i].y) == room)
        {
            agents[i].active = false;
        }
    }
}

// centro do primeiro tile com o caractere, na sala atual
static bool room_tile_center(char tile, float* x, float* y)
{
    const RoomDef* def = level_room(level_current_room());
    int row;
    int col;

    if (def == NULL)
    {
        return false;
    }

    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            if (def->grid[row][col] == tile)
            {
                *x = level_room_origin_x(level_current_room())
                    + (float)col * (float)TILE + (float)TILE / 2.0f;
                *y = level_room_origin_y(level_current_room())
                    + (float)row * (float)TILE + (float)TILE / 2.0f;
                return true;
            }
        }
    }

    return false;
}

// o Bisturi corta a fibrina que estiver sob o tiro, como corta a hifa
static void cut_tile_at(float x, float y)
{
    int room = level_room_at(x, y);
    int row;
    int col;

    if (room == -1)
    {
        return;
    }

    col = (int)floorf((x - level_room_origin_x(room)) / (float)TILE);
    row = (int)floorf((y - level_room_origin_y(room)) / (float)TILE);
    level_cut(room, row, col);
}

// dano no chefe: sem a 1a camada lida, cai pela metade. o relatorio conta uma
// decisao por fase vencida (no abate e na troca de fase), nao por tiro
static void boss_damage(float amount)
{
    if (boss.scanned_layers <= 0)
    {
        amount = amount * 0.5f;
    }

    boss.hp = boss.hp - amount;

    if (boss.hp < 0.0f)
    {
        boss.hp = 0.0f;
    }

    boss.hurt_flash = BOSS_HURT_FLASH;
    gameplay_sfx(SFX_EVENT_HIT);
}

// chefe cai: limpa o que ele soltou, fecha a sala, abre a saida, toca o som e
// pede a conversa do fim
static void boss_defeat(void)
{
    int bonus = 30;
    int i;

    clear_boss_agents();
    clear_boss_minions_in_room();

    for (i = 0; i < VEG_COCCUS_CAP; i++)
    {
        veg_coccus_slots[i] = -1;
    }

    veg_embolus_slot = -1;

    boss.active = false;
    boss.defeated = true;
    boss.windup = 0.0f;
    boss.attack = BOSS_ATTACK_NONE;

    // uma decisao certa por chefe vencido, na unidade do relatorio
    progress.correct_decisions = progress.correct_decisions + 1;

    // bonus de chefe por tempo e vitais (spec secao 4)
    if (boss_fight_time <= 60.0f)
    {
        bonus = bonus + 20;
    }

    if (patient_vitals >= VITALS_MIN_BETWEEN)
    {
        bonus = bonus + 20;
    }

    score_add_boss_bonus(bonus);
    gameplay_sfx(SFX_EVENT_BOSS_DOWN);
    level_contain_room(level_current_room());
    boss_request_conversation("_fim");
}

// o hp zerou: a casca da vegetacao abre a 2a fase; os outros caem de vez
static void boss_after_damage(void)
{
    if (boss.hp > 0.0f)
    {
        return;
    }

    if (boss.kind == BOSS_VEGETATION && boss.phase == 0)
    {
        boss.phase = 1;
        boss.hp_max = VEG_CORE_HP;
        boss.hp = VEG_CORE_HP;
        // o nome lido na casca continua na barra; a 1a camada nao se desfaz
        boss.hurt_flash = BOSS_HURT_FLASH;
        boss.windup = 0.0f;
        boss.attack = BOSS_ATTACK_NONE;
        veg_doses = 0;
        veg_dose_timer = 0.0f;
        veg_resistant = false;
        veg_coccus_timer = 0.0f;
        veg_embolus_timer = 0.0f;
        progress.correct_decisions = progress.correct_decisions + 1;
        bark_emit(BARK_BOSS_PHASE);
        gameplay_sfx(SFX_EVENT_WARNING);
        show_feedback("a casca caiu: agora o núcleo em biofilme");
        return;
    }

    // esquizonte: cada hipnozoito deixado no figado volta como um merozoito
    if (boss.kind == BOSS_SCHIZONT && boss.phase == 0)
    {
        int left = hypnozoites_left();

        if (left > 0)
        {
            int k;

            boss.phase = 1;
            boss.hp_max = SCHIZ_RELAPSE_HP;
            boss.hp = SCHIZ_RELAPSE_HP;
            boss.hurt_flash = BOSS_HURT_FLASH;
            boss.windup = 0.0f;
            boss.attack = BOSS_ATTACK_NONE;
            schiz_wave_timer = 0.0f;

            for (k = 0; k < left; k++)
            {
                int slot = spawn_boss_agent_named(SPECIES_PLASMODIUM, "Merozoíto",
                    boss.x + boss_offset(44), boss.y + 64.0f + boss_offset(12),
                    STAGE_FREE, false, (int)MEROZOITE_SPEED, 1);

                if (slot >= 0)
                {
                    boss_threat_spawned = boss_threat_spawned + 1;
                }
            }

            progress.correct_decisions = progress.correct_decisions + 1;
            bark_emit(BARK_BOSS_PHASE);
            gameplay_sfx(SFX_EVENT_WARNING);
            show_feedback("recaída: os hipnozoítos esquecidos voltaram");
            return;
        }
    }

    // granuloma: a muralha cai e o centro caseoso abre com aviso de 2 s
    if (boss.kind == BOSS_GRANULOMA && boss.phase == 0)
    {
        int i;

        // os macrofagos saudaveis saem de cena; a muralha se abriu
        for (i = 0; i < gran_macrophage_count; i++)
        {
            int slot = gran_macrophages[i];

            if (slot >= 0 && slot < agents_total())
            {
                agents[slot].active = false;
            }
        }

        gran_macrophage_count = 0;
        boss.phase = 1;
        boss.hp_max = GRAN_CORE_HP;
        boss.hp = GRAN_CORE_HP;
        gran_doses = 0;
        gran_resistant = false;
        gran_last_dose = boss_fight_time;

        // a muralha caiu: a Reserva volta cheia, para o nucleo resistente nunca
        // ficar sem a unica arma que o vence
        reserve_set(RESERVE_CHARGES);

        boss.hurt_flash = BOSS_HURT_FLASH;
        boss_begin_windup(BOSS_ATTACK_OPEN, GRAN_OPEN_WINDUP);
        progress.correct_decisions = progress.correct_decisions + 1;
        bark_emit(BARK_BOSS_PHASE);
        show_feedback("a muralha abriu: o centro caseoso vai soltar bacilos");
        return;
    }

    // linfonodo caseoso: a capsula cai e abre o nucleo, que pede mais Combinado
    if (boss.kind == BOSS_CASEOUS_NODE && boss.phase == 0)
    {
        boss.phase = 1;
        boss.hp_max = NODE_CORE_HP;
        boss.hp = NODE_CORE_HP;
        boss.hurt_flash = BOSS_HURT_FLASH;
        boss.windup = 0.0f;
        boss.attack = BOSS_ATTACK_NONE;
        node_last_dose = boss_fight_time;
        node_last_regen = boss_fight_time;
        node_drain_timer = 0.0f;
        node_spit_timer = 0.0f;
        progress.correct_decisions = progress.correct_decisions + 1;
        bark_emit(BARK_BOSS_PHASE);
        gameplay_sfx(SFX_EVENT_WARNING);
        show_feedback("a cápsula caiu: o núcleo caseoso está exposto");
        return;
    }

    boss_defeat();
}

// ---------------------------------------------------------------
// Vegetacao da endocardite
// ---------------------------------------------------------------

static int vegetation_live_coccus(void)
{
    int i;
    int n = 0;

    for (i = 0; i < VEG_COCCUS_CAP; i++)
    {
        int slot = veg_coccus_slots[i];

        if (slot >= 0 && slot < agents_total() && agents[slot].active)
        {
            n = n + 1;
        }
    }

    return n;
}

static void vegetation_spawn_coccus(void)
{
    int i;
    int slot;

    if (vegetation_live_coccus() >= VEG_COCCUS_CAP)
    {
        return;
    }

    slot = spawn_boss_agent(SPECIES_GRAM_POSITIVE, boss.x + boss_offset(36),
        boss.y + 30.0f + boss_offset(16), STAGE_FREE, false);

    if (slot < 0)
    {
        return;
    }

    boss_threat_spawned = boss_threat_spawned + 1;

    for (i = 0; i < VEG_COCCUS_CAP; i++)
    {
        int old = veg_coccus_slots[i];

        if (old < 0 || old >= agents_total() || !agents[old].active)
        {
            veg_coccus_slots[i] = slot;
            return;
        }
    }
}

// embolo: um agente segurado que corre pela corrente ate a saida
static void vegetation_spawn_embolus(void)
{
    int slot;
    float tx;
    float ty;
    float dx;
    float dy;
    float length;
    const RoomDef* def = level_room(level_current_room());

    if (veg_embolus_slot >= 0 && veg_embolus_slot < agents_total()
        && agents[veg_embolus_slot].active)
    {
        return;
    }

    slot = spawn_boss_agent(SPECIES_GRAM_POSITIVE, boss.x, boss.y, STAGE_FREE, false);

    if (slot < 0)
    {
        return;
    }

    // o fluxo declarado manda; sem ele, o embolo vai reto para a saida
    dx = 1.0f;
    dy = 0.0f;

    if (def != NULL && (def->flow_dx != 0.0f || def->flow_dy != 0.0f))
    {
        dx = def->flow_dx;
        dy = def->flow_dy;
    }
    else if (room_tile_center('X', &tx, &ty))
    {
        dx = tx - boss.x;
        dy = ty - boss.y;
    }

    length = sqrtf(dx * dx + dy * dy);

    if (length < 0.001f)
    {
        dx = 1.0f;
        dy = 0.0f;
        length = 1.0f;
    }

    agents[slot].dx = dx / length;
    agents[slot].dy = dy / length;
    agents[slot].ai_state = AI_HOLD;
    agents[slot].name = "êmbolo";
    agents[slot].species = SPECIES_GRAM_POSITIVE;
    veg_embolus_slot = slot;
    boss_threat_spawned = boss_threat_spawned + 1;
}

static void vegetation_update_embolus(float dt)
{
    int slot = veg_embolus_slot;
    float tx;
    float ty;
    int room;

    if (slot < 0 || slot >= agents_total() || !agents[slot].active)
    {
        veg_embolus_slot = -1;
        return;
    }

    agents[slot].x = agents[slot].x + agents[slot].dx * EMBOLUS_SPEED * dt;
    agents[slot].y = agents[slot].y + agents[slot].dy * EMBOLUS_SPEED * dt;

    room = level_room_at(agents[slot].x, agents[slot].y);

    if (room_tile_center('X', &tx, &ty)
        && squared_distance(agents[slot].x, agents[slot].y, tx, ty) < 18.0f * 18.0f)
    {
        room = -1;
    }

    if (room == -1)
    {
        agents[slot].active = false;
        veg_embolus_slot = -1;
        patient_vitals = fmaxf(patient_vitals - EMBOLUS_VITALS, 0.0f);
        gameplay_sfx(SFX_EVENT_DAMAGE);
        show_feedback("um êmbolo chegou à saída: <x:-8 vitais>");
    }
}

static void vegetation_fire(void)
{
    if (boss.attack == BOSS_ATTACK_COCCUS)
    {
        vegetation_spawn_coccus();
    }
    else if (boss.attack == BOSS_ATTACK_EMBOLUS)
    {
        vegetation_spawn_embolus();

        // o embolo saiu na virada: guarda a batida e o instante da regra dos 6 s
        if (veg_cycle)
        {
            veg_last_fire_beat = veg_embolus_beat;
            veg_last_fire_time = match_time;
            veg_embolus_armed = false;
        }
    }

    boss.attack = BOSS_ATTACK_NONE;
}

// jato reverso da valvula doente: 0,3 s empurrando o nanobo contra o fluxo,
// so dentro da faixa acesa na frente da valvula (02/12)
#define VEG_JET_TIME 0.3f
#define VEG_JET_SPEED 120.0f
#define VEG_STRIP_TILES 6

static bool veg_valve_char(char c)
{
    return c == 'A' || c == 'V' || c == 'S';
}

// guarda a faixa do jato quando a sala do chefe carrega: 6 tiles do lado da
// arena (a jusante da valvula doente, dentro da sala), nas linhas dela, e
// nunca por cima de uma porta (02/12)
static void vegetation_store_strip(void)
{
    const RoomDef* def = level_room(level_current_room());
    float ox;
    float oy;
    float flow_x;
    float flow_y;
    int boss_col;
    int best_col = -1;
    int best_dist = 0;
    int top = -1;
    int bottom = -1;
    int used = 0;
    int step;
    int row;
    int col;

    veg_strip_valid = false;

    if (def == NULL)
    {
        return;
    }

    ox = level_room_origin_x(level_current_room());
    oy = level_room_origin_y(level_current_room());
    boss_col = (int)floorf((boss.x - ox) / (float)TILE);

    for (col = 0; col < ROOM_COLS; col++)
    {
        int has_valve = 0;
        int dist;

        for (row = 0; row < ROOM_ROWS; row++)
        {
            if (veg_valve_char(def->grid[row][col]))
            {
                has_valve = 1;
            }
        }

        if (!has_valve)
        {
            continue;
        }

        dist = col - boss_col;

        if (dist < 0)
        {
            dist = -dist;
        }

        if (best_col == -1 || dist < best_dist)
        {
            best_col = col;
            best_dist = dist;
        }
    }

    if (best_col == -1)
    {
        return;
    }

    for (row = 0; row < ROOM_ROWS; row++)
    {
        if (veg_valve_char(def->grid[row][best_col]))
        {
            if (top == -1 || row < top)
            {
                top = row;
            }

            if (row > bottom)
            {
                bottom = row;
            }
        }
    }

    if (top == -1)
    {
        return;
    }

    level_room_flow(level_current_room(), &flow_x, &flow_y);

    // a jusante da valvula: a faixa sai dela para o lado da arena, onde o
    // nanobo luta, no sentido do fluxo (02/12)
    if (fabsf(flow_x) >= fabsf(flow_y))
    {
        int dc = flow_x < 0.0f ? -1 : 1;

        for (step = 1; step <= VEG_STRIP_TILES; step++)
        {
            int c = best_col + dc * step;
            bool blocked = c < 0 || c >= ROOM_COLS;

            for (row = top; row <= bottom && !blocked; row++)
            {
                char tile = def->grid[row][c];

                if (tile == '#' || tile == 'D')
                {
                    blocked = true;
                }
            }

            if (blocked)
            {
                break;
            }

            used = step;
        }

        if (used == 0)
        {
            return;
        }

        if (dc < 0)
        {
            veg_strip_x0 = ox + (float)(best_col - used) * (float)TILE;
            veg_strip_x1 = ox + (float)best_col * (float)TILE;
        }
        else
        {
            veg_strip_x0 = ox + (float)(best_col + 1) * (float)TILE;
            veg_strip_x1 = ox + (float)(best_col + 1 + used) * (float)TILE;
        }

        veg_strip_y0 = oy + (float)top * (float)TILE;
        veg_strip_y1 = oy + (float)(bottom + 1) * (float)TILE;
    }
    else
    {
        int dr = flow_y > 0.0f ? 1 : -1;

        for (step = 1; step <= VEG_STRIP_TILES; step++)
        {
            int r = dr < 0 ? top - step : bottom + step;
            char tile;

            if (r < 0 || r >= ROOM_ROWS)
            {
                break;
            }

            tile = def->grid[r][best_col];

            if (tile == '#' || tile == 'D')
            {
                break;
            }

            used = step;
        }

        if (used == 0)
        {
            return;
        }

        veg_strip_x0 = ox + (float)best_col * (float)TILE;
        veg_strip_x1 = veg_strip_x0 + (float)TILE;

        if (dr < 0)
        {
            veg_strip_y0 = oy + (float)(top - used) * (float)TILE;
            veg_strip_y1 = oy + (float)top * (float)TILE;
        }
        else
        {
            veg_strip_y0 = oy + (float)(bottom + 1) * (float)TILE;
            veg_strip_y1 = oy + (float)(bottom + 1 + used) * (float)TILE;
        }
    }

    veg_strip_valid = true;
}

static void vegetation_start_jet(void)
{
    float flow_x;
    float flow_y;

    level_room_flow(level_current_room(), &flow_x, &flow_y);

    // regurgitacao: o jato vai contra o fluxo
    veg_jet_dx = -flow_x;
    veg_jet_dy = -flow_y;

    if (sqrtf(veg_jet_dx * veg_jet_dx + veg_jet_dy * veg_jet_dy) < 0.001f)
    {
        veg_jet_dx = -1.0f;
        veg_jet_dy = 0.0f;
    }

    veg_jet_timer = VEG_JET_TIME;
}

static void vegetation_update_jet(float dt)
{
    if (veg_jet_timer <= 0.0f)
    {
        return;
    }

    veg_jet_timer = veg_jet_timer - dt;

    if (veg_jet_timer < 0.0f)
    {
        veg_jet_timer = 0.0f;
    }

    // so o nanobo com o centro dentro da faixa acesa sente o jato
    if (!veg_strip_valid || player.x < veg_strip_x0 || player.x >= veg_strip_x1
        || player.y < veg_strip_y0 || player.y >= veg_strip_y1)
    {
        return;
    }

    {
        float nx = player.x + veg_jet_dx * VEG_JET_SPEED * dt;
        float ny = player.y + veg_jet_dy * VEG_JET_SPEED * dt;

        // nunca empurra o nanobo para dentro de uma porta trancada (02/12):
        // o passo que encostaria nela se cancela
        if (level_circle_hits_closed_door(nx, ny, (float)PLAYER_RADIUS))
        {
            return;
        }

        player.x = nx;
        player.y = ny;
    }
}

// a batida do embolo: o aviso comeca 0,8 s antes da virada para a sistole e
// dispara nela, no maximo a cada duas batidas e nunca antes de 6 s (02/12)
static void vegetation_cycle_embolus(void)
{
    float period = cardiac_beat_period();
    float phase;
    float until_wrap;
    int beat;

    if (period <= 0.0f || boss.windup > 0.0f || veg_embolus_armed)
    {
        return;
    }

    phase = cardiac_phase();
    until_wrap = (1.0f - phase) * period;
    beat = (int)floor(match_time / (double)period);

    if (until_wrap > VEG_EMBOLUS_WINDUP)
    {
        return;
    }

    // com menos que o aviso minimo ate a virada, a batida e pulada: o embolo
    // nunca sai sem TELEGRAPH_TIME de aviso (02/12)
    if (until_wrap < TELEGRAPH_TIME)
    {
        return;
    }

    if (veg_last_fire_beat >= 0 && beat - veg_last_fire_beat < 2)
    {
        return;
    }

    if (match_time - veg_last_fire_time < (double)(VEG_EMBOLUS_TIME - VEG_EMBOLUS_WINDUP))
    {
        return;
    }

    veg_embolus_beat = beat + 1;
    veg_embolus_armed = true;
    boss_begin_windup(BOSS_ATTACK_EMBOLUS, until_wrap);
}

static void vegetation_update(float dt)
{
    float phase;

    vegetation_update_embolus(dt);

    // regurgitacao do chefe vivo: jato na virada da sistole e sopro no meio
    // da diastole (02/12)
    phase = cardiac_phase();

    if (veg_cycle && veg_last_phase >= 0.0f)
    {
        if (veg_last_phase < CARDIAC_SYSTOLE_END && phase >= CARDIAC_SYSTOLE_END)
        {
            vegetation_start_jet();
        }
        else if (veg_last_phase < 0.5f * (CARDIAC_SYSTOLE_END + 1.0f)
            && phase >= 0.5f * (CARDIAC_SYSTOLE_END + 1.0f))
        {
            gameplay_sfx(SFX_EVENT_MURMUR);
        }
    }

    veg_last_phase = phase;
    vegetation_update_jet(dt);

    // a 2a dose abre o prazo da 3a; vencido, o nucleo fica resistente (#215).
    // o prazo corre tambem durante os avisos do chefe
    if (!veg_resistant && veg_doses == 2)
    {
        veg_dose_timer = veg_dose_timer - dt;

        if (veg_dose_timer <= 0.0f)
        {
            veg_dose_timer = 0.0f;
            veg_doses = 0;
            veg_resistant = true;
            bark_emit(BARK_RESISTANT);
            show_feedback("o núcleo ficou <x:resistente>: use a <wS:Reserva>");
        }
    }

    // os relogios dos ataques correm tambem durante os avisos: a cadencia
    // continua sendo 8 s de coco e 6 s de embolo, com o aviso dentro dela
    veg_coccus_timer = veg_coccus_timer + dt;
    veg_embolus_timer = veg_embolus_timer + dt;

    if (boss.windup > 0.0f)
    {
        if (boss_windup_tick(dt))
        {
            vegetation_fire();
        }

        return;
    }

    // a vegetacao ataca desde a casca de fibrina: coco a cada 8 s; o embolo
    // segue o ciclo quando a luta esta nele (02/12)
    if (veg_coccus_timer >= VEG_COCCUS_TIME)
    {
        veg_coccus_timer = veg_coccus_timer - VEG_COCCUS_TIME;
        boss_begin_windup(BOSS_ATTACK_COCCUS, VEG_COCCUS_WINDUP);
    }
    else if (veg_cycle)
    {
        vegetation_cycle_embolus();
    }
    else if (veg_embolus_timer >= VEG_EMBOLUS_TIME)
    {
        veg_embolus_timer = veg_embolus_timer - VEG_EMBOLUS_TIME;
        boss_begin_windup(BOSS_ATTACK_EMBOLUS, VEG_EMBOLUS_WINDUP);
    }
}

static void vegetation_hit(Laser laser, float x, float y)
{
    ShotEffect effect;

    (void)x;
    (void)y;

    // na sistole a cuspide cobre a vegetacao: o tiro nao faz nada (02/12).
    // A linha de aprendizado sai uma vez por luta
    if (veg_cycle && cardiac_systole())
    {
        if (!veg_cover_told)
        {
            veg_cover_told = true;
            bark_emit(BARK_NO_EFFECT);
            show_feedback("na sístole a cúspide cobre a vegetação: atire na diástole");
        }

        return;
    }

    if (boss.phase == 0)
    {
        // a casca de fibrina so cai com o Bisturi (EFFECT_CUT)
        if (laser_effect(laser, SPECIES_MOLD, STAGE_FREE, false) == EFFECT_CUT)
        {
            boss_damage(1.0f);
            boss_after_damage();
            return;
        }

        progress.wrong_decisions = progress.wrong_decisions + 1;
        show_feedback("a armadura de fibrina resiste: corte com o <wR:Bisturi>");
        return;
    }

    effect = laser_effect(laser, SPECIES_GRAM_POSITIVE, STAGE_FREE, veg_resistant);

    if (effect == EFFECT_DOSE)
    {
        // 3 doses por ciclo, com a regra de 2 doses e a resistencia (#215)
        veg_doses = veg_doses + 1;

        if (veg_doses >= 3)
        {
            veg_doses = 0;
            veg_dose_timer = 0.0f;
        }
        else if (veg_doses == 2)
        {
            veg_dose_timer = INCOMPLETE_TIME;
        }

        boss_damage(1.0f);
        boss_after_damage();
        return;
    }

    if (effect == EFFECT_KILL)
    {
        // a Reserva e a saida da resistente; tambem fere o nucleo
        if (veg_resistant)
        {
            veg_resistant = false;
            show_feedback("a <wS:Reserva> tirou a resistência do núcleo");
        }
        else
        {
            show_feedback("<wS:Reserva> no núcleo: guarde para a resistente");
            bark_emit(BARK_NO_EFFECT);
        }

        veg_doses = 0;
        veg_dose_timer = 0.0f;
        boss_damage(1.0f);
        boss_after_damage();
        return;
    }

    progress.wrong_decisions = progress.wrong_decisions + 1;
    show_feedback(veg_resistant
        ? "o núcleo está <x:resistente>: use a <wS:Reserva>"
        : "o núcleo em biofilme pede <wR:Ruptura>");
}

// ---------------------------------------------------------------
// Sincicio do VSR
// ---------------------------------------------------------------

static void sync_update_hp(void)
{
    int i;
    int live = 0;

    for (i = 0; i < SYNC_NUCLEI_CAP; i++)
    {
        if (sync_alive[i])
        {
            live = live + 1;
        }
    }

    boss.hp = (float)live;
}

static void sync_prepare_nucleus(int index)
{
    sync_alive[index] = true;
    sync_scanned[index] = false;
}

static void sync_fuse(void)
{
    int cell = -1;
    int free_slot = -1;
    int i;
    float best = SYNC_FUSE_RANGE * SYNC_FUSE_RANGE;

    if (boss.hp_max >= (float)SYNC_NUCLEI_CAP)
    {
        return;
    }

    // so funde uma celula vizinha: a mais perto, dentro de 160 px
    for (i = 0; i < agents_total(); i++)
    {
        float distance;

        if (!agents[i].active || agents[i].species != SPECIES_CELL || cell_virus(i) != -1)
        {
            continue;
        }

        distance = squared_distance(boss.x, boss.y, agents[i].x, agents[i].y);

        if (distance > best)
        {
            continue;
        }

        best = distance;
        cell = i;
    }

    if (cell == -1)
    {
        return;
    }

    for (i = 0; i < SYNC_NUCLEI_CAP; i++)
    {
        if (!sync_alive[i])
        {
            free_slot = i;
            break;
        }
    }

    if (free_slot == -1)
    {
        return;
    }

    // a perda da celula ja tem feedback proprio; nao sobrescreve
    lose_patient_cell(cell);
    sync_prepare_nucleus(free_slot);
    boss.hp_max = boss.hp_max + 1.0f;
    sync_update_hp();
    gameplay_sfx(SFX_EVENT_WARNING);
}

static void sync_burst(void)
{
    int i;

    for (i = 0; i < SYNC_BURST_COUNT; i++)
    {
        float angle = sync_burst_angle + (float)i * 2.0f * 3.14159265f / (float)SYNC_BURST_COUNT;

        spawn_enemy_shot(SHOT_VIRION, boss.x, boss.y, cosf(angle), sinf(angle),
            BURST_SPEED, VIRION_DAMAGE, BURST_FLIGHT);
    }

    sync_burst_angle = sync_burst_angle + 0.4f;
}

static void sync_fire(void)
{
    if (boss.attack == BOSS_ATTACK_BURST)
    {
        sync_burst();
    }

    boss.attack = BOSS_ATTACK_NONE;
}

static void sync_update(float dt)
{
    // a cadencia da rajada corre durante o aviso: 7 s entre rajadas
    sync_burst_timer = sync_burst_timer + dt;

    if (boss.windup > 0.0f)
    {
        if (boss_windup_tick(dt))
        {
            sync_fire();
        }

        return;
    }

    sync_fuse_timer = sync_fuse_timer + dt;

    if (sync_fuse_timer >= SYNC_FUSE_TIME)
    {
        sync_fuse_timer = 0.0f;
        sync_fuse();
    }

    if (sync_burst_timer >= SYNC_BURST_TIME)
    {
        sync_burst_timer = sync_burst_timer - SYNC_BURST_TIME;
        boss_begin_windup(BOSS_ATTACK_BURST, SYNC_BURST_WINDUP);
    }
}

static void sync_hit(Laser laser, float x, float y)
{
    int i;

    (void)x;
    (void)y;

    // o nucleo e a celula fundida: so o Ataque T (EFFECT_KILL na celula) age
    if (laser_effect(laser, SPECIES_CELL, STAGE_FREE, false) != EFFECT_KILL)
    {
        progress.wrong_decisions = progress.wrong_decisions + 1;
        show_feedback("os núcleos pedem o <wT:Ataque T>");
        return;
    }

    for (i = 0; i < SYNC_NUCLEI_CAP; i++)
    {
        if (sync_alive[i] && sync_scanned[i])
        {
            sync_alive[i] = false;
            sync_scanned[i] = false;
            boss.hurt_flash = BOSS_HURT_FLASH;
            gameplay_sfx(SFX_EVENT_HIT);
            sync_update_hp();

            if (boss.hp <= 0.0f)
            {
                boss_defeat();
            }

            return;
        }
    }

    show_feedback("leia o núcleo antes do <wT:Ataque T>");
}

// ---------------------------------------------------------------
// Colonia invasiva de Aspergillus
// ---------------------------------------------------------------

// as tres hifas vao da base do chefe ate o vaso, em tres linhas paralelas; a
// ponta de cada uma e o alvo do desenho em boss_draw.c
static void asp_prepare_geometry(void)
{
    static const float offsets[ASP_MOORINGS] = { -24.0f, 0.0f, 24.0f };
    float vx = boss.x;
    float vy = boss.y + 120.0f;
    float dx;
    float dy;
    float length;
    float px;
    float py;
    int i;

    room_tile_center('v', &vx, &vy);

    asp_base_x = boss.x;
    asp_base_y = boss.y;
    dx = vx - boss.x;
    dy = vy - boss.y;
    length = sqrtf(dx * dx + dy * dy);

    if (length < 0.001f)
    {
        dx = 0.0f;
        dy = 1.0f;
        length = 1.0f;
    }

    dx = dx / length;
    dy = dy / length;
    px = -dy;
    py = dx;

    for (i = 0; i < ASP_MOORINGS; i++)
    {
        asp_tip_x[i] = vx + px * offsets[i];
        asp_tip_y[i] = vy + py * offsets[i];
    }
}

static void asp_update_moorings(float dt)
{
    int i;

    for (i = 0; i < ASP_MOORINGS; i++)
    {
        if (asp_segment[i] < 0 || asp_segment[i] >= ASP_MOORING_SEGMENTS)
        {
            continue;
        }

        asp_segment_timer[i] = asp_segment_timer[i] + dt;

        while (asp_segment_timer[i] >= ASP_GROW_TIME && asp_segment[i] < ASP_MOORING_SEGMENTS)
        {
            asp_segment_timer[i] = asp_segment_timer[i] - ASP_GROW_TIME;
            asp_segment[i] = asp_segment[i] + 1;
        }
    }
}

// a primeira amarra que chegou ao vaso espera o aviso e o golpe
static int asp_pending_mooring(void)
{
    int i;

    for (i = 0; i < ASP_MOORINGS; i++)
    {
        if (asp_segment[i] >= ASP_MOORING_SEGMENTS)
        {
            return i;
        }
    }

    return -1;
}

// a hifa tocou o vaso: custa vitais e aquela amarra recomeca do zero
static void asp_vessel_hit(void)
{
    int index = asp_vessel_index;

    asp_vessel_index = -1;

    if (index < 0 || index >= ASP_MOORINGS || asp_segment[index] < ASP_MOORING_SEGMENTS)
    {
        return;
    }

    asp_segment[index] = 0;
    asp_segment_timer[index] = 0.0f;
    patient_vitals = fmaxf(patient_vitals - ASP_VESSEL_VITALS, 0.0f);
    gameplay_sfx(SFX_EVENT_DAMAGE);
    show_feedback("a hifa alcançou o vaso: <x:-15 vitais>");
}

static void asp_spore_fan(void)
{
    float base = atan2f(player.y - boss.y, player.x - boss.x);
    int i;

    for (i = 0; i < ASP_SPORE_COUNT; i++)
    {
        float angle = base + ((float)i - 2.0f) * 0.22f;

        spawn_enemy_shot(SHOT_SPORE, boss.x, boss.y, cosf(angle), sinf(angle),
            SPORE_SPEED, SPORE_DAMAGE, SPORE_FLIGHT);
    }
}

static void asp_fire(void)
{
    if (boss.attack == BOSS_ATTACK_SPORES)
    {
        asp_spore_fan();
    }

    boss.attack = BOSS_ATTACK_NONE;
}

static void asp_update(float dt)
{
    int pending;

    // a cadencia do leque corre durante os avisos e as hifas
    asp_spore_timer = asp_spore_timer + dt;
    asp_update_moorings(dt);

    if (boss.windup > 0.0f)
    {
        if (boss_windup_tick(dt))
        {
            if (boss.attack == BOSS_ATTACK_VESSEL)
            {
                asp_vessel_hit();
            }
            else
            {
                asp_fire();
            }
        }

        return;
    }

    // hifa no vaso: aviso de 0,8 s antes dos -15; o segmento da ponta pisca
    pending = asp_pending_mooring();

    if (pending != -1)
    {
        asp_vessel_index = pending;
        boss_begin_windup(BOSS_ATTACK_VESSEL, ASP_VESSEL_WINDUP);
        return;
    }

    if (asp_spore_timer >= ASP_SPORE_TIME)
    {
        asp_spore_timer = asp_spore_timer - ASP_SPORE_TIME;
        boss_begin_windup(BOSS_ATTACK_SPORES, ASP_SPORE_WINDUP);
    }
}

// corta uma amarra viva; false quando as tres ja cairam
static bool asp_cut_mooring(void)
{
    int i;

    for (i = 0; i < ASP_MOORINGS; i++)
    {
        if (asp_segment[i] < 0)
        {
            continue;
        }

        asp_segment[i] = -1;
        asp_moorings = asp_moorings - 1;
        boss.hurt_flash = BOSS_HURT_FLASH;
        gameplay_sfx(SFX_EVENT_HIT);

        // cortar a amarra que estava no aviso cancela o golpe do vaso
        if (asp_vessel_index == i)
        {
            asp_vessel_index = -1;
            boss.windup = 0.0f;
            boss.attack = BOSS_ATTACK_NONE;
        }

        show_feedback(asp_moorings > 0
            ? "amarra cortada: ainda faltam as outras"
            : "as amarras caíram: agora a <wF:Perfuração>");
        return true;
    }

    return false;
}

static void asp_hit(Laser laser, float x, float y)
{
    ShotEffect effect = laser_effect(laser, SPECIES_MOLD, STAGE_FREE, false);

    (void)x;
    (void)y;

    // o Bisturi corta a amarra; sem amarras, nao ha o que cortar
    if (effect == EFFECT_CUT)
    {
        if (!asp_cut_mooring())
        {
            show_feedback("as amarras já caíram: use a <wF:Perfuração>");
        }

        return;
    }

    // a Perfuracao so fere o nucleo com as tres amarras cortadas; sem o
    // Bisturi no caso, ela mesma corta a amarra (o chefe nunca e impossivel)
    if (effect == EFFECT_DOSE)
    {
        if (asp_moorings > 0)
        {
            if (!case_has_item(ITEM_SCALPEL))
            {
                asp_cut_mooring();
            }
            else
            {
                show_feedback("corte as amarras do <wR:Bisturi> antes de furar o núcleo");
            }

            return;
        }

        boss_damage(1.0f);
        boss_after_damage();
        return;
    }

    progress.wrong_decisions = progress.wrong_decisions + 1;
    show_feedback("o fungo pede a <wF:Perfuração> no núcleo");
}

// ---------------------------------------------------------------
// Pseudomembrana do C. difficile
// ---------------------------------------------------------------

static void pseudo_fire(void)
{
    if (boss.attack == BOSS_ATTACK_TOXIN)
    {
        float x = player.x + boss_offset(70);
        float y = player.y + boss_offset(30);

        push_out_of_solids(&x, &y, PSEUDO_TOXIN_RADIUS * 0.5f);
        spawn_toxin_patch(x, y);
    }

    boss.attack = BOSS_ATTACK_NONE;
}

static void pseudo_update(float dt)
{
    // a cadencia da toxina corre durante o aviso: uma mancha a cada 6 s
    pseudo_toxin_timer = pseudo_toxin_timer + dt;

    if (boss.windup > 0.0f)
    {
        if (boss_windup_tick(dt))
        {
            pseudo_fire();
        }

        return;
    }

    if (pseudo_toxin_timer >= PSEUDO_TOXIN_TIME)
    {
        pseudo_toxin_timer = pseudo_toxin_timer - PSEUDO_TOXIN_TIME;
        boss_begin_windup(BOSS_ATTACK_TOXIN, PSEUDO_TOXIN_WINDUP);
    }
}

static void pseudo_hit(Laser laser, float x, float y)
{
    // o nucleo e o C. difficile: a tabela de items.c diz o remedio dele
    ShotEffect effect = laser_effect(laser, SPECIES_CDIFF, STAGE_FREE, false);

    (void)x;
    (void)y;

    if (effect == EFFECT_DOSE || effect == EFFECT_KILL)
    {
        boss_damage(1.0f);
        boss_after_damage();
        return;
    }

    progress.wrong_decisions = progress.wrong_decisions + 1;
    show_feedback("o núcleo pede <wN:Espectro estreito> ou <wR:Ruptura>");
}

// ---------------------------------------------------------------
// Esquizonte da malaria
// ---------------------------------------------------------------

// a hemacia ja abriga um merozoito escondido da onda
static bool cell_has_hidden_plasmodium(int cell)
{
    int i;

    for (i = 0; i < agents_total(); i++)
    {
        if (agents[i].active && agents[i].species == SPECIES_PLASMODIUM
            && agents[i].stage == STAGE_HIDDEN && agents[i].host_cell == cell)
        {
            return true;
        }
    }

    return false;
}

// hemacia saudavel e sem parasita, para a onda infectar; hepatocito nao entra,
// porque o esquizonte do sangue so usa a hemacia
static int healthy_cell_for_wave(void)
{
    int i;

    for (i = 0; i < agents_total(); i++)
    {
        if (agents[i].active && agents[i].species == SPECIES_CELL
            && agents[i].name != NULL && strcmp(agents[i].name, "Hemácia") == 0
            && agents[i].stage == STAGE_FREE && !cell_has_hidden_plasmodium(i))
        {
            return i;
        }
    }

    return -1;
}

// onda de merozoitos: infecta ate 2 hemacias; sem hemacia, eles derivam
static void schiz_spawn_wave(void)
{
    int k;

    for (k = 0; k < SCHIZ_WAVE_CELLS; k++)
    {
        int cell = healthy_cell_for_wave();
        int slot;

        if (cell != -1)
        {
            slot = spawn_boss_agent_named(SPECIES_PLASMODIUM, "Merozoíto",
                agents[cell].x, agents[cell].y, STAGE_HIDDEN, false, 0, 1);

            if (slot >= 0)
            {
                agents[slot].host_cell = cell;
                agents[slot].stage_timer = SCHIZ_HIDDEN_TIME;
            }
        }
        else
        {
            slot = spawn_boss_agent_named(SPECIES_PLASMODIUM, "Merozoíto",
                boss.x + boss_offset(28), boss.y + 64.0f + boss_offset(12),
                STAGE_FREE, false, (int)MEROZOITE_SPEED, 1);
        }

        if (slot >= 0)
        {
            boss_threat_spawned = boss_threat_spawned + 1;
        }
    }

    show_feedback("uma onda de merozoítos: proteja as hemácias");
}

// o termometro da febre avisa os ultimos 2 s do ciclo de 8 s
static void schiz_update(float dt)
{
    if (boss.windup > 0.0f)
    {
        if (boss_windup_tick(dt))
        {
            schiz_spawn_wave();
            boss.attack = BOSS_ATTACK_NONE;
            schiz_wave_timer = 0.0f;
        }

        return;
    }

    schiz_wave_timer = schiz_wave_timer + dt;

    if (schiz_wave_timer >= SCHIZ_CYCLE - SCHIZ_WARNING)
    {
        boss_begin_windup(BOSS_ATTACK_WAVE, SCHIZ_WARNING);
    }
}

// o esquizonte e o parasita dentro da hemacia: so o Esquizonticida doseia
static void schiz_hit(Laser laser, float x, float y)
{
    ShotEffect effect = laser_effect(laser, SPECIES_PLASMODIUM, STAGE_FREE, false);

    (void)x;
    (void)y;

    if (effect == EFFECT_DOSE || effect == EFFECT_KILL)
    {
        boss_damage(1.0f);
        boss_after_damage();
        return;
    }

    progress.wrong_decisions = progress.wrong_decisions + 1;
    show_feedback("o esquizonte pede o <wS:Esquizonticida>");
}

// ciclo de 0 a 1 para o termometro do desenho (boss_draw.c)
float boss_fever_progress(void)
{
    float t;

    if (!boss.active || boss.kind != BOSS_SCHIZONT)
    {
        return 0.0f;
    }

    if (boss.windup > 0.0f)
    {
        t = SCHIZ_CYCLE - boss.windup;
    }
    else
    {
        t = schiz_wave_timer;
    }

    t = t / SCHIZ_CYCLE;

    if (t < 0.0f)
    {
        t = 0.0f;
    }

    if (t > 1.0f)
    {
        t = 1.0f;
    }

    return t;
}

// ---------------------------------------------------------------
// Ninho de amastigotas
// ---------------------------------------------------------------

// tres tripomastigotas por batida; na fase cronica o remedio vale metade
static void nest_spawn_release(void)
{
    int k;

    for (k = 0; k < NEST_RELEASE_COUNT; k++)
    {
        float angle = (float)k * 2.0f * 3.14159265f / (float)NEST_RELEASE_COUNT + 0.5f;
        int slot = spawn_boss_agent_named(SPECIES_TRYPANOSOMA, "Tripomastigota",
            boss.x + cosf(angle) * 64.0f, boss.y + sinf(angle) * 64.0f,
            STAGE_FREE, false, (int)TRYPOMASTIGOTE_SPEED, nest_chronic ? 2 : 1);

        if (slot >= 0)
        {
            boss_threat_spawned = boss_threat_spawned + 1;
        }
    }
}

// cada terco de hp perdido pede uma onda de 3 na proxima batida
static void nest_queue_thirds(void)
{
    int thirds = 0;

    if (boss.hp <= boss.hp_max * 2.0f / 3.0f)
    {
        thirds = 1;
    }

    if (boss.hp <= boss.hp_max / 3.0f)
    {
        thirds = 2;
    }

    while (nest_released < thirds)
    {
        nest_released = nest_released + 1;
        nest_pending = nest_pending + 1;
    }
}

static void nest_update(float dt)
{
    float period;

    // a luta longa vira fase cronica: o Tripanocida passa a valer metade
    if (!nest_chronic && boss_fight_time >= NEST_CHRONIC_TIME)
    {
        int i;

        nest_chronic = true;
        boss.phase = 1;

        for (i = 0; i < agents_total(); i++)
        {
            if (agents[i].active && agents[i].species == SPECIES_TRYPANOSOMA
                && agents[i].stage == STAGE_FREE && agents[i].resistance < 2)
            {
                agents[i].resistance = 2;
            }
        }

        bark_emit(BARK_CHRONIC);
    }

    if (boss.windup > 0.0f)
    {
        if (boss_windup_tick(dt))
        {
            if (boss.attack == BOSS_ATTACK_BEAT)
            {
                nest_spawn_release();

                if (nest_pending > 0)
                {
                    nest_pending = nest_pending - 1;
                }
            }

            boss.attack = BOSS_ATTACK_NONE;
        }

        return;
    }

    // a batida segue o ritmo do coracao; com onda pendente, ela avisa 0,6 s
    period = heart_period(patient_vitals);

    if (period < 0.2f)
    {
        period = 0.2f;
    }

    nest_beat_timer = nest_beat_timer + dt;

    if (nest_beat_timer >= period)
    {
        nest_beat_timer = nest_beat_timer - period;

        if (nest_pending > 0)
        {
            boss_begin_windup(BOSS_ATTACK_BEAT, NEST_BEAT_WINDUP);
        }
    }
}

// o ninho fica dentro da celula do musculo: so o Ataque T o atinge
static void nest_hit(Laser laser, float x, float y)
{
    ShotEffect effect = laser_effect(laser, SPECIES_CELL, STAGE_FREE, false);

    (void)x;
    (void)y;

    if (effect == EFFECT_KILL)
    {
        boss_damage(1.0f);

        if (boss.active)
        {
            nest_queue_thirds();
        }

        boss_after_damage();
        return;
    }

    progress.wrong_decisions = progress.wrong_decisions + 1;
    show_feedback("o ninho pede o <wT:Ataque T>; o <wS:Tripanocida> age no sangue");
}

// ---------------------------------------------------------------
// Granuloma da tuberculose
// ---------------------------------------------------------------

// gira a muralha (simetrica a cada 60 graus) ate ela deixar a sala alcancavel:
// um macrofago na boca do corredor trancaria o nanobo fora da arena
static float gran_wall_turn(void)
{
    int turn;

    for (turn = 0; turn < GRAN_WALL_TURNS; turn++)
    {
        float turned = (float)turn * GRAN_WALL_TURN_STEP * 3.14159265f / 180.0f;
        float xs[GRAN_MACROPHAGES];
        float ys[GRAN_MACROPHAGES];
        int i;

        for (i = 0; i < GRAN_MACROPHAGES; i++)
        {
            float angle = -3.14159265f / 2.0f + turned
                + 2.0f * 3.14159265f * (float)i / (float)GRAN_MACROPHAGES;

            xs[i] = boss.x + cosf(angle) * GRAN_RING_RADIUS;
            ys[i] = boss.y + sinf(angle) * GRAN_RING_RADIUS;

            // o nascimento empurra o agente para fora de parede: a conta vale
            // para onde ele vai ficar
            push_out_of_solids(&xs[i], &ys[i], BACTERIA_RADIUS);
        }

        if (room_stays_reachable(xs, ys, GRAN_MACROPHAGES, GRAN_MACROPHAGE_RADIUS))
        {
            return turned;
        }
    }

    return 0.0f;
}

// muralha de 6 macrofagos; 2 carregam bacilo (posicoes 1 e 4)
static void gran_spawn_wall(void)
{
    float turned = gran_wall_turn();
    int i;

    gran_macrophage_count = 0;
    gran_carrier_count = 0;

    for (i = 0; i < GRAN_MACROPHAGES; i++)
    {
        float angle = -3.14159265f / 2.0f + turned
            + 2.0f * 3.14159265f * (float)i / (float)GRAN_MACROPHAGES;
        int slot = spawn_boss_agent_named(SPECIES_MACROPHAGE, "Macrófago",
            boss.x + cosf(angle) * GRAN_RING_RADIUS,
            boss.y + sinf(angle) * GRAN_RING_RADIUS,
            STAGE_FREE, true, 0, 1);

        if (slot < 0)
        {
            continue;
        }

        gran_macrophages[gran_macrophage_count] = slot;
        gran_macrophage_count = gran_macrophage_count + 1;

        if ((i == 1 || i == 4) && gran_carrier_count < GRAN_CARRIERS)
        {
            gran_carriers[gran_carrier_count] = slot;
            gran_carrier_count = gran_carrier_count + 1;
        }
    }
}

// o centro caseoso abriu: 4 bacilos escapam e o nucleo fica exposto
static void gran_open_core(void)
{
    int i;

    for (i = 0; i < GRAN_BACILLI; i++)
    {
        float angle = 2.0f * 3.14159265f * (float)i / (float)GRAN_BACILLI + 0.35f;
        int slot = spawn_boss_agent_named(SPECIES_MYCOBACTERIUM,
            "Mycobacterium tuberculosis",
            boss.x + cosf(angle) * 80.0f, boss.y + sinf(angle) * 80.0f,
            STAGE_FREE, false, (int)MYCOBACTERIUM_SPEED, MYCOBACTERIUM_DOSES);

        if (slot >= 0)
        {
            agents[slot].doses_needed = 4;
            agents[slot].doses_taken = 0;
            boss_threat_spawned = boss_threat_spawned + 1;
        }
    }

    boss.phase = 2;
    boss.hp_max = GRAN_CORE_HP;
    boss.hp = GRAN_CORE_HP;
    boss.attack = BOSS_ATTACK_NONE;
    gran_doses = 0;
    gran_resistant = false;
    gran_last_dose = boss_fight_time;
    boss.hurt_flash = BOSS_HURT_FLASH;
    bark_emit(BARK_BOSS_PHASE);
    gameplay_sfx(SFX_EVENT_WARNING);
    show_feedback("4 bacilos escaparam: o núcleo está exposto");
}

static void gran_update(float dt)
{
    if (boss.windup > 0.0f)
    {
        if (boss_windup_tick(dt))
        {
            if (boss.attack == BOSS_ATTACK_OPEN)
            {
                gran_open_core();
            }

            boss.attack = BOSS_ATTACK_NONE;
        }

        return;
    }

    // parar a serie por mais de 6 s torna o nucleo resistente (TB resistente)
    if (boss.phase == 2 && !gran_resistant
        && boss_fight_time - gran_last_dose >= GRAN_STOP_TIME)
    {
        gran_resistant = true;
        bark_emit(BARK_TB_STOPPED);
        show_feedback("o núcleo ficou <x:resistente>: só a <wS:Reserva>");
    }
}

static void gran_hit(Laser laser, float x, float y)
{
    (void)x;
    (void)y;

    // fase 0: a muralha protege; o alvo sao os macrofagos com bacilo
    if (boss.phase == 0)
    {
        show_feedback("a muralha de macrófagos protege o núcleo");
        return;
    }

    // fase 1: o centro caseoso ainda esta abrindo
    if (boss.phase == 1)
    {
        show_feedback("espere o centro caseoso abrir");
        return;
    }

    if (gran_resistant)
    {
        if (laser == LASER_RESERVE)
        {
            gran_resistant = false;
            boss.hp = 0.0f;
            boss.hurt_flash = BOSS_HURT_FLASH;
            gameplay_sfx(SFX_EVENT_HIT);
            boss_after_damage();
            show_feedback("a <wS:Reserva> eliminou o núcleo resistente");
        }
        else
        {
            show_feedback("o núcleo ficou <x:resistente>: só a <wS:Reserva>");
        }

        return;
    }

    if (laser == LASER_RESERVE)
    {
        show_feedback("guarde a <wS:Reserva> para a resistência");
        return;
    }

    if (laser_effect(laser, SPECIES_MYCOBACTERIUM, STAGE_FREE, false) != EFFECT_DOSE)
    {
        progress.wrong_decisions = progress.wrong_decisions + 1;
        show_feedback("o núcleo do granuloma pede o <wS:Tratamento combinado>");
        return;
    }

    // a serie pede 4 doses com pelo menos 1,5 s entre elas
    if (gran_doses > 0 && boss_fight_time - gran_last_dose < GRAN_DOSE_GAP)
    {
        show_feedback("espace as doses: pelo menos 1,5 s");
        return;
    }

    gran_last_dose = boss_fight_time;
    gran_doses = gran_doses + 1;
    boss_damage(1.0f);
    boss_after_damage();
}

// tiro num macrofago da muralha: o Ataque T (ou o Tratamento combinado, o item
// do caso, que tambem alcanca o bacilo) no macrofago com bacilo e a jogada
// certa e nao cobra os vitais de um aliado; o saudavel segue a regra de aliado
bool boss_agent_hit(int index, Laser laser)
{
    int i;

    if (!boss.active || boss.kind != BOSS_GRANULOMA || boss.phase != 0)
    {
        return false;
    }

    for (i = 0; i < gran_carrier_count; i++)
    {
        if (gran_carriers[i] == index)
        {
            break;
        }
    }

    if (i >= gran_carrier_count
        || (laser != LASER_LYSE && laser != LASER_COMBINED))
    {
        return false;
    }

    if (boss.scanned_layers <= 0)
    {
        show_feedback("leia a muralha antes de atirar nos macrófagos");
        return true;
    }

    if (index >= 0 && index < agents_total() && agents[index].active)
    {
        agents[index].active = false;
    }

    boss_damage(1.0f);
    boss_after_damage();
    show_feedback("um macrófago com bacilo caiu");
    return true;
}

// quais macrofagos da muralha carregam bacilo (o desenho e o scanner)
bool boss_macrophage_carrier(int index)
{
    int i;

    if (!boss.active || boss.kind != BOSS_GRANULOMA || boss.phase != 0)
    {
        return false;
    }

    for (i = 0; i < gran_carrier_count; i++)
    {
        if (gran_carriers[i] == index)
        {
            return true;
        }
    }

    return false;
}

// ---------------------------------------------------------------
// Merossomo do figado
// ---------------------------------------------------------------

// merozoito vivo nas vagas do chefe
static int merosome_live(void)
{
    int i;
    int n = 0;

    for (i = 0; i < MERO_MEROZOITE_CAP; i++)
    {
        int slot = mero_slots[i];

        if (slot >= 0 && slot < agents_total() && agents[slot].active)
        {
            n = n + 1;
        }
    }

    return n;
}

// brotamento: ate 3 merozoitos livres, com teto de 6 vivos
static void merosome_bud(void)
{
    int room = MERO_MEROZOITE_CAP - merosome_live();
    int count = room < MERO_BUD_COUNT ? room : MERO_BUD_COUNT;
    int k;

    for (k = 0; k < count; k++)
    {
        int free = -1;
        int slot;
        int i;

        for (i = 0; i < MERO_MEROZOITE_CAP; i++)
        {
            int old = mero_slots[i];

            if (old < 0 || old >= agents_total() || !agents[old].active)
            {
                free = i;
                break;
            }
        }

        if (free == -1)
        {
            return;
        }

        slot = spawn_boss_agent_named(SPECIES_PLASMODIUM, "Merozoíto",
            boss.x + boss_offset(44), boss.y + 56.0f + boss_offset(16),
            STAGE_FREE, false, (int)MEROZOITE_SPEED, 1);

        if (slot < 0)
        {
            return;
        }

        mero_slots[free] = slot;
        boss_threat_spawned = boss_threat_spawned + 1;
    }
}

static void merosome_update(float dt)
{
    // o relogio do brotamento e a janela correm tambem durante o aviso: a
    // cadencia e de 7 s, com o aviso de 0,8 s dentro dela
    mero_bud_timer = mero_bud_timer + dt;

    if (mero_open_timer > 0.0f)
    {
        mero_open_timer = mero_open_timer - dt;

        if (mero_open_timer < 0.0f)
        {
            mero_open_timer = 0.0f;
        }
    }

    if (boss.windup > 0.0f)
    {
        if (boss_windup_tick(dt))
        {
            merosome_bud();
            mero_open_timer = MERO_OPEN_TIME;
            gameplay_sfx(SFX_EVENT_WARNING);
            show_feedback("o merossomo brotou: a membrana está <x:aberta>");
        }

        return;
    }

    if (mero_bud_timer >= MERO_BUD_TIME)
    {
        mero_bud_timer = mero_bud_timer - MERO_BUD_TIME;
        boss_begin_windup(BOSS_ATTACK_BUD, MERO_BUD_WINDUP);
    }
}

// so a membrana aberta aceita tiro: Cura radical tira 1, Esquizonticida 0,5
static void merosome_hit(Laser laser, float x, float y)
{
    (void)x;
    (void)y;

    if (mero_open_timer <= 0.0f)
    {
        // fora da janela o tiro nao conta como erro de arma: e so o tempo
        show_feedback("a membrana está fechada: espere o brotamento");
        return;
    }

    if (laser == LASER_RADICAL)
    {
        boss_damage(1.0f);
        boss_after_damage();
        return;
    }

    if (laser == LASER_SCHIZONTICIDE)
    {
        boss_damage(0.5f);
        boss_after_damage();
        return;
    }

    progress.wrong_decisions = progress.wrong_decisions + 1;
    show_feedback("a membrana aberta pede a <wR:Cura radical>");
}

// ---------------------------------------------------------------
// Chagoma de inoculacao
// ---------------------------------------------------------------

static int chagoma_nodules_left(void)
{
    int i;
    int n = 0;

    for (i = 0; i < CHAGOMA_NODULES; i++)
    {
        if (chagoma_nodule_alive[i])
        {
            n = n + 1;
        }
    }

    return n;
}

// primeiro nodulo vivo ainda sem leitura, -1 com todos lidos
static int chagoma_unscanned(void)
{
    int i;

    for (i = 0; i < CHAGOMA_NODULES; i++)
    {
        if (chagoma_nodule_alive[i] && !chagoma_nodule_scanned[i])
        {
            return i;
        }
    }

    return -1;
}

// primeiro nodulo vivo ja lido, -1 sem nenhum
static int chagoma_scanned(void)
{
    int i;

    for (i = 0; i < CHAGOMA_NODULES; i++)
    {
        if (chagoma_nodule_alive[i] && chagoma_nodule_scanned[i])
        {
            return i;
        }
    }

    return -1;
}

// 2 amastigotas livres por nodulo rompido: ficam paradas, o Tripanocida as mata
static void chagoma_spawn_amastigotes(void)
{
    int k;

    for (k = 0; k < 2; k++)
    {
        float angle = (float)k * 3.14159265f + 0.3f;
        int slot = spawn_boss_agent_named(SPECIES_TRYPANOSOMA, "Amastigota",
            boss.x + cosf(angle) * 44.0f, boss.y + sinf(angle) * 44.0f,
            STAGE_FREE, false, 0, 1);

        if (slot >= 0)
        {
            agents[slot].ai_state = AI_HOLD;
            agents[slot].dx = 0.0f;
            agents[slot].dy = 0.0f;
            boss_threat_spawned = boss_threat_spawned + 1;
        }
    }
}

// Ataque T num nodulo lido: ele rompe, custa 5 vitais e expoe 2 amastigotas
static void chagoma_break_nodule(int index)
{
    chagoma_nodule_alive[index] = false;
    chagoma_nodule_scanned[index] = false;

    boss_damage(1.0f);
    patient_vitals = fmaxf(patient_vitals - CHAGOMA_NODULE_VITALS, 0.0f);
    chagoma_spawn_amastigotes();

    if (chagoma_nodules_left() == 0)
    {
        // sem nodulos, o nucleo fica exposto e pede o Tripanocida
        boss.phase = 1;
        progress.correct_decisions = progress.correct_decisions + 1;
        bark_emit(BARK_BOSS_PHASE);
        gameplay_sfx(SFX_EVENT_WARNING);
        show_feedback("os nódulos caíram: o núcleo do chagoma abriu");
    }
    else
    {
        show_feedback("nódulo rompido: <x:-5 vitais>, 2 amastigotas expostas");
    }

    boss_after_damage();
}

// tripomastigotas pela linfa: 2 a cada 6 s, teto de 4 vivos
static int chagoma_live_minions(void)
{
    int i;
    int n = 0;

    for (i = 0; i < CHAGOMA_RELEASE_CAP; i++)
    {
        int slot = chagoma_slots[i];

        if (slot >= 0 && slot < agents_total() && agents[slot].active)
        {
            n = n + 1;
        }
    }

    return n;
}

static void chagoma_release(void)
{
    int room = CHAGOMA_RELEASE_CAP - chagoma_live_minions();
    int count = room < CHAGOMA_RELEASE_COUNT ? room : CHAGOMA_RELEASE_COUNT;
    int k;

    for (k = 0; k < count; k++)
    {
        int free = -1;
        int slot;
        int i;

        for (i = 0; i < CHAGOMA_RELEASE_CAP; i++)
        {
            int old = chagoma_slots[i];

            if (old < 0 || old >= agents_total() || !agents[old].active)
            {
                free = i;
                break;
            }
        }

        if (free == -1)
        {
            return;
        }

        slot = spawn_boss_agent_named(SPECIES_TRYPANOSOMA, "Tripomastigota",
            boss.x + boss_offset(40), boss.y + 52.0f + boss_offset(16),
            STAGE_FREE, false, (int)TRYPOMASTIGOTE_SPEED, 1);

        if (slot < 0)
        {
            return;
        }

        chagoma_slots[free] = slot;
        boss_threat_spawned = boss_threat_spawned + 1;
    }
}

// anel do inchaco: -8 de integridade em quem estiver perto da borda
static void chagoma_swell(void)
{
    float dx = player.x - boss.x;
    float dy = player.y - boss.y;

    if (dx * dx + dy * dy <= CHAGOMA_SWELL_RADIUS * CHAGOMA_SWELL_RADIUS)
    {
        player.health = fmaxf(player.health - CHAGOMA_SWELL_VITALS, 0.0f);
        gameplay_sfx(SFX_EVENT_DAMAGE);
        show_feedback("o anel inflamado apertou: <x:-8 de integridade>");
    }
    else
    {
        show_feedback("o anel inflamado passou longe");
    }
}

static void chagoma_fire(void)
{
    if (boss.attack == BOSS_ATTACK_RELEASE)
    {
        chagoma_release();
    }
    else if (boss.attack == BOSS_ATTACK_SWELL)
    {
        chagoma_swell();
    }

    boss.attack = BOSS_ATTACK_NONE;
}

static void chagoma_update(float dt)
{
    chagoma_release_timer = chagoma_release_timer + dt;
    chagoma_swell_timer = chagoma_swell_timer + dt;

    if (boss.windup > 0.0f)
    {
        if (boss_windup_tick(dt))
        {
            chagoma_fire();
        }

        return;
    }

    if (chagoma_release_timer >= CHAGOMA_RELEASE_TIME)
    {
        chagoma_release_timer = chagoma_release_timer - CHAGOMA_RELEASE_TIME;
        boss_begin_windup(BOSS_ATTACK_RELEASE, CHAGOMA_RELEASE_WINDUP);
    }
    else if (chagoma_swell_timer >= CHAGOMA_SWELL_TIME)
    {
        chagoma_swell_timer = chagoma_swell_timer - CHAGOMA_SWELL_TIME;
        boss_begin_windup(BOSS_ATTACK_SWELL, CHAGOMA_SWELL_WINDUP);
    }
}

static void chagoma_hit(Laser laser, float x, float y)
{
    int index;

    (void)x;
    (void)y;

    // fase 0: os nodulos protegem o nucleo e so o Ataque T os rompe
    if (boss.phase == 0)
    {
        if (laser != LASER_LYSE)
        {
            progress.wrong_decisions = progress.wrong_decisions + 1;
            show_feedback("os nódulos pedem o <wT:Ataque T>");
            return;
        }

        index = chagoma_scanned();

        if (index < 0)
        {
            if (chagoma_unscanned() >= 0)
            {
                show_feedback("leia o nódulo antes do <wT:Ataque T>");
            }
            else
            {
                show_feedback("os nódulos já caíram: use o <wS:Tripanocida>");
            }

            return;
        }

        chagoma_break_nodule(index);
        return;
    }

    // nucleo exposto: so o Tripanocida age
    if (laser == LASER_TRYPANOCIDE)
    {
        boss_damage(1.0f);
        boss_after_damage();
        return;
    }

    progress.wrong_decisions = progress.wrong_decisions + 1;
    show_feedback("o núcleo do chagoma pede o <wS:Tripanocida>");
}

// ---------------------------------------------------------------
// Linfonodo caseoso
// ---------------------------------------------------------------

static int node_live_minions(void)
{
    int i;
    int n = 0;

    for (i = 0; i < NODE_DRAIN_CAP; i++)
    {
        int slot = node_slots[i];

        if (slot >= 0 && slot < agents_total() && agents[slot].active)
        {
            n = n + 1;
        }
    }

    return n;
}

// drena 2 bacilos pela linfa, com teto de 4 vivos
static void node_drain(void)
{
    int room = NODE_DRAIN_CAP - node_live_minions();
    int count = room < NODE_DRAIN_COUNT ? room : NODE_DRAIN_COUNT;
    int k;

    for (k = 0; k < count; k++)
    {
        int free = -1;
        int slot;
        int i;

        for (i = 0; i < NODE_DRAIN_CAP; i++)
        {
            int old = node_slots[i];

            if (old < 0 || old >= agents_total() || !agents[old].active)
            {
                free = i;
                break;
            }
        }

        if (free == -1)
        {
            return;
        }

        slot = spawn_boss_agent_named(SPECIES_MYCOBACTERIUM, "Bacilo de Koch",
            boss.x + boss_offset(40), boss.y + 56.0f + boss_offset(16),
            STAGE_FREE, false, (int)MYCOBACTERIUM_SPEED, MYCOBACTERIUM_DOSES);

        if (slot < 0)
        {
            return;
        }

        agents[slot].doses_needed = MYCOBACTERIUM_DOSES;
        agents[slot].doses_taken = 0;
        node_slots[free] = slot;
        boss_threat_spawned = boss_threat_spawned + 1;
    }
}

// cuspe caseoso: projetil de 180 px, lento o bastante para o aviso de 0,8 s
// valer; a defesa ativa tambem o destroi (02/12)
static void node_spit(void)
{
    float dx = player.x - boss.x;
    float dy = player.y - boss.y;
    float len = sqrtf(dx * dx + dy * dy);
    int i;

    if (len < 0.001f)
    {
        dx = 1.0f;
        dy = 0.0f;
        len = 1.0f;
    }

    for (i = 0; i < MAX_ENEMY_SHOTS; i++)
    {
        if (!enemy_shots[i].active)
        {
            enemy_shots[i].active = true;
            enemy_shots[i].kind = SHOT_CASEUM;
            enemy_shots[i].x = boss.x;
            enemy_shots[i].y = boss.y;
            enemy_shots[i].dx = dx / len;
            enemy_shots[i].dy = dy / len;
            enemy_shots[i].speed = NODE_SPIT_SPEED;
            enemy_shots[i].damage = NODE_SPIT_VITALS;
            enemy_shots[i].life = NODE_SPIT_RANGE / NODE_SPIT_SPEED;
            gameplay_sfx(SFX_EVENT_WARNING);
            return;
        }
    }
}

static void node_fire(void)
{
    if (boss.attack == BOSS_ATTACK_DRAIN)
    {
        node_drain();
    }
    else if (boss.attack == BOSS_ATTACK_SPIT)
    {
        node_spit();
    }

    boss.attack = BOSS_ATTACK_NONE;
}

static void node_update(float dt)
{
    // a capsula volta 1 por pausa de 6 s sem dose (adesao ao tratamento); a
    // regeneracao nao conta como dose, entao o ritmo continua do ultimo tiro
    if (boss.phase == 0 && boss.hp < boss.hp_max
        && boss_fight_time - fmaxf(node_last_dose, node_last_regen) >= NODE_STOP_TIME)
    {
        boss.hp = fminf(boss.hp + 1.0f, boss.hp_max);
        node_last_regen = boss_fight_time;
        bark_emit(BARK_TB_STOPPED);
        gameplay_sfx(SFX_EVENT_WARNING);
        show_feedback("pausa longa: a cápsula fibrosa regenerou 1");
    }

    node_drain_timer = node_drain_timer + dt;
    node_spit_timer = node_spit_timer + dt;

    if (boss.windup > 0.0f)
    {
        if (boss_windup_tick(dt))
        {
            node_fire();
        }

        return;
    }

    if (node_spit_timer >= NODE_SPIT_TIME)
    {
        node_spit_timer = node_spit_timer - NODE_SPIT_TIME;
        boss_begin_windup(BOSS_ATTACK_SPIT, NODE_SPIT_WINDUP);
    }
    else if (node_drain_timer >= NODE_DRAIN_TIME)
    {
        node_drain_timer = node_drain_timer - NODE_DRAIN_TIME;
        boss_begin_windup(BOSS_ATTACK_DRAIN, NODE_DRAIN_WINDUP);
    }
}

static void node_hit(Laser laser, float x, float y)
{
    (void)x;
    (void)y;

    if (laser != LASER_COMBINED)
    {
        progress.wrong_decisions = progress.wrong_decisions + 1;
        show_feedback(boss.phase == 0
            ? "a cápsula do linfonodo pede o <wS:Tratamento combinado>"
            : "o núcleo caseoso pede o <wS:Tratamento combinado>");
        return;
    }

    // a capsula so cai dose a dose, com pelo menos 1,5 s entre elas
    if (boss.phase == 0 && boss_fight_time - node_last_dose < NODE_DOSE_GAP)
    {
        show_feedback("espace as doses: pelo menos 1,5 s");
        return;
    }

    node_last_dose = boss_fight_time;
    boss_damage(1.0f);
    boss_after_damage();
}

// ---------------------------------------------------------------
// interface do contrato
// ---------------------------------------------------------------

void boss_debug_defeat(void)
{
    boss.active = false;
    boss.defeated = true;
    boss.windup = 0.0f;
    boss.attack = BOSS_ATTACK_NONE;
}

void boss_start(BossKind kind, float x, float y)
{
    int i;

    boss_reset();
    boss.kind = kind;
    boss.active = true;
    boss.defeated = false;
    boss.x = x;
    boss.y = y;
    boss.radius = BOSS_RADIUS;
    boss.phase = 0;
    boss.hp_max = 1.0f;
    boss.hp = 1.0f;
    boss.timer = 0.0f;
    boss.windup = 0.0f;
    boss.attack = BOSS_ATTACK_NONE;
    boss.scanned_layers = 0;
    boss.hurt_flash = 0.0f;
    boss_fight_time = 0.0f;

    switch (kind)
    {
        case BOSS_VEGETATION:
            boss.hp_max = VEG_SHELL_HP;
            boss.hp = VEG_SHELL_HP;
            // a cuspide da valvula cobre a vegetacao na sistole: so ha ciclo na
            // sala de chefe com valvula (02/12)
            {
                const RoomDef* room = level_room(level_current_room());

                veg_cycle = room != NULL && room->type == ROOM_BOSS
                    && level_room_has_valve(level_current_room());

                // a faixa do jato nasce com a sala do chefe (02/12)
                if (veg_cycle)
                {
                    vegetation_store_strip();
                }
            }
            break;

        case BOSS_SYNCYTIUM:
            boss.hp_max = (float)SYNC_NUCLEI;
            for (i = 0; i < SYNC_NUCLEI_CAP; i++)
            {
                sync_alive[i] = i < SYNC_NUCLEI;
                sync_scanned[i] = false;
            }

            sync_update_hp();
            break;

        case BOSS_ASPERGILLUS:
            boss.hp_max = ASP_CORE_HP;
            boss.hp = ASP_CORE_HP;
            asp_moorings = ASP_MOORINGS;

            // as tres hifas crescem defasadas: 0 s, 1 s e 2 s; nunca chegam
            // ao vaso no mesmo quadro
            for (i = 0; i < ASP_MOORINGS; i++)
            {
                asp_segment[i] = 0;
                asp_segment_timer[i] = (float)i * 1.0f;
            }

            asp_prepare_geometry();
            break;

        case BOSS_PSEUDOMEMBRANE:
            boss.hp_max = PSEUDO_CORE_HP;
            boss.hp = PSEUDO_CORE_HP;

            // a microbiota protege: quando o ultimo aliado cai, o gameplay
            // germina os esporos dormentes (regra do C. difficile, spec 8.1)
            spawn_boss_agent(SPECIES_MICROBIOTA, boss.x + 56.0f, boss.y + 36.0f,
                STAGE_FREE, true);

            for (i = 0; i < PSEUDO_SPORES; i++)
            {
                spawn_boss_agent(SPECIES_CDIFF_SPORE, boss.x - 48.0f + (float)i * 32.0f,
                    boss.y + 52.0f, STAGE_DORMANT, false);
            }

            break;

        case BOSS_SCHIZONT:
            boss.hp_max = SCHIZ_CORE_HP;
            boss.hp = SCHIZ_CORE_HP;
            schiz_wave_timer = 0.0f;
            break;

        case BOSS_AMASTIGOTE_NEST:
            boss.hp_max = NEST_HP;
            boss.hp = NEST_HP;
            nest_beat_timer = 0.0f;
            nest_released = 0;
            nest_pending = 0;
            nest_chronic = false;
            break;

        case BOSS_GRANULOMA:
            // fase 0: a muralha de 6 macrofagos; 2 carregam bacilo, e o hp da
            // muralha e a contagem real de portadores que nasceram
            gran_spawn_wall();
            boss.hp_max = (float)gran_carrier_count;
            boss.hp = (float)gran_carrier_count;
            break;

        case BOSS_MEROSOME:
            boss.hp_max = MERO_HP;
            boss.hp = MERO_HP;
            mero_bud_timer = 0.0f;
            mero_open_timer = 0.0f;
            break;

        case BOSS_CHAGOMA:
            // fase 0: os 3 nodulos, um hp por nodulo; o nucleo fica para depois
            boss.hp_max = CHAGOMA_HP;
            boss.hp = CHAGOMA_HP;
            chagoma_release_timer = 0.0f;
            chagoma_swell_timer = 0.0f;

            for (i = 0; i < CHAGOMA_NODULES; i++)
            {
                chagoma_nodule_alive[i] = true;
                chagoma_nodule_scanned[i] = false;
            }

            break;

        case BOSS_CASEOUS_NODE:
            boss.hp_max = NODE_CAPSULE_HP;
            boss.hp = NODE_CAPSULE_HP;
            node_last_dose = -NODE_DOSE_GAP;
            node_last_regen = -NODE_DOSE_GAP;
            node_drain_timer = 0.0f;
            node_spit_timer = 0.0f;
            break;

        default:
            break;
    }

    // a ficha do chefe abre no fichario quando a luta comeca (spec de
    // conteudo de 01/12, addendum); o nome e a chave do codex.c
    codex_note(boss_name(kind), 1);

    boss_request_conversation("_inicio");
}

void boss_update(float dt)
{
    if (!boss.active || dt <= 0.0f)
    {
        return;
    }

    boss_fight_time = boss_fight_time + dt;

    if (boss.hurt_flash > 0.0f)
    {
        boss.hurt_flash = boss.hurt_flash - dt;

        if (boss.hurt_flash < 0.0f)
        {
            boss.hurt_flash = 0.0f;
        }
    }

    boss.timer = boss.timer + dt;

    switch (boss.kind)
    {
        case BOSS_VEGETATION:
            vegetation_update(dt);
            break;

        case BOSS_SYNCYTIUM:
            sync_update(dt);
            break;

        case BOSS_ASPERGILLUS:
            asp_update(dt);
            break;

        case BOSS_PSEUDOMEMBRANE:
            pseudo_update(dt);
            break;

        case BOSS_SCHIZONT:
            schiz_update(dt);
            break;

        case BOSS_AMASTIGOTE_NEST:
            nest_update(dt);
            break;

        case BOSS_GRANULOMA:
            gran_update(dt);
            break;

        case BOSS_MEROSOME:
            merosome_update(dt);
            break;

        case BOSS_CHAGOMA:
            chagoma_update(dt);
            break;

        case BOSS_CASEOUS_NODE:
            node_update(dt);
            break;

        default:
            break;
    }
}

bool boss_hit(Laser laser, float x, float y)
{
    float reach;

    if (!boss.active)
    {
        return false;
    }

    reach = boss.radius + (float)PROJECTILE_RADIUS;

    if (squared_distance(boss.x, boss.y, x, y) > reach * reach)
    {
        return false;
    }

    // o Bisturi tambem corta o tile cortavel que estiver sob o tiro
    if (laser == LASER_SCALPEL)
    {
        cut_tile_at(x, y);
    }

    switch (boss.kind)
    {
        case BOSS_VEGETATION:
            vegetation_hit(laser, x, y);
            break;

        case BOSS_SYNCYTIUM:
            sync_hit(laser, x, y);
            break;

        case BOSS_ASPERGILLUS:
            asp_hit(laser, x, y);
            break;

        case BOSS_PSEUDOMEMBRANE:
            pseudo_hit(laser, x, y);
            break;

        case BOSS_SCHIZONT:
            schiz_hit(laser, x, y);
            break;

        case BOSS_AMASTIGOTE_NEST:
            nest_hit(laser, x, y);
            break;

        case BOSS_GRANULOMA:
            gran_hit(laser, x, y);
            break;

        case BOSS_MEROSOME:
            merosome_hit(laser, x, y);
            break;

        case BOSS_CHAGOMA:
            chagoma_hit(laser, x, y);
            break;

        case BOSS_CASEOUS_NODE:
            node_hit(laser, x, y);
            break;

        default:
            break;
    }

    return true;
}

bool boss_scan(float x, float y)
{
    float dx;
    float dy;

    if (!boss.active)
    {
        return false;
    }

    dx = x - boss.x;
    dy = y - boss.y;

    if (dx * dx + dy * dy > boss.radius * boss.radius)
    {
        return false;
    }

    // o corpo grande do chefe amplia o alcance do scanner
    dx = player.x - boss.x;
    dy = player.y - boss.y;

    if (dx * dx + dy * dy > (SCAN_RANGE + boss.radius) * (SCAN_RANGE + boss.radius))
    {
        return false;
    }

    if (boss.kind == BOSS_SYNCYTIUM)
    {
        int i;

        for (i = 0; i < SYNC_NUCLEI_CAP; i++)
        {
            if (sync_alive[i] && !sync_scanned[i])
            {
                sync_scanned[i] = true;
                boss.scanned_layers = boss.scanned_layers + 1;
                gameplay_sfx(SFX_EVENT_SCAN);
                return true;
            }
        }

        // tudo lido: o corpo nao bloqueia mais o scanner dos agentes atras
        return false;
    }

    // chagoma: cada camada le um dos tres nodulos, como os nucleos do sincicio
    if (boss.kind == BOSS_CHAGOMA && boss.phase == 0)
    {
        int nodule = chagoma_unscanned();

        if (nodule >= 0)
        {
            chagoma_nodule_scanned[nodule] = true;
            boss.scanned_layers = boss.scanned_layers + 1;
            gameplay_sfx(SFX_EVENT_SCAN);
            return true;
        }

        return false;
    }

    if (boss.scanned_layers >= MAX_LAYERS)
    {
        return false;
    }

    boss.scanned_layers = boss.scanned_layers + 1;
    gameplay_sfx(SFX_EVENT_SCAN);
    return true;
}

bool boss_active(void)
{
    return boss.active;
}

bool boss_defeated(void)
{
    return boss.defeated;
}

const char* boss_name(BossKind kind)
{
    switch (kind)
    {
        case BOSS_VEGETATION:
            return "Vegetação da endocardite";

        case BOSS_SYNCYTIUM:
            return "Sincício do VSR";

        case BOSS_ASPERGILLUS:
            return "Colônia de Aspergillus";

        case BOSS_PSEUDOMEMBRANE:
            return "Pseudomembrana do C. difficile";

        case BOSS_SCHIZONT:
            return "Esquizonte da malária";

        case BOSS_AMASTIGOTE_NEST:
            return "Ninho de amastigotas";

        case BOSS_GRANULOMA:
            return "Granuloma da tuberculose";

        case BOSS_MEROSOME:
            return "Merossomo";

        case BOSS_CHAGOMA:
            return "Chagoma de inoculação";

        case BOSS_CASEOUS_NODE:
            return "Linfonodo caseoso";

        default:
            return "";
    }
}

float boss_hp_fraction(void)
{
    if (!boss.active || boss.hp_max <= 0.0f)
    {
        return 0.0f;
    }

    return boss.hp / boss.hp_max;
}

// ameacas que o chefe soltou nesta luta (cocos e embolos): o HUD e os
// resultados somam no total da fase
int boss_threats_spawned(void)
{
    return boss_threat_spawned;
}

// ciclo cardiaco do chefe (02/12): a cuspide cobre a vegetacao na sistole e a
// valvula doente solta o jato reverso no fim dela
bool boss_cycle_covered(void)
{
    return boss.active && boss.kind == BOSS_VEGETATION && veg_cycle && cardiac_systole();
}

float boss_cycle_jet(void)
{
    return boss.active && boss.kind == BOSS_VEGETATION ? veg_jet_timer : 0.0f;
}

// aviso do embolo em curso, em segundos; 0 fora dele. os testes conferem que
// ele nunca comeca com menos de TELEGRAPH_TIME (02/12)
float boss_embolus_windup(void)
{
    if (!boss.active || boss.kind != BOSS_VEGETATION
        || boss.attack != BOSS_ATTACK_EMBOLUS || boss.windup <= 0.0f)
    {
        return 0.0f;
    }

    return boss.windup;
}

// faixa do jato para o desenho: false quando a sala nao tem a valvula doente
bool boss_cycle_strip(float* x0, float* y0, float* x1, float* y1)
{
    if (!veg_strip_valid || !veg_cycle)
    {
        return false;
    }

    *x0 = veg_strip_x0;
    *y0 = veg_strip_y0;
    *x1 = veg_strip_x1;
    *y1 = veg_strip_y1;
    return true;
}

// a faixa acende no comeco da sistole (S1) e segue acesa ate o jato acabar; o
// chefe morto apaga tudo (02/12)
bool boss_cycle_strip_lit(void)
{
    return boss.active && boss.kind == BOSS_VEGETATION && veg_cycle
        && veg_strip_valid && (cardiac_systole() || veg_jet_timer > 0.0f);
}

// desenho dos chefes do segundo orgao (02/12)
float boss_merosome_open(void)
{
    return boss.kind == BOSS_MEROSOME ? mero_open_timer : 0.0f;
}

int boss_chagoma_nodules_left(void)
{
    return boss.kind == BOSS_CHAGOMA ? chagoma_nodules_left() : 0;
}

bool boss_chagoma_swell_warn(void)
{
    return boss.kind == BOSS_CHAGOMA && boss.windup > 0.0f
        && boss.attack == BOSS_ATTACK_SWELL;
}

// leitura das amarras do Aspergillus para o desenho (boss_draw.c)
int boss_mooring_count(void)
{
    return ASP_MOORINGS;
}

int boss_mooring_segments(int index)
{
    if (index < 0 || index >= ASP_MOORINGS)
    {
        return -1;
    }

    return asp_segment[index];
}

// centro do segmento step (0 a 4) da amarra index, em coordenadas do mundo
void boss_mooring_point(int index, int step, float* x, float* y)
{
    float t;

    if (x == NULL || y == NULL)
    {
        return;
    }

    if (index < 0 || index >= ASP_MOORINGS || step < 0 || step >= ASP_MOORING_SEGMENTS)
    {
        *x = boss.x;
        *y = boss.y;
        return;
    }

    t = ((float)step + 1.0f) / (float)ASP_MOORING_SEGMENTS;
    *x = asp_base_x + (asp_tip_x[index] - asp_base_x) * t;
    *y = asp_base_y + (asp_tip_y[index] - asp_base_y) * t;
}

// amarra que esta no aviso do vaso, -1 sem aviso
int boss_mooring_warning(void)
{
    return asp_vessel_index;
}

void boss_reset(void)
{
    int i;

    memset(&boss, 0, sizeof(boss));
    boss.kind = BOSS_VEGETATION;
    boss_fight_time = 0.0f;

    memset(boss_agents, 0, sizeof(boss_agents));
    boss_threat_spawned = 0;

    for (i = 0; i < VEG_COCCUS_CAP; i++)
    {
        veg_coccus_slots[i] = -1;
    }

    veg_embolus_slot = -1;
    veg_coccus_timer = 0.0f;
    veg_embolus_timer = 0.0f;
    veg_doses = 0;
    veg_dose_timer = 0.0f;
    veg_resistant = false;
    veg_cycle = false;
    veg_cover_told = false;
    veg_jet_timer = 0.0f;
    veg_jet_dx = 0.0f;
    veg_jet_dy = 0.0f;
    veg_strip_x0 = 0.0f;
    veg_strip_y0 = 0.0f;
    veg_strip_x1 = 0.0f;
    veg_strip_y1 = 0.0f;
    veg_strip_valid = false;
    veg_last_phase = -1.0f;
    veg_embolus_beat = -1;
    veg_last_fire_beat = -1;
    veg_last_fire_time = -1000.0;
    veg_embolus_armed = false;

    for (i = 0; i < SYNC_NUCLEI_CAP; i++)
    {
        sync_alive[i] = false;
        sync_scanned[i] = false;
    }

    sync_fuse_timer = 0.0f;
    sync_burst_timer = 0.0f;
    sync_burst_angle = 0.0f;

    asp_moorings = ASP_MOORINGS;

    for (i = 0; i < ASP_MOORINGS; i++)
    {
        asp_segment[i] = 0;
        asp_segment_timer[i] = 0.0f;
        asp_tip_x[i] = 0.0f;
        asp_tip_y[i] = 0.0f;
    }

    asp_base_x = 0.0f;
    asp_base_y = 0.0f;
    asp_vessel_index = -1;
    asp_spore_timer = 0.0f;

    pseudo_toxin_timer = 0.0f;
    schiz_wave_timer = 0.0f;

    nest_beat_timer = 0.0f;
    nest_released = 0;
    nest_pending = 0;
    nest_chronic = false;

    for (i = 0; i < GRAN_MACROPHAGES; i++)
    {
        gran_macrophages[i] = -1;
    }

    gran_macrophage_count = 0;

    for (i = 0; i < GRAN_CARRIERS; i++)
    {
        gran_carriers[i] = -1;
    }

    gran_carrier_count = 0;
    gran_doses = 0;
    gran_last_dose = 0.0f;
    gran_resistant = false;

    for (i = 0; i < MERO_MEROZOITE_CAP; i++)
    {
        mero_slots[i] = -1;
    }

    mero_bud_timer = 0.0f;
    mero_open_timer = 0.0f;

    for (i = 0; i < CHAGOMA_NODULES; i++)
    {
        chagoma_nodule_alive[i] = false;
        chagoma_nodule_scanned[i] = false;
    }

    for (i = 0; i < CHAGOMA_RELEASE_CAP; i++)
    {
        chagoma_slots[i] = -1;
    }

    chagoma_release_timer = 0.0f;
    chagoma_swell_timer = 0.0f;

    for (i = 0; i < NODE_DRAIN_CAP; i++)
    {
        node_slots[i] = -1;
    }

    node_last_dose = -NODE_DOSE_GAP;
    node_last_regen = -NODE_DOSE_GAP;
    node_drain_timer = 0.0f;
    node_spit_timer = 0.0f;
}
