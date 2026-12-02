#ifndef NANOBO_TILES_H
#define NANOBO_TILES_H

// desenho das salas com o atlas do orgao (contrato do 3.0, 29/11; Task 2):
// assets/sprites/tiles/<key>.png, 256x256, tiles de 16 px
void tiles_load(int organ);
void tiles_free(void);
void tiles_draw_room(int room, float ox, float oy);

#endif
