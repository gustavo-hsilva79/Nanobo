// HUD do rodape e ficha do scanner que flutua na faixa do mundo
#include "../gameplay/boss.h"
#define _USE_MATH_DEFINES
#include "ui.h"
#include "../gameplay/level.h"
#include "dialogue.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../gameplay/items.h"
#include "../gameplay/score.h"
#include "../gameplay/puzzle.h"

// tampa de tecla do kit (ui_kit.c): o HUD desenha a tecla do Pulso com ela
float ui_key_cap(float x, float y, const char* name, float alpha);

// y de cada linha do HUD, contando de cima para baixo dentro do painel
static int hud_y(int line)
{
    return SCAN_PANEL_Y + HUD_MARGIN + line * HUD_LINE_H;
}

// a sala conta ameaca no HUD? a sala do chefe nunca: a barra de vida e a medida
// e os lacaios que ele solta mudariam o contador a cada segundo (QA de 01/12)
// sala de chefe: a barra do chefe ocupa o alto e os contadores de ameaca saem
// de cena, inclusive os identificados (02/12)
static bool hud_in_boss_room(void)
{
    const RoomDef* room = level_room(level_current_room());

    return room != NULL && room->type == ROOM_BOSS;
}

static bool hud_counts_threats(void)
{
    if (hud_in_boss_room())
    {
        return false;
    }

    return room_counts_threats();
}

// barra da recarga do ataque: segmento cheio quando o disparo esta liberado
static void draw_cooldown_bar(float x, float y, float fraction)
{
    int i;
    int checks = (int)floorf((1.0f - fraction) * (float)UI_BAR_SEGMENTS + 0.5f);

    for (i = 0; i < UI_BAR_SEGMENTS; i++)
    {
        float sx = x + (float)i * (float)(UI_SEG_W + UI_SEG_GAP);
        ALLEGRO_COLOR color = i < checks ? UI_AMBER : UI_SLOT;

        al_draw_filled_rectangle(sx, y, sx + (float)UI_SEG_W, y + (float)UI_SEG_H, color);
    }
}

// linha de rotulo a esquerda e valor a direita
void draw_stat(float x, float y, float right, const char* label, const char* value,
    ALLEGRO_COLOR color)
{
    ui_text(UI_DIM, x, y, 0, label);
    ui_text(color, right, y, ALLEGRO_ALIGN_RIGHT, value);
}

// ---------------------------------------------------------------
// painel do scanner: um instrumento, nao uma linha de log
// ---------------------------------------------------------------

static void draw_scan_swatch(Species species, bool misread, float x, float y)
{
    // só a bactéria tingida pelo Gram no mapa tem amostra (#M4); a micobactéria
    // é BAAR e os parasitas, aliados e células não passam pelo Gram (03/12)
    if (!species_is_bacterium(species) || species == SPECIES_MYCOBACTERIUM)
    {
        return;
    }

    al_draw_filled_rectangle(x, y + 2.0f, x + 16.0f, y + 18.0f,
        species_is_gram_positive(species) && !misread ? UI_PURPLE : UI_PINK);
}

// alvo da ficha do scanner: o agente sob o cursor ou a ultima leitura, enquanto
// ela segue ativa e ao alcance do scanner; sem alvo, a ficha some (#243)
int scan_card_target(bool* from_cursor)
{
    float lx = to_logical_x(mouse_x);
    float ly = to_logical_y(mouse_y);
    float dx;
    float dy;
    int target;

    *from_cursor = false;

    // cursor sobre o painel do HUD nao tem alvo: o clique ali nao escaneia
    if (lx >= 0.0f && lx < (float)SCREEN_W && ly >= 0.0f && ly < (float)PLAY_H)
    {
        target = pick_target_at(lx / WORLD_SCALE + camera.x, ly / WORLD_SCALE + camera.y);

        if (target != -1)
        {
            *from_cursor = true;
            return target;
        }
    }

    target = last_scan_target();

    if (target == -1 || !agents[target].active)
    {
        return -1;
    }

    dx = agents[target].x - player.x;
    dy = agents[target].y - player.y;

    if (dx * dx + dy * dy > (float)(SCAN_RANGE * SCAN_RANGE))
    {
        return -1;
    }

    return target;
}

// alvo da ficha curta: o agente sob o cursor fora do alcance do scanner, so
// na fase, sem a ficha normal e sem a roda aberta; -1 sem ele (review 03/12)
int far_card_target(void)
{
    float lx = to_logical_x(mouse_x);
    float ly = to_logical_y(mouse_y);
    bool from_cursor;

    if (game_get_scene() != GAME_SCENE_GAME || wheel_on_screen
        || pending_card() != CARD_NONE)
    {
        return -1;
    }

    if (lx < 0.0f || lx >= (float)SCREEN_W || ly < 0.0f || ly >= (float)PLAY_H)
    {
        return -1;
    }

    if (scan_card_target(&from_cursor) != -1)
    {
        return -1;
    }

    return scan_far_target_at(lx / WORLD_SCALE + camera.x, ly / WORLD_SCALE + camera.y);
}

// a ficha curta fica no mesmo lado em que a ficha normal ficaria
float far_card_y(int target)
{
    if (scan_card_y(target) < (float)PLAY_H / 2.0f)
    {
        return (float)CARD_MARGIN;
    }

    return (float)(PLAY_H - CARD_MARGIN - FAR_CARD_H);
}

// a ficha fica embaixo da faixa do mundo e sobe quando o alvo esta na metade
// de baixo, para nunca cobrir o agente que ela descreve (#243)
float scan_card_y(int target)
{
    // com a barra do chefe no alto, a ficha fica sempre embaixo (Task 7)
    if (boss_active())
    {
        return (float)(PLAY_H - CARD_MARGIN - CARD_H);
    }

    if (view_y(agents[target].y) * WORLD_SCALE > (float)PLAY_H / 2.0f)
    {
        return (float)CARD_MARGIN;
    }

    return (float)(PLAY_H - CARD_MARGIN - CARD_H);
}

// retrato 24x24 da ficha: silhueta antes da 1a leitura, como no mundo; a
// bacteria lida usa o sprite cinza da forma, tingido pelo Gram na 2a (SC-01)
static void draw_scan_portrait(int target, float x, float y)
{
    ALLEGRO_BITMAP* bmp;
    ALLEGRO_COLOR tint = al_map_rgb_f(1.0f, 1.0f, 1.0f);

    if (agents[target].layers == 0)
    {
        bmp = silhouette_sprite;
    }
    else if (agents[target].species == SPECIES_MYCOBACTERIUM)
    {
        // o bacilo da TB tem sprite proprio no mapa, sem o tingimento de Gram;
        // o MDR e o mesmo bacilo, mais escuro, como no world.c (03/12)
        bmp = species_sprite(SPECIES_MYCOBACTERIUM, agents[target].variant);

        if (agents[target].mdr)
        {
            tint = al_map_rgb_f(0.55f, 0.55f, 0.68f);
        }
    }
    else if (species_is_bacterium(agents[target].species))
    {
        bmp = bacteria_sprite(agents[target].shape, agents[target].variant);

        if (agents[target].layers >= MAX_LAYERS)
        {
            tint = species_is_gram_positive(agents[target].species) && !agents[target].misread
                ? GRAM_POS_TINT : GRAM_NEG_TINT;
        }
    }
    else
    {
        bmp = species_sprite(agents[target].species, agents[target].variant);
    }

    al_draw_tinted_scaled_bitmap(bmp, tint, 0.0f, 0.0f,
        (float)al_get_bitmap_width(bmp), (float)al_get_bitmap_height(bmp),
        x, y, (float)CARD_PORTRAIT, (float)CARD_PORTRAIT, 0);
}

// ficha curta: o retrato do alvo e o aviso de que ele esta longe (review 03/12)
void draw_far_card(int target, float card_y)
{
    draw_panel(16.0f, card_y, (float)SCREEN_W - 32.0f, (float)FAR_CARD_H, UI_PANEL, UI_FRAME);
    draw_scan_portrait(target, 28.0f, card_y + 8.0f);
    ui_text(UI_AMBER, (float)CARD_TEXT_X,
        card_y + ((float)FAR_CARD_H - (float)ui_line_height()) / 2.0f, 0, scan_far_text);
}

// um marcador de camada: quadrado 6x6 e o rotulo; devolve o x depois dele
static float draw_scan_marker(float x, float y, ALLEGRO_COLOR color, bool lit, const char* label)
{
    al_draw_filled_rectangle(x, y + 2.0f, x + (float)CARD_MARK, y + 2.0f + (float)CARD_MARK, color);
    ui_text(lit ? UI_TEXT : UI_DIM, x + (float)CARD_MARK + 8.0f, y, 0, label);

    return x + (float)CARD_MARK + 8.0f + (float)ui_text_width(label);
}

void draw_scan_card(int target, bool from_cursor, float card_y)
{
    int text_x = CARD_TEXT_X;
    int row_state = (int)card_y + 12;
    int row_info = row_state + CARD_ROW_H;
    int row_action = row_info + CARD_ROW_H;
    const char* state;
    const char* category;
    const char* source;
    const char* second_label;
    ALLEGRO_COLOR source_color;
    ALLEGRO_COLOR second_color;
    float marks_x;
    bool is_bacteria = species_is_bacterium(agents[target].species);

    draw_panel(16.0f, card_y, (float)SCREEN_W - 32.0f, (float)CARD_H, UI_PANEL, UI_FRAME);
    draw_scan_portrait(target, 28.0f, card_y + 10.0f);

    // de onde vem a leitura: o cursor manda, a ultima leitura e o retorno (#199)
    if (from_cursor)
    {
        source = " · alvo sob o cursor";
        source_color = UI_CYAN;
    }
    else
    {
        source = " · última leitura";
        source_color = UI_DIM;
    }

    if (agents[target].layers == 0)
    {
        state = "Alvo detectado";
    }
    else if (agents[target].layers < MAX_LAYERS)
    {
        state = "Leitura incompleta";
    }
    else
    {
        state = "Identificação concluída";
    }

    // a categoria so e desenhada sem leitura, entao a celula e sempre "celula"
    if (agents[target].species == SPECIES_CELL)
    {
        category = "célula";
    }
    else if (agents[target].species == SPECIES_VIRUS)
    {
        category = "vírus";
    }
    else if (species_is_fungus(agents[target].species))
    {
        category = "fungo";
    }
    else
    {
        category = "bactéria";
    }

    ui_text(UI_AMBER, (float)text_x, (float)row_state, 0, state);
    ui_text(source_color, (float)(text_x + ui_text_width(state)),
        (float)row_state, 0, source);
    // a categoria so aparece sem leitura: depois, as linhas 1 e 2 ja dizem o
    // tipo e a linha de estado precisa do espaco para os marcadores
    marks_x = (float)(SCREEN_W - 32);

    if (agents[target].layers == 0)
    {
        ui_text(UI_TEXT, (float)(SCREEN_W - 32), (float)row_state,
            ALLEGRO_ALIGN_RIGHT, category);
        marks_x = marks_x - (float)(ui_text_width(category) + 16);
    }

    // marcadores das 2 camadas, encostados a direita: forma acende na 1a;
    // o 2o acende na 2a e fica verde com a identificacao (SC-11 a SC-13)
    second_label = is_bacteria ? "Gram e espécie" : "estrutura";
    marks_x = marks_x
        - (float)(2 * (CARD_MARK + 8) + 16)
        - (float)ui_text_width("forma") - (float)ui_text_width(second_label);
    second_color = UI_SLOT;

    if (agents[target].layers >= MAX_LAYERS)
    {
        second_color = agents[target].identified ? UI_GREEN : UI_AMBER;
    }

    marks_x = draw_scan_marker(marks_x, (float)row_state,
        agents[target].layers >= 1 ? UI_AMBER : UI_SLOT, agents[target].layers >= 1, "forma");
    draw_scan_marker(marks_x + 16.0f, (float)row_state, second_color,
        agents[target].layers >= MAX_LAYERS, second_label);

    if (agents[target].layers == 0)
    {
        draw_marked_text((float)text_x, (float)row_info, UI_TEXT,
            "[botão direito]: escanear");
        ui_text(UI_DIM, (float)text_x, (float)row_action, 0,
            "cada clique revela uma camada");
        return;
    }

    // camada 1: so a forma, sem amostra de cor que entregue o grupo (#214)
    if (agents[target].layers < MAX_LAYERS)
    {
        ui_text(UI_TEXT, (float)(text_x + 24), (float)row_info, 0,
            layer_one_text(target));
        draw_marked_text((float)text_x, (float)row_action, UI_DIM,
            is_bacteria
                ? "[botão direito] de novo: revela a coloração de Gram"
                : "[botão direito] de novo: conclui a leitura");
        return;
    }

    // camada 2: coloracao, estrutura e o que a celula e, sem indicar a arma (#214)
    draw_scan_swatch(agents[target].species, agents[target].misread,
        (float)text_x, (float)row_info);
    draw_marked_text((float)(text_x + 24), (float)row_info, UI_WARM,
        layer_two_text(target));
    ui_text(UI_WARM, (float)text_x, (float)row_action, 0,
        layer_two_reason(target));
}

// moldura da barra de vida e os segmentos cheios tingidos (10 de 5x4)
static void draw_life_bar(ALLEGRO_BITMAP* frame, float x, float y, int segments, ALLEGRO_COLOR color)
{
    int i;

    ui_bitmap(frame, x, y, 0);

    for (i = 0; i < segments && i < LIFE_SEGMENTS; i++)
    {
        ui_tinted_bitmap(bar_segment, color, x + 4.0f + 12.0f * (float)i, y + 4.0f, 0);
    }
}
// icone de cada arma no HUD, ao lado do nome
static ALLEGRO_BITMAP* weapon_icon(Laser laser)
{
    switch (laser)
    {
    case LASER_GRAM_POSITIVE:
        return rupture_icon;
    case LASER_NEUTRALIZE:
        return antibody_icon;
    case LASER_LYSE:
        return lyse_icon;
    case LASER_PERFORATE:
        return perforate_icon;
    // itens e armas do 3.0 (icones da Task 12)
    case LASER_SCALPEL:
        return scalpel_icon;
    case LASER_NARROW:
        return narrow_icon;
    case LASER_SCHIZONTICIDE:
        return schizonticide_icon;
    case LASER_RADICAL:
        return radical_icon;
    case LASER_TRYPANOCIDE:
        return trypanocide_icon;
    case LASER_COMBINED:
        return combined_icon;
    case LASER_GRAM_NEGATIVE:
    default:
        return dissolution_icon;
    }
}

// nome da arma sozinho, sem o alvo: na luta do chefe o HUD troca o alvo pelo
// corpo vulneravel dele (02/12)
static const char* weapon_title(Laser laser)
{
    switch (laser)
    {
    case LASER_GRAM_POSITIVE:
        return "<wR:Ruptura>";
    case LASER_NEUTRALIZE:
        return "<wN:Neutralização>";
    case LASER_LYSE:
        return "<wT:Ataque T>";
    case LASER_PERFORATE:
        return "<wF:Perfuração>";
    case LASER_SCALPEL:
        return "<wR:Bisturi>";
    case LASER_NARROW:
        return "<wN:Espectro estreito>";
    case LASER_SCHIZONTICIDE:
        return "<wS:Esquizonticida>";
    case LASER_RADICAL:
        return "<wS:Cura radical>";
    case LASER_TRYPANOCIDE:
        return "<wS:Tripanocida>";
    case LASER_COMBINED:
        return "<wS:Tratamento combinado>";
    case LASER_GRAM_NEGATIVE:
    default:
        return "<wD:Dissolução>";
    }
}

// alvo do HUD na luta do chefe: o chefe, nao o bicho comum da fase (no chagoma,
// "Tripanocida · Chagoma de inoculação"); sem acesso ao texto da fase, o nome
// do chefe basta (02/12)
static const char* boss_weapon_label(Laser laser)
{
    static char label[96];

    snprintf(label, sizeof(label), "%s · %s", weapon_title(laser),
        boss_name(boss.kind));
    return label;
}

// nome da arma e o que ela atinge, na cor dela (<wX:...>)
static const char* weapon_label(Laser laser)
{
    switch (laser)
    {
    case LASER_GRAM_POSITIVE:
        return "<wR:Ruptura> · parede";
    case LASER_NEUTRALIZE:
        return "<wN:Neutralização> · vírus livre";
    case LASER_LYSE:
        return "<wT:Ataque T> · célula infectada";
    case LASER_PERFORATE:
        return "<wF:Perfuração> · antifúngico";
    // armas dos itens do orgao (task 6); o nome segue a spec 6.1
    case LASER_SCALPEL:
        return "<wR:Bisturi> · corta amarras";
    case LASER_NARROW:
        return "<wN:Espectro estreito> · Gram+";
    case LASER_SCHIZONTICIDE:
        return "<wS:Esquizonticida> · dentro da hemácia";
    case LASER_RADICAL:
        return "<wS:Cura radical> · hipnozoíto";
    case LASER_TRYPANOCIDE:
        return "<wS:Tripanocida> · tripomastigota";
    case LASER_COMBINED:
        return "<wS:Tratamento combinado> · bacilo de Koch";
    case LASER_GRAM_NEGATIVE:
    default:
        return "<wD:Dissolução> · membrana";
    }
}

// minimapa do orgao (02/12): a miniatura real das salas no canto de cima da
// faixa do mundo, com a nevoa de guerra da raia ui1 (a pausa amplia)
static void draw_minimap(void)
{
    float x0;
    float y0;

    if (level_room_count() <= 0)
    {
        return;
    }

    x0 = (float)SCREEN_W - (float)MINIMAP_MARGIN - (float)MINIMAP_W;
    y0 = (float)MINIMAP_MARGIN;

    // o painel acompanha as linhas de salas do orgao: sem faixa vazia embaixo
    {
        int rows = 1;
        int r;
        float h;

        for (r = 0; r < level_room_count(); r++)
        {
            const RoomDef* def = level_room(r);

            if (def != NULL && def->gy + 1 > rows)
            {
                rows = def->gy + 1;
            }
        }

        h = (float)(rows * ROOM_ROWS * MINIMAP_TILE_SCALE + (rows - 1) * MINIMAP_GAP
            + 2 * MINIMAP_PAD);
        draw_panel(x0, y0, (float)MINIMAP_W, h, UI_VEIL(0.72f), UI_FRAME);
    }
    draw_organ_map(x0 + (float)MINIMAP_PAD, y0 + (float)MINIMAP_PAD,
        MINIMAP_TILE_SCALE, false);
}

// ---------------------------------------------------------------
// estacao de coloracao (Task 9): sobreposicao de 4 reagentes
// ---------------------------------------------------------------

#define STATION_PANEL_X 320.0f
#define STATION_PANEL_Y 120.0f
#define STATION_PANEL_W 640.0f
#define STATION_PANEL_H 400.0f
#define STATION_BTN_X 360.0f
#define STATION_BTN_W 560.0f
#define STATION_BTN_H 42.0f
#define STATION_BTN_Y 200.0f
#define STATION_BTN_GAP 10.0f

// reagentes do Gram por indice: a tela os mostra embaralhados (03/12), com o
// numero da posicao na frente
static const char* gram_reagent_names[4] =
{
    "Cristal violeta",
    "Iodo",
    "Álcool (segure)",
    "Safranina"
};

static const char* zn_station_labels[4] =
{
    "1 Carbolfucsina",
    "2 Calor",
    "3 Álcool-ácido (segure)",
    "4 Azul de metileno"
};

// placa de agar do antibiograma (03/12): o tapete de bacteria cobre a placa e
// o halo em volta do disco e o agar limpo, onde o remedio impediu o crescimento
#define PLATE_CX (STATION_PANEL_X + 134.0f)
#define PLATE_CY (STATION_PANEL_Y + 190.0f)
#define PLATE_R 110.0f
#define PLATE_DISC_R 16.0f
#define PLATE_DISC_DIST 60.0f
#define PLATE_BTN_X (STATION_PANEL_X + 296.0f)
#define PLATE_BTN_Y (STATION_PANEL_Y + 130.0f)
#define PLATE_BTN_W 320.0f

static void station_button(int i, float* x, float* y, float* w, float* h)
{
    *x = STATION_BTN_X;
    *y = STATION_BTN_Y + (float)i * (STATION_BTN_H + STATION_BTN_GAP);
    *w = STATION_BTN_W;
    *h = STATION_BTN_H;
}

// botao do disco na legenda da placa: a tecla e o remedio de cada posicao
static void plate_button(int i, float* x, float* y, float* w, float* h)
{
    *x = PLATE_BTN_X;
    *y = PLATE_BTN_Y + (float)i * (STATION_BTN_H + STATION_BTN_GAP);
    *w = PLATE_BTN_W;
    *h = STATION_BTN_H;
}

static int station_overlay_hit(float lx, float ly)
{
    int i;
    bool plate = station_plate_stage();

    for (i = 0; i < (plate ? ANTIBIOGRAM_DISCS : 4); i++)
    {
        float x;
        float y;
        float w;
        float h;

        if (plate)
        {
            plate_button(i, &x, &y, &w, &h);
        }
        else
        {
            station_button(i, &x, &y, &w, &h);
        }

        if (lx >= x && lx < x + w && ly >= y && ly < y + h)
        {
            return i;
        }
    }

    return -1;
}

bool station_overlay_click(int button, float lx, float ly)
{
    int hit;

    if (!station_active())
    {
        return false;
    }

    // qualquer clique e da sobreposicao: o painel esta por cima do mundo
    if (button != 1)
    {
        return true;
    }

    hit = station_overlay_hit(lx, ly);

    // o botao segue a posicao, como a tecla: o do alcool segura (03/12)
    if (hit >= 0)
    {
        station_key_down(hit);
        return true;
    }

    if (lx < STATION_PANEL_X || lx >= STATION_PANEL_X + STATION_PANEL_W
        || ly < STATION_PANEL_Y || ly >= STATION_PANEL_Y + STATION_PANEL_H)
    {
        station_close();
    }

    return true;
}

void station_overlay_release(void)
{
    if (station_active())
    {
        station_hold_decolor(false);
    }
}

// etapa 3 do antibiograma: a placa da amostra com os 3 discos e a legenda
static void draw_plate_overlay(void)
{
    int plate = station_plate_index();
    const char* name = station_plate_sample_name();
    char line[48];
    int i;
    float x;
    float y;
    float w;
    float h;

    draw_panel(STATION_PANEL_X, STATION_PANEL_Y, STATION_PANEL_W, STATION_PANEL_H,
        UI_PANEL, UI_FRAME);
    ui_text(UI_WARM, STATION_PANEL_X + 24.0f, STATION_PANEL_Y + 16.0f, 0, "Antibiograma");
    ui_text(UI_DIM, STATION_PANEL_X + 24.0f, STATION_PANEL_Y + 42.0f, 0,
        name != NULL ? name : "");

    // marcador das 2 placas, no canto do titulo
    for (i = 0; i < ANTIBIOGRAM_SAMPLES; i++)
    {
        float dx = STATION_PANEL_X + STATION_PANEL_W - 24.0f
            - (float)(ANTIBIOGRAM_SAMPLES - i) * 24.0f;
        ALLEGRO_COLOR color = i < plate ? UI_GREEN : (i == plate ? UI_AMBER : UI_SLOT);

        al_draw_filled_rectangle(dx, STATION_PANEL_Y + 18.0f, dx + 16.0f,
            STATION_PANEL_Y + 34.0f, color);
    }

    al_draw_filled_circle(PLATE_CX, PLATE_CY, PLATE_R + 6.0f, UI_FRAME);
    al_draw_filled_circle(PLATE_CX, PLATE_CY, PLATE_R, al_map_rgb(196, 172, 104));

    for (i = 0; i < ANTIBIOGRAM_DISCS; i++)
    {
        float angle = -1.5707963f + (float)i * 2.0943951f;
        float dx = PLATE_CX + cosf(angle) * PLATE_DISC_DIST;
        float dy = PLATE_CY + sinf(angle) * PLATE_DISC_DIST;
        float halo = station_plate_halo(i) * (float)UI_SCALE;

        snprintf(line, sizeof(line), "%d", i + 1);
        al_draw_filled_circle(dx, dy, PLATE_DISC_R + halo, al_map_rgb(96, 84, 58));
        al_draw_filled_circle(dx, dy, PLATE_DISC_R, al_map_rgb(236, 232, 220));
        al_draw_circle(dx, dy, PLATE_DISC_R, UI_FRAME, 1.0f);
        ui_text(UI_INK, dx, dy - 8.0f, ALLEGRO_ALIGN_CENTRE, line);
    }

    snprintf(line, sizeof(line), "placa %d de %d", plate + 1, ANTIBIOGRAM_SAMPLES);
    ui_text(UI_TEXT, PLATE_BTN_X, STATION_PANEL_Y + 96.0f, 0, line);

    for (i = 0; i < ANTIBIOGRAM_DISCS; i++)
    {
        int disc = station_plate_disc(i);

        plate_button(i, &x, &y, &w, &h);
        draw_panel(x, y, w, h, UI_PANEL, UI_FRAME);
        snprintf(line, sizeof(line), "%d %s", i + 1,
            disc >= 0 ? laser_name((Laser)disc) : "");
        ui_text(UI_TEXT, x + 12.0f, y + 13.0f, 0, line);
    }

    ui_text(UI_DIM, STATION_PANEL_X + 24.0f, STATION_PANEL_Y + 316.0f, 0,
        "halo grande: o remédio age");
    ui_text(UI_DIM, STATION_PANEL_X + 24.0f, STATION_PANEL_Y + 360.0f, 0,
        "1 a 3 escolhem o disco · E fecha");
}

static void draw_station_overlay(void)
{
    bool zn;
    int step;
    int i;
    float x;
    float y;
    float w;
    float h;

    if (!station_active())
    {
        return;
    }

    if (station_plate_stage())
    {
        draw_plate_overlay();
        return;
    }

    zn = station_is_zn();
    step = station_step();

    draw_panel(STATION_PANEL_X, STATION_PANEL_Y, STATION_PANEL_W, STATION_PANEL_H,
        UI_PANEL, UI_FRAME);
    ui_text(UI_WARM, STATION_PANEL_X + 24.0f, STATION_PANEL_Y + 16.0f, 0,
        "Estação de coloração");
    ui_text(UI_DIM, STATION_PANEL_X + 24.0f, STATION_PANEL_Y + 42.0f, 0,
        zn ? "Ziehl-Neelsen" : "Coloração de Gram");

    // marcador dos 4 passos, no canto do titulo
    for (i = 0; i < 4; i++)
    {
        float dx = STATION_PANEL_X + STATION_PANEL_W - 24.0f - (float)(4 - i) * 24.0f;
        ALLEGRO_COLOR color = i < step ? UI_GREEN : (i == step ? UI_AMBER : UI_SLOT);

        al_draw_filled_rectangle(dx, STATION_PANEL_Y + 18.0f, dx + 16.0f,
            STATION_PANEL_Y + 34.0f, color);
    }

    for (i = 0; i < 4; i++)
    {
        int reagent = station_slot_reagent(i);
        char label[48];

        station_button(i, &x, &y, &w, &h);

        if (zn)
        {
            draw_panel(x, y, w, h, i == step ? UI_SLOT : UI_PANEL,
                i == step ? UI_AMBER : UI_FRAME);
            ui_text(i <= step ? UI_TEXT : UI_DIM, x + 12.0f, y + 13.0f, 0,
                zn_station_labels[i]);
        }
        else
        {
            // no Gram a tela nao aponta o proximo: so marca o que ja foi
            bool done = reagent >= 0 && reagent < step;

            snprintf(label, sizeof(label), "%d %s", i + 1,
                reagent >= 0 ? gram_reagent_names[reagent] : "");
            draw_panel(x, y, w, h, done ? UI_SLOT : UI_PANEL, done ? UI_GREEN : UI_FRAME);
            ui_text(done ? UI_GREEN : UI_TEXT, x + 12.0f, y + 13.0f, 0, label);
        }

        // barra do alcool segurado dentro do botao do passo
        if (reagent == 2 && step == 2 && (zn || station_hold_progress() > 0.0f))
        {
            float fill = station_hold_progress();
            float bx = x + w - 128.0f;

            al_draw_filled_rectangle(bx, y + 15.0f, bx + 112.0f, y + 27.0f, UI_INK);
            al_draw_filled_rectangle(bx, y + 15.0f, bx + 112.0f * fill, y + 27.0f,
                station_overdone() ? UI_RED : UI_AMBER);
            al_draw_rectangle(bx, y + 15.0f, bx + 112.0f, y + 27.0f, UI_FRAME, 1.0f);
        }
    }

    ui_text(UI_DIM, STATION_PANEL_X + 24.0f, STATION_PANEL_Y + 292.0f, 0,
        zn ? "siga a ordem dos reagentes" : "a ordem da coloração está no fichário");

    if (station_overdone())
    {
        ui_text(UI_RED, STATION_PANEL_X + 24.0f, STATION_PANEL_Y + 316.0f, 0,
            "álcool demais: a Gram+ parece Gram-");
    }
    else
    {
        ui_text(UI_DIM, STATION_PANEL_X + 24.0f, STATION_PANEL_Y + 316.0f, 0,
            zn ? "no álcool-ácido, segure 0,5 a 1,5 s"
                : "no álcool, segure 0,5 a 1,5 s");
    }

    ui_text(UI_DIM, STATION_PANEL_X + 24.0f, STATION_PANEL_Y + 360.0f, 0,
        "1 a 4 escolhem · E fecha");
}

// barra do chefe no alto da faixa do mundo (Task 7, spec secao 10): o nome so
// aparece depois da 1a camada lida; antes dela, "?"
static void draw_boss_bar(void)
{
    const char* name;
    float x;
    float y;
    float w = 560.0f;
    float h = 48.0f;
    float fraction;
    int filled;
    int i;

    if (!boss_active())
    {
        return;
    }

    name = boss.scanned_layers > 0 ? boss_name(boss.kind) : "?";

    if (name == NULL || name[0] == '\0')
    {
        name = "?";
    }

    x = ((float)SCREEN_W - w) / 2.0f;
    y = 12.0f;

    draw_panel(x, y, w, h, UI_INK, UI_RED);
    ui_text(UI_WARM, x + 16.0f, y + 6.0f, 0, name);

    // vida em 10 segmentos, ambar ate a metade e vermelho depois
    fraction = boss_hp_fraction();
    filled = (int)ceilf(fraction * (float)LIFE_SEGMENTS);

    for (i = 0; i < LIFE_SEGMENTS; i++)
    {
        float sx = x + 16.0f + (float)i * 52.0f;

        al_draw_filled_rectangle(sx, y + 28.0f, sx + 48.0f, y + 38.0f,
            i < filled ? (fraction > 0.5f ? UI_AMBER : UI_RED) : UI_SLOT);
    }
}

// dica do Pulso, uma vez por partida (raia ui1, 02/12): fica 4 s acima da
// ficha do scanner de baixo e do aviso de decisao
static double pulse_hint_until = 0.0;

// ECG do ciclo (02/12): P (0,85 a 0,95), QRS (0 a 0,05) e T (0,20 a 0,30) em
// fase com o mundo, desenhado com traco de 1 px dentro da barra de 64x8
static float ecg_wave(float phase)
{
    if (phase >= 0.85f && phase < 0.95f)
    {
        return 2.0f * sinf((phase - 0.85f) / 0.10f * (float)M_PI);
    }

    if (phase < 0.02f)
    {
        return -1.5f;
    }

    if (phase < 0.05f)
    {
        return 5.0f * sinf((phase - 0.02f) / 0.03f * (float)M_PI);
    }

    if (phase >= 0.20f && phase < 0.30f)
    {
        return 3.0f * sinf((phase - 0.20f) / 0.10f * (float)M_PI);
    }

    return 0.0f;
}

// a barra de ECG e arte 64x8 desenhada em UI_SCALE a partir de x 56; o traco
// fica dentro dela, com o ponto de agora na borda direita
static void draw_ecg_trace(float x, float y, float phase)
{
    const float inner_x0 = x + 6.0f;
    const float inner_x1 = x + 122.0f;
    const float mid_y = y + 8.0f;
    float px;
    float py = mid_y;

    for (px = inner_x0; px <= inner_x1; px = px + 1.0f)
    {
        float back = (inner_x1 - px) / (inner_x1 - inner_x0);
        float at = fmodf(phase - back + 2.0f, 1.0f);
        float py_new = mid_y - ecg_wave(at);

        if (px > inner_x0)
        {
            al_draw_line(px - 1.0f, py, px, py_new,
                px >= inner_x1 - 1.0f ? UI_AMBER : UI_TEXT, 1.0f);
        }

        py = py_new;
    }
}

static void draw_pulse_hint(void)
{
    static const char* text =
        "F: o pulso destrói os tiros inimigos e afasta os invasores";
    int width;
    float x;
    float y = (float)PLAY_H - 150.0f;

    // partida nova: match_time volta a zero e o prazo da anterior nao vale
    if (pulse_hint_until > match_time + 4.0)
    {
        pulse_hint_until = 0.0;
    }

    if (pulse_hint_due())
    {
        pulse_hint_until = match_time + 4.0;
    }

    if (match_time >= pulse_hint_until)
    {
        return;
    }

    width = ui_text_width(text);
    x = floorf(((float)SCREEN_W - (float)width) / 2.0f);
    draw_panel(x - (float)UI_PAD, y - 8.0f, (float)width + 2.0f * (float)UI_PAD,
        32.0f, UI_VEIL(0.92f), UI_KEY);
    ui_text(UI_CYAN, x, y, 0, text);
}

void draw_hud()
{
    int x;
    ALLEGRO_COLOR vitals_color;
    float phase;
    int heart_frame;
    int total_seconds;
    int x_weapon;
    int x_icon;
    int x_bar;
    int x_word;
    int right_x;
    char line[96];
    char score_text[32];
    char timer_text[16];
    const char* state_text;
    const char* module_name;
    char combo_text[24];
    char pulse_text[64];
    ALLEGRO_BITMAP* laser_icon;
    int card_target;
    bool card_from_cursor;
    bool card_top;

    // a fala do momento fica no alto da faixa do mundo, antes do painel; ela e
    // desenhada pelo main so na cena GAME (QA de 01/12)
    draw_boss_bar();

    // o minimapa sobe para o canto de cima da faixa; com a ficha do scanner no
    // alto (texto no pior caso nao cabe ao lado) ele espera a ficha fechar
    card_target = scan_card_target(&card_from_cursor);
    card_top = card_target != -1 && scan_card_y(card_target) < (float)PLAY_H / 2.0f;

    // a ficha curta do alvo longe tambem ocupa o alto (review 03/12)
    if (card_target == -1)
    {
        int far = far_card_target();

        card_top = far != -1 && far_card_y(far) < (float)PLAY_H / 2.0f;
    }

    if (!card_top)
    {
        draw_minimap();
    }

    al_draw_filled_rectangle(0.0f, (float)SCAN_PANEL_Y, (float)SCREEN_W, (float)SCREEN_H, UI_INK);
    al_draw_line(0.0f, (float)SCAN_PANEL_Y - 1.0f, (float)SCREEN_W,
        (float)SCAN_PANEL_Y - 1.0f, UI_LINE, 2.0f);

    // nada do HUD pode vazar para a faixa do mundo; o clip vale so no painel
    al_set_clipping_rectangle(0, SCAN_PANEL_Y, SCREEN_W, PANEL_H);

    // coluna de vida: icone 16x16 centrado na linha + barra 64x8 em x 28
    // linha 0: integridade do nanobo, bateria em ciano
    ui_bitmap(nanobo_icon, (float)HUD_MARGIN, (float)(hud_y(0) - 8), 0);
    draw_life_bar(battery_bar, 56.0f, (float)hud_y(0),
        life_segments(player.health, PLAYER_MAX_HEALTH), UI_CYAN);

    // combo do 3.0: decisoes certas seguidas, ate x4 (task 6); ele e desenhado
    // depois do nome da arma, que na luta do chefe fica mais largo (02/12)
    combo_text[0] = '\0';

    if (combo_multiplier() > 1)
    {
        snprintf(combo_text, sizeof(combo_text), "combo x%d", combo_multiplier());
    }

    // linha 1: vitais do paciente no ECG, na cor da faixa
    if (patient_vitals >= VITALS_STABLE_FRACTION * PATIENT_VITALS_MAX)
    {
        vitals_color = UI_GREEN;
    }
    else if (patient_vitals >= VITALS_LOW_FRACTION * PATIENT_VITALS_MAX)
    {
        vitals_color = UI_AMBER;
    }
    else
    {
        vitals_color = UI_RED;
    }

    // coracao do ciclo (02/12): o QRS e o comeco da sistole, o T o fim dela;
    // o icone pulsa no QRS e o traco do ECG acompanha o mesmo relogio
    phase = cardiac_phase();
    heart_frame = 0;
    if (phase < 0.05f)
    {
        heart_frame = 1;
    }
    else if (phase < 0.12f)
    {
        heart_frame = 2;
    }
    ui_bitmap_region(heart_pulse, (float)(heart_frame * 16), 0.0f, 16.0f, 16.0f,
        (float)HUD_MARGIN, (float)(hud_y(1) - 8), 0);
    draw_life_bar(ecg_bar, 56.0f, (float)hud_y(1),
        life_segments(patient_vitals, PATIENT_VITALS_MAX), vitals_color);
    draw_ecg_trace(56.0f, (float)hud_y(1), phase);

    // linha 1, depois da coluna de vida: pontos e tempo a partir de x 200
    total_seconds = (int)match_time;
    snprintf(timer_text, sizeof(timer_text), "%02d:%02d", total_seconds / 60, total_seconds % 60);
    snprintf(score_text, sizeof(score_text), "pontos %d", score);
    x = 200;
    ui_text(UI_TEXT, (float)x, (float)hud_y(1), 0, score_text);
    x += ui_text_width(score_text) + 8;
    ui_text(UI_DIM, (float)x, (float)hud_y(1), 0, "·");
    x += ui_text_width("·") + 8;
    ui_text(UI_DIM, (float)x, (float)hud_y(1), 0, timer_text);
    x += ui_text_width(timer_text) + 12;

    // a linha da direita entra na medida antes do Pulso: com 3 digitos nos dois
    // contadores ela comeca cedo, e o pulso nao pode invadir (task 6, fix 1).
    // na sala que nao conta ameaca (entrada, item, posto) so a identificacao fica
    // a sala atual, com as filhas e os lacaios que nascem nela (02/12)
    if (hud_counts_threats())
    {
        snprintf(line, sizeof(line), "ameaças %d/%d · identificados %d/%d",
            room_threats_neutralized(), room_threats_total(),
            identified_threats(), identification_threat_goal());
    }
    else if (hud_in_boss_room())
    {
        line[0] = '\0';
    }
    else
    {
        snprintf(line, sizeof(line), "identificados %d/%d",
            identified_threats(), identification_threat_goal());
    }

    right_x = SCREEN_W - HUD_MARGIN - ui_text_width(line);

    // o item selecionado do 3.0: o F usa e o Q troca (02/12); o Pulso comeca
    // com 1 carga por orgao, como antes (#Q13, Q16)
    if (inventory_count() > 0)
    {
        int slot = inventory_selected();
        int left = inventory_charges(slot);
        ALLEGRO_COLOR item_color = left > 0 ? UI_CYAN : UI_SLOT;
        float item_alpha = left > 0 ? 1.0f : 0.55f;
        // o disco do item tem 16 px de arte, 32 na tela: a tampa da tecla vem
        // depois dele, com 8 px de folga, e o texto depois da tampa
        int icon_w = ui_bitmap_w(pulse_icon);
        int cap_w = ui_text_width("F") + 2 * KEY_CAP_PAD;
        int text_x;
        int item_w;

        snprintf(pulse_text, sizeof(pulse_text), "%s %d",
            inventory_name(slot), left);
        item_w = icon_w + 8 + cap_w + 8 + ui_text_width(pulse_text);

        // sem espaco para o nome, fica o disco, a tecla e o numero; sem
        // espaco nem para isso, o contador sai da linha 1
        if (x + item_w > right_x - 8)
        {
            snprintf(pulse_text, sizeof(pulse_text), "%d", left);
            item_w = icon_w + 8 + cap_w + 8 + ui_text_width(pulse_text);
        }

        if (x + item_w <= right_x - 8)
        {
            float cap_x = (float)x + (float)icon_w + 8.0f;

            // a Sonda e a Barreira de muco tem icone proprio (03/12)
            ALLEGRO_BITMAP* item_icon = inventory_icon(slot) == INV_ICON_PULSE ? pulse_icon
                : inventory_icon(slot) == INV_ICON_PROBE ? probe_icon
                : inventory_icon(slot) == INV_ICON_BARRIER ? barrier_icon : NULL;

            if (item_icon != NULL)
            {
                ui_tinted_bitmap(item_icon,
                    left > 0 ? al_map_rgb(255, 255, 255) : UI_SLOT,
                    (float)x, (float)(hud_y(1) - 1), 0);
            }
            else
            {
                al_draw_filled_rectangle((float)x, (float)(hud_y(1) - 1),
                    (float)(x + icon_w), (float)(hud_y(1) - 1 + icon_w), UI_SLOT);
                al_draw_rectangle((float)x, (float)(hud_y(1) - 1),
                    (float)(x + icon_w), (float)(hud_y(1) - 1 + icon_w), UI_LINE, 2.0f);
            }

            cap_x = cap_x + ui_key_cap(cap_x, (float)hud_y(1), "F", item_alpha);
            text_x = (int)(cap_x + 8.0f);
            ui_text(item_color, (float)text_x, (float)hud_y(1), 0, pulse_text);
        }
    }

    // linha 0, a direita: a ferramenta com o alvo dela, o icone e a recarga,
    // tudo medido da borda
    if (defense_state() == 1)
    {
        state_text = "defesa";
    }
    else if (fire_locked())
    {
        state_text = "travado";
    }
    else if (attack_ready())
    {
        state_text = "pronto";
    }
    else
    {
        state_text = "recarga";
    }

    // o HUD diz a arma pelo nome e o que ela atinge (#199, #243); com um chefe
    // em luta o alvo e o chefe
    laser_icon = weapon_icon(player.laser);
    module_name = boss_active()
        ? boss_weapon_label(player.laser) : weapon_label(player.laser);

    x_word = SCREEN_W - HUD_MARGIN - ui_text_width(state_text);
    x_bar = x_word - 12 - UI_BAR_W;
    x_icon = x_bar - 8 - ui_bitmap_w(laser_icon);
    x_weapon = x_icon - 8 - marked_text_width(module_name);

    // o combo so entra se nao encostar no nome da arma; com o alvo do chefe o
    // rotulo e mais longo e o combo sai de cena em vez de sobrepor (02/12)
    if (combo_text[0] != '\0'
        && 200 + ui_text_width(combo_text) <= x_weapon - 8)
    {
        ui_text(UI_AMBER, 200.0f, (float)hud_y(0), 0, combo_text);
    }

    // o nome da arma sai na cor dela (<wX:...>)
    draw_marked_text((float)x_weapon, (float)hud_y(0), UI_TEXT, module_name);

    ui_bitmap(laser_icon, (float)x_icon, (float)(hud_y(0) - 8), 0);
    draw_cooldown_bar((float)x_bar, (float)(hud_y(0) + 2),
        fire_locked() ? fire_lock_left() : attack_cooldown_left());
    ui_text(UI_DIM, (float)x_word, (float)hud_y(0), 0, state_text);

    // linha 1, a direita: o objetivo saiu do HUD (vira o aviso de objetivo)
    // ameacas com contador e as ameacas identificadas (QA de 01/12)
    if (hud_counts_threats())
    {
        snprintf(line, sizeof(line), "ameaças %d/%d · identificados %d/%d",
            room_threats_neutralized(), room_threats_total(),
            identified_threats(), identification_threat_goal());
    }
    else if (hud_in_boss_room())
    {
        line[0] = '\0';
    }
    else
    {
        snprintf(line, sizeof(line), "identificados %d/%d",
            identified_threats(), identification_threat_goal());
    }

    ui_text(UI_DIM, (float)(SCREEN_W - HUD_MARGIN), (float)hud_y(1),
        ALLEGRO_ALIGN_RIGHT, line);

    // o quadro seguinte desenha o mundo no mesmo canvas: sem isso ele sai cortado
    al_reset_clipping_rectangle();

    // a dica do Pulso fica na faixa do mundo, por cima do mundo congelado
    draw_pulse_hint();

    // a estacao de coloracao fica por cima do mundo e do HUD (Task 9)
    draw_station_overlay();

    // o cartao de entrada e a ultima camada: por cima da barra, dos avisos e
    // das falas (Task 7)
    draw_boss_card();
}

// ---------------------------------------------------------------
// roda de armas (02/12): anel com as armas do orgao nas teclas 1 a 4 e a
// linha do mecanismo da destacada logo abaixo. O alvo nunca aparece.
// ---------------------------------------------------------------

// centro do anel acima do meio da faixa, para a ficha do scanner (em cima ou
// embaixo) continuar visivel; o painel do mecanismo cai antes da ficha de baixo
#define WHEEL_CX ((float)SCREEN_W / 2.0f)
#define WHEEL_CY 288.0f
#define WHEEL_INFO_X 300.0f
#define WHEEL_INFO_Y 470.0f
#define WHEEL_INFO_W 680.0f
#define WHEEL_INFO_H 52.0f

// largura livre do nome na fatia: o nome fica fora do anel, no lado da fatia
// (wheel_name_at); a lateral livre vai do anel (mais 8 px) ate a borda, com 8 px
// de folga, e e a mesma para as teclas 2 e 4 por a roda ser centrada
#define WHEEL_NAME_MAX_W ((int)(WHEEL_CX - WHEEL_RADIUS - 16.0f))

// nome longo; passa ao curto so se nao couber na lateral
static const char* wheel_name(Laser laser)
{
    const char* name = laser_name(laser);

    if (ui_text_width(name) > WHEEL_NAME_MAX_W)
    {
        return laser_short_name(laser);
    }

    return name;
}

// posicao do nome da fatia: fora do anel, no lado da direcao dela
static void wheel_name_at(int key, float* x, float* y, int* flags)
{
    *flags = ALLEGRO_ALIGN_CENTRE;
    *x = WHEEL_CX;
    *y = WHEEL_CY - 8.0f;

    if (key == 1)
    {
        *y = WHEEL_CY - WHEEL_RADIUS - 20.0f;
    }
    else if (key == 2)
    {
        *flags = 0;
        *x = WHEEL_CX + WHEEL_RADIUS + 8.0f;
    }
    else if (key == 3)
    {
        *y = WHEEL_CY + WHEEL_RADIUS + 18.0f;
    }
    else if (key == 4)
    {
        *flags = ALLEGRO_ALIGN_RIGHT;
        *x = WHEEL_CX - WHEEL_RADIUS - 8.0f;
    }
}

void draw_wheel(const Laser slots[WHEEL_SLOTS], int highlight)
{
    const float quarter = (float)(M_PI / 4.0);
    ALLEGRO_COLOR slice_fill = faded_color(UI_SLOT, 0.55f);
    ALLEGRO_COLOR hover_fill = faded_color(UI_HOVER, 0.85f);
    Laser picked = LASER_NONE;
    int k;

    if (slots == NULL)
    {
        return;
    }

    // veu leve: o mundo e a ficha do scanner continuam legiveis por baixo
    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H, UI_VEIL(0.35f));
    al_draw_filled_circle(WHEEL_CX, WHEEL_CY, WHEEL_RADIUS, faded_color(UI_INK, 0.86f));

    for (k = 0; k < WHEEL_SLOTS; k++)
    {
        Laser laser = slots[k];
        bool on = highlight == k + 1;
        float angle = (float)(-M_PI / 2.0 + (double)k * M_PI / 2.0);
        float dir_x = cosf(angle);
        float dir_y = sinf(angle);
        float nx;
        float ny;
        int nflags;
        ALLEGRO_BITMAP* icon;
        char key_text[4];

        // fatia vazia e ausente, nunca cinza: nem fundo, nem icone, nem nome
        if (laser == LASER_NONE)
        {
            continue;
        }

        if (on)
        {
            picked = laser;
        }

        // destaque e borda grossa mais preenchimento, sem pulsar nem girar
        al_draw_filled_pieslice(WHEEL_CX, WHEEL_CY, WHEEL_RADIUS,
            angle - quarter, quarter * 2.0f, on ? hover_fill : slice_fill);
        al_draw_pieslice(WHEEL_CX, WHEEL_CY, WHEEL_RADIUS, angle - quarter,
            quarter * 2.0f, on ? UI_AMBER : UI_FRAME, on ? 4.0f : 2.0f);

        icon = weapon_icon(laser);
        ui_bitmap(icon, WHEEL_CX + dir_x * 86.0f - (float)ui_bitmap_w(icon) / 2.0f,
            WHEEL_CY + dir_y * 86.0f - (float)ui_bitmap_h(icon) / 2.0f, 0);

        // a tecla sempre aparece: icone, nome e numero, nunca so a cor
        snprintf(key_text, sizeof(key_text), "%d", k + 1);
        ui_key_cap(WHEEL_CX + dir_x * 52.0f - 14.0f, WHEEL_CY + dir_y * 52.0f - 8.0f,
            key_text, on ? 1.0f : 0.72f);

        wheel_name_at(k + 1, &nx, &ny, &nflags);
        ui_text(on ? UI_TEXT : UI_DIM, nx, ny, nflags, wheel_name(laser));
    }

    // abaixo do anel: o mecanismo da arma destacada e o estado da recarga
    draw_panel(WHEEL_INFO_X, WHEEL_INFO_Y, WHEEL_INFO_W, WHEEL_INFO_H,
        faded_color(UI_INK, 0.92f), UI_FRAME);

    if (picked != LASER_NONE)
    {
        const char* line = wheel_mechanism_text(picked);
        char state[32];

        snprintf(state, sizeof(state), "%s", attack_ready() ? "pronto" : "recarga");

        if (line != NULL && wheel_hint_visible(picked))
        {
            ui_text(UI_TEXT, WHEEL_CX, WHEEL_INFO_Y + 6.0f, ALLEGRO_ALIGN_CENTRE, line);
            ui_text(UI_DIM, WHEEL_CX, WHEEL_INFO_Y + 30.0f, ALLEGRO_ALIGN_CENTRE, state);
        }
        else
        {
            ui_text(UI_DIM, WHEEL_CX, WHEEL_INFO_Y + 18.0f, ALLEGRO_ALIGN_CENTRE, state);
        }
    }
}
