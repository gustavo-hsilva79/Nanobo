// atlas de tiles por orgao (contrato do 3.0, 29/11): desenha a sala atual com
// sub-bitmaps do atlas de 256x256, sem filtro linear e com o chao embaixo de
// todo tile (a parede tem cantos arredondados transparentes)
#include "tiles.h"

#include <stdio.h>

#include <allegro5/allegro5.h>
#include <allegro5/allegro_image.h>

#include "../entities/entities.h"
#include "../gameplay/gameplay.h"
#include "../gameplay/items.h"
#include "../gameplay/level.h"

#define ATLAS_TILE 16
#define ATLAS_COLS 16
#define ATLAS_ROWS 16

static ALLEGRO_BITMAP* atlas = NULL;
static int atlas_organ = -1;

void tiles_load(int organ)
{
    const char* path;

    if (organ < 0 || organ >= PHASE_COUNT)
    {
        return;
    }

    if (organ == atlas_organ)
    {
        return;
    }

    tiles_free();

    path = phases[organ].tileset;

    if (path == NULL)
    {
        printf("organ %d has no tile atlas\n", organ);
        return;
    }

    atlas = al_load_bitmap_flags(path, 0);
    atlas_organ = organ;

    if (atlas == NULL)
    {
        printf("couldn't load tile atlas %s\n", path);
        atlas_organ = -1;
    }
}

void tiles_free(void)
{
    if (atlas != NULL)
    {
        al_destroy_bitmap(atlas);
        atlas = NULL;
    }

    atlas_organ = -1;
}

// sub-bitmap do atlas, no tile de 16 px
static void tile_bitmap(int row, int col, float x, float y)
{
    al_draw_bitmap_region(atlas, (float)(col * ATLAS_TILE), (float)(row * ATLAS_TILE),
        (float)ATLAS_TILE, (float)ATLAS_TILE, x, y, 0);
}

// quadro da corrente: duas variantes por direcao (linha 3 do atlas)
static int current_column(const RoomDef* room)
{
    int base;
    int frame = (int)(match_time * 4.0) % 2;

    if (room->current_vx > 0.0f)
    {
        base = 0;
    }
    else if (room->current_vx < 0.0f)
    {
        base = 2;
    }
    else if (room->current_vy > 0.0f)
    {
        base = 4;
    }
    else if (room->current_vy < 0.0f)
    {
        base = 6;
    }
    else
    {
        base = 0;
    }

    return base + frame;
}

void tiles_draw_room(int room, float ox, float oy)
{
    const RoomDef* def = level_room(room);
    float x0;
    float y0;
    int row;
    int col;

    if (def == NULL || atlas == NULL)
    {
        return;
    }

    x0 = level_room_origin_x(room) + ox;
    y0 = level_room_origin_y(room) + oy;

    al_hold_bitmap_drawing(true);

    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            float x = x0 + (float)col * (float)TILE;
            float y = y0 + (float)row * (float)TILE;
            int variant = (row * 31 + col * 17) % 8;
            char c = def->grid[row][col];

            // o chao vai embaixo de tudo: a parede tem cantos transparentes
            tile_bitmap(1, variant, x, y);

            switch (c)
            {
                case '#':
                    tile_bitmap(0, level_wall_mask(def, row, col), x, y);
                    break;
                case 'D':
                    tile_bitmap(2, level_door_open(room, row, col) ? 1 : 0, x, y);
                    break;
                case 'V':
                    tile_bitmap(2, level_valve_open(room, row, col) ? 3 : 2, x, y);
                    break;
                case 'C':
                    tile_bitmap(2, 4, x, y);
                    break;
                case 'm':
                    tile_bitmap(2, 5, x, y);
                    break;
                case 'v':
                    tile_bitmap(2, 6, x, y);
                    break;
                case 'P':
                    // pedestal vazio depois que o item do orgao sai dele
                    // (QA de 01/12): so o chao fica
                    if (!has_organ_item())
                    {
                        tile_bitmap(2, 7, x, y);
                    }

                    break;
                case 'H':
                    tile_bitmap(2, 8, x, y);
                    break;
                case 'S':
                    tile_bitmap(2, 9, x, y);
                    break;
                case 'X':
                    tile_bitmap(2, level_exit_open() ? 11 : 10, x, y);
                    break;
                case '~':
                    tile_bitmap(3, current_column(def), x, y);
                    break;
                default:
                    break;
            }
        }
    }

    al_hold_bitmap_drawing(false);
}
