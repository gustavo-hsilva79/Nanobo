#ifndef NANOBO_SCENES_H
#define NANOBO_SCENES_H

// cenas do jogo, a ordem importa porque o game.c compara os valores
typedef enum GameScene
{
    GAME_SCENE_MENU,
    GAME_SCENE_BRIEFING,
    GAME_SCENE_GAME,
    GAME_SCENE_PAUSE,
    GAME_SCENE_RESULTS,
    GAME_SCENE_VICTORY,
    GAME_SCENE_GAME_OVER,
    GAME_SCENE_HOWTO,
    // rota pelo corpo: depois da Fase 1, escolhe a ordem das Fases 2 e 3 (D8c)
    GAME_SCENE_ROUTE,
    // 3.0 (contrato, 29/11): o game.c ainda ignora estas; a Task 4 liga as transicoes
    GAME_SCENE_CASES,
    GAME_SCENE_OPTIONS,
    GAME_SCENE_CODEX,
    GAME_SCENE_CONTINUE,
    GAME_SCENE_EXIT

} GameScene;

#endif
