// telas fora da fase: menu, abertura, pausa, como jogar, resultados, ranking, vitoria e game over
#define _USE_MATH_DEFINES
#include "ui.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../core/options.h"
#include "../gameplay/boss.h"
#include "../gameplay/items.h"
#include "../gameplay/level.h"
#include "../gameplay/score.h"
#include "dialogue.h"

// ---------------------------------------------------------------
// apoio das telas 3.0: casos, retratos opcionais e texto quebrado
// ---------------------------------------------------------------

// o orgao de cada caso em uma linha curta (a ficha, os cartoes e a abertura)
static const char* case_organ_text(CaseId c)
{
    switch (c)
    {
        case CASE_LEO:
            return "sangue · vias aéreas · pulmão · intestino";
        case CASE_MALARIA:
            return "malária";
        case CASE_CHAGAS:
            return "doença de Chagas";
        case CASE_TB:
            return "tuberculose";
        default:
            return "";
    }
}

// retrato do paciente de cada caso; os quatro retratos sao assets obrigatorios
// (a ficha da abertura e o cartao de CASOS usam este mesmo retrato)
ALLEGRO_BITMAP* case_portrait(CaseId c)
{
    switch (c)
    {
        case CASE_LEO:
            return portrait_leo;
        case CASE_MALARIA:
            return portrait_paciente2;
        case CASE_CHAGAS:
            return portrait_paciente3;
        case CASE_TB:
            return portrait_paciente4;
        default:
            return portrait_medica;
    }
}

// desenha o retrato 64x64 em size x size
static void draw_portrait(ALLEGRO_BITMAP* bitmap, float x, float y, float size)
{
    if (bitmap == NULL)
    {
        return;
    }

    al_draw_scaled_bitmap(bitmap, 0.0f, 0.0f,
        (float)al_get_bitmap_width(bitmap), (float)al_get_bitmap_height(bitmap),
        x, y, size, size, 0);
}

// texto centrado em cx, quebrado por palavra na largura max_w; devolve o y
// depois da ultima linha (mede com ui_text_width, que conta acento certo)
static float draw_wrapped_centered(float cx, float y, float max_w, float line_h,
    ALLEGRO_COLOR color, const char* text)
{
    char line[256];
    char word[128];
    size_t used = 0;
    size_t i = 0;

    line[0] = '\0';

    while (text[i] != '\0')
    {
        size_t start = i;
        size_t len;

        while (text[i] != '\0' && text[i] != ' ')
        {
            i++;
        }

        len = i - start;

        if (len >= sizeof(word))
        {
            len = sizeof(word) - 1;
        }

        memcpy(word, text + start, len);
        word[len] = '\0';

        if (used > 0 && (float)ui_text_width(line) + (float)ui_text_width(" ")
            + (float)ui_text_width(word) > max_w)
        {
            ui_text(color, cx, y, ALLEGRO_ALIGN_CENTRE, line);
            y = y + line_h;
            line[0] = '\0';
            used = 0;
        }

        if (used > 0)
        {
            strcat_s(line, sizeof(line), " ");
            used++;
        }

        strcat_s(line, sizeof(line), word);
        used += len;

        while (text[i] == ' ')
        {
            i++;
        }
    }

    if (line[0] != '\0')
    {
        ui_text(color, cx, y, ALLEGRO_ALIGN_CENTRE, line);
        y = y + line_h;
    }

    return y;
}

// texto quebrado por palavra, alinhado a esquerda; a primeira linha pode
// comecar em first_x (o nome do falante) e as seguintes voltam para x. devolve
// o y depois da ultima linha; com draw falso serve para medir a altura antes
// de decidir se o texto precisa de rolagem (ficha do 02/12)
static float wrap_text_span(float first_x, float x, float y, float max_w,
    float line_h, ALLEGRO_COLOR color, const char* text, bool draw)
{
    char line[256];
    char word[128];
    size_t used = 0;
    size_t i = 0;
    float left = first_x;
    float edge = x + max_w;

    line[0] = '\0';

    while (text[i] != '\0')
    {
        size_t start = i;
        size_t len;

        while (text[i] != '\0' && text[i] != ' ')
        {
            i++;
        }

        len = i - start;

        if (len >= sizeof(word))
        {
            len = sizeof(word) - 1;
        }

        memcpy(word, text + start, len);
        word[len] = '\0';

        if (used > 0 && (float)ui_text_width(line) + (float)ui_text_width(" ")
            + (float)ui_text_width(word) > edge - left)
        {
            if (draw)
            {
                ui_text(color, left, y, 0, line);
            }

            y = y + line_h;
            line[0] = '\0';
            used = 0;
            left = x;
        }

        if (used > 0)
        {
            strcat_s(line, sizeof(line), " ");
            used++;
        }

        strcat_s(line, sizeof(line), word);
        used += len;

        while (text[i] == ' ')
        {
            i++;
        }
    }

    if (line[0] != '\0')
    {
        if (draw)
        {
            ui_text(color, left, y, 0, line);
        }

        y = y + line_h;
    }

    return y;
}

// texto alinhado a esquerda, sem recuo na primeira linha
static float wrap_left_text(float x, float y, float max_w, float line_h,
    ALLEGRO_COLOR color, const char* text, bool draw)
{
    return wrap_text_span(x, x, y, max_w, line_h, color, text, draw);
}

// letra do carimbo da nota do orgao
static const char* rank_letter(Rank rank)
{
    switch (rank)
    {
        case RANK_S:
            return "S";
        case RANK_A:
            return "A";
        case RANK_B:
            return "B";
        default:
            return "C";
    }
}

// cor do carimbo da nota
static ALLEGRO_COLOR rank_color(Rank rank)
{
    switch (rank)
    {
        case RANK_S:
            return UI_GREEN;
        case RANK_A:
            return UI_AMBER;
        case RANK_B:
            return UI_CYAN;
        default:
            return UI_DIM;
    }
}

// nome de cada arma no fichario e nas telas
static const char* laser_name(Laser laser)
{
    switch (laser)
    {
        case LASER_GRAM_POSITIVE:
            return "Ruptura";
        case LASER_GRAM_NEGATIVE:
            return "Dissolução";
        case LASER_RESERVE:
            return "Reserva";
        case LASER_NEUTRALIZE:
            return "Neutralização";
        case LASER_LYSE:
            return "Ataque T";
        case LASER_PERFORATE:
            return "Perfuração";
        case LASER_SCALPEL:
            return "Bisturi";
        case LASER_NARROW:
            return "Espectro estreito";
        case LASER_SCHIZONTICIDE:
            return "Esquizonticida";
        case LASER_RADICAL:
            return "Cura radical";
        case LASER_TRYPANOCIDE:
            return "Tripanocida";
        case LASER_COMBINED:
            return "Combinado";
        default:
            return "";
    }
}

// ---------------------------------------------------------------
// menu inicial (3.0): logo, Nanobo animado e a coluna de botoes
// ---------------------------------------------------------------
static void draw_ranking_panel(float x, float y, float w, int highlight, bool in_menu);
static void ranking_panel_tabs(float x, float y, float w);


void draw_menu()
{
    int count;

    const UiButton* buttons = screen_buttons(&count);

    // tempo real: o menu nao tem match_time
    double now = al_get_time();

    /* Fundo: vaso sanguineo com hemacias deslizando para a esquerda */
    if (menu_background)
    {
        ui_bitmap(menu_background, 0.0f, 0.0f, 0);
    }

    if (menu_cells)
    {
        float offset = (float)fmod(now * 16.0, (double)SCREEN_W);

        ui_bitmap(menu_cells, -offset, 0.0f, 0);
        ui_bitmap(menu_cells, (float)SCREEN_W - offset, 0.0f, 0);
    }

    /* Titulo */
    if (title_bitmap)
    {
        int tw = al_get_bitmap_width(title_bitmap);
        int th = al_get_bitmap_height(title_bitmap);

        al_draw_scaled_bitmap(
            title_bitmap,
            0.0f,
            0.0f,
            (float)tw,
            (float)th,
            floorf(
                ((float)SCREEN_W -
                    (float)(tw * TITLE_SCALE)) / 2.0f
            ),
            40.0f,
            (float)(tw * TITLE_SCALE),
            (float)(th * TITLE_SCALE),
            0
        );

        // Nanobo animado, flutuando a direita do titulo
        if (nanobo)
        {
            float title_right = floorf(((float)SCREEN_W + (float)(tw * TITLE_SCALE)) / 2.0f);
            int frame = (int)(now / 0.22) % 4;
            float float_y = 4.0f * (float)sin(2.0 * ALLEGRO_PI * now / 2.0);

            ui_bitmap_region(nanobo, (float)(frame * PLAYER_FRAME),
                (float)(PLAYER_FACING_DOWN * PLAYER_FRAME),
                (float)PLAYER_FRAME, (float)PLAYER_FRAME,
                title_right + 48.0f, 40.0f + float_y, 0);
        }
    }

    ui_text(UI_DIM,
        SCREEN_W / 2,
        104,
        ALLEGRO_ALIGN_CENTRE,
        "DEFENDA O ORGANISMO"
    );

    // a coluna de botoes: JOGAR abre os casos, RECORDES e painel, SAIR encerra
    draw_buttons(buttons, count);

    if (!ranking_panel_open)
    {
        draw_marked_text_aligned(SCREEN_W / 2, 570, UI_DIM, ALLEGRO_ALIGN_CENTRE,
            "[setas] escolhem · [enter] confirma");
        draw_marked_text_aligned(SCREEN_W / 2, 602, UI_DIM, ALLEGRO_ALIGN_CENTRE,
            "uma partida é um caso, do começo ao fim");
    }

    draw_marked_text_aligned(SCREEN_W - HUD_MARGIN, 672, UI_DIM, ALLEGRO_ALIGN_RIGHT,
        "[F11] tela cheia");

    // painel do Top 10 por cima do menu, com as abas dos casos
    if (ranking_panel_open)
    {
        al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H,
            UI_VEIL(0.85f));
        draw_ranking_panel(354.0f, 96.0f, 572.0f, -1, true);
        draw_marked_text_aligned(SCREEN_W / 2, 540, UI_DIM, ALLEGRO_ALIGN_CENTRE,
            "[setas] trocam o caso · [enter] ou [esc] fecha");
    }

    // o diario antigo nao tem mais botao; o painel fica para tras se aberto
    if (diary_panel_open)
    {
        draw_diary_panel();
    }
}

// ---------------------------------------------------------------
// CASOS (3.0): um cartao por paciente, com retrato, orgaos e recorde
// ---------------------------------------------------------------

static int case_best_score[CASE_COUNT];
static bool case_best_loaded = false;

// o recorde de cada caso e lido uma vez ao entrar na tela; o ranking volta ao
// caso da partida no fim, para nao gravar no arquivo errado
void cases_enter(void)
{
    int i;

    for (i = 0; i < CASE_COUNT; i++)
    {
        ranking_select_case((CaseId)i);
        case_best_score[i] = hi_score();
    }

    ranking_select_case(current_case());
    case_best_loaded = true;

    if (current_case() >= CASE_LEO && current_case() < CASE_COUNT)
    {
        ui_focus = (int)current_case();
    }
}

static ALLEGRO_COLOR case_color(CaseId c)
{
    switch (c)
    {
        case CASE_LEO:
            return UI_PINK;
        case CASE_MALARIA:
            return UI_AMBER;
        case CASE_CHAGAS:
            return UI_GREEN;
        case CASE_TB:
            return UI_PURPLE;
        default:
            return UI_DIM;
    }
}

// cadeado desenhado com retangulos e um arco: sem fonte de simbolo
static void draw_lock(float x, float y, ALLEGRO_COLOR color)
{
    al_draw_filled_rectangle(x, y + 16.0f, x + 40.0f, y + 48.0f, color);
    al_draw_arc(x + 20.0f, y + 16.0f, 14.0f, ALLEGRO_PI, ALLEGRO_PI, color, 5.0f);
}

static void draw_case_card(int index, const UiButton* button, bool focused)
{
    CaseId c = (CaseId)index;
    const CaseInfo* info = &cases[c];
    bool locked = !case_unlocked(c);
    bool hover = button_hit(button, to_logical_x(mouse_x), to_logical_y(mouse_y));
    ALLEGRO_COLOR accent = case_color(c);
    ALLEGRO_COLOR border = focused || hover ? UI_AMBER : UI_FRAME;
    float x = button->x;
    float y = button->y;
    float cx = x + button->w / 2.0f;
    float ty;
    char line[96];

    draw_panel(x, y, button->w, button->h, UI_INK, border);

    draw_portrait(case_portrait(c), x + 76.0f, y + 16.0f,
        (float)(PORTRAIT_PX * UI_SCALE));

    // nome quebrado em ate duas linhas e a idade logo abaixo
    ty = draw_wrapped_centered(cx, y + 156.0f, 240.0f, 24.0f, UI_TEXT, info->patient);
    snprintf(line, sizeof(line), "%d anos", info->age);
    ui_text(UI_DIM, cx, ty, ALLEGRO_ALIGN_CENTRE, line);
    ty = ty + 26.0f;

    if (info->city[0] != '\0')
    {
        ty = draw_wrapped_centered(cx, ty, 240.0f, 22.0f, UI_DIM, info->city);
    }

    ty = ty + 8.0f;
    ty = draw_wrapped_centered(cx, ty, 240.0f, 22.0f, accent, case_organ_text(c));

    if (locked)
    {
        al_draw_filled_rectangle(x + 2.0f, y + 2.0f, x + button->w - 2.0f,
            y + button->h - 2.0f, UI_VEIL(0.55f));
        draw_lock(x + button->w - 56.0f, y + 16.0f, UI_DIM);
        draw_wrapped_centered(cx, y + 354.0f, 240.0f, 22.0f, UI_TEXT,
            "vença os 3 casos");
    }
    else if (case_best_loaded && case_best_score[index] > 0)
    {
        snprintf(line, sizeof(line), "melhor: %d", case_best_score[index]);
        ui_text(UI_AMBER, cx, y + 344.0f, ALLEGRO_ALIGN_CENTRE, line);
    }
    else
    {
        ui_text(UI_DIM, cx, y + 344.0f, ALLEGRO_ALIGN_CENTRE, "sem recorde ainda");
    }
}

void draw_cases(void)
{
    int count;
    const UiButton* buttons = screen_buttons(&count);
    int i;

    if (hospital_opening)
    {
        ui_bitmap(hospital_opening, 0.0f, 0.0f, 0);
    }
    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H,
        UI_VEIL(200.0f / 255.0f));

    ui_text(UI_TEXT, SCREEN_W / 2, 28, ALLEGRO_ALIGN_CENTRE, "CASOS");
    ui_text(UI_DIM, SCREEN_W / 2, 62, ALLEGRO_ALIGN_CENTRE, "escolha o paciente");
    draw_rule((float)SCREEN_W / 2, 92.0f, 400.0f, UI_FRAME);

    for (i = 0; i < count; i++)
    {
        draw_case_card(i, &buttons[i], ui_focus == i);
    }

    draw_marked_text_aligned(SCREEN_W / 2, 592, UI_DIM, ALLEGRO_ALIGN_CENTRE,
        "[setas] escolhem · [enter] abre a ficha · [esc] volta");
    draw_marked_text_aligned(SCREEN_W / 2, 624, UI_DIM, ALLEGRO_ALIGN_CENTRE,
        "os casos 1 a 3 estão abertos; o 4 abre com os três vencidos");
}

void case_open(CaseId c)
{
    char id[64];

    if (c < CASE_LEO || c >= CASE_COUNT || !case_unlocked(c))
    {
        return;
    }

    start_case(c);

    snprintf(id, sizeof(id), "abertura_%s", cases[c].key);
    conversation_open(id);

    start_opening();
    game_set_scene(GAME_SCENE_BRIEFING);
}

// ---------------------------------------------------------------
// OPCOES (3.0): 7 linhas, setas mudam e esc grava; a roda de armas entrou em
// 02/12 com as duas linhas do fim
// ---------------------------------------------------------------

static int options_focus = 0;

// a tela tem 7 linhas desde a roda de armas (02/12); o passo do layout (64)
// nao cabe no painel, entao ela usa 56 px
#define OPTIONS_ROWS 7
#define OPTIONS_ROW_SPACING 56.0f

void options_enter(void)
{
    options_focus = 0;
    // a tela tem foco proprio nas linhas; o botao VOLTAR nao nasce aceso
    ui_focus = -1;
}

static void options_row_rect(int row, float* x, float* y, float* w, float* h)
{
    *x = (float)OPTIONS_PANEL_X + 24.0f;
    *y = (float)OPTIONS_ROW_Y0 + (float)row * OPTIONS_ROW_SPACING;
    *w = (float)OPTIONS_PANEL_W - 48.0f;
    *h = 48.0f;
}

void options_move(int step)
{
    options_focus = (options_focus + step + OPTIONS_ROWS) % OPTIONS_ROWS;
}

void options_adjust(int step)
{
    if (step == 0)
    {
        return;
    }

    switch (options_focus)
    {
        case 0:
            options.music_volume = options.music_volume + step * 10;
            options.music_volume = options.music_volume < 0 ? 0
                : (options.music_volume > 100 ? 100 : options.music_volume);
            break;

        case 1:
            options.sfx_volume = options.sfx_volume + step * 10;
            options.sfx_volume = options.sfx_volume < 0 ? 0
                : (options.sfx_volume > 100 ? 100 : options.sfx_volume);
            break;

        case 2:
            options.fullscreen = step > 0;
            break;

        case 3:
            options.reduced_shake = step > 0;
            break;

        // roda de armas (02/12): segurar ou alternar, e desacelerar ou pausar
        case 5:
            options.wheel_toggle = step > 0;
            break;

        case 6:
            options.wheel_pause = step > 0;
            break;

        default:
            options.text_speed = options.text_speed + step;
            options.text_speed = options.text_speed < 0 ? 0
                : (options.text_speed > 2 ? 2 : options.text_speed);
            break;
    }
}

bool options_click(float x, float y)
{
    int row;

    for (row = 0; row < OPTIONS_ROWS; row++)
    {
        float rx;
        float ry;
        float rw;
        float rh;

        options_row_rect(row, &rx, &ry, &rw, &rh);

        if (x >= rx && x <= rx + rw && y >= ry && y <= ry + rh)
        {
            options_focus = row;
            options_adjust(x < rx + rw / 2.0f ? -1 : 1);
            return true;
        }
    }

    return false;
}

void options_leave(void)
{
    // a tela grava ao sair; o som do menu ja usa o volume novo no proximo quadro
    options_save();
    game_set_scene(GAME_SCENE_MENU);
}

void draw_options(void)
{
    static const char* labels[OPTIONS_ROWS] = {
        "Música",
        "Efeitos",
        "Tela cheia",
        "Tremor de tela",
        "Velocidade do texto",
        "Roda de armas",
        "Tempo na roda"
    };
    char value[32];
    int count;
    const UiButton* buttons = screen_buttons(&count);
    int row;

    if (menu_background)
    {
        ui_bitmap(menu_background, 0.0f, 0.0f, 0);
    }
    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H,
        UI_VEIL(190.0f / 255.0f));

    ui_text(UI_TEXT, SCREEN_W / 2, 32, ALLEGRO_ALIGN_CENTRE, "OPÇÕES");
    draw_rule((float)SCREEN_W / 2, 64.0f, 400.0f, UI_FRAME);

    draw_panel((float)OPTIONS_PANEL_X, (float)OPTIONS_PANEL_Y, (float)OPTIONS_PANEL_W,
        (float)OPTIONS_PANEL_H, UI_INK, UI_FRAME);

    for (row = 0; row < OPTIONS_ROWS; row++)
    {
        float rx;
        float ry;
        float rw;
        float rh;
        bool focused;
        ALLEGRO_COLOR color;

        options_row_rect(row, &rx, &ry, &rw, &rh);
        focused = options_focus == row;
        color = focused ? UI_TEXT : UI_DIM;

        if (focused)
        {
            al_draw_filled_rectangle(rx, ry, rx + rw, ry + rh, UI_HOVER);
            al_draw_rectangle(rx + 1.0f, ry + 1.0f, rx + rw - 1.0f, ry + rh - 1.0f,
                UI_AMBER, 2.0f);
        }

        if (options_focus == row)
        {
            al_draw_filled_rectangle(rx - 12.0f, ry + 16.0f, rx - 4.0f, ry + 32.0f,
                UI_AMBER);
        }

        ui_text(color, rx + 16.0f, ry + 16.0f, 0, labels[row]);

        if (row == 0)
        {
            snprintf(value, sizeof(value), "%d%%", options.music_volume);
        }
        else if (row == 1)
        {
            snprintf(value, sizeof(value), "%d%%", options.sfx_volume);
        }
        else if (row == 2)
        {
            snprintf(value, sizeof(value), "%s", options.fullscreen ? "ligada" : "desligada");
        }
        else if (row == 3)
        {
            snprintf(value, sizeof(value), "%s", options.reduced_shake ? "reduzido" : "ligado");
        }
        else if (row == 5)
        {
            // a linha documenta o custo do alternar: o toque deixa de voltar
            snprintf(value, sizeof(value), "%s", options.wheel_toggle
                ? "alternar: sem volta-rápida" : "segurar: toque volta");
        }
        else if (row == 6)
        {
            snprintf(value, sizeof(value), "%s", options.wheel_pause ? "pausar" : "desacelerar");
        }
        else
        {
            static const char* speeds[3] = { "lenta", "normal", "rápida" };
            int speed = options.text_speed;

            if (speed < 0 || speed > 2)
            {
                speed = 1;
            }

            snprintf(value, sizeof(value), "%s", speeds[speed]);
        }

        ui_text(color, rx + rw - 16.0f, ry + 16.0f, ALLEGRO_ALIGN_RIGHT, value);
    }

    draw_marked_text_aligned(SCREEN_W / 2, 584, UI_DIM, ALLEGRO_ALIGN_CENTRE,
        "setas esquerda e direita ajustam · cima e baixo escolhem · [esc] volta e salva");

    draw_buttons(buttons, count);
}

// ---------------------------------------------------------------
// FICHARIO (3.0): abas Agentes, Armas e Conversas
// ---------------------------------------------------------------

#define CODEX_TABS 3
#define CODEX_LIST_MAX 64
#define CODEX_VISIBLE_ROWS 15

static int codex_tab_index = 0;
static int codex_row[CODEX_TABS] = { 0, 0, 0 };

// rolagem do texto da ficha, por aba (02/12); o total e medido no desenho e
// limita a rolagem para nao passar do fim
#define CODEX_SCROLL_STEP 72.0f
static float codex_scroll_y[CODEX_TABS] = { 0.0f, 0.0f, 0.0f };
static float codex_scroll_max = 0.0f;
// estado do teclado e da roda da ficha, zerado a cada entrada na cena
static bool codex_pgup_held = false;
static bool codex_pgdn_held = false;
static bool codex_wheel_ready = false;
static int codex_wheel_last = 0;

// ids da conversa na ordem ouvida, sem as armas (o mesmo arquivo guarda as
// duas coisas): a aba Conversas lista so o que conversation_find conhece
static const char* codex_conversation_id(int index)
{
    int seen = 0;
    int i;

    if (index < 0)
    {
        return NULL;
    }

    for (i = 0; i < codex_heard_count(); i++)
    {
        const char* id = codex_heard_id(i);

        if (id == NULL || conversation_find(id) == NULL)
        {
            continue;
        }

        if (seen == index)
        {
            return id;
        }

        seen++;
    }

    return NULL;
}

static int codex_conversation_count(void)
{
    int count = 0;
    int i;

    for (i = 0; i < codex_heard_count(); i++)
    {
        const char* id = codex_heard_id(i);

        if (id != NULL && conversation_find(id) != NULL)
        {
            count++;
        }
    }

    return count;
}

// nome e cor do falante: os mesmos da caixa de dialogo (dialogue.c)
static const char* codex_speaker_name(int speaker)
{
    if (speaker == (int)SPEAKER_DOCTOR)
    {
        return "Dra. Helena Prado";
    }

    if (speaker == (int)SPEAKER_PATIENT)
    {
        return "Paciente";
    }

    return "Nanobô";
}

static ALLEGRO_COLOR codex_speaker_color(int speaker)
{
    if (speaker == (int)SPEAKER_DOCTOR)
    {
        return UI_AMBER;
    }

    if (speaker == (int)SPEAKER_PATIENT)
    {
        return UI_GREEN;
    }

    return UI_CYAN;
}

// lista dos agentes: os textos do codex.c quando existirem; senao as especies
// das fases atuais, para a tela ja mostrar as silhuetas (Task 14 escreve os textos)
static int collect_agents(const char** names, int max)
{
    int found = 0;
    int n = codex_agent_count();
    int i;

    if (n > 0)
    {
        for (i = 0; i < n && found < max; i++)
        {
            const char* name = codex_agent_name(i);

            if (name != NULL)
            {
                names[found] = name;
                found++;
            }
        }

        return found;
    }

    for (i = 0; i < PHASE_COUNT; i++)
    {
        int m;

        for (m = 0; m < phases[i].count; m++)
        {
            const char* name = phases[i].members[m].name;
            int k;
            bool seen = false;

            if (name == NULL)
            {
                continue;
            }

            for (k = 0; k < found; k++)
            {
                if (strcmp(names[k], name) == 0)
                {
                    seen = true;
                }
            }

            if (!seen && found < max)
            {
                names[found] = name;
                found++;
            }
        }
    }

    return found;
}

static int codex_list_count(void)
{
    const char* names[CODEX_LIST_MAX];

    if (codex_tab_index == 0)
    {
        return collect_agents(names, CODEX_LIST_MAX);
    }

    if (codex_tab_index == 1)
    {
        return 12;
    }

    return codex_conversation_count();
}

void codex_enter(void)
{
    codex_tab_index = 0;
    codex_row[0] = 0;
    codex_row[1] = 0;
    codex_row[2] = 0;
    codex_scroll_y[0] = 0.0f;
    codex_scroll_y[1] = 0.0f;
    codex_scroll_y[2] = 0.0f;
    codex_scroll_max = 0.0f;
    codex_pgup_held = false;
    codex_pgdn_held = false;
    codex_wheel_ready = false;
    // a lista e as abas tem foco proprio; o botao VOLTAR nao nasce aceso
    ui_focus = -1;
}

void codex_tab(int step)
{
    codex_tab_index = (codex_tab_index + step + CODEX_TABS) % CODEX_TABS;
    codex_scroll_y[codex_tab_index] = 0.0f;
}

void codex_move(int step)
{
    int count = codex_list_count();

    if (count <= 0)
    {
        return;
    }

    codex_row[codex_tab_index] = (codex_row[codex_tab_index] + step + count) % count;
    codex_scroll_y[codex_tab_index] = 0.0f;
}

void codex_press(void)
{
    // a conversa agora e lida no proprio painel (02/12): o ENTER nao reabre
    // mais a caixa de dialogo
}

void codex_back(void)
{
    game_set_scene(game_codex_origin());
}

static void codex_tab_rect(int tab, float* x, float* y, float* w, float* h)
{
    *x = 48.0f + (float)tab * 200.0f;
    *y = 80.0f;
    *w = 184.0f;
    *h = 44.0f;
}

bool codex_click(float x, float y)
{
    int tab;
    int count;
    int top;
    int row;

    for (tab = 0; tab < CODEX_TABS; tab++)
    {
        float tx;
        float ty;
        float tw;
        float th;

        codex_tab_rect(tab, &tx, &ty, &tw, &th);

        if (x >= tx && x <= tx + tw && y >= ty && y <= ty + th)
        {
            codex_tab_index = tab;
            codex_scroll_y[tab] = 0.0f;
            return true;
        }
    }

    count = codex_list_count();
    top = codex_row[codex_tab_index] - (CODEX_VISIBLE_ROWS - 1);
    top = top < 0 ? 0 : top;

    for (row = 0; row < CODEX_VISIBLE_ROWS && top + row < count; row++)
    {
        float ry = (float)CODEX_PANEL_Y + 16.0f + (float)row * (float)CODEX_ROW_STEP;

        if (x >= 64.0f && x <= 464.0f && y >= ry && y <= ry + (float)CODEX_ROW_STEP)
        {
            codex_row[codex_tab_index] = top + row;
            codex_scroll_y[codex_tab_index] = 0.0f;
            return true;
        }
    }

    return false;
}

// bitmap da arte de cada chave do fichario: a mesma peca que o world.c desenha
// (bacteria cinza tingida pelo Gram, celulas, parasitas, fungos e chefes)
static ALLEGRO_BITMAP* codex_portrait(const char* name)
{
    if (name == NULL)
    {
        return NULL;
    }

    if (strcmp(name, "Staphylococcus aureus") == 0)
    {
        return coccus_grey[0];
    }

    if (strcmp(name, "Streptococcus pyogenes") == 0)
    {
        return coccus_grey[1];
    }

    if (strcmp(name, "Clostridium tetani") == 0)
    {
        return bacillus_grey[0];
    }

    if (strcmp(name, "Escherichia coli") == 0)
    {
        return bacillus_grey[0];
    }

    if (strcmp(name, "Moraxella catarrhalis") == 0)
    {
        return coccus_grey[0];
    }

    if (strcmp(name, "Pseudomonas aeruginosa") == 0)
    {
        return bacillus_grey[1];
    }

    if (strcmp(name, "Célula endotelial") == 0)
    {
        return cell_sprite;
    }

    if (strcmp(name, "VSR") == 0)
    {
        return virus_sprite;
    }

    if (strcmp(name, "Célula epitelial") == 0)
    {
        return cell_sprite_b;
    }

    if (strcmp(name, "Levedura (Cryptococcus)") == 0)
    {
        return yeast_sprite[0];
    }

    if (strcmp(name, "Bolor (Aspergillus)") == 0)
    {
        return mold_sprite;
    }

    if (strcmp(name, "Célula alveolar") == 0)
    {
        return cell_sprite;
    }

    if (strcmp(name, "Microbiota do intestino") == 0)
    {
        return bacillus_grey[0];
    }

    if (strcmp(name, "Macrófago") == 0)
    {
        return macrophage_sprite[0];
    }

    if (strcmp(name, "Clostridioides difficile") == 0)
    {
        return bacillus_grey[0];
    }

    if (strcmp(name, "Esporo de C. difficile") == 0)
    {
        return spore_sprite;
    }

    if (strcmp(name, "Merozoíto") == 0)
    {
        return plasmodium_sprite[0];
    }

    if (strcmp(name, "Hemácia") == 0)
    {
        return infected_cell_sprite;
    }

    if (strcmp(name, "Tripomastigota") == 0)
    {
        return trypanosoma_sprite[0];
    }

    if (strcmp(name, "Ninho de amastigotas") == 0)
    {
        return boss_sprites[BOSS_AMASTIGOTE_NEST];
    }

    if (strcmp(name, "Bacilo de Koch") == 0)
    {
        return mycobacterium_sprite[0];
    }

    if (strcmp(name, "Esporo de bolor") == 0)
    {
        return spore_sprite;
    }

    if (strcmp(name, "Hepatócito") == 0)
    {
        return cell_sprite_b;
    }

    if (strcmp(name, "Célula do músculo") == 0)
    {
        return cell_sprite;
    }

    if (strcmp(name, "Célula intestinal") == 0)
    {
        return cell_sprite_b;
    }

    if (strcmp(name, "Esporozoíto") == 0)
    {
        return plasmodium_sprite[1];
    }

    if (strcmp(name, "Esquizonte") == 0)
    {
        return plasmodium_sprite[0];
    }

    if (strcmp(name, "Hipnozoíto") == 0)
    {
        return plasmodium_sprite[1];
    }

    if (strcmp(name, "Gametócito") == 0)
    {
        return gametocyte_sprite;
    }

    if (strcmp(name, "Amastigota") == 0)
    {
        return trypanosoma_sprite[1];
    }

    if (strcmp(name, "Macrófago infectado") == 0)
    {
        return infected_macrophage_sprite;
    }

    if (strcmp(name, "Bacilo MDR") == 0)
    {
        return mycobacterium_sprite[0];
    }

    if (strcmp(name, "BAAR") == 0)
    {
        return mycobacterium_sprite[1];
    }

    if (strcmp(name, "MDR e adesão") == 0)
    {
        return mycobacterium_sprite[0];
    }

    if (strcmp(name, "Sinal de Romaña") == 0)
    {
        return trypanosoma_sprite[0];
    }

    if (strcmp(name, "Complexo de Ghon") == 0)
    {
        return mycobacterium_sprite[0];
    }

    if (strcmp(name, "Vegetação da endocardite") == 0)
    {
        return boss_sprites[BOSS_VEGETATION];
    }

    if (strcmp(name, "Sincício do VSR") == 0)
    {
        return boss_sprites[BOSS_SYNCYTIUM];
    }

    if (strcmp(name, "Colônia de Aspergillus") == 0)
    {
        return boss_sprites[BOSS_ASPERGILLUS];
    }

    if (strcmp(name, "Pseudomembrana do C. difficile") == 0)
    {
        return boss_sprites[BOSS_PSEUDOMEMBRANE];
    }

    if (strcmp(name, "Esquizonte da malária") == 0)
    {
        return boss_sprites[BOSS_SCHIZONT];
    }

    if (strcmp(name, "Granuloma da tuberculose") == 0)
    {
        return boss_sprites[BOSS_GRANULOMA];
    }

    if (strcmp(name, "Merossomo") == 0)
    {
        return boss_sprites[BOSS_MEROSOME];
    }

    if (strcmp(name, "Chagoma de inoculação") == 0)
    {
        return boss_sprites[BOSS_CHAGOMA];
    }

    if (strcmp(name, "Linfonodo caseoso") == 0)
    {
        return boss_sprites[BOSS_CASEOUS_NODE];
    }

    if (strcmp(name, "Célula da pele") == 0)
    {
        return cell_sprite_b;
    }

    if (strcmp(name, "êmbolo") == 0)
    {
        return amastigote_nest_sprite;
    }

    return NULL;
}

// tingimento do retrato: o Gram como no mundo e o MDR mais escuro (02/12)
static ALLEGRO_COLOR codex_portrait_tint(const char* name)
{
    if (name == NULL)
    {
        return al_map_rgb_f(1.0f, 1.0f, 1.0f);
    }

    if (strcmp(name, "Staphylococcus aureus") == 0
        || strcmp(name, "Streptococcus pyogenes") == 0
        || strcmp(name, "Clostridium tetani") == 0
        || strcmp(name, "Clostridioides difficile") == 0)
    {
        return GRAM_POS_TINT;
    }

    if (strcmp(name, "Escherichia coli") == 0
        || strcmp(name, "Moraxella catarrhalis") == 0
        || strcmp(name, "Pseudomonas aeruginosa") == 0)
    {
        return GRAM_NEG_TINT;
    }

    if (strcmp(name, "Bacilo MDR") == 0 || strcmp(name, "MDR e adesão") == 0)
    {
        return al_map_rgb_f(0.55f, 0.55f, 0.68f);
    }

    return al_map_rgb_f(1.0f, 1.0f, 1.0f);
}

// retrato da ficha: silhueta ate a camada 1; depois a arte de verdade, com o
// primeiro quadro das folhas (gameta 16x16, macrofago 32x32, chefes 96 ou 128)
static void draw_codex_portrait(const char* name, float x, float y, float box)
{
    ALLEGRO_BITMAP* bitmap;
    ALLEGRO_COLOR tint = al_map_rgb_f(1.0f, 1.0f, 1.0f);
    float sw;
    float sh;

    if (name != NULL && codex_tier(name) > 0)
    {
        bitmap = codex_portrait(name);
        tint = codex_portrait_tint(name);
    }
    else
    {
        bitmap = silhouette_sprite;
    }

    if (bitmap == NULL)
    {
        return;
    }

    sw = (float)al_get_bitmap_width(bitmap);
    sh = (float)al_get_bitmap_height(bitmap);

    // folha de quadros: o quadro e quadrado e a altura da arte
    if (sw > sh)
    {
        sw = sh;
    }

    al_draw_tinted_scaled_bitmap(bitmap, tint, 0.0f, 0.0f,
        sw, sh, x, y, box, box, 0);
}

// linha da lista, com a marca de selecionado
static void codex_list_row(float x, float y, float w, const char* text, bool selected)
{
    if (selected)
    {
        al_draw_filled_rectangle(x, y - 4.0f, x + w, y + (float)CODEX_ROW_STEP - 4.0f,
            UI_HOVER);
        ui_text(UI_AMBER, x + 12.0f, y, 0, text);
    }
    else
    {
        ui_text(UI_TEXT, x + 12.0f, y, 0, text);
    }
}

// titulos das quatro camadas da ficha (spec §9.3)
static const char* const codex_tier_headings[4] =
{
    "forma",
    "grupo e estrutura",
    "comportamento",
    "clínica e prevenção"
};

// altura total da ficha de um agente, das quatro camadas, na largura dada;
// aberta = quantas camadas o jogador ja leu
static float codex_agent_height(const char* name, int opened, float width)
{
    float y = 0.0f;
    int k;

    for (k = 0; k < 4; k++)
    {
        const char* text = opened > k ? codex_agent_text(name, k + 1) : NULL;

        y = y + (float)CODEX_TIER_STEP;

        if (text != NULL)
        {
            y = wrap_left_text(0.0f, y, width, (float)CODEX_LINE_STEP, UI_TEXT, text, false);
        }
        else
        {
            y = y + (float)CODEX_LINE_STEP;
        }

        y = y + 8.0f;
    }

    return y;
}

static void draw_codex_agents(void)
{
    const char* names[CODEX_LIST_MAX];
    int count = collect_agents(names, CODEX_LIST_MAX);
    // sem os textos da Task 14 a lista mostra as especies das fases, para a
    // tela nao virar uma coluna de "???"; com o codex cheio, o nome so aparece
    // depois da camada 1
    bool placeholder = codex_agent_count() == 0;
    int selected;
    int top;
    int row;
    float right_x = (float)CODEX_RIGHT_X;
    float text_x = (float)CODEX_TEXT_X;
    float text_top = (float)CODEX_TEXT_TOP;
    float area_h = (float)(CODEX_TEXT_BOTTOM - CODEX_TEXT_TOP);
    const char* name;
    int tier;
    float total;
    float y;
    int k;

    if (count == 0)
    {
        ui_text(UI_DIM, (float)CODEX_PANEL_X + 24.0f, (float)CODEX_PANEL_Y + 24.0f, 0,
            "fichário vazio: leia e elimine ameaças");
        return;
    }

    selected = codex_row[0];
    selected = selected < 0 ? 0 : (selected >= count ? count - 1 : selected);
    top = selected - (CODEX_VISIBLE_ROWS - 1);
    top = top < 0 ? 0 : top;

    for (row = 0; row < CODEX_VISIBLE_ROWS && top + row < count; row++)
    {
        int index = top + row;
        char label[96];

        tier = codex_tier(names[index]);

        if (tier > 0 || placeholder)
        {
            snprintf(label, sizeof(label), "%s", names[index]);
        }
        else
        {
            snprintf(label, sizeof(label), "???");
        }

        codex_list_row((float)CODEX_PANEL_X + 16.0f,
            (float)CODEX_PANEL_Y + 20.0f + (float)row * (float)CODEX_ROW_STEP,
            388.0f, label, index == selected);
    }

    name = names[selected];
    tier = codex_tier(name);

    draw_codex_portrait(name, right_x + 24.0f, (float)CODEX_PANEL_Y + 24.0f,
        (float)CODEX_PORTRAIT_PX);

    if (tier > 0)
    {
        ui_text(UI_TEXT, right_x + 24.0f + (float)CODEX_PORTRAIT_PX + 16.0f,
            (float)CODEX_PANEL_Y + 32.0f, 0, name);
    }
    else
    {
        ui_text(UI_DIM, right_x + 24.0f + (float)CODEX_PORTRAIT_PX + 16.0f,
            (float)CODEX_PANEL_Y + 32.0f, 0, "espécie ainda não observada");
    }

    // todas as camadas abertas viram paragrafos; as fechadas mostram o titulo
    // e a dica, entao a ficha inteira rola quando nao cabe
    total = codex_agent_height(name, tier, (float)CODEX_TEXT_W);
    codex_scroll_max = total > area_h ? total - area_h : 0.0f;

    if (codex_scroll_y[0] > codex_scroll_max)
    {
        codex_scroll_y[0] = codex_scroll_max;
    }

    al_set_clipping_rectangle((int)text_x - 4, (int)text_top,
        (int)CODEX_TEXT_W + 8, (int)area_h);

    y = text_top - codex_scroll_y[0];

    for (k = 0; k < 4; k++)
    {
        const char* text = codex_agent_text(name, k + 1);

        ui_text(UI_DIM, text_x, y, 0, codex_tier_headings[k]);
        y = y + (float)CODEX_TIER_STEP;

        if (k < tier && text != NULL)
        {
            y = wrap_left_text(text_x, y, (float)CODEX_TEXT_W, (float)CODEX_LINE_STEP,
                UI_TEXT, text, true);
        }
        else
        {
            ui_text(UI_DIM, text_x, y, 0, "leia mais uma camada com o scanner");
            y = y + (float)CODEX_LINE_STEP;
        }

        y = y + 8.0f;
    }

    al_set_clipping_rectangle(0, 0, SCREEN_W, SCREEN_H);
}

static void draw_codex_weapons(void)
{
    int selected = codex_row[1];
    int top;
    int row;
    float right_x = (float)CODEX_RIGHT_X;
    float right_w = (float)CODEX_RIGHT_W;
    char label[96];
    const char* text;
    float total;
    float area_h;
    float text_top;

    if (selected < 0)
    {
        selected = 0;
    }

    if (selected > 11)
    {
        selected = 11;
    }

    top = selected - (CODEX_VISIBLE_ROWS - 1);
    top = top < 0 ? 0 : top;

    for (row = 0; row < CODEX_VISIBLE_ROWS && top + row < 12; row++)
    {
        int index = top + row;

        // so a arma que o caso ja entregou mostra o nome (02/12)
        snprintf(label, sizeof(label), "%s",
            laser_obtained((Laser)index) ? laser_name((Laser)index) : "???");
        codex_list_row((float)CODEX_PANEL_X + 16.0f,
            (float)CODEX_PANEL_Y + 20.0f + (float)row * (float)CODEX_ROW_STEP,
            388.0f, label, index == selected);
    }

    ui_text(UI_AMBER, right_x + 24.0f, (float)CODEX_PANEL_Y + 28.0f, 0,
        laser_obtained((Laser)selected) ? laser_name((Laser)selected) : "???");

    text = laser_obtained((Laser)selected) ? codex_weapon_text((Laser)selected) : NULL;

    if (text == NULL)
    {
        text = "arma ainda não catalogada: a nota entra com o caso";
    }

    // a arma nao tem retrato: o texto fica logo abaixo do nome
    text_top = (float)CODEX_PANEL_Y + 78.0f;
    area_h = (float)CODEX_TEXT_BOTTOM - text_top;
    total = wrap_left_text(0.0f, 0.0f, right_w - 48.0f, (float)CODEX_LINE_STEP,
        UI_TEXT, text, false);
    codex_scroll_max = total > area_h ? total - area_h : 0.0f;

    if (codex_scroll_y[1] > codex_scroll_max)
    {
        codex_scroll_y[1] = codex_scroll_max;
    }

    al_set_clipping_rectangle((int)right_x + 20, (int)text_top,
        (int)right_w - 40, (int)area_h);
    wrap_left_text(right_x + 24.0f, text_top - codex_scroll_y[1],
        right_w - 48.0f, (float)CODEX_LINE_STEP, UI_TEXT, text, true);
    al_set_clipping_rectangle(0, 0, SCREEN_W, SCREEN_H);
}

static void draw_codex_conversations(void)
{
    int count = codex_conversation_count();
    int selected = codex_row[2];
    int top;
    int row;
    float right_x = (float)CODEX_RIGHT_X;
    float text_x = (float)CODEX_TEXT_X;
    float text_top = (float)CODEX_PANEL_Y + 72.0f;
    float area_h = (float)CODEX_TEXT_BOTTOM - text_top;
    float line_h = 24.0f;
    const char* id;
    float total = 0.0f;
    float y;
    int i;

    if (count == 0)
    {
        ui_text(UI_DIM, (float)CODEX_PANEL_X + 24.0f, (float)CODEX_PANEL_Y + 24.0f, 0,
            "nenhuma conversa ouvida ainda");
        return;
    }

    selected = selected < 0 ? 0 : (selected >= count ? count - 1 : selected);
    top = selected - (CODEX_VISIBLE_ROWS - 1);
    top = top < 0 ? 0 : top;

    for (row = 0; row < CODEX_VISIBLE_ROWS && top + row < count; row++)
    {
        int index = top + row;
        const char* heard = codex_conversation_id(index);

        codex_list_row((float)CODEX_PANEL_X + 16.0f,
            (float)CODEX_PANEL_Y + 20.0f + (float)row * (float)CODEX_ROW_STEP,
            388.0f, heard != NULL ? conversation_title(heard) : "???", index == selected);
    }

    id = codex_conversation_id(selected);

    ui_text(UI_AMBER, right_x + 24.0f, (float)CODEX_PANEL_Y + 28.0f, 0,
        id != NULL ? conversation_title(id) : "???");

    // o texto inteiro da conversa, cada fala com o nome do falante na cor da
    // caixa de dialogo; medir antes decide se precisa de rolagem
    if (id != NULL)
    {
        int lines = conversation_line_count(id);

        for (i = 0; i < lines; i++)
        {
            int speaker = 0;
            const char* text = conversation_line_text(id, i, &speaker);
            float name_w;

            if (text == NULL)
            {
                continue;
            }

            name_w = (float)ui_text_width(codex_speaker_name(speaker))
                + (float)ui_text_width(": ");
            total = wrap_text_span(name_w, 0.0f, total, (float)CODEX_TEXT_W,
                line_h, UI_TEXT, text, false);
            total = total + 6.0f;
        }
    }

    codex_scroll_max = total > area_h ? total - area_h : 0.0f;

    if (codex_scroll_y[2] > codex_scroll_max)
    {
        codex_scroll_y[2] = codex_scroll_max;
    }

    al_set_clipping_rectangle((int)text_x - 4, (int)text_top,
        (int)CODEX_TEXT_W + 8, (int)area_h);

    y = text_top - codex_scroll_y[2];

    if (id != NULL)
    {
        int lines = conversation_line_count(id);

        for (i = 0; i < lines; i++)
        {
            int speaker = 0;
            const char* text = conversation_line_text(id, i, &speaker);
            const char* who = codex_speaker_name(speaker);
            float name_w;

            if (text == NULL)
            {
                continue;
            }

            ui_text(codex_speaker_color(speaker), text_x, y, 0, who);
            name_w = (float)ui_text_width(who);
            ui_text(UI_TEXT, text_x + name_w, y, 0, ": ");
            y = wrap_text_span(text_x + name_w + (float)ui_text_width(": "), text_x, y,
                (float)CODEX_TEXT_W, line_h, UI_TEXT, text, true);
            y = y + 6.0f;
        }
    }

    al_set_clipping_rectangle(0, 0, SCREEN_W, SCREEN_H);
}

// rolagem do texto: pgup/pgdn e a roda sobre o painel da direita. o main.c
// trata as setas da lista; a ficha le as teclas dela aqui, no proprio laco de
// desenho, e a roda pela posicao do mouse (a main.c so guarda x e y)
void codex_scroll(int pages)
{
    float step = (float)pages * CODEX_SCROLL_STEP;

    codex_scroll_y[codex_tab_index] = codex_scroll_y[codex_tab_index] + step;

    if (codex_scroll_y[codex_tab_index] > codex_scroll_max)
    {
        codex_scroll_y[codex_tab_index] = codex_scroll_max;
    }

    if (codex_scroll_y[codex_tab_index] < 0.0f)
    {
        codex_scroll_y[codex_tab_index] = 0.0f;
    }
}

static void codex_poll_scroll(void)
{
    ALLEGRO_KEYBOARD_STATE keys;
    ALLEGRO_MOUSE_STATE mouse;
    bool up;
    bool down;
    float lx;

    al_get_keyboard_state(&keys);
    up = al_key_down(&keys, ALLEGRO_KEY_PGUP);
    down = al_key_down(&keys, ALLEGRO_KEY_PGDN);

    if (up && !codex_pgup_held)
    {
        codex_scroll(-1);
    }

    if (down && !codex_pgdn_held)
    {
        codex_scroll(1);
    }

    codex_pgup_held = up;
    codex_pgdn_held = down;

    al_get_mouse_state(&mouse);
    lx = to_logical_x((float)mouse.x);

    if (!codex_wheel_ready)
    {
        codex_wheel_last = mouse.z;
        codex_wheel_ready = true;
    }
    else if (mouse.z != codex_wheel_last)
    {
        int delta = mouse.z - codex_wheel_last;

        codex_wheel_last = mouse.z;

        if (lx >= (float)CODEX_RIGHT_X)
        {
            codex_scroll(delta * 2);
        }
    }
}


void draw_codex(void)
{
    static const char* tabs[CODEX_TABS] = { "Agentes", "Armas", "Conversas" };
    int count;
    const UiButton* buttons = screen_buttons(&count);
    int tab;

    if (menu_background)
    {
        ui_bitmap(menu_background, 0.0f, 0.0f, 0);
    }
    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H,
        UI_VEIL(200.0f / 255.0f));

    codex_poll_scroll();

    ui_text(UI_TEXT, SCREEN_W / 2, 28, ALLEGRO_ALIGN_CENTRE, "FICHÁRIO");
    draw_rule((float)SCREEN_W / 2, 64.0f, 400.0f, UI_FRAME);

    for (tab = 0; tab < CODEX_TABS; tab++)
    {
        float tx;
        float ty;
        float tw;
        float th;
        ALLEGRO_COLOR color = tab == codex_tab_index ? UI_AMBER : UI_DIM;

        codex_tab_rect(tab, &tx, &ty, &tw, &th);
        al_draw_rectangle(tx + 1.0f, ty + 1.0f, tx + tw - 1.0f, ty + th - 1.0f,
            color, 2.0f);
        ui_text(color, tx + tw / 2.0f, ty + 12.0f, ALLEGRO_ALIGN_CENTRE, tabs[tab]);

        if (tab == codex_tab_index)
        {
            al_draw_filled_rectangle(tx + 8.0f, ty + th - 6.0f, tx + tw - 8.0f,
                ty + th - 2.0f, UI_AMBER);
        }
    }

    draw_panel((float)CODEX_PANEL_X, (float)CODEX_PANEL_Y, (float)CODEX_PANEL_W,
        (float)CODEX_PANEL_H, UI_INK, UI_FRAME);

    // a coluna da lista fica separada da ficha do item
    al_draw_line((float)CODEX_PANEL_X + 420.0f, (float)CODEX_PANEL_Y + 16.0f,
        (float)CODEX_PANEL_X + 420.0f, (float)CODEX_PANEL_Y + (float)CODEX_PANEL_H - 16.0f,
        UI_LINE, 2.0f);

    if (codex_tab_index == 0)
    {
        draw_codex_agents();
    }
    else if (codex_tab_index == 1)
    {
        draw_codex_weapons();
    }
    else
    {
        draw_codex_conversations();
    }

    draw_marked_text_aligned(SCREEN_W / 2, 672, UI_DIM, ALLEGRO_ALIGN_CENTRE,
        codex_tab_index == 2
            ? "setas: lista · pgup/pgdn: texto · esc volta"
            : "[setas] trocam aba e lista · [esc] volta");

    draw_buttons(buttons, count);
}

// ---------------------------------------------------------------
// CONTINUAR? 9..0 (3.0): 1 s por numero, ENTER continua, ESC recusa
// ---------------------------------------------------------------

static double continue_left = 0.0;
static int continue_number = 9;

void continue_enter(void)
{
    // 10 s para mostrar 9, 8, ..., 0, um por segundo
    continue_left = 10.0;
    continue_number = 9;
    ui_focus = 0;
}

void continue_tick(float dt)
{
    if (game_get_scene() != GAME_SCENE_CONTINUE)
    {
        return;
    }

    continue_left = continue_left - (double)dt;

    if (continue_left <= 0.0)
    {
        continue_left = 0.0;
        game_set_scene(GAME_SCENE_GAME_OVER);
        return;
    }

    continue_number = (int)ceil(continue_left) - 1;
    continue_number = continue_number < 0 ? 0 : continue_number;
}

void continue_press(void)
{
    if (continues_left() > 0)
    {
        continue_organ();
        game_set_scene(GAME_SCENE_GAME);
        return;
    }

    game_set_scene(GAME_SCENE_GAME_OVER);
}

void continue_decline(void)
{
    game_set_scene(GAME_SCENE_GAME_OVER);
}

void draw_continue(void)
{
    char line[48];
    float y;
    int count;
    const UiButton* buttons = screen_buttons(&count);

    if (hospital_game_over)
    {
        ui_bitmap(hospital_game_over, 0.0f, 0.0f, 0);
    }
    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H,
        UI_VEIL(180.0f / 255.0f));

    draw_panel((float)CONTINUE_PANEL_X, (float)CONTINUE_PANEL_Y, (float)CONTINUE_PANEL_W,
        (float)CONTINUE_PANEL_H, UI_INK, UI_RED);

    ui_text(UI_RED, SCREEN_W / 2, 164, ALLEGRO_ALIGN_CENTRE, "CONTINUAR?");

    // o numero grande fica do maior tamanho que deixa o resto do painel acima
    // dos botoes; a fonte real tem mais de 8 linhas (o 8x puro encostava na
    // linha dos continues) e a linha de baixo acompanha a altura real
    {
        float number_scale = 8.0f;
        float number_h;
        float text_y;

        while (number_scale > 1.0f
            && (float)ui_text_scaled_height(number_scale) > 190.0f)
        {
            number_scale = number_scale - 0.5f;
        }

        number_h = (float)ui_text_scaled_height(number_scale);
        text_y = 186.0f + number_h + 12.0f;

        snprintf(line, sizeof(line), "%d", continue_number);
        ui_text_scaled(UI_AMBER, SCREEN_W / 2, 186.0f, ALLEGRO_ALIGN_CENTRE, line, number_scale);

        snprintf(line, sizeof(line), "continues restantes: %d", continues_left());
        ui_text(UI_DIM, SCREEN_W / 2, text_y, ALLEGRO_ALIGN_CENTRE, line);

        y = draw_wrapped_centered(SCREEN_W / 2, text_y + 34.0f, 620.0f, 26.0f, UI_TEXT,
            "continuar recomeça o órgão atual com a pontuação pela metade");
        ui_text(UI_DIM, SCREEN_W / 2, y + 4.0f, ALLEGRO_ALIGN_CENTRE,
            "os vitais do paciente voltam ao piso de 60");
    }

    draw_buttons(buttons, count);

    draw_marked_text_aligned(SCREEN_W / 2, 596, UI_DIM, ALLEGRO_ALIGN_CENTRE,
        "[enter] continua · [esc] recusa");
}

// a ficha do chefe derrotado abre antes da conversa da medica: ela e um painel
// proprio e a conversa espera a ficha fechar (02/12)
static bool boss_sheet_open = false;

bool results_boss_sheet_open(void)
{
    return boss_sheet_open;
}

// abre a conversa do hospital do orgao concluido
static void open_results_conversation(void)
{
    char id[64];

    if (current_phase() < 1 || current_phase() > PHASE_COUNT)
    {
        return;
    }

    snprintf(id, sizeof(id), "hospital_%s", phases[current_phase() - 1].key);
    conversation_open(id);
}

// fecha a ficha do chefe e deixa a conversa da medica entrar
void results_boss_sheet_dismiss(void)
{
    if (!boss_sheet_open)
    {
        return;
    }

    boss_sheet_open = false;
    open_results_conversation();
}

// a conversa do hospital entra ao abrir os resultados do orgao (Task 5 toca);
// com o chefe derrotado, a ficha vem primeiro
void results_enter(void)
{
    if (current_phase() < 1 || current_phase() > PHASE_COUNT)
    {
        return;
    }

    boss_sheet_open = boss_defeated();

    if (!boss_sheet_open)
    {
        open_results_conversation();
    }
}


static const DialogEntry opening_entries[OPENING_ENTRIES] =
{
    {
        "Hospital · ficha do paciente", 3,
        {
            {
                "Paciente: {Léo Martins Ferreira}, 16 anos.",
                "Chegou ao hospital com febre alta.",
                NULL
            },
            {
                "Exames: uma {infecção} que se espalha pelo sangue.",
                NULL,
                NULL
            },
            {
                "Conduta: testar um {nanorrobô} médico, ainda protótipo,",
                "dentro do corpo de Léo.",
                NULL
            }
        },
        false, true
    },
    {
        "Nanobô · Anotação 0", 3,
        {
            {
                "{Sistema ligado}! Minha memória está vazia.",
                "Minha missão: aprender a reconhecer as ameaças e eliminá-las.",
                NULL
            },
            {
                "Meu paciente é o {Léo}, de 16 anos, com febre alta.",
                "Estou dentro do sangue dele.",
                NULL
            },
            {
                "Vou descobrir o que está {atacando} o Léo.",
                "Anoto aqui tudo o que aprender, até os meus erros.",
                NULL
            }
        },
        true
    }
};

DialogState opening_dialog;
int opening_entry = 0;

// ficha dos casos 2 a 4 montada na hora (a Task 14 troca nomes e cidades em
// cases[]); o Leo mantem a abertura aprovada de 26/11
static DialogEntry case_opening;
static char case_opening_patient[160];
static char case_opening_city[160];
static char case_opening_organ[160];
static int opening_total = OPENING_ENTRIES;

static const DialogEntry* current_opening_entry(void)
{
    if (current_case() == CASE_LEO)
    {
        return &opening_entries[opening_entry];
    }

    return &case_opening;
}

// entrar em BRIEFING recomeca a abertura do caso escolhido
void start_opening(void)
{
    const CaseInfo* info;

    opening_entry = 0;

    if (current_case() == CASE_LEO)
    {
        opening_total = OPENING_ENTRIES;
        dialog_open_entry(&opening_dialog, &opening_entries[0]);
        return;
    }

    info = &cases[current_case()];

    snprintf(case_opening_patient, sizeof(case_opening_patient),
        "Paciente: %s, %d anos.", info->patient, info->age);
    snprintf(case_opening_city, sizeof(case_opening_city), "Cidade: %s.",
        info->city[0] != '\0' ? info->city : "não informada");
    snprintf(case_opening_organ, sizeof(case_opening_organ), "Órgão em foco: %s.",
        case_organ_text(current_case()));

    memset(&case_opening, 0, sizeof(case_opening));
    case_opening.header = "Hospital · ficha do paciente";
    case_opening.pages = 2;
    case_opening.portrait = false;
    case_opening.patient_portrait = true;
    case_opening.lines[0][0] = case_opening_patient;
    case_opening.lines[0][1] = case_opening_city;
    case_opening.lines[0][2] = case_opening_organ;
    case_opening.lines[1][0] = "A equipe prepara o {Nanobô} para examinar o foco da infecção.";
    case_opening.lines[1][1] = "A conversa de abertura apresenta o caso; [enter] segue para o órgão.";
    opening_total = 1;

    dialog_open_entry(&opening_dialog, &case_opening);
}

// enter, espaco ou clique: avanca; o fim da ultima entrada entra na fase
void press_opening()
{
    dialog_press(&opening_dialog);

    if (opening_dialog.open)
    {
        return;
    }

    if (opening_entry + 1 < opening_total)
    {
        opening_entry = opening_entry + 1;
        dialog_open_entry(&opening_dialog, current_opening_entry());
    }
    else
    {
        game_set_scene(GAME_SCENE_GAME);
    }
}

// fundo escuro, a caixa da entrada atual e o rodape (BR-04)
void draw_briefing()
{
    // o quarto do paciente atrás da ficha; o véu de 60% vem do draw_dialog
    if (hospital_opening)
    {
        ui_bitmap(hospital_opening, 0.0f, 0.0f, 0);
    }
    draw_dialog(current_opening_entry(), &opening_dialog);

    draw_marked_text_aligned(SCREEN_W / 2, 48, UI_DIM, ALLEGRO_ALIGN_CENTRE,
        "[enter] ou [clique] avança · [esc] pula");
}

// nome curto do orgao pelo indice da fase (0..9)
static const char* phase_short_name(int index)
{
    switch (index)
    {
        case 0:
            return "bactérias no sangue";
        case 1:
            return "vírus nas vias aéreas";
        case 2:
            return "fungos no pulmão";
        case 3:
            return "bactérias no intestino";
        case 4:
            return "malária no sangue";
        case 5:
            return "doença de Chagas";
        case 6:
            return "tuberculose no pulmão";
        case 7:
            return "malária no fígado";
        case 8:
            return "Chagas: porta de entrada";
        case 9:
            return "tuberculose no linfonodo";
        default:
            return "";
    }
}

// indice da fase que ocupa a posicao pos na run atual (1..phase_count)
static int phase_at_position(int pos)
{
    int i;

    for (i = 0; i < PHASE_COUNT; i++)
    {
        if (phase_position(i) == pos)
        {
            return i;
        }
    }

    return -1;
}

// legenda do mapa: os seis icones da folha com o nome embaixo do mapa
static void draw_pause_legend(float x, float y)
{
    static const RoomType types[5] = { ROOM_ENTRY, ROOM_PUZZLE, ROOM_REST, ROOM_ITEM, ROOM_BOSS };
    static const char* const words[6] = { "entrada", "desafio", "descanso", "item", "chefe", "você" };
    int i;

    for (i = 0; i < 6; i++)
    {
        float gx = x + (float)i * (float)PAUSE_LEGEND_STEP;

        if (i < 5)
        {
            draw_room_icon(types[i], gx + 16.0f, y + 16.0f, 16);
        }
        else if (nanobo_icon != NULL)
        {
            al_draw_scaled_bitmap(nanobo_icon, 0.0f, 0.0f, 16.0f, 16.0f,
                floorf(gx), floorf(y), 32.0f, 32.0f, 0);
        }

        ui_text(UI_DIM, gx + 40.0f, y + 8.0f, 0, words[i]);
    }
}

// texto com marcas quebrado por palavra na largura da coluna; devolve o y
// depois da ultima linha (a coluna dos objetivos da pausa, 02/12)
static float draw_marked_wrapped(float x, float y, float max_w, float line_h,
    ALLEGRO_COLOR base, const char* text)
{
    char line[256];
    char word[128];
    size_t used = 0;
    size_t i = 0;

    line[0] = '\0';

    while (text[i] != '\0')
    {
        size_t start = i;
        size_t len;

        while (text[i] != '\0' && text[i] != ' ')
        {
            i++;
        }

        len = i - start;

        if (len >= sizeof(word))
        {
            len = sizeof(word) - 1;
        }

        memcpy(word, text + start, len);
        word[len] = '\0';

        if (used > 0 && (float)marked_text_width(line) + (float)ui_text_width(" ")
            + (float)marked_text_width(word) > max_w)
        {
            draw_marked_text(x, y, base, line);
            y = y + line_h;
            line[0] = '\0';
            used = 0;
        }

        if (used > 0)
        {
            strcat_s(line, sizeof(line), " ");
            used++;
        }

        strcat_s(line, sizeof(line), word);
        used += len;

        while (text[i] == ' ')
        {
            i++;
        }
    }

    if (line[0] != '\0')
    {
        draw_marked_text(x, y, base, line);
        y = y + line_h;
    }

    return y;
}

// minimapa ampliado da pausa: a miniatura das salas visitadas e a nevoa das
// vizinhas, no mesmo desenho do HUD e em escala 3
static void draw_minimap(float x, float y)
{
    draw_organ_map(x, y, PAUSE_MAP_SCALE, true);
}

// linha de teclas da pausa: as teclas de 02/12 (item no F, inventario no I)
static const char* pause_tool_hint(void)
{
    return "[X] defesa · [F] item · [Q] troca · [I] inventário · [E] usar";
}

// pausa: o jogo fica visivel e congelado atras do painel
void draw_pause()
{
    char title[96];
    char map_title[96];
    // objetivo completo da fase atual: tres linhas por fase (PA-03)
    static const char* goals[][3] = {
        {
            "Elimine as bactérias do sangue do Léo e derrote o chefe.",
            "<p:Gram+>: <wR:Ruptura>. <r:Gram->: <wD:Dissolução>. Resistente: <wS:Reserva>.",
            "Leia antes de disparar. Ler todos vale <g:+15 pontos>."
        },
        {
            "Elimine os vírus nas vias aéreas do Léo e derrote o chefe.",
            "Vírus livre: <wN:Neutralização>. Célula infectada: <wT:Ataque T>.",
            "Leia a célula antes: o <wT:Ataque T> custa vitais do Léo."
        },
        {
            "Elimine os fungos no pulmão do Léo e derrote o chefe.",
            "Antibiótico não tem alvo no fungo: use a <wF:Perfuração>.",
            "No bolor, mire na base da colônia, não na hifa."
        }
    };
    static const char* generic_goals[3] = {
        "Elimine as ameaças do órgão e derrote o chefe.",
        "Leia antes de disparar e use a arma certa.",
        "A sala trava ao entrar com ameaça; contenha a infecção."
    };
    int count;
    const UiButton* buttons = screen_buttons(&count);
    int phase = current_phase() - 1;
    const char* const* current_goals;
    float goal_y;
    int i;

    if (phase < 0 || phase >= PHASE_COUNT)
    {
        phase = 0;
    }

    current_goals = phase < 3 ? goals[phase] : generic_goals;

    // veu mais escuro que o antigo: o painel maior precisa de contraste
    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H,
        UI_VEIL(210.0f / 255.0f));
    draw_panel((float)PAUSE_PANEL_X, (float)PAUSE_PANEL_Y, (float)PAUSE_PANEL_W,
        (float)PAUSE_PANEL_H, UI_INK, UI_FRAME);
    ui_text(UI_TEXT, SCREEN_W / 2, PAUSE_TITLE_Y, ALLEGRO_ALIGN_CENTRE, "PAUSA");
    draw_rule((float)SCREEN_W / 2, (float)PAUSE_RULE_Y, 400.0f, UI_FRAME);
    snprintf(title, sizeof(title), "Fase %d · %s", phase_position(phase), phase_short_name(phase));
    ui_text(UI_AMBER, SCREEN_W / 2, PAUSE_PHASE_Y, ALLEGRO_ALIGN_CENTRE, title);

    // mapa do orgao a esquerda, com moldura propria e o nome acima (02/12)
    snprintf(map_title, sizeof(map_title), "mapa do órgão · %s", phase_short_name(phase));
    ui_text(UI_DIM, (float)PAUSE_MAP_X, (float)PAUSE_MAP_TITLE_Y, 0, map_title);
    draw_panel((float)(PAUSE_MAP_X - PAUSE_MAP_PAD), (float)(PAUSE_MAP_Y - PAUSE_MAP_PAD),
        (float)(PAUSE_MAP_W + 2 * PAUSE_MAP_PAD), (float)(PAUSE_MAP_H + 2 * PAUSE_MAP_PAD),
        UI_VEIL(0.45f), UI_LINE);
    draw_minimap((float)PAUSE_MAP_X, (float)PAUSE_MAP_Y);
    draw_pause_legend((float)PAUSE_MAP_X, (float)PAUSE_LEGEND_Y);

    // objetivos na coluna da direita, quebrados na largura dela (02/12)
    goal_y = (float)PAUSE_GOAL_Y;

    for (i = 0; i < 3; i++)
    {
        goal_y = draw_marked_wrapped((float)PAUSE_GOAL_X, goal_y, (float)PAUSE_GOAL_W,
            (float)PAUSE_GOAL_LINE_H, UI_TEXT, current_goals[i]);
        goal_y = goal_y + 8.0f;
    }

    // rodape: as tampas de tecla tem ~24 px, entao as linhas ficam a 28 px
    // uma da outra e dentro do painel (QA de 02/12)
    draw_marked_text((float)PAUSE_MAP_X, (float)PAUSE_HINT_Y0, UI_DIM,
        "[WASD] mover · [clique] dispara · [botão direito] lê · [Tab] roda");
    draw_marked_text((float)PAUSE_MAP_X, (float)PAUSE_HINT_Y1, UI_DIM, pause_tool_hint());

    draw_buttons(buttons, count);

    // o esc fica no alto, a direita do titulo: no rodape ele saia do painel
    draw_marked_text_aligned(PAUSE_PANEL_X + PAUSE_PANEL_W - 24, PAUSE_TITLE_Y, UI_DIM,
        ALLEGRO_ALIGN_RIGHT, "[esc] continua");
}

// ---------------------------------------------------------------
// como jogar: 4 paginas, abre do menu e da pausa
// ---------------------------------------------------------------

#define HOWTO_PANEL_Y 208.0f
#define HOWTO_ICON_X  80.0f   // coluna de icone 96x96 entre x 48 e 208
#define HOWTO_TEXT_X  240.0f
#define HOWTO_LINES   7

// volta para a cena de onde o como jogar abriu (menu ou pausa)
void howto_return()
{
    game_set_scene(game_howto_origin());
}

// enter, espaco ou clique: avanca; na ultima pagina, volta
void howto_advance()
{
    if (howto_page >= HOWTO_PAGES - 1)
    {
        howto_return();
        return;
    }

    howto_page++;
}

// coluna de icone da pagina, em 96x96
static void draw_howto_icon(float x, float y)
{
    float row_y;

    if (howto_page == 0)
    {
        // o Nanobo de frente, quadro parado 0
        ui_bitmap_region(nanobo, 0.0f, (float)(PLAYER_FACING_DOWN * PLAYER_FRAME),
            (float)PLAYER_FRAME, (float)PLAYER_FRAME, x, y, 0);
    }
    else if (howto_page == 1)
    {
        // scanner x2 e os dois marcadores da ficha: camada 1 lida, camada 2 vazia
        al_draw_scaled_bitmap(scanner_icon, 0.0f, 0.0f, 16.0f, 16.0f, x + 16.0f, y, 64.0f, 64.0f, 0);
        al_draw_filled_rectangle(x + 30.0f, y + 76.0f, x + 30.0f + (float)CARD_MARK, y + 76.0f + (float)CARD_MARK, UI_AMBER);
        al_draw_filled_rectangle(x + 54.0f, y + 76.0f, x + 54.0f + (float)CARD_MARK, y + 76.0f + (float)CARD_MARK, UI_SLOT);
    }
    else if (howto_page == 2)
    {
        // as 6 armas: fase 1 em cima, fases 2 e 3 embaixo
        row_y = y + 8.0f;
        ui_bitmap(rupture_icon, x, row_y, 0);
        ui_bitmap(dissolution_icon, x + 32.0f, row_y, 0);
        ui_bitmap(reserve_icon, x + 64.0f, row_y, 0);
        row_y = y + 56.0f;
        ui_bitmap(antibody_icon, x, row_y, 0);
        ui_bitmap(lyse_icon, x + 32.0f, row_y, 0);
        ui_bitmap(perforate_icon, x + 64.0f, row_y, 0);
    }
    else if (howto_page == 3)
    {
        // uma parede, a porta, o Nanobo e a barra do minimapa (primitivas:
        // os tiles agora vivem no atlas do orgao, dentro de render/tiles.c)
        al_draw_filled_rectangle(x, y - 8.0f, x + 32.0f, y + 24.0f, UI_SLOT);
        al_draw_rectangle(x, y - 8.0f, x + 32.0f, y + 24.0f, UI_LINE, 2.0f);
        al_draw_filled_rectangle(x + 48.0f, y - 24.0f, x + 64.0f, y + 40.0f, UI_AMBER);
        ui_bitmap(nanobo_icon, x + 16.0f, y + 48.0f, 0);
        al_draw_rectangle(x + 16.0f, y + 88.0f, x + 112.0f, y + 104.0f, UI_AMBER, 2.0f);
        al_draw_filled_rectangle(x + 20.0f, y + 92.0f, x + 52.0f, y + 100.0f, UI_SLOT);
        al_draw_filled_rectangle(x + 56.0f, y + 92.0f, x + 88.0f, y + 100.0f, UI_SLOT);
    }
    else
    {
        // o vulto do chefe, a toxina e a barra de tres fases
        al_draw_scaled_bitmap(silhouette_sprite, 0.0f, 0.0f, 32.0f, 32.0f,
            x + 16.0f, y - 8.0f, 96.0f, 96.0f, 0);
        ui_bitmap(toxin_sprite, x + 104.0f, y + 12.0f, 0);
        al_draw_filled_rectangle(x, y + 100.0f, x + 112.0f, y + 112.0f, UI_SLOT);
        al_draw_filled_rectangle(x + 2.0f, y + 102.0f, x + 74.0f, y + 110.0f, UI_RED);
        al_draw_line(x + 112.0f / 3.0f, y + 100.0f, x + 112.0f / 3.0f, y + 112.0f, UI_INK, 2.0f);
        al_draw_line(x + 2.0f * 112.0f / 3.0f, y + 100.0f,
            x + 2.0f * 112.0f / 3.0f, y + 112.0f, UI_INK, 2.0f);
    }
}

void draw_howto()
{
    static const char* titles[HOWTO_PAGES] = {
        "Controles",
        "Scanner",
        "Armas e itens",
        "Salas e puzzles",
        "Chefes"
    };
    static const char* lines[HOWTO_PAGES][HOWTO_LINES] = {
        {
            "[Setas] ou [WASD]: mover o Nanobô.",
            "[Mouse]: mirar. [Clique]: disparar a arma.",
            "[Botão direito]: ler o alvo. [X]: defesa.",
            "[E]: pegar item e usar a estação à frente.",
            "[F]: usar o item. [Q]: trocar o item.",
            "[I]: inventário. [Tab]: roda de armas (1 a 4).",
            "[Esc]: pausa. [F11]: tela cheia."
        },
        {
            "[Botão direito] num agente: eu leio uma camada por vez.",
            "Camada 1: a {forma}. Coco, bacilo, levedura, bolor...",
            "Camada 2: a {coloração de Gram} e o nome da espécie.",
            "A forma não basta: existe coco <p:Gram+> e coco <r:Gram->.",
            "Com as duas camadas lidas, o agente está identificado.",
            "Identificar todos os agentes da fase vale <g:+15 pontos>."
        },
        {
            "[1], [2] e [3]: armas da fase. [4]: item do órgão.",
            "[roda do mouse]: passa por todas as armas.",
            "O item do órgão vem na sala 2 e vale até o fim do caso.",
            "Bisturi corta coágulo; Perfuração vence a quitina do fungo.",
            "Cada bactéria pede 2 doses, a segunda em até 6 segundos.",
            "Regra do jogo: as armas se inspiram em remédios reais."
        },
        {
            "Cada sala ocupa uma tela; a porta abre quando a ameaça cai.",
            "Sala de combate trava ao entrar: contenha a infecção.",
            "A sala de puzzle só abre a passagem depois de resolvida.",
            "O item do órgão fica no pedestal da sala 2.",
            "A pausa mostra o minimapa do órgão e as salas visitadas.",
            "Perdeu? O CONTINUAR? recomeça o órgão atual."
        },
        {
            "O chefe avisa antes de atacar: veja o clarão e saia.",
            "Leia o chefe: sem a primeira camada, o dano cai pela metade.",
            "Use a arma do órgão e o item do caso na fraqueza.",
            "A barra do chefe fica no alto da tela; ela tem três fases.",
            "Bisturi tira a armadura; Perfuração fura a quitina.",
            "Chefe derrotado: a passagem do órgão se abre."
        }
    };
    char counter[16];
    float line_y = HOWTO_PANEL_Y + 72.0f;
    int page = howto_page;
    int i;

    if (page < 0 || page >= HOWTO_PAGES)
    {
        page = 0;
        howto_page = 0;
    }

    if (howto_background)
    {
        ui_bitmap(howto_background, 0.0f, 0.0f, 0);
    }
    ui_text(UI_TEXT, SCREEN_W / 2, 32, ALLEGRO_ALIGN_CENTRE, "Como jogar");
    draw_rule((float)SCREEN_W / 2, 60.0f, 400.0f, UI_FRAME);

    // painel central quase opaco (cor pre-multiplicada): o radar do fundo aparece de leve
    draw_panel(32.0f, HOWTO_PANEL_Y, (float)SCREEN_W - 64.0f, 288.0f,
        UI_VEIL(230.0f / 255.0f), UI_FRAME);
    ui_text(UI_AMBER, HOWTO_TEXT_X, HOWTO_PANEL_Y + 24.0f, 0, titles[page]);
    snprintf(counter, sizeof(counter), "%d/%d", page + 1, HOWTO_PAGES);
    ui_text(UI_DIM, (float)SCREEN_W - 48.0f, HOWTO_PANEL_Y + 24.0f, ALLEGRO_ALIGN_RIGHT, counter);

    draw_howto_icon(HOWTO_ICON_X, line_y + 40.0f);

    for (i = 0; i < HOWTO_LINES; i++)
    {
        draw_marked_text(HOWTO_TEXT_X, line_y + 32.0f * (float)i, UI_TEXT, lines[page][i]);
    }

    draw_marked_text_aligned(SCREEN_W / 2, 672, UI_DIM, ALLEGRO_ALIGN_CENTRE,
        page == HOWTO_PAGES - 1
            ? "[enter], [espaço] ou [clique] volta · [setas] trocam · [esc] volta"
            : "[enter], [espaço] ou [clique] avança · [setas] trocam · [esc] volta");
}

// ---------------------------------------------------------------
// fim de fase: resultados, vitoria e game over
// ---------------------------------------------------------------


// relatorio da fase em linguagem de jogador: cada linha retoma um conteudo
// com os numeros da partida, sem os codigos internos dos objetivos (#223)
static void results_report_line(int row, char* line, size_t size)
{
    int neutralized = threats_neutralized() - progress.resistants_isolated;
    int reserve_spent = progress.reserve_on_resistant + progress.reserve_on_common;

    line[0] = '\0';

    // fase de fungos: o que foi eliminado, o antibiotico que nao age e a carga de esporos (#232)
    if (phase_has_fungi())
    {
        if (row == 0)
        {
            snprintf(line, size, "eliminei %d leveduras", progress.yeasts_eliminated);
        }
        else if (row == 1)
        {
            snprintf(line, size, "eliminei %d colônias (com as germinadas)", progress.molds_eliminated);
        }
        else if (row == 2)
        {
            snprintf(line, size, "gastei %d tiros de antibiótico em fungo", progress.antibiotic_on_fungus);
        }
        else if (row == 3)
        {
            // a espera da rota (D8c) nao e defesa fraca: sai na mesma linha, separada
            int wait = spore_wait_current();
            int defense = spore_load_current() - wait;

            if (wait > 0)
            {
                snprintf(line, size, "esporos: %d pela defesa fraca, +%d da espera", defense, wait);
            }
            else
            {
                snprintf(line, size, "esporos pela defesa fraca do paciente: %d", defense);
            }
        }
        else
        {
            snprintf(line, size, "anotei: fungo tem quitina e ergosterol");
        }

        return;
    }

    // fase de virus: anticorpos, Lise e ciclo litico (#88)
    if (phase_has_viruses())
    {
        if (row == 0)
        {
            snprintf(line, size, "prendi %d vírus livres com anticorpos", progress.viruses_neutralized);
        }
        else if (row == 1)
        {
            snprintf(line, size, "<wT:Ataque T>: contive %d células a tempo", progress.cells_lysed);
        }
        else if (row == 2)
        {
            snprintf(line, size, "%d células romperam no ciclo lítico", progress.cells_burst);
        }
        else if (row == 3)
        {
            snprintf(line, size, "eliminei %d de %d ameaças", neutralized, threats_total());
        }
        else
        {
            snprintf(line, size, "anotei: vírus sem parede nem ribossomos");
        }

        return;
    }

    // casos 2 a 4 (02/12): o relatório do órgão usa os contadores da ameaça
    // daquele caso (protozoário, bacilo) no lugar das linhas de bactéria do Léo
    if (current_phase() >= 5 && current_phase() <= PHASE_COUNT)
    {
        int organ = current_phase() - 1;

        if (row == 0)
        {
            snprintf(line, size, "li %d de %d ameaças do órgão",
                identified_threats(), identification_threat_goal());
        }
        else if (row == 1)
        {
            snprintf(line, size, "errei a arma %d vezes", progress.wrong_decisions);
        }
        else if (row == 2)
        {
            snprintf(line, size, "perdi %d células do paciente", progress.cells_lost);
        }
        // malária: o hipnozoíto esquecido e o gametócito que chegou ao mosquito
        else if (organ == 4 || organ == 7)
        {
            if (row == 3)
            {
                snprintf(line, size, "hipnozoítos ainda no fígado: %d", hypnozoites_left());
            }
            else
            {
                snprintf(line, size, "gametócitos escaparam: %d",
                    progress.gametocytes_escaped);
            }
        }
        // Chagas: o ninho que estourou no músculo e o erro na célula do corpo
        else if (organ == 5 || organ == 8)
        {
            if (row == 3)
            {
                snprintf(line, size, "ninhos estouraram no músculo: %d", progress.cells_burst);
            }
            else
            {
                snprintf(line, size, "acertei %d células do paciente por engano",
                    progress.cell_attacks);
            }
        }
        // TB: a Reserva do órgão e o MDR tratado ou resistente
        else if (row == 3)
        {
            snprintf(line, size, "<wS:Reserva>: %d cargas gastas",
                progress.reserve_on_resistant + progress.reserve_on_common);
        }
        else
        {
            snprintf(line, size, "MDR: %d tratados, %d resistentes",
                progress.mdr_treated, progress.mdr_resistant);
        }

        return;
    }

    if (row == 0)
    {
        snprintf(line, size, "li %d <p:Gram+> e %d <r:Gram-> até a coloração",
            progress.scans_gram_positive, progress.scans_gram_negative);
    }
    else if (row == 1)
    {
        // nenhuma resistencia nao e perda: o zero fica sem o coral
        snprintf(line, size, progress.resistances > 0
                ? "tratei %d até o fim; <x:%d resistiram>"
                : "tratei %d até o fim; %d resistiram",
            progress.treatments_completed, progress.resistances);
    }
    else if (row == 2)
    {
        if (progress.wrong_decisions == 0)
        {
            snprintf(line, size, "não errei nenhum antibiótico");
        }
        else
        {
            snprintf(line, size, "<x:errei %d antibióticos> (%d pela forma)",
                progress.wrong_decisions, progress.shape_guesses);
        }
    }
    else if (row == 3)
    {
        // sem Reserva a equipe isolou as resistentes: diz quantas e o custo (D1)
        if (progress.resistants_isolated > 0)
        {
            snprintf(line, size, "<wS:Reserva> acabou: <x:isolei %d (-15 vitais cada)>",
                progress.resistants_isolated);
        }
        else if (reserve_spent == 0)
        {
            snprintf(line, size, "guardei a <wS:Reserva>: nenhuma carga gasta");
        }
        else
        {
            snprintf(line, size, "<wS:Reserva>: %d na resistente, %d na comum",
                progress.reserve_on_resistant, progress.reserve_on_common);
        }
    }
    else
    {
        snprintf(line, size, "acertei %d células do paciente por engano", progress.cell_attacks);
    }
}


// ficha do chefe derrotado (spec de conteudo de 01/12, §4): o painel ocupa o
// lugar da caixa de dialogo, com o que era, por que a arma funcionou e o
// tratamento real, lidos do fichario pelo nome do chefe; a conversa da medica
// e desenhada depois, por cima da ficha
static void draw_boss_sheet(int phase)
{
    const char* name;
    const char* what;
    const char* why;
    const char* treat;
    float x = 50.0f;
    float y = 400.0f;
    float w = 1180.0f;
    float row;
    float step = 20.0f;
    float gap = 8.0f;
    char line[128];

    if (phase < 0 || phase >= PHASE_COUNT || !boss_defeated())
    {
        return;
    }

    name = boss_name(phases[phase].boss);
    what = codex_agent_text(name, 1);
    why = codex_agent_text(name, 2);
    treat = codex_agent_text(name, 4);

    if (name == NULL || name[0] == '\0' || what == NULL || why == NULL
        || treat == NULL)
    {
        return;
    }

    // os tiers do fichario cresceram em 02/12: o painel acompanha e o texto
    // de cada linha quebra na largura, como na ficha
    draw_panel(x, y, w, 304.0f, UI_INK, UI_FRAME);

    snprintf(line, sizeof(line), "FICHA DO CHEFE · %s", name);
    ui_text(UI_AMBER, x + 16.0f, y + 12.0f, 0, line);

    row = y + 40.0f;
    ui_text(UI_DIM, x + 16.0f, row, 0, "o que era");
    wrap_left_text(x + 16.0f, row + step, w - 32.0f, step, UI_TEXT, what, true);
    row = row + 3.0f * step + gap;

    ui_text(UI_DIM, x + 16.0f, row, 0, "por que a arma agiu");
    wrap_left_text(x + 16.0f, row + step, w - 32.0f, step, UI_TEXT, why, true);
    row = row + 3.0f * step + gap;

    ui_text(UI_DIM, x + 16.0f, row, 0, "tratamento real");
    wrap_left_text(x + 16.0f, row + step, w - 32.0f, step, UI_TEXT, treat, true);
}

void draw_results()
{
    char line[128];
    char value[32];
    int count;
    const UiButton* buttons = screen_buttons(&count);
    // os mesmos abates que o HUD e o game over somam (QA de 01/12)
    int neutralized = threats_neutralized();
    float left = 88.0f;
    float right = 792.0f;
    float row;
    int report_row;
    int seal;
    int phase = current_phase() - 1;
    int seals_done = 0;
    Rank rank;
    ALLEGRO_COLOR bonus_color;
    ALLEGRO_COLOR stamp;

    if (phase < 0 || phase >= PHASE_COUNT)
    {
        phase = 0;
    }

    // a cena do hospital atras do relatorio do orgao
    if (hospital_opening)
    {
        ui_bitmap(hospital_opening, 0.0f, 0.0f, 0);
    }
    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H,
        UI_VEIL(170.0f / 255.0f));

    // o layout inteiro cabe acima da caixa de dialogo (y 504): a conversa do
    // hospital nao cobre mais a tabela nem o rodape (QA de 01/12)
    snprintf(line, sizeof(line), "Órgão %d concluído · %s", phase_position(phase),
        phase_short_name(phase));
    ui_text(UI_TEXT, SCREEN_W / 2, 18, ALLEGRO_ALIGN_CENTRE, line);
    draw_rule((float)SCREEN_W / 2, 40.0f, 400.0f, UI_FRAME);

    // estado do paciente entre os orgaos; o piso de 60 vale na passagem (#218)
    if (has_next_phase())
    {
        int vitals = (int)fmaxf(patient_vitals, VITALS_MIN_BETWEEN);
        const char* state = vitals >= 70 ? "estável" : (vitals >= 40 ? "em observação" : "grave");
        const char* next = "escolha a rota";

        if (!route_choice_pending())
        {
            int next_index = phase_at_position(phase_position(phase) + 1);

            if (next_index >= 0)
            {
                next = phase_short_name(next_index);
            }
        }

        snprintf(line, sizeof(line), "vitais do paciente: %s (%d) · a seguir: %s",
            state, vitals, next);
        ui_text(UI_DIM, SCREEN_W / 2, 52, ALLEGRO_ALIGN_CENTRE, line);
    }
    else
    {
        int vitals = (int)fmaxf(patient_vitals, 0.0f);
        const char* state = vitals >= 70 ? "estável" : (vitals >= 40 ? "em observação" : "grave");

        snprintf(line, sizeof(line), "vitais do paciente: %s (%d)", state, vitals);
        ui_text(UI_DIM, SCREEN_W / 2, 52, ALLEGRO_ALIGN_CENTRE, line);
    }

    // pontos do orgao: o que fecha a fase e o que a nota usa
    draw_panel(64.0f, 72.0f, 760.0f, 256.0f, UI_INK, UI_FRAME);
    ui_text(UI_AMBER, left, 84.0f, 0, "Pontos do órgão");

    snprintf(value, sizeof(value), "%d", organ_points());
    draw_stat(left, 106.0f, right, "pontos do órgão", value, UI_AMBER);

    snprintf(value, sizeof(value), "%d/%d", neutralized, threats_total());
    draw_stat(left, 128.0f, right, "ameaças eliminadas", value, UI_TEXT);

    snprintf(value, sizeof(value), "+%d", organ_room_bonus());
    draw_stat(left, 150.0f, right, "bônus de sala", value,
        organ_room_bonus() > 0 ? UI_GREEN : UI_DIM);

    snprintf(value, sizeof(value), "+%d", organ_combo_bonus());
    draw_stat(left, 172.0f, right, "combo", value,
        organ_combo_bonus() > 0 ? UI_GREEN : UI_DIM);

    snprintf(value, sizeof(value), "+%d", organ_boss_bonus());
    draw_stat(left, 194.0f, right, "bônus de chefe", value,
        organ_boss_bonus() > 0 ? UI_GREEN : UI_DIM);

    snprintf(value, sizeof(value), "%d", (int)fmaxf(patient_vitals, 0.0f));
    draw_stat(left, 216.0f, right, "vitais do paciente", value, UI_TEXT);

    snprintf(value, sizeof(value), "+%d", vitals_bonus_awarded());
    draw_stat(left, 238.0f, right, "bônus pelos vitais", value,
        vitals_bonus_awarded() > 0 ? UI_GREEN : UI_DIM);

    if (identification_bonus_awarded())
    {
        bonus_color = UI_GREEN;
        snprintf(value, sizeof(value), "+%d", IDENTIFICATION_BONUS);
    }
    else
    {
        bonus_color = UI_DIM;
        snprintf(value, sizeof(value), "não obtido");
    }

    draw_stat(left, 260.0f, right, "bônus de identificação", value, bonus_color);

    snprintf(value, sizeof(value), "%d", progress.wrong_decisions);
    draw_stat(left, 282.0f, right, "erros de arma", value,
        progress.wrong_decisions > 0 ? UI_RED : UI_DIM);

    for (seal = 0; seal < SEAL_COUNT; seal++)
    {
        if (seal_achieved(seal))
        {
            seals_done = seals_done + 1;
        }
    }

    snprintf(line, sizeof(line), "Selos da fase: %d/%d", seals_done, SEAL_COUNT);
    ui_text(seals_done == SEAL_COUNT ? UI_GREEN : UI_DIM, left, 306.0f, 0, line);

    // carimbo da nota: S, A, B ou C em letra grande
    rank = organ_rank(organ_points(), (float)match_time, patient_vitals,
        progress.wrong_decisions);
    stamp = rank_color(rank);

    draw_panel(856.0f, 72.0f, 360.0f, 256.0f, UI_INK, UI_FRAME);
    ui_text(UI_AMBER, 1036.0f, 84.0f, ALLEGRO_ALIGN_CENTRE, "NOTA DO ÓRGÃO");
    al_draw_rectangle(900.0f, 102.0f, 1172.0f, 242.0f, stamp, 4.0f);

    // a letra e a maior que cabe dentro da moldura (8 px de folga): com a fonte
    // real o 8x passava da borda de baixo e cobria o tempo do orgao (QA de 01/12)
    {
        float frame_h = 242.0f - 102.0f;
        float letter_scale = 8.0f;
        float letter_h;
        float letter_y;

        while (letter_scale > 1.0f
            && (float)ui_text_scaled_height(letter_scale) > frame_h - 8.0f)
        {
            letter_scale = letter_scale - 0.5f;
        }

        letter_h = (float)ui_text_scaled_height(letter_scale);
        letter_y = 102.0f + (frame_h - letter_h) / 2.0f;
        ui_text_scaled(stamp, 1036.0f, letter_y, ALLEGRO_ALIGN_CENTRE,
            rank_letter(rank), letter_scale);
    }

    snprintf(line, sizeof(line), "tempo do órgão: %02d:%02d",
        (int)match_time / 60, (int)match_time % 60);
    ui_text(UI_DIM, 1036.0f, 250.0f, ALLEGRO_ALIGN_CENTRE, line);

    // o mesmo contador do HUD e do game over: so as ameacas do orgao
    snprintf(line, sizeof(line), "ameaças lidas %d/%d",
        identified_threats(), identification_threat_goal());
    ui_text(UI_DIM, 1036.0f, 272.0f, ALLEGRO_ALIGN_CENTRE, line);
    ui_text(UI_DIM, 1036.0f, 294.0f, ALLEGRO_ALIGN_CENTRE,
        "tempo, vitais e erros");

    // o resumo educativo do orgao (#174, #202): "O que anotei"
    draw_panel(64.0f, 336.0f, 760.0f, 160.0f, UI_INK, UI_FRAME);
    ui_text(UI_AMBER, left, 348.0f, 0, "O que anotei");

    row = 370.0f;

    for (report_row = 0; report_row < 5; report_row++)
    {
        results_report_line(report_row, line, sizeof(line));
        draw_marked_text(left, row, UI_TEXT, line);
        row = row + 24.0f;
    }

    draw_buttons(buttons, count);

    draw_marked_text_aligned(1036.0f, 404.0f, UI_DIM, ALLEGRO_ALIGN_CENTRE,
        "[enter] também continua");

    // a ficha do chefe derrotado, num painel proprio; a conversa da medica so
    // entra depois que ela fecha (spec §4, 02/12)
    if (boss_sheet_open)
    {
        draw_boss_sheet(phase);
    }

#ifdef _DEBUG
    // contadores da #200 fora da interface normal: F1 liga e desliga (#202)
    if (show_debug)
    {
        snprintf(line, sizeof(line), "QA scans %d/%d decisoes %d/%d celulas %d",
            progress.scans_gram_positive, progress.scans_gram_negative,
            progress.correct_decisions, progress.wrong_decisions, progress.cell_attacks);
        // no canto de cima a esquerda: o F1 desenha fps e quadro no canto direito
        ui_text(UI_DIM, (float)UI_PAD, 8, 0, line);
    }
#endif
}

// painel do Top 10 por caso (#197, 3.0): as abas trocam o arquivo do ranking
static CaseId ranking_panel_case = CASE_LEO;

static void ranking_panel_tabs(float x, float y, float w)
{
    static const char* tabs[CASE_COUNT] = { "LÉO", "MALÁRIA", "CHAGAS", "TB" };
    float tw = w / (float)CASE_COUNT;
    int i;

    for (i = 0; i < CASE_COUNT; i++)
    {
        ALLEGRO_COLOR color = (int)ranking_panel_case == i ? UI_AMBER : UI_DIM;

        al_draw_rectangle(x + (float)i * tw + 4.0f, y + 1.0f,
            x + (float)(i + 1) * tw - 4.0f, y + 37.0f, color, 2.0f);
        ui_text(color, x + (float)i * tw + tw / 2.0f, y + 11.0f,
            ALLEGRO_ALIGN_CENTRE, tabs[i]);

        if ((int)ranking_panel_case == i)
        {
            al_draw_filled_rectangle(x + (float)i * tw + 12.0f, y + 33.0f,
                x + (float)(i + 1) * tw - 12.0f, y + 37.0f, UI_AMBER);
        }
    }
}

void ranking_panel_show(void)
{
    ranking_panel_case = current_case();
    ranking_select_case(ranking_panel_case);
    ranking_panel_open = true;
}

void ranking_panel_move(int step)
{
    int next = ((int)ranking_panel_case + step + CASE_COUNT) % CASE_COUNT;

    ranking_panel_case = (CaseId)next;
    ranking_select_case(ranking_panel_case);
}

void ranking_panel_close(void)
{
    // o painel e so leitura: o ranking da partida volta ao caso atual
    ranking_select_case(current_case());
    ranking_panel_open = false;
}

bool ranking_panel_click(float x, float y)
{
    float px = 354.0f;
    float py = 96.0f;
    float pw = 572.0f;

    if (x < px || x > px + pw || y < py || y > py + 430.0f)
    {
        ranking_panel_close();
        return true;
    }

    if (y >= py + 36.0f && y <= py + 72.0f)
    {
        int tab = (int)((x - px) / (pw / (float)CASE_COUNT));

        if (tab >= 0 && tab < CASE_COUNT)
        {
            ranking_panel_case = (CaseId)tab;
            ranking_select_case(ranking_panel_case);
        }

        return true;
    }

    ranking_panel_close();
    return true;
}

// painel do Top 10 (#197): posicao, nome e pontos; o registro novo em ambar
static void draw_ranking_panel(float x, float y, float w, int highlight, bool in_menu)
{
    char line[32];
    float first_row = in_menu ? y + 84.0f : y + 56.0f;
    int i;

    draw_panel(x, y, w, 430.0f, UI_INK, UI_FRAME);
    ui_text(UI_AMBER, x + w / 2.0f, y + 12.0f, ALLEGRO_ALIGN_CENTRE, "Top 10");

    if (in_menu)
    {
        ranking_panel_tabs(x, y + 36.0f, w);
    }

    if (ranking_count() == 0)
    {
        ui_text(UI_DIM, x + w / 2.0f, y + 212.0f, ALLEGRO_ALIGN_CENTRE,
            "nenhum recorde ainda");
        // a dica so no menu: na vitoria o paciente ja recebeu alta
        if (in_menu)
        {
            ui_text(UI_DIM, x + w / 2.0f, y + 244.0f, ALLEGRO_ALIGN_CENTRE,
                "vença um caso para entrar aqui");
        }
        return;
    }

    for (i = 0; i < ranking_count(); i++)
    {
        const RankingEntry* e = ranking_entry(i);
        float row = first_row + (float)i * 30.0f;
        ALLEGRO_COLOR color = i == highlight ? UI_AMBER : UI_TEXT;

        if (i == highlight)
        {
            al_draw_filled_rectangle(x + 8.0f, row - 6.0f, x + w - 8.0f, row + 22.0f, UI_HOVER);
        }

        snprintf(line, sizeof(line), "%2d", i + 1);
        ui_text(UI_DIM, x + 24.0f, row, 0, line);
        ui_text(color, x + 80.0f, row, 0, e->name);
        snprintf(line, sizeof(line), "%d", e->score);
        ui_text(color, x + w - 24.0f, row, ALLEGRO_ALIGN_RIGHT, line);
    }
}

// marcador de orgao no corpo da rota: elipse em pixel do corpo.png, em UI_SCALE
static void route_mark(float px, float py, float rx, float ry, ALLEGRO_COLOR color, float thickness)
{
    al_draw_ellipse((float)ROUTE_BODY_X + px * UI_SCALE, (float)ROUTE_BODY_Y + py * UI_SCALE,
        rx * UI_SCALE, ry * UI_SCALE, color, thickness);
}

// rota pelo corpo (D8c): o corpo do Leo com o sangue tratado, os vitais e as
// duas escolhas; a que fica por ultimo paga a espera
void draw_route()
{
    static const char* organs[2] = { "vírus nas vias aéreas", "fungos no pulmão" };
    static const char* costs[2] = {
        "deixar o pulmão por último: <r:+1 esporo no chão>",
        "deixar as vias aéreas por último: <r:vírus 3 s mais cedo>"
    };
    char line[96];
    int count;
    const UiButton* buttons = screen_buttons(&count);
    int vitals = (int)fmaxf(patient_vitals, VITALS_MIN_BETWEEN);
    const char* state = vitals >= 70 ? "estável" : (vitals >= 40 ? "em observação" : "grave");
    float lx = to_logical_x(mouse_x);
    float ly = to_logical_y(mouse_y);
    float map_y = camera.y;
    int hot = ui_focus;
    int k;

    // fundo: o mapa da Fase 1 parado e escuro, como nos Resultados
    if (world_map && map_y > (float)(al_get_bitmap_height(world_map) - SCREEN_H / WORLD_SCALE))
    {
        map_y = fmaxf(0.0f, (float)(al_get_bitmap_height(world_map) - SCREEN_H / WORLD_SCALE));
    }

    draw_phase_map(view_offset(camera.x), view_offset(map_y), (float)SCREEN_H);
    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H,
        UI_VEIL(200.0f / 255.0f));

    // o cursor em cima de um botao vale como foco para os marcadores
    for (k = 0; buttons != NULL && k < count; k++)
    {
        if (button_hit(&buttons[k], lx, ly))
        {
            hot = k;
        }
    }

    // o corpo, o sangue ja tratado e os dois orgaos que faltam
    draw_panel((float)ROUTE_BODY_X - 16.0f, (float)ROUTE_BODY_Y - 16.0f,
        (float)(ROUTE_BODY_W * UI_SCALE) + 32.0f, (float)(SCREEN_H - ROUTE_BODY_Y) + 8.0f, UI_INK, UI_FRAME);

    if (body_chart)
    {
        ui_bitmap(body_chart, (float)ROUTE_BODY_X, (float)ROUTE_BODY_Y, 0);
    }

    route_mark(ROUTE_MARK_HEART_X, ROUTE_MARK_HEART_Y, ROUTE_MARK_HEART_R, ROUTE_MARK_HEART_R, UI_GREEN, 3.0f);
    route_mark(ROUTE_MARK_AIRWAY_X, ROUTE_MARK_AIRWAY_Y, ROUTE_MARK_AIRWAY_RX, ROUTE_MARK_AIRWAY_RY,
        hot == 0 ? UI_AMBER : UI_DIM, hot == 0 ? 3.0f : 1.0f);
    route_mark(ROUTE_MARK_LUNG_LX, ROUTE_MARK_LUNG_Y, ROUTE_MARK_LUNG_W, ROUTE_MARK_LUNG_H,
        hot == 1 ? UI_AMBER : UI_DIM, hot == 1 ? 3.0f : 1.0f);
    route_mark(ROUTE_MARK_LUNG_RX, ROUTE_MARK_LUNG_Y, ROUTE_MARK_LUNG_W, ROUTE_MARK_LUNG_H,
        hot == 1 ? UI_AMBER : UI_DIM, hot == 1 ? 3.0f : 1.0f);
    ui_text(UI_GREEN, ROUTE_BODY_X + ROUTE_BODY_W * UI_SCALE / 2, ROUTE_BODY_Y + ROUTE_BODY_H * UI_SCALE,
        ALLEGRO_ALIGN_CENTRE, "sangue: tratado");

    // a coluna das escolhas
    draw_panel((float)(ROUTE_COL_X - ROUTE_COL_W / 2), (float)ROUTE_BODY_Y - 16.0f, (float)ROUTE_COL_W,
        (float)(SCREEN_H - ROUTE_BODY_Y) + 8.0f, UI_INK, UI_FRAME);
    ui_text(UI_TEXT, ROUTE_COL_X, 56, ALLEGRO_ALIGN_CENTRE, "Rota pelo corpo");
    draw_rule((float)ROUTE_COL_X, 84.0f, 400.0f, UI_FRAME);

    snprintf(line, sizeof(line), "vitais d%s %s: %s (%d)",
        cases[current_case()].article, cases[current_case()].first_name, state, vitals);
    ui_text(UI_DIM, ROUTE_COL_X, 100, ALLEGRO_ALIGN_CENTRE, line);
    ui_text(UI_TEXT, ROUTE_COL_X, 144, ALLEGRO_ALIGN_CENTRE, "Qual órgão o Nanobô trata agora?");
    ui_text(UI_DIM, ROUTE_COL_X, 176, ALLEGRO_ALIGN_CENTRE, "O outro espera, e a infecção dele avança.");

    for (k = 0; buttons != NULL && k < count && k < 2; k++)
    {
        float below = buttons[k].y + buttons[k].h;

        ui_text(hot == k ? UI_AMBER : UI_TEXT, ROUTE_COL_X, below + 16.0f, ALLEGRO_ALIGN_CENTRE, organs[k]);
        draw_marked_text_aligned((float)ROUTE_COL_X, below + 48.0f, UI_DIM, ALLEGRO_ALIGN_CENTRE, costs[k]);
    }

    draw_buttons(buttons, count);

    draw_marked_text_aligned((float)ROUTE_COL_X, 648.0f, UI_DIM, ALLEGRO_ALIGN_CENTRE,
        "[setas] escolhem · [enter] ou [clique] confirma");
}

void draw_victory()
{
    char line[160];
    char value[48];
    char timer_text[16];
    int total_seconds = (int)run_time;
    int count;
    const UiButton* buttons = screen_buttons(&count);
    const CaseInfo* info = &cases[current_case()];
    float left = 72.0f;
    float right = 604.0f;

    // o quarto de dia, leito arrumado: o paciente foi para casa; o veu segura o texto
    if (hospital_victory)
    {
        ui_bitmap(hospital_victory, 0.0f, 0.0f, 0);
    }
    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H, UI_VEIL(150.0f / 255.0f));

    ui_text(UI_TEXT, SCREEN_W / 2, 36, ALLEGRO_ALIGN_CENTRE, "Vitória");
    draw_rule((float)SCREEN_W / 2, 64.0f, 400.0f, UI_FRAME);

    // a alta do caso: o artigo do paciente entra na frase (02/12)
    snprintf(line, sizeof(line), "%s %s recebeu alta e vai para casa.",
        info->article[0] == 'a' ? "A" : "O", info->patient);
    ui_text(UI_TEXT, SCREEN_W / 2, 76, ALLEGRO_ALIGN_CENTRE, line);
    ui_text(UI_CYAN, SCREEN_W / 2, 108, ALLEGRO_ALIGN_CENTRE,
        "Anotei tudo o que aprendi. Obrigado por me guiar!");

    // o resultado da run, a esquerda
    draw_panel(48.0f, 148.0f, 580.0f, 184.0f, UI_INK, UI_FRAME);

    snprintf(value, sizeof(value), "%d", score);
    draw_stat(left, 168.0f, right, "pontuação final", value, UI_AMBER);

    // o total da run nunca fica abaixo do que foi eliminado (02/12)
    {
        int run_total = run_progress.threats > run_progress.neutralized
            ? run_progress.threats : run_progress.neutralized;

        snprintf(value, sizeof(value), "%d/%d", run_progress.neutralized, run_total);
    }
    draw_stat(left, 204.0f, right, "ameaças eliminadas", value, UI_TEXT);

    snprintf(value, sizeof(value), "%d/%d", run_progress.identified, run_progress.agents);
    draw_stat(left, 240.0f, right, "agentes identificados", value, UI_TEXT);

    snprintf(timer_text, sizeof(timer_text), "%02d:%02d", total_seconds / 60,
        total_seconds % 60);
    draw_stat(left, 276.0f, right, "tempo total", timer_text, UI_TEXT);

    // o Top 10 do caso, a direita, com o registro novo em destaque (#197)
    draw_ranking_panel(660.0f, 148.0f, 572.0f, ranking_highlight, false);

    // entrada do nome quando a pontuacao entra no Top 10 do caso (#81)
    draw_panel(48.0f, 348.0f, 580.0f, 168.0f, UI_INK, name_entry_active ? UI_AMBER : UI_FRAME);

    if (name_entry_active)
    {
        float tx = 80.0f;
        bool blink = (int)(al_get_time() * 2.0) % 2 == 0;

        ui_text(UI_AMBER, 338.0f, 364.0f, ALLEGRO_ALIGN_CENTRE, "novo recorde no Top 10!");
        draw_marked_text_aligned(338.0f, 396.0f, UI_DIM, ALLEGRO_ALIGN_CENTRE, "digite seu nome e tecle [enter]");
        al_draw_filled_rectangle(tx, 428.0f, 596.0f, 464.0f, UI_PANEL);
        al_draw_rectangle(tx + 1.0f, 429.0f, 595.0f, 463.0f, UI_FRAME, 2.0f);
        ui_text(UI_TEXT, tx + 12.0f, 438.0f, 0, name_entry);

        if (blink && name_entry_chars < RANKING_NAME_CHARS)
        {
            ui_text(UI_CYAN, tx + 12.0f + (float)ui_text_width(name_entry), 438.0f, 0, "_");
        }

        // o limite de 10 caracteres dito na tela
        draw_marked_text_aligned(338.0f, 480.0f, UI_DIM, ALLEGRO_ALIGN_CENTRE, "até 10 letras · [backspace] apaga");
    }
    else if (ranking_highlight >= 0)
    {
        snprintf(value, sizeof(value), "posição %d no Top 10", ranking_highlight + 1);
        ui_text(UI_GREEN, 338.0f, 404.0f, ALLEGRO_ALIGN_CENTRE, value);

        if (ranking_save_failed)
        {
            ui_text(UI_RED, 338.0f, 444.0f, ALLEGRO_ALIGN_CENTRE,
                "não foi possível gravar o recorde");
        }
    }
    else
    {
        ui_text(UI_DIM, 338.0f, 420.0f, ALLEGRO_ALIGN_CENTRE,
            "a pontuação não entrou no Top 10");
    }

    // com o nome sendo digitado, o botao espera a confirmacao
    if (!name_entry_active)
    {
        draw_buttons(buttons, count);
        draw_marked_text_aligned(SCREEN_W / 2, 676, UI_DIM, ALLEGRO_ALIGN_CENTRE,
            "[enter] volta ao menu");
    }
}

void draw_game_over()
{
    char value[32];
    char timer_text[16];
    int total_seconds = (int)run_time;
    int count;
    const UiButton* buttons = screen_buttons(&count);
    float left = 304.0f;
    float right = (float)SCREEN_W - 304.0f;

    // o quarto em luz baixa, monitor estavel: o Leo segue internado
    if (hospital_game_over)
    {
        ui_bitmap(hospital_game_over, 0.0f, 0.0f, 0);
    }
    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H, UI_VEIL(100.0f / 255.0f));

    ui_text(UI_RED, SCREEN_W / 2, 60, ALLEGRO_ALIGN_CENTRE, "GAME OVER");
    draw_rule((float)SCREEN_W / 2, 88.0f, 400.0f, UI_RED);
    // a equipe retira o Nanobo e diz por que; o paciente nao morre
    ui_text(UI_TEXT, SCREEN_W / 2, 104, ALLEGRO_ALIGN_CENTRE,
        game_over_patient ? "Os vitais do paciente caíram demais: a equipe retirou o Nanobô."
                          : "O Nanobô foi danificado: a equipe o retirou do corpo.");
    ui_text(UI_TEXT, SCREEN_W / 2, 136, ALLEGRO_ALIGN_CENTRE,
        "O paciente segue no tratamento convencional do hospital.");
    ui_text(UI_CYAN, SCREEN_W / 2, 168, ALLEGRO_ALIGN_CENTRE,
        "Anotei os meus erros. Vamos tentar de novo?");

    draw_panel(280.0f, 208.0f, 720.0f, 192.0f, UI_INK, UI_FRAME);

    snprintf(value, sizeof(value), "%d", score);
    draw_stat(left, 228.0f, right, "pontos", value, UI_TEXT);

    // as mesmas contas do orgao que o HUD e os resultados mostram (QA de 01/12)
    snprintf(value, sizeof(value), "%d/%d",
        threats_neutralized(), threats_total());
    draw_stat(left, 268.0f, right, "ameaças eliminadas", value, UI_TEXT);

    snprintf(value, sizeof(value), "%d/%d", identified_threats(), identification_threat_goal());
    draw_stat(left, 308.0f, right, "ameaças identificadas", value, UI_TEXT);

    snprintf(timer_text, sizeof(timer_text), "%02d:%02d", total_seconds / 60,
        total_seconds % 60);
    draw_stat(left, 348.0f, right, "tempo total", timer_text, UI_TEXT);

    draw_buttons(buttons, count);

    draw_marked_text_aligned(SCREEN_W / 2, 596, UI_DIM, ALLEGRO_ALIGN_CENTRE,
        "[enter] também escolhe o caso");
}

// ---------------------------------------------------------------
// inventario (02/12): tela que pausa a fase, com a grade 4x2 dos itens
// ---------------------------------------------------------------

#define INV_PANEL_X 120
#define INV_PANEL_Y 96
#define INV_PANEL_W 1040
#define INV_PANEL_H 528
#define INV_SLOT 112
#define INV_GAP 16
#define INV_COLS 4
#define INV_ROWS 2
#define INV_GRID_X 168
#define INV_GRID_Y 200
#define INV_INFO_X 712
#define INV_INFO_Y 200
#define INV_INFO_W 400
#define INV_STEP (INV_SLOT + INV_GAP)

// o destaque anda pela grade inteira; o item selecionado tem a moldura ambar
static int inventory_highlight = 0;

void inventory_enter(void)
{
    inventory_highlight = inventory_selected();
}

// espaco da grade sob o mouse; -1 fora de todos
static int inventory_slot_at(float lx, float ly)
{
    int col;
    int row;
    float ox;
    float oy;

    if (lx < (float)INV_GRID_X || ly < (float)INV_GRID_Y)
    {
        return -1;
    }

    col = (int)((lx - (float)INV_GRID_X) / (float)INV_STEP);
    row = (int)((ly - (float)INV_GRID_Y) / (float)INV_STEP);

    if (col < 0 || col >= INV_COLS || row < 0 || row >= INV_ROWS)
    {
        return -1;
    }

    ox = (float)(INV_GRID_X + col * INV_STEP);
    oy = (float)(INV_GRID_Y + row * INV_STEP);

    if (lx > ox + (float)INV_SLOT || ly > oy + (float)INV_SLOT)
    {
        return -1;
    }

    return row * INV_COLS + col;
}

void inventory_move(int drow, int dcol)
{
    int row = inventory_highlight / INV_COLS + drow;
    int col = inventory_highlight % INV_COLS + dcol;

    if (row < 0)
    {
        row = 0;
    }
    if (row >= INV_ROWS)
    {
        row = INV_ROWS - 1;
    }
    if (col < 0)
    {
        col = 0;
    }
    if (col >= INV_COLS)
    {
        col = INV_COLS - 1;
    }

    inventory_highlight = row * INV_COLS + col;
}

void inventory_hover(float lx, float ly)
{
    int slot = inventory_slot_at(lx, ly);

    if (slot >= 0)
    {
        inventory_highlight = slot;
    }
}

void inventory_choose(void)
{
    if (inventory_highlight < inventory_count())
    {
        inventory_select(inventory_highlight);
    }
}

bool inventory_click(float lx, float ly)
{
    int slot = inventory_slot_at(lx, ly);

    if (slot < 0)
    {
        return false;
    }

    inventory_highlight = slot;

    if (slot >= inventory_count())
    {
        return false;
    }

    inventory_select(slot);
    return true;
}

// descricao em linhas de ate a largura do painel da direita, sem markup
static float draw_inventory_wrapped(float x, float y, float width,
    ALLEGRO_COLOR color, const char* text)
{
    char line[160];
    size_t used = 0;
    const char* word = text;

    if (text == NULL || text[0] == '\0')
    {
        return y;
    }

    while (*word != '\0')
    {
        const char* end = word;
        size_t len;
        size_t take;

        while (*end != '\0' && *end != ' ')
        {
            end++;
        }

        len = (size_t)(end - word);

        // a palavra nao cabe na linha: fecha a linha antes dela
        if (used > 0)
        {
            char probe[160];
            size_t probe_len = used;
            size_t room = sizeof(probe) - probe_len - 2;
            size_t probe_word = len;

            memcpy(probe, line, used);
            probe[probe_len] = ' ';
            probe_len = probe_len + 1;

            if (probe_word > room)
            {
                probe_word = room;
            }

            memcpy(probe + probe_len, word, probe_word);
            probe_len = probe_len + probe_word;
            probe[probe_len] = '\0';

            if ((float)ui_text_width(probe) > width)
            {
                ui_text(color, x, y, 0, line);
                y = y + (float)ui_line_height() + 6.0f;
                used = 0;
            }
        }

        take = len;

        if (used > 0)
        {
            line[used] = ' ';
            used = used + 1;
        }

        if (used + take >= sizeof(line))
        {
            take = sizeof(line) - used - 1;
        }

        memcpy(line + used, word, take);
        used = used + take;
        line[used] = '\0';

        word = end;

        if (*word == ' ')
        {
            word++;
        }
    }

    if (used > 0)
    {
        ui_text(color, x, y, 0, line);
        y = y + (float)ui_line_height() + 6.0f;
    }

    return y;
}

void draw_inventory(void)
{
    char counter[24];
    char charges[24];
    char letter[2];
    int selected = inventory_selected();
    int count = inventory_count();
    int i;

    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H,
        UI_VEIL(215.0f / 255.0f));
    draw_panel((float)INV_PANEL_X, (float)INV_PANEL_Y, (float)INV_PANEL_W,
        (float)INV_PANEL_H, UI_INK, UI_FRAME);

    ui_text(UI_AMBER, (float)(INV_PANEL_X + 48), (float)(INV_PANEL_Y + 24), 0,
        "Inventário");
    snprintf(counter, sizeof(counter), "%d/%d", count, INVENTORY_SLOTS);
    ui_text(UI_DIM, (float)(INV_PANEL_X + INV_PANEL_W - 48),
        (float)(INV_PANEL_Y + 24), ALLEGRO_ALIGN_RIGHT, counter);

    // grade 4x2: o icone do item, as cargas no canto e as molduras
    for (i = 0; i < INVENTORY_SLOTS; i++)
    {
        int col = i % INV_COLS;
        int row = i / INV_COLS;
        float x = (float)(INV_GRID_X + col * INV_STEP);
        float y = (float)(INV_GRID_Y + row * INV_STEP);
        bool filled = i < count;

        al_draw_filled_rectangle(x, y, x + (float)INV_SLOT, y + (float)INV_SLOT,
            filled ? UI_SLOT : UI_VEIL(0.35f));
        al_draw_rectangle(x + 1.0f, y + 1.0f, x + (float)INV_SLOT - 1.0f,
            y + (float)INV_SLOT - 1.0f, UI_LINE, 2.0f);

        if (filled)
        {
            if (inventory_icon(i) == INV_ICON_PULSE && pulse_icon != NULL)
            {
                al_draw_scaled_bitmap(pulse_icon, 0.0f, 0.0f,
                    (float)al_get_bitmap_width(pulse_icon),
                    (float)al_get_bitmap_height(pulse_icon),
                    x + 24.0f, y + 24.0f, 64.0f, 64.0f, 0);
            }
            // o kit de G6PD usa o quadro 0 da folha dos dispositivos (02/12)
            else if (inventory_icon(i) == INV_ICON_KIT && dispositivos_sprite != NULL)
            {
                al_draw_scaled_bitmap(dispositivos_sprite, 0.0f, 0.0f, 16.0f, 16.0f,
                    x + 24.0f, y + 24.0f, 64.0f, 64.0f, 0);
            }
            else
            {
                // item sem arte propria: a inicial do nome no lugar do icone
                letter[0] = inventory_name(i)[0];
                letter[1] = '\0';

                if (letter[0] == '\0')
                {
                    letter[0] = '?';
                }

                ui_text_scaled(UI_TEXT, x + (float)INV_SLOT / 2.0f,
                    y + 20.0f, ALLEGRO_ALIGN_CENTRE, letter, 4.0f);
            }

            snprintf(charges, sizeof(charges), "%d", inventory_charges(i));
            ui_text(UI_DIM, x + (float)INV_SLOT - 12.0f,
                y + (float)INV_SLOT - 28.0f, ALLEGRO_ALIGN_RIGHT, charges);
        }

        // moldura ambar grossa: o item que o F usa agora
        if (i == selected)
        {
            al_draw_rectangle(x + 2.0f, y + 2.0f, x + (float)INV_SLOT - 2.0f,
                y + (float)INV_SLOT - 2.0f, UI_AMBER, 6.0f);
        }

        // destaque do teclado ou do mouse: moldura fina
        if (i == inventory_highlight && i != selected)
        {
            al_draw_rectangle(x + 7.0f, y + 7.0f, x + (float)INV_SLOT - 7.0f,
                y + (float)INV_SLOT - 7.0f, UI_TEXT, 2.0f);
        }
    }

    // coluna da direita: nome, o que o item faz e as cargas do destacado
    draw_panel((float)INV_INFO_X, (float)INV_INFO_Y, (float)INV_INFO_W, 240.0f,
        UI_VEIL(0.45f), UI_LINE);

    if (inventory_highlight < count)
    {
        ui_text(UI_AMBER, (float)(INV_INFO_X + 24), (float)(INV_INFO_Y + 20), 0,
            inventory_name(inventory_highlight));
        draw_inventory_wrapped((float)(INV_INFO_X + 24),
            (float)(INV_INFO_Y + 56), (float)(INV_INFO_W - 48), UI_TEXT,
            inventory_description(inventory_highlight));

        snprintf(charges, sizeof(charges), "cargas %d",
            inventory_charges(inventory_highlight));
        ui_text(UI_DIM, (float)(INV_INFO_X + 24),
            (float)(INV_INFO_Y + 200), 0, charges);
    }
    else
    {
        ui_text(UI_DIM, (float)(INV_INFO_X + 24), (float)(INV_INFO_Y + 20), 0,
            "espaço vazio");
    }

    // rodape: como anda, como escolhe e o que a moldura ambar quer dizer
    ui_text(UI_DIM, (float)(INV_PANEL_X + 48),
        (float)(INV_PANEL_Y + INV_PANEL_H - 76), 0,
        "moldura âmbar: o item que o [F] usa");
    ui_text(UI_DIM, (float)(INV_PANEL_X + 48),
        (float)(INV_PANEL_Y + INV_PANEL_H - 44), 0,
        "[setas] mover · [enter] ou [clique] escolher · [I] fechar");
}
