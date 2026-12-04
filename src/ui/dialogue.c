// conversas com a medica e falas curtas (contrato do 3.0, 29/11): a caixa
// grande da transicao, com retrato e maquina de escrever, e a linha do topo
// da faixa do mundo, que nao pausa o combate (F2c)
#include "dialogue.h"

#include "ui.h"
#include "../core/game.h"
#include "../core/options.h"
#include "../gameplay/boss.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

// caixa de 1180x200 no rodape, retrato de 64x64 desenhado em 2x
#define CONVERSATION_W 1180
#define CONVERSATION_H 200
#define CONVERSATION_X ((SCREEN_W - CONVERSATION_W) / 2)
#define CONVERSATION_Y (SCREEN_H - 16 - CONVERSATION_H)
#define CONVERSATION_PAD 16
#define CONVERSATION_PORTRAIT (PORTRAIT_PX * UI_SCALE)

// a fala fica 2,5 s no alto da faixa do mundo
#define BARK_TIME 2.5f
#define BARK_FADE_TIME 0.5f
#define BARK_Y 16.0f

static const Conversation* shown = NULL;
static int shown_line = 0;
static float shown_chars = 0.0f;

static BarkId bark_current = BARK_NONE;
static float bark_left = 0.0f;
static int bark_variant = 0;
static int bark_serial = 0;

// 30, 45 ou 70 caracteres por segundo, pela opcao de velocidade do texto
static float characters_per_second(void)
{
    if (options.text_speed <= 0)
    {
        return 30.0f;
    }

    if (options.text_speed >= 2)
    {
        return 70.0f;
    }

    return 45.0f;
}

// marca de cor <c:texto>: devolve os bytes de "<c:" ou 0 se ali nao comeca uma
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

static bool is_mark_char(char c)
{
    return c == '{' || c == '}' || c == '[' || c == ']' || c == '>';
}

// tamanho em bytes de uma letra utf-8
static int letter_length(const unsigned char* c)
{
    if ((*c & 0x80) == 0)
    {
        return 1;
    }

    if ((*c & 0xE0) == 0xC0)
    {
        return 2;
    }

    if ((*c & 0xF0) == 0xE0)
    {
        return 3;
    }

    return 4;
}

// quantas letras a caixa desenha, sem as marcas de cor e de termo
static int visible_chars(const char* text)
{
    const unsigned char* c = (const unsigned char*)text;
    int count = 0;

    if (text == NULL)
    {
        return 0;
    }

    while (*c != '\0')
    {
        int skip = color_mark_length((const char*)c);

        if (skip > 0)
        {
            c = c + skip;
            continue;
        }

        if (is_mark_char((char)*c))
        {
            c = c + 1;
            continue;
        }

        count = count + 1;
        c = c + letter_length(c);
    }

    return count;
}

// largura da proxima palavra; `end` recebe onde ela termina (espaco ou fim)
static float word_width(const unsigned char* start, const unsigned char** end)
{
    const unsigned char* c = start;
    float width = 0.0f;

    while (*c != '\0' && *c != ' ')
    {
        int skip = color_mark_length((const char*)c);
        char letter[8];
        int len;
        int i;

        if (skip > 0)
        {
            c = c + skip;
            continue;
        }

        if (is_mark_char((char)*c))
        {
            c = c + 1;
            continue;
        }

        len = letter_length(c);

        if (len > (int)sizeof(letter) - 1)
        {
            len = 1;
        }

        for (i = 0; i < len; i++)
        {
            letter[i] = (char)c[i];
        }

        letter[len] = '\0';
        width = width + (float)ui_text_width(letter);
        c = c + len;
    }

    *end = c;

    return width;
}

// texto revelado ate `chars`, quebrado por palavra e cortado no rodape da caixa
static void draw_revealed(const char* text, int chars, float x, float y,
    float max_x, float bottom_y)
{
    const unsigned char* c = (const unsigned char*)text;
    int drawn = 0;
    float cx = x;
    float line_step = (float)ui_line_height() + 4.0f;

    if (text == NULL)
    {
        return;
    }

    while (*c != '\0' && drawn < chars)
    {
        int skip = color_mark_length((const char*)c);
        const unsigned char* word_end;
        float width;

        if (skip > 0)
        {
            c = c + skip;
            continue;
        }

        if (is_mark_char((char)*c))
        {
            c = c + 1;
            continue;
        }

        // espaco: anda na linha e nunca comeca uma linha nova
        if (*c == ' ')
        {
            width = (float)ui_text_width(" ");

            if (cx + width <= max_x)
            {
                if (y + (float)ui_line_height() > bottom_y)
                {
                    return;
                }

                ui_text(UI_TEXT, cx, y, 0, " ");
                cx = cx + width;
            }

            drawn = drawn + 1;
            c = c + 1;
            continue;
        }

        // palavra inteira: se nao cabe no que resta da linha, desce antes dela
        width = word_width(c, &word_end);

        if (cx + width > max_x && cx > x)
        {
            cx = x;
            y = y + line_step;
        }

        while (c < word_end && drawn < chars)
        {
            char letter[8];
            int len = letter_length(c);
            int i;

            // a palavra pode ter marcas no meio: pula sem contar
            skip = color_mark_length((const char*)c);

            if (skip > 0)
            {
                c = c + skip;
                continue;
            }

            if (is_mark_char((char)*c))
            {
                c = c + 1;
                continue;
            }

            if (len > (int)sizeof(letter) - 1)
            {
                len = 1;
            }

            for (i = 0; i < len; i++)
            {
                letter[i] = (char)c[i];
            }

            letter[len] = '\0';
            width = (float)ui_text_width(letter);

            // palavra maior que a linha inteira: quebra no meio
            if (cx + width > max_x && cx > x)
            {
                cx = x;
                y = y + line_step;
            }

            if (y + (float)ui_line_height() > bottom_y)
            {
                return;
            }

            ui_text(UI_TEXT, cx, y, 0, letter);
            cx = cx + width;
            c = c + len;
            drawn = drawn + 1;
        }
    }
}

static const char* speaker_name(Speaker speaker)
{
    if (speaker == SPEAKER_DOCTOR)
    {
        return "Dra. Helena Prado";
    }

    if (speaker == SPEAKER_PATIENT)
    {
        return "Paciente";
    }

    return "Nanobô";
}

static ALLEGRO_COLOR speaker_color(Speaker speaker)
{
    if (speaker == SPEAKER_DOCTOR)
    {
        return UI_AMBER;
    }

    if (speaker == SPEAKER_PATIENT)
    {
        return UI_GREEN;
    }

    return UI_CYAN;
}

// retrato do paciente pelo caso do id da conversa (abertura_leo, alta_tb, ...)
static ALLEGRO_BITMAP* patient_portrait(const char* id)
{
    if (id == NULL)
    {
        return NULL;
    }

    if (strstr(id, cases[CASE_LEO].key) != NULL)
    {
        return portrait_leo;
    }

    if (strstr(id, cases[CASE_MALARIA].key) != NULL)
    {
        return portrait_paciente2;
    }

    if (strstr(id, cases[CASE_CHAGAS].key) != NULL)
    {
        return portrait_paciente3;
    }

    if (strstr(id, cases[CASE_TB].key) != NULL)
    {
        return portrait_paciente4;
    }

    return NULL;
}

static ALLEGRO_BITMAP* speaker_portrait(Speaker speaker, const char* id)
{
    if (speaker == SPEAKER_DOCTOR)
    {
        return portrait_medica;
    }

    if (speaker == SPEAKER_NANOBO)
    {
        return portrait_nanobo;
    }

    return patient_portrait(id);
}

// o card da anotacao so e desenhado na fase: nos Resultados, na abertura e no
// fichario ele nao pode segurar a conversa (02/12)
static bool card_blocks_conversation(void)
{
    return pending_card() != CARD_NONE && game_get_scene() == GAME_SCENE_GAME;
}

void conversation_open(const char* id)
{
    const Conversation* conversation;

    // o card da anotacao ja mostra o texto: a conversa espera o card fechar
    // (raia ui1, 02/12)
    if (card_blocks_conversation())
    {
        return;
    }

    conversation = conversation_find(id);

    if (conversation == NULL || conversation->count <= 0 || shown != NULL)
    {
        return;
    }

    shown = conversation;
    shown_line = 0;
    shown_chars = 0.0f;

    // ouvida: entra no fichario, mesmo que o jogador pule (F2c)
    codex_hear(id);
}

bool conversation_open_now(void)
{
    return shown != NULL;
}

void conversation_press(void)
{
    const char* text;
    int total;

    if (shown == NULL)
    {
        return;
    }

    text = shown->lines[shown_line].text;
    total = visible_chars(text);

    // primeiro toque completa a linha; o seguinte passa para a proxima
    if ((int)shown_chars < total)
    {
        shown_chars = (float)total;
        return;
    }

    if (shown_line + 1 < shown->count)
    {
        shown_line = shown_line + 1;
        shown_chars = 0.0f;
        return;
    }

    shown = NULL;
    shown_line = 0;
    shown_chars = 0.0f;
}

void conversation_skip(void)
{
    shown = NULL;
    shown_line = 0;
    shown_chars = 0.0f;
}

void conversation_tick(float dt)
{
    const char* text;
    int total;

    if (shown == NULL)
    {
        // a ui pede a proxima conversa; em combate o gameplay segura a fila e,
        // com um card na tela, a conversa espera o card fechar (raia ui1)
        const char* id;

        if (card_blocks_conversation())
        {
            return;
        }

        id = conversation_take();

        if (id != NULL)
        {
            conversation_open(id);
        }

        return;
    }

    text = shown->lines[shown_line].text;
    total = visible_chars(text);
    shown_chars = shown_chars + characters_per_second() * dt;

    if (shown_chars > (float)total)
    {
        shown_chars = (float)total;
    }
}

void draw_conversation(void)
{
    const DialogueLine* line;
    const char* name;
    ALLEGRO_COLOR color;
    ALLEGRO_BITMAP* portrait;
    float portrait_x = (float)(CONVERSATION_X + CONVERSATION_PAD);
    float portrait_y = (float)(CONVERSATION_Y + CONVERSATION_PAD);
    float text_x = portrait_x + (float)CONVERSATION_PORTRAIT + (float)CONVERSATION_PAD;
    float text_y = (float)(CONVERSATION_Y + CONVERSATION_PAD + ui_line_height() + 8);
    float text_right = (float)(CONVERSATION_X + CONVERSATION_W - CONVERSATION_PAD);
    float text_bottom = (float)(CONVERSATION_Y + CONVERSATION_H - CONVERSATION_PAD
        - ui_line_height() - 8);
    float footer_y = (float)(CONVERSATION_Y + CONVERSATION_H - CONVERSATION_PAD - ui_line_height());

    if (shown == NULL)
    {
        return;
    }

    line = &shown->lines[shown_line];
    name = speaker_name(line->speaker);
    color = speaker_color(line->speaker);
    portrait = speaker_portrait(line->speaker, shown->id);

    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H, UI_VEIL(0.35f));
    draw_panel((float)CONVERSATION_X, (float)CONVERSATION_Y,
        (float)CONVERSATION_W, (float)CONVERSATION_H, UI_INK, UI_FRAME);

    // retrato com moldura; sem bitmap, o quadro colorido do personagem fica
    draw_panel(portrait_x - 2.0f, portrait_y - 2.0f,
        (float)CONVERSATION_PORTRAIT + 4.0f, (float)CONVERSATION_PORTRAIT + 4.0f,
        UI_PANEL, UI_FRAME);

    if (portrait != NULL)
    {
        ui_bitmap(portrait, portrait_x, portrait_y, 0);
    }
    else
    {
        al_draw_filled_rectangle(portrait_x, portrait_y,
            portrait_x + (float)CONVERSATION_PORTRAIT,
            portrait_y + (float)CONVERSATION_PORTRAIT, color);
    }

    // nome na cor do personagem e o texto revelado letra a letra
    ui_text(color, text_x, (float)(CONVERSATION_Y + CONVERSATION_PAD), 0, name);

    draw_revealed(line->text, (int)shown_chars, text_x, text_y, text_right, text_bottom);

    ui_text(UI_DIM, (float)(CONVERSATION_X + CONVERSATION_W - CONVERSATION_PAD),
        footer_y, ALLEGRO_ALIGN_RIGHT, "ENTER avança · ESC pula");
}

void barks_tick(float dt)
{
    if (bark_left > 0.0f)
    {
        bark_left = bark_left - dt;

        if (bark_left <= 0.0f)
        {
            bark_left = 0.0f;
            bark_current = BARK_NONE;
        }
    }

    if (bark_current == BARK_NONE)
    {
        BarkId id = bark_take();

        if (id != BARK_NONE)
        {
            // a serial anda pelas variantes que existirem; o bark_text e a fonte
            if (bark_text(id, bark_serial) == NULL)
            {
                bark_serial = 0;
            }

            bark_current = id;
            bark_left = BARK_TIME;
            bark_variant = bark_serial;
            bark_serial = bark_serial + 1;
        }
    }
}

// orgao novo ou saida da fase: nenhuma fala da cena anterior continua na tela
void barks_reset(void)
{
    bark_current = BARK_NONE;
    bark_left = 0.0f;
    bark_variant = 0;
    bark_serial = 0;
}

void draw_barks(void)
{
    const char* text;
    float width;
    float x;
    float y = BARK_Y;
    float alpha = 1.0f;
    bool from_cursor = false;
    int card_target;
    int far_target;
    ALLEGRO_COLOR fill;
    ALLEGRO_COLOR border;
    ALLEGRO_COLOR color;

    if (bark_current == BARK_NONE)
    {
        return;
    }

    text = bark_text(bark_current, bark_variant);

    if (text == NULL)
    {
        text = bark_text(bark_current, 0);
    }

    if (text == NULL)
    {
        return;
    }

    // a fala desce para nao cobrir a ficha do scanner nem o aviso de objetivo,
    // que ocupam o alto da faixa do mundo
    card_target = scan_card_target(&from_cursor);
    far_target = far_card_target();

    if (boss_active())
    {
        // na sala do chefe o alto e da barra de vida e do cartao de entrada: a
        // fala vai para baixo, acima do HUD, da ficha do scanner e do aviso de
        // decisao, que fica no lugar logo acima da ficha (01/12)
        y = (float)PLAY_H - 100.0f;

        if (card_target != -1)
        {
            y = scan_card_y(card_target) - 84.0f;
        }
        else if (far_target != -1)
        {
            y = far_card_y(far_target) - 84.0f;
        }
    }
    else
    {
        if (card_target != -1 && scan_card_y(card_target) < (float)PLAY_H / 2.0f)
        {
            y = scan_card_y(card_target) + (float)CARD_H + 16.0f;
        }
        else if (far_target != -1 && far_card_y(far_target) < (float)PLAY_H / 2.0f)
        {
            y = far_card_y(far_target) + (float)FAR_CARD_H + 16.0f;
        }

        if (objective_notice_left() > 0.0f)
        {
            y = y + (float)NOTICE_H + 8.0f;

            if (objective_notice_goal() == GOAL_PHASE)
            {
                y = y + (float)ui_line_height() + 8.0f;
            }
        }
    }

    // esmaece no ultimo meio segundo da fala
    if (bark_left < BARK_FADE_TIME)
    {
        alpha = bark_left / BARK_FADE_TIME;
    }

    fill = faded_color(UI_INK, 0.92f * alpha);
    border = faded_color(UI_FRAME, alpha);
    color = faded_color(UI_WARM, alpha);

    width = (float)ui_text_width(text);
    x = floorf(((float)SCREEN_W - width) / 2.0f);

    draw_panel(x - (float)CONVERSATION_PAD, y - 8.0f, width + 2.0f * (float)CONVERSATION_PAD,
        32.0f, fill, border);
    ui_text(color, x, y, 0, text);
}
