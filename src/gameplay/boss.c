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

// quantos agentes o chefe pode soltar por luta: cocos, embolos, aliada e esporos
#define BOSS_AGENTS MAX_AGENTS

// Pseudomembrana do C. difficile: manchas de toxina e esporos dormentes
#define PSEUDO_CORE_HP 6.0f
#define PSEUDO_TOXIN_TIME 6.0f
#define PSEUDO_TOXIN_WINDUP 0.6f
#define PSEUDO_TOXIN_RADIUS 36.0f
#define PSEUDO_TOXIN_LIFE 8.0f
#define PSEUDO_SPORES 3

// ataque em preparo, por chefe (campo boss.attack)
enum
{
    BOSS_ATTACK_NONE = 0,
    BOSS_ATTACK_COCCUS,
    BOSS_ATTACK_EMBOLUS,
    BOSS_ATTACK_BURST,
    BOSS_ATTACK_SPORES,
    BOSS_ATTACK_TOXIN,
    BOSS_ATTACK_VESSEL
};

// identificador das conversas de chefe (chefe_<orgao>_inicio e _fim)
#define BOSS_ID_SIZE 64

Boss boss;

// estado interno de cada chefe: o contrato so expoe o comum
static float boss_fight_time;

// agentes que o chefe soltou nesta luta: saem de cena quando ele cai
static int boss_agents[BOSS_AGENTS];
static int boss_agent_count;
// cocos e embolos contam como ameacas no total da fase
static int boss_threat_spawned;

static int veg_coccus_slots[VEG_COCCUS_CAP];
static int veg_embolus_slot;
static float veg_coccus_timer;
static float veg_embolus_timer;
static int veg_doses;
static float veg_dose_timer;
static bool veg_resistant;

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

// agente que o chefe solta: coco, embolo, esporo ou aliado
static int spawn_boss_agent(Species species, float x, float y, int stage, bool ally)
{
    int slot = spawn_agent_slot();
    Agent* agent;

    if (slot < 0)
    {
        return -1;
    }

    agent = &agents[slot];
    memset(agent, 0, sizeof(*agent));
    agent->name = species == SPECIES_MICROBIOTA ? "microbiota"
        : species == SPECIES_CDIFF_SPORE ? "C. difficile" : "coco";
    agent->id = 200 + slot;
    agent->species = species;
    agent->shape = species == SPECIES_MICROBIOTA ? SHAPE_NONE : SHAPE_COCCUS;
    agent->resistance = species == SPECIES_MICROBIOTA ? 1 : BACTERIA_RESISTANCE;
    agent->x = x;
    agent->y = y;
    agent->dx = 0.0f;
    agent->dy = 0.0f;
    agent->speed = AGENT_SPEED;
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
    push_out_of_solids(&agent->x, &agent->y, BACTERIA_RADIUS);

    // o chefe guarda a vaga para limpar tudo o que soltou quando cair
    if (boss_agent_count < BOSS_AGENTS)
    {
        boss_agents[boss_agent_count] = slot;
        boss_agent_count = boss_agent_count + 1;
    }

    return slot;
}

// tira de cena tudo o que o chefe soltou: a luta acaba sem embolo voando
static void clear_boss_agents(void)
{
    int i;

    for (i = 0; i < boss_agent_count; i++)
    {
        int slot = boss_agents[i];

        if (slot >= 0 && slot < agents_total())
        {
            agents[slot].active = false;
        }
    }

    boss_agent_count = 0;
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

    // a corrente da sala manda; sem ela, o embolo vai reto para a saida
    dx = 1.0f;
    dy = 0.0f;

    if (def != NULL && (def->current_vx != 0.0f || def->current_vy != 0.0f))
    {
        dx = def->current_vx;
        dy = def->current_vy;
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
    }

    boss.attack = BOSS_ATTACK_NONE;
}

static void vegetation_update(float dt)
{
    vegetation_update_embolus(dt);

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

    if (boss.phase == 0)
    {
        return;
    }

    if (veg_coccus_timer >= VEG_COCCUS_TIME)
    {
        veg_coccus_timer = veg_coccus_timer - VEG_COCCUS_TIME;
        boss_begin_windup(BOSS_ATTACK_COCCUS, VEG_COCCUS_WINDUP);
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
// interface do contrato
// ---------------------------------------------------------------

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

        default:
            // os chefes dos casos 2 a 4 entram na Task 8
            break;
    }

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

        default:
            // os chefes dos casos 2 a 4 entram na Task 8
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

    boss_agent_count = 0;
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
}
