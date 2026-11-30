#include "gameplay.h"

#include <math.h>

#include "../entities/entities.h"

// salas, paredes e portas (D8a): cada faixa de 640 px e uma sala; entre duas
// salas ha uma parede de WALL_THICK px com uma porta de DOOR_Y0 a DOOR_Y1.
// a geometria e a mesma nas tres fases; o orgao muda so o desenho (D8b)

_Static_assert(ROOM_COUNT == 3, "a tabela de paredes e pilares assume tres salas");
_Static_assert((int)DOOR_Y1 > (int)DOOR_Y0 && (int)DOOR_Y1 - (int)DOOR_Y0 <= 192, "a porta vai ate 192 px");

// x da face esquerda da parede entre a sala k e a k + 1
#define WALL_LEFT(k) ((float)(ROOM_W * ((k) + 1) - WALL_THICK / 2))
#define WALL_RIGHT(k) ((float)(ROOM_W * ((k) + 1) + WALL_THICK / 2))

// os pedacos de parede acima e abaixo de cada porta
static const Wall walls[] =
{
    { WALL_LEFT(0), 0.0f, WALL_RIGHT(0), DOOR_Y0 },
    { WALL_LEFT(0), DOOR_Y1, WALL_RIGHT(0), (float)LEGACY_WORLD_H },
    { WALL_LEFT(1), 0.0f, WALL_RIGHT(1), DOOR_Y0 },
    { WALL_LEFT(1), DOOR_Y1, WALL_RIGHT(1), (float)LEGACY_WORLD_H }
};

// dois pilares de 64x64 por sala, nos cantos opostos a ancora: o de cima em
// (x0 + 96, 48) e o de baixo em (x0 + 448, 400). A spec punha o de baixo da
// sala 2 em x0 + 352; ali ele cruzava a celula do modelo B e o ponto de esporo
// de baixo, entao ficou em x0 + 448 como nas outras salas, 40 px a esquerda do
// circulo do destino (28/11)
static const Wall pillars[] =
{
    { 96.0f, 48.0f, 160.0f, 112.0f },
    { 448.0f, 400.0f, 512.0f, 464.0f },
    { 736.0f, 48.0f, 800.0f, 112.0f },
    { 1088.0f, 400.0f, 1152.0f, 464.0f },
    { 1376.0f, 48.0f, 1440.0f, 112.0f },
    { 1728.0f, 400.0f, 1792.0f, 464.0f }
};

// a porta i fica no vao da parede entre a sala i e a i + 1
static const Wall doors[] =
{
    { WALL_LEFT(0), DOOR_Y0, WALL_RIGHT(0), DOOR_Y1 },
    { WALL_LEFT(1), DOOR_Y0, WALL_RIGHT(1), DOOR_Y1 }
};

#define WALL_COUNT ((int)(sizeof(walls) / sizeof(walls[0])))
#define PILLAR_COUNT ((int)(sizeof(pillars) / sizeof(pillars[0])))
#define DOOR_COUNT ((int)(sizeof(doors) / sizeof(doors[0])))

_Static_assert(sizeof(doors) / sizeof(doors[0]) == ROOM_COUNT - 1, "uma porta entre cada par de salas");

// sala travada: as portas dela estao fechadas; contida: abriu e nunca mais trava
static bool locked[ROOM_COUNT];
static bool contained[ROOM_COUNT];

void dungeon_start_phase(void)
{
    int r;

    for (r = 0; r < ROOM_COUNT; r++)
    {
        locked[r] = false;
        contained[r] = false;
    }
}

int door_count(void)
{
    return DOOR_COUNT;
}

Wall door_rect(int i)
{
    Wall none = { 0.0f, 0.0f, 0.0f, 0.0f };

    if (i < 0 || i >= DOOR_COUNT)
    {
        return none;
    }

    return doors[i];
}

// a porta fecha quando qualquer uma das duas salas dela esta travada
bool door_closed(int i)
{
    if (i < 0 || i >= DOOR_COUNT)
    {
        return false;
    }

    return locked[i] || locked[i + 1];
}

int solid_count(void)
{
    int n = WALL_COUNT + PILLAR_COUNT;
    int i;

    for (i = 0; i < DOOR_COUNT; i++)
    {
        if (door_closed(i))
        {
            n = n + 1;
        }
    }

    return n;
}

Wall solid_at(int i)
{
    Wall none = { 0.0f, 0.0f, 0.0f, 0.0f };
    int k;

    if (i < 0)
    {
        return none;
    }

    if (i < WALL_COUNT)
    {
        return walls[i];
    }

    i = i - WALL_COUNT;

    if (i < PILLAR_COUNT)
    {
        return pillars[i];
    }

    i = i - PILLAR_COUNT;

    for (k = 0; k < DOOR_COUNT; k++)
    {
        if (!door_closed(k))
        {
            continue;
        }

        if (i == 0)
        {
            return doors[k];
        }

        i = i - 1;
    }

    return none;
}

int room_of(float x)
{
    int room = (int)(x / (float)ROOM_W);

    if (x < 0.0f || room < 0)
    {
        return 0;
    }

    if (room >= ROOM_COUNT)
    {
        return ROOM_COUNT - 1;
    }

    return room;
}

bool room_locked(int room)
{
    return room >= 0 && room < ROOM_COUNT && locked[room];
}

bool room_contained(int room)
{
    return room >= 0 && room < ROOM_COUNT && contained[room];
}

// visitada: o nanobo entrou nela, entao ela travou ou ja ficou contida
bool room_visited(int room)
{
    return room_locked(room) || room_contained(room);
}

bool point_in_solid(float x, float y)
{
    int n = solid_count();
    int i;

    for (i = 0; i < n; i++)
    {
        Wall w = solid_at(i);

        if (x >= w.x0 && x <= w.x1 && y >= w.y0 && y <= w.y1)
        {
            return true;
        }
    }

    return false;
}

// circulo contra retangulo: o ponto do retangulo mais perto do centro
static bool circle_hits_rect(float x, float y, float r, Wall w)
{
    float nx = fminf(fmaxf(x, w.x0), w.x1);
    float ny = fminf(fmaxf(y, w.y0), w.y1);

    return (x - nx) * (x - nx) + (y - ny) * (y - ny) < r * r;
}

bool circle_hits_solid(float x, float y, float r)
{
    int n = solid_count();
    int i;

    for (i = 0; i < n; i++)
    {
        if (circle_hits_rect(x, y, r, solid_at(i)))
        {
            return true;
        }
    }

    return false;
}

// tira o circulo de dentro de um retangulo pelo caminho mais curto
static void push_out_of_rect(float* x, float* y, float r, Wall w)
{
    float nx = fminf(fmaxf(*x, w.x0), w.x1);
    float ny = fminf(fmaxf(*y, w.y0), w.y1);
    float dx = *x - nx;
    float dy = *y - ny;
    float d2 = dx * dx + dy * dy;

    if (d2 >= r * r)
    {
        return;
    }

    if (d2 > 0.000001f)
    {
        // centro fora do retangulo: recua pela normal do ponto mais perto
        float d = sqrtf(d2);

        *x = nx + dx / d * r;
        *y = ny + dy / d * r;
    }
    else
    {
        // centro dentro: sai pela face mais perto
        float left = *x - w.x0;
        float right = w.x1 - *x;
        float top = *y - w.y0;
        float bottom = w.y1 - *y;
        float best = fminf(fminf(left, right), fminf(top, bottom));

        if (best == left)
        {
            *x = w.x0 - r;
        }
        else if (best == right)
        {
            *x = w.x1 + r;
        }
        else if (best == top)
        {
            *y = w.y0 - r;
        }
        else
        {
            *y = w.y1 + r;
        }
    }
}

// algumas voltas: sair de um solido pode encostar no vizinho (parede e porta)
void push_out_of_solids(float* x, float* y, float r)
{
    int pass;

    for (pass = 0; pass < 3; pass++)
    {
        int n = solid_count();
        int i;

        if (!circle_hits_solid(*x, *y, r))
        {
            return;
        }

        for (i = 0; i < n; i++)
        {
            push_out_of_rect(x, y, r, solid_at(i));
        }
    }
}

// a sala esta contida sem ameaca com o centro na faixa dela (agentes e tiros
// que contam como ameaca: virus da rajada e esporo), ou quando so restam
// bacterias resistentes e a Reserva acabou, como o isolamento do D1 por sala
static bool room_clear(int room)
{
    int found = 0;
    bool only_resistant = true;
    int i;

    for (i = 0; i < agents_total(); i++)
    {
        if (!agents[i].active || agents[i].species == SPECIES_CELL || room_of(agents[i].x) != room)
        {
            continue;
        }

        found = found + 1;

        if (!species_is_bacterium(agents[i].species) || !agents[i].resistant)
        {
            only_resistant = false;
        }
    }

    for (i = 0; i < MAX_ENEMY_SHOTS; i++)
    {
        if (enemy_shots[i].active
            && (enemy_shots[i].kind == SHOT_VIRION || enemy_shots[i].kind == SHOT_SPORE)
            && room_of(enemy_shots[i].x) == room)
        {
            found = found + 1;
            only_resistant = false;
        }
    }

    if (found == 0)
    {
        return true;
    }

    return only_resistant && reserve_charges_left() == 0;
}

// o nanobo entrou na sala: o centro dele a mais de ROOM_ENTER_MARGIN das faces
// de dentro das duas paredes laterais (a borda do mundo nas salas das pontas)
static bool player_inside(int room)
{
    float x0 = room == 0 ? 0.0f : WALL_RIGHT(room - 1);
    float x1 = room == ROOM_COUNT - 1 ? (float)LEGACY_WORLD_W : WALL_LEFT(room);

    return player.x > x0 + ROOM_ENTER_MARGIN && player.x < x1 - ROOM_ENTER_MARGIN;
}

// a porta que fecha nao prende ninguem: quem estava no vao vai para o lado
// da sala em que o centro dele esta
static void clear_door(int d)
{
    Wall w = doors[d];
    float mid = (w.x0 + w.x1) / 2.0f;
    int i;

    for (i = 0; i < agents_total(); i++)
    {
        float r;

        if (!agents[i].active || virus_inside(i))
        {
            continue;
        }

        r = agent_radius(i);

        if (circle_hits_rect(agents[i].x, agents[i].y, r, w))
        {
            agents[i].x = agents[i].x < mid ? w.x0 - r - 0.5f : w.x1 + r + 0.5f;
        }
    }

    if (circle_hits_rect(player.x, player.y, (float)PLAYER_RADIUS, w))
    {
        player.x = player.x < mid ? w.x0 - (float)PLAYER_RADIUS - 0.5f
            : w.x1 + (float)PLAYER_RADIUS + 0.5f;
    }
}

void dungeon_update(void)
{
    int here = room_of(player.x);
    int r;

    // sala travada sem ameaca: contida, as portas abrem e ela nunca mais trava
    for (r = 0; r < ROOM_COUNT; r++)
    {
        if (locked[r] && room_clear(r))
        {
            locked[r] = false;
            contained[r] = true;
            show_feedback("sala contida: a passagem abriu");
        }
    }

    if (contained[here] || locked[here] || !player_inside(here))
    {
        return;
    }

    // entrou numa sala sem ameaca: ja esta contida, sem aviso
    if (room_clear(here))
    {
        contained[here] = true;
        return;
    }

    locked[here] = true;

    if (here > 0)
    {
        clear_door(here - 1);
    }

    if (here < DOOR_COUNT)
    {
        clear_door(here);
    }

    show_feedback("a sala se fechou: contenha a infecção");
}
