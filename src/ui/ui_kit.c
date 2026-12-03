// kit de interface: conversao do mouse, paineis, botoes, texto com marcas, tecla em caixinha e caixa de dialogo
#define _USE_MATH_DEFINES
#include "ui.h"

#include "../gameplay/level.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ---------------------------------------------------------------
// kit de interface: conversao, painel, botao, indicadores e linhas
// ---------------------------------------------------------------

// pixel da janela para pixel logico do canvas
float to_logical_x(float window_x)
{
    return (window_x - screen_off_x) / screen_scale;
}

float to_logical_y(float window_y)
{
    return (window_y - screen_off_y) / screen_scale;
}

// a fonte de 8 px e a arte em 1x saem UI_SCALE vezes maiores a partir de (x, y),
// em pixels da tela; a transformacao em uso (o tremor) continua valendo
static void ui_begin_scaled(float x, float y, ALLEGRO_TRANSFORM* saved)
{
    ALLEGRO_TRANSFORM scaled;

    al_copy_transform(saved, al_get_current_transform());
    al_identity_transform(&scaled);
    al_scale_transform(&scaled, (float)UI_SCALE, (float)UI_SCALE);
    al_translate_transform(&scaled, x, y);
    al_compose_transform(&scaled, saved);
    al_use_transform(&scaled);
}

// a fonte de bitmap tem 12 linhas: 3 acima da maiuscula (para o acento) e a
// linha de base na 9; a caixa de texto do jogo continua de 8 linhas, entao o
// desenho sobe 3 e o acento invade a linha de cima (a embutida, de 8, nao sobe)
#define FONT_BOX_ROWS 8
#define FONT_RISE_ROWS 3

static int font_rise(void)
{
    return al_get_font_line_height(font) > FONT_BOX_ROWS ? FONT_RISE_ROWS : 0;
}

void ui_text(ALLEGRO_COLOR color, float x, float y, int flags, const char* text)
{
    ALLEGRO_TRANSFORM saved;

    ui_begin_scaled(x, y, &saved);
    al_draw_text(font, color, 0.0f, (float)(-font_rise()), flags, text);
    al_use_transform(&saved);
}

int ui_text_width(const char* text)
{
    return al_get_text_width(font, text) * UI_SCALE;
}

// texto ampliado por scale alem do UI_SCALE: o carimbo da nota e o numero do
// continuar usam o mesmo glifo sem borrar
void ui_text_scaled(ALLEGRO_COLOR color, float x, float y, int flags, const char* text, float scale)
{
    ALLEGRO_TRANSFORM saved;
    ALLEGRO_TRANSFORM scaled;
    float amount = (float)UI_SCALE * scale;

    al_copy_transform(&saved, al_get_current_transform());
    al_identity_transform(&scaled);
    al_scale_transform(&scaled, amount, amount);
    al_translate_transform(&scaled, x, y);
    al_compose_transform(&scaled, &saved);
    al_use_transform(&scaled);
    al_draw_text(font, color, 0.0f, 0.0f, flags, text);
    al_use_transform(&saved);
}

int ui_line_height(void)
{
    return FONT_BOX_ROWS * UI_SCALE;
}

// altura da linha do texto ampliado por scale, do jeito que ele e desenhado:
// o carimbo da nota e o numero do continuar medem o layout por aqui (QA de 01/12)
int ui_text_scaled_height(float scale)
{
    return (int)((float)al_get_font_line_height(font) * (float)UI_SCALE * scale + 0.5f);
}

void ui_bitmap(ALLEGRO_BITMAP* bitmap, float x, float y, int flags)
{
    ALLEGRO_TRANSFORM saved;

    ui_begin_scaled(x, y, &saved);
    al_draw_bitmap(bitmap, 0.0f, 0.0f, flags);
    al_use_transform(&saved);
}

void ui_tinted_bitmap(ALLEGRO_BITMAP* bitmap, ALLEGRO_COLOR tint, float x, float y, int flags)
{
    ALLEGRO_TRANSFORM saved;

    ui_begin_scaled(x, y, &saved);
    al_draw_tinted_bitmap(bitmap, tint, 0.0f, 0.0f, flags);
    al_use_transform(&saved);
}

void ui_bitmap_region(ALLEGRO_BITMAP* bitmap, float sx, float sy, float sw, float sh,
    float x, float y, int flags)
{
    ALLEGRO_TRANSFORM saved;

    ui_begin_scaled(x, y, &saved);
    al_draw_bitmap_region(bitmap, sx, sy, sw, sh, 0.0f, 0.0f, flags);
    al_use_transform(&saved);
}

void ui_tinted_bitmap_region(ALLEGRO_BITMAP* bitmap, ALLEGRO_COLOR tint,
    float sx, float sy, float sw, float sh, float x, float y, int flags)
{
    ALLEGRO_TRANSFORM saved;

    ui_begin_scaled(x, y, &saved);
    al_draw_tinted_bitmap_region(bitmap, tint, sx, sy, sw, sh, 0.0f, 0.0f, flags);
    al_use_transform(&saved);
}

// largura e altura do bitmap como a interface desenha
int ui_bitmap_w(ALLEGRO_BITMAP* bitmap)
{
    return al_get_bitmap_width(bitmap) * UI_SCALE;
}

int ui_bitmap_h(ALLEGRO_BITMAP* bitmap)
{
    return al_get_bitmap_height(bitmap) * UI_SCALE;
}

// painel: fundo chapado e moldura de 1 px alinhada ao pixel
void draw_panel(float x, float y, float w, float h, ALLEGRO_COLOR fill, ALLEGRO_COLOR border)
{
    al_draw_filled_rectangle(x, y, x + w, y + h, fill);
    al_draw_rectangle(x + 1.0f, y + 1.0f, x + w - 1.0f, y + h - 1.0f, border, 2.0f);
}

// regua fina sob o titulo de uma tela
void draw_rule(float center_x, float y, float w, ALLEGRO_COLOR color)
{
    al_draw_line(floorf(center_x - w / 2.0f), y + 1.0f,
        floorf(center_x + w / 2.0f), y + 1.0f, color, 2.0f);
}

// 0 normal, 1 foco do teclado, 2 cursor em cima
static void draw_button(const UiButton* button, int state)
{
    ALLEGRO_COLOR border = UI_DIM;
    ALLEGRO_COLOR label = UI_DIM;

    if (state >= 1)
    {
        border = UI_AMBER;
        label = UI_TEXT;
    }

    if (state == 2)
    {
        al_draw_filled_rectangle(button->x, button->y, button->x + button->w,
            button->y + button->h, UI_HOVER);
    }

    al_draw_rectangle(button->x + 1.0f, button->y + 1.0f,
        button->x + button->w - 1.0f, button->y + button->h - 1.0f, border, 2.0f);
    ui_text(label, floorf(button->x + button->w / 2.0f),
        floorf(button->y + (button->h - (float)ui_line_height()) / 2.0f),
        ALLEGRO_ALIGN_CENTRE, button->label);
}

// ponto em pixel logico dentro do retangulo do botao
int button_hit(const UiButton* button, float x, float y)
{
    return x >= button->x && x <= button->x + button->w
        && y >= button->y && y <= button->y + button->h;
}

// botoes da tela atual: desenho e clique leem a mesma lista
const UiButton* screen_buttons(int* count)
{
    // 3.0: titulo em coluna unica (JOGAR, FICHARIO, COMO JOGAR, RECORDES,
    // OPCOES e SAIR)
    static const UiButton menu_items[] = {
        { (float)BUTTON_X, (float)MENU_Y0, (float)BUTTON_W, (float)BUTTON_H, "JOGAR" },
        { (float)BUTTON_X, (float)(MENU_Y0 + MENU_STEP), (float)BUTTON_W, (float)BUTTON_H, "FICHÁRIO" },
        { (float)BUTTON_X, (float)(MENU_Y0 + 2 * MENU_STEP), (float)BUTTON_W, (float)BUTTON_H, "COMO JOGAR" },
        { (float)BUTTON_X, (float)(MENU_Y0 + 3 * MENU_STEP), (float)BUTTON_W, (float)BUTTON_H, "RECORDES" },
        { (float)BUTTON_X, (float)(MENU_Y0 + 4 * MENU_STEP), (float)BUTTON_W, (float)BUTTON_H, "OPÇÕES" },
        { (float)BUTTON_X, (float)(MENU_Y0 + 5 * MENU_STEP), (float)BUTTON_W, (float)BUTTON_H, "SAIR" }
    };
    static const UiButton pause_items[] = {
        { (float)PAUSE_BUTTON_X0, (float)PAUSE_BUTTON_Y0, (float)PAUSE_BUTTON_W, (float)PAUSE_BUTTON_H, "CONTINUAR" },
        { (float)PAUSE_BUTTON_X1, (float)PAUSE_BUTTON_Y0, (float)PAUSE_BUTTON_W, (float)PAUSE_BUTTON_H, "COMO JOGAR" },
        { (float)PAUSE_BUTTON_X0, (float)PAUSE_BUTTON_Y1, (float)PAUSE_BUTTON_W, (float)PAUSE_BUTTON_H, "FICHÁRIO" },
        { (float)PAUSE_BUTTON_X1, (float)PAUSE_BUTTON_Y1, (float)PAUSE_BUTTON_W, (float)PAUSE_BUTTON_H, "VOLTAR AO MENU" }
    };
    // os resultados deixam a faixa de baixo livre para a caixa de dialogo
    static const UiButton results_items[] = {
        { 856.0f, 336.0f, 360.0f, 56.0f, "CONTINUAR" }
    };
    // rota pelo corpo (D8c): o botao k leva a route_option(k)
    static const UiButton route_items[] = {
        { (float)ROUTE_COL_X - 160.0f, (float)ROUTE_BUTTON_Y0, (float)BUTTON_W, (float)BUTTON_H, "VIAS AEREAS" },
        { (float)ROUTE_COL_X - 160.0f, (float)ROUTE_BUTTON_Y1, (float)BUTTON_W, (float)BUTTON_H, "PULMAO" }
    };
    static const UiButton victory_items[] = {
        { 480.0f, 600.0f, 320.0f, 56.0f, "VOLTAR AO MENU" }
    };
    static const UiButton over_items[] = {
        { 304.0f, 520.0f, 320.0f, 56.0f, "ESCOLHER CASO" },
        { 656.0f, 520.0f, 320.0f, 56.0f, "MENU" }
    };
    // cartoes de CASOS: a ordem aqui e a dos cases[]
    static const UiButton case_items[CASE_COUNT] = {
        { (float)CASE_CARD_X, (float)CASE_CARD_Y, (float)CASE_CARD_W, (float)CASE_CARD_H, "" },
        { (float)(CASE_CARD_X + CASE_CARD_STEP), (float)CASE_CARD_Y, (float)CASE_CARD_W, (float)CASE_CARD_H, "" },
        { (float)(CASE_CARD_X + 2 * CASE_CARD_STEP), (float)CASE_CARD_Y, (float)CASE_CARD_W, (float)CASE_CARD_H, "" },
        { (float)(CASE_CARD_X + 3 * CASE_CARD_STEP), (float)CASE_CARD_Y, (float)CASE_CARD_W, (float)CASE_CARD_H, "" }
    };
    static const UiButton options_items[] = {
        { 480.0f, 620.0f, 320.0f, 56.0f, "VOLTAR" }
    };
    static const UiButton codex_items[] = {
        { 1040.0f, 28.0f, 192.0f, 44.0f, "VOLTAR" }
    };
    static const UiButton continue_items[] = {
        { 304.0f, 500.0f, 320.0f, 56.0f, "CONTINUAR" },
        { 656.0f, 500.0f, 320.0f, 56.0f, "RECUSAR" }
    };

    *count = 1;

    switch (game_get_scene())
    {
        case GAME_SCENE_MENU:
            *count = 6;
            return menu_items;

        case GAME_SCENE_CASES:
            *count = CASE_COUNT;
            return case_items;

        case GAME_SCENE_OPTIONS:
            return options_items;

        case GAME_SCENE_CODEX:
            return codex_items;

        case GAME_SCENE_CONTINUE:
            *count = 2;
            return continue_items;

        case GAME_SCENE_PAUSE:
            *count = 4;
            return pause_items;

        case GAME_SCENE_RESULTS:
            return results_items;

        case GAME_SCENE_ROUTE:
            *count = 2;
            return route_items;

        case GAME_SCENE_VICTORY:
            return victory_items;

        case GAME_SCENE_GAME_OVER:
            *count = 2;
            return over_items;

        default:
            *count = 0;
            return NULL;
    }
}

// desenha os botoes da tela com foco do teclado e cursor
void draw_buttons(const UiButton* buttons, int count)
{
    float lx = to_logical_x(mouse_x);
    float ly = to_logical_y(mouse_y);
    int i;

    if (buttons == NULL)
    {
        return;
    }

    for (i = 0; i < count; i++)
    {
        int state = i == ui_focus ? 1 : 0;

        if (button_hit(&buttons[i], lx, ly))
        {
            state = 2;
        }

        draw_button(&buttons[i], state);
    }
}

// anda o foco entre os botoes da tela, dando a volta nas pontas
void ui_move_focus(int step)
{
    int count;
    const UiButton* buttons = screen_buttons(&count);

    if (buttons == NULL || count <= 1)
    {
        return;
    }

    ui_focus = (ui_focus + step + count) % count;
}

// aciona o botao da tela atual: o efeito e da cena, nao do botao
void activate_button(int index)
{
    int count;
    const UiButton* buttons = screen_buttons(&count);

    if (buttons == NULL || index < 0 || index >= count)
    {
        return;
    }

    switch (game_get_scene())
    {
        case GAME_SCENE_MENU:
            // a acao vem do rotulo, nao do lugar do botao na coluna
            if (strcmp(buttons[index].label, "JOGAR") == 0)
            {
                game_set_scene(GAME_SCENE_CASES);
                break;
            }

            if (strcmp(buttons[index].label, "FICHÁRIO") == 0)
            {
                game_set_scene(GAME_SCENE_CODEX);
                break;
            }

            // COMO JOGAR abre a cena propria, sempre na primeira pagina
            if (strcmp(buttons[index].label, "COMO JOGAR") == 0)
            {
                howto_page = 0;
                game_set_scene(GAME_SCENE_HOWTO);
                break;
            }

            // RECORDES abre o painel com as abas dos casos por cima do menu
            if (strcmp(buttons[index].label, "RECORDES") == 0)
            {
                ranking_panel_show();
                break;
            }

            if (strcmp(buttons[index].label, "OPÇÕES") == 0)
            {
                game_set_scene(GAME_SCENE_OPTIONS);
                break;
            }

            if (strcmp(buttons[index].label, "SAIR") == 0)
            {
                game_set_scene(GAME_SCENE_EXIT);
            }
            break;

        case GAME_SCENE_CASES:
            // o cartao escolhido abre a ficha e a conversa do caso
            case_open((CaseId)index);
            break;

        case GAME_SCENE_OPTIONS:
            options_leave();
            break;

        case GAME_SCENE_CODEX:
            codex_back();
            break;

        case GAME_SCENE_CONTINUE:
            if (index == 0)
            {
                continue_press();
            }
            else
            {
                continue_decline();
            }
            break;

        case GAME_SCENE_PAUSE:
            // 0 retoma, 1 como jogar, 2 fichario, 3 volta ao menu (#195)
            if (index == 1)
            {
                howto_page = 0;
                game_set_scene(GAME_SCENE_HOWTO);
                break;
            }

            if (index == 2)
            {
                game_set_scene(GAME_SCENE_CODEX);
                break;
            }

            if (index == 3)
            {
                game_set_scene(GAME_SCENE_MENU);
                break;
            }

            game_set_scene(GAME_SCENE_GAME);
            break;

        case GAME_SCENE_RESULTS:
            // a ficha do chefe e modal: o primeiro ENTER so a fecha (02/12)
            if (results_boss_sheet_open())
            {
                results_boss_sheet_dismiss();
                break;
            }

            // depois do primeiro orgao do Leo, continuar abre a rota (D8c);
            // com fases pela frente, avanca; na ultima, conclui o caso
            if (game_results_continue())
            {
                break;
            }
            else
            {
                // a alta do caso entra no progresso e libera o TB na terceira
                case_mark_won(current_case());
                progress_save();

                // so a vitoria grava (#34): o nome e pedido quando a pontuacao
                // entra no Top 10 do caso (#81)
                name_entry_active = ranking_qualifies(score);
                name_entry[0] = '\0';
                name_entry_chars = 0;
                ranking_highlight = -1;
                ranking_save_failed = false;
                game_set_scene(GAME_SCENE_VICTORY);
            }
            break;

        case GAME_SCENE_ROUTE:
            // a fase escolhida vem agora; a outra fica por ultimo (D8c)
            choose_route(route_option(index));
            start_next_phase();
            game_set_scene(GAME_SCENE_GAME);
            break;

        case GAME_SCENE_VICTORY:
            game_set_scene(GAME_SCENE_MENU);
            break;

        case GAME_SCENE_GAME_OVER:
            // 0 volta aos casos, 1 ao menu
            game_set_scene(index == 0 ? GAME_SCENE_CASES : GAME_SCENE_MENU);
            break;

        default:
            break;
    }
}

// anotacoes do diario e interludios (#222), registrados em textos-do-jogo.md §3.1
static const DialogEntry diary_entries[CARD_COUNT] =
{
    [CARD_INTERLUDE_2] =
    {
        "Enquanto isso, no hospital", 2,
        {
            {
                "A infecção no sangue de Léo cedeu. Mas, na enfermaria,",
                "ele pegou um {vírus respiratório}.",
                NULL
            },
            {
                "O Nanobô segue para as {vias aéreas} dele, onde o vírus",
                "infecta as células que forram os brônquios.",
                NULL
            }
        },
        false
    },
    [CARD_INTERLUDE_3] =
    {
        "Enquanto isso, no hospital", 3,
        {
            {
                "O vírus foi contido, mas Léo segue com as {defesas} fracas.",
                NULL,
                NULL
            },
            {
                "{Esporos de bolor}, que estão no ar,",
                "chegam ao pulmão dele.",
                NULL
            },
            {
                "O Nanobô desce até o {pulmão} para agir antes que",
                "o fungo se instale.",
                NULL
            }
        },
        false
    },
    [CARD_GRAM] =
    {
        "Coloração de Gram", 4,
        {
            {
                "Li uma bactéria até o fim. A forma não basta:",
                "existe coco <p:Gram+> e coco <r:Gram->. Quem mostra o grupo",
                "é a {coloração de Gram}, um corante de laboratório."
            },
            {
                "O corante roxo fica preso ou sai conforme a parede.",
                "<p:Gram+>: parede grossa de {peptidoglicano}, o roxo fica.",
                "<r:Gram->: parede fina e membrana externa; perde o roxo, fica rosa."
            },
            {
                "Anotado: no jogo, todas aparecem juntas no sangue para",
                "{simplificar}. A Moraxella vive nas vias respiratórias,",
                "e o Clostridium tetani entra por ferimentos."
            },
            {
                "Minhas armas são {regra do jogo}, inspiradas em antibióticos",
                "reais, como a penicilina. Na vida real há exceções:",
                "muitas cepas de S. aureus resistem à penicilina."
            }
        },
        true
    },
    [CARD_RESISTANCE] =
    {
        "Resistência e Reserva", 4,
        {
            {
                "Errei... anotado! Dei uma dose e demorei para dar a outra.",
                "Esta bactéria {resistiu}: o mesmo antibiótico não age",
                "mais nela nem nas filhas dela."
            },
            {
                "Regra do jogo: duas doses, a segunda em até 6 segundos.",
                "Na vida real, um tratamento mal feito faz {seleção}:",
                "morrem as sensíveis e sobram as que já resistiam."
            },
            {
                "As sobreviventes se multiplicam e passam a resistência",
                "para as filhas. Com antibiótico de verdade, a regra é:",
                "{siga a prescrição até o fim}."
            },
            {
                "A {Reserva} age na resistente, mas tem 2 cargas por fase.",
                "Até ela pode deixar de funcionar se for usada à toa.",
                "Vou guardar para quando precisar."
            }
        },
        true
    },
    [CARD_FLAGELLUM] =
    {
        "Flagelo", 3,
        {
            {
                "Aquele bacilo veio atrás de mim e me atacou.",
                "Ele tem {flagelo}, um chicote que gira e o faz nadar.",
                NULL
            },
            {
                "O coco não nada sozinho: ele {gruda} no tecido",
                "e fica ali, soltando toxinas que ferem as células.",
                NULL
            },
            {
                "Anotado: na natureza há {exceções}. Aqui, todo bacilo",
                "do jogo nada e todo coco gruda.",
                NULL
            }
        },
        true
    },
    [CARD_BIOFILM] =
    {
        "Biofilme", 3,
        {
            {
                "Fiquei preso numa gosma. Bactérias grudadas fazem",
                "uma camada pegajosa: o {biofilme}.",
                NULL
            },
            {
                "Dentro dele, o antibiótico {age menos}: entra devagar,",
                "e as bactérias de dentro funcionam mais devagar.",
                NULL
            },
            {
                "Regra do jogo: no biofilme a bactéria pede uma {dose} a mais,",
                "e eu ando devagar.",
                NULL
            }
        },
        true
    },
    [CARD_ENDOTOXIN] =
    {
        "Endotoxina", 3,
        {
            {
                "Ai, aquela nuvem me feriu. Ela veio de uma <r:Gram-> eliminada.",
                "A membrana externa da <r:Gram-> guarda uma {toxina}.",
                NULL
            },
            {
                "Quando a <r:Gram-> morre ou se divide, essa toxina se solta",
                "e causa {inflamação} e febre no corpo.",
                NULL
            },
            {
                "Regra do jogo: a nuvem me fere enquanto dura.",
                "Anotado: {sair da nuvem} bem rápido.",
                NULL
            }
        },
        true
    },
    [CARD_VIRUS] =
    {
        "Vírus não é célula", 4,
        {
            {
                "Um {vírus}. Ele não é célula: não tem parede,",
                "nem metabolismo, nem ribossomos próprios.",
                NULL
            },
            {
                "Ele só se multiplica {dentro de uma célula},",
                "usando os ribossomos dela.",
                NULL
            },
            {
                "{Antibiótico} não age nele: não trata gripe nem resfriado.",
                "Se gastei um tiro de antibiótico aqui, errei... anotado!",
                NULL
            },
            {
                "A <wN:Neutralização> leva {anticorpos}: eles se prendem ao vírus",
                "livre e o impedem de entrar nas células.",
                "No corpo, quem faz anticorpos são os linfócitos B."
            }
        },
        true
    },
    [CARD_CYCLE] =
    {
        "Lisogênico e lítico", 4,
        {
            {
                "Aquela célula do Léo tinha um vírus escondido dentro.",
                "{Lisogênico}: o vírus fica na célula sem destruí-la ainda.",
                NULL
            },
            {
                "{Lítico}: o vírus faz cópias, a célula se rompe",
                "e libera vírus novos, que infectam outras células.",
                NULL
            },
            {
                "O {Ataque T} destrói a célula infectada antes que ela",
                "se rompa, como faz o linfócito T no corpo.",
                "No jogo, ele custa um pouco dos vitais do Léo."
            },
            {
                "Anotado: lisogênico e lítico foram descritos em vírus de",
                "bactérias, os {bacteriófagos}. Aqui servem de comparação.",
                "Em nós, o mais parecido é o vírus da catapora, nos nervos."
            }
        },
        true
    },
    [CARD_WEAKENED] =
    {
        "Organismo enfraquecido", 3,
        {
            {
                "Estes {esporos} são de Aspergillus, um bolor comum no ar.",
                "A maioria das pessoas respira esporos e não adoece.",
                NULL
            },
            {
                "Fungos {oportunistas} se instalam com mais facilidade",
                "em quem está com a defesa enfraquecida.",
                "O risco vem da defesa fraca, não de respirar mais esporos."
            },
            {
                "O Léo está com a {defesa} fraca. Regra do jogo: aqui,",
                "defesa mais fraca aparece como mais esporos no chão.",
                NULL
            }
        },
        true
    },
    [CARD_FUNGUS] =
    {
        "Fungo", 4,
        {
            {
                "Um fungo. Ele tem núcleo, como as células do Léo:",
                "é um {eucarionte}, bem diferente de uma bactéria.",
                NULL
            },
            {
                "A parede dele é de {quitina}, não de peptidoglicano.",
                "Antibiótico de bactéria não tem alvo nele.",
                "Se gastei antibiótico aqui, errei... anotado!"
            },
            {
                "A membrana dele tem {ergosterol}; a nossa tem colesterol.",
                "Essa diferença é o alvo de muitos antifúngicos.",
                NULL
            },
            {
                "A {Perfuração} se inspira na anfotericina B: ela se prende",
                "ao ergosterol e abre poros na membrana do fungo.",
                "Esse remédio de verdade também pode fazer mal ao paciente."
            }
        },
        true
    },
    // rota pelo corpo (D8c): vias aereas depois do pulmao
    [CARD_INTERLUDE_2_LATE] =
    {
        "Enquanto isso, no hospital", 2,
        {
            {
                "O {fungo} foi contido, mas, na enfermaria, Léo pegou um",
                "{vírus respiratório}.",
                NULL
            },
            {
                "O Nanobô segue para as {vias aéreas} dele, onde o vírus",
                "infecta as células que forram os brônquios.",
                NULL
            }
        },
        false
    },
    // rota pelo corpo (D8c): pulmao logo depois do sangue
    [CARD_INTERLUDE_3_EARLY] =
    {
        "Enquanto isso, no hospital", 3,
        {
            {
                "A infecção no sangue cedeu, mas Léo ficou com as {defesas} fracas.",
                NULL,
                NULL
            },
            {
                "{Esporos de bolor}, que estão no ar,",
                "chegam ao pulmão dele.",
                NULL
            },
            {
                "O Nanobô desce até o {pulmão} para agir antes que",
                "o fungo se instale.",
                NULL
            }
        },
        false
    }
};

// estado da caixa da fila de cards e a entrada que ela mostra
DialogState card_dialog;
ConceptCard card_dialog_entry = CARD_NONE;
// caractere que so marca o texto e nao e desenhado: {termo}, [tecla] e o fim
// da marca de cor <c:...>
static bool is_mark_char(char c)
{
    return c == '{' || c == '}' || c == '[' || c == ']' || c == '>';
}


// marca de cor <c:texto> (27/11): devolve os bytes de "<c:" (codigo de 1 ou
// 2 letras) ou 0 se ali nao comeca uma marca
static int color_mark_length(const char* c)
{
    int code = 0;

    if (*c != '<')
    {
        return 0;
    }

    while (code < 2 && c[1 + code] != '\0' && c[1 + code] != ':')
    {
        code = code + 1;
    }

    if (code == 0 || c[1 + code] != ':')
    {
        return 0;
    }

    return code + 2;
}

static ALLEGRO_COLOR color_mark_color(const char* c)
{
    if (c[1] == 'p')
    {
        return UI_PURPLE;
    }
    if (c[1] == 'r')
    {
        return UI_PINK;
    }
    if (c[1] == 'g')
    {
        return UI_GREEN;
    }
    if (c[1] == 'x')
    {
        return UI_RED;
    }

    switch (c[2])
    {
    case 'R':
        return laser_color(LASER_GRAM_POSITIVE);
    case 'D':
        return laser_color(LASER_GRAM_NEGATIVE);
    case 'S':
        return laser_color(LASER_RESERVE);
    case 'N':
        return laser_color(LASER_NEUTRALIZE);
    case 'T':
        return laser_color(LASER_LYSE);
    default:
        return laser_color(LASER_PERFORATE);
    }
}

// caracteres que aparecem na tela: conta por letra utf-8 e pula chaves,
// colchetes e as marcas de cor
static int dialog_visible_chars(const char* line)
{
    int count = 0;
    const unsigned char* c = (const unsigned char*)line;

    if (line == NULL)
    {
        return 0;
    }

    for (; *c != '\0'; c++)
    {
        int skip = color_mark_length((const char*)c);

        if (skip > 0)
        {
            c = c + skip - 1;
            continue;
        }

        if (!is_mark_char(*c) && (*c & 0xC0) != 0x80)
        {
            count = count + 1;
        }
    }

    return count;
}

// abre a caixa na pagina 1 com a contagem de letras de cada pagina
void dialog_open_entry(DialogState* d, const DialogEntry* e)
{
    int chars[DIALOG_MAX_PAGES] = { 0, 0, 0, 0 };
    int page;
    int line;

    for (page = 0; page < e->pages && page < DIALOG_MAX_PAGES; page++)
    {
        for (line = 0; line < 3; line++)
        {
            chars[page] = chars[page] + dialog_visible_chars(e->lines[page][line]);
        }
    }

    dialog_open(d, e->pages, chars);
}

// a entrada pendente mudou (nova, a seguinte da fila ou nenhuma): a caixa recomeca
void sync_card_dialog()
{
    ConceptCard card = pending_card();

    if (card == card_dialog_entry)
    {
        return;
    }

    card_dialog_entry = card;

    if (card != CARD_NONE)
    {
        dialog_open_entry(&card_dialog, &diary_entries[card]);
    }
}

// enter, espaco ou clique: completa, vira a pagina ou fecha a entrada
void press_card_dialog()
{
    sync_card_dialog();

    if (card_dialog_entry == CARD_NONE)
    {
        return;
    }

    dialog_press(&card_dialog);

    if (!card_dialog.open)
    {
        dismiss_card();
        sync_card_dialog();
    }
}

// esc fecha a entrada inteira; a seguinte da fila abre do inicio
void skip_card_dialog()
{
    // esc duplo nao pode fechar a entrada seguinte antes de ler
    if (card_dialog_entry != CARD_NONE && card_dialog.page_age < DIALOG_DEBOUNCE)
    {
        return;
    }

    dismiss_card();
    sync_card_dialog();
}

// diario do menu (D8f): a lista das anotacoes lidas e, aberta uma delas, a
// mesma caixa de dialogo da fase; o jogo e a pausa nao sao tocados
bool diary_panel_open = false;
static int diary_sel = 0;
static bool diary_reading = false;
static DialogState diary_dialog;
static DialogEntry diary_shown;
static char diary_shown_header[96];

// cards desbloqueados na ordem do enum; devolve quantos
static int diary_rows(ConceptCard rows[CARD_COUNT])
{
    int count = 0;
    int c;

    for (c = 0; c < CARD_COUNT; c++)
    {
        if (diary_unlocked((ConceptCard)c))
        {
            rows[count] = (ConceptCard)c;
            count = count + 1;
        }
    }

    return count;
}

// interludio: os quatro tem o mesmo cabecalho
static bool diary_is_interlude(ConceptCard card)
{
    return card == CARD_INTERLUDE_2 || card == CARD_INTERLUDE_3
        || card == CARD_INTERLUDE_2_LATE || card == CARD_INTERLUDE_3_EARLY;
}

// titulo na lista: o tema da anotacao; os interludios levam o que contam e a
// ordem em que a fase foi jogada, para nao ficarem iguais
static const char* diary_row_title(ConceptCard card)
{
    switch (card)
    {
        case CARD_INTERLUDE_2:
            return "Enquanto isso, no hospital · vírus, fase 2";
        case CARD_INTERLUDE_3:
            return "Enquanto isso, no hospital · fungo, fase 3";
        case CARD_INTERLUDE_2_LATE:
            return "Enquanto isso, no hospital · vírus, fase 3";
        case CARD_INTERLUDE_3_EARLY:
            return "Enquanto isso, no hospital · fungo, fase 2";
        default:
            return diary_entries[card].header;
    }
}

void diary_panel_show(void)
{
    diary_panel_open = true;
    diary_reading = false;
    diary_sel = 0;
}

void diary_panel_move(int step)
{
    ConceptCard rows[CARD_COUNT];
    int count = diary_rows(rows);

    if (diary_reading || count == 0)
    {
        return;
    }

    diary_sel = (diary_sel + step + count) % count;
}

// abre a anotacao escolhida na caixa; as paginas e o fim seguem o dialog_press
static void diary_open_row(ConceptCard card)
{
    diary_shown = diary_entries[card];

    // a anotacao leva o tema depois do nome do diario; o interludio fica como e
    if (!diary_is_interlude(card))
    {
        snprintf(diary_shown_header, sizeof(diary_shown_header), "Nanobô · Diário · %s",
            diary_entries[card].header);
        diary_shown.header = diary_shown_header;
    }

    dialog_open_entry(&diary_dialog, &diary_shown);
    diary_reading = true;
}

// enter ou espaco: abre a anotacao escolhida ou, lendo, completa e vira a pagina
void diary_panel_enter(void)
{
    ConceptCard rows[CARD_COUNT];
    int count = diary_rows(rows);

    if (diary_reading)
    {
        dialog_press(&diary_dialog);

        if (!diary_dialog.open)
        {
            diary_reading = false;
        }

        return;
    }

    if (count == 0)
    {
        diary_panel_open = false;
        return;
    }

    if (diary_sel >= count)
    {
        diary_sel = count - 1;
    }

    diary_open_row(rows[diary_sel]);
}

// esc fecha a leitura e, na lista, o painel
void diary_panel_back(void)
{
    if (diary_reading)
    {
        diary_reading = false;
    }
    else
    {
        diary_panel_open = false;
    }
}

// clique: lendo, avanca a caixa; na lista, abre a linha ou fecha fora do painel
void diary_panel_click(float lx, float ly)
{
    ConceptCard rows[CARD_COUNT];
    int count = diary_rows(rows);
    int line = (int)((ly - (float)DIARY_LINE_Y0) / (float)DIARY_LINE_STEP);

    if (diary_reading)
    {
        diary_panel_enter();
        return;
    }

    if (ly >= (float)DIARY_LINE_Y0 && line >= 0 && line < count
        && ly <= (float)(DIARY_LINE_Y0 + line * DIARY_LINE_STEP + DIARY_LINE_H)
        && lx >= (float)DIARY_PANEL_X && lx <= (float)(DIARY_PANEL_X + DIARY_PANEL_W))
    {
        diary_sel = line;
        diary_open_row(rows[line]);
    }
    else if (lx < (float)DIARY_PANEL_X || lx > (float)(DIARY_PANEL_X + DIARY_PANEL_W)
        || ly < (float)DIARY_PANEL_Y || ly > (float)(DIARY_PANEL_Y + DIARY_PANEL_H))
    {
        diary_panel_open = false;
    }
}

// as letras da caixa aparecem aos poucos, como na fase
void diary_panel_tick(float dt)
{
    if (diary_reading)
    {
        dialog_tick(&diary_dialog, dt);
    }
}

// painel do diario por cima do menu e, lendo, a caixa por cima do painel
void draw_diary_panel(void)
{
    ConceptCard rows[CARD_COUNT];
    int count = diary_rows(rows);
    float x = (float)DIARY_PANEL_X;
    float w = (float)DIARY_PANEL_W;
    int i;

    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H, UI_VEIL(0.85f));
    draw_panel(x, (float)DIARY_PANEL_Y, w, (float)DIARY_PANEL_H, UI_INK, UI_FRAME);
    ui_text(UI_AMBER, x + w / 2.0f, (float)DIARY_PANEL_Y + 16.0f, ALLEGRO_ALIGN_CENTRE, "Diário");

    if (count == 0)
    {
        ui_text(UI_DIM, x + w / 2.0f, (float)(DIARY_PANEL_Y + DIARY_PANEL_H / 2), ALLEGRO_ALIGN_CENTRE,
            "nenhuma anotação ainda");
        draw_marked_text_aligned(x + w / 2.0f, (float)(DIARY_PANEL_Y + DIARY_PANEL_H - 40), UI_DIM,
            ALLEGRO_ALIGN_CENTRE, "[enter] ou [esc] fecha");
        return;
    }

    for (i = 0; i < count; i++)
    {
        float top = (float)(DIARY_LINE_Y0 + i * DIARY_LINE_STEP);
        bool on = i == diary_sel;

        al_draw_filled_rectangle(x + 16.0f, top, x + w - 16.0f, top + (float)DIARY_LINE_H,
            on ? UI_HOVER : UI_PANEL);
        al_draw_rectangle(x + 17.0f, top + 1.0f, x + w - 17.0f, top + (float)DIARY_LINE_H - 1.0f,
            on ? UI_AMBER : UI_FRAME, 2.0f);
        ui_text(on ? UI_AMBER : UI_TEXT, x + 32.0f, top + 4.0f, 0, diary_row_title(rows[i]));
    }

    draw_marked_text_aligned(x + w / 2.0f, (float)(DIARY_PANEL_Y + DIARY_PANEL_H - 40), UI_DIM,
        ALLEGRO_ALIGN_CENTRE, "[setas] escolhem · [enter] abre · [esc] fecha");

    if (diary_reading)
    {
        draw_dialog(&diary_shown, &diary_dialog);
    }
}

// cor com o alfa multiplicado (o blender do allegro usa alfa pre-multiplicado)
ALLEGRO_COLOR faded_color(ALLEGRO_COLOR color, float alpha)
{
    float r, g, b, a;

    al_unmap_rgba_f(color, &r, &g, &b, &a);
    return al_map_rgba_f(r * alpha, g * alpha, b * alpha, a * alpha);
}

// tampa de tecla: nome em ciano numa caixa de 28 px com borda ciano e fundo
// de tinta, KEY_CAP_PAD de folga de cada lado; devolve a largura ocupada.
// exportada para o HUD desenhar a tecla do Pulso (raia ui1, 02/12)
float ui_key_cap(float x, float y, const char* name, float alpha)
{
    float w = (float)(ui_text_width(name) + 2 * KEY_CAP_PAD);

    // 28 px de altura: a borda nao encosta nas letras nem nos acentos e cedilhas
    al_draw_filled_rectangle(x, y - 6.0f, x + w, y + 22.0f, faded_color(UI_INK, alpha));
    al_draw_rectangle(x + 1.0f, y - 5.0f, x + w - 1.0f, y + 21.0f, faded_color(UI_KEY, alpha), 2.0f);
    ui_text(faded_color(UI_KEY, alpha), x + (float)KEY_CAP_PAD, y, 0, name);

    return w;
}

// uma linha com no maximo budget letras; o termo entre chaves sai em ambar,
// a tecla entre colchetes sai em tampa de tecla, os dois com o alfa da cor
// base, a marca <c:texto> na cor do codigo (color_mark_color) com o mesmo alfa,
// e o resto na cor base
static int draw_dialog_line(const char* line, float x, float y, ALLEGRO_COLOR base, int budget)
{
    char segment[192];
    int length = 0;
    bool term = false;
    bool key = false;
    bool span = false;
    const char* c;
    float r, g, b, a;
    ALLEGRO_COLOR term_color;
    ALLEGRO_COLOR span_color;

    al_unmap_rgba_f(base, &r, &g, &b, &a);
    term_color = faded_color(UI_AMBER, a);
    span_color = base;

    for (c = line; *c != '\0'; c++)
    {
        bool lead = (*c & 0xC0) != 0x80;
        int color_mark = color_mark_length(c);
        bool mark = is_mark_char(*c) || color_mark > 0;

        if (mark || (lead && budget == 0))
        {
            segment[length] = '\0';

            if (key)
            {
                // tecla pela metade na maquina de escrever: a caixa cresce com o texto
                if (length > 0)
                {
                    x = x + ui_key_cap(x, y, segment, a);
                }
            }
            else
            {
                ui_text(term ? term_color : (span ? span_color : base), x, y, 0, segment);
                x = x + (float)ui_text_width(segment);
            }
            length = 0;

            if (!mark)
            {
                return 0;
            }

            if (color_mark > 0)
            {
                // a marca de cor comeca: pula "<c:" inteiro
                span = true;
                span_color = faded_color(color_mark_color(c), a);
                c = c + color_mark - 1;
            }
            else if (*c == '>')
            {
                span = false;
            }
            else if (*c == '{' || *c == '}')
            {
                term = *c == '{';
            }
            else
            {
                key = *c == '[';
            }
            continue;
        }

        if (lead)
        {
            budget = budget - 1;
        }

        if (length < (int)sizeof(segment) - 1)
        {
            segment[length] = *c;
            length = length + 1;
        }
    }

    segment[length] = '\0';

    if (key)
    {
        if (length > 0)
        {
            ui_key_cap(x, y, segment, a);
        }
    }
    else
    {
        ui_text(term ? term_color : (span ? span_color : base), x, y, 0, segment);
    }

    return budget;
}

// linha inteira com {termo} em ambar, [tecla] em tampa e <c:texto> na cor do codigo
// (aviso de objetivo, como jogar, rodapes)
void draw_marked_text(float x, float y, ALLEGRO_COLOR base, const char* text)
{
    if (text == NULL)
    {
        return;
    }

    draw_dialog_line(text, x, y, base, dialog_visible_chars(text));
}

// largura em px da linha sem chaves, colchetes e marcas de cor, com a folga
// de cada tampa de tecla
int marked_text_width(const char* text)
{
    char plain[192];
    int length = 0;
    int caps = 0;
    const char* c;

    if (text == NULL)
    {
        return 0;
    }

    for (c = text; *c != '\0' && length < (int)sizeof(plain) - 1; c++)
    {
        int skip = color_mark_length(c);

        if (skip > 0)
        {
            c = c + skip - 1;
            continue;
        }

        if (*c == '[')
        {
            caps = caps + 1;
        }

        if (!is_mark_char(*c))
        {
            plain[length] = *c;
            length = length + 1;
        }
    }

    plain[length] = '\0';
    return ui_text_width(plain) + caps * 2 * KEY_CAP_PAD;
}

// linha marcada alinhada como o al_draw_text (centro ou direita em x)
void draw_marked_text_aligned(float x, float y, ALLEGRO_COLOR base, int flags, const char* text)
{
    float w = (float)marked_text_width(text);

    if (flags & ALLEGRO_ALIGN_CENTRE)
    {
        x = floorf(x - w / 2.0f);
    }
    else if (flags & ALLEGRO_ALIGN_RIGHT)
    {
        x = x - w;
    }

    draw_marked_text(x, y, base, text);
}

// rotulo do selo k da fase atual (PR-01..PR-09), na ordem do seal_achieved:
// fungos, depois virus, depois bacterias; o aviso e os resultados leem daqui
const char* seal_label(int k)
{
    static const char* bacteria_seals[SEAL_COUNT] = {
        "sem resistência",
        "nenhuma célula perdida",
        "<wS:Reserva> intacta"
    };
    static const char* virus_seals[SEAL_COUNT] = {
        "nenhuma célula rompida",
        "anticorpo só em vírus",
        "sem nova infecção"
    };
    static const char* fungus_seals[SEAL_COUNT] = {
        "só <wF:Perfuração> no fungo",
        "bolor sem esporos",
        "células intactas"
    };

    if (k < 0 || k >= SEAL_COUNT)
    {
        return "";
    }

    if (phase_has_fungi())
    {
        return fungus_seals[k];
    }

    if (phase_has_viruses())
    {
        return virus_seals[k];
    }

    return bacteria_seals[k];
}

// idade da pagina desde que ficou completa (natural ou por toque): o triangulo pisca daqui
static float dialog_complete_age(const DialogEntry* e, const DialogState* d)
{
    static const DialogEntry* last_entry = NULL;
    static int last_page = -1;
    static float complete_at = -1.0f;
    float natural = (float)d->page_chars[d->page] / DIALOG_CHARS_PER_SECOND;

    if (e != last_entry || d->page != last_page || d->page_age < complete_at)
    {
        last_entry = e;
        last_page = d->page;
        complete_at = -1.0f;
    }

    if (complete_at < 0.0f)
    {
        complete_at = fminf(d->page_age, natural);
    }

    return d->page_age - complete_at;
}

// caixa sobre a fase parada: veu, retrato, cabecalho, linhas que aparecem
// letra a letra e o rodape com n/N, o triangulo ou o fechar
void draw_dialog(const DialogEntry* e, const DialogState* d)
{
    int budget = (int)d->shown;
    int line;
    char counter[16];
    float right = (float)(DIALOG_X + DIALOG_W - DIALOG_PAD);
    float footer_y = (float)(DIALOG_Y + DIALOG_H - DIALOG_PAD - HUD_FONT_H);

    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H,
        UI_VEIL(0.6f));
    draw_panel((float)DIALOG_X, (float)DIALOG_Y, (float)DIALOG_W, (float)DIALOG_H, UI_INK, UI_AMBER);

    // retrato: o Nanobo na anotacao ou o paciente do caso na ficha da abertura
    if (e->portrait && nanobo)
    {
        float px = (float)(DIALOG_X + DIALOG_PAD);
        float py = (float)(DIALOG_Y + DIALOG_PAD);

        draw_panel(px - 2.0f, py - 2.0f, (float)(PLAYER_FRAME * UI_SCALE) + 4.0f, (float)(PLAYER_FRAME * UI_SCALE) + 4.0f,
            UI_PANEL, UI_FRAME);
        ui_bitmap_region(nanobo, 0.0f, (float)(PLAYER_FACING_DOWN * PLAYER_FRAME),
            (float)PLAYER_FRAME, (float)PLAYER_FRAME, px, py, 0);
    }
    else if (e->patient_portrait)
    {
        // ficha dos casos 2 a 4: o retrato do paciente que estava sem margem
        // nenhuma no canto da caixa (QA de 01/12)
        ALLEGRO_BITMAP* patient = case_portrait(current_case());
        float px = (float)(DIALOG_X + DIALOG_PAD);
        float py = (float)(DIALOG_Y + DIALOG_PAD);
        float size = (float)(PLAYER_FRAME * UI_SCALE);

        if (patient != NULL)
        {
            draw_panel(px - 2.0f, py - 2.0f, size + 4.0f, size + 4.0f, UI_PANEL, UI_FRAME);
            al_draw_scaled_bitmap(patient, 0.0f, 0.0f,
                (float)al_get_bitmap_width(patient), (float)al_get_bitmap_height(patient),
                px, py, size, size, 0);
        }
    }

    ui_text(UI_DIM, (float)DIALOG_TEXT_X, (float)(DIALOG_Y + DIALOG_PAD), 0, e->header);

    for (line = 0; line < 3 && budget > 0; line++)
    {
        const char* text = e->lines[d->page][line];

        if (text == NULL)
        {
            break;
        }

        budget = draw_dialog_line(text, (float)DIALOG_TEXT_X,
            (float)(DIALOG_Y + DIALOG_PAD + DIALOG_LINE_H * (line + 1)), UI_TEXT, budget);
    }

    snprintf(counter, sizeof(counter), "%d/%d", d->page + 1, d->pages);
    ui_text(UI_DIM, right, footer_y, ALLEGRO_ALIGN_RIGHT, counter);

    if (!dialog_page_complete(d))
    {
        return;
    }

    // a ultima pagina fecha; as outras piscam o triangulo a cada 0,5 s
    if (dialog_last_page(d))
    {
        ui_text(UI_AMBER, right - 64.0f, footer_y, ALLEGRO_ALIGN_RIGHT, "fechar");
    }
    else if (fmodf(dialog_complete_age(e, d), 1.0f) < 0.5f)
    {
        float tx = right - 80.0f;

        al_draw_filled_triangle(tx, footer_y + 2.0f, tx + 16.0f, footer_y + 2.0f,
            tx + 8.0f, footer_y + 14.0f, UI_AMBER);
    }
}

// ---------------------------------------------------------------
// mapa do orgao (02/12): miniaturas reais das salas, uma por escala
// ---------------------------------------------------------------

#define MAP_CACHE_SLOTS 2
#define MAP_ICON_CELL 16
#define MAP_ICON_SMALL 8
#define MAP_VALVE_RED al_map_rgb(214, 96, 96)
#define MAP_VALVE_BLUE al_map_rgb(96, 168, 224)

typedef struct
{
    ALLEGRO_COLOR wall;
    ALLEGRO_COLOR floor;
} MapTone;

typedef struct
{
    ALLEGRO_BITMAP* bitmap;
    int phase;
    int scale;
    int width;
    int height;
    unsigned long long signature;
} MapCache;

static MapCache map_caches[MAP_CACHE_SLOTS];

// cor de parede e de chao de cada orgao, na ordem de current_phase()
static MapTone map_tone(int phase)
{
    MapTone tone;

    switch (phase)
    {
    case 1:
        tone.wall = al_map_rgb(214, 150, 162);
        tone.floor = al_map_rgb(36, 17, 24);
        break;
    case 2:
        tone.wall = al_map_rgb(214, 178, 148);
        tone.floor = al_map_rgb(36, 25, 17);
        break;
    case 3:
        tone.wall = al_map_rgb(185, 138, 90);
        tone.floor = al_map_rgb(33, 20, 9);
        break;
    case 4:
        tone.wall = al_map_rgb(192, 122, 90);
        tone.floor = al_map_rgb(42, 18, 12);
        break;
    case 5:
    case 8:
        tone.wall = al_map_rgb(201, 138, 150);
        tone.floor = al_map_rgb(42, 18, 24);
        break;
    case 6:
        tone.wall = al_map_rgb(159, 176, 188);
        tone.floor = al_map_rgb(20, 30, 38);
        break;
    case 7:
        tone.wall = al_map_rgb(176, 120, 80);
        tone.floor = al_map_rgb(36, 20, 12);
        break;
    case 9:
        tone.wall = al_map_rgb(159, 176, 188);
        tone.floor = al_map_rgb(20, 30, 38);
        break;
    default:
        tone.wall = al_map_rgb(198, 106, 106);
        tone.floor = al_map_rgb(43, 15, 20);
        break;
    }

    return tone;
}

static int map_slot(int scale)
{
    return scale > 1 ? 1 : 0;
}

static int map_gap(int scale)
{
    return scale > 1 ? 12 : 4;
}

int organ_map_width(int scale)
{
    return LEVEL_GRID_W * ROOM_COLS * scale + (LEVEL_GRID_W - 1) * map_gap(scale);
}

int organ_map_height(int scale)
{
    return LEVEL_GRID_H * ROOM_ROWS * scale + (LEVEL_GRID_H - 1) * map_gap(scale);
}

// sala ja revelada: visitada ou vizinha de uma visitada (na grade 4x3)
static bool map_room_known(int room)
{
    const RoomDef* def = level_room(room);
    int i;

    if (def == NULL)
    {
        return false;
    }

    if (level_room_visited(room))
    {
        return true;
    }

    for (i = 0; i < level_room_count(); i++)
    {
        const RoomDef* other = level_room(i);
        int dx;
        int dy;

        if (other == NULL || !level_room_visited(i))
        {
            continue;
        }

        dx = def->gx - other->gx;
        dy = def->gy - other->gy;

        if (abs(dx) + abs(dy) == 1)
        {
            return true;
        }
    }

    return false;
}

// coluna do tipo da sala na folha icones_mapa.png; -1 sem icone
static int map_icon_column(RoomType type)
{
    switch (type)
    {
    case ROOM_ENTRY:
        return 0;
    case ROOM_PUZZLE:
        return 1;
    case ROOM_REST:
        return 2;
    case ROOM_ITEM:
    case ROOM_REWARD:
        return 3;
    case ROOM_BOSS:
        return 4;
    default:
        return -1;
    }
}

// icone do tipo centrado em (cx, cy); 8 px vem da linha de baixo da folha
void draw_room_icon(RoomType type, float cx, float cy, int size)
{
    int column = map_icon_column(type);
    float sx;
    float sy;

    if (map_icons == NULL || column < 0)
    {
        return;
    }

    if (size == MAP_ICON_SMALL)
    {
        sx = (float)(column * MAP_ICON_SMALL);
        sy = (float)MAP_ICON_CELL;
    }
    else
    {
        size = MAP_ICON_CELL;
        sx = (float)(column * MAP_ICON_CELL);
        sy = 0.0f;
    }

    // o icone de 16 vai em 2x, como a arte 1x do resto da interface; o de 8 do
    // minimapa fica em 1x para caber na sala de 40x20 (QA de 02/12)
    if (size == MAP_ICON_CELL)
    {
        al_draw_scaled_bitmap(map_icons, sx, sy, (float)size, (float)size,
            floorf(cx - (float)size), floorf(cy - (float)size),
            2.0f * (float)size, 2.0f * (float)size, 0);
        return;
    }

    al_draw_bitmap_region(map_icons, sx, sy, (float)size, (float)size,
        floorf(cx - (float)size / 2.0f), floorf(cy - (float)size / 2.0f), 0);
}

// assinatura barata do que muda a miniatura: orgao, salas, estado e portas
static unsigned long long map_signature(void)
{
    unsigned long long hash = 1469598103934665603ULL;
    int rooms = level_room_count();
    int i;

    hash ^= (unsigned long long)current_phase();
    hash *= 1099511628211ULL;
    hash ^= (unsigned long long)rooms;
    hash *= 1099511628211ULL;

    for (i = 0; i < rooms; i++)
    {
        const RoomDef* def = level_room(i);
        unsigned long long flags;
        int row;
        int col;

        if (def == NULL)
        {
            continue;
        }

        flags = (level_room_visited(i) ? 1ULL : 0ULL)
            | (level_room_contained(i) ? 2ULL : 0ULL)
            | (level_room_locked(i) ? 4ULL : 0ULL);
        hash ^= flags + (unsigned long long)i * 8ULL;
        hash *= 1099511628211ULL;

        for (row = 0; row < ROOM_ROWS; row++)
        {
            for (col = 0; col < ROOM_COLS; col++)
            {
                if (def->grid[row][col] != 'D')
                {
                    continue;
                }

                hash ^= (unsigned long long)(row * ROOM_COLS + col);
                hash *= 1099511628211ULL;
                hash ^= level_door_open(i, row, col) ? 1ULL : 0ULL;
                hash *= 1099511628211ULL;
            }
        }
    }

    return hash;
}

// desenha cada sala uma vez no bitmap do cache; so o estado muda o resultado
static void map_cache_build(MapCache* cache, int scale, unsigned long long signature)
{
    ALLEGRO_BITMAP* previous;
    ALLEGRO_BITMAP* bitmap;
    ALLEGRO_TRANSFORM saved;
    ALLEGRO_TRANSFORM identity;
    MapTone tone;
    int rooms = level_room_count();
    int gap = map_gap(scale);
    int phase = current_phase() - 1;
    int width = organ_map_width(scale);
    int height = organ_map_height(scale);
    int i;

    if (cache->bitmap != NULL)
    {
        al_destroy_bitmap(cache->bitmap);
        cache->bitmap = NULL;
    }

    cache->phase = phase;
    cache->scale = scale;
    cache->width = width;
    cache->height = height;
    cache->signature = signature;

    if (rooms <= 0)
    {
        return;
    }

    if (phase < 0 || phase >= PHASE_COUNT)
    {
        phase = 0;
    }

    bitmap = al_create_bitmap(width, height);

    if (bitmap == NULL)
    {
        return;
    }

    tone = map_tone(phase);
    previous = al_get_target_bitmap();
    al_copy_transform(&saved, al_get_current_transform());
    al_identity_transform(&identity);
    al_use_transform(&identity);
    al_set_target_bitmap(bitmap);
    al_clear_to_color(al_map_rgba(0, 0, 0, 0));

    for (i = 0; i < rooms; i++)
    {
        const RoomDef* def = level_room(i);
        int bx;
        int by;
        int row;

        if (def == NULL)
        {
            continue;
        }

        bx = def->gx * (ROOM_COLS * scale + gap);
        by = def->gy * (ROOM_ROWS * scale + gap);

        for (row = 0; row < ROOM_ROWS; row++)
        {
            int col;

            for (col = 0; col < ROOM_COLS; col++)
            {
                char tile = def->grid[row][col];
                ALLEGRO_COLOR color = tone.floor;

                if (tile == '#')
                {
                    color = tone.wall;
                }
                else if (tile == 'D')
                {
                    color = level_door_open(i, row, col) ? UI_AMBER : UI_RED;
                }
                else if (tile == 'A' || tile == 'V')
                {
                    color = MAP_VALVE_RED;
                }
                else if (tile == 'S')
                {
                    // o 'S' da sala de puzzle e a estacao de coloracao, nao
                    // uma valvula: no mapa ele aparece em ambar (02/12)
                    color = level_puzzle_instruction(i) != NULL ? UI_AMBER : MAP_VALVE_BLUE;
                }

                al_draw_filled_rectangle((float)(bx + col * scale),
                    (float)(by + row * scale), (float)(bx + (col + 1) * scale),
                    (float)(by + (row + 1) * scale), color);
            }
        }

        // moldura de 1 tile da sala, mesmo quando a grade nao fecha a borda
        al_draw_rectangle((float)bx + 0.5f, (float)by + 0.5f,
            (float)(bx + ROOM_COLS * scale) - 0.5f,
            (float)(by + ROOM_ROWS * scale) - 0.5f, tone.wall, 1.0f);
    }

    al_set_target_bitmap(previous);
    al_use_transform(&saved);
    cache->bitmap = bitmap;
}

// cache da escala pedida, refeito quando o orgao ou o estado das salas muda
static MapCache* map_cache_ready(int scale)
{
    MapCache* cache = &map_caches[map_slot(scale)];
    unsigned long long signature = map_signature();
    int phase = current_phase() - 1;

    if (level_room_count() <= 0)
    {
        if (cache->bitmap != NULL)
        {
            al_destroy_bitmap(cache->bitmap);
            cache->bitmap = NULL;
        }

        return NULL;
    }

    if (cache->bitmap == NULL || cache->phase != phase || cache->scale != scale
        || cache->signature != signature)
    {
        map_cache_build(cache, scale, signature);
    }

    return cache->bitmap != NULL ? cache : NULL;
}

// mapa do orgao: miniatura das visitadas, contorno das vizinhas e a nevoa no
// resto; (x, y) e o canto de cima da area do mapa, sem margem
void draw_organ_map(float x, float y, int scale, bool big)
{
    MapCache* cache = map_cache_ready(scale);
    int current = level_current_room();
    int rooms = level_room_count();
    int gap = map_gap(scale);
    int icon = big ? MAP_ICON_CELL : MAP_ICON_SMALL;
    float pulse = 0.6f + 0.4f * (float)(0.5 + 0.5 * cos(al_get_time() * 2.0 * ALLEGRO_PI));
    int i;

    if (cache == NULL)
    {
        return;
    }

    for (i = 0; i < rooms; i++)
    {
        const RoomDef* def = level_room(i);
        bool visited;
        bool known;
        float bx;
        float by;
        float bw;
        float bh;

        if (def == NULL)
        {
            continue;
        }

        visited = level_room_visited(i) || i == current;

        if (!visited && !map_room_known(i))
        {
            continue;
        }

        known = visited || map_room_known(i);
        bx = x + (float)def->gx * (float)(ROOM_COLS * scale + gap);
        by = y + (float)def->gy * (float)(ROOM_ROWS * scale + gap);
        bw = (float)(ROOM_COLS * scale);
        bh = (float)(ROOM_ROWS * scale);

        if (visited)
        {
            float sx = (float)def->gx * (float)(ROOM_COLS * scale + gap);
            float sy = (float)def->gy * (float)(ROOM_ROWS * scale + gap);

            al_draw_bitmap_region(cache->bitmap, sx, sy, bw, bh, bx, by, 0);
        }
        else if (known)
        {
            al_draw_rectangle(bx + 0.5f, by + 0.5f, bx + bw - 0.5f, by + bh - 0.5f,
                faded_color(UI_DIM, 0.55f), 1.0f);
        }

        draw_room_icon(def->type, bx + bw / 2.0f, by + bh / 2.0f, icon);

        if (big && visited)
        {
            if (level_room_locked(i))
            {
                al_draw_rectangle(bx + 1.0f, by + 1.0f, bx + bw - 1.0f, by + bh - 1.0f,
                    UI_RED, 2.0f);
            }

            if (level_room_contained(i))
            {
                float cx = bx + bw - 14.0f;
                float cy = by + 8.0f;

                al_draw_line(cx, cy, cx + 4.0f, cy + 4.0f, UI_GREEN, 2.0f);
                al_draw_line(cx + 4.0f, cy + 4.0f, cx + 10.0f, cy - 4.0f, UI_GREEN, 2.0f);
            }
        }

        if (i == current)
        {
            float inset = big ? 1.0f : 0.0f;

            al_draw_rectangle(bx - inset, by - inset, bx + bw + inset, by + bh + inset,
                faded_color(UI_AMBER, pulse), big ? 2.0f : 1.0f);
        }
    }

    if (current >= 0 && current < rooms)
    {
        const RoomDef* def = level_room(current);

        if (def != NULL)
        {
            float bx = x + (float)def->gx * (float)(ROOM_COLS * scale + gap);
            float by = y + (float)def->gy * (float)(ROOM_ROWS * scale + gap);
            float bw = (float)(ROOM_COLS * scale);
            float bh = (float)(ROOM_ROWS * scale);
            float px = bx + (player.x - level_room_origin_x(current)) / (float)TILE * (float)scale;
            float py = by + (player.y - level_room_origin_y(current)) / (float)TILE * (float)scale;

            if (px < bx + 1.0f)
            {
                px = bx + 1.0f;
            }

            if (px > bx + bw - 1.0f)
            {
                px = bx + bw - 1.0f;
            }

            if (py < by + 1.0f)
            {
                py = by + 1.0f;
            }

            if (py > by + bh - 1.0f)
            {
                py = by + bh - 1.0f;
            }

            if (big && nanobo_icon != NULL)
            {
                al_draw_scaled_bitmap(nanobo_icon, 0.0f, 0.0f, 16.0f, 16.0f,
                    floorf(px) - 16.0f, floorf(py) - 16.0f, 32.0f, 32.0f, 0);
            }
            else
            {
                al_draw_filled_rectangle(px - 1.0f, py - 1.0f, px + 1.0f, py + 1.0f,
                    UI_CYAN);
            }
        }
    }
}

// libera os dois caches do mapa (organ muda e o main fecha o jogo)
void organ_map_free(void)
{
    int i;

    for (i = 0; i < MAP_CACHE_SLOTS; i++)
    {
        if (map_caches[i].bitmap != NULL)
        {
            al_destroy_bitmap(map_caches[i].bitmap);
        }

        memset(&map_caches[i], 0, sizeof(map_caches[i]));
    }
}

// card pendente da fila na caixa de dialogo
void draw_concept_card()
{
    DialogEntry shown;
    char header[96];

    sync_card_dialog();

    if (card_dialog_entry == CARD_NONE)
    {
        return;
    }

    shown = diary_entries[card_dialog_entry];

    // a anotacao leva o numero do conceito, o mesmo do fichario (QA de 02/12);
    // o interludio fica sem numero
    if (card_note_number(card_dialog_entry) > 0 && card_concept_number(card_dialog_entry) > 0)
    {
        snprintf(header, sizeof(header), "Nanobô · Anotação %d · %s",
            card_concept_number(card_dialog_entry), diary_entries[card_dialog_entry].header);
        shown.header = header;
    }

    draw_dialog(&shown, &card_dialog);
}
