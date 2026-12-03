#include "game.h"

// a rota so existe enquanto a escolha esta pendente (D8c)
#include "../gameplay/gameplay.h"
#include "../gameplay/score.h"

static GameScene current_scene = GAME_SCENE_MENU;
// origem do "como jogar" e do fichario, gravada ao entrar: a volta so vale para ela
static GameScene howto_origin = GAME_SCENE_MENU;
static GameScene codex_origin = GAME_SCENE_MENU;

GameScene game_get_scene(void)
{
    return current_scene;
}

GameScene game_howto_origin(void)
{
    return howto_origin;
}

GameScene game_codex_origin(void)
{
    return codex_origin;
}

// o caminho dos Resultados (02/12): rota depois do 1o orgao do Leo, proximo
// orgao nos casos de dois, e false quando so resta a Vitoria
bool game_results_continue(void)
{
    if (current_scene != GAME_SCENE_RESULTS)
    {
        return false;
    }

    if (route_choice_pending())
    {
        game_set_scene(GAME_SCENE_ROUTE);
        return true;
    }

    if (has_next_phase())
    {
        start_next_phase();
        game_set_scene(GAME_SCENE_GAME);
        return true;
    }

    return false;
}

// troca a cena atual, mas so se a transicao existir no fluxo
// (docs/planejamento/fluxo-estados.md, 3.0)
void game_set_scene(GameScene scene)
{
    bool allowed = false;

    if (scene < GAME_SCENE_MENU || scene > GAME_SCENE_EXIT)
    {
        return;
    }

    if (scene == current_scene)
    {
        return;
    }

    switch (current_scene)
    {
        case GAME_SCENE_MENU:
            // o RECORDES e painel por cima do menu, nao cena; SAIR encerra pelo EXIT
            allowed = scene == GAME_SCENE_CASES || scene == GAME_SCENE_HOWTO
                || scene == GAME_SCENE_CODEX || scene == GAME_SCENE_OPTIONS
                || scene == GAME_SCENE_EXIT;
            break;

        case GAME_SCENE_CASES:
            allowed = scene == GAME_SCENE_BRIEFING || scene == GAME_SCENE_MENU;
            break;

        case GAME_SCENE_BRIEFING:
            allowed = scene == GAME_SCENE_GAME;
            break;

        case GAME_SCENE_GAME:
            // dano com continue vai ao CONTINUAR?; sem continue, direto ao Game Over
            allowed = scene == GAME_SCENE_PAUSE || scene == GAME_SCENE_RESULTS
                || scene == GAME_SCENE_INVENTORY
                || scene == GAME_SCENE_CONTINUE
                || (scene == GAME_SCENE_GAME_OVER && continues_left() <= 0);
            break;

        case GAME_SCENE_INVENTORY:
            // o inventario pausa a fase; fechar volta ao jogo
            allowed = scene == GAME_SCENE_GAME;
            break;

        case GAME_SCENE_CONTINUE:
            allowed = scene == GAME_SCENE_GAME || scene == GAME_SCENE_GAME_OVER;
            break;

        case GAME_SCENE_PAUSE:
            // VOLTAR AO MENU abandona a partida (#195)
            allowed = scene == GAME_SCENE_GAME || scene == GAME_SCENE_HOWTO
                || scene == GAME_SCENE_CODEX || scene == GAME_SCENE_MENU;
            break;

        case GAME_SCENE_HOWTO:
            allowed = scene == howto_origin;
            break;

        case GAME_SCENE_CODEX:
            allowed = scene == codex_origin;
            break;

        case GAME_SCENE_RESULTS:
            // depois do 1o orgao do Leo a rota vem antes do proximo (D8c)
            if (route_choice_pending())
            {
                allowed = scene == GAME_SCENE_ROUTE;
            }
            else
            {
                allowed = scene == GAME_SCENE_GAME || scene == GAME_SCENE_VICTORY;
            }
            break;

        case GAME_SCENE_ROUTE:
            allowed = scene == GAME_SCENE_GAME;
            break;

        case GAME_SCENE_VICTORY:
            allowed = scene == GAME_SCENE_MENU;
            break;

        case GAME_SCENE_GAME_OVER:
            allowed = scene == GAME_SCENE_MENU || scene == GAME_SCENE_CASES;
            break;

        case GAME_SCENE_OPTIONS:
            allowed = scene == GAME_SCENE_MENU;
            break;

        default:
            break;
    }

    if (!allowed)
    {
        return;
    }

    // a origem fica gravada na entrada: e so para ela que a volta vale
    if (scene == GAME_SCENE_HOWTO)
    {
        howto_origin = current_scene;
    }
    else if (scene == GAME_SCENE_CODEX)
    {
        codex_origin = current_scene;
    }

    current_scene = scene;
}
