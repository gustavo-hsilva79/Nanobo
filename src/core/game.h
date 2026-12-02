#ifndef NANOBO_GAME_H
#define NANOBO_GAME_H

#include <stdbool.h>

#include "../scenes/scenes.h"

GameScene game_get_scene(void);
void game_set_scene(GameScene scene);

// botao CONTINUAR dos Resultados: rota ou proximo orgao; false quando a run
// termina e a tela de Vitoria (com o nome no Top 10) assume (02/12)
bool game_results_continue(void);

// cena de onde o "como jogar" abriu (menu ou pausa)
GameScene game_howto_origin(void);

// cena de onde o fichario abriu (menu ou pausa)
GameScene game_codex_origin(void);

#endif
