// salas de texto em tiles (contrato do 3.0, 29/11): stubs neutros, a Task 2
// implementa. a legenda de level_tile_kind ja e a da spec §5.3
#include "level.h"

#include <stddef.h>

bool level_parse_room(const char* text, RoomDef* out, char* err, int err_len)
{
    (void)text;
    (void)out;

    if (err != NULL && err_len > 0)
    {
        err[0] = '\0';
    }

    return false;
}

TileKind level_tile_kind(char c)
{
    if (c >= '0' && c <= '9')
    {
        return TILE_ENCOUNTER;
    }

    switch (c)
    {
        case '#': return TILE_WALL;
        case 'D': return TILE_DOOR;
        case 'V': return TILE_VALVE;
        case '~': return TILE_CURRENT;
        case 'C': return TILE_CUTTABLE;
        case 'm': return TILE_MUCUS;
        case 'v': return TILE_VESSEL;
        case 'P': return TILE_PEDESTAL;
        case 'H': return TILE_REST;
        case 'S': return TILE_STATION;
        case 'X': return TILE_EXIT;
        case 'c': return TILE_CELL_ANCHOR;
        case 'a': return TILE_ALLY_ANCHOR;
        case 'B': return TILE_BOSS_ANCHOR;
        case '@': return TILE_START;
        default: return TILE_FLOOR;
    }
}

int level_wall_mask(const RoomDef* r, int row, int col)
{
    (void)r;
    (void)row;
    (void)col;
    return 0;
}

bool level_load_organ(int organ)
{
    (void)organ;
    return false;
}

void level_unload(void)
{
}

int level_room_count(void)
{
    return 0;
}

const RoomDef* level_room(int i)
{
    (void)i;
    return NULL;
}

int level_current_room(void)
{
    return -1;
}

int level_room_at(float wx, float wy)
{
    (void)wx;
    (void)wy;
    return -1;
}

float level_room_origin_x(int room)
{
    (void)room;
    return 0.0f;
}

float level_room_origin_y(int room)
{
    (void)room;
    return 0.0f;
}

TileKind level_tile_at(float wx, float wy)
{
    (void)wx;
    (void)wy;
    return TILE_FLOOR;
}

bool level_room_locked(int room)
{
    (void)room;
    return false;
}

bool level_room_contained(int room)
{
    (void)room;
    return false;
}

bool level_room_visited(int room)
{
    (void)room;
    return false;
}

void level_set_puzzle_solved(int room)
{
    (void)room;
}

bool level_door_open(int room, int row, int col)
{
    (void)room;
    (void)row;
    (void)col;
    return false;
}

bool level_valve_open(int room, int row, int col)
{
    (void)room;
    (void)row;
    (void)col;
    return false;
}

void level_cut(int room, int row, int col)
{
    (void)room;
    (void)row;
    (void)col;
}

void level_update(float dt)
{
    (void)dt;
}

bool level_transition_active(void)
{
    return false;
}

float level_transition_progress(void)
{
    return 0.0f;
}

int level_transition_from(void)
{
    return -1;
}

int level_transition_to(void)
{
    return -1;
}

bool level_exit_open(void)
{
    return false;
}

bool level_player_on_exit(void)
{
    return false;
}

bool level_load_rooms_from_text(const char* const* texts, int n)
{
    (void)texts;
    (void)n;
    return false;
}

void level_set_current_room(int room)
{
    (void)room;
}
