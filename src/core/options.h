#ifndef NANOBO_OPTIONS_H
#define NANOBO_OPTIONS_H

// opcoes do jogador (contrato do 3.0, 29/11): nanobo_opcoes.txt, formato
// "NANOBO-OPCOES 1" e depois linhas "chave valor". sem Allegro
#include <stdbool.h>

typedef struct { int music_volume; int sfx_volume; bool fullscreen; bool reduced_shake; int text_speed;
    bool wheel_toggle; bool wheel_pause; } Options;
extern Options options;   // padrao: 80, 80, false, false, 1, false, false
                          // (0 lenta, 1 normal, 2 rapida); roda: segurar e
                          // desacelerar
void options_set_path(const char* path);
void options_load(void);  // arquivo ausente ou corrompido -> padrao
bool options_save(void);

#endif
