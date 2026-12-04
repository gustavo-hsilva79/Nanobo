// itens do 3.0 (Task 6): tabela de efeito arma x especie, coletaveis, Pulso,
// item do orgao e o drop com piedade das salas contidas
#include "items.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "gameplay.h"
#include "level.h"
#include "puzzle.h"

Pickup pickups[MAX_PICKUPS];

// texto do aviso da arma do orgao, estatico para o show_feedback guardar
static char item_toast[64];

// quantas armas e especies a tabela cobre (ids estaveis do contrato)
#define EFFECT_LASERS 12
#define EFFECT_SPECIES 14

_Static_assert(LASER_COMBINED + 1 == EFFECT_LASERS, "a tabela cobre todas as armas");
_Static_assert(SPECIES_MYCOBACTERIUM + 1 == EFFECT_SPECIES, "a tabela cobre todas as especies");

// atalhos so para a tabela ficar legivel
#define E_0 EFFECT_NONE
#define E_D EFFECT_DOSE
#define E_K EFFECT_KILL
#define E_C EFFECT_CUT

// efeito de cada arma (linha) em cada especie (coluna), no estagio livre.
// colunas: Gram+, Gram-, celula, virus, levedura, bolor, esporo,
// microbiota, macrofago, C. difficile, esporo do C. diff, plasmodio,
// tripanossomo, micobacteria. regra do jogo, inspirada nos remedios (spec §6.1)
static const unsigned char effect_table[EFFECT_LASERS][EFFECT_SPECIES] =
{
    // Ruptura: parede da Gram+; mata a microbiota que acertar e o C. difficile
    { E_D, E_0, E_0, E_0, E_0, E_0, E_0, E_K, E_0, E_D, E_0, E_0, E_0, E_0 },
    // Dissolucao: membrana externa da Gram-; tambem mata a microbiota
    { E_0, E_D, E_0, E_0, E_0, E_0, E_0, E_K, E_0, E_0, E_0, E_0, E_0, E_0 },
    // Reserva: saiu do jogo (03/12); a linha fica pelos ids, nenhum orgao a oferece
    { E_K, E_K, E_0, E_0, E_0, E_0, E_0, E_K, E_0, E_K, E_0, E_0, E_0, E_K },
    // Neutralizacao: anticorpos so no virus livre
    { E_0, E_0, E_0, E_D, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0 },
    // Ataque T: a celula infectada (a regra fina e do virus_tool_hit) e o
    // macrofago que carrega bacilo (Task 11)
    { E_0, E_0, E_K, E_0, E_0, E_0, E_0, E_0, E_K, E_0, E_0, E_0, E_0, E_0 },
    // Perfuracao: antifungico, so na parede de quitina
    { E_0, E_0, E_0, E_0, E_D, E_D, E_D, E_0, E_0, E_0, E_0, E_0, E_0, E_0 },
    // Bisturi: ferramenta do robo, corta a amarra da hifa; nao e remedio
    { E_0, E_0, E_0, E_0, E_0, E_C, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0 },
    // Espectro estreito: so o patogeno Gram+, atravessa os aliados
    { E_D, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_D, E_0, E_0, E_0, E_0 },
    // Esquizonticida: o parasita no sangue (o dormente fica de fora)
    { E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_D, E_0, E_0 },
    // Cura radical: so o hipnozoito dormente (tabela do estagio, abaixo)
    { E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0 },
    // Tripanocida: o tripomastigota
    { E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_D, E_0 },
    // Tratamento combinado: o bacilo de Koch
    { E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_D },
};

// plasmodio dormente (hipnozoito no figado): so a Cura radical age
static const unsigned char dormant_plasmodium[EFFECT_LASERS] =
{
    E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_K, E_0, E_0
};

// gametocito (spec 01/12 §3): a forma sexual so cai pela Cura radical; as
// outras armas mostram o aviso de arma errada
static const unsigned char gametocyte_plasmodium[EFFECT_LASERS] =
{
    E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_0, E_K, E_0, E_0
};

ShotEffect laser_effect(Laser laser, Species species, int stage)
{
    ShotEffect effect;

    if ((int)laser < 0 || (int)laser >= EFFECT_LASERS
        || (int)species < 0 || (int)species >= EFFECT_SPECIES)
    {
        return EFFECT_NONE;
    }

    if (species == SPECIES_PLASMODIUM && stage == STAGE_GAMETOCYTE)
    {
        effect = (ShotEffect)gametocyte_plasmodium[laser];
    }
    else if (species == SPECIES_PLASMODIUM && stage == STAGE_DORMANT)
    {
        effect = (ShotEffect)dormant_plasmodium[laser];
    }
    else
    {
        effect = (ShotEffect)effect_table[laser][species];
    }

    return effect;
}

// ---------------------------------------------------------------
// estado do caso e do orgao
// ---------------------------------------------------------------

// orgao em jogo; o item dele e o que o pedestal da sala 2 entrega
static int items_organ = 0;

// itens pegos no caso, um bit por OrganItem: o Bisturi do sangue vale no pulmao
static unsigned int case_items = 0;

// o item deste orgao ja foi pego
static bool organ_item_taken = false;

// vaga do Pulso que substitui o pedestal num orgao sem item; -1 sem ele
static int pedestal_pickup = -1;
static bool pedestal_pickup_taken = false;

static int pulse_left = PULSE_CHARGES;

// salas contidas seguidas sem drop: a chance sobe 15% por sala (piedade)
static int rooms_without_drop = 0;

// a sala de recompensa do orgao ja entregou o Soro e o item (03/12)
static bool reward_given = false;

// evento da ultima coleta, para o feel.c (pulo da escala) sem tocar no Allegro
static unsigned int pickup_events = 0;
static float pickup_event_x = 0.0f;
static float pickup_event_y = 0.0f;
static PickupKind pickup_event_kind = PICKUP_REPAIR;

// inventario do 3.0 (02/12): ate 8 itens, um selecionado, e a dica do Q uma
// vez por partida (o Pulso passou a ficar no F)
typedef struct
{
    int id;
    const char* name;
    const char* description;
    int charges;
    InventoryIcon icon;
} InventorySlot;

static InventorySlot inventory[INVENTORY_SLOTS];
static int inventory_size = 0;
static int inventory_current = 0;
static bool pulse_tip_shown = false;

// interagiveis da tecla E: a estacao entra sintetizada, a lista guarda os itens
// de sala e os dispositivos registrados pelo nivel
typedef struct
{
    bool active;
    bool hold;
    bool activated;
    InteractKind kind;
    float x;
    float y;
    const char* verb;
    int data;                 // item pedido pelo dispositivo, ou id do item de sala
    const char* name;
    const char* description;
    int charges;
    InventoryIcon icon;
} Interactable;

static Interactable interactables[MAX_INTERACTABLES];
static bool interacting_hold = false;
static int interacting_target = -1;
static float interacting_time = 0.0f;
static unsigned int interact_events = 0;

// teste de G6PD do figado da malaria (02/12, Q17/Q20): o kit sai do pedestal
// com o E e o posto de exame gasta o kit; o posto fica no resultado normal e o
// kit morre com o orgao (Q16)
static bool g6pd_kit_taken = false;
static bool g6pd_exam_done = false;

// o show_feedback guarda o ponteiro: a mensagem do resultado precisa sobreviver
static char g6pd_message[96];

bool g6pd_organ(void)
{
    return phases[items_organ].item == ITEM_RADICAL;
}

bool g6pd_kit_present(void)
{
    return g6pd_organ() && !g6pd_kit_taken;
}

bool g6pd_test_done(void)
{
    return g6pd_exam_done;
}

// tecla 4 (02/12): antes do teste de G6PD o aviso sai e a arma nao troca; nos
// outros orgaos a tecla segue direto para o item do orgao, como antes
bool select_organ_tool(void)
{
    if (g6pd_organ() && !g6pd_exam_done)
    {
        show_feedback("faça o teste de G6PD antes da primaquina");
        return false;
    }

    select_tool(3);
    return true;
}

static void clear_pickups(void)
{
    int i;

    for (i = 0; i < MAX_PICKUPS; i++)
    {
        pickups[i].active = false;
    }
}

void items_reset_case(void)
{
    case_items = 0;
    organ_item_taken = false;
    pulse_left = PULSE_CHARGES;
    rooms_without_drop = 0;
    reward_given = false;
    items_organ = 0;
    pedestal_pickup = -1;
    pedestal_pickup_taken = false;
    clear_pickups();

    // o inventario e a dica do F recomecam na partida nova
    inventory_clear();
    interact_clear();
    pulse_tip_shown = false;
    g6pd_kit_taken = false;
    g6pd_exam_done = false;
}

// itens dos orgaos ja vencidos no caso: a Task 7 garante o Bisturi no pulmao
// mesmo quando o pedestal do sangue foi pulado (rota ou Debug B); a posicao na
// ordem da run diz quem veio antes
static void grant_completed_items(int organ)
{
    int position = phase_position(organ);
    int o;

    if (position <= 1)
    {
        return;
    }

    for (o = 0; o < PHASE_COUNT; o++)
    {
        int other = phase_position(o);

        if (o == organ || other <= 0 || other >= position)
        {
            continue;
        }

        if (phases[o].case_id != phases[organ].case_id || phases[o].item == ITEM_NONE)
        {
            continue;
        }

        case_items = case_items | (1u << (unsigned int)phases[o].item);
    }
}

void items_start_organ(int organ)
{
    if (organ < 0 || organ >= PHASE_COUNT)
    {
        organ = 0;
    }

    items_organ = organ;

    // orgaos ja vencidos entregam o item deles de novo; o item fica com o
    // jogador ate o fim do caso, e o continue nao o tira. um orgao sem item
    // (o caso ja o herdou) nasce sem pedestal, e a sala 2 ganha um Pulso
    grant_completed_items(organ);
    organ_item_taken = phases[organ].item == ITEM_NONE
        || case_has_item(phases[organ].item);
    pulse_left = PULSE_CHARGES;
    pedestal_pickup = -1;
    pedestal_pickup_taken = false;
    reward_given = false;
    clear_pickups();

    // Q16: o inventario vale so neste orgao; o Pulso volta com as cargas cheias
    inventory_clear();
    interact_clear();
    g6pd_kit_taken = false;
    g6pd_exam_done = false;
    inventory_add_item(INVENTORY_PULSE_ID, "Pulso",
        "destrói os tiros inimigos e afasta os invasores da sala",
        PULSE_CHARGES, INV_ICON_PULSE);
}

int spawn_pickup(PickupKind kind, float x, float y)
{
    int i;

    for (i = 0; i < MAX_PICKUPS; i++)
    {
        if (!pickups[i].active)
        {
            pickups[i].active = true;
            pickups[i].kind = kind;
            pickups[i].x = x;
            pickups[i].y = y;
            return i;
        }
    }

    return -1;
}

// fix 8 da revisao: a conversa do item (que existia sem dono) abre e o aviso
// diz a tecla 4 e o nome da arma; o posto de G6PD usa o mesmo caminho
static void announce_organ_weapon(void)
{
    char conversation_id[48];

    snprintf(conversation_id, sizeof(conversation_id), "item_%s",
        phases[items_organ].key);
    conversation_request(conversation_id);
    snprintf(item_toast, sizeof(item_toast), "[4] %s",
        laser_name(phases[items_organ].item_laser));
    show_feedback(item_toast);
}

// o que cada coletavel faz ao ser pego
static void collect(int i)
{
    // a Sonda e a Barreira vao para o inventario; sem espaco ficam no chao
    if (pickups[i].kind == PICKUP_PROBE
        && inventory_add_item(INVENTORY_PROBE_ID, "Sonda",
            "lê a 1ª camada de tudo na sala", 1, INV_ICON_PROBE) < 0)
    {
        return;
    }

    if (pickups[i].kind == PICKUP_BARRIER
        && inventory_add_item(INVENTORY_BARRIER_ID, "Barreira de muco",
            "3 s sem dano", 1, INV_ICON_BARRIER) < 0)
    {
        return;
    }

    switch (pickups[i].kind)
    {
        case PICKUP_REPAIR:
            player.health = fminf(player.health + REPAIR_AMOUNT, PLAYER_MAX_HEALTH);
            break;
        case PICKUP_SERUM:
            patient_vitals = fminf(patient_vitals + SERUM_AMOUNT, PATIENT_VITALS_MAX);
            break;
        case PICKUP_PULSE:
            pulse_left = pulse_left + 1;
            break;
        case PICKUP_ORGAN_ITEM:
            organ_item_taken = true;

            if (phases[items_organ].item != ITEM_NONE)
            {
                case_items = case_items | (1u << (unsigned int)phases[items_organ].item);
            }

            announce_organ_weapon();
            bark_emit(BARK_ITEM);
            break;
        case PICKUP_PROBE:
        case PICKUP_BARRIER:
            // ja entraram no inventario, acima
            break;
    }

    pickups[i].active = false;

    // o Pulso do pedestal nao volta: o icone some junto com a coleta
    if (i == pedestal_pickup)
    {
        pedestal_pickup_taken = true;
    }

    pickup_events = pickup_events + 1;
    pickup_event_x = pickups[i].x;
    pickup_event_y = pickups[i].y;
    pickup_event_kind = pickups[i].kind;
}

// o pedestal do figado entrega o kit do teste de G6PD, e o posto de exame da
// mesma sala entra na lista do E (02/12, Q17/Q20); o posto continua depois do
// resultado, para repetir o card
static void place_g6pd(void)
{
    const RoomDef* room;
    int r;
    int row;
    int col;

    if (!g6pd_organ() || level_room_count() == 0)
    {
        return;
    }

    r = level_current_room();
    room = level_room(r);

    if (room == NULL)
    {
        return;
    }

    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            TileKind kind = level_tile_kind(room->grid[row][col]);
            float x = level_room_origin_x(r) + (float)(col * TILE) + (float)TILE / 2.0f;
            float y = level_room_origin_y(r) + (float)(row * TILE) + (float)TILE / 2.0f;

            if (kind == TILE_PEDESTAL && !g6pd_kit_taken)
            {
                interact_add_room_item(x, y, "pegar", G6PD_KIT_ID,
                    "Kit de teste de G6PD",
                    "mede a enzima que protege as hemácias da primaquina",
                    G6PD_KIT_CHARGES, INV_ICON_KIT);
            }
            else if (kind == TILE_EXAM)
            {
                interact_add(INTERACT_DEVICE, x, y, "exame", false, G6PD_KIT_ID);
            }
        }
    }
}

// com as salas da Task 2: o item do orgao aparece no pedestal quando o
// nanobo esta na sala dele e ainda nao o pegou
static void place_organ_item(void)
{
    const RoomDef* room;
    int r;
    int row;
    int col;
    int i;

    if (level_room_count() == 0)
    {
        return;
    }

    // no figado da malaria o pedestal e do kit de G6PD (place_g6pd)
    if (g6pd_organ())
    {
        return;
    }

    r = level_current_room();
    room = level_room(r);

    if (room == NULL)
    {
        return;
    }

    // orgao sem item: o pedestal da sala 2 vira um Pulso, uma vez por orgao
    if (organ_item_absent())
    {
        if (pedestal_pickup >= 0)
        {
            return;
        }

        for (row = 0; row < ROOM_ROWS; row++)
        {
            for (col = 0; col < ROOM_COLS; col++)
            {
                if (level_tile_kind(room->grid[row][col]) == TILE_PEDESTAL)
                {
                    pedestal_pickup = spawn_pickup(PICKUP_PULSE,
                        level_room_origin_x(r) + (float)(col * TILE) + (float)TILE / 2.0f,
                        level_room_origin_y(r) + (float)(row * TILE) + (float)TILE / 2.0f);
                    return;
                }
            }
        }

        return;
    }

    if (organ_item_taken)
    {
        return;
    }

    for (i = 0; i < MAX_PICKUPS; i++)
    {
        if (pickups[i].active && pickups[i].kind == PICKUP_ORGAN_ITEM)
        {
            return;
        }
    }

    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            if (level_tile_kind(room->grid[row][col]) == TILE_PEDESTAL)
            {
                spawn_pickup(PICKUP_ORGAN_ITEM,
                    level_room_origin_x(r) + (float)(col * TILE) + (float)TILE / 2.0f,
                    level_room_origin_y(r) + (float)(row * TILE) + (float)TILE / 2.0f);
                return;
            }
        }
    }
}

// sala de recompensa (03/12): uma vez por orgao, o Soro e mais a Sonda no
// orgao de indice par ou a Barreira de muco no impar, dos dois lados do posto
static void place_reward_items(void)
{
    const RoomDef* room;
    float cx;
    float cy;
    float sx;
    float sy;
    float ix;
    float iy;
    int r;
    int row;
    int col;

    if (reward_given || level_room_count() == 0)
    {
        return;
    }

    r = level_current_room();
    room = level_room(r);

    if (room == NULL || room->type != ROOM_REWARD)
    {
        return;
    }

    // sem posto H, o meio da sala
    cx = level_room_origin_x(r) + (float)ROOM_PX_W / 2.0f;
    cy = level_room_origin_y(r) + (float)ROOM_PX_H / 2.0f;

    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            if (level_tile_kind(room->grid[row][col]) == TILE_REST)
            {
                cx = level_room_origin_x(r) + (float)(col * TILE) + (float)TILE / 2.0f;
                cy = level_room_origin_y(r) + (float)(row * TILE) + (float)TILE / 2.0f;
            }
        }
    }

    reward_given = true;
    sx = cx - 2.0f * (float)TILE;
    sy = cy;
    ix = cx + 2.0f * (float)TILE;
    iy = cy;
    push_out_of_solids(&sx, &sy, 8.0f);
    push_out_of_solids(&ix, &iy, 8.0f);
    spawn_pickup(PICKUP_SERUM, sx, sy);
    spawn_pickup(items_organ % 2 == 0 ? PICKUP_PROBE : PICKUP_BARRIER, ix, iy);
}

void items_update(float dt)
{
    float reach = (float)PLAYER_RADIUS + 10.0f;
    int i;

    place_organ_item();
    place_g6pd();
    place_reward_items();

    // a barra de segurar do E anda com o mundo (pausa congela)
    interact_tick(dt);

    if (player.health <= 0.0f)
    {
        return;
    }

    for (i = 0; i < MAX_PICKUPS; i++)
    {
        float dx;
        float dy;

        if (!pickups[i].active)
        {
            continue;
        }

        dx = pickups[i].x - player.x;
        dy = pickups[i].y - player.y;

        if (dx * dx + dy * dy <= reach * reach)
        {
            collect(i);
        }
    }
}

bool has_organ_item(void)
{
    return organ_item_taken;
}

// o orgao atual nao tem item proprio: o caso ja herdou o do orgao vencido, e o
// pedestal da sala 2 vira um coletavel de Pulso (spec de conteudo de 01/12)
bool organ_item_absent(void)
{
    return phases[items_organ].item == ITEM_NONE;
}

// a vaga e a do Pulso do pedestal (o tiles.c desenha esse no lugar do P)
bool pickup_on_pedestal(int slot)
{
    return slot >= 0 && slot == pedestal_pickup && !pedestal_pickup_taken;
}

// o Pulso do pedestal ainda esta no chao (o desenho troca o pedestal por ele)
bool pedestal_pickup_active(void)
{
    return !pedestal_pickup_taken && pedestal_pickup >= 0 && pedestal_pickup < MAX_PICKUPS
        && pickups[pedestal_pickup].active;
}

// a sala do chefe nunca abre sem a arma do item: quem pulou o pedestal da
// sala 2 recebe o item ao entrar, sem fala (so a coleta no pedestal anuncia)
void grant_organ_item(void)
{
    if (organ_item_taken || phases[items_organ].item == ITEM_NONE)
    {
        return;
    }

    organ_item_taken = true;
    case_items = case_items | (1u << (unsigned int)phases[items_organ].item);

    // pulou a sala de exame do figado: a equipe fez o teste e a primaquina
    // sai liberada pelo mesmo caminho, com o aviso da vez (Q20)
    if (g6pd_organ() && !g6pd_exam_done)
    {
        g6pd_exam_done = true;
        show_feedback("a equipe fez o teste de G6PD: primaquina liberada");
    }
}

// o posto de exame do G6PD (02/12): com o kit, gasta o kit, mostra o resultado
// normal do paciente e libera a Cura radical pelo mesmo caminho do pedestal;
// sem o kit, ensina onde ele esta; com o exame feito, repete o resultado
static bool g6pd_exam_press(void)
{
    const CaseInfo* info;
    char conversation_id[48];
    int id = (int)current_case();

    if (!g6pd_exam_done)
    {
        if (!inventory_has(G6PD_KIT_ID))
        {
            show_feedback("pegue o kit de teste no pedestal");
            return false;
        }

        inventory_consume(G6PD_KIT_ID);
        g6pd_exam_done = true;
        grant_organ_item();

        // o resultado vira conversa e a arma e anunciada, nessa ordem
        if (id >= 0 && id < CASE_COUNT)
        {
            snprintf(conversation_id, sizeof(conversation_id), "g6pd_%s", cases[id].key);
            conversation_request(conversation_id);
        }

        announce_organ_weapon();
        return true;
    }

    // exame ja feito: repete o resultado como aviso
    info = (id >= 0 && id < CASE_COUNT) ? &cases[id] : NULL;

    if (info != NULL && info->article != NULL && info->first_name != NULL)
    {
        snprintf(g6pd_message, sizeof(g6pd_message),
            "G6PD normal: a primaquina é segura para %s %s.",
            info->article, info->first_name);
        show_feedback(g6pd_message);
    }

    return true;
}

bool case_has_item(OrganItem item)
{
    if (item == ITEM_NONE)
    {
        return false;
    }

    return (case_items & (1u << (unsigned int)item)) != 0;
}

int pulse_charges(void)
{
    return pulse_left;
}

// alcance do empurrao do Pulso: a sala inteira (640 de largura)
#define PULSE_RADIUS 640.0f
#define PULSE_PUSH_TIME 1.0f

bool use_pulse(void)
{
    int i;

    if (pulse_left <= 0 || player.health <= 0.0f)
    {
        return false;
    }

    pulse_left = pulse_left - 1;

    for (i = 0; i < MAX_ENEMY_SHOTS; i++)
    {
        enemy_shots[i].active = false;
    }

    // empurra para longe do nanobo todo invasor da sala; celula, aliado e
    // esporo dormente ficam
    for (i = 0; i < agents_total(); i++)
    {
        float dx;
        float dy;
        float dist;

        if (!agents[i].active || agents[i].species == SPECIES_CELL || agents[i].ally
            || agents[i].stage == STAGE_DORMANT || virus_inside(i))
        {
            continue;
        }

        dx = agents[i].x - player.x;
        dy = agents[i].y - player.y;
        dist = sqrtf(dx * dx + dy * dy);

        if (dist > PULSE_RADIUS)
        {
            continue;
        }

        if (dist < 0.001f)
        {
            dx = 1.0f;
            dy = 0.0f;
            dist = 1.0f;
        }

        agents[i].dx = dx / dist;
        agents[i].dy = dy / dist;
        agents[i].impulse_timer = PULSE_PUSH_TIME;
        agents[i].colonizing = false;
    }

    return true;
}

int drop_chance(void)
{
    int chance = 15 + 15 * rooms_without_drop;

    return chance > 80 ? 80 : chance;
}

bool items_drop_roll(int roll)
{
    if (roll < drop_chance())
    {
        rooms_without_drop = 0;
        return true;
    }

    rooms_without_drop = rooms_without_drop + 1;
    return false;
}

// tipo do drop pelos pesos de 03/12: Reparo 35, Soro 25, Pulso 20, Sonda 10
// e Barreira de muco 10, em faixas do roll de 0 a 99
PickupKind items_drop_kind(int roll)
{
    if (roll < 35)
    {
        return PICKUP_REPAIR;
    }

    if (roll < 60)
    {
        return PICKUP_SERUM;
    }

    if (roll < 80)
    {
        return PICKUP_PULSE;
    }

    if (roll < 90)
    {
        return PICKUP_PROBE;
    }

    return PICKUP_BARRIER;
}

// sala contida com os rolls prontos: o drop cai com piedade crescente, ao
// lado do nanobo e fora das paredes, para ficar a mao
int items_room_cleared_rolls(int drop_roll, int kind_roll)
{
    float x = player.x + 48.0f;
    float y = player.y;
    int pity_before = rooms_without_drop;
    int slot;

    if (!items_drop_roll(drop_roll))
    {
        return -1;
    }

    push_out_of_solids(&x, &y, 8.0f);

    // sem vaga para o coletavel o drop nao existe: a piedade continua subindo
    // em vez de zerar a contagem (task 6, fix 1)
    slot = spawn_pickup(items_drop_kind(kind_roll), x, y);

    if (slot < 0)
    {
        rooms_without_drop = pity_before;
    }

    return slot;
}

void items_room_cleared(int room)
{
    int drop_roll = rand() % 100;
    int kind_roll = rand() % 100;

    (void)room;
    items_room_cleared_rolls(drop_roll, kind_roll);
}

unsigned int pickup_event_id(void)
{
    return pickup_events;
}

void pickup_event_info(float* x, float* y, PickupKind* kind)
{
    *x = pickup_event_x;
    *y = pickup_event_y;
    *kind = pickup_event_kind;
}

// ---------------------------------------------------------------
// inventario (02/12): 8 espacos, item selecionado e o F
// ---------------------------------------------------------------

static bool inventory_slot_valid(int slot)
{
    return slot >= 0 && slot < inventory_size;
}

void inventory_clear(void)
{
    int i;

    for (i = 0; i < INVENTORY_SLOTS; i++)
    {
        inventory[i].id = -1;
        inventory[i].name = "";
        inventory[i].description = "";
        inventory[i].charges = 0;
        inventory[i].icon = INV_ICON_GENERIC;
    }

    inventory_size = 0;
    inventory_current = 0;
}

int inventory_add_item(int id, const char* name, const char* description,
    int charges, InventoryIcon icon)
{
    int i;

    // o mesmo item soma cargas em vez de ocupar dois espacos
    for (i = 0; i < inventory_size; i++)
    {
        if (inventory[i].id == id)
        {
            inventory[i].charges = inventory[i].charges + charges;
            return i;
        }
    }

    if (inventory_size >= INVENTORY_SLOTS)
    {
        return -1;
    }

    i = inventory_size;
    inventory[i].id = id;
    inventory[i].name = name != NULL ? name : "";
    inventory[i].description = description != NULL ? description : "";
    inventory[i].charges = charges;
    inventory[i].icon = icon;
    inventory_size = inventory_size + 1;
    return i;
}

int inventory_count(void)
{
    return inventory_size;
}

int inventory_selected(void)
{
    return inventory_current;
}

void inventory_select(int slot)
{
    if (inventory_slot_valid(slot))
    {
        inventory_current = slot;
    }
}

void inventory_cycle(void)
{
    if (inventory_size <= 0)
    {
        return;
    }

    inventory_current = (inventory_current + 1) % inventory_size;
}

int inventory_item_id(int slot)
{
    return inventory_slot_valid(slot) ? inventory[slot].id : -1;
}

const char* inventory_name(int slot)
{
    return inventory_slot_valid(slot) ? inventory[slot].name : "";
}

const char* inventory_description(int slot)
{
    return inventory_slot_valid(slot) ? inventory[slot].description : "";
}

int inventory_charges(int slot)
{
    if (!inventory_slot_valid(slot))
    {
        return 0;
    }

    // o Pulso guarda as cargas no pulse_left, que o HUD e o teste ja leem
    if (inventory[slot].id == INVENTORY_PULSE_ID)
    {
        return pulse_left;
    }

    return inventory[slot].charges;
}

InventoryIcon inventory_icon(int slot)
{
    return inventory_slot_valid(slot) ? inventory[slot].icon : INV_ICON_GENERIC;
}

bool inventory_has(int id)
{
    int i;

    for (i = 0; i < inventory_size; i++)
    {
        if (inventory[i].id == id)
        {
            return true;
        }
    }

    return false;
}

bool inventory_consume(int id)
{
    int i;
    int slot = -1;

    for (i = 0; i < inventory_size; i++)
    {
        if (inventory[i].id == id)
        {
            slot = i;
            break;
        }
    }

    if (slot < 0)
    {
        return false;
    }

    if (id == INVENTORY_PULSE_ID)
    {
        if (pulse_left <= 0)
        {
            return false;
        }

        pulse_left = pulse_left - 1;
        return true;
    }

    if (inventory[slot].charges <= 0)
    {
        return false;
    }

    inventory[slot].charges = inventory[slot].charges - 1;

    // sem carga o item sai do inventario e os espacos da frente sobem
    if (inventory[slot].charges <= 0)
    {
        for (i = slot; i < inventory_size - 1; i++)
        {
            inventory[i] = inventory[i + 1];
        }

        inventory_size = inventory_size - 1;
        inventory[inventory_size].id = -1;
        inventory[inventory_size].name = "";
        inventory[inventory_size].description = "";
        inventory[inventory_size].charges = 0;
        inventory[inventory_size].icon = INV_ICON_GENERIC;

        if (inventory_current >= inventory_size)
        {
            inventory_current = inventory_size > 0 ? inventory_size - 1 : 0;
        }
    }

    return true;
}

bool use_selected_item(void)
{
    if (!inventory_slot_valid(inventory_current))
    {
        return false;
    }

    if (inventory[inventory_current].id == INVENTORY_PULSE_ID)
    {
        return use_pulse();
    }

    // Sonda: sem ameaca por ler na sala, a carga fica (03/12)
    if (inventory[inventory_current].id == INVENTORY_PROBE_ID)
    {
        if (player.health <= 0.0f)
        {
            return false;
        }

        if (scan_room_first_layer() == 0)
        {
            show_feedback("nada para a sonda ler nesta sala");
            return false;
        }

        return inventory_consume(INVENTORY_PROBE_ID);
    }

    // Barreira de muco: 3 s sem dano
    if (inventory[inventory_current].id == INVENTORY_BARRIER_ID)
    {
        if (player.health <= 0.0f)
        {
            return false;
        }

        grant_invulnerability(BARRIER_TIME);
        return inventory_consume(INVENTORY_BARRIER_ID);
    }

    // item de sala nao dispara: ele e usado pelo dispositivo com o E
    return false;
}

bool inventory_cycle_next(void)
{
    if (inventory_size <= 0)
    {
        return false;
    }

    inventory_cycle();

    // o Pulso era o Q e agora fica no F: o aviso sai uma vez por partida
    if (!pulse_tip_shown && inventory_size == 1
        && inventory[0].id == INVENTORY_PULSE_ID)
    {
        pulse_tip_shown = true;
        return true;
    }

    return false;
}

// o mesmo aviso sem depender do Q: true uma vez por partida, com o Pulso no
// inventario (02/12)
bool inventory_pulse_tip_take(void)
{
    int i;

    if (pulse_tip_shown)
    {
        return false;
    }

    for (i = 0; i < inventory_size; i++)
    {
        if (inventory[i].id == INVENTORY_PULSE_ID)
        {
            pulse_tip_shown = true;
            return true;
        }
    }

    return false;
}

// ---------------------------------------------------------------
// tecla E (02/12): um aviso por vez, toque ou segurar
// ---------------------------------------------------------------

void interact_clear(void)
{
    int i;

    for (i = 0; i < MAX_INTERACTABLES; i++)
    {
        interactables[i].active = false;
        interactables[i].activated = false;
        interactables[i].hold = false;
        interactables[i].kind = INTERACT_DEVICE;
        interactables[i].x = 0.0f;
        interactables[i].y = 0.0f;
        interactables[i].verb = "";
        interactables[i].data = -1;
        interactables[i].name = "";
        interactables[i].description = "";
        interactables[i].charges = 0;
        interactables[i].icon = INV_ICON_GENERIC;
    }

    interacting_hold = false;
    interacting_target = -1;
    interacting_time = 0.0f;
}

int interact_add(InteractKind kind, float x, float y, const char* verb, bool hold, int data)
{
    int i;

    // registrar de novo no mesmo quadro nao duplica o interagivel
    for (i = 0; i < MAX_INTERACTABLES; i++)
    {
        if (interactables[i].active && interactables[i].kind == kind
            && fabsf(interactables[i].x - x) < 0.5f
            && fabsf(interactables[i].y - y) < 0.5f)
        {
            return i;
        }
    }

    for (i = 0; i < MAX_INTERACTABLES; i++)
    {
        if (interactables[i].active)
        {
            continue;
        }

        interactables[i].active = true;
        interactables[i].activated = false;
        interactables[i].hold = hold;
        interactables[i].kind = kind;
        interactables[i].x = x;
        interactables[i].y = y;
        interactables[i].verb = verb != NULL ? verb : "";
        interactables[i].data = data;
        interactables[i].name = "";
        interactables[i].description = "";
        interactables[i].charges = 0;
        interactables[i].icon = INV_ICON_GENERIC;
        return i;
    }

    return -1;
}

int interact_add_room_item(float x, float y, const char* verb, int item_id,
    const char* name, const char* description, int charges, InventoryIcon icon)
{
    int handle = interact_add(INTERACT_ITEM, x, y, verb, false, item_id);

    if (handle < 0)
    {
        return -1;
    }

    interactables[handle].data = item_id;
    interactables[handle].name = name != NULL ? name : "";
    interactables[handle].description = description != NULL ? description : "";
    interactables[handle].charges = charges;
    interactables[handle].icon = icon;
    return handle;
}

void interact_remove(int handle)
{
    if (handle < 0 || handle >= MAX_INTERACTABLES)
    {
        return;
    }

    interactables[handle].active = false;

    if (interacting_target == handle)
    {
        interacting_hold = false;
        interacting_target = -1;
        interacting_time = 0.0f;
    }
}

// tile do centro do jogador e o tile a frente, na sala atual
static bool player_tiles(int* prow, int* pcol, int* frow, int* fcol)
{
    int room = level_current_room();

    if (room < 0)
    {
        return false;
    }

    *prow = (int)floorf((player.y - level_room_origin_y(room)) / (float)TILE);
    *pcol = (int)floorf((player.x - level_room_origin_x(room)) / (float)TILE);
    *frow = *prow;
    *fcol = *pcol;

    if (player.facing == PLAYER_FACING_UP)
    {
        *frow = *frow - 1;
    }
    else if (player.facing == PLAYER_FACING_DOWN)
    {
        *frow = *frow + 1;
    }
    else if (player.facing == PLAYER_FACING_LEFT)
    {
        *fcol = *fcol - 1;
    }
    else
    {
        *fcol = *fcol + 1;
    }

    return true;
}

// "perto": o centro do jogador esta no tile do objeto ou no tile a frente.
// front diz se o objeto esta no tile da frente, para desempatar
static bool point_near_player(float x, float y, bool* front)
{
    int room = level_current_room();
    int prow;
    int pcol;
    int frow;
    int fcol;
    int irow;
    int icol;

    if (front != NULL)
    {
        *front = false;
    }

    if (room < 0 || !player_tiles(&prow, &pcol, &frow, &fcol))
    {
        return false;
    }

    irow = (int)floorf((y - level_room_origin_y(room)) / (float)TILE);
    icol = (int)floorf((x - level_room_origin_x(room)) / (float)TILE);

    if (irow == frow && icol == fcol)
    {
        if (front != NULL)
        {
            *front = true;
        }

        return true;
    }

    if (irow == prow && icol == pcol)
    {
        return true;
    }

    // ate 1,5 tile do centro do Nanobo, olhando para qualquer lado (03/12)
    return (x - player.x) * (x - player.x) + (y - player.y) * (y - player.y)
        <= INTERACT_REACH * INTERACT_REACH;
}

// escolhe o interagivel mais proximo ao alcance; -2 e a estacao, -1 nenhum
#define INTERACT_TARGET_STATION (-2)

static int nearest_target(float* out_x, float* out_y, const char** out_verb)
{
    int best = -1;
    float best_dist = 0.0f;
    bool best_front = false;
    float sx;
    float sy;
    int i;

    if (station_available() && station_player_near()
        && station_tile_center(&sx, &sy))
    {
        bool front = false;
        float dx = sx - player.x;
        float dy = sy - player.y;

        point_near_player(sx, sy, &front);
        best = INTERACT_TARGET_STATION;
        best_dist = dx * dx + dy * dy;
        best_front = front;
        *out_x = sx;
        *out_y = sy;
        *out_verb = "estação";
    }

    for (i = 0; i < MAX_INTERACTABLES; i++)
    {
        bool front = false;
        float dx;
        float dy;
        float dist;

        if (!interactables[i].active)
        {
            continue;
        }

        if (!point_near_player(interactables[i].x, interactables[i].y, &front))
        {
            continue;
        }

        dx = interactables[i].x - player.x;
        dy = interactables[i].y - player.y;
        dist = dx * dx + dy * dy;

        // empate fica com o que esta no tile da frente (para onde ele olha)
        if (best < 0 || dist < best_dist - 0.0001f
            || (fabsf(dist - best_dist) <= 0.0001f && front && !best_front))
        {
            best = i;
            best_dist = dist;
            best_front = front;
            *out_x = interactables[i].x;
            *out_y = interactables[i].y;
            *out_verb = interactables[i].verb;
        }
    }

    return best;
}

// executa a acao do alvo: a estacao abre, o item de sala entra no inventario
// e o dispositivo gasta o item que pede, quando pede
static bool execute_target(int target)
{
    if (target == INTERACT_TARGET_STATION)
    {
        if (!station_available())
        {
            return false;
        }

        station_open();

        // sem as 2 amostras do antibiograma a estacao avisa e nao abre (03/12)
        if (!station_active())
        {
            return false;
        }

        interact_events = interact_events + 1;
        return true;
    }

    if (target < 0 || target >= MAX_INTERACTABLES || !interactables[target].active)
    {
        return false;
    }

    if (interactables[target].kind == INTERACT_ITEM)
    {
        if (inventory_add_item(interactables[target].data, interactables[target].name,
            interactables[target].description, interactables[target].charges,
            interactables[target].icon) < 0)
        {
            return false;
        }

        // o kit do G6PD nao volta para o pedestal depois de pego (02/12)
        if (interactables[target].data == G6PD_KIT_ID)
        {
            g6pd_kit_taken = true;
        }

        interactables[target].activated = true;
        interactables[target].active = false;
        interact_events = interact_events + 1;
        return true;
    }

    if (interactables[target].kind == INTERACT_DEVICE)
    {
        // o posto de exame do G6PD e o dispositivo que pede o kit (02/12)
        if (interactables[target].data == G6PD_KIT_ID)
        {
            if (!g6pd_exam_press())
            {
                return false;
            }

            interactables[target].activated = true;
            interact_events = interact_events + 1;
            return true;
        }

        if (interactables[target].data >= 0
            && !inventory_consume(interactables[target].data))
        {
            return false;
        }

        interactables[target].activated = true;
        interact_events = interact_events + 1;
        return true;
    }

    return false;
}

bool interact_near(void)
{
    float x;
    float y;
    const char* verb;

    return nearest_target(&x, &y, &verb) != -1;
}

const char* interact_prompt_verb(void)
{
    float x;
    float y;
    const char* verb;
    int target = nearest_target(&x, &y, &verb);

    return target == -1 ? NULL : verb;
}

const char* interact_hint_verb(float* x, float* y)
{
    const char* verb = NULL;
    float best_dist = INTERACT_HINT_REACH * INTERACT_HINT_REACH;
    float sx;
    float sy;
    int i;

    // com algo ao alcance o aviso normal ja aparece
    if (nearest_target(&sx, &sy, &verb) != -1)
    {
        return NULL;
    }

    verb = NULL;

    if (station_available() && station_tile_center(&sx, &sy))
    {
        float dist = (sx - player.x) * (sx - player.x) + (sy - player.y) * (sy - player.y);

        if (dist <= best_dist)
        {
            best_dist = dist;
            verb = "estação";
            *x = sx;
            *y = sy;
        }
    }

    for (i = 0; i < MAX_INTERACTABLES; i++)
    {
        float dx;
        float dy;
        float dist;

        if (!interactables[i].active)
        {
            continue;
        }

        dx = interactables[i].x - player.x;
        dy = interactables[i].y - player.y;
        dist = dx * dx + dy * dy;

        if (dist < best_dist || (verb == NULL && dist <= best_dist))
        {
            best_dist = dist;
            verb = interactables[i].verb;
            *x = interactables[i].x;
            *y = interactables[i].y;
        }
    }

    return verb;
}

bool interact_prompt_position(float* x, float* y)
{
    const char* verb;
    int target = nearest_target(x, y, &verb);

    return target != -1;
}

bool interact_press(void)
{
    float x;
    float y;
    const char* verb;
    int target = nearest_target(&x, &y, &verb);

    if (target == -1)
    {
        // apertar E no meio da sala de puzzle lembra onde e a estacao (fix 1)
        if (station_available())
        {
            show_feedback("chegue perto da estação e aperte E");
        }

        return false;
    }

    // toque: a acao instantanea acontece agora
    if (target == INTERACT_TARGET_STATION || !interactables[target].hold)
    {
        return execute_target(target);
    }

    // irreversivel: segura para a barra encher
    if (interacting_hold && interacting_target == target)
    {
        return true;
    }

    interacting_hold = true;
    interacting_target = target;
    interacting_time = 0.0f;
    return true;
}

void interact_hold_release(void)
{
    int target;

    if (!interacting_hold)
    {
        return;
    }

    target = interacting_target;
    interacting_hold = false;
    interacting_target = -1;

    // soltar antes do meio segundo nao faz nada
    if (interacting_time >= INTERACT_HOLD_MIN)
    {
        execute_target(target);
    }

    interacting_time = 0.0f;
}

void interact_tick(float dt)
{
    int target;

    if (!interacting_hold)
    {
        return;
    }

    interacting_time = interacting_time + dt;

    // segurou ate o fim da barra: conclui sem precisar soltar
    if (interacting_time >= INTERACT_HOLD_MAX)
    {
        target = interacting_target;
        interacting_hold = false;
        interacting_target = -1;
        interacting_time = 0.0f;
        execute_target(target);
    }
}

float interact_hold_progress(void)
{
    if (!interacting_hold)
    {
        return 0.0f;
    }

    return fminf(interacting_time / INTERACT_HOLD_MAX, 1.0f);
}

bool interact_activated(int handle)
{
    if (handle < 0 || handle >= MAX_INTERACTABLES)
    {
        return false;
    }

    return interactables[handle].activated;
}

unsigned int interact_event_id(void)
{
    return interact_events;
}
