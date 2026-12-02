// itens do 3.0 (Task 6): tabela de efeito arma x especie, coletaveis, Pulso,
// item do orgao e o drop com piedade das salas contidas
#include "items.h"

#include <math.h>
#include <stdlib.h>

#include "gameplay.h"
#include "level.h"

Pickup pickups[MAX_PICKUPS];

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

// efeito de cada arma (linha) em cada especie (coluna), no estagio livre e sem
// resistencia. colunas: Gram+, Gram-, celula, virus, levedura, bolor, esporo,
// microbiota, macrofago, C. difficile, esporo do C. diff, plasmodio,
// tripanossomo, micobacteria. regra do jogo, inspirada nos remedios (spec §6.1)
static const unsigned char effect_table[EFFECT_LASERS][EFFECT_SPECIES] =
{
    // Ruptura: parede da Gram+; mata a microbiota que acertar e o C. difficile
    { E_D, E_0, E_0, E_0, E_0, E_0, E_0, E_K, E_0, E_D, E_0, E_0, E_0, E_0 },
    // Dissolucao: membrana externa da Gram-; tambem mata a microbiota
    { E_0, E_D, E_0, E_0, E_0, E_0, E_0, E_K, E_0, E_0, E_0, E_0, E_0, E_0 },
    // Reserva: uma dose elimina qualquer bacteria, ate a TB resistente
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

// armas que a resistencia do tratamento incompleto anula (#215): os antibioticos
static bool laser_is_antibiotic(Laser laser)
{
    return laser == LASER_GRAM_POSITIVE || laser == LASER_GRAM_NEGATIVE
        || laser == LASER_NARROW || laser == LASER_COMBINED;
}

ShotEffect laser_effect(Laser laser, Species species, int stage, bool resistant)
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

    if (resistant && effect == EFFECT_DOSE && laser_is_antibiotic(laser))
    {
        return EFFECT_NONE;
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

// evento da ultima coleta, para o feel.c (pulo da escala) sem tocar no Allegro
static unsigned int pickup_events = 0;
static float pickup_event_x = 0.0f;
static float pickup_event_y = 0.0f;
static PickupKind pickup_event_kind = PICKUP_REPAIR;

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
    items_organ = 0;
    pedestal_pickup = -1;
    pedestal_pickup_taken = false;
    clear_pickups();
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
    reserve_set(RESERVE_CHARGES);
    pedestal_pickup = -1;
    pedestal_pickup_taken = false;
    clear_pickups();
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

// o que cada coletavel faz ao ser pego
static void collect(int i)
{
    switch (pickups[i].kind)
    {
        case PICKUP_REPAIR:
            player.health = fminf(player.health + REPAIR_AMOUNT, PLAYER_MAX_HEALTH);
            break;
        case PICKUP_SERUM:
            patient_vitals = fminf(patient_vitals + SERUM_AMOUNT, PATIENT_VITALS_MAX);
            break;
        case PICKUP_RESERVE:
            reserve_set(reserve_charges_left() + 1);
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

            bark_emit(BARK_ITEM);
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

void items_update(float dt)
{
    float reach = (float)PLAYER_RADIUS + 10.0f;
    int i;

    (void)dt;

    place_organ_item();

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

// sala contida: o Reparo cai com piedade crescente, ao lado do nanobo e fora
// das paredes, para ficar a mao
void items_room_cleared(int room)
{
    float x = player.x + 48.0f;
    float y = player.y;
    int pity_before = rooms_without_drop;

    (void)room;

    if (!items_drop_roll(rand() % 100))
    {
        return;
    }

    push_out_of_solids(&x, &y, 8.0f);

    // sem vaga para o coletavel o drop nao existe: a piedade continua subindo
    // em vez de zerar a contagem (task 6, fix 1)
    if (spawn_pickup(PICKUP_REPAIR, x, y) < 0)
    {
        rooms_without_drop = pity_before;
    }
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
