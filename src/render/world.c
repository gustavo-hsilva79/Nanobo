// desenho da fase: mapa, perigos, agentes, projeteis, saida e mira
#define _USE_MATH_DEFINES
#include "../ui/ui.h"

#include "tiles.h"
#include "../gameplay/boss.h"
#include "../gameplay/items.h"
#include "../gameplay/level.h"
#include "../gameplay/puzzle.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// sprite de cada especie e variante, alinhado com as constantes do entities.h
// variante 1 usa o segundo desenho da especie; qualquer outra, o primeiro (#211)
ALLEGRO_BITMAP* species_sprite(Species species, int variant)
{
    int v = variant == 1 ? 1 : 0;

    // casos 2 a 4 (Task 11): cada parasita tem o seu sprite; a micobacteria e
    // bactéria, mas nao usa o coco cinza nem o tingimento de Gram
    if (species == SPECIES_MYCOBACTERIUM)
    {
        return mycobacterium_sprite[v];
    }

    if (species == SPECIES_PLASMODIUM)
    {
        return plasmodium_sprite[v];
    }

    if (species == SPECIES_TRYPANOSOMA)
    {
        return trypanosoma_sprite[v];
    }

    if (species == SPECIES_MACROPHAGE)
    {
        return macrophage_sprite[v];
    }

    // bacteria: o sprite cinza da forma; quem desenha usa o bacteria_sprite (#214)
    if (species_is_bacterium(species))
    {
        return coccus_grey[v];
    }

    if (species == SPECIES_VIRUS)
    {
        return variant == 1 ? virus_sprite_b : virus_sprite;
    }

    // fungos da Fase 3: a levedura tem as duas variantes; colonia e esporo, uma
    if (species == SPECIES_YEAST)
    {
        return yeast_sprite[variant == 1 ? 1 : 0];
    }

    if (species == SPECIES_MOLD)
    {
        return mold_sprite;
    }

    if (species == SPECIES_SPORE)
    {
        return spore_sprite;
    }

    return variant == 1 ? cell_sprite_b : cell_sprite;
}

// sprite cinza da bacteria pela forma e variante; o grupo vem do tingimento (#214)
ALLEGRO_BITMAP* bacteria_sprite(Shape shape, int variant)
{
    int v = variant == 1 ? 1 : 0;

    if (shape == SHAPE_BACILLUS)
    {
        return bacillus_grey[v];
    }

    return coccus_grey[v];
}

// coordenada do mundo na faixa visivel, em pixels do mundo, arredondada ao
// pixel da tela (meio pixel do mundo com WORLD_SCALE 2): o movimento e a
// rolagem ficam mais suaves sem mexer nas regras (27/11)
float view_x(float x)
{
    return floorf((x - camera.x) * (float)WORLD_SCALE) / (float)WORLD_SCALE;
}

float view_y(float y)
{
    return floorf((y - camera.y) * (float)WORLD_SCALE) / (float)WORLD_SCALE;
}

// deslocamento do mapa pela camera, no mesmo arredondamento dos agentes
float view_offset(float camera_coord)
{
    return -floorf(camera_coord * (float)WORLD_SCALE) / (float)WORLD_SCALE;
}

// quadro do spritesheet: 1-4 parado (220 ms), 5-8 andando (110 ms) (#30)
static int player_frame()
{
    int base;
    double frame_time;
    bool moving = player.vx != 0.0f || player.vy != 0.0f;

    if (moving)
    {
        base = 4;
        frame_time = 0.110;
    }
    else
    {
        base = 0;
        frame_time = 0.220;
    }

    return base + (int)(match_time / frame_time) % 4;
}

// linha da folha de tiros: uma por Laser do 3.0. Um Laser fora da folha
// desenharia fora do bitmap e o tiro sumia (Chagas e TB, QA de 01/12)
static float shot_row(Laser laser)
{
    int row = (int)laser;
    int rows;

    if (shots_sheet == NULL)
    {
        return 0.0f;
    }

    rows = al_get_bitmap_height(shots_sheet) / SHOT_FRAME;

    if (row < 0)
    {
        row = 0;
    }

    if (row >= rows)
    {
        row = rows - 1;
    }

    return (float)(row * SHOT_FRAME);
}

// marcas sobre o agente: o aviso do ataque; o prazo da 2a dose e a marca de
// resistente sairam com a resistencia por tratamento incompleto (03/12)
// protozoario lido: desenhado 1,5x e com halo claro, para nao sumir no chao
// escuro da pele e do figado (review 03/12); a colisao nao muda
#define PROTOZOA_DRAW_SCALE 1.5f

static bool protozoa_lit(int index)
{
    return (agents[index].species == SPECIES_PLASMODIUM
        || agents[index].species == SPECIES_TRYPANOSOMA) && agents[index].layers > 0;
}

// disco lavanda translucido e anel fino atras do sprite; size ja na escala.
// o sprite do tripomastigota tem margem larga: o halo dele e mais justo
static void draw_protozoa_halo(int index, float size)
{
    float x = view_x(agents[index].x);
    float y = view_y(agents[index].y);
    float r = size * (agents[index].species == SPECIES_TRYPANOSOMA ? 0.4f : 0.6f);

    al_draw_filled_circle(x, y, r, al_map_rgba_f(0.92f * 0.35f, 0.88f * 0.35f, 0.35f, 0.35f));
    al_draw_circle(x, y, r, al_map_rgba_f(0.92f * 0.6f, 0.88f * 0.6f, 0.6f, 0.6f), 1.0f);
}

static void draw_treatment_marks(int index)
{
    float x = view_x(agents[index].x);
    float y = view_y(agents[index].y);
    float radius = agent_radius(index);

    // o protozoario lido e maior na tela: o anel fica fora do desenho dele
    if (protozoa_lit(index))
    {
        radius = radius * PROTOZOA_DRAW_SCALE;
    }

    // aviso do ataque: anel claro que pisca enquanto o invasor se prepara (#235)
    if (agents[index].windup > 0.0f && (int)(agents[index].windup * 20.0f) % 2 == 0)
    {
        al_draw_circle(x, y, radius + 4.0f, UI_TEXT, 2.0f);
    }
}

// fungo sem leitura: a mesma silhueta da bacteria, na escala do raio dele (#232, D7)
static void draw_fungus_silhouette(int index)
{
    float size = 2.0f * agent_radius(index) + 2.0f;

    al_draw_scaled_bitmap(silhouette_sprite, 0.0f, 0.0f,
        (float)al_get_bitmap_width(silhouette_sprite), (float)al_get_bitmap_height(silhouette_sprite),
        view_x(agents[index].x) - size / 2.0f, view_y(agents[index].y) - size / 2.0f,
        size, size, 0);
}

// marcas do fungo: as do tratamento e o anel de identificado na 2a camada (#232)
static void draw_fungus_marks(int index)
{
    if (agents[index].layers >= MAX_LAYERS)
    {
        al_draw_circle(view_x(agents[index].x), view_y(agents[index].y),
            agent_radius(index) + 2.0f, UI_GREEN, 1.0f);
    }

    draw_treatment_marks(index);
}

// cor de cada arma na mira, na ordem do Laser (#246)
ALLEGRO_COLOR laser_color(Laser laser)
{
    switch (laser)
    {
    case LASER_GRAM_POSITIVE:
        return UI_PURPLE;
    case LASER_GRAM_NEGATIVE:
        return UI_PINK;
    case LASER_RESERVE:
        // a Reserva saiu do jogo, mas a cor ambar segue nas marcas <wS:...>
        return UI_AMBER;
    case LASER_NEUTRALIZE:
        return UI_CYAN;
    case LASER_LYSE:
        return UI_GREEN;
    case LASER_PERFORATE:
    default:
        return UI_WARM;
    }
}

// com a ficha do scanner no alto o minimapa sai de cena; sem ela, a placa
// larga do objetivo desce para nao cobrir o minimapa do canto (raia ui1)
static float notice_y_below_minimap(float y, float top_card_bottom, int box_w)
{
    // ficha no alto: o minimapa espera ela fechar e nao ha o que desviar
    if (top_card_bottom > 0.0f)
    {
        return y;
    }

    if (y >= (float)(MINIMAP_MARGIN + MINIMAP_H))
    {
        return y;
    }

    if ((float)SCREEN_W / 2.0f + (float)box_w / 2.0f
        <= (float)(SCREEN_W - MINIMAP_MARGIN - MINIMAP_W - 8))
    {
        return y;
    }

    return (float)(MINIMAP_MARGIN + MINIMAP_H + 8);
}

// aviso de objetivo (OB-01..OB-04): placa no topo do mundo, esmaece no ultimo
// 0,5 s; com a ficha do scanner em cima, desce para logo abaixo dela.
// top_card_bottom: borda de baixo da ficha (normal ou curta) que esta no alto,
// -1 sem ficha no alto
static void draw_objective_notice(float top_card_bottom)
{
    static const char* phase_goals[] = {
        "Objetivo: elimine as bactérias e derrote o {chefe}",
        "Objetivo: elimine os vírus e derrote o {chefe}",
        "Objetivo: elimine os fungos e derrote o {chefe}"
    };
    float left = objective_notice_left();
    float alpha = 1.0f;
    int phase = current_phase() - 1;
    const char* text;
    int text_w;
    float box_x;
    float box_y = 16.0f;

    // com a caixa do diario aberta o aviso espera ela fechar; com a roda
    // aberta tambem, para nao cobrir a fatia de cima (03/12)
    if (left <= 0.0f || pending_card() != CARD_NONE || wheel_on_screen)
    {
        return;
    }

    // na luta do chefe a barra de vida e o cartao de entrada ja ocupam o alto da
    // faixa: nenhum toast entra ali; o aviso volta depois da vitoria, com a
    // saida aberta (QA de 01/12)
    if (boss_active())
    {
        return;
    }

    if (boss_defeated() && level_exit_open())
    {
        text = "saída aberta: siga para a saída";
    }
    else if (objective_notice_goal() == GOAL_DESTINATION
        && level_room_contained(level_current_room()) && !level_exit_open())
    {
        // so a sala que estava travada avisa que esta contida; entrada, item e
        // posto usam a meta do orgao (QA de 01/12)
        text = "sala contida: siga para a próxima";
    }
    else if (objective_notice_goal() == GOAL_DESTINATION && !room_counts_threats())
    {
        text = phase >= 0 && phase < (int)(sizeof(phase_goals) / sizeof(phase_goals[0]))
            ? phase_goals[phase] : "Ameaças eliminadas! Siga para a próxima sala";
    }
    else if (objective_notice_goal() == GOAL_DESTINATION)
    {
        text = "Ameaças eliminadas! Siga para a próxima sala";
    }
    else if (phase >= 0 && phase < (int)(sizeof(phase_goals) / sizeof(phase_goals[0])))
    {
        text = phase_goals[phase];
    }
    else
    {
        return;
    }

    if (left < NOTICE_FADE_TIME)
    {
        alpha = left / NOTICE_FADE_TIME;
    }

    if (top_card_bottom > 0.0f)
    {
        box_y = top_card_bottom + 16.0f;
    }

    text_w = marked_text_width(text);

    // meta da fase: segunda linha com os selos do protocolo (PR-10), e a placa
    // cresce uma linha; as duas ficam centradas
    if (objective_notice_goal() == GOAL_PHASE)
    {
        char seals[192];
        float line_step = (float)ui_line_height() + 8.0f;
        int seals_w;
        int box_w;

        snprintf(seals, sizeof(seals), "Protocolo: %s · %s · %s",
            seal_label(0), seal_label(1), seal_label(2));
        seals_w = marked_text_width(seals);
        box_w = text_w > seals_w ? text_w : seals_w;
        box_y = notice_y_below_minimap(box_y, top_card_bottom, box_w);
        box_x = floorf(((float)SCREEN_W - (float)box_w) / 2.0f);

        draw_panel(box_x - UI_PAD, box_y, (float)box_w + 2.0f * UI_PAD, (float)NOTICE_H + line_step,
            faded_color(UI_INK, alpha), faded_color(UI_AMBER, alpha));
        draw_marked_text(floorf(((float)SCREEN_W - (float)text_w) / 2.0f),
            box_y + (float)(NOTICE_H - HUD_FONT_H) / 2.0f, faded_color(UI_WARM, alpha), text);
        draw_marked_text(floorf(((float)SCREEN_W - (float)seals_w) / 2.0f),
            box_y + (float)(NOTICE_H - HUD_FONT_H) / 2.0f + line_step, faded_color(UI_DIM, alpha), seals);
        return;
    }

    box_x = floorf(((float)SCREEN_W - (float)text_w) / 2.0f);
    box_y = notice_y_below_minimap(box_y, top_card_bottom, text_w + 2 * UI_PAD);

    draw_panel(box_x - UI_PAD, box_y, (float)text_w + 2.0f * UI_PAD, (float)NOTICE_H,
        faded_color(UI_INK, alpha), faded_color(UI_AMBER, alpha));
    draw_marked_text(box_x, box_y + (float)(NOTICE_H - HUD_FONT_H) / 2.0f,
        faded_color(UI_WARM, alpha), text);
}

// fundo das telas antigas (Resultados e Rota, ate a Task 4): a sala atual em
// tiles do atlas do orgao, com o veu azulado por cima. x e y sao o deslocamento
// da camera em unidades do mundo.
void draw_phase_map(float x, float y, float h)
{
    ALLEGRO_TRANSFORM saved;
    ALLEGRO_TRANSFORM scaled;

    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)SCREEN_H,
        al_map_rgb(10, 12, 18));

    tiles_load(current_phase() - 1);

    al_copy_transform(&saved, al_get_current_transform());
    al_identity_transform(&scaled);
    al_scale_transform(&scaled, (float)WORLD_SCALE, (float)WORLD_SCALE);
    al_compose_transform(&scaled, &saved);
    al_use_transform(&scaled);

    if (level_current_room() >= 0)
    {
        tiles_draw_room(level_current_room(), x, y);
    }

    al_use_transform(&saved);
    al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, h, MAP_VEIL);
}

// a instrucao do puzzle fica na tela ate a sala ser resolvida (02/12): o toast
// ganha o prefixo "desafio: ", outro aviso entra no lugar dela enquanto dura e
// a instrucao volta quando ele sai (raia mapa1)
static char puzzle_room_toast[256];
static int puzzle_room_index = -1;

static const char* room_kind_toast(const char* message)
{
    int room = level_current_room();
    const RoomDef* def = level_room(room);
    const char* instruction;

    if (def == NULL || def->type != ROOM_PUZZLE || level_room_solved(room))
    {
        puzzle_room_index = -1;
        return message;
    }

    instruction = level_puzzle_instruction(room);

    if (instruction == NULL)
    {
        puzzle_room_index = -1;
        return message;
    }

    // entrada na sala (ou troca de sala): so a instrucao do desafio ganha o
    // prefixo, nunca um aviso de dano que chegue antes (QA de 02/12)
    if (room != puzzle_room_index)
    {
        snprintf(puzzle_room_toast, sizeof(puzzle_room_toast), "desafio: %s", instruction);
        puzzle_room_index = room;
    }

    // outro aviso na tela: ele vale no lugar da instrucao enquanto dura
    if (message != NULL && strcmp(message, instruction) != 0)
    {
        return message;
    }

    return puzzle_room_toast;
}

// cor do aviso de cada familia de ameaca (02/12)
static ALLEGRO_COLOR threat_color(Species species)
{
    switch (species)
    {
    case SPECIES_GRAM_POSITIVE:
    case SPECIES_CDIFF:
        return UI_PURPLE;
    case SPECIES_GRAM_NEGATIVE:
        return UI_PINK;
    case SPECIES_VIRUS:
        return UI_CYAN;
    case SPECIES_YEAST:
    case SPECIES_MOLD:
        return UI_AMBER;
    default:
        return UI_RED;
    }
}

// aviso dos ataques assinatura (02/12): pista no chao para a investida, cone
// para o leque de toxinas, anel para pulsos e o esconderijo do merozoito; o
// alfa cresce de 0,35 a 0,8 enquanto o aviso corre
static void draw_telegraphs(void)
{
    int i;

    for (i = 0; i < agents_total(); i++)
    {
        ALLEGRO_COLOR base;
        ALLEGRO_COLOR color;
        float ramp;
        float alpha;
        float x;
        float y;

        if (!agents[i].active || virus_inside(i) || agents[i].hidden_timer > 0.0f
            || agents[i].windup <= 0.0f || agents[i].windup_total <= 0.0f)
        {
            continue;
        }

        base = threat_color(agents[i].species);
        ramp = 1.0f - agents[i].windup / agents[i].windup_total;

        if (ramp < 0.0f)
        {
            ramp = 0.0f;
        }
        else if (ramp > 1.0f)
        {
            ramp = 1.0f;
        }

        alpha = 0.35f + 0.45f * ramp;
        color = al_map_rgba_f(base.r, base.g, base.b, alpha);
        x = view_x(agents[i].x);
        y = view_y(agents[i].y);

        // bacilo (menos a micobacteria, que usa o anel do tiro): pista reta do
        // tamanho da investida, na direcao travada no comeco do aviso
        if (species_is_bacterium(agents[i].species)
            && agents[i].species != SPECIES_MYCOBACTERIUM
            && agents[i].shape == SHAPE_BACILLUS)
        {
            float length = BACILLUS_LUNGE_SPEED * BACILLUS_LUNGE_TIME;

            al_draw_line(x, y, x + agents[i].dx * length, y + agents[i].dy * length,
                color, 2.0f * agent_radius(i));
            al_draw_line(x, y, x + agents[i].dx * length, y + agents[i].dy * length,
                al_map_rgba_f(base.r, base.g, base.b, 0.9f), 1.0f);
        }
        // coco: cone do leque de toxinas (TOXIN_FAN_SPREAD para cada lado)
        else if (agents[i].shape == SHAPE_COCCUS)
        {
            float aim = atan2f(player.y - agents[i].y, player.x - agents[i].x);
            float spread = TOXIN_FAN_SPREAD * (float)M_PI / 180.0f;

            al_draw_filled_triangle(x, y,
                x + cosf(aim - spread) * TOXIN_RANGE, y + sinf(aim - spread) * TOXIN_RANGE,
                x + cosf(aim + spread) * TOXIN_RANGE, y + sinf(aim + spread) * TOXIN_RANGE,
                color);
            al_draw_line(x, y, x + cosf(aim) * TOXIN_RANGE, y + sinf(aim) * TOXIN_RANGE,
                al_map_rgba_f(base.r, base.g, base.b, 0.8f), 1.0f);
        }
        // virus aglomerado: anel que fecha sobre o aglomerado
        else if (agents[i].species == SPECIES_VIRUS)
        {
            float ring = VIRUS_CLUMP_RADIUS * (1.0f - 0.35f * ramp);

            al_draw_circle(x, y, agent_radius(i) + 6.0f + 5.0f * ramp, color, 2.0f);
            al_draw_circle(x, y, ring, al_map_rgba_f(base.r, base.g, base.b, alpha * 0.4f),
                1.0f);
        }
        // merozoito: linha curta ate a hemacia onde ele vai se esconder
        else if (agents[i].species == SPECIES_PLASMODIUM)
        {
            if (agents[i].hide_cell >= 0 && agents[agents[i].hide_cell].active)
            {
                al_draw_line(x, y, view_x(agents[agents[i].hide_cell].x),
                    view_y(agents[agents[i].hide_cell].y), color, 2.0f);
            }

            al_draw_circle(x, y, agent_radius(i) + 6.0f + 5.0f * ramp, color, 2.0f);
        }
        // bacilo de Koch: anel que abre antes do tiro teleguiado
        else
        {
            al_draw_circle(x, y, agent_radius(i) + 6.0f + 7.0f * ramp, color, 2.0f);
        }
    }
}

#define VEG_STRIP_TRAIL 6

// faixa do jato da valvula doente (02/12): acende na sistole como aviso e mostra
// o rastro contra o fluxo enquanto o jato sopra; fica no chao, sob os agentes
static void draw_jet_strip(void)
{
    float x0;
    float y0;
    float x1;
    float y1;
    float flow_x;
    float flow_y;
    int i;

    if (!boss_cycle_strip(&x0, &y0, &x1, &y1))
    {
        return;
    }

    if (boss_cycle_strip_lit())
    {
        al_draw_filled_rectangle(view_x(x0), view_y(y0), view_x(x1), view_y(y1),
            al_map_rgba_f(0.70f, 0.20f, 0.25f, 0.25f));
        al_draw_rectangle(view_x(x0), view_y(y0), view_x(x1), view_y(y1),
            al_map_rgba_f(0.85f, 0.30f, 0.34f, 0.45f), 1.0f);
    }

    if (boss_cycle_jet() <= 0.0f)
    {
        return;
    }

    // o rastro corre no sentido do jato, que e contra o fluxo
    level_room_flow(level_current_room(), &flow_x, &flow_y);

    for (i = 0; i < VEG_STRIP_TRAIL; i++)
    {
        float t = fmodf((float)i / (float)VEG_STRIP_TRAIL + (float)match_time * 2.0f, 1.0f);
        float px;
        float py;

        if (fabsf(flow_x) >= fabsf(flow_y))
        {
            px = flow_x < 0.0f ? x0 + (x1 - x0) * t : x1 - (x1 - x0) * t;
            py = (y0 + y1) / 2.0f + ((i % 2) == 0 ? -2.0f : 2.0f);
        }
        else
        {
            px = (x0 + x1) / 2.0f + ((i % 2) == 0 ? -2.0f : 2.0f);
            py = flow_y > 0.0f ? y1 - (y1 - y0) * t : y0 + (y1 - y0) * t;
        }

        al_draw_filled_rectangle(view_x(px) - 2.0f, view_y(py) - 2.0f,
            view_x(px) + 2.0f, view_y(py) + 2.0f,
            al_map_rgba_f(0.95f, 0.45f, 0.40f, 0.15f + 0.6f * (1.0f - t)));
    }
}

// icone 16x16 do coletavel no chao (03/12): cada tipo com o seu
static ALLEGRO_BITMAP* pickup_bitmap(PickupKind kind)
{
    switch (kind)
    {
        case PICKUP_REPAIR:
            return repair_icon;
        case PICKUP_SERUM:
            return serum_icon;
        case PICKUP_PULSE:
            return pulse_icon;
        case PICKUP_PROBE:
            return probe_icon;
        case PICKUP_BARRIER:
            return barrier_icon;
        default:
            return NULL;
    }
}

// coletaveis no chao: disco escuro para o tracejo branco ler em qualquer
// tecido, e o icone por cima; o item do orgao e o Pulso do pedestal ficam
// com o desenho do pedestal (tiles.c)
static void draw_pickups(void)
{
    int i;

    for (i = 0; i < MAX_PICKUPS; i++)
    {
        ALLEGRO_BITMAP* icon;
        float bob;

        if (!pickups[i].active || pickup_on_pedestal(i))
        {
            continue;
        }

        icon = pickup_bitmap(pickups[i].kind);

        if (icon == NULL)
        {
            continue;
        }

        bob = floorf(1.5f * sinf((float)match_time * 4.0f + (float)i));
        al_draw_filled_circle(view_x(pickups[i].x), view_y(pickups[i].y), 11.0f,
            al_map_rgba_f(0.04f, 0.06f, 0.10f, 0.70f));
        al_draw_circle(view_x(pickups[i].x), view_y(pickups[i].y), 11.0f, UI_CYAN, 1.0f);
        al_draw_bitmap(icon, view_x(pickups[i].x) - 8.0f,
            view_y(pickups[i].y) - 8.0f + bob, 0);
    }
}

void draw_game()
{
    int i;
    bool is_bacteria;
    ALLEGRO_TRANSFORM shake;
    ALLEGRO_TRANSFORM world;
    ALLEGRO_COLOR nanobo_tint = al_map_rgb_f(1.0f, 1.0f, 1.0f);
    const char* message;
    float aim_x;
    float aim_y;
    float px;
    float py;
    int card_target;
    bool card_from_cursor;
    float card_y;
    int far_target;
    float far_y;
    float top_card_bottom = -1.0f;

    // o mundo para na faixa jogavel: sprite nenhum entra no painel
    al_set_clipping_rectangle(0, 0, SCREEN_W, PLAY_H);

    // tremor so no desenho do mundo: a camera e a simulacao nao mudam (#221);
    // o tremor e medido em pixels do mundo
    al_identity_transform(&shake);
    al_translate_transform(&shake, feel_offset_x() * WORLD_SCALE, feel_offset_y() * WORLD_SCALE);
    al_use_transform(&shake);

    // daqui ate o fim do mundo tudo e desenhado em pixels do mundo, ampliado
    al_identity_transform(&world);
    al_scale_transform(&world, (float)WORLD_SCALE, (float)WORLD_SCALE);
    al_compose_transform(&world, &shake);
    al_use_transform(&world);

    // a sala atual (e a vizinha durante o deslize) em tiles do atlas do orgao
    tiles_load(current_phase() - 1);

    if (level_transition_active())
    {
        tiles_draw_room(level_transition_from(), view_offset(camera.x), view_offset(camera.y));
        tiles_draw_room(level_transition_to(), view_offset(camera.x), view_offset(camera.y));
    }
    else if (level_current_room() >= 0)
    {
        tiles_draw_room(level_current_room(), view_offset(camera.x), view_offset(camera.y));
    }

    // perigos: biofilme amarelado e nuvem de endotoxina arroxeada, por baixo dos agentes (#237)
    for (i = 0; i < MAX_HAZARDS; i++)
    {
        float a;

        if (!hazards[i].active)
        {
            continue;
        }

        if (hazards[i].kind == HAZARD_BIOFILM)
        {
            a = 0.30f;
            al_draw_filled_circle(view_x(hazards[i].x), view_y(hazards[i].y), hazards[i].radius,
                al_map_rgba_f(0.62f * a, 0.66f * a, 0.30f * a, a));
            al_draw_circle(view_x(hazards[i].x), view_y(hazards[i].y), hazards[i].radius,
                al_map_rgba_f(0.8f * 0.6f, 0.85f * 0.6f, 0.45f * 0.6f, 0.6f), 1.0f);
        }
        else
        {
            // a nuvem avisa o que faz (02/12): o miolo mais forte, um anel
            // pulsando entre 0,5 e 0,9 de alfa a cada meio segundo e, no
            // primeiro 0,4 s, um anel que abre do corpo da bacteria eliminada
            float age = ENDOTOXIN_TIME - hazards[i].life;
            float ring = 0.7f + 0.2f * sinf((float)match_time * 2.0f * (float)M_PI / 0.5f);

            a = 0.36f + 0.10f * sinf((float)match_time * 9.0f);
            al_draw_filled_circle(view_x(hazards[i].x), view_y(hazards[i].y),
                hazards[i].radius * (0.9f + 0.1f * (hazards[i].life / ENDOTOXIN_TIME)),
                al_map_rgba_f(0.70f * a, 0.22f * a, 0.70f * a, a));
            al_draw_circle(view_x(hazards[i].x), view_y(hazards[i].y),
                hazards[i].radius, al_map_rgba_f(0.85f, 0.35f, 0.85f, ring), 2.0f);

            if (age >= 0.0f && age < 0.4f)
            {
                float open = age / 0.4f;

                al_draw_circle(view_x(hazards[i].x), view_y(hazards[i].y),
                    hazards[i].radius * (0.2f + 0.8f * open),
                    al_map_rgba_f(0.85f, 0.35f, 0.85f, 0.9f * (1.0f - open)), 2.0f);
            }
        }
    }

    // pilus do plasmidio (Task 9): a linha visivel entre a doadora e as
    // vizinhas, pulsando ate a resistencia passar; por baixo dos agentes
    {
        int pairs = puzzle_pilus_count();

        for (i = 0; i < pairs; i++)
        {
            float x1;
            float y1;
            float x2;
            float y2;

            if (!puzzle_pilus_pair(i, &x1, &y1, &x2, &y2))
            {
                continue;
            }

            al_draw_line(view_x(x1), view_y(y1), view_x(x2), view_y(y2),
                al_map_rgba_f(0.55f, 0.95f, 0.85f, 0.55f), 1.0f);
            al_draw_filled_circle(view_x(x2), view_y(y2), 2.0f,
                al_map_rgba_f(0.55f, 0.95f, 0.85f, 0.75f));
        }
    }

    // avisos dos ataques assinatura ficam no chao, abaixo dos agentes (02/12)
    draw_telegraphs();
    draw_jet_strip();
    draw_pickups();

    for (i = 0; i < agents_total(); i++)
    {
        // agente neutralizado sai do desenho; o virus de dentro da celula e
        // desenhado junto com ela (#85)
        if (!agents[i].active || virus_inside(i))
        {
            continue;
        }

        // a micobacteria e bactéria para as regras, mas tem sprite e leitura
        // proprios (BAAR): nao entra no caminho do coco cinza nem no Gram
        is_bacteria = species_is_bacterium(agents[i].species)
            && agents[i].species != SPECIES_MYCOBACTERIUM;

        // sombra de contato: o agente deixa de parecer colado no fundo (#220);
        // no tamanho de cada especie, do virus de 16 px a celula de 64 (#235)
        al_draw_filled_ellipse(view_x(agents[i].x), view_y(agents[i].y) + 0.85f * agent_radius(i),
            0.85f * agent_radius(i), 0.3f * agent_radius(i), CONTACT_SHADOW);

        // bacteria sem leitura: silhueta azulada, sem forma nem cor que entregue o grupo (#220)
        // o virus fica de fora: o estado dele e lido no mundo, sem scanner (#84)
        if (is_bacteria && agents[i].layers == 0)
        {
            // disco de holograma com "?": ainda nao se sabe o que e (#241)
            al_draw_bitmap(silhouette_sprite, view_x(agents[i].x) - (float)AGENT_RADIUS,
                view_y(agents[i].y) - (float)AGENT_RADIUS, 0);
            draw_treatment_marks(i);
            continue;
        }

        // bacteria lida: sprite cinza da forma; na camada 2, tingido pelo Gram e com anel (#214)
        if (is_bacteria)
        {
            ALLEGRO_COLOR tint = al_map_rgb_f(1.0f, 1.0f, 1.0f);
            bool stained = agents[i].layers >= MAX_LAYERS;

            if (stained)
            {
                // a leitura errada da estacao de Gram tinge a Gram+ de rosa (Task 9)
                tint = species_is_gram_positive(agents[i].species) && !agents[i].misread
                    ? GRAM_POS_TINT : GRAM_NEG_TINT;
            }

            al_draw_tinted_bitmap(bacteria_sprite(agents[i].shape, agents[i].variant), tint,
                view_x(agents[i].x) - AGENT_RADIUS,
                view_y(agents[i].y) - AGENT_RADIUS, 0);

            if (stained)
            {
                al_draw_circle(view_x(agents[i].x), view_y(agents[i].y),
                    (float)AGENT_RADIUS + 2.0f,
                    species_is_gram_positive(agents[i].species) && !agents[i].misread
                        ? UI_PURPLE : UI_PINK, 1.0f);
            }

            draw_treatment_marks(i);
            continue;
        }

        // hifa: um segmento septado de 16 px por vez, girado na direcao dela;
        // desenhada antes da colonia, que cobre a base (#229)
        if (agents[i].species == SPECIES_MOLD && agents[i].hypha_len > 0)
        {
            float tx;
            float ty;
            float angle = atan2f(agents[i].hypha_dy, agents[i].hypha_dx);
            // hifa para a esquerda: espelha na vertical para o brilho ficar em cima
            int flip = agents[i].hypha_dx < 0.0f ? ALLEGRO_FLIP_VERTICAL : 0;
            int k;

            for (k = 1; k <= agents[i].hypha_len; k++)
            {
                hypha_segment(i, k, &tx, &ty);
                al_draw_rotated_bitmap(hypha_sprite,
                    (float)al_get_bitmap_width(hypha_sprite) / 2.0f,
                    (float)al_get_bitmap_height(hypha_sprite) / 2.0f,
                    view_x(tx), view_y(ty), angle, flip);
            }
        }

        // fungos: silhueta ate a 1a leitura, depois o sprite no tamanho dele
        // (levedura 40, colonia 48, esporo 8); a hifa acima aparece desde o inicio (#232)
        if (species_is_fungus(agents[i].species))
        {
            if (agents[i].layers == 0)
            {
                draw_fungus_silhouette(i);
            }
            else
            {
                ALLEGRO_BITMAP* bmp = species_sprite(agents[i].species, agents[i].variant);
                float w = (float)al_get_bitmap_width(bmp);
                float h = (float)al_get_bitmap_height(bmp);
                float scale = 1.0f;

                // aviso do broto: a levedura incha de 1,0 a YEAST_SWELL (02/12)
                if (agents[i].species == SPECIES_YEAST && agents[i].windup > 0.0f
                    && agents[i].windup_total > 0.0f)
                {
                    float swell = 1.0f - agents[i].windup / agents[i].windup_total;

                    scale = 1.0f + (YEAST_SWELL - 1.0f) * swell;
                }

                al_draw_scaled_bitmap(bmp, 0.0f, 0.0f, w, h,
                    view_x(agents[i].x) - w * scale / 2.0f,
                    view_y(agents[i].y) - h * scale / 2.0f,
                    w * scale, h * scale, 0);
            }

            draw_fungus_marks(i);
            continue;
        }

        // parasitas dos casos 2 a 4: silhueta ate a primeira leitura, depois o
        // sprite pela especie (Task 11)
        if ((agents[i].species == SPECIES_PLASMODIUM
            || agents[i].species == SPECIES_TRYPANOSOMA
            || agents[i].species == SPECIES_MYCOBACTERIUM) && agents[i].layers == 0)
        {
            draw_fungus_silhouette(i);
            draw_treatment_marks(i);
            continue;
        }

        // gametócito da malária: folha de 2 quadros de 16x16 (spec 01/12 §3)
        if (agents[i].species == SPECIES_PLASMODIUM
            && agents[i].stage == STAGE_GAMETOCYTE && gametocyte_sprite != NULL)
        {
            int frame = (int)(match_time / 0.3) % 2;
            float gsize = 16.0f * PROTOZOA_DRAW_SCALE;

            // lido como os outros protozoarios: halo e 1,5x (review 03/12)
            draw_protozoa_halo(i, gsize);
            al_draw_scaled_bitmap(gametocyte_sprite, (float)(frame * 16), 0.0f, 16.0f, 16.0f,
                view_x(agents[i].x) - gsize / 2.0f, view_y(agents[i].y) - gsize / 2.0f,
                gsize, gsize, 0);
            draw_treatment_marks(i);
            continue;
        }

        // virus e celula em escala biologica: 16 px o virus e 64 px a celula,
        // e o sprite ja tem esse tamanho (#235, #241)
        {
            ALLEGRO_BITMAP* bmp = species_sprite(agents[i].species, agents[i].variant);
            float size = 2.0f * agent_radius(i)
                + (agents[i].species == SPECIES_CELL ? 8.0f : 2.0f);
            ALLEGRO_COLOR tint = al_map_rgb_f(1.0f, 1.0f, 1.0f);

            // protozoario lido: maior e com halo, colisao igual (review 03/12)
            if (protozoa_lit(i))
            {
                size = size * PROTOZOA_DRAW_SCALE;
                draw_protozoa_halo(i, size);
            }

            // hemacia com esquizonte: a arte propria da celula infectada
            if (agents[i].species == SPECIES_CELL)
            {
                int p = cell_virus(i);

                if (p != -1 && agents[p].species == SPECIES_PLASMODIUM
                    && agents[i].layers > 0)
                {
                    bmp = infected_cell_sprite;
                }
            }

            // macrofago infectado: a arte propria depois da primeira leitura
            // (spec 01/12 §3)
            if (agents[i].species == SPECIES_MACROPHAGE
                && infected_macrophage_sprite != NULL && agents[i].layers > 0)
            {
                int p = cell_virus(i);

                if (p != -1 && agents[p].species == SPECIES_TRYPANOSOMA)
                {
                    int frame = (int)(match_time / 0.3) % 2;

                    al_draw_bitmap_region(infected_macrophage_sprite,
                        (float)(frame * 32), 0.0f, 32.0f, 32.0f,
                        view_x(agents[i].x) - 16.0f, view_y(agents[i].y) - 16.0f, 0);
                    draw_treatment_marks(i);
                    continue;
                }
            }

            // o nanobo atravessa a celula: com o centro dele sobre ela, ela fica
            // a 40% e o alfa sobe linear ate 100% a 12 px da borda (03/12)
            if (agents[i].species == SPECIES_CELL)
            {
                float pdx = player.x - agents[i].x;
                float pdy = player.y - agents[i].y;
                float inner = agent_radius(i) + (float)PLAYER_RADIUS;
                float over = sqrtf(pdx * pdx + pdy * pdy) - inner;
                float alpha = 1.0f;

                if (over <= 0.0f)
                {
                    alpha = 0.4f;
                }
                else if (over < 12.0f)
                {
                    alpha = 0.4f + 0.6f * over / 12.0f;
                }

                tint = al_map_rgba_f(alpha, alpha, alpha, alpha);
            }

            // o MDR é o mesmo bacilo, em tom mais escuro (spec 01/12 §3)
            if (agents[i].species == SPECIES_MYCOBACTERIUM && agents[i].mdr)
            {
                tint = al_map_rgb_f(0.55f, 0.55f, 0.68f);
            }

            al_draw_tinted_scaled_bitmap(bmp, tint, 0.0f, 0.0f,
                (float)al_get_bitmap_width(bmp), (float)al_get_bitmap_height(bmp),
                view_x(agents[i].x) - size / 2.0f, view_y(agents[i].y) - size / 2.0f,
                size, size, 0);
        }

        // ninho de amastigotas dentro da celula do musculo (Task 11): so depois
        // de a celula ser lida, senao o ninho entregava a resposta
        if (agents[i].species == SPECIES_CELL && cell_virus(i) != -1
            && agents[cell_virus(i)].species == SPECIES_TRYPANOSOMA
            && agents[i].layers > 0)
        {
            float nw = (float)al_get_bitmap_width(amastigote_nest_sprite);

            al_draw_bitmap(amastigote_nest_sprite, view_x(agents[i].x) - nw / 2.0f,
                view_y(agents[i].y) - nw / 2.0f, 0);
        }

        // bacilo de Koch dentro do macrofago: so aparece depois do Ziehl-Neelsen
        if (agents[i].species == SPECIES_MACROPHAGE)
        {
            int b = cell_virus(i);

            // o item Ziehl-Neelsen e o modulo do scanner: com ele, o BAAR
            // aparece no macrofago mesmo fora da estacao (Task 11)
            if (b != -1 && (agents[b].layers > 0 || case_has_item(ITEM_ZIEHL)))
            {
                ALLEGRO_BITMAP* mb = species_sprite(SPECIES_MYCOBACTERIUM, agents[b].variant);

                al_draw_scaled_bitmap(mb, 0.0f, 0.0f,
                    (float)al_get_bitmap_width(mb), (float)al_get_bitmap_height(mb),
                    view_x(agents[i].x) - 8.0f, view_y(agents[i].y) - 8.0f,
                    16.0f, 16.0f, 0);
                draw_treatment_marks(b);
            }
        }

        // celula infectada (#85, #87): o virus pisca la dentro, no ritmo de
        // LYSOGENIC_BLINK; no eclipse ele ja fez copias e a celula pulsa vermelha,
        // o aviso de que vai romper; depois da leitura, o arco ambar mostra o tempo
        if (agents[i].species == SPECIES_CELL && cell_virus(i) != -1
            && agents[cell_virus(i)].species == SPECIES_VIRUS)
        {
            int v = cell_virus(i);
            float cx = view_x(agents[i].x);
            float cy = view_y(agents[i].y);
            ALLEGRO_BITMAP* vb = species_sprite(SPECIES_VIRUS, agents[v].variant);
            float vw = (float)al_get_bitmap_width(vb);
            float vh = (float)al_get_bitmap_height(vb);
            bool eclipse = agents[v].virus_state == VIRUS_ECLIPSE;

            if (eclipse)
            {
                float a = 0.22f + 0.18f * sinf((float)match_time * 18.0f);

                al_draw_filled_circle(cx, cy, agent_radius(i) + 2.0f,
                    al_map_rgba_f(0.9f * a, 0.2f * a, 0.25f * a, a));
                al_draw_circle(cx, cy, agent_radius(i) + 4.0f, UI_RED, 2.0f);
                al_draw_scaled_bitmap(vb, 0.0f, 0.0f, vw, vh, cx + 2.0f, cy - 16.0f, 12.0f, 12.0f, 0);
                al_draw_scaled_bitmap(vb, 0.0f, 0.0f, vw, vh, cx - 14.0f, cy - 4.0f, 12.0f, 12.0f, 0);
                al_draw_scaled_bitmap(vb, 0.0f, 0.0f, vw, vh, cx + 4.0f, cy + 4.0f, 12.0f, 12.0f, 0);
            }
            else if ((int)(match_time / LYSOGENIC_BLINK) % 2 == 0)
            {
                // fundo escuro: o virus nao se perde entre as organelas
                al_draw_filled_circle(cx + 11.0f, cy - 7.0f, 9.0f, al_map_rgba_f(0.04f, 0.06f, 0.1f, 0.75f));
                al_draw_scaled_bitmap(vb, 0.0f, 0.0f, vw, vh, cx + 4.0f, cy - 14.0f, 14.0f, 14.0f, 0);
            }

            if (agents[i].layers > 0 && !eclipse)
            {
                float left = fminf(agents[v].lysogenic_timer / LYSOGENIC_TIME, 1.0f);

                al_draw_arc(cx, cy, agent_radius(i) + 6.0f, -ALLEGRO_PI / 2.0f,
                    left * 2.0f * ALLEGRO_PI, UI_AMBER, 2.0f);
            }
        }

        // celula colonizada: barra curta da vida dela, acima do sprite (#235)
        if (agents[i].species == SPECIES_CELL && agents[i].cell_health < CELL_HEALTH)
        {
            float bx = view_x(agents[i].x) - 16.0f;
            float by = view_y(agents[i].y) - agent_radius(i) - 8.0f;

            al_draw_filled_rectangle(bx, by, bx + 32.0f, by + 3.0f, UI_SLOT);
            al_draw_filled_rectangle(bx, by, bx + 32.0f * agents[i].cell_health / CELL_HEALTH,
                by + 3.0f, UI_RED);
        }
    }

    // o chefe da sala fica por cima dos agentes e abaixo do nanobo (Task 7)
    draw_boss();

    // dica do tutorial presa ao agente: some no primeiro scan, volta no tiro sem leitura (#219)
    if (tutorial_hint_target() != -1)
    {
        const char* hint = "[botão direito]: escanear";
        int hint_w = marked_text_width(hint);
        float hx = floorf(view_x(agents[tutorial_hint_target()].x) * WORLD_SCALE - (float)hint_w / 2.0f);
        float hy = (view_y(agents[tutorial_hint_target()].y) - agent_radius(tutorial_hint_target()))
            * WORLD_SCALE - 40.0f;

        // a placa e da interface: desenhada na tela, so com o tremor
        al_use_transform(&shake);

        // a tampa de tecla de 28 px cabe com folga; a moldura neutra nao briga
        // com a borda ciano da tecla
        draw_panel(hx - 8.0f, hy - 12.0f, (float)hint_w + 16.0f, 40.0f, UI_INK, UI_FRAME);
        draw_marked_text(hx, hy, UI_CYAN, hint);
        al_use_transform(&world);
    }

    // a sombra do nanobo fica sob o anel magnetico, que flutua embaixo (#220, #240)
    al_draw_filled_ellipse(view_x(player.x), view_y(player.y) + 21.0f,
        13.0f, 3.0f, CONTACT_SHADOW);

    // o nanobo e desenhado onde o mundo deixou ele, ja descontada a camera
    // a linha do spritesheet e a direcao quando a arte tem as quatro (#30)
    int nanobo_row = (al_get_bitmap_height(nanobo) >= 4 * PLAYER_FRAME) ? (int)player.facing : 0;

    // o nanobo pisca enquanto a invulnerabilidade dura (#221)
    if (invulnerability_left() > 0.0f && (int)(invulnerability_left() * 12.0f) % 2 == 1)
    {
        nanobo_tint = al_map_rgba_f(0.3f, 0.3f, 0.3f, 0.3f);
    }

    // quadro de 48 px centrado no nanobo: a cabeca e o corpo ficam no circulo
    // de colisao e o anel magnetico flutua logo abaixo (#240)
    al_draw_tinted_bitmap_region(nanobo, nanobo_tint, (float)(player_frame() * PLAYER_FRAME),
        (float)(nanobo_row * PLAYER_FRAME), (float)PLAYER_FRAME, (float)PLAYER_FRAME,
        view_x(player.x) - (float)PLAYER_FRAME / 2.0f, view_y(player.y) - (float)PLAYER_FRAME / 2.0f, 0);

    // anel da defesa: ciano enquanto protege, apagado durante a recarga (#17);
    // no raio do escudo que destroi os projeteis (#236)
    if (defense_state() == 1)
    {
        al_draw_circle(view_x(player.x), view_y(player.y), SHIELD_RADIUS, UI_CYAN, 2);
    }
    else if (defense_state() == 2)
    {
        al_draw_circle(view_x(player.x), view_y(player.y), SHIELD_RADIUS,
            UI_FRAME, 2);
    }

    // projetil de cor neutra, a forma mostra o mecanismo (RF-04, #242): cunha
    // da Ruptura, gota da Dissolucao, Y da Neutralizacao e
    // anel da Lise; o anel liso da Perfuracao e a 6a linha da folha; o desenho
    // aponta para a direita e gira na direcao do voo
    for (i = 0; i < MAX_PROJECTILES; i++)
    {
        int frame = (int)(match_time / 0.08) % 2;

        if (!projectiles[i].active)
        {
            continue;
        }

        px = view_x(projectiles[i].x);
        py = view_y(projectiles[i].y);

        al_draw_tinted_scaled_rotated_bitmap_region(shots_sheet,
            (float)(frame * SHOT_FRAME), shot_row(projectiles[i].laser),
            (float)SHOT_FRAME, (float)SHOT_FRAME, al_map_rgb_f(1.0f, 1.0f, 1.0f),
            (float)SHOT_FRAME / 2.0f, (float)SHOT_FRAME / 2.0f, px, py, 1.0f, 1.0f,
            atan2f(projectiles[i].dy, projectiles[i].dx), 0);
    }

    // projeteis inimigos: a toxina e uma gota verde-amarela com contorno (#236, #241)
    for (i = 0; i < MAX_ENEMY_SHOTS; i++)
    {
        if (!enemy_shots[i].active)
        {
            continue;
        }

        px = view_x(enemy_shots[i].x);
        py = view_y(enemy_shots[i].y);

        // virus da rajada: o proprio sprite do virus, pequeno, em voo (#86)
        if (enemy_shots[i].kind == SHOT_VIRION)
        {
            al_draw_scaled_bitmap(virus_sprite, 0.0f, 0.0f,
                (float)al_get_bitmap_width(virus_sprite), (float)al_get_bitmap_height(virus_sprite),
                px - 6.0f, py - 6.0f, 12.0f, 12.0f, 0);
            continue;
        }

        // esporo do bolor em voo: o conidio de 8x8, o mesmo do pousado (#229)
        if (enemy_shots[i].kind == SHOT_SPORE)
        {
            al_draw_bitmap(spore_sprite, px - 4.0f, py - 4.0f, 0);
            continue;
        }

        // cuspe caseoso do linfonodo: a mesma gota, em tom caseoso (02/12)
        if (enemy_shots[i].kind == SHOT_CASEUM)
        {
            al_draw_tinted_bitmap(toxin_sprite, al_map_rgb_f(0.86f, 0.82f, 0.62f),
                px - 4.0f, py - 4.0f, 0);
            continue;
        }

        // broto cuspido pela levedura: a gota em tom de levedura (02/12)
        if (enemy_shots[i].kind == SHOT_BUD)
        {
            al_draw_tinted_bitmap(toxin_sprite, al_map_rgb_f(0.95f, 0.78f, 0.45f),
                px - 4.0f, py - 4.0f, 0);
            continue;
        }

        // tiro teleguiado do bacilo de Koch: a gota em tom de bacilo (02/12)
        if (enemy_shots[i].kind == SHOT_HOMING)
        {
            al_draw_tinted_bitmap(toxin_sprite, al_map_rgb_f(0.92f, 0.55f, 0.55f),
                px - 4.0f, py - 4.0f, 0);
            continue;
        }

        // virion do aglomerado: o sprite do virus em voo, sem cair livre (02/12)
        if (enemy_shots[i].kind == SHOT_CLUMP)
        {
            al_draw_scaled_bitmap(virus_sprite, 0.0f, 0.0f,
                (float)al_get_bitmap_width(virus_sprite), (float)al_get_bitmap_height(virus_sprite),
                px - 5.0f, py - 5.0f, 10.0f, 10.0f, 0);
            continue;
        }

        // toxina: a gota de 8x8 centrada no projetil (#241)
        al_draw_bitmap(toxin_sprite, px - 4.0f, py - 4.0f, 0);
    }

    draw_feel_world();

    // o resto da tela nao treme
    al_identity_transform(&shake);
    al_use_transform(&shake);

    // avisos dos puzzles (Task 9), na tela: o termometro do ciclo, as cargas
    // do Ataque T e a contagem do pilus
    {
        float cycle = puzzle_cycle_progress();
        int charges = puzzle_hidden_charges();
        char line[48];

        if (cycle >= 0.0f)
        {
            float tx = (float)SCREEN_W - 96.0f;
            float ty = 18.0f;
            float th = 88.0f;
            float warn = puzzle_cycle_warning();
            float fill = fmaxf(fminf(cycle, 1.0f), 0.0f);
            ALLEGRO_COLOR color = warn > 0.0f ? UI_RED : UI_AMBER;
            float fh;

            ui_text(UI_DIM, tx - 8.0f, ty - 2.0f, 0, "CICLO");
            al_draw_filled_rectangle(tx, ty + 16.0f, tx + 12.0f, ty + th, UI_INK);
            al_draw_rectangle(tx, ty + 16.0f, tx + 12.0f, ty + th, UI_FRAME, 1.0f);

            fh = (th - 20.0f) * fill;
            al_draw_filled_rectangle(tx + 2.0f, ty + th - 2.0f - fh, tx + 10.0f,
                ty + th - 2.0f, color);

            al_draw_filled_circle(tx + 6.0f, ty + th + 8.0f, 9.0f, color);
            al_draw_circle(tx + 6.0f, ty + th + 8.0f, 9.0f, UI_FRAME, 1.0f);
        }

        if (charges >= 0)
        {
            snprintf(line, sizeof(line), "Ataque T: %d cargas", charges);
            draw_panel(16.0f, 16.0f, (float)ui_text_width(line) + 24.0f, 30.0f,
                UI_INK, UI_FRAME);
            ui_text(charges > 0 ? UI_WARM : UI_RED, 28.0f, 23.0f, 0, line);
        }
        else if (puzzle_pilus_count() > 0)
        {
            snprintf(line, sizeof(line), "pilus: %d s", (int)ceilf(puzzle_pilus_left()));
            draw_panel(16.0f, 16.0f, (float)ui_text_width(line) + 24.0f, 30.0f,
                UI_INK, UI_FRAME);
            ui_text(UI_WARM, 28.0f, 23.0f, 0, line);
        }
        else if (puzzle_samples() >= 0)
        {
            // antibiograma (03/12): quantas bacterias ja foram lidas ate o fim
            int samples = puzzle_samples();

            snprintf(line, sizeof(line), "amostras: %d de %d", samples, ANTIBIOGRAM_SAMPLES);
            draw_panel(16.0f, 16.0f, (float)ui_text_width(line) + 24.0f, 30.0f,
                UI_INK, UI_FRAME);
            ui_text(samples >= ANTIBIOGRAM_SAMPLES ? UI_GREEN : UI_WARM, 28.0f, 23.0f, 0, line);
        }
    }

    // flash vermelho curto na faixa do mundo ao levar dano (#221)
    if (feel_flash_time > 0.0f)
    {
        float a = 0.35f * feel_flash_time / FEEL_FLASH_TIME;

        al_draw_filled_rectangle(0.0f, 0.0f, (float)SCREEN_W, (float)PLAY_H,
            al_map_rgba_f(0.9f * a, 0.1f * a, 0.1f * a, a));
    }

    // ficha do scanner so com alvo (#243): calculada aqui para o aviso desviar dela
    card_target = scan_card_target(&card_from_cursor);
    card_y = card_target != -1 ? scan_card_y(card_target) : -1.0f;

    // sem ficha, o alvo sob o cursor fora do alcance ganha a ficha curta
    far_target = far_card_target();
    far_y = far_target != -1 ? far_card_y(far_target) : -1.0f;

    if (card_target != -1 && card_y < (float)PLAY_H / 2.0f)
    {
        top_card_bottom = card_y + (float)CARD_H;
    }
    else if (far_target != -1 && far_y < (float)PLAY_H / 2.0f)
    {
        top_card_bottom = far_y + (float)FAR_CARD_H;
    }

    // feedback educacional curto da ultima decisao (#178), com placa de fundo;
    // so na fase: a pausa e as telas de fim nao herdam a placa (QA de 01/12)
    message = game_get_scene() == GAME_SCENE_GAME ? feedback_text() : NULL;

    if (game_get_scene() == GAME_SCENE_GAME)
    {
        message = room_kind_toast(message);
    }

    if (message != NULL)
    {
        int text_w = marked_text_width(message);
        float box_x = floorf(((float)SCREEN_W - (float)text_w) / 2.0f);
        float box_y = (float)(PLAY_H - 60);

        // com a ficha embaixo, o aviso sobe para cima dela
        if (card_target != -1 && card_y > (float)PLAY_H / 2.0f)
        {
            box_y = card_y - 44.0f;
        }
        else if (far_target != -1 && far_y > (float)PLAY_H / 2.0f)
        {
            box_y = far_y - 44.0f;
        }

        draw_panel(box_x - UI_PAD, box_y - 8.0f, (float)text_w + 2.0f * UI_PAD, 32.0f, UI_INK, UI_FRAME);
        draw_marked_text(box_x, box_y, UI_WARM, message);
    }

    // o aviso de objetivo fica no topo; o feedback continua embaixo (#246)
    draw_objective_notice(top_card_bottom);

    // a ficha fica dentro do recorte do mundo: nada dela vaza para o HUD
    if (card_target != -1)
    {
        draw_scan_card(card_target, card_from_cursor, card_y);
    }
    else if (far_target != -1)
    {
        draw_far_card(far_target, far_y);
    }

    // mira livre: o cursor do sistema some na fase e vira esta marca (#198);
    // o quadro diz se o tiro sai agora e a cor e a da arma (#246); com a caixa
    // do diario aberta ela some
    aim_x = to_logical_x(mouse_x);
    aim_y = to_logical_y(mouse_y);

    if (game_get_scene() == GAME_SCENE_GAME && pending_card() == CARD_NONE
        && aim_x >= 0.0f && aim_x < (float)SCREEN_W
        && aim_y >= 0.0f && aim_y < (float)PLAY_H)
    {
        ui_tinted_bitmap_region(aim_sprite, laser_color(player.laser),
            (float)((int)aim_frame() * AIM_FRAME_SIZE), 0.0f,
            (float)AIM_FRAME_SIZE, (float)AIM_FRAME_SIZE,
            floorf(aim_x) - (float)(AIM_CENTER * UI_SCALE),
            floorf(aim_y) - (float)(AIM_CENTER * UI_SCALE), 0);
    }

#ifdef _DEBUG
    // F1 mostra o estado e o tempo de cada virus da fase (#84)
    if (show_debug)
    {
        char line[96];
        int used = snprintf(line, sizeof(line), "QA virus");

        for (i = 0; i < agents_total() && used > 0 && used < (int)sizeof(line); i++)
        {
            if (agents[i].species != SPECIES_VIRUS || !agents[i].active)
            {
                continue;
            }

            used += snprintf(line + used, sizeof(line) - (size_t)used, " %d:%s%.1f",
                agents[i].id, agents[i].virus_state == VIRUS_LYSOGENIC ? "L"
                    : agents[i].virus_state == VIRUS_ECLIPSE ? "E" : "F",
                agents[i].lysogenic_timer);
        }

        ui_text(UI_DIM, 16, 16, 0, line);
    }
#endif

    // o clip do painel nao pode intersectar o clip do mundo, senao o HUD some
    al_reset_clipping_rectangle();

    draw_hud();
}

// aviso "[E] verbo" do interagivel mais proximo (02/12): a tampa da tecla e o
// verbo ficam sobre o objeto, na faixa do mundo; a barra enche enquanto segura
void draw_interact_prompt(void)
{
    const char* verb = interact_prompt_verb();
    char far_text[64];
    bool far = false;
    float wx;
    float wy;
    float sx;
    float sy;
    float width;
    float x;
    float fill;

    if (verb == NULL || verb[0] == '\0' || !interact_prompt_position(&wx, &wy))
    {
        // de longe (03/12): a ate 3 tiles mostra o que e e pede para chegar
        verb = interact_hint_verb(&wx, &wy);

        if (verb == NULL || verb[0] == '\0')
        {
            return;
        }

        snprintf(far_text, sizeof(far_text), "%s · chegue perto", verb);
        verb = far_text;
        far = true;
    }

    // a bancada aberta e modal: o aviso do E nao fica por cima dela
    if (station_active())
    {
        return;
    }

    sx = view_x(wx) * (float)WORLD_SCALE;
    sy = view_y(wy) * (float)WORLD_SCALE - 44.0f;
    width = 2.0f * (float)KEY_CAP_PAD + (float)ui_text_width("E") + 8.0f
        + (float)ui_text_width(verb);

    // o aviso nao sai da faixa jogavel nem da tela
    x = sx - width / 2.0f;
    if (x < 8.0f)
    {
        x = 8.0f;
    }
    if (x + width > (float)SCREEN_W - 8.0f)
    {
        x = (float)SCREEN_W - 8.0f - width;
    }
    if (sy < 8.0f)
    {
        sy = 8.0f;
    }
    if (sy + 40.0f > (float)PLAY_H)
    {
        sy = (float)PLAY_H - 40.0f;
    }

    draw_panel(x - (float)UI_PAD, sy - 6.0f, width + 2.0f * (float)UI_PAD, 34.0f,
        UI_VEIL(0.92f), UI_KEY);

    sx = ui_key_cap(x, sy, "E", 1.0f);
    ui_text(far ? UI_DIM : UI_TEXT, sx + 8.0f, sy, 0, verb);

    // barra de segurar: enche de 0 a 1 s, o meio segundo ja conclui
    fill = interact_hold_progress();

    if (fill > 0.0f)
    {
        al_draw_filled_rectangle(x, sy + 24.0f, x + width, sy + 28.0f, UI_SLOT);
        al_draw_filled_rectangle(x, sy + 24.0f, x + width * fill, sy + 28.0f, UI_AMBER);
    }
}
