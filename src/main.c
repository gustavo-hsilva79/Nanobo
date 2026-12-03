#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>

#include "core/game.h"
#include "core/options.h"
#include "entities/entities.h"
#include "gameplay/gameplay.h"
#include "gameplay/level.h"
#include "gameplay/items.h"
#include "gameplay/score.h"
#include "gameplay/puzzle.h"
#include "render/tiles.h"
#include "ui/ui.h"
#include "ui/dialogue.h"

// volume dos efeitos e da musica, de 0 a 1 (#31, #32)
// ganho maximo (volume 100 das opcoes); o padrao 80 fica em 0,55 e 0,30
#define SFX_GAIN 0.6875f
#define MUSIC_GAIN 0.375f

// atualizacoes no maximo entre dois desenhos, depois de um travamento
#define MAX_CATCHUP_TICKS 4

// recursos do jogo, carregados uma vez antes do loop
ALLEGRO_FONT* font = NULL;
static ALLEGRO_FONT* debug_font = NULL; // embutida: so o F1 e o titulo
ALLEGRO_BITMAP* nanobo = NULL;

// game over pelos vitais do paciente (true) ou pela integridade do nanobo (#234)
bool game_over_patient = false;

// icones da interface: scanner e as duas armas
ALLEGRO_BITMAP* scanner_icon = NULL;
ALLEGRO_BITMAP* rupture_icon = NULL;
ALLEGRO_BITMAP* dissolution_icon = NULL;

// icones da Neutralizacao e da Lise, no traco das armas (#242)
ALLEGRO_BITMAP* antibody_icon = NULL;
ALLEGRO_BITMAP* lyse_icon = NULL;

// icone da Perfuracao: o anel do antifungico na membrana (Fase 3)
ALLEGRO_BITMAP* perforate_icon = NULL;
ALLEGRO_BITMAP* scalpel_icon = NULL;
ALLEGRO_BITMAP* narrow_icon = NULL;
ALLEGRO_BITMAP* schizonticide_icon = NULL;
ALLEGRO_BITMAP* radical_icon = NULL;
ALLEGRO_BITMAP* trypanocide_icon = NULL;
ALLEGRO_BITMAP* combined_icon = NULL;
ALLEGRO_BITMAP* pulse_icon = NULL;
ALLEGRO_BITMAP* repair_icon = NULL;
ALLEGRO_BITMAP* serum_icon = NULL;
ALLEGRO_BITMAP* probe_icon = NULL;
ALLEGRO_BITMAP* barrier_icon = NULL;

// arte nova da interface (redesenho): hud, mira, menu, como jogar e telas do hospital
ALLEGRO_BITMAP* nanobo_icon = NULL;
ALLEGRO_BITMAP* map_icons = NULL;
ALLEGRO_BITMAP* heart_pulse = NULL;
ALLEGRO_BITMAP* battery_bar = NULL;
ALLEGRO_BITMAP* ecg_bar = NULL;
ALLEGRO_BITMAP* bar_segment = NULL;
ALLEGRO_BITMAP* aim_sprite = NULL;
ALLEGRO_BITMAP* menu_background = NULL;
ALLEGRO_BITMAP* menu_cells = NULL;
ALLEGRO_BITMAP* howto_background = NULL;
ALLEGRO_BITMAP* hospital_opening = NULL;
ALLEGRO_BITMAP* hospital_victory = NULL;
ALLEGRO_BITMAP* hospital_game_over = NULL;

// corpo do Leo na rota (D8c): 160x320, os tres orgaos das fases a mostra
ALLEGRO_BITMAP* body_chart = NULL;

// retratos das conversas (64x64): medica, nanobo e os quatro pacientes
ALLEGRO_BITMAP* portrait_medica = NULL;
ALLEGRO_BITMAP* portrait_nanobo = NULL;
ALLEGRO_BITMAP* portrait_leo = NULL;
ALLEGRO_BITMAP* portrait_paciente2 = NULL;
ALLEGRO_BITMAP* portrait_paciente3 = NULL;
ALLEGRO_BITMAP* portrait_paciente4 = NULL;

// tiros: uma linha por ferramenta, na ordem do Laser, x 2 quadros de 12x12;
// impactos: 3 linhas (dose certa, sem efeito, eliminado) x 4 quadros de 24x24 (#242)
ALLEGRO_BITMAP* shots_sheet = NULL;
ALLEGRO_BITMAP* impacts_sheet = NULL;

// dispositivos de sala (02/12): 48x16, quadro 0 o kit de teste de G6PD e os
// quadros 1 e 2 o posto de exame desligado e com o resultado normal
ALLEGRO_BITMAP* dispositivos_sprite = NULL;

// titulo do menu montado a partir da fonte, desenhado ampliado
ALLEGRO_BITMAP* title_bitmap = NULL;

// celula do paciente (64x64) e virus (16x16), duas variantes cada, ja no
// tamanho da escala biologica (#211, #241)
ALLEGRO_BITMAP* cell_sprite = NULL;
ALLEGRO_BITMAP* virus_sprite = NULL;
ALLEGRO_BITMAP* cell_sprite_b = NULL;
ALLEGRO_BITMAP* virus_sprite_b = NULL;

// bacterias em cinza neutro, uma por forma e variante: a cor de Gram vem do
// tingimento (#214). O coco e o cacho e a cadeia; o bacilo e o bastao com
// flagelo e o par de bastoes (#241)
ALLEGRO_BITMAP* coccus_grey[SPRITE_VARIANTS] = { NULL };
ALLEGRO_BITMAP* bacillus_grey[SPRITE_VARIANTS] = { NULL };

// silhueta do agente sem leitura e toxina do coco (#241)
ALLEGRO_BITMAP* silhouette_sprite = NULL;
ALLEGRO_BITMAP* toxin_sprite = NULL;

// fungos da Fase 3: levedura em 2 variantes (40x40, a b com broto), base do
// bolor (48x48), segmento da hifa (16x16, aponta para a direita) e esporo (8x8)
ALLEGRO_BITMAP* yeast_sprite[SPRITE_VARIANTS] = { NULL };
ALLEGRO_BITMAP* mold_sprite = NULL;
ALLEGRO_BITMAP* hypha_sprite = NULL;
ALLEGRO_BITMAP* spore_sprite = NULL;

// chefes do 3.0 (Task 12): 2 quadros lado a lado, 96x96 cada (128 no granuloma)
ALLEGRO_BITMAP* boss_sprites[BOSS_COUNT] = { NULL };
// casos 2 a 4 (Task 11): merozoito 16x16, hemacia infectada, tripanossomo,
// ninho de amastigotas, bacilo de Koch e macrofago, todos 32x32 menos o
// merozoito; o desenho escolhe pela especie e pela variante
ALLEGRO_BITMAP* plasmodium_sprite[SPRITE_VARIANTS] = { NULL };
ALLEGRO_BITMAP* infected_cell_sprite = NULL;
ALLEGRO_BITMAP* trypanosoma_sprite[SPRITE_VARIANTS] = { NULL };
ALLEGRO_BITMAP* amastigote_nest_sprite = NULL;
ALLEGRO_BITMAP* mycobacterium_sprite[SPRITE_VARIANTS] = { NULL };
ALLEGRO_BITMAP* macrophage_sprite[SPRITE_VARIANTS] = { NULL };
// inimigos novos (spec 01/12 §3): folhas de 2 quadros, 16x16 o gametócito e
// 32x32 o macrófago infectado
ALLEGRO_BITMAP* gametocyte_sprite = NULL;
ALLEGRO_BITMAP* infected_macrophage_sprite = NULL;

// 3.0: os mapas pintados sairam do carregamento; o ponteiro nulo mantem as
// telas antigas (Resultados e Rota) compilando ate a Task 4 trocar o fundo
ALLEGRO_BITMAP* world_map = NULL;

// fundos de tela de 640x360: so o conjunto da cena atual fica na memoria
// (cada um custa muito mais que a textura bruta)
static const char* const BG_MENU = "assets/backgrounds/fundo_menu.png";
static const char* const BG_CELLS = "assets/backgrounds/hemacias_deriva.png";
static const char* const BG_HOWTO = "assets/backgrounds/fundo_como_jogar.png";
static const char* const BG_OPENING = "assets/backgrounds/hospital_abertura.png";
static const char* const BG_VICTORY = "assets/backgrounds/hospital_vitoria.png";
static const char* const BG_GAME_OVER = "assets/backgrounds/hospital_gameover.png";

// na carga so confere que os seis arquivos existem; faltar um continua fatal
bool screen_backgrounds_exist(void)
{
    return al_filename_exists(BG_MENU) && al_filename_exists(BG_CELLS)
        && al_filename_exists(BG_HOWTO) && al_filename_exists(BG_OPENING)
        && al_filename_exists(BG_VICTORY) && al_filename_exists(BG_GAME_OVER);
}

// libera o fundo que a cena nao quer (fase 0) ou abre o que ela quer (fase 1)
static void sync_one_background(ALLEGRO_BITMAP** slot, const char* path, bool wanted, bool loading)
{
    if (!loading && !wanted && *slot)
    {
        al_destroy_bitmap(*slot);
        *slot = NULL;
    }
    else if (loading && wanted && !*slot)
    {
        *slot = al_load_bitmap(path);
    }
}

// libera primeiro o que sai e so depois abre o que entra (um conjunto por vez)
void sync_screen_backgrounds(GameScene scene)
{
    int pass;

    for (pass = 0; pass < 2; pass++)
    {
        bool loading = (pass == 1);

        sync_one_background(&menu_background, BG_MENU,
            scene == GAME_SCENE_MENU || scene == GAME_SCENE_OPTIONS || scene == GAME_SCENE_CODEX, loading);
        sync_one_background(&menu_cells, BG_CELLS, scene == GAME_SCENE_MENU, loading);
        sync_one_background(&howto_background, BG_HOWTO, scene == GAME_SCENE_HOWTO, loading);
        sync_one_background(&hospital_opening, BG_OPENING,
            scene == GAME_SCENE_BRIEFING || scene == GAME_SCENE_RESULTS || scene == GAME_SCENE_CASES, loading);
        sync_one_background(&hospital_victory, BG_VICTORY, scene == GAME_SCENE_VICTORY, loading);
        sync_one_background(&hospital_game_over, BG_GAME_OVER,
            scene == GAME_SCENE_GAME_OVER || scene == GAME_SCENE_CONTINUE, loading);
    }
}

// audio: opcional, o jogo abre mudo quando nao ha placa de som (#31)
bool audio_ready = false;
ALLEGRO_SAMPLE* sfx_scan = NULL;
ALLEGRO_SAMPLE* sfx_shot = NULL;
ALLEGRO_SAMPLE* sfx_hit = NULL;
ALLEGRO_SAMPLE* sfx_neutralized = NULL;
ALLEGRO_SAMPLE* sfx_penalty = NULL;
ALLEGRO_SAMPLE* sfx_defense = NULL;
ALLEGRO_SAMPLE* sfx_door = NULL;
ALLEGRO_SAMPLE* sfx_transition = NULL;
ALLEGRO_SAMPLE* sfx_item = NULL;
ALLEGRO_SAMPLE* sfx_warning = NULL;
ALLEGRO_SAMPLE* sfx_boss_down = NULL;
ALLEGRO_SAMPLE* sfx_combo = NULL;
ALLEGRO_SAMPLE* sfx_stamp = NULL;
ALLEGRO_SAMPLE* sfx_bark = NULL;
// ciclo cardiaco do Leo (02/12): bulha 1, bulha 2 e o sopro da regurgitacao
ALLEGRO_SAMPLE* sfx_heart1 = NULL;
ALLEGRO_SAMPLE* sfx_heart2 = NULL;
ALLEGRO_SAMPLE* sfx_murmur = NULL;

// musica em loop, parada na pausa (#32). so a faixa atual fica na memoria:
// 0 menu, 1 leo, 2 malaria, 3 chagas, 4 tb, 5 chefe (Phase.music)
#define MUSIC_TRACKS 6
const char* const music_files[MUSIC_TRACKS] =
{
    "assets/audio/music/menu.wav", "assets/audio/music/leo.wav",
    "assets/audio/music/malaria.wav", "assets/audio/music/chagas.wav",
    "assets/audio/music/tb.wav", "assets/audio/music/chefe.wav"
};
ALLEGRO_SAMPLE* music = NULL;
ALLEGRO_SAMPLE_INSTANCE* music_inst = NULL;
bool music_playing = false;
int music_track = -1;
float music_gain_now = -1.0f;

// id do ultimo evento de audio que ja tocou: um som por evento (#31)
unsigned int sfx_seen = 0;

// velocidade da letra das caixas de dialogo: 0 lenta, 1 normal, 2 rapida
static float text_speed_factor(void)
{
    if (options.text_speed <= 0)
    {
        return 0.6f;
    }

    if (options.text_speed >= 2)
    {
        return 1.6f;
    }

    return 1.0f;
}

// janela, canvas logico e a escala inteira aplicada na saida
ALLEGRO_DISPLAY* display = NULL;
ALLEGRO_BITMAP* canvas = NULL;
float screen_scale = 1.0f;
float screen_off_x = 0.0f;
float screen_off_y = 0.0f;

// cursor em pixel da janela: quem desenha converte com to_logical_x
float mouse_x = 0.0f;
float mouse_y = 0.0f;

// botao focado na tela atual e a ultima cena desenhada
int ui_focus = 0;

// como jogar: pagina atual (0 a 3), zerada a cada entrada na cena
int howto_page = 0;

// Top 10 na interface (#81, #197): entrada de nome na Vitoria, painel do
// ranking no menu e destaque do registro novo; nenhuma cena nova
bool name_entry_active = false;
char name_entry[RANKING_NAME_BYTES] = "";
int name_entry_chars = 0;
int ranking_highlight = -1;
bool ranking_save_failed = false;
bool ranking_panel_open = false;

// leitura de QA: F1 liga e desliga; FPS e tempo de quadro em todo build,
// o estado interno dos agentes so no Debug
bool show_debug = false;

// medicao do F1: soma de 1 s do tempo de atualizacao e de desenho (sem o flip)
double perf_window_start = 0.0;
double perf_update_time = 0.0;
double perf_draw_time = 0.0;
int perf_frames = 0;
int perf_fps = 0;
float perf_frame_ms = 0.0f;
GameScene ui_last_scene = GAME_SCENE_MENU;

// fase vista pelo desenho: trocar de orgao zera a fala corrente (F2c)
static int barks_phase = 0;

// rele a posicao do cursor na janela: resize e fullscreen mudam o referencial
void refresh_mouse()
{
    ALLEGRO_MOUSE_STATE state;

    if (!display)
    {
        return;
    }

    al_get_mouse_state(&state);
    mouse_x = (float)state.x;
    mouse_y = (float)state.y;
}

// maior escala inteira que cabe na janela; abaixo de 1 encolhe para caber
void update_screen_fit()
{
    int w = al_get_display_width(display);
    int h = al_get_display_height(display);
    float fit_w;
    float fit_h;
    float fit;

    if (w < 1 || h < 1)
    {
        return;
    }

    fit_w = (float)w / (float)SCREEN_W;
    fit_h = (float)h / (float)SCREEN_H;
    fit = fit_w < fit_h ? fit_w : fit_h;

    // a escala acompanha a janela: maximizar ou redimensionar preenche a tela
    // inteira, e so sobra barra quando a proporcao da janela nao e 16:9
    screen_scale = fit;
    screen_off_x = floorf(((float)w - (float)SCREEN_W * fit) / 2.0f);
    screen_off_y = floorf(((float)h - (float)SCREEN_H * fit) / 2.0f);
}

// abre a janela no maior multiplo de 640x360 que cabe no monitor
bool create_window()
{
    ALLEGRO_MONITOR_INFO monitor;
    int scale = 2;

    if (al_get_monitor_info(0, &monitor))
    {
        int monitor_w = monitor.x2 - monitor.x1;
        int monitor_h = monitor.y2 - monitor.y1;
        int fit_w = (monitor_w - 80) / MIN_WINDOW_W;
        int fit_h = (monitor_h - 120) / MIN_WINDOW_H;

        scale = fit_w < fit_h ? fit_w : fit_h;

        if (scale < 1)
        {
            scale = 1;
        }

        if (scale > 6)
        {
            scale = 6;
        }
    }

    al_set_new_display_flags(ALLEGRO_WINDOWED | ALLEGRO_RESIZABLE | ALLEGRO_MAXIMIZED);
    display = al_create_display(MIN_WINDOW_W * scale, MIN_WINDOW_H * scale);

    if (!display)
    {
        printf("couldn't initialize display\n");
        return false;
    }

    // o canvas e redesenhado inteiro a cada quadro: sem a copia de seguranca
    // que o Direct3D guarda dos alvos de desenho, o pico de memoria cai (27/11)
    al_set_new_bitmap_flags(al_get_new_bitmap_flags() | ALLEGRO_NO_PRESERVE_TEXTURE);
    canvas = al_create_bitmap(SCREEN_W, SCREEN_H);
    al_set_new_bitmap_flags(al_get_new_bitmap_flags() & ~ALLEGRO_NO_PRESERVE_TEXTURE);

    if (!canvas)
    {
        printf("couldn't initialize canvas\n");
        return false;
    }

    // a janela nasce maximizada, mas o allegro continua com o tamanho pedido na
    // criacao: sem este ack a escala sai menor que a janela e o clique do mouse
    // e convertido com um tamanho que nao e o da tela
    al_acknowledge_resize(display);
    update_screen_fit();

    // 640x360 e o minimo: o canvas de 1280x720 reduz para caber em notebooks
    // de 1366x768 com a barra de titulo (27/11)
    al_set_window_constraints(display, MIN_WINDOW_W, MIN_WINDOW_H, 0, 0);
    al_apply_window_constraints(display, true);

    return true;
}

// F11 alterna fullscreen sem mudar a resolucao do monitor
void toggle_fullscreen()
{
    int flags = al_get_display_flags(display);
    bool was_full = (flags & ALLEGRO_FULLSCREEN_WINDOW) != 0;

    if (was_full)
    {
        al_set_display_flag(display, ALLEGRO_FULLSCREEN_WINDOW, false);
        // a janela volta para o tamanho pedido na criacao (1920x1080); maximizar
        // de novo devolve a janela ao tamanho do monitor da pessoa
        al_set_display_flag(display, ALLEGRO_MAXIMIZED, true);
    }
    else
    {
        al_set_display_flag(display, ALLEGRO_FULLSCREEN_WINDOW, true);
    }

    // a opcao salva acompanha o F11 e a tela de OPCOES
    options.fullscreen = !was_full;

    // a troca de modo muda o tamanho real da tela, e o allegro so conta isso
    // depois do ack: sem ele a escala e o clique ficam no tamanho anterior
    al_acknowledge_resize(display);
    update_screen_fit();
    refresh_mouse();

    // a troca de modo pode devolver o cursor do sistema: reaplica o estado da fase (#198)
    if (game_get_scene() == GAME_SCENE_GAME)
    {
        al_hide_mouse_cursor(display);
    }
}

// a opcao de tela cheia pode mudar em OPCOES: aplica no proximo quadro
static void sync_fullscreen(void)
{
    bool full;

    if (!display)
    {
        return;
    }

    full = (al_get_display_flags(display) & ALLEGRO_FULLSCREEN_WINDOW) != 0;

    if (full != options.fullscreen)
    {
        toggle_fullscreen();
    }
}

// texto virado bitmap: o titulo amplia o mesmo glifo sem borrar
ALLEGRO_BITMAP* make_text_bitmap(const char* text, ALLEGRO_COLOR color)
{
    int w = al_get_text_width(debug_font, text);
    int h = al_get_font_line_height(debug_font);
    ALLEGRO_BITMAP* bmp;

    if (w <= 0 || h <= 0)
    {
        return NULL;
    }

    bmp = al_create_bitmap(w, h);

    if (!bmp)
    {
        return NULL;
    }

    al_set_target_bitmap(bmp);
    al_clear_to_color(al_map_rgba(0, 0, 0, 0));
    al_draw_text(debug_font, color, 0.0f, 0.0f, 0, text);
    al_set_target_backbuffer(display);

    return bmp;
}

// carrega tudo que o jogo precisa antes do loop por frame
bool load_resources()
{
    int i;

    // fonte de bitmap propria, com acentos (F2a); a embutida fica para o F1 e o titulo
    {
        static const int font_ranges[] = { 32, 126, 160, 255 };
        ALLEGRO_BITMAP* font_sheet = al_load_bitmap("assets/fonts/nanobo_fonte.png");

        debug_font = al_create_builtin_font();
        font = font_sheet != NULL ? al_grab_font_from_bitmap(font_sheet, 2, font_ranges) : NULL;

        if (font_sheet)
        {
            al_destroy_bitmap(font_sheet);
        }

        if (!font || !debug_font)
        {
            printf("couldn't initialize font\n");
            return false;
        }
    }

    nanobo = al_load_bitmap("assets/sprites/nanobo_spritesheet.png");
    if (!nanobo)
    {
        printf("couldn't load nanobo spritesheet\n");
        return false;
    }

    // agentes finais da #241: cada um no tamanho da sua especie
    cell_sprite = al_load_bitmap("assets/sprites/celula_paciente_a.png");
    cell_sprite_b = al_load_bitmap("assets/sprites/celula_paciente_b.png");
    if (!cell_sprite || !cell_sprite_b)
    {
        printf("couldn't load cell\n");
        return false;
    }

    virus_sprite = al_load_bitmap("assets/sprites/virus_a.png");
    virus_sprite_b = al_load_bitmap("assets/sprites/virus_b.png");
    if (!virus_sprite || !virus_sprite_b)
    {
        printf("couldn't load virus\n");
        return false;
    }

    coccus_grey[0] = al_load_bitmap("assets/sprites/coco_a.png");
    coccus_grey[1] = al_load_bitmap("assets/sprites/coco_b.png");
    bacillus_grey[0] = al_load_bitmap("assets/sprites/bacilo_a.png");
    bacillus_grey[1] = al_load_bitmap("assets/sprites/bacilo_b.png");
    if (!coccus_grey[0] || !coccus_grey[1] || !bacillus_grey[0] || !bacillus_grey[1])
    {
        printf("couldn't load bacteria\n");
        return false;
    }

    silhouette_sprite = al_load_bitmap("assets/sprites/silhueta.png");
    toxin_sprite = al_load_bitmap("assets/sprites/toxina.png");
    if (!silhouette_sprite || !toxin_sprite)
    {
        printf("couldn't load silhouette or toxin\n");
        return false;
    }

    yeast_sprite[0] = al_load_bitmap("assets/sprites/levedura_a.png");
    yeast_sprite[1] = al_load_bitmap("assets/sprites/levedura_b.png");
    mold_sprite = al_load_bitmap("assets/sprites/bolor.png");
    hypha_sprite = al_load_bitmap("assets/sprites/hifa.png");
    spore_sprite = al_load_bitmap("assets/sprites/esporo.png");
    if (!yeast_sprite[0] || !yeast_sprite[1] || !mold_sprite || !hypha_sprite || !spore_sprite)
    {
        printf("couldn't load fungi\n");
        return false;
    }

    plasmodium_sprite[0] = al_load_bitmap("assets/sprites/plasmodio_a.png");
    plasmodium_sprite[1] = al_load_bitmap("assets/sprites/plasmodio_b.png");
    infected_cell_sprite = al_load_bitmap("assets/sprites/hemacia_infectada.png");
    trypanosoma_sprite[0] = al_load_bitmap("assets/sprites/tripanossomo_a.png");
    trypanosoma_sprite[1] = al_load_bitmap("assets/sprites/tripanossomo_b.png");
    amastigote_nest_sprite = al_load_bitmap("assets/sprites/ninho_amastigota.png");
    mycobacterium_sprite[0] = al_load_bitmap("assets/sprites/micobacteria_a.png");
    mycobacterium_sprite[1] = al_load_bitmap("assets/sprites/micobacteria_b.png");
    macrophage_sprite[0] = al_load_bitmap("assets/sprites/macrofago_a.png");
    macrophage_sprite[1] = al_load_bitmap("assets/sprites/macrofago_b.png");
    gametocyte_sprite = al_load_bitmap("assets/sprites/plasmodio_gameta.png");
    infected_macrophage_sprite = al_load_bitmap("assets/sprites/macrofago_infectado.png");
    if (!plasmodium_sprite[0] || !plasmodium_sprite[1] || !infected_cell_sprite
        || !trypanosoma_sprite[0] || !trypanosoma_sprite[1] || !amastigote_nest_sprite
        || !mycobacterium_sprite[0] || !mycobacterium_sprite[1]
        || !macrophage_sprite[0] || !macrophage_sprite[1]
        || !gametocyte_sprite || !infected_macrophage_sprite)
    {
        printf("couldn't load the case 2-4 sprites\n");
        return false;
    }

    scanner_icon = al_load_bitmap("assets/sprites/icone_scanner.png");
    if (!scanner_icon)
    {
        printf("couldn't load scanner icon\n");
        return false;
    }

    rupture_icon = al_load_bitmap("assets/sprites/icone_ruptura.png");
    if (!rupture_icon)
    {
        printf("couldn't load ruptura icon\n");
        return false;
    }

    dissolution_icon = al_load_bitmap("assets/sprites/icone_dissolucao.png");
    if (!dissolution_icon)
    {
        printf("couldn't load dissolucao icon\n");
        return false;
    }

    antibody_icon = al_load_bitmap("assets/sprites/icone_neutralizacao.png");
    lyse_icon = al_load_bitmap("assets/sprites/icone_lise.png");
    perforate_icon = al_load_bitmap("assets/sprites/icone_perfuracao.png");
    if (!antibody_icon || !lyse_icon || !perforate_icon)
    {
        printf("couldn't load tool icons\n");
        return false;
    }

    // icones das armas e do pulso do 3.0 (Task 12)
    scalpel_icon = al_load_bitmap("assets/sprites/icone_bisturi.png");
    narrow_icon = al_load_bitmap("assets/sprites/icone_espectro.png");
    schizonticide_icon = al_load_bitmap("assets/sprites/icone_esquizonticida.png");
    radical_icon = al_load_bitmap("assets/sprites/icone_cura_radical.png");
    trypanocide_icon = al_load_bitmap("assets/sprites/icone_tripanocida.png");
    combined_icon = al_load_bitmap("assets/sprites/icone_combinado.png");
    pulse_icon = al_load_bitmap("assets/sprites/icone_pulso.png");
    if (!scalpel_icon || !narrow_icon || !schizonticide_icon || !radical_icon || !trypanocide_icon || !combined_icon || !pulse_icon)
    {
        printf("couldn't load 3.0 tool icons\n");
        return false;
    }

    // coletaveis no chao e itens do F (03/12)
    repair_icon = al_load_bitmap("assets/sprites/icone_reparo.png");
    serum_icon = al_load_bitmap("assets/sprites/icone_soro.png");
    probe_icon = al_load_bitmap("assets/sprites/icone_sonda.png");
    barrier_icon = al_load_bitmap("assets/sprites/icone_barreira.png");
    if (!repair_icon || !serum_icon || !probe_icon || !barrier_icon)
    {
        printf("couldn't load item icons\n");
        return false;
    }

    shots_sheet = al_load_bitmap("assets/sprites/tiros.png");
    impacts_sheet = al_load_bitmap("assets/sprites/impactos.png");
    if (!shots_sheet || !impacts_sheet)
    {
        printf("couldn't load shots or impacts\n");
        return false;
    }

    // uma linha por Laser do 3.0: sem as 12 linhas, as armas dos casos 2 a 4
    // desenham fora do bitmap e o tiro some (QA de 01/12)
    if (al_get_bitmap_height(shots_sheet) < SHOT_FRAME * (LASER_COMBINED + 1)
        || al_get_bitmap_height(impacts_sheet) < IMPACT_FRAME * 3)
    {
        printf("couldn't load shots or impacts: sheet has too few rows\n");
        return false;
    }

    // os tres quadros de 16x16 dos dispositivos de sala (02/12)
    dispositivos_sprite = al_load_bitmap("assets/sprites/dispositivos.png");
    if (!dispositivos_sprite || al_get_bitmap_width(dispositivos_sprite) < DEVICE_FRAME * 3
        || al_get_bitmap_height(dispositivos_sprite) < DEVICE_FRAME)
    {
        printf("couldn't load room devices\n");
        return false;
    }

    nanobo_icon = al_load_bitmap("assets/sprites/icone_nanobo.png");
    map_icons = al_load_bitmap("assets/sprites/icones_mapa.png");
    heart_pulse = al_load_bitmap("assets/sprites/coracao_pulso.png");
    battery_bar = al_load_bitmap("assets/sprites/barra_bateria.png");
    ecg_bar = al_load_bitmap("assets/sprites/barra_ecg.png");
    bar_segment = al_load_bitmap("assets/sprites/segmento.png");
    aim_sprite = al_load_bitmap("assets/sprites/mira.png");
    body_chart = al_load_bitmap("assets/sprites/corpo.png");
    if (!nanobo_icon || !map_icons || !heart_pulse || !battery_bar || !ecg_bar || !bar_segment || !aim_sprite || !body_chart
        || !screen_backgrounds_exist())
    {
        printf("couldn't load interface art\n");
        return false;
    }

    // retratos das conversas (F2c)
    portrait_medica = al_load_bitmap("assets/sprites/retratos/medica.png");
    portrait_nanobo = al_load_bitmap("assets/sprites/retratos/nanobo.png");
    portrait_leo = al_load_bitmap("assets/sprites/retratos/leo.png");
    portrait_paciente2 = al_load_bitmap("assets/sprites/retratos/paciente2.png");
    portrait_paciente3 = al_load_bitmap("assets/sprites/retratos/paciente3.png");
    portrait_paciente4 = al_load_bitmap("assets/sprites/retratos/paciente4.png");
    if (!portrait_medica || !portrait_nanobo || !portrait_leo
        || !portrait_paciente2 || !portrait_paciente3 || !portrait_paciente4)
    {
        printf("couldn't load portraits\n");
        return false;
    }

    // os retratos dos casos sao arte de 64x64: arquivo de outro tamanho deixava
    // a moldura da ficha com margem vazia (QA de 01/12)
    {
        ALLEGRO_BITMAP* portraits[4] = {
            portrait_leo, portrait_paciente2, portrait_paciente3, portrait_paciente4
        };
        int p;

        for (p = 0; p < 4; p++)
        {
            if (al_get_bitmap_width(portraits[p]) != PORTRAIT_PX
                || al_get_bitmap_height(portraits[p]) != PORTRAIT_PX)
            {
                printf("couldn't load portraits: wrong size\n");
                return false;
            }
        }
    }

    // chefes do 3.0: a arte da Task 12, dois quadros por chefe
    {
        static const char* const boss_files[BOSS_COUNT] = {
            "assets/sprites/chefes/vegetacao.png",
            "assets/sprites/chefes/sincicio.png",
            "assets/sprites/chefes/aspergillus.png",
            "assets/sprites/chefes/pseudomembrana.png",
            "assets/sprites/chefes/esquizonte.png",
            "assets/sprites/chefes/ninho_amastigota.png",
            "assets/sprites/chefes/granuloma.png",
            "assets/sprites/chefes/merossomo.png",
            "assets/sprites/chefes/chagoma.png",
            "assets/sprites/chefes/linfonodo.png"
        };

        for (i = 0; i < BOSS_COUNT; i++)
        {
            boss_sprites[i] = al_load_bitmap(boss_files[i]);

            if (!boss_sprites[i])
            {
                printf("couldn't load boss\n");
                return false;
            }
        }
    }

    title_bitmap = make_text_bitmap("NANOBÔ", al_map_rgb(255, 255, 255));
    if (!title_bitmap)
    {
        printf("couldn't build title\n");
        return false;
    }

    // os atlas de tiles dos tres orgaos da rota precisam existir desde ja: asset
    // ausente fecha o jogo na carga, como os outros; o do orgao atual abre agora
    for (i = 0; i < 3; i++)
    {
        if (!al_filename_exists(phases[i].tileset))
        {
            printf("couldn't find tile atlas %s\n", phases[i].tileset);
            return false;
        }
    }

    tiles_load(0);

    // sons curtos: sem audio instalado os ponteiros ficam nulos (#31)
    if (audio_ready)
    {
        sfx_scan = al_load_sample("assets/audio/sfx/scanner.wav");
        sfx_shot = al_load_sample("assets/audio/sfx/disparo.wav");
        sfx_hit = al_load_sample("assets/audio/sfx/impacto.wav");
        sfx_neutralized = al_load_sample("assets/audio/sfx/neutralizacao.wav");
        sfx_penalty = al_load_sample("assets/audio/sfx/penalidade.wav");
        sfx_defense = al_load_sample("assets/audio/sfx/defesa.wav");
        sfx_door = al_load_sample("assets/audio/sfx/porta.wav");
        sfx_transition = al_load_sample("assets/audio/sfx/transicao.wav");
        sfx_item = al_load_sample("assets/audio/sfx/item.wav");
        sfx_warning = al_load_sample("assets/audio/sfx/aviso.wav");
        sfx_boss_down = al_load_sample("assets/audio/sfx/chefe_morte.wav");
        sfx_combo = al_load_sample("assets/audio/sfx/combo.wav");
        sfx_stamp = al_load_sample("assets/audio/sfx/carimbo.wav");
        sfx_bark = al_load_sample("assets/audio/sfx/bip.wav");
        sfx_heart1 = al_load_sample("assets/audio/sfx/bulha1.wav");
        sfx_heart2 = al_load_sample("assets/audio/sfx/bulha2.wav");
        sfx_murmur = al_load_sample("assets/audio/sfx/sopro.wav");

        // as seis trilhas precisam existir; so a do menu abre agora
        for (i = 0; i < MUSIC_TRACKS; i++)
        {
            if (!al_filename_exists(music_files[i]))
            {
                printf("couldn't find %s\n", music_files[i]);
                return false;
            }
        }

        music = al_load_sample(music_files[0]);
        music_track = 0;

        if (!sfx_scan || !sfx_shot || !sfx_hit || !sfx_neutralized
            || !sfx_penalty || !sfx_defense || !sfx_door || !sfx_transition || !sfx_item || !sfx_warning || !sfx_boss_down || !sfx_combo || !sfx_stamp || !sfx_bark
            || !sfx_heart1 || !sfx_heart2 || !sfx_murmur || !music)
        {
            printf("couldn't load sound effects\n");
            return false;
        }
    }

    return true;
}

// libera o que foi carregado, na ordem inversa
void free_resources()
{
    tiles_free();

    for (int v = 0; v < BOSS_COUNT; v++)
    {
        if (boss_sprites[v])
        {
            al_destroy_bitmap(boss_sprites[v]);
            boss_sprites[v] = NULL;
        }
    }

    if (silhouette_sprite)
    {
        al_destroy_bitmap(silhouette_sprite);
        silhouette_sprite = NULL;
    }

    if (toxin_sprite)
    {
        al_destroy_bitmap(toxin_sprite);
        toxin_sprite = NULL;
    }

    for (int v = 0; v < SPRITE_VARIANTS; v++)
    {
        if (yeast_sprite[v])
        {
            al_destroy_bitmap(yeast_sprite[v]);
            yeast_sprite[v] = NULL;
        }
    }

    if (mold_sprite)
    {
        al_destroy_bitmap(mold_sprite);
        mold_sprite = NULL;
    }

    if (hypha_sprite)
    {
        al_destroy_bitmap(hypha_sprite);
        hypha_sprite = NULL;
    }

    if (spore_sprite)
    {
        al_destroy_bitmap(spore_sprite);
        spore_sprite = NULL;
    }

    // casos 2 a 4 (Task 11)
    for (int v = 0; v < SPRITE_VARIANTS; v++)
    {
        if (plasmodium_sprite[v])
        {
            al_destroy_bitmap(plasmodium_sprite[v]);
            plasmodium_sprite[v] = NULL;
        }

        if (trypanosoma_sprite[v])
        {
            al_destroy_bitmap(trypanosoma_sprite[v]);
            trypanosoma_sprite[v] = NULL;
        }

        if (mycobacterium_sprite[v])
        {
            al_destroy_bitmap(mycobacterium_sprite[v]);
            mycobacterium_sprite[v] = NULL;
        }

        if (macrophage_sprite[v])
        {
            al_destroy_bitmap(macrophage_sprite[v]);
            macrophage_sprite[v] = NULL;
        }
    }

    if (infected_cell_sprite)
    {
        al_destroy_bitmap(infected_cell_sprite);
        infected_cell_sprite = NULL;
    }

    if (amastigote_nest_sprite)
    {
        al_destroy_bitmap(amastigote_nest_sprite);
        amastigote_nest_sprite = NULL;
    }

    if (gametocyte_sprite)
    {
        al_destroy_bitmap(gametocyte_sprite);
        gametocyte_sprite = NULL;
    }

    if (infected_macrophage_sprite)
    {
        al_destroy_bitmap(infected_macrophage_sprite);
        infected_macrophage_sprite = NULL;
    }

    if (cell_sprite)
    {
        al_destroy_bitmap(cell_sprite);
        cell_sprite = NULL;
    }

    if (virus_sprite)
    {
        al_destroy_bitmap(virus_sprite);
        virus_sprite = NULL;
    }

    if (cell_sprite_b)
    {
        al_destroy_bitmap(cell_sprite_b);
        cell_sprite_b = NULL;
    }

    if (virus_sprite_b)
    {
        al_destroy_bitmap(virus_sprite_b);
        virus_sprite_b = NULL;
    }

    for (int v = 0; v < SPRITE_VARIANTS; v++)
    {
        if (coccus_grey[v])
        {
            al_destroy_bitmap(coccus_grey[v]);
            coccus_grey[v] = NULL;
        }

        if (bacillus_grey[v])
        {
            al_destroy_bitmap(bacillus_grey[v]);
            bacillus_grey[v] = NULL;
        }
    }

    if (antibody_icon)
    {
        al_destroy_bitmap(antibody_icon);
        antibody_icon = NULL;
    }

    if (lyse_icon)
    {
        al_destroy_bitmap(lyse_icon);
        lyse_icon = NULL;
    }

    if (perforate_icon)
    {
        al_destroy_bitmap(perforate_icon);
        perforate_icon = NULL;
    }

    if (scalpel_icon)
    {
        al_destroy_bitmap(scalpel_icon);
        scalpel_icon = NULL;
    }

    if (narrow_icon)
    {
        al_destroy_bitmap(narrow_icon);
        narrow_icon = NULL;
    }

    if (schizonticide_icon)
    {
        al_destroy_bitmap(schizonticide_icon);
        schizonticide_icon = NULL;
    }

    if (radical_icon)
    {
        al_destroy_bitmap(radical_icon);
        radical_icon = NULL;
    }

    if (trypanocide_icon)
    {
        al_destroy_bitmap(trypanocide_icon);
        trypanocide_icon = NULL;
    }

    if (combined_icon)
    {
        al_destroy_bitmap(combined_icon);
        combined_icon = NULL;
    }

    if (pulse_icon)
    {
        al_destroy_bitmap(pulse_icon);
        pulse_icon = NULL;
    }

    if (repair_icon)
    {
        al_destroy_bitmap(repair_icon);
        repair_icon = NULL;
    }

    if (serum_icon)
    {
        al_destroy_bitmap(serum_icon);
        serum_icon = NULL;
    }

    if (probe_icon)
    {
        al_destroy_bitmap(probe_icon);
        probe_icon = NULL;
    }

    if (barrier_icon)
    {
        al_destroy_bitmap(barrier_icon);
        barrier_icon = NULL;
    }

    if (dispositivos_sprite)
    {
        al_destroy_bitmap(dispositivos_sprite);
        dispositivos_sprite = NULL;
    }

    if (shots_sheet)
    {
        al_destroy_bitmap(shots_sheet);
        shots_sheet = NULL;
    }

    if (hospital_game_over)
    {
        al_destroy_bitmap(hospital_game_over);
        hospital_game_over = NULL;
    }

    if (hospital_victory)
    {
        al_destroy_bitmap(hospital_victory);
        hospital_victory = NULL;
    }

    if (hospital_opening)
    {
        al_destroy_bitmap(hospital_opening);
        hospital_opening = NULL;
    }

    if (howto_background)
    {
        al_destroy_bitmap(howto_background);
        howto_background = NULL;
    }

    if (menu_cells)
    {
        al_destroy_bitmap(menu_cells);
        menu_cells = NULL;
    }

    if (menu_background)
    {
        al_destroy_bitmap(menu_background);
        menu_background = NULL;
    }

    if (body_chart)
    {
        al_destroy_bitmap(body_chart);
        body_chart = NULL;
    }

    if (portrait_medica)
    {
        al_destroy_bitmap(portrait_medica);
        portrait_medica = NULL;
    }

    if (portrait_nanobo)
    {
        al_destroy_bitmap(portrait_nanobo);
        portrait_nanobo = NULL;
    }

    if (portrait_leo)
    {
        al_destroy_bitmap(portrait_leo);
        portrait_leo = NULL;
    }

    if (portrait_paciente2)
    {
        al_destroy_bitmap(portrait_paciente2);
        portrait_paciente2 = NULL;
    }

    if (portrait_paciente3)
    {
        al_destroy_bitmap(portrait_paciente3);
        portrait_paciente3 = NULL;
    }

    if (portrait_paciente4)
    {
        al_destroy_bitmap(portrait_paciente4);
        portrait_paciente4 = NULL;
    }

    if (aim_sprite)
    {
        al_destroy_bitmap(aim_sprite);
        aim_sprite = NULL;
    }

    if (bar_segment)
    {
        al_destroy_bitmap(bar_segment);
        bar_segment = NULL;
    }

    if (ecg_bar)
    {
        al_destroy_bitmap(ecg_bar);
        ecg_bar = NULL;
    }

    if (battery_bar)
    {
        al_destroy_bitmap(battery_bar);
        battery_bar = NULL;
    }

    if (heart_pulse)
    {
        al_destroy_bitmap(heart_pulse);
        heart_pulse = NULL;
    }

    organ_map_free();

    if (map_icons)
    {
        al_destroy_bitmap(map_icons);
        map_icons = NULL;
    }

    if (nanobo_icon)
    {
        al_destroy_bitmap(nanobo_icon);
        nanobo_icon = NULL;
    }

    if (impacts_sheet)
    {
        al_destroy_bitmap(impacts_sheet);
        impacts_sheet = NULL;
    }

    if (dissolution_icon)
    {
        al_destroy_bitmap(dissolution_icon);
        dissolution_icon = NULL;
    }

    if (rupture_icon)
    {
        al_destroy_bitmap(rupture_icon);
        rupture_icon = NULL;
    }

    if (scanner_icon)
    {
        al_destroy_bitmap(scanner_icon);
        scanner_icon = NULL;
    }

    if (title_bitmap)
    {
        al_destroy_bitmap(title_bitmap);
        title_bitmap = NULL;
    }

    if (nanobo)
    {
        al_destroy_bitmap(nanobo);
        nanobo = NULL;
    }

    if (sfx_door)
    {
        al_destroy_sample(sfx_door);
        sfx_door = NULL;
    }

    if (sfx_transition)
    {
        al_destroy_sample(sfx_transition);
        sfx_transition = NULL;
    }

    if (sfx_item)
    {
        al_destroy_sample(sfx_item);
        sfx_item = NULL;
    }

    if (sfx_warning)
    {
        al_destroy_sample(sfx_warning);
        sfx_warning = NULL;
    }

    if (sfx_boss_down)
    {
        al_destroy_sample(sfx_boss_down);
        sfx_boss_down = NULL;
    }

    if (sfx_combo)
    {
        al_destroy_sample(sfx_combo);
        sfx_combo = NULL;
    }

    if (sfx_stamp)
    {
        al_destroy_sample(sfx_stamp);
        sfx_stamp = NULL;
    }

    if (sfx_bark)
    {
        al_destroy_sample(sfx_bark);
        sfx_bark = NULL;
    }

    // as tres do ciclo cardiaco (02/12)
    if (sfx_heart1)
    {
        al_destroy_sample(sfx_heart1);
        sfx_heart1 = NULL;
    }

    if (sfx_heart2)
    {
        al_destroy_sample(sfx_heart2);
        sfx_heart2 = NULL;
    }

    if (sfx_murmur)
    {
        al_destroy_sample(sfx_murmur);
        sfx_murmur = NULL;
    }

    if (sfx_defense)
    {
        al_destroy_sample(sfx_defense);
        sfx_defense = NULL;
    }

    if (sfx_penalty)
    {
        al_destroy_sample(sfx_penalty);
        sfx_penalty = NULL;
    }

    if (sfx_neutralized)
    {
        al_destroy_sample(sfx_neutralized);
        sfx_neutralized = NULL;
    }

    if (sfx_hit)
    {
        al_destroy_sample(sfx_hit);
        sfx_hit = NULL;
    }

    if (sfx_shot)
    {
        al_destroy_sample(sfx_shot);
        sfx_shot = NULL;
    }

    if (sfx_scan)
    {
        al_destroy_sample(sfx_scan);
        sfx_scan = NULL;
    }

    if (music_inst)
    {
        al_stop_sample_instance(music_inst);
        al_detach_sample_instance(music_inst);
        al_destroy_sample_instance(music_inst);
        music_inst = NULL;
        music_gain_now = -1.0f;
    }

    if (music)
    {
        al_destroy_sample(music);
        music = NULL;
    }

    if (audio_ready)
    {
        al_uninstall_audio();
        audio_ready = false;
    }

    if (font)
    {
        al_destroy_font(font);
        font = NULL;
    }

    if (debug_font)
    {
        al_destroy_font(debug_font);
        debug_font = NULL;
    }
}

// grava o fichario (agentes e conversas) ao sair da fase e ao fechar; sem nada
// anotado nao cria o arquivo (D8f, v2)
static void save_diary(void)
{
    if (!codex_empty())
    {
        diary_save();
    }
}

// confirma o nome digitado: insere no Top 10 e grava (#79, #80, #81)
void confirm_name_entry()
{
    if (!name_entry_active)
    {
        return;
    }

    name_entry_active = false;
    ranking_highlight = ranking_insert(score, name_entry);
    ranking_save_failed = !ranking_save();
}

// caractere digitado na entrada de nome: ate 10 caracteres do Latin-1, que a
// fonte desenha, maiuscula acentuada inclusive (#81)
void handle_key_char(int keycode, int unichar)
{
    char bytes[8];
    int len;

    if (game_get_scene() != GAME_SCENE_VICTORY || !name_entry_active)
    {
        return;
    }

    if (keycode == ALLEGRO_KEY_BACKSPACE)
    {
        size_t n = strlen(name_entry);

        if (n == 0)
        {
            return;
        }

        // volta ate o inicio do ultimo caractere UTF-8
        n--;
        while (n > 0 && ((unsigned char)name_entry[n] & 0xC0) == 0x80)
        {
            n--;
        }

        name_entry[n] = '\0';
        name_entry_chars = name_entry_chars - 1;
        return;
    }

    if (unichar < 32 || unichar == 127 || unichar > 0xFF || (unichar >= 0x80 && unichar < 0xA0))
    {
        return;
    }

    if (name_entry_chars >= RANKING_NAME_CHARS)
    {
        return;
    }

    len = (int)al_utf8_encode(bytes, unichar);

    if (strlen(name_entry) + (size_t)len >= sizeof(name_entry))
    {
        return;
    }

    bytes[len] = '\0';
    strcat_s(name_entry, sizeof(name_entry), bytes);
    name_entry_chars = name_entry_chars + 1;
}

// cada estado desenha so o que e dele, tudo no canvas logico
// fecha a janela de 1 s da medicao do F1: quadros desenhados e tempo medio
// de atualizacao + desenho por quadro, sem a espera do flip
void perf_sample(double now)
{
    double elapsed = now - perf_window_start;

    if (elapsed < 1.0)
    {
        return;
    }

    perf_fps = (int)((double)perf_frames / elapsed + 0.5);
    perf_frame_ms = perf_frames > 0
        ? (float)((perf_update_time + perf_draw_time) * 1000.0 / (double)perf_frames)
        : 0.0f;
    perf_window_start = now;
    perf_update_time = 0.0;
    perf_draw_time = 0.0;
    perf_frames = 0;
}

// F1: fps e tempo de quadro no canto de cima, por cima de qualquer cena
void draw_perf_readout()
{
    char line[48];
    int w;
    ALLEGRO_FONT* game_font = font;

    // a leitura de QA usa a fonte embutida, medida e desenhada pelos mesmos ui_*
    font = debug_font;
    snprintf(line, sizeof(line), "fps %d · quadro %.1f ms", perf_fps, perf_frame_ms);
    w = ui_text_width(line);
    al_draw_filled_rectangle((float)(SCREEN_W - w - 24), 4.0f, (float)(SCREEN_W - 4), 28.0f, UI_INK);
    ui_text(UI_DIM, (float)(SCREEN_W - 14), 8.0f, ALLEGRO_ALIGN_RIGHT, line);
    font = game_font;
}

// ---------------------------------------------------------------
// roda de armas (02/12): segurar o Tab abre a roda do orgao atual; um toque
// em Tab volta a arma anterior. A opcao "alternar" troca o segurar pelo toque,
// e a roda fica aberta ate confirmar.
// ---------------------------------------------------------------

// segurar o Tab por este tempo abre a roda; menos que isso e um toque
#define WHEEL_HOLD_TIME 0.18

static bool wheel_open = false;             // a roda esta escolhendo agora
static bool wheel_down = false;             // Tab apertado (filtra a repeticao)
static double wheel_down_at = 0.0;          // quando o Tab desceu
static int wheel_highlight = 0;             // tecla 1 a 4 destacada; 0 sem nenhuma
static Laser wheel_slots[WHEEL_SLOTS];
static Laser wheel_before = LASER_NONE;     // arma de antes de abrir, para cancelar
static float wheel_dx = 0.0f;               // vetor do mouse desde o centro
static float wheel_dy = 0.0f;
static bool wheel_mouse_hidden = false;
static float wheel_mouse_x = 0.0f;          // mira guardada para devolver ao fechar
static float wheel_mouse_y = 0.0f;

// a roda pode abrir? so na fase, sem card ou conversa, estacao de coloracao,
// inventario ou transicao de sala pela frente (02/12)
static bool wheel_can_open(void)
{
    return game_get_scene() == GAME_SCENE_GAME
        && pending_card() == CARD_NONE
        && !conversation_open_now()
        && !station_active()
        && !level_transition_active();
}

static void wheel_close(void)
{
    wheel_open = false;
    wheel_highlight = 0;
    wheel_dx = 0.0f;
    wheel_dy = 0.0f;
}

// a roda esta na tela de fato: no segurar, so depois do tempo; no alternar, do
// toque em diante. Fora da fase, ou com card, conversa, estacao ou transicao
// entrando, ela se fecha e deixa a caixa mandar no quadro seguinte
static bool wheel_active(void)
{
    if (!wheel_open)
    {
        return false;
    }

    if (!wheel_can_open())
    {
        wheel_close();
        return false;
    }

    if (options.wheel_toggle)
    {
        return true;
    }

    return wheel_down && al_get_time() - wheel_down_at >= WHEEL_HOLD_TIME;
}

// a fatia escolhida vira a arma atual na hora, para o HUD e o mundo seguirem;
// cancelar devolve a de antes
static void wheel_apply(void)
{
    if (wheel_highlight >= 1 && wheel_highlight <= WHEEL_SLOTS
        && wheel_slots[wheel_highlight - 1] != LASER_NONE)
    {
        player.laser = wheel_slots[wheel_highlight - 1];
    }
}

// esconde a mira enquanto a roda esta na tela: o movimento do mouse e dela
static void wheel_hide_mouse(void)
{
    if (wheel_mouse_hidden)
    {
        return;
    }

    wheel_mouse_x = mouse_x;
    wheel_mouse_y = mouse_y;
    wheel_mouse_hidden = true;
    mouse_x = -10000.0f;
    mouse_y = -10000.0f;
}

static void wheel_restore_mouse(void)
{
    if (!wheel_mouse_hidden)
    {
        return;
    }

    mouse_x = wheel_mouse_x;
    mouse_y = wheel_mouse_y;
    wheel_mouse_hidden = false;
}

// tecla 1 a 4 da arma que esta na mao, para a roda abrir apontando para ela
static int wheel_key_of(Laser laser)
{
    int i;

    for (i = 0; i < WHEEL_SLOTS; i++)
    {
        if (wheel_slots[i] == laser)
        {
            return i + 1;
        }
    }

    for (i = 0; i < WHEEL_SLOTS; i++)
    {
        if (wheel_slots[i] != LASER_NONE)
        {
            return i + 1;
        }
    }

    return 0;
}

static void wheel_begin(void)
{
    if (!wheel_can_open() || wheel_slots_now(wheel_slots) <= 0)
    {
        return;
    }

    wheel_open = true;
    wheel_before = player.laser;
    wheel_highlight = wheel_key_of(player.laser);
    wheel_dx = 0.0f;
    wheel_dy = 0.0f;
}

static void wheel_confirm(void)
{
    if (!wheel_open)
    {
        return;
    }

    wheel_apply();
    wheel_close();
}

static void wheel_cancel(void)
{
    if (!wheel_open)
    {
        return;
    }

    if (wheel_before != LASER_NONE)
    {
        player.laser = wheel_before;
    }

    wheel_close();
}

// Tab desceu: no alternar ele abre e confirma; no segurar so marca a hora
static void wheel_key_down(void)
{
    if (wheel_down)
    {
        return;   // repeticao do teclado
    }

    wheel_down = true;
    wheel_down_at = al_get_time();

    if (options.wheel_toggle)
    {
        if (wheel_open)
        {
            wheel_confirm();
        }
        else
        {
            wheel_begin();
        }

        return;
    }

    if (!wheel_open)
    {
        wheel_begin();
    }
}

// Tab subiu: no segurar, um toque antes do tempo volta a arma anterior e o
// segurar confirma a fatia destacada; no alternar, quem fecha e o segundo Tab
static void wheel_key_up(void)
{
    if (!wheel_down)
    {
        return;
    }

    wheel_down = false;

    if (!wheel_open)
    {
        return;
    }

    if (options.wheel_toggle)
    {
        return;
    }

    if (game_get_scene() != GAME_SCENE_GAME)
    {
        wheel_cancel();
        return;
    }

    if (al_get_time() - wheel_down_at < WHEEL_HOLD_TIME)
    {
        Laser back;

        // toque: fecha sem escolher e alterna para a arma anterior
        wheel_cancel();
        back = wheel_quick_swap(player.laser);
        player.laser = back;
        return;
    }

    wheel_confirm();
}

// movimento e roda do mouse com a roda aberta: a direcao escolhe a fatia
static void wheel_mouse_axes(float dx, float dy, int dz)
{
    int slot;

    if (dz != 0)
    {
        wheel_highlight = wheel_next_slot(wheel_slots, wheel_highlight, dz > 0 ? 1 : -1);
        wheel_apply();
    }

    if (dx == 0.0f && dy == 0.0f)
    {
        return;
    }

    if (screen_scale <= 0.0f)
    {
        return;
    }

    wheel_dx = wheel_dx + dx / screen_scale;
    wheel_dy = wheel_dy + dy / screen_scale;

    slot = wheel_slot_for_vector(wheel_dx, wheel_dy, WHEEL_RADIUS * WHEEL_DEADZONE);

    if (slot != WHEEL_NONE && wheel_slots[slot - 1] != LASER_NONE)
    {
        wheel_highlight = slot;
        wheel_apply();
    }
}

void render()
{
    GameScene scene = game_get_scene();
    GameScene previous_scene = ui_last_scene;
    bool organ_started = false;
    double draw_start = al_get_time();

    // trocou de tela, o foco volta para o primeiro botao e a cena nova se prepara
    if (scene != ui_last_scene)
    {
        // ao sair das opcoes por qualquer caminho, o arquivo recebe o que mudou
        if (ui_last_scene == GAME_SCENE_OPTIONS)
        {
            options_save();
        }

        ui_focus = 0;

        // de volta do como jogar, o menu e a pausa focam o botao de onde saiu
        if (scene == GAME_SCENE_MENU && ui_last_scene == GAME_SCENE_HOWTO)
        {
            ui_focus = 2;
        }
        else if (scene == GAME_SCENE_PAUSE && ui_last_scene == GAME_SCENE_HOWTO)
        {
            ui_focus = 1;
        }
        else if (scene == GAME_SCENE_MENU && ui_last_scene == GAME_SCENE_CODEX)
        {
            ui_focus = 1;
        }
        else if (scene == GAME_SCENE_PAUSE && ui_last_scene == GAME_SCENE_CODEX)
        {
            ui_focus = 2;
        }

        if (scene == GAME_SCENE_CASES)
        {
            cases_enter();
        }
        else if (scene == GAME_SCENE_OPTIONS)
        {
            options_enter();
        }
        else if (scene == GAME_SCENE_CODEX)
        {
            codex_enter();
        }
        else if (scene == GAME_SCENE_RESULTS)
        {
            results_enter();
        }
        else if (scene == GAME_SCENE_INVENTORY)
        {
            inventory_enter();
        }

        ui_last_scene = scene;

        // conversa nao atravessa o fim da partida: fecha no menu, na vitoria e no game over
        if (scene == GAME_SCENE_MENU || scene == GAME_SCENE_VICTORY || scene == GAME_SCENE_GAME_OVER)
        {
            conversation_skip();
            barks_reset();
        }
        else if (scene == GAME_SCENE_GAME
            && previous_scene != GAME_SCENE_PAUSE && previous_scene != GAME_SCENE_HOWTO
            && previous_scene != GAME_SCENE_INVENTORY)
        {
            // entrou na fase por briefing, resultados ou rota: orgao novo
            organ_started = true;
        }

        // saiu da fase: o toast da sala e o aviso da decisao nao ficam por cima
        // dos resultados, da rota ou do game over (QA de 01/12); a pausa e o
        // como jogar congelam o jogo e mantem o que estava na tela
        if (previous_scene == GAME_SCENE_GAME && scene != GAME_SCENE_GAME
            && scene != GAME_SCENE_PAUSE && scene != GAME_SCENE_HOWTO
            && scene != GAME_SCENE_INVENTORY)
        {
            barks_reset();
            feedback_clear();
        }

        // na fase o cursor do sistema vira mira; nas outras telas ele volta (#198)
        if (scene == GAME_SCENE_GAME)
        {
            al_hide_mouse_cursor(display);
        }
        else
        {
            al_show_mouse_cursor(display);
        }
    }

    // a fase pode trocar sem sair do GAME (Task 4): o numero tambem zera a fala
    if (scene == GAME_SCENE_GAME && current_phase() != barks_phase)
    {
        barks_phase = current_phase();
        organ_started = true;
    }

    if (organ_started)
    {
        barks_reset();
    }

    update_screen_fit();
    sync_screen_backgrounds(scene);

    // 3.0: o atlas de tiles segue o orgao; a troca libera o anterior
    if (scene == GAME_SCENE_GAME || scene == GAME_SCENE_PAUSE
        || scene == GAME_SCENE_RESULTS || scene == GAME_SCENE_ROUTE)
    {
        tiles_load(current_phase() - 1);
    }

    al_set_target_bitmap(canvas);
    al_clear_to_color(al_map_rgb(0, 0, 0));

    if (scene == GAME_SCENE_MENU)
    {
        draw_menu();
    }
    else if (scene == GAME_SCENE_BRIEFING)
    {
        draw_briefing();
        draw_conversation();
    }
    else if (scene == GAME_SCENE_GAME)
    {
        draw_game();

        // o aviso da tecla E fica sobre o mundo, abaixo do card e da caixa
        draw_interact_prompt();

        // roda de armas (02/12): por cima do mundo e do HUD
        if (wheel_active())
        {
            draw_wheel(wheel_slots, wheel_highlight);
        }

        // o card de conceito e a caixa modal da fase: por cima do HUD e do
        // mundo, e o gameplay fica parado enquanto ele espera (contrato §1.7)
        draw_concept_card();
        draw_conversation();
    }
    else if (scene == GAME_SCENE_PAUSE)
    {
        // o jogo congelado continua visivel atras do painel
        draw_game();
        draw_pause();
    }
    else if (scene == GAME_SCENE_INVENTORY)
    {
        // o inventario tambem deixa o mundo congelado atras do painel
        draw_game();
        draw_inventory();
    }
    else if (scene == GAME_SCENE_RESULTS)
    {
        draw_results();
        draw_conversation();
    }
    else if (scene == GAME_SCENE_ROUTE)
    {
        draw_route();
    }
    else if (scene == GAME_SCENE_VICTORY)
    {
        draw_victory();
    }
    else if (scene == GAME_SCENE_GAME_OVER)
    {
        draw_game_over();
    }
    else if (scene == GAME_SCENE_HOWTO)
    {
        draw_howto();
    }
    else if (scene == GAME_SCENE_CASES)
    {
        draw_cases();
    }
    else if (scene == GAME_SCENE_OPTIONS)
    {
        draw_options();
    }
    else if (scene == GAME_SCENE_CODEX)
    {
        draw_codex();
    }
    else if (scene == GAME_SCENE_CONTINUE)
    {
        draw_continue();
    }

    // conversa aberta por qualquer tela: a Task 5 desenha a caixa por cima
    draw_conversation();

    // a fala de uma linha e do combate: sobre resultados, rota e telas de fim
    // ela ficaria presa por cima da tabela (QA de 01/12)
    if (scene == GAME_SCENE_GAME)
    {
        draw_barks();
    }

    if (show_debug)
    {
        draw_perf_readout();
    }

    // o canvas vai para a janela com escala inteira e barras pretas
    al_set_target_backbuffer(display);
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_scaled_bitmap(canvas, 0, 0, SCREEN_W, SCREEN_H,
        screen_off_x, screen_off_y,
        (float)SCREEN_W * screen_scale, (float)SCREEN_H * screen_scale, 0);

    perf_draw_time = perf_draw_time + (al_get_time() - draw_start);
    perf_frames = perf_frames + 1;
    al_flip_display();
}

// teclado, cada estado so olha as teclas que sao dele
void handle_key_down(int key)
{
    GameScene scene = game_get_scene();

    if (key == ALLEGRO_KEY_F11)
    {
        toggle_fullscreen();
        return;
    }

    // F1 liga a leitura de QA sobre a tela, em qualquer cena (#202)
    if (key == ALLEGRO_KEY_F1)
    {
        show_debug = !show_debug;
        return;
    }

#ifdef _DEBUG
    // U libera os casos sem gravar progresso; vale tambem na escolha de casos,
    // onde o teste do TB precisa dos quatro abertos (QA de 01/12)
    if (key == ALLEGRO_KEY_U)
    {
        qa_unlock_all();
        return;
    }
#endif

    // conversa aberta: ENTER avanca e ESC pula; as outras teclas nao atravessam (F2c)
    if (conversation_open_now()
        && (scene == GAME_SCENE_GAME || scene == GAME_SCENE_BRIEFING
            || scene == GAME_SCENE_RESULTS || scene == GAME_SCENE_CODEX))
    {
        if (key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_PAD_ENTER)
        {
            conversation_press();
        }
        else if (key == ALLEGRO_KEY_ESCAPE)
        {
            conversation_skip();
        }

        return;
    }

    // inventario aberto (02/12): setas andam a grade 4x2, enter, F ou clique
    // escolhem o item e voltam ao jogo, I ou ESC fecham
    if (scene == GAME_SCENE_INVENTORY)
    {
        if (key == ALLEGRO_KEY_UP || key == ALLEGRO_KEY_W)
        {
            inventory_move(-1, 0);
        }
        else if (key == ALLEGRO_KEY_DOWN || key == ALLEGRO_KEY_S)
        {
            inventory_move(1, 0);
        }
        else if (key == ALLEGRO_KEY_LEFT || key == ALLEGRO_KEY_A)
        {
            inventory_move(0, -1);
        }
        else if (key == ALLEGRO_KEY_RIGHT || key == ALLEGRO_KEY_D)
        {
            inventory_move(0, 1);
        }
        else if (key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_PAD_ENTER
            || key == ALLEGRO_KEY_SPACE || key == ALLEGRO_KEY_F)
        {
            inventory_choose();
            game_set_scene(GAME_SCENE_GAME);
        }
        else if (key == ALLEGRO_KEY_I || key == ALLEGRO_KEY_ESCAPE)
        {
            game_set_scene(GAME_SCENE_GAME);
        }

        return;
    }

    // fora do jogo quem responde e a interface: foco e confirmacao
    if (scene != GAME_SCENE_GAME)
    {
        // ficha do chefe nos resultados: enter, espaco ou esc fecham e a
        // conversa da medica entra (02/12)
        if (scene == GAME_SCENE_RESULTS && results_boss_sheet_open()
            && (key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_PAD_ENTER
                || key == ALLEGRO_KEY_SPACE || key == ALLEGRO_KEY_ESCAPE))
        {
            results_boss_sheet_dismiss();
            return;
        }

        // nome sendo digitado: enter ou esc confirmam; o resto e texto (#81)
        if (scene == GAME_SCENE_VICTORY && name_entry_active)
        {
            if (key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_PAD_ENTER || key == ALLEGRO_KEY_ESCAPE)
            {
                confirm_name_entry();
            }

            return;
        }

        // painel do Top 10 no menu: setas trocam o caso, enter ou esc fecham
        if (scene == GAME_SCENE_MENU && ranking_panel_open)
        {
            if (key == ALLEGRO_KEY_LEFT || key == ALLEGRO_KEY_A)
            {
                ranking_panel_move(-1);
            }
            else if (key == ALLEGRO_KEY_RIGHT || key == ALLEGRO_KEY_D)
            {
                ranking_panel_move(1);
            }
            else if (key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_PAD_ENTER
                || key == ALLEGRO_KEY_ESCAPE)
            {
                ranking_panel_close();
            }

            return;
        }

        // painel do diario: setas escolhem, enter abre e avanca, esc volta (D8f)
        if (scene == GAME_SCENE_MENU && diary_panel_open)
        {
            if (key == ALLEGRO_KEY_UP)
            {
                diary_panel_move(-1);
            }
            else if (key == ALLEGRO_KEY_DOWN)
            {
                diary_panel_move(1);
            }
            else if (key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_PAD_ENTER || key == ALLEGRO_KEY_SPACE)
            {
                diary_panel_enter();
            }
            else if (key == ALLEGRO_KEY_ESCAPE)
            {
                diary_panel_back();
            }

            return;
        }

        // opcoes: cima/baixo escolhem a linha, esquerda/direita mudam o valor
        if (scene == GAME_SCENE_OPTIONS)
        {
            if (key == ALLEGRO_KEY_UP || key == ALLEGRO_KEY_W)
            {
                options_move(-1);
            }
            else if (key == ALLEGRO_KEY_DOWN || key == ALLEGRO_KEY_S)
            {
                options_move(1);
            }
            else if (key == ALLEGRO_KEY_LEFT || key == ALLEGRO_KEY_A)
            {
                options_adjust(-1);
            }
            else if (key == ALLEGRO_KEY_RIGHT || key == ALLEGRO_KEY_D
                || key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_PAD_ENTER
                || key == ALLEGRO_KEY_SPACE)
            {
                options_adjust(1);
            }
            else if (key == ALLEGRO_KEY_ESCAPE)
            {
                options_leave();
            }

            return;
        }

        // fichario: setas laterais trocam a aba, cima/baixo andam a lista
        if (scene == GAME_SCENE_CODEX)
        {
            if (key == ALLEGRO_KEY_LEFT || key == ALLEGRO_KEY_A)
            {
                codex_tab(-1);
            }
            else if (key == ALLEGRO_KEY_RIGHT || key == ALLEGRO_KEY_D)
            {
                codex_tab(1);
            }
            else if (key == ALLEGRO_KEY_UP || key == ALLEGRO_KEY_W)
            {
                codex_move(-1);
            }
            else if (key == ALLEGRO_KEY_DOWN || key == ALLEGRO_KEY_S)
            {
                codex_move(1);
            }
            else if (key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_PAD_ENTER
                || key == ALLEGRO_KEY_SPACE)
            {
                codex_press();
            }
            else if (key == ALLEGRO_KEY_ESCAPE)
            {
                codex_back();
            }

            return;
        }

        // continuar: setas escolhem, ENTER aceita o foco e ESC recusa
        if (scene == GAME_SCENE_CONTINUE)
        {
            if (key == ALLEGRO_KEY_LEFT || key == ALLEGRO_KEY_A
                || key == ALLEGRO_KEY_UP || key == ALLEGRO_KEY_W)
            {
                ui_move_focus(-1);
            }
            else if (key == ALLEGRO_KEY_RIGHT || key == ALLEGRO_KEY_D
                || key == ALLEGRO_KEY_DOWN || key == ALLEGRO_KEY_S)
            {
                ui_move_focus(1);
            }
            else if (key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_PAD_ENTER
                || key == ALLEGRO_KEY_SPACE)
            {
                activate_button(ui_focus);
            }
            else if (key == ALLEGRO_KEY_ESCAPE)
            {
                continue_decline();
            }

            return;
        }

        // casos: esc volta ao menu; as setas e o enter seguem o fluxo dos botoes
        if (scene == GAME_SCENE_CASES && key == ALLEGRO_KEY_ESCAPE)
        {
            game_set_scene(GAME_SCENE_MENU);
            return;
        }

        // como jogar: enter, espaco avancam; setas trocam a pagina; esc volta a origem
        if (scene == GAME_SCENE_HOWTO)
        {
            if (key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_PAD_ENTER || key == ALLEGRO_KEY_SPACE)
            {
                howto_advance();
            }
            else if (key == ALLEGRO_KEY_LEFT && howto_page > 0)
            {
                howto_page--;
            }
            else if (key == ALLEGRO_KEY_RIGHT && howto_page < HOWTO_PAGES - 1)
            {
                howto_page++;
            }
            else if (key == ALLEGRO_KEY_ESCAPE)
            {
                howto_return();
            }

            return;
        }

        // botoes lado a lado: as setas laterais tambem andam o foco (#243)
        if (scene != GAME_SCENE_BRIEFING && (key == ALLEGRO_KEY_LEFT || key == ALLEGRO_KEY_A))
        {
            ui_move_focus(-1);
            return;
        }

        if (scene != GAME_SCENE_BRIEFING && (key == ALLEGRO_KEY_RIGHT || key == ALLEGRO_KEY_D))
        {
            ui_move_focus(1);
            return;
        }

        if (key == ALLEGRO_KEY_UP || key == ALLEGRO_KEY_W)
        {
            ui_move_focus(-1);
            return;
        }

        if (key == ALLEGRO_KEY_DOWN || key == ALLEGRO_KEY_S)
        {
            ui_move_focus(1);
            return;
        }

        // abertura: enter ou espaco avancam a caixa (#244)
        if (scene == GAME_SCENE_BRIEFING && (key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_SPACE))
        {
            press_opening();
            return;
        }

        if (scene == GAME_SCENE_BRIEFING && key == ALLEGRO_KEY_ESCAPE)
        {
            game_set_scene(GAME_SCENE_GAME);
            return;
        }

        if (key == ALLEGRO_KEY_ENTER)
        {
            activate_button(ui_focus);
            return;
        }

        if (scene == GAME_SCENE_PAUSE && key == ALLEGRO_KEY_ESCAPE)
        {
            game_set_scene(GAME_SCENE_GAME);
        }

        return;
    }

    // roda de armas (02/12): Tab abre ou confirma; com ela aberta o esc cancela
    // em vez de pausar e as outras teclas nao atravessam a roda
    if (key == ALLEGRO_KEY_TAB)
    {
        wheel_key_down();
        return;
    }

    if (wheel_active())
    {
        if (key == ALLEGRO_KEY_ESCAPE)
        {
            wheel_cancel();
        }

        return;
    }

    // caixa do diario na tela: enter ou espaco avancam, esc fecha a entrada;
    // as setas e o WASD continuam registrados, para o movimento nao se perder (#222)
    if (pending_card() != CARD_NONE)
    {
        bool movement = key == ALLEGRO_KEY_UP || key == ALLEGRO_KEY_W
            || key == ALLEGRO_KEY_DOWN || key == ALLEGRO_KEY_S
            || key == ALLEGRO_KEY_LEFT || key == ALLEGRO_KEY_A
            || key == ALLEGRO_KEY_RIGHT || key == ALLEGRO_KEY_D;

        if (key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_SPACE)
        {
            press_card_dialog();
            return;
        }

        if (key == ALLEGRO_KEY_ESCAPE)
        {
            skip_card_dialog();
            return;
        }

        if (!movement)
        {
            return;
        }
    }

    // estacao de coloracao aberta (Task 9): 1 a 4 escolhem o reagente, o 3
    // segura o alcool, e E ou ESC fecham sem sair da fase
    if (station_active())
    {
        if (key >= ALLEGRO_KEY_1 && key <= ALLEGRO_KEY_4)
        {
            int reagent = key - ALLEGRO_KEY_1;

            if (reagent == 2)
            {
                station_hold_decolor(true);
            }
            else
            {
                station_press(reagent);
            }

            return;
        }

        if (key == ALLEGRO_KEY_E || key == ALLEGRO_KEY_ESCAPE)
        {
            station_close();
            return;
        }

        // com a estacao aberta o nanobo nao anda e as acoes de combate nao
        // atravessam a bancada: o jogador fica na coloracao (Task 9)
        if (key == ALLEGRO_KEY_X || key == ALLEGRO_KEY_Q || key == ALLEGRO_KEY_F
            || key == ALLEGRO_KEY_I
            || key == ALLEGRO_KEY_UP || key == ALLEGRO_KEY_W
            || key == ALLEGRO_KEY_DOWN || key == ALLEGRO_KEY_S
            || key == ALLEGRO_KEY_LEFT || key == ALLEGRO_KEY_A
            || key == ALLEGRO_KEY_RIGHT || key == ALLEGRO_KEY_D)
        {
            return;
        }
    }

    if (key == ALLEGRO_KEY_UP || key == ALLEGRO_KEY_W)
    {
        key_up = true;
    }
    else if (key == ALLEGRO_KEY_DOWN || key == ALLEGRO_KEY_S)
    {
        key_down = true;
    }
    else if (key == ALLEGRO_KEY_LEFT || key == ALLEGRO_KEY_A)
    {
        key_left = true;
    }
    else if (key == ALLEGRO_KEY_RIGHT || key == ALLEGRO_KEY_D)
    {
        key_right = true;
    }
    else if (key == ALLEGRO_KEY_ESCAPE)
    {
        game_set_scene(GAME_SCENE_PAUSE);
    }
    else if (key == ALLEGRO_KEY_X)
    {
        activate_defense();
    }
    // E e a tecla de interacao (02/12): estacao, item de sala e dispositivo
    // perto; fora de alcance, a estacao lembra como chegar
    else if (key == ALLEGRO_KEY_E)
    {
        interact_press();
    }
    // 1, 2 e 3 escolhem a ferramenta da posicao na fase atual (#216, #88)
    else if (key == ALLEGRO_KEY_1)
    {
        select_tool(0);
    }
    else if (key == ALLEGRO_KEY_2)
    {
        select_tool(1);
    }
    else if (key == ALLEGRO_KEY_3)
    {
        select_tool(2);
    }
    // 4 escolhe a arma do orgao; no figado da malaria ela espera o teste de
    // G6PD e avisa (02/12)
    else if (key == ALLEGRO_KEY_4)
    {
        select_organ_tool();
    }
    // Q troca o item selecionado (02/12): o Pulso agora usa o F
    else if (key == ALLEGRO_KEY_Q)
    {
        if (inventory_cycle_next())
        {
            show_feedback("o Pulso agora fica no F");
        }
    }
    // F usa o item selecionado: o Pulso solta o pulso magnetico
    else if (key == ALLEGRO_KEY_F)
    {
        use_selected_item();
    }
    // I abre o inventario, que pausa a fase (02/12)
    else if (key == ALLEGRO_KEY_I)
    {
        game_set_scene(GAME_SCENE_INVENTORY);
    }
#ifdef _DEBUG
    // teclas de QA: so existem no Debug, nunca no Release (#76)
    // F9 forca a condicao real de conclusao para testar a transicao da #70
    else if (key == ALLEGRO_KEY_F9)
    {
        debug_complete_phase(false);
    }
    // G forca a tela CONTINUAR?; sem continue sobrando, cai no Game Over
    else if (key == ALLEGRO_KEY_G)
    {
        if (continues_left() > 0)
        {
            continue_enter();
            game_set_scene(GAME_SCENE_CONTINUE);
        }
        else
        {
            game_set_scene(GAME_SCENE_GAME_OVER);
        }
    }
    // L encurta o lisogenico de todo virus para 1 s, para testar o fim (#84)
    else if (key == ALLEGRO_KEY_L)
    {
        debug_short_lysogenic();
    }
    // B pula para a sala do chefe do orgao atual (Task 7)
    else if (key == ALLEGRO_KEY_B)
    {
        debug_jump_to_boss();
    }
    // N contem a sala atual: elimina as ameacas e abre as portas, para o
    // testador andar sala por sala (QA de 01/12)
    else if (key == ALLEGRO_KEY_N)
    {
        debug_contain_room();
        // o toast da sala trancada sai na hora: o testador ve a sala ja contida
        barks_reset();
    }
    // K poe um biofilme e uma nuvem de endotoxina perto do nanobo (#237)
    else if (key == ALLEGRO_KEY_K)
    {
        qa_spawn_hazards();
    }
    // J avanca uma camada do scan em todo agente, para conferir o desenho (#214)
    else if (key == ALLEGRO_KEY_J)
    {
        debug_add_layer();
    }
    // H identifica os 9 e conclui, para testar o caminho do bonus (#67)
    else if (key == ALLEGRO_KEY_H)
    {
        debug_complete_phase(true);
    }
#endif
}

// soltou a tecla, para de andar naquela direcao
// vale em qualquer cena: se o soltar fosse ignorado durante a pausa, a tecla
// solta ali deixaria o nanobo andando sozinho ao voltar pro jogo
void handle_key_up(int key)
{
    // roda de armas (02/12): o soltar do Tab fecha ou troca; vale em qualquer
    // cena, para a roda nao ficar presa depois de uma pausa
    if (key == ALLEGRO_KEY_TAB)
    {
        wheel_key_up();
        return;
    }

    if (key == ALLEGRO_KEY_UP || key == ALLEGRO_KEY_W)
    {
        key_up = false;
    }

    if (key == ALLEGRO_KEY_DOWN || key == ALLEGRO_KEY_S)
    {
        key_down = false;
    }

    if (key == ALLEGRO_KEY_LEFT || key == ALLEGRO_KEY_A)
    {
        key_left = false;
    }

    if (key == ALLEGRO_KEY_RIGHT || key == ALLEGRO_KEY_D)
    {
        key_right = false;
    }

    // soltou o 3 com a estacao aberta: fecha a contagem do alcool (Task 9)
    if (key == ALLEGRO_KEY_3 && station_active())
    {
        station_hold_decolor(false);
    }

    // soltou o E na fase: a barra do interagivel irreversivel fecha (02/12)
    if (key == ALLEGRO_KEY_E && game_get_scene() == GAME_SCENE_GAME)
    {
        interact_hold_release();
    }
}

// clique na fase: esquerdo atira para o cursor, direito escaneia o alvo sob ele (#198)
void handle_game_click(int button, float lx, float ly)
{
    float wx;
    float wy;

    // caixa do diario na tela: o clique esquerdo avanca a caixa e nao atira
    // nem escaneia; volta antes do codigo de tiro e de scan (#222)
    if (pending_card() != CARD_NONE)
    {
        if (button == 1)
        {
            press_card_dialog();
        }

        return;
    }

    // sobreposicao da estacao aberta: o clique e dos botoes, nao do mundo (Task 9)
    if (station_overlay_click(button, lx, ly))
    {
        return;
    }

    // clique no painel do HUD e na barra preta da janela nao e acao de mundo
    if (lx < 0.0f || lx >= (float)SCREEN_W || ly < 0.0f || ly >= (float)PLAY_H)
    {
        return;
    }

    wx = lx / WORLD_SCALE + camera.x;
    wy = ly / WORLD_SCALE + camera.y;

    if (button == 1)
    {
        shoot_toward(wx, wy);
    }
    else if (button == 2)
    {
        scan_at(wx, wy);
    }
}

// soltar o botao esquerdo fecha a contagem do alcool da estacao (Task 9)
void handle_mouse_up(int button)
{
    (void)button;

    if (game_get_scene() == GAME_SCENE_GAME)
    {
        station_overlay_release();
    }
}

// clique do mouse vem em pixel da janela: converte para pixel da tela logica
void handle_mouse_click(int button, float x, float y)
{
    float lx = to_logical_x(x);
    float ly = to_logical_y(y);
    int count;
    const UiButton* buttons;
    int i;

    // ficha do chefe nos resultados: o clique esquerdo fecha a ficha (02/12)
    if (game_get_scene() == GAME_SCENE_RESULTS && results_boss_sheet_open())
    {
        if (button == 1)
        {
            results_boss_sheet_dismiss();
        }

        return;
    }

    // inventario aberto: o clique escolhe o espaco e volta ao jogo (02/12)
    if (game_get_scene() == GAME_SCENE_INVENTORY)
    {
        if (button == 1 && inventory_click(lx, ly))
        {
            game_set_scene(GAME_SCENE_GAME);
        }

        return;
    }

    // conversa aberta: o clique nao atira nem confirma a tela de baixo (F2c)
    if (conversation_open_now()
        && (game_get_scene() == GAME_SCENE_GAME
            || game_get_scene() == GAME_SCENE_BRIEFING
            || game_get_scene() == GAME_SCENE_RESULTS
            || game_get_scene() == GAME_SCENE_CODEX))
    {
        return;
    }

    // na fase o clique e acao de jogo, nao botao de tela (#198)
    if (game_get_scene() == GAME_SCENE_GAME)
    {
        handle_game_click(button, lx, ly);
        return;
    }

    // o painel do Top 10 fecha ou troca de aba com o clique
    if (game_get_scene() == GAME_SCENE_MENU && ranking_panel_open)
    {
        ranking_panel_click(lx, ly);
        return;
    }

    // opcoes: clicar uma linha escolhe e muda o valor; o VOLTAR segue os botoes
    if (game_get_scene() == GAME_SCENE_OPTIONS && options_click(lx, ly))
    {
        return;
    }

    // fichario: abas e lista respondem ao clique; o VOLTAR segue os botoes
    if (game_get_scene() == GAME_SCENE_CODEX && codex_click(lx, ly))
    {
        return;
    }

    // diario: o clique abre a linha, avanca a caixa ou fecha fora do painel (D8f)
    if (game_get_scene() == GAME_SCENE_MENU && diary_panel_open)
    {
        diary_panel_click(lx, ly);
        return;
    }

    if (game_get_scene() == GAME_SCENE_VICTORY && name_entry_active)
    {
        return;
    }

    // como jogar: o clique esquerdo avanca a pagina (na ultima, volta)
    if (game_get_scene() == GAME_SCENE_HOWTO)
    {
        if (button == 1)
        {
            howto_advance();
        }

        return;
    }

    // abertura: o clique esquerdo avanca a caixa
    if (game_get_scene() == GAME_SCENE_BRIEFING)
    {
        if (button == 1)
        {
            press_opening();
        }

        return;
    }

    buttons = screen_buttons(&count);

    if (buttons == NULL)
    {
        return;
    }

    for (i = 0; i < count; i++)
    {
        if (button_hit(&buttons[i], lx, ly))
        {
            activate_button(i);
            return;
        }
    }
}

// ganho dos efeitos e da musica a partir das opcoes (0 a 100)
float sfx_gain()
{
    return SFX_GAIN * (float)options.sfx_volume / 100.0f;
}

float music_gain()
{
    return MUSIC_GAIN * (float)options.music_volume / 100.0f;
}

// faixa que deve tocar agora: menu fora da partida, a do orgao dentro dela e
// a do chefe quando a sala atual e a do chefe (sem salas, o orgao)
int wanted_music_track()
{
    GameScene scene = game_get_scene();
    int phase = current_phase() - 1;
    int room;
    int track;

    // como jogar, resultados, rota e o inventario mantem a faixa que ja toca
    if ((scene == GAME_SCENE_HOWTO || scene == GAME_SCENE_RESULTS || scene == GAME_SCENE_ROUTE
        || scene == GAME_SCENE_INVENTORY) && music_track >= 0)
    {
        return music_track;
    }

    if (scene != GAME_SCENE_GAME && scene != GAME_SCENE_PAUSE)
    {
        return 0;
    }

    if (phase < 0 || phase >= PHASE_COUNT)
    {
        return 0;
    }

    track = phases[phase].music;

    if (level_room_count() > 0)
    {
        room = level_current_room();

        if (room >= 0 && level_room(room) != NULL && level_room(room)->type == ROOM_BOSS)
        {
            track = 5;
        }
    }

    if (track < 0 || track >= MUSIC_TRACKS)
    {
        return 0;
    }

    return track;
}

// toca o som do ultimo evento de gameplay, uma vez por evento (#31)
void play_pending_sfx()
{
    SfxEvent kind;
    static unsigned int heart_seen = 0;

    // bulhas e sopro vem por canal proprio e tocam junto com o evento do quadro
    if (audio_ready && heart_sfx_id() != heart_seen)
    {
        heart_seen = heart_sfx_id();

        if (heart_sfx_kind() == SFX_EVENT_S1)
        {
            al_play_sample(sfx_heart1, 0.6f * (float)options.sfx_volume / 100.0f,
                0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
        }
        else if (heart_sfx_kind() == SFX_EVENT_S2)
        {
            al_play_sample(sfx_heart2, 0.5f * (float)options.sfx_volume / 100.0f,
                0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
        }
        else if (heart_sfx_kind() == SFX_EVENT_MURMUR)
        {
            al_play_sample(sfx_murmur, 0.35f * (float)options.sfx_volume / 100.0f,
                0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
        }
    }

    if (!audio_ready || sfx_event_id() == sfx_seen)
    {
        return;
    }

    sfx_seen = sfx_event_id();
    kind = sfx_event_kind();

    if (kind == SFX_EVENT_SCAN)
    {
        al_play_sample(sfx_scan, sfx_gain(), 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    else if (kind == SFX_EVENT_SHOT)
    {
        al_play_sample(sfx_shot, sfx_gain(), 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    else if (kind == SFX_EVENT_HIT)
    {
        al_play_sample(sfx_hit, sfx_gain(), 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    else if (kind == SFX_EVENT_NEUTRALIZED || kind == SFX_EVENT_PHASE_DONE)
    {
        al_play_sample(sfx_neutralized, sfx_gain(), 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    else if (kind == SFX_EVENT_WRONG || kind == SFX_EVENT_DAMAGE)
    {
        al_play_sample(sfx_penalty, sfx_gain(), 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    else if (kind == SFX_EVENT_DEFENSE)
    {
        al_play_sample(sfx_defense, sfx_gain(), 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    else if (kind == SFX_EVENT_DOOR)
    {
        al_play_sample(sfx_door, sfx_gain(), 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    else if (kind == SFX_EVENT_TRANSITION)
    {
        al_play_sample(sfx_transition, sfx_gain(), 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    else if (kind == SFX_EVENT_ITEM)
    {
        al_play_sample(sfx_item, sfx_gain(), 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    else if (kind == SFX_EVENT_WARNING)
    {
        al_play_sample(sfx_warning, sfx_gain(), 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    else if (kind == SFX_EVENT_BOSS_DOWN)
    {
        al_play_sample(sfx_boss_down, sfx_gain(), 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    else if (kind == SFX_EVENT_COMBO)
    {
        al_play_sample(sfx_combo, sfx_gain(), 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    else if (kind == SFX_EVENT_STAMP)
    {
        al_play_sample(sfx_stamp, sfx_gain(), 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    else if (kind == SFX_EVENT_BARK)
    {
        al_play_sample(sfx_bark, sfx_gain(), 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    // ciclo cardiaco do Leo (02/12): as bulhas e o sopro em volume modesto,
    // ainda acompanhando o volume de efeitos das OPCOES
    else if (kind == SFX_EVENT_S1)
    {
        al_play_sample(sfx_heart1, 0.6f * (float)options.sfx_volume / 100.0f,
            0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    else if (kind == SFX_EVENT_S2)
    {
        al_play_sample(sfx_heart2, 0.5f * (float)options.sfx_volume / 100.0f,
            0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
    else if (kind == SFX_EVENT_MURMUR)
    {
        al_play_sample(sfx_murmur, 0.35f * (float)options.sfx_volume / 100.0f,
            0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
    }
}

// a musica para na pausa e volta ao sair dela (#32); o volume de OPCOES
// reaplica no proximo quadro e a faixa segue a cena (menu, orgao, chefe)
static void sync_music()
{
    // o como jogar e o fichario abertos pela pausa continuam sem musica
    GameScene scene = game_get_scene();
    bool paused = scene == GAME_SCENE_PAUSE
        || (scene == GAME_SCENE_HOWTO && game_howto_origin() == GAME_SCENE_PAUSE)
        || (scene == GAME_SCENE_CODEX && game_codex_origin() == GAME_SCENE_PAUSE);
    bool want = audio_ready && !paused;
    int track;

    if (!audio_ready)
    {
        return;
    }

    // troca de faixa: libera a anterior e le a nova (so uma fica na memoria)
    track = wanted_music_track();

    if (want && track != music_track)
    {
        if (music_inst)
        {
            al_stop_sample_instance(music_inst);
            al_detach_sample_instance(music_inst);
            al_destroy_sample_instance(music_inst);
            music_inst = NULL;
            music_gain_now = -1.0f;
            music_playing = false;
        }

        if (music)
        {
            al_destroy_sample(music);
            music = NULL;
        }

        music = al_load_sample(music_files[track]);
        music_track = track;

        if (!music)
        {
            printf("couldn't load %s\n", music_files[track]);
        }
    }

    // a instancia nasce com a faixa; o volume das opcoes vale ao vivo
    if (want && music != NULL && music_inst == NULL)
    {
        music_inst = al_create_sample_instance(music);

        if (music_inst)
        {
            al_set_sample_instance_playmode(music_inst, ALLEGRO_PLAYMODE_LOOP);
            al_attach_sample_instance_to_mixer(music_inst, al_get_default_mixer());
            al_set_sample_instance_gain(music_inst, music_gain());
            music_gain_now = music_gain();
        }
    }

    want = want && music_inst != NULL;

    if (want && music_gain() != music_gain_now)
    {
        al_set_sample_instance_gain(music_inst, music_gain());
        music_gain_now = music_gain();
    }

    if (want && !music_playing)
    {
        al_play_sample_instance(music_inst);
        music_playing = true;
    }
    else if (!want && music_playing)
    {
        al_stop_sample_instance(music_inst);
        music_playing = false;
    }
}

int main()
{
    // o titulo da janela sai do nome do app
    al_set_app_name("Nanobo");

    // opcoes antes da janela: a tela cheia salva vale desde a abertura
    options_set_path("nanobo_opcoes.txt");
    options_load();

    if (!al_init())
    {
        printf("couldn't initialize allegro\n");
        return 1;
    }

	if (!al_init_font_addon())
	{
		printf("couldn't initialize font addon\n");
		return 1;
	}

    if (!al_init_image_addon())
    {
        printf("couldn't initialize image addon\n");
        return 1;
    }

    // audio opcional: sem placa de som o jogo abre mudo (#31)
    if (al_install_audio() && al_init_acodec_addon())
    {
        if (!al_reserve_samples(8))
        {
            printf("couldn't reserve audio samples\n");
        }

        audio_ready = true;
    }
    else
    {
        printf("couldn't initialize audio: the game runs silent\n");
    }

    if (!al_install_keyboard())
    {
        printf("couldn't initialize keyboard\n");
        return 1;
    }

    if (!al_install_mouse()) {
        printf("couldn't initialize mouse\n");
        return 1;
    }
    
    const int FPS = 60;
    const double deltaTime = 1.0 / FPS;

    ALLEGRO_TIMER* timer = al_create_timer(deltaTime);
    if (!timer)
    {
        printf("couldn't initialize timer\n");
        return 1;
    }

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    if (!queue)
    {
        printf("couldn't initialize queue\n");
        return 1;
    }

    if (!create_window())
    {
        al_destroy_timer(timer);
        al_destroy_event_queue(queue);
        return 1;
    }

    if (!load_resources())
    {
        free_resources();
        al_destroy_display(display);
        al_destroy_timer(timer);
        al_destroy_event_queue(queue);
        return 1;
    }

    // o Top 10 do caso padrao (Leo) e lido uma vez, antes do primeiro desenho
    // do menu; o arquivo antigo nanobo_ranking.txt fica no disco sem importar (spec §4)
    ranking_select_case(CASE_LEO);

    // progresso dos casos (TB) e fichario/diario v2 na pasta do jogo
    progress_load();
    diary_set_path("nanobo_diario.txt");
    diary_load();

    // a opcao de tela cheia vale desde o primeiro quadro
    sync_fullscreen();

    al_register_event_source(queue, al_get_mouse_event_source());
    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(display));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    bool done = false;
    bool redraw = true;
    double tick_start = 0.0;
    int ticks_since_draw = 0;

    ALLEGRO_EVENT event;

    // semente do sorteio, uma vez por execucao: o relogio em segundos se repete
    // entre duas aberturas no mesmo segundo, entao o relogio do allegro entra junto
    srand((unsigned int)time(NULL) * 1000u + (unsigned int)(al_get_time() * 1000.0));

    // o menu mostra ameaças e agentes da fase: a Fase 1 nasce antes do loop (#M4)
    reset_match();

    // 3.0: sem as salas do orgao nao ha fase; arquivo ausente ou invalido fecha
    // o jogo com mensagem, como os outros assets (Review Focus 4)
    if (level_room_count() == 0)
    {
        printf("couldn't load the rooms\n");
        return 1;
    }

    al_start_timer(timer);
    while (1)
    {
        al_wait_for_event(queue, &event);

        switch (event.type)
        {
            case ALLEGRO_EVENT_TIMER:
                // depois de um travamento, no maximo MAX_CATCHUP_TICKS atualizacoes
                // por desenho: o resto do atraso e descartado, sem espiral (27/11)
                if (ticks_since_draw >= MAX_CATCHUP_TICKS)
                {
                    redraw = true;
                    break;
                }

                ticks_since_draw = ticks_since_draw + 1;
                tick_start = al_get_time();

                // a partida so atualiza no estado GAME
                // hit-stop: o mundo segura uns quadros depois de uma eliminacao;
                // a entrada continua chegando (#221)
                if (game_get_scene() == GAME_SCENE_GAME && feel_hit_stop > 0.0)
                {
                    feel_hit_stop = feel_hit_stop - deltaTime;
                }
                else if (game_get_scene() == GAME_SCENE_GAME)
                {
                    if (conversation_open_now())
                    {
                        // spec §9.2: a conversa congela o mundo; so a transicao
                        // de sala continua andando (F2c)
                        if (level_transition_active())
                        {
                            level_update((float)deltaTime);
                        }
                    }
                    else
                    {
                        // roda de armas (02/12): esconde a mira e desacelera o
                        // mundo; em "pausar" a escala e zero e o scanner nao
                        // avanca, porque os cliques sao da roda
                        if (wheel_active())
                        {
                            wheel_hide_mouse();
                        }
                        else
                        {
                            wheel_restore_mouse();
                        }

                        update_match(deltaTime
                            * (double)wheel_time_scale(wheel_active(), options.wheel_pause));

                        // a troca de arma feita fora da roda alimenta a memoria
                        // do toque em Tab (02/12)
                        if (!wheel_active())
                        {
                            wheel_observe(player.laser);
                        }

                        // o aviso do Pulso no F sai sozinho, uma vez por partida,
                        // sem card na tela (02/12)
                        if (pending_card() == CARD_NONE && inventory_pulse_tip_take())
                        {
                            show_feedback("o Pulso agora fica no F");
                        }

                        if (player.health <= 0.0f || patient_vitals <= 0.0f)
                        {
                            // a tela diz qual barra zerou (#234)
                            game_over_patient = patient_vitals <= 0.0f;

                            // com continue sobrando, a tela CONTINUAR decide (task 4);
                            // sem continue, a transicao direta ao Game Over e aceita
                            if (continues_left() > 0)
                            {
                                continue_enter();
                                game_set_scene(GAME_SCENE_CONTINUE);
                            }

                            if (game_get_scene() == GAME_SCENE_GAME)
                            {
                                // game over nao grava recorde: so a vitoria entra (#34/#82)
                                game_set_scene(GAME_SCENE_GAME_OVER);
                                save_diary();
                            }
                        }
                        // fase cumprida entra em Resultados sozinha (#70)
                        else if (phase_completed())
                        {
                            game_set_scene(GAME_SCENE_RESULTS);
                            save_diary();
                        }
                    }
                }

                // falas e conversas do 3.0: a fala espera os 2,5 s e a conversa
                // avanca so quando o gameplay libera a fila (F2c)
                if (game_get_scene() == GAME_SCENE_GAME)
                {
                    barks_tick((float)deltaTime);
                }

                if (game_get_scene() == GAME_SCENE_GAME
                    || game_get_scene() == GAME_SCENE_BRIEFING
                    || game_get_scene() == GAME_SCENE_RESULTS
                    || game_get_scene() == GAME_SCENE_CODEX)
                {
                    conversation_tick((float)deltaTime);
                }

                // a caixa do diario revela as letras mesmo com update_match parado;
                // na pausa por perda de foco ela fica na mesma pagina e letra
                sync_card_dialog();

                // 3.0: se a troca de orgao falhou (arquivo ausente/invalido), sai
                // como qualquer asset faltando; level_load_organ ja imprimiu.
                // orgaos 3..6 ainda sem room_files sao placeholders e nao saem.
                if (level_room_count() == 0
                    && current_phase() >= 1 && current_phase() <= PHASE_COUNT
                    && phases[current_phase() - 1].room_files != NULL
                    && (game_get_scene() == GAME_SCENE_GAME
                        || game_get_scene() == GAME_SCENE_PAUSE
                        || game_get_scene() == GAME_SCENE_RESULTS
                        || game_get_scene() == GAME_SCENE_ROUTE))
                {
                    printf("couldn't load the rooms\n");
                    return 1;
                }

                if (game_get_scene() == GAME_SCENE_GAME && card_dialog_entry != CARD_NONE)
                {
                    dialog_tick(&card_dialog, (float)deltaTime * text_speed_factor());
                }

                if (game_get_scene() == GAME_SCENE_BRIEFING)
                {
                    dialog_tick(&opening_dialog, (float)deltaTime * text_speed_factor());
                }

                if (game_get_scene() == GAME_SCENE_MENU && diary_panel_open)
                {
                    diary_panel_tick((float)deltaTime);
                }

                feel_trigger();

                // na pausa (e no como jogar/fichario/inventario) os efeitos
                // ficam parados junto com o jogo
                if (game_get_scene() != GAME_SCENE_PAUSE && game_get_scene() != GAME_SCENE_HOWTO
                    && game_get_scene() != GAME_SCENE_CODEX
                    && game_get_scene() != GAME_SCENE_INVENTORY)
                {
                    feel_update((float)deltaTime);
                }

                // o CONTINUAR? 9..0 corre no timer; ao zerar, cai no Game Over
                if (game_get_scene() == GAME_SCENE_CONTINUE)
                {
                    continue_tick((float)deltaTime);
                }

                play_pending_sfx();
                sync_music();
                sync_fullscreen();
                feel_shake_scale = options.reduced_shake ? 0.35f : 1.0f;

                perf_update_time = perf_update_time + (al_get_time() - tick_start);
                perf_sample(al_get_time());
                redraw = true;
                break;

            case ALLEGRO_EVENT_KEY_DOWN:
                handle_key_down(event.keyboard.keycode);
                break;

            case ALLEGRO_EVENT_KEY_UP:
                handle_key_up(event.keyboard.keycode);
                break;

            // texto da entrada de nome, com a repeticao do teclado (#81)
            case ALLEGRO_EVENT_KEY_CHAR:
                handle_key_char(event.keyboard.keycode, event.keyboard.unichar);
                break;

            case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN:
                // roda de armas aberta: o clique e dela, nao do mundo (02/12)
                if (wheel_active())
                {
                    if (event.mouse.button == 1)
                    {
                        wheel_confirm();
                    }
                    else if (event.mouse.button == 2)
                    {
                        wheel_cancel();
                    }

                    break;
                }

                handle_mouse_click(event.mouse.button, event.mouse.x, event.mouse.y);
                break;

            case ALLEGRO_EVENT_MOUSE_BUTTON_UP:
                handle_mouse_up(event.mouse.button);
                break;

            case ALLEGRO_EVENT_MOUSE_AXES:
                // roda de armas aberta: o movimento vira o vetor dela e a
                // roda do mouse gira o destaque (02/12)
                if (wheel_active())
                {
                    wheel_mouse_axes((float)event.mouse.dx, (float)event.mouse.dy, event.mouse.dz);
                    break;
                }

                // hover: guarda o pixel da janela, quem desenha converte
                mouse_x = event.mouse.x;
                mouse_y = event.mouse.y;

                // inventario: passar o mouse pela grade move o destaque (02/12)
                if (game_get_scene() == GAME_SCENE_INVENTORY)
                {
                    inventory_hover(to_logical_x(mouse_x), to_logical_y(mouse_y));
                }

                // roda do mouse troca o modulo dentro da fase (#198); com a
                // conversa aberta ela nao atravessa a caixa (F2c)
                if (event.mouse.dz != 0 && game_get_scene() == GAME_SCENE_GAME
                    && pending_card() == CARD_NONE && !conversation_open_now())
                {
                    toggle_module();
                }
                break;

            case ALLEGRO_EVENT_DISPLAY_RESIZE:
                al_acknowledge_resize(event.display.source);
                refresh_mouse();
                redraw = true;
                break;

            case ALLEGRO_EVENT_DISPLAY_SWITCH_OUT:
                // alt-tab nao pode matar o jogador: a partida pausa ao perder o foco (#19)
                if (game_get_scene() == GAME_SCENE_GAME)
                {
                    game_set_scene(GAME_SCENE_PAUSE);
                }
                break;

            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                done = true;
                break;
        }

        if (done)
            break;

        // SAIR no menu encerra pelo canto EXIT do enum, como fechar a janela
        if (game_get_scene() == GAME_SCENE_EXIT)
        {
            done = true;
            break;
        }

        if (redraw && al_is_event_queue_empty(queue))
        {
            render();
            redraw = false;
            ticks_since_draw = 0;
        }
    }

    save_diary();
    options_save();
    free_resources();

    if (canvas)
    {
        al_destroy_bitmap(canvas);
        canvas = NULL;
    }

    al_destroy_display(display);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);

    return 0;
}

