#ifndef NANOBO_PROPS_H
#define NANOBO_PROPS_H

// aderecos de sala (spec de conteudo de 01/12, §4): decoracao apenas, sem
// colisao. A escolha dos tiles e pura e sem Allegro, testada no t3 (t_qa.c);
// o desenho fica no tiles.c
#include <stdbool.h>

#include "../gameplay/level.h"

// ate 4 aderecos por sala, um por bitmap do orgao
#define ROOM_PROP_MAX 4

typedef struct
{
    int row;
    int col;
    int variant;   // qual bitmap do orgao (0..variants-1)
} RoomProp;

// caractere que reserva o chao em volta: porta, posto, pedestal, chefe, saida,
// inicio e as ancoras de encontro, de celula e de aliado
static inline bool room_prop_reserved(char c)
{
    if (c >= '0' && c <= '9')
    {
        return true;
    }

    switch (c)
    {
        case 'D':
        case 'H':
        case 'P':
        case 'S':
        case 'B':
        case 'X':
        case '@':
        case 'c':
        case 'a':
            return true;

        default:
            return false;
    }
}

// xorshift32: a semente vem do indice da sala, entao a mesma sala traz sempre
// os mesmos aderecos (a semente nunca e zero)
static inline unsigned int room_prop_next(unsigned int* state)
{
    unsigned int x = *state;

    x = x ^ (x << 13);
    x = x ^ (x >> 17);
    x = x ^ (x << 5);
    *state = x;
    return x;
}

// chao livre a pelo menos 3 tiles de tudo o que e reservado: a arte do adereco
// sobe 2 a 3 tiles acima do pe, e o posto S nao pode ficar coberto (02/12)
static inline bool room_prop_free(const char* grid, int row, int col)
{
    int dr;
    int dc;

    if (grid == NULL || grid[row * (ROOM_COLS + 1) + col] != '.')
    {
        return false;
    }

    for (dr = -2; dr <= 2; dr++)
    {
        for (dc = -2; dc <= 2; dc++)
        {
            int r = row + dr;
            int c = col + dc;

            if (r < 0 || r >= ROOM_ROWS || c < 0 || c >= ROOM_COLS)
            {
                continue;
            }

            if (room_prop_reserved(grid[r * (ROOM_COLS + 1) + c]))
            {
                return false;
            }
        }
    }

    return true;
}

// escolhe os aderecos da sala: 2 a 4 tiles de chao, semente pelo indice da
// sala, espalhados; grid e a grade do RoomDef (ROOM_ROWS linhas de
// ROOM_COLS + 1 bytes). Devolve quantos entraram em out
static inline int room_prop_slots(int room, const char* grid, int variants,
    RoomProp* out)
{
    int candidates[ROOM_ROWS * ROOM_COLS];
    int order[ROOM_ROWS * ROOM_COLS];
    bool used[ROOM_ROWS * ROOM_COLS];
    unsigned int state;
    int found = 0;
    int count = 0;
    int wanted;
    int spacing;
    int i;
    int row;
    int col;

    if (grid == NULL || out == NULL || variants < 1)
    {
        return 0;
    }

    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            if (room_prop_free(grid, row, col))
            {
                candidates[count] = row * ROOM_COLS + col;
                order[count] = count;
                used[count] = false;
                count++;
            }
        }
    }

    if (count == 0)
    {
        return 0;
    }

    state = (unsigned int)(room + 1) * 2654435761u;

    // ordem embaralhada pela semente da sala (Fisher-Yates)
    for (i = count - 1; i > 0; i--)
    {
        int j = (int)(room_prop_next(&state) % (unsigned int)(i + 1));
        int swap = order[i];

        order[i] = order[j];
        order[j] = swap;
    }

    wanted = 2 + (int)(room_prop_next(&state) % 3u);

    if (wanted > ROOM_PROP_MAX)
    {
        wanted = ROOM_PROP_MAX;
    }

    // com folga entre os aderecos; sem lugar, afrouxa ate caberem dois
    for (spacing = 6; spacing >= 0 && found < wanted; spacing = spacing - 3)
    {
        for (i = 0; i < count && found < wanted; i++)
        {
            int index = order[i];
            int r = candidates[index] / ROOM_COLS;
            int c = candidates[index] % ROOM_COLS;
            int k;
            bool fits = !used[index];

            for (k = 0; k < found && fits; k++)
            {
                int dr = out[k].row - r;
                int dc = out[k].col - c;

                if (dr < 0)
                {
                    dr = -dr;
                }

                if (dc < 0)
                {
                    dc = -dc;
                }

                // no ultimo passo (0) cabe em qualquer tile livre
                if (dr < spacing || dc < spacing)
                {
                    fits = false;
                }
            }

            if (!fits)
            {
                continue;
            }

            used[index] = true;
            out[found].row = r;
            out[found].col = c;
            out[found].variant = (found + room) % variants;
            found++;
        }
    }

    return found;
}

#endif
