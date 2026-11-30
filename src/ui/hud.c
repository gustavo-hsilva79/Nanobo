// HUD do rodape e ficha do scanner que flutua na faixa do mundo
#define _USE_MATH_DEFINES
#include "ui.h"
#include "../gameplay/boss.h"
#include "../gameplay/level.h"
#include "dialogue.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../gameplay/items.h"
#include "../gameplay/score.h"

// y de cada linha do HUD, contando de cima para baixo dentro do painel
static int hud_y(int line)
{
    return SCAN_PANEL_Y + HUD_MARGIN + line * HUD_LINE_H;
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

static void draw_scan_swatch(Species species, float x, float y)
{
    // célula e vírus não têm coloração de Gram: sem amostra (#M4)
    if (species == SPECIES_CELL || species == SPECIES_VIRUS
        || species_is_fungus(species))
    {
        return;
    }

    al_draw_filled_rectangle(x, y + 2.0f, x + 16.0f, y + 18.0f,
        species == SPECIES_GRAM_POSITIVE ? UI_PURPLE : UI_PINK);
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
    else if (species_is_bacterium(agents[target].species))
    {
        bmp = bacteria_sprite(agents[target].shape, agents[target].variant);

        if (agents[target].layers >= MAX_LAYERS)
        {
            tint = agents[target].species == SPECIES_GRAM_POSITIVE ? GRAM_POS_TINT : GRAM_NEG_TINT;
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
    draw_scan_swatch(agents[target].species, (float)text_x, (float)row_info);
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
    case LASER_RESERVE:
        return reserve_icon;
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

// nome da arma e o que ela atinge, na cor dela (<wX:...>); a Reserva monta o
// proprio texto com as cargas no draw_hud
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
    case LASER_RESERVE:
    default:
        return "<wD:Dissolução> · membrana";
    }
}

// minimapa do orgao (spec §5.2): a sala atual, as visitadas, as contidas, as
// travadas, o item e o chefe; a grade e 4x3 e a pausa amplia (Task 4)
static void draw_minimap(void)
{
    int n = level_room_count();
    float cell_w = 12.0f;
    float cell_h = 7.0f;
    float gap = 2.0f;
    // depois do combo da linha 0 (x 200 + ate 128 px) e antes da arma a direita
    float x0 = 360.0f;
    float y0 = (float)(hud_y(0) - 6);
    int i;

    if (n <= 0)
    {
        return;
    }

    for (i = 0; i < n; i++)
    {
        const RoomDef* def = level_room(i);
        float x = x0 + (float)def->gx * (cell_w + gap);
        float y = y0 + (float)def->gy * (cell_h + gap);
        ALLEGRO_COLOR color = UI_SLOT;

        if (i == level_current_room())
        {
            color = UI_AMBER;
        }
        else if (level_room_locked(i))
        {
            color = UI_RED;
        }
        else if (level_room_contained(i))
        {
            color = UI_GREEN;
        }
        else if (level_room_visited(i))
        {
            color = UI_DIM;
        }
        else if (def->type == ROOM_ITEM)
        {
            color = UI_CYAN;
        }
        else if (def->type == ROOM_BOSS)
        {
            color = UI_PURPLE;
        }

        al_draw_filled_rectangle(x, y, x + cell_w, y + cell_h, color);

        if (i == level_current_room())
        {
            al_draw_rectangle(x - 1.0f, y - 1.0f, x + cell_w + 1.0f, y + cell_h + 1.0f,
                UI_WARM, 1.0f);
        }
    }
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

void draw_hud()
{
    int x;
    ALLEGRO_COLOR vitals_color;
    float period;
    double beat;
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
    char reserve_text[40];
    char combo_text[24];
    char pulse_text[24];
    ALLEGRO_BITMAP* laser_icon;

    // a fala do momento fica no alto da faixa do mundo, antes do painel
    draw_boss_bar();
    draw_barks();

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

    // combo do 3.0: decisoes certas seguidas, ate x4 (task 6)
    if (combo_multiplier() > 1)
    {
        snprintf(combo_text, sizeof(combo_text), "combo x%d", combo_multiplier());
        ui_text(UI_AMBER, 200.0f, (float)hud_y(0), 0, combo_text);
    }

    // linha 1: vitais do paciente no ECG, na cor da faixa
    if (patient_vitals >= VITALS_MIN_BETWEEN)
    {
        vitals_color = UI_GREEN;
    }
    else if (patient_vitals >= VITALS_LOW)
    {
        vitals_color = UI_AMBER;
    }
    else
    {
        vitals_color = UI_RED;
    }

    // coracao: batida (1), contracao (2) e repouso (0); bate mais rapido com vitais baixos
    period = heart_period(patient_vitals);
    beat = fmod(match_time, (double)period);
    heart_frame = 0;
    if (beat < 0.15 * period)
    {
        heart_frame = 1;
    }
    else if (beat < 0.30 * period)
    {
        heart_frame = 2;
    }
    ui_bitmap_region(heart_pulse, (float)(heart_frame * 16), 0.0f, 16.0f, 16.0f,
        (float)HUD_MARGIN, (float)(hud_y(1) - 8), 0);
    draw_life_bar(ecg_bar, 56.0f, (float)hud_y(1),
        life_segments(patient_vitals, PATIENT_VITALS_MAX), vitals_color);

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
    // contadores ela comeca cedo, e o pulso nao pode invadir (task 6, fix 1)
    snprintf(line, sizeof(line), "ameaças %d/%d · identificados %d/%d",
        threats_neutralized(), threats_total(),
        identified_count, identification_goal());
    right_x = SCREEN_W - HUD_MARGIN - ui_text_width(line);

    // o Pulso magnetico do 3.0: 1 carga por orgao, [Q] para soltar (task 6);
    // o icone fica apagado quando nao ha carga
    {
        ALLEGRO_COLOR pulse_color = pulse_charges() > 0 ? UI_CYAN : UI_SLOT;
        int pulse_w;

        snprintf(pulse_text, sizeof(pulse_text), "pulso %d", pulse_charges());
        pulse_w = 16 + ui_text_width(pulse_text);

        // sem espaco para a palavra, fica o disco e o numero; sem espaco nem
        // para isso, o contador sai da linha 1 (a carga segue na linha 0)
        if (x + pulse_w > right_x - 8)
        {
            snprintf(pulse_text, sizeof(pulse_text), "%d", pulse_charges());
            pulse_w = 16 + ui_text_width(pulse_text);
        }

        if (x + pulse_w <= right_x - 8)
        {
            ui_tinted_bitmap(pulse_icon, pulse_charges() > 0 ? al_map_rgb(255, 255, 255) : UI_SLOT,
                (float)(x - 2), (float)(hud_y(1) - 1), 0);
            ui_text(pulse_color, (float)(x + 16), (float)hud_y(1), 0, pulse_text);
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

    // o HUD diz a arma pelo nome e o que ela atinge (#199, #243)
    laser_icon = weapon_icon(player.laser);
    module_name = weapon_label(player.laser);

    // Reserva: nome com as cargas e a palavra de estado quando acabam (#216)
    if (player.laser == LASER_RESERVE)
    {
        snprintf(reserve_text, sizeof(reserve_text), "<wS:Reserva> %d/%d · resistente",
            reserve_charges_left(), RESERVE_CHARGES);
        module_name = reserve_text;

        if (reserve_charges_left() <= 0 && defense_state() != 1)
        {
            state_text = "esgotada";
        }
    }

    x_word = SCREEN_W - HUD_MARGIN - ui_text_width(state_text);
    x_bar = x_word - 12 - UI_BAR_W;
    x_icon = x_bar - 8 - ui_bitmap_w(laser_icon);
    x_weapon = x_icon - 8 - marked_text_width(module_name);

    // o nome da arma sai na cor dela (<wX:...>)
    draw_marked_text((float)x_weapon, (float)hud_y(0), UI_TEXT, module_name);

    ui_bitmap(laser_icon, (float)x_icon, (float)(hud_y(0) - 8), 0);
    draw_cooldown_bar((float)x_bar, (float)(hud_y(0) + 2),
        fire_locked() ? fire_lock_left() : attack_cooldown_left());
    ui_text(UI_DIM, (float)x_word, (float)hud_y(0), 0, state_text);

    // linha 1, a direita: o objetivo saiu do HUD (vira o aviso de objetivo)
    // ameacas com contador e identificados, que e o progresso do bonus
    snprintf(line, sizeof(line), "ameaças %d/%d · identificados %d/%d",
        threats_neutralized(), threats_total(),
        identified_count, identification_goal());
    ui_text(UI_DIM, (float)(SCREEN_W - HUD_MARGIN), (float)hud_y(1),
        ALLEGRO_ALIGN_RIGHT, line);

    draw_minimap();

    // o quadro seguinte desenha o mundo no mesmo canvas: sem isso ele sai cortado
    al_reset_clipping_rectangle();

    // o cartao de entrada e a ultima camada: por cima da barra, dos avisos e
    // das falas (Task 7)
    draw_boss_card();
}
