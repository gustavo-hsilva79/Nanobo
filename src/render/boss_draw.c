// chefe na faixa do mundo (Task 7): sprite de dois quadros, amarras do
// Aspergillus, aviso do ataque e clarão do golpe. o cartao de entrada e
// desenhado por ultimo, por cima dos avisos e das falas
#define _USE_MATH_DEFINES
#include "../ui/ui.h"
#include "../gameplay/boss.h"

#include <math.h>
#include <stdio.h>

// tempo do cartao de entrada e a esmaecida das duas pontas
#define BOSS_CARD_TIME 2.2f
#define BOSS_CARD_FADE 0.35f
#define BOSS_CARD_W 800.0f
#define BOSS_CARD_H 88.0f
// abaixo da barra do chefe (12 a 60) e acima do aviso (164) durante o cartao
#define BOSS_CARD_Y 72.0f

// o quadro do sprite troca a cada BOSS_FRAME_TIME
#define BOSS_FRAME_TIME 0.35f

// estado do cartao e das transicoes de entrada, golpe e morte
static bool boss_seen_active = false;
static float boss_seen_hurt = 0.0f;
static float boss_card_start = -100.0f;
static BossKind boss_card_kind = BOSS_COUNT;

static float boss_card_age(void)
{
    return (float)match_time - boss_card_start;
}

bool boss_card_visible(void)
{
    float age;

    if (!boss_active() || boss_card_kind != boss.kind)
    {
        return false;
    }

    age = boss_card_age();
    return age >= 0.0f && age <= BOSS_CARD_TIME;
}

// o cartao de nome e da interface: desenhado na tela, com o tremor do mundo
void draw_boss_card(void)
{
    ALLEGRO_TRANSFORM saved;
    ALLEGRO_TRANSFORM screen;
    float alpha = 1.0f;
    float age;
    float x = ((float)SCREEN_W - BOSS_CARD_W) / 2.0f;
    int name_w;
    int text_x;
    const char* name = boss_name(boss_card_kind);

    if (!boss_card_visible())
    {
        return;
    }

    age = boss_card_age();

    if (name == NULL || name[0] == '\0')
    {
        name = "?";
    }

    if (age < BOSS_CARD_FADE)
    {
        alpha = age / BOSS_CARD_FADE;
    }
    else if (age > BOSS_CARD_TIME - BOSS_CARD_FADE)
    {
        alpha = (BOSS_CARD_TIME - age) / BOSS_CARD_FADE;
    }

    if (alpha < 0.0f)
    {
        alpha = 0.0f;
    }

    // a mesma transformacao de tela do mundo: so o tremor, sem a escala 2
    al_copy_transform(&saved, al_get_current_transform());
    al_identity_transform(&screen);
    al_translate_transform(&screen, feel_offset_x() * (float)WORLD_SCALE,
        feel_offset_y() * (float)WORLD_SCALE);
    al_use_transform(&screen);

    draw_panel(x, BOSS_CARD_Y, BOSS_CARD_W, BOSS_CARD_H,
        faded_color(UI_INK, alpha), faded_color(UI_AMBER, alpha));

    name_w = (int)((float)ui_text_width(name) * 1.5f);
    text_x = (SCREEN_W - name_w) / 2;
    ui_text_scaled(faded_color(UI_WARM, alpha), (float)text_x,
        BOSS_CARD_Y + 16.0f, 0, name, 1.5f);

    ui_text(faded_color(UI_DIM, alpha), (float)(SCREEN_W / 2),
        BOSS_CARD_Y + 56.0f, ALLEGRO_ALIGN_CENTRE, "chefe");

    al_use_transform(&saved);
}

// amarras do Aspergillus: hastes claras do chefe ate o vaso, com a ponta
// piscando quando ela esta no aviso dos -15 vitais
static void draw_moorings(void)
{
    int count = boss_mooring_count();
    int warning = boss_mooring_warning();
    int i;

    for (i = 0; i < count; i++)
    {
        int segments = boss_mooring_segments(i);
        float last_x = boss.x;
        float last_y = boss.y;
        int step;

        if (segments < 0)
        {
            continue;
        }

        for (step = 0; step < segments; step++)
        {
            float x;
            float y;
            ALLEGRO_COLOR color = al_map_rgb_f(0.92f, 0.88f, 0.70f);
            float width = 2.0f;

            boss_mooring_point(i, step, &x, &y);

            if (warning == i && step == segments - 1)
            {
                float pulse = 0.5f + 0.5f * sinf((float)match_time * 18.0f);

                color = al_map_rgba_f(1.0f, 0.25f + 0.35f * pulse, 0.25f,
                    0.55f + 0.45f * pulse);
                width = 3.0f;
            }

            al_draw_line(view_x(last_x), view_y(last_y), view_x(x), view_y(y), color, width);
            al_draw_filled_circle(view_x(x), view_y(y), 2.0f, color);

            last_x = x;
            last_y = y;
        }
    }
}

// termometro da febre do esquizonte (Task 8): o ciclo de 8 s no canto
// superior direito, como o CICLO do puzzle; vermelho durante o aviso
static void draw_fever_thermometer(void)
{
    ALLEGRO_TRANSFORM saved;
    ALLEGRO_TRANSFORM screen;
    float fill = boss_fever_progress();
    float tx = (float)SCREEN_W - 96.0f;
    float ty = 18.0f;
    float th = 88.0f;
    float fh;
    ALLEGRO_COLOR color = boss.windup > 0.0f ? UI_RED : UI_AMBER;

    al_copy_transform(&saved, al_get_current_transform());
    al_identity_transform(&screen);
    al_use_transform(&screen);

    ui_text(UI_DIM, tx - 8.0f, ty - 2.0f, 0, "CICLO");
    al_draw_filled_rectangle(tx, ty + 16.0f, tx + 12.0f, ty + th, UI_INK);
    al_draw_rectangle(tx, ty + 16.0f, tx + 12.0f, ty + th, UI_FRAME, 1.0f);

    fh = (th - 20.0f) * fill;
    al_draw_filled_rectangle(tx + 2.0f, ty + th - 2.0f - fh, tx + 10.0f,
        ty + th - 2.0f, color);

    al_draw_filled_circle(tx + 6.0f, ty + th + 8.0f, 9.0f, color);
    al_draw_circle(tx + 6.0f, ty + th + 8.0f, 9.0f, UI_FRAME, 1.0f);

    al_use_transform(&saved);
}

// o ninho de amastigotas pulsa no ritmo do coracao (Task 8)
static void draw_heartbeat(void)
{
    float period = heart_period(patient_vitals);
    float phase;
    float radius;
    ALLEGRO_COLOR color;

    if (period < 0.2f)
    {
        period = 0.2f;
    }

    phase = fmodf(boss.timer, period) / period;
    radius = boss.radius + 6.0f + 10.0f * (1.0f - phase);
    color = al_map_rgba_f(0.9f, 0.25f, 0.3f, 0.25f + 0.35f * phase);

    al_draw_circle(view_x(boss.x), view_y(boss.y), radius, color, 2.0f);
}

// macrofagos com bacilo da muralha: o bastao vermelho so aparece depois da
// leitura do granuloma (Task 8); os saudaveis ficam sem marca
static void draw_carrier_marks(void)
{
    int i;

    if (boss.scanned_layers <= 0)
    {
        return;
    }

    for (i = 0; i < agents_total(); i++)
    {
        float x;
        float y;

        if (!agents[i].active || !boss_macrophage_carrier(i))
        {
            continue;
        }

        x = view_x(agents[i].x);
        y = view_y(agents[i].y) - agent_radius(i) - 9.0f;

        al_draw_circle(x, y, 7.0f, UI_RED, 1.0f);
        al_draw_line(x - 4.0f, y, x + 4.0f, y, UI_RED, 3.0f);
    }
}

void draw_boss(void)
{
    bool active = boss_active();
    ALLEGRO_BITMAP* bmp;
    int frame;

    // nivel grande do feel: entrada, golpe forte e morte (spec 11.1)
    if (active)
    {
        if (!boss_seen_active || boss_card_kind != boss.kind)
        {
            boss_card_kind = boss.kind;
            boss_card_start = (float)match_time;
            feel_boss_intro();
        }

        if (boss.hurt_flash > boss_seen_hurt + 0.005f)
        {
            feel_boss_hit(boss.x, boss.y);
        }
    }
    else if (boss_seen_active && boss_defeated())
    {
        feel_boss_down(boss.x, boss.y);
    }

    boss_seen_active = active;
    boss_seen_hurt = boss.hurt_flash;

    if (active)
    {
        // as amarras ficam atras do corpo do chefe
        if (boss.kind == BOSS_ASPERGILLUS)
        {
            draw_moorings();
        }

        bmp = boss_sprites[boss.kind];

        // sombra de contato: o chefe nao parece colado no fundo
        al_draw_filled_ellipse(view_x(boss.x), view_y(boss.y) + boss.radius * 0.9f,
            boss.radius * 0.95f, boss.radius * 0.3f, CONTACT_SHADOW);

        if (bmp != NULL)
        {
            float frame_w = (float)al_get_bitmap_width(bmp) / 2.0f;
            float frame_h = (float)al_get_bitmap_height(bmp);
            ALLEGRO_COLOR tint = al_map_rgb_f(1.0f, 1.0f, 1.0f);
            float half;

            frame = (int)((float)match_time / BOSS_FRAME_TIME) % 2;
            half = frame_h / 2.0f;

            if (boss.hurt_flash > 0.0f)
            {
                tint = al_map_rgb_f(1.0f, 0.58f, 0.58f);
            }

            al_draw_tinted_bitmap_region(bmp, tint, (float)frame * frame_w, 0.0f,
                frame_w, frame_h, view_x(boss.x) - half, view_y(boss.y) - half, 0);
        }
        else
        {
            // arte ainda nao carregada: o circulo do placeholder
            al_draw_filled_circle(view_x(boss.x), view_y(boss.y), boss.radius,
                al_map_rgba_f(0.7f, 0.2f, 0.25f, 0.85f));
        }

        // a cuspide da valvula cobre a vegetacao na sistole (02/12): a aba
        // escura por cima do corpo e o arco da borda
        if (boss.kind == BOSS_VEGETATION && boss_cycle_covered())
        {
            float flap_x = view_x(boss.x);
            float flap_y = view_y(boss.y) - boss.radius * 0.15f;
            float rx = boss.radius * 1.25f;
            float ry = boss.radius * 0.62f;

            al_draw_filled_ellipse(flap_x, flap_y, rx, ry,
                al_map_rgba_f(0.20f, 0.05f, 0.08f, 0.80f));
            al_draw_arc(flap_x, flap_y, rx * 0.94f, 0.0f, (float)ALLEGRO_PI,
                al_map_rgb_f(0.58f, 0.20f, 0.22f), 2.0f);
        }

        // aviso do ataque: anel vermelho pulsando enquanto o windup corre
        if (boss.windup > 0.0f)
        {
            float pulse = 0.5f + 0.5f * sinf((float)match_time * 18.0f);
            float ring = boss.radius + 8.0f + 6.0f * pulse;

            al_draw_filled_circle(view_x(boss.x), view_y(boss.y), boss.radius + 14.0f,
                al_map_rgba_f(0.55f * (0.25f + 0.15f * pulse), 0.08f, 0.08f,
                    0.25f + 0.15f * pulse));
            al_draw_circle(view_x(boss.x), view_y(boss.y), ring,
                al_map_rgba_f(1.0f, 0.35f, 0.35f, 0.55f + 0.35f * pulse), 2.0f);
        }

        // marcas proprias dos chefes dos casos 2 a 4 (Task 8)
        if (boss.kind == BOSS_SCHIZONT)
        {
            draw_fever_thermometer();
        }
        else if (boss.kind == BOSS_AMASTIGOTE_NEST)
        {
            draw_heartbeat();
        }
        else if (boss.kind == BOSS_GRANULOMA)
        {
            draw_carrier_marks();
        }
        else if (boss.kind == BOSS_MEROSOME)
        {
            // membrana aberta: anel partido e pulsante; fechada: anel fechado
            float open = boss_merosome_open();

            if (open > 0.0f)
            {
                float pulse = 0.5f + 0.5f * sinf((float)match_time * 12.0f);
                float ring = boss.radius + 10.0f + 4.0f * pulse;

                al_draw_arc(view_x(boss.x), view_y(boss.y), ring, 0.4f,
                    (float)ALLEGRO_PI * 1.6f, al_map_rgba_f(1.0f, 0.55f, 0.2f,
                        0.55f + 0.35f * pulse), 3.0f);
            }
            else
            {
                al_draw_circle(view_x(boss.x), view_y(boss.y), boss.radius + 10.0f,
                    al_map_rgba_f(0.62f, 0.60f, 0.72f, 0.65f), 2.0f);
            }
        }
        else if (boss.kind == BOSS_CHAGOMA)
        {
            int nodules = boss_chagoma_nodules_left();
            int k;

            // um nodulo vivo por circulo, em volta do corpo
            for (k = 0; k < nodules; k++)
            {
                float angle = -1.2f + (float)k * 1.2f;
                float nx = view_x(boss.x) + cosf(angle) * (boss.radius + 10.0f);
                float ny = view_y(boss.y) + sinf(angle) * (boss.radius + 10.0f);

                al_draw_filled_circle(nx, ny, 6.0f, al_map_rgba_f(0.86f, 0.42f, 0.38f, 0.9f));
                al_draw_circle(nx, ny, 6.0f, al_map_rgb_f(0.98f, 0.86f, 0.72f), 1.0f);
            }

            // anel de inchaco: mostra os 140 px do golpe durante o aviso
            if (boss_chagoma_swell_warn())
            {
                float pulse = 0.5f + 0.5f * sinf((float)match_time * 16.0f);

                al_draw_filled_circle(view_x(boss.x), view_y(boss.y), 140.0f,
                    al_map_rgba_f(0.40f * (0.25f + 0.15f * pulse), 0.06f, 0.06f,
                        0.18f + 0.10f * pulse));
                al_draw_circle(view_x(boss.x), view_y(boss.y), 140.0f,
                    al_map_rgba_f(1.0f, 0.35f, 0.35f, 0.55f + 0.35f * pulse), 2.0f);
            }
        }
        else if (boss.kind == BOSS_CASEOUS_NODE)
        {
            // capsula fibrosa (fase 0) contra nucleo caseoso exposto (fase 1)
            if (boss.phase == 0)
            {
                int k;

                al_draw_circle(view_x(boss.x), view_y(boss.y), boss.radius + 8.0f,
                    al_map_rgba_f(0.86f, 0.84f, 0.66f, 0.8f), 3.0f);

                // 5 marcas da capsula: cada dose apaga uma
                for (k = 0; k < 5; k++)
                {
                    float angle = -2.4f + (float)k * 1.2f;

                    al_draw_filled_circle(view_x(boss.x) + cosf(angle) * (boss.radius + 8.0f),
                        view_y(boss.y) + sinf(angle) * (boss.radius + 8.0f), 3.0f,
                        k < (int)boss.hp ? al_map_rgb_f(0.92f, 0.86f, 0.58f)
                            : al_map_rgb_f(0.20f, 0.18f, 0.16f));
                }
            }
            else
            {
                float pulse = 0.5f + 0.5f * sinf((float)match_time * 10.0f);

                al_draw_filled_circle(view_x(boss.x), view_y(boss.y), boss.radius + 4.0f,
                    al_map_rgba_f(0.55f * (0.2f + 0.15f * pulse), 0.30f * (0.2f + 0.15f * pulse),
                        0.12f, 0.25f + 0.15f * pulse));
                al_draw_circle(view_x(boss.x), view_y(boss.y), boss.radius + 6.0f,
                    al_map_rgba_f(0.95f, 0.55f, 0.25f, 0.7f), 2.0f);
            }
        }
    }
}
