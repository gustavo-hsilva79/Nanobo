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
#include "../gameplay/puzzle.h"
#include "props.h"
#include "render.h"

#define ATLAS_TILE 16
#define ATLAS_COLS 16
#define ATLAS_ROWS 16

static ALLEGRO_BITMAP* atlas = NULL;
static int atlas_organ = -1;

// aderecos do orgao (spec de conteudo de 01/12, §4): ate 4 bitmaps, um por
// arquivo; faltar arquivo nao e fatal
static ALLEGRO_BITMAP* prop_bitmaps[ROOM_PROP_MAX];
static int prop_bitmap_count = 0;

static void props_free(void)
{
    int i;

    for (i = 0; i < ROOM_PROP_MAX; i++)
    {
        if (prop_bitmaps[i] != NULL)
        {
            al_destroy_bitmap(prop_bitmaps[i]);
            prop_bitmaps[i] = NULL;
        }
    }

    prop_bitmap_count = 0;
}

// so os aderecos do orgao atual: o tiles_load troca o conjunto na troca de fase
static void props_load(const char* key)
{
    int i;

    props_free();

    if (key == NULL)
    {
        return;
    }

    for (i = 0; i < ROOM_PROP_MAX; i++)
    {
        char path[128];

        snprintf(path, sizeof(path), "assets/sprites/aderecos/%s_%d.png", key, i + 1);

        if (!al_filename_exists(path))
        {
            break;
        }

        prop_bitmaps[i] = al_load_bitmap_flags(path, 0);

        if (prop_bitmaps[i] == NULL)
        {
            printf("couldn't load prop %s\n", path);
            break;
        }

        prop_bitmap_count = i + 1;
    }
}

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
        return;
    }

    // o conjunto de aderecos segue o atlas, liberado junto na troca de orgao
    props_load(phases[organ].key);
}

void tiles_free(void)
{
    if (atlas != NULL)
    {
        al_destroy_bitmap(atlas);
        atlas = NULL;
    }

    props_free();
    atlas_organ = -1;
}

// sub-bitmap do atlas, no tile de 16 px
static void tile_bitmap(int row, int col, float x, float y)
{
    al_draw_bitmap_region(atlas, (float)(col * ATLAS_TILE), (float)(row * ATLAS_TILE),
        (float)ATLAS_TILE, (float)ATLAS_TILE, x, y, 0);
}

// mesma peca do atlas com o veu da valva (A avermelhada, S azulada): a arte
// definitiva das duas vem depois (design de 02/12)
static void tile_bitmap_tinted(int row, int col, float x, float y, ALLEGRO_COLOR tint)
{
    al_draw_tinted_bitmap_region(atlas, tint, (float)(col * ATLAS_TILE), (float)(row * ATLAS_TILE),
        (float)ATLAS_TILE, (float)ATLAS_TILE, x, y, 0);
}

// quadro da folha de dispositivos de sala (48x16, 02/12): 0 o kit de teste de
// G6PD, 1 o posto de exame desligado e 2 o posto com o resultado normal
static void device_bitmap(int frame, float x, float y)
{
    if (dispositivos_sprite == NULL)
    {
        return;
    }

    al_draw_bitmap_region(dispositivos_sprite, (float)(frame * DEVICE_FRAME), 0.0f,
        (float)DEVICE_FRAME, (float)DEVICE_FRAME, x, y, 0);
}

void tiles_draw_room(int room, float ox, float oy)
{
    const RoomDef* def = level_room(room);
    RoomProp props[ROOM_PROP_MAX];
    float x0;
    float y0;
    int prop_total;
    int prop;
    int row;
    int col;

    if (def == NULL || atlas == NULL)
    {
        return;
    }

    x0 = level_room_origin_x(room) + ox;
    y0 = level_room_origin_y(room) + oy;

    al_hold_bitmap_drawing(true);

    // passada 1: o chao vai embaixo de tudo (a parede tem cantos transparentes)
    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            tile_bitmap(1, (row * 31 + col * 17) % 8,
                x0 + (float)col * (float)TILE, y0 + (float)row * (float)TILE);
        }
    }

    // passada 2: aderecos do orgao por cima do chao e por baixo dos tiles, com
    // o pe no tile escolhido; e so decoracao, sem colisao
    prop_total = prop_bitmap_count > 0
        ? room_prop_slots(room, &def->grid[0][0], prop_bitmap_count, props) : 0;

    for (prop = 0; prop < prop_total; prop++)
    {
        ALLEGRO_BITMAP* bmp = prop_bitmaps[props[prop].variant];
        float w;
        float h;

        if (bmp == NULL)
        {
            continue;
        }

        w = (float)al_get_bitmap_width(bmp);
        h = (float)al_get_bitmap_height(bmp);
        al_draw_bitmap(bmp,
            x0 + ((float)props[prop].col + 0.5f) * (float)TILE - w / 2.0f,
            y0 + ((float)props[prop].row + 1.0f) * (float)TILE - h, 0);
    }

    // passada 3: parede, porta, posto e valvula de cada tile
    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            float x = x0 + (float)col * (float)TILE;
            float y = y0 + (float)row * (float)TILE;
            char c = def->grid[row][col];

            switch (c)
            {
                case '#':
                    tile_bitmap(0, level_wall_mask(def, row, col), x, y);
                    break;
                case 'D':
                    tile_bitmap(2, level_door_open(room, row, col) ? 1 : 0, x, y);
                    break;
                case 'V':
                case 'A':
                    // AV aberta na diastole; o V antigo e o mesmo tile
                    tile_bitmap_tinted(2, level_valve_open(room, row, col) ? 3 : 2, x, y,
                        al_map_rgb_f(1.0f, 0.68f, 0.62f));
                    break;
                case 'S':
                    // nas salas de puzzle o S ainda e a estacao de coloracao
                    if (def->puzzle != PUZZLE_NONE)
                    {
                        tile_bitmap(2, 9, x, y);
                    }
                    else
                    {
                        tile_bitmap_tinted(2, level_valve_open(room, row, col) ? 3 : 2, x, y,
                            al_map_rgb_f(0.66f, 0.76f, 1.0f));
                    }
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
                    // (QA de 01/12): so o chao fica; num orgao sem item o
                    // pedestal da lugar ao Pulso (spec de conteudo, §1.2)
                    // 02/12: no figado da malaria o pedestal entrega o kit do
                    // teste de G6PD e some quando o kit sai
                    if (g6pd_organ())
                    {
                        if (g6pd_kit_present())
                        {
                            device_bitmap(0, x, y);
                        }
                    }
                    else if (organ_item_absent())
                    {
                        if (pedestal_pickup_active() && pulse_icon != NULL)
                        {
                            al_draw_bitmap(pulse_icon, x, y, 0);
                        }
                    }
                    else if (!has_organ_item())
                    {
                        tile_bitmap(2, 7, x, y);
                    }

                    break;
                case 'G':
                    // posto de exame: desligado ate o kit, com o resultado
                    // normal depois (02/12)
                    device_bitmap(g6pd_test_done() ? 2 : 1, x, y);
                    break;
                case 'H':
                    tile_bitmap(2, 8, x, y);
                    break;
                case 'X':
                    tile_bitmap(2, level_exit_open() ? 11 : 10, x, y);
                    break;
                default:
                    break;
            }
        }
    }

    al_hold_bitmap_drawing(false);
}
