#ifndef NANOBO_LAYOUT_H
#define NANOBO_LAYOUT_H

// medidas da tela e da interface: so o desenho usa; as regras so conhecem a
// faixa do mundo (VIEW_W, VIEW_H em gameplay.h)
#include "../gameplay/gameplay.h"
#include "../gameplay/level.h"

// tela logica: o jogo desenha num bitmap deste tamanho e a janela amplia
#define SCREEN_W 1280
#define SCREEN_H 720

// menor janela aceita e passo do tamanho inicial dela: abaixo de 1280x720 o
// canvas e reduzido na janela
#define MIN_WINDOW_W 640
#define MIN_WINDOW_H 360

// pixels da tela por pixel do mundo: o mapa e os sprites sao desenhados
// ampliados, com o mesmo enquadramento em qualquer resolucao (27/11)
#define WORLD_SCALE 2

// pixels da tela por pixel da fonte de 8 px e da arte em 1x na interface
#define UI_SCALE 2

// a faixa do mundo em pixels da tela
#define PLAY_H (VIEW_H * WORLD_SCALE)

// HUD no rodape da tela logica: duas linhas; a ficha do scanner flutua no mundo
#define PANEL_H 80

// o painel comeca onde a faixa visivel do mundo acaba
#define SCAN_PANEL_Y PLAY_H

// a tela e a faixa mais o painel
_Static_assert(PANEL_H + PLAY_H == SCREEN_H, "tela = faixa do mundo + painel");
_Static_assert(SCREEN_W % 32 == 0, "largura da tela precisa ser multipla de 32");

#define BUTTON_X 480
#define BUTTON_Y 532
#define BUTTON_W 320
#define BUTTON_H 56

// menu em duas linhas de duas vagas; a linha de cima fica 72 px acima
#define MENU_ROW_A_Y (BUTTON_Y - 72)
#define MENU_COL_STEP 360

// 3.0: menu em coluna unica, centralizada, e os cartoes de CASOS
#define MENU_Y0 150
#define MENU_STEP 64

#define CASE_CARD_X 44
#define CASE_CARD_STEP 304
#define CASE_CARD_Y 168
#define CASE_CARD_W 280
#define CASE_CARD_H 400

// telas novas: paineis centrais
#define OPTIONS_PANEL_X 240
#define OPTIONS_PANEL_Y 112
#define OPTIONS_PANEL_W 800
#define OPTIONS_PANEL_H 448
#define OPTIONS_ROW_Y0 160
#define OPTIONS_ROW_STEP 64

#define CODEX_PANEL_X 48
#define CODEX_PANEL_Y 136
#define CODEX_PANEL_W 1184
#define CODEX_PANEL_H 520
#define CODEX_ROW_STEP 32
// ficha da direita (02/12): coluna da lista ate x 468, retrato de 128 na
// cabeca e o texto abaixo dele, quebrado a esquerda e com rolagem
#define CODEX_RIGHT_X (CODEX_PANEL_X + 436)
#define CODEX_RIGHT_W (CODEX_PANEL_W - 452)
#define CODEX_TEXT_X (CODEX_RIGHT_X + 24)
#define CODEX_TEXT_W (CODEX_RIGHT_W - 48)
#define CODEX_TEXT_TOP (CODEX_PANEL_Y + 172)
#define CODEX_TEXT_BOTTOM (CODEX_PANEL_Y + CODEX_PANEL_H - 16)
#define CODEX_PORTRAIT_PX 128
#define CODEX_TIER_STEP 20
#define CODEX_LINE_STEP 24

_Static_assert(CODEX_TEXT_TOP < CODEX_TEXT_BOTTOM, "texto do fichario sem altura");

// pausa (02/12): painel maior, o mapa do orgao a esquerda, a legenda embaixo
// e os objetivos quebrados na coluna da direita; os botoes seguem no ui_kit
#define PAUSE_PANEL_X 80
#define PAUSE_PANEL_Y 40
#define PAUSE_PANEL_W 1120
#define PAUSE_PANEL_H 640
#define PAUSE_TITLE_Y 62
#define PAUSE_RULE_Y 84
#define PAUSE_PHASE_Y 96
#define PAUSE_MAP_SCALE 3
#define PAUSE_MAP_GAP 12
#define PAUSE_MAP_X 112
#define PAUSE_MAP_Y 148
#define PAUSE_MAP_W (LEVEL_GRID_W * ROOM_COLS * PAUSE_MAP_SCALE + (LEVEL_GRID_W - 1) * PAUSE_MAP_GAP)
#define PAUSE_MAP_H (LEVEL_GRID_H * ROOM_ROWS * PAUSE_MAP_SCALE + (LEVEL_GRID_H - 1) * PAUSE_MAP_GAP)
#define PAUSE_MAP_PAD 8
#define PAUSE_MAP_TITLE_Y (PAUSE_MAP_Y - 28)
#define PAUSE_LEGEND_Y 366
#define PAUSE_LEGEND_RIGHT (PAUSE_PANEL_X + PAUSE_PANEL_W - 16) // fim da legenda (03/12)
#define PAUSE_GOAL_X 676
#define PAUSE_GOAL_Y 148
#define PAUSE_GOAL_W 500
#define PAUSE_GOAL_LINE_H 24
#define PAUSE_GOAL_LINES 8
#define PAUSE_BUTTON_X0 304
#define PAUSE_BUTTON_X1 656
#define PAUSE_BUTTON_Y0 492
#define PAUSE_BUTTON_Y1 556
#define PAUSE_BUTTON_W 320
#define PAUSE_BUTTON_H 56
#define PAUSE_HINT_Y0 624
#define PAUSE_HINT_Y1 652

_Static_assert(PAUSE_MAP_W == 516 && PAUSE_MAP_H == 204, "miniatura da pausa fora da medida");
_Static_assert(PAUSE_MAP_X >= PAUSE_PANEL_X && PAUSE_MAP_X + PAUSE_MAP_W <= PAUSE_PANEL_X + PAUSE_PANEL_W,
    "mapa da pausa fora do painel");
_Static_assert(PAUSE_MAP_TITLE_Y + 16 <= PAUSE_MAP_Y - PAUSE_MAP_PAD, "titulo do mapa encosta na moldura");
_Static_assert(PAUSE_LEGEND_Y + 40 <= PAUSE_BUTTON_Y0, "legenda da pausa encosta nos botoes");
_Static_assert(PAUSE_PANEL_Y + PAUSE_PANEL_H <= SCREEN_H, "painel da pausa sai da tela");
_Static_assert(PAUSE_GOAL_X + PAUSE_GOAL_W <= PAUSE_PANEL_X + PAUSE_PANEL_W,
    "objetivos da pausa fora do painel");
_Static_assert(PAUSE_GOAL_Y + PAUSE_GOAL_LINES * PAUSE_GOAL_LINE_H <= PAUSE_BUTTON_Y0,
    "objetivos da pausa encostam nos botoes");
_Static_assert(PAUSE_BUTTON_X1 + PAUSE_BUTTON_W <= PAUSE_PANEL_X + PAUSE_PANEL_W,
    "botoes da pausa fora do painel");
_Static_assert(PAUSE_HINT_Y1 + 24 <= PAUSE_PANEL_Y + PAUSE_PANEL_H, "rodape da pausa sai do painel");

#define CONTINUE_PANEL_X 280
#define CONTINUE_PANEL_Y 140
#define CONTINUE_PANEL_W 720
#define CONTINUE_PANEL_H 420

// painel do diario (D8f): ate 13 linhas clicaveis; termina em y 512, acima da caixa de dialogo (y 528)
#define DIARY_PANEL_X 160
#define DIARY_PANEL_Y 24
#define DIARY_PANEL_W 960
#define DIARY_PANEL_H 488
#define DIARY_LINE_Y0 (DIARY_PANEL_Y + 56)
#define DIARY_LINE_STEP 28
#define DIARY_LINE_H 24

_Static_assert(DIARY_LINE_Y0 + CARD_COUNT * DIARY_LINE_STEP <= DIARY_PANEL_Y + DIARY_PANEL_H - 48,
    "linhas do diario nao cabem no painel");

// rota pelo corpo (D8c): corpo.png (160x320) em UI_SCALE a esquerda e a coluna
// das escolhas a direita, centrada em ROUTE_COL_X, com ROUTE_COL_W de painel;
// a maior linha tem 53 caracteres (848 px) e cabe entre o corpo e a borda
#define ROUTE_BODY_X 48
#define ROUTE_BODY_Y 40
#define ROUTE_BODY_W 160
#define ROUTE_BODY_H 320
#define ROUTE_COL_X 832
#define ROUTE_COL_W 880
#define ROUTE_BUTTON_Y0 232
#define ROUTE_BUTTON_Y1 416

_Static_assert(ROUTE_BODY_Y + ROUTE_BODY_H * UI_SCALE <= SCREEN_H, "corpo da rota nao cabe na altura");
_Static_assert(ROUTE_COL_X - ROUTE_COL_W / 2 > ROUTE_BODY_X + ROUTE_BODY_W * UI_SCALE
    && ROUTE_COL_X + ROUTE_COL_W / 2 <= SCREEN_W, "coluna da rota fora do lugar");
_Static_assert(53 * 8 * UI_SCALE + 32 <= ROUTE_COL_W, "linha de custo da rota nao cabe na coluna");

// marcadores dos orgaos, em pixel do corpo.png (gerar_corpo.lua): coracao (o
// sangue tratado), traqueia e bronquios (vias aereas) e os dois pulmoes
#define ROUTE_MARK_HEART_X 87
#define ROUTE_MARK_HEART_Y 142
#define ROUTE_MARK_HEART_R 14
#define ROUTE_MARK_AIRWAY_X 80
#define ROUTE_MARK_AIRWAY_Y 88
#define ROUTE_MARK_AIRWAY_RX 10
#define ROUTE_MARK_AIRWAY_RY 40
#define ROUTE_MARK_LUNG_LX 60
#define ROUTE_MARK_LUNG_RX 100
#define ROUTE_MARK_LUNG_Y 122
#define ROUTE_MARK_LUNG_W 20
#define ROUTE_MARK_LUNG_H 31

// medidas do HUD: tudo derivado do painel, nunca coordenada magica.
// duas linhas de 16 px separadas por 16 px, com 16 px em cima e embaixo (#243)
#define HUD_MARGIN 16
#define HUD_LINES 2
#define HUD_LINE_H 32
#define HUD_FONT_H (8 * UI_SCALE)

// a fonte embutida tem 8 px, desenhada em UI_SCALE: menos de 12 px dela por
// linha encosta uma na outra
_Static_assert(HUD_LINE_H >= 12 * UI_SCALE, "linha do HUD apertada demais para a fonte");
_Static_assert((HUD_LINES - 1) * HUD_LINE_H + HUD_FONT_H + 2 * HUD_MARGIN <= PANEL_H,
    "HUD nao cabe no painel");

// minimapa do orgao no canto de cima da faixa do mundo (raia ui1, 02/12): a
// miniatura real de 4x3 salas de 40x20 com 4 px de folga, 6 px de margem
#define MINIMAP_MARGIN 16
#define MINIMAP_TILE_SCALE 1
#define MINIMAP_GAP 4
#define MINIMAP_PAD 6
#define MINIMAP_W (LEVEL_GRID_W * ROOM_COLS * MINIMAP_TILE_SCALE + (LEVEL_GRID_W - 1) * MINIMAP_GAP + 2 * MINIMAP_PAD)
#define MINIMAP_H (LEVEL_GRID_H * ROOM_ROWS * MINIMAP_TILE_SCALE + (LEVEL_GRID_H - 1) * MINIMAP_GAP + 2 * MINIMAP_PAD)

_Static_assert(MINIMAP_W == 184 && MINIMAP_H == 80, "minimapa fora da medida");

// ficha do scanner: tres linhas flutuando na faixa do mundo, so com alvo (#243)
#define CARD_ROW_H 28
#define CARD_H (3 * CARD_ROW_H + 16)
#define CARD_MARGIN 16
// ficha curta do alvo fora do alcance: so o retrato e uma linha (review 03/12)
#define FAR_CARD_H (CARD_PORTRAIT + 16)

// retratos dos pacientes e da doutora: arte de 64x64, 2x na conversa e no
// cartao de CASOS e 1,5x no recanto da ficha da abertura (#F2c)
#define PORTRAIT_PX 64
// retrato do agente a esquerda e o texto depois dele; marcador 12x12 por camada (SC-01)
#define CARD_PORTRAIT 48
#define CARD_TEXT_X 92
#define CARD_MARK 12

// medidas do kit de interface, todas derivadas do painel e da fonte
#define UI_PAD 16
#define UI_GAP 24
#define UI_BAR_SEGMENTS 4
#define UI_SEG_W 16
#define UI_SEG_H 12
#define UI_SEG_GAP 4
#define UI_BAR_W (UI_BAR_SEGMENTS * UI_SEG_W + (UI_BAR_SEGMENTS - 1) * UI_SEG_GAP)

// largura de cada barra do HUD (integridade e vitais) e a faixa vermelha (#218, #234)
#define VITALS_BAR_W 72
// faixas dos vitais pela fracao do maximo (03/12): as mesmas do estado nos
// resultados, para o HUD e a tela dizerem a mesma coisa com o maximo em 160
#define VITALS_STABLE_FRACTION 0.7f
#define VITALS_LOW_FRACTION 0.4f
#define TITLE_SCALE 6

// paleta clinica em azul-petroleo (decisao do dono, 27/11): os hex de decisoes.md
#define UI_INK       al_map_rgb(15, 25, 34)    // #0F1922
#define UI_PANEL     al_map_rgb(22, 36, 47)    // #16242F
#define UI_TEXT      al_map_rgb(238, 243, 246) // #EEF3F6
#define UI_DIM       al_map_rgb(157, 178, 194) // #9DB2C2
#define UI_AMBER     al_map_rgb(255, 201, 74)  // #FFC94A
#define UI_PURPLE    al_map_rgb(190, 110, 240) // #BE6EF0
#define UI_RED       al_map_rgb(255, 107, 107) // #FF6B6B
#define UI_PINK      al_map_rgb(240, 130, 165) // Gram-: rosa da safranina (#214)
#define UI_KEY       al_map_rgb(111, 231, 242) // #6FE7F2, tampa de tecla: nome e borda

// veu de tinta com alfa a (pre-multiplicado): escurece o fundo puxando para o petroleo
#define UI_VEIL(a)   al_map_rgba_f(0.059f * (a), 0.098f * (a), 0.133f * (a), (a))

// folga de cada lado do nome na tampa de tecla: [tecla] ocupa o texto + 12 px
#define KEY_CAP_PAD 6

// mapa recuado e silhueta neutra: os agentes precisam se destacar do vermelho (#220)
#define MAP_TINT        al_map_rgb_f(0.68f, 0.62f, 0.66f)

// o mapa do bronquio ja nasce escuro: recua menos que o vaso da Fase 1 (#89)
#define MAP_TINT_AIRWAY al_map_rgb_f(0.9f, 0.86f, 0.9f)

#define MAP_VEIL        al_map_rgba_f(0.05f * 0.28f, 0.07f * 0.28f, 0.11f * 0.28f, 0.28f)
#define CONTACT_SHADOW  al_map_rgba_f(0.0f, 0.0f, 0.0f, 0.35f)

// tingimento do sprite cinza da bacteria depois da camada 2 (#214)
#define GRAM_POS_TINT   al_map_rgb_f(0.85f, 0.55f, 1.0f)
#define GRAM_NEG_TINT   al_map_rgb_f(1.0f, 0.62f, 0.74f)
#define UI_CYAN      al_map_rgb(111, 231, 242) // #6FE7F2, o mesmo da UI_KEY
#define UI_GREEN     al_map_rgb(95, 214, 160)  // #5FD6A0
#define UI_WARM      al_map_rgb(255, 231, 168) // #FFE7A8
#define UI_SLOT      al_map_rgb(37, 57, 74)    // #25394A, slot vazio, sem brilho
#define UI_HOVER     al_map_rgb(58, 50, 24)    // #3A3218, fundo do botao sob o cursor
#define UI_LINE      al_map_rgb(34, 52, 63)    // #22343F, separador e molduras discretas
#define UI_FRAME     al_map_rgb(58, 85, 102)   // #3A5566, moldura de painel
// quadros das folhas em pixels da arte, nao da tela
#define SHOT_FRAME 12
#define IMPACT_FRAME 24

// mira: 3 quadros de 16x16 na ordem do AimFrame (#246)
#define AIM_FRAME_SIZE 16
// o desenho e simetrico em volta do pixel 7: e ele que fica sob o mouse
#define AIM_CENTER 7

// aviso de objetivo: placa de 32 px de altura e esmaecer no ultimo 0,5 s (#246)
#define NOTICE_H 32
#define NOTICE_FADE_TIME 0.5f

// caixa de dialogo do diario: faixa de baixo, retrato a esquerda e ate 3 linhas
#define DIALOG_X 32
#define DIALOG_W 1216
#define DIALOG_H 176
#define DIALOG_Y (SCREEN_H - 16 - DIALOG_H)
#define DIALOG_PAD 16
#define DIALOG_LINE_H 32

// a area de texto comeca depois da coluna do retrato mesmo sem retrato
#define DIALOG_TEXT_X (DIALOG_X + DIALOG_PAD + PLAYER_FRAME * UI_SCALE + DIALOG_PAD)
#define DIALOG_TEXT_COLS ((DIALOG_X + DIALOG_W - DIALOG_PAD - DIALOG_TEXT_X) / (8 * UI_SCALE))

_Static_assert(DIALOG_TEXT_COLS >= 66, "linha da caixa de dialogo estreita demais");
_Static_assert(DIALOG_PAD + DIALOG_LINE_H * 3 + 16 + DIALOG_PAD + 16 + DIALOG_PAD <= DIALOG_H,
    "cabecalho, 3 linhas e rodape nao cabem na caixa");

#endif
