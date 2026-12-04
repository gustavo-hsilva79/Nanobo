#ifndef NANOBO_RENDER_H
#define NANOBO_RENDER_H

// desenho do mundo (world.c) e resposta visual (feel.c), mais os recursos e a
// janela que o main.c carrega e os modulos de desenho leem (27/11)
#include <stdbool.h>
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>

#include "../core/game.h"
#include "../entities/entities.h"
#include "../gameplay/gameplay.h"
#include "../ui/layout.h"

// ---------------------------------------------------------------
// resposta visual aos eventos (#221): so desenho, mais um hit-stop curto
// na eliminacao; um ponto de chamada por evento (SfxEvent) e tres niveis
// ---------------------------------------------------------------

#define FEEL_SHAKE_TIME 0.25f
#define FEEL_FLASH_TIME 0.20f
#define FEEL_RING_TIME 0.30f
// o impacto e uma animacao de 4 quadros de 60 ms (#242)
#define FEEL_IMPACT_TIME 0.24f
#define FEEL_POP_TIME 0.80f
#define FEEL_PARTICLE_TIME 0.45f
#define FEEL_PARTICLES 12
#define FEEL_HIT_STOP 0.05
// o chefe cai com uma parada maior (Task 7, spec 11.1)
#define FEEL_BOSS_HIT_STOP 0.15

typedef enum
{
    FEEL_LIGHT = 0,
    FEEL_MEDIUM = 1,
    FEEL_STRONG = 2
} FeelLevel;

typedef struct
{
    float x;
    float y;
    float vx;
    float vy;
    float life;
} FeelParticle;

// recursos, janela e estado que o main.c define
extern ALLEGRO_FONT* font;
extern ALLEGRO_BITMAP* nanobo;
extern bool game_over_patient;
extern bool wheel_on_screen;    // main.c: a roda de armas esta na tela neste quadro
extern ALLEGRO_BITMAP* scanner_icon;
extern ALLEGRO_BITMAP* rupture_icon;
extern ALLEGRO_BITMAP* dissolution_icon;
extern ALLEGRO_BITMAP* antibody_icon;
extern ALLEGRO_BITMAP* lyse_icon;
extern ALLEGRO_BITMAP* perforate_icon;
extern ALLEGRO_BITMAP* scalpel_icon;
extern ALLEGRO_BITMAP* narrow_icon;
extern ALLEGRO_BITMAP* schizonticide_icon;
extern ALLEGRO_BITMAP* radical_icon;
extern ALLEGRO_BITMAP* trypanocide_icon;
extern ALLEGRO_BITMAP* combined_icon;
extern ALLEGRO_BITMAP* pulse_icon;
// coletaveis e itens do F (03/12): reparo, soro, sonda e barreira de muco
extern ALLEGRO_BITMAP* repair_icon;
extern ALLEGRO_BITMAP* serum_icon;
extern ALLEGRO_BITMAP* probe_icon;
extern ALLEGRO_BITMAP* barrier_icon;
extern ALLEGRO_BITMAP* nanobo_icon;
// dispositivos de sala (02/12): 48x16, o kit do G6PD e o posto de exame
// desligado e com o resultado normal
#define DEVICE_FRAME 16
extern ALLEGRO_BITMAP* dispositivos_sprite;
// folha 112x24 do mapa (02/12; 03/12 com a recompensa): 16x16 na linha de
// cima e 8x8 na de baixo
extern ALLEGRO_BITMAP* map_icons;
extern ALLEGRO_BITMAP* heart_pulse;
extern ALLEGRO_BITMAP* battery_bar;
extern ALLEGRO_BITMAP* ecg_bar;
extern ALLEGRO_BITMAP* bar_segment;
extern ALLEGRO_BITMAP* aim_sprite;
extern ALLEGRO_BITMAP* menu_background;
extern ALLEGRO_BITMAP* menu_cells;
extern ALLEGRO_BITMAP* howto_background;
extern ALLEGRO_BITMAP* hospital_opening;
extern ALLEGRO_BITMAP* hospital_victory;
extern ALLEGRO_BITMAP* hospital_game_over;
extern ALLEGRO_BITMAP* body_chart;
extern ALLEGRO_BITMAP* shots_sheet;
extern ALLEGRO_BITMAP* impacts_sheet;
extern ALLEGRO_BITMAP* title_bitmap;
// retratos das conversas (64x64, desenhados em 2x)
extern ALLEGRO_BITMAP* portrait_medica;
extern ALLEGRO_BITMAP* portrait_nanobo;
extern ALLEGRO_BITMAP* portrait_leo;
extern ALLEGRO_BITMAP* portrait_paciente2;
extern ALLEGRO_BITMAP* portrait_paciente3;
extern ALLEGRO_BITMAP* portrait_paciente4;
extern ALLEGRO_BITMAP* cell_sprite;
extern ALLEGRO_BITMAP* virus_sprite;
extern ALLEGRO_BITMAP* cell_sprite_b;
extern ALLEGRO_BITMAP* virus_sprite_b;
extern ALLEGRO_BITMAP* coccus_grey[SPRITE_VARIANTS];
extern ALLEGRO_BITMAP* bacillus_grey[SPRITE_VARIANTS];
extern ALLEGRO_BITMAP* silhouette_sprite;
extern ALLEGRO_BITMAP* toxin_sprite;
extern ALLEGRO_BITMAP* yeast_sprite[SPRITE_VARIANTS];
extern ALLEGRO_BITMAP* mold_sprite;
extern ALLEGRO_BITMAP* hypha_sprite;
extern ALLEGRO_BITMAP* spore_sprite;
// casos 2 a 4 (Task 11)
extern ALLEGRO_BITMAP* plasmodium_sprite[SPRITE_VARIANTS];
extern ALLEGRO_BITMAP* infected_cell_sprite;
extern ALLEGRO_BITMAP* trypanosoma_sprite[SPRITE_VARIANTS];
extern ALLEGRO_BITMAP* amastigote_nest_sprite;
extern ALLEGRO_BITMAP* mycobacterium_sprite[SPRITE_VARIANTS];
extern ALLEGRO_BITMAP* macrophage_sprite[SPRITE_VARIANTS];
// inimigos novos (spec 01/12 §3): folhas de 2 quadros
extern ALLEGRO_BITMAP* gametocyte_sprite;        // 2 x 16x16
extern ALLEGRO_BITMAP* infected_macrophage_sprite; // 2 x 32x32
// 3.0: o mapa pintado saiu; o ponteiro fica nulo para as telas antigas que
// ainda perguntam por ele (a Task 4 troca o fundo dos Resultados)
extern ALLEGRO_BITMAP* world_map;
extern ALLEGRO_BITMAP* canvas;
// Task 7: o chefe do orgao, 2 quadros lado a lado (96x96 cada; 128 no granuloma)
extern ALLEGRO_BITMAP* boss_sprites[BOSS_COUNT];
extern float screen_scale;
extern float screen_off_x;
extern float screen_off_y;
extern float mouse_x;
extern float mouse_y;
extern int ui_focus;
extern int howto_page;
extern bool name_entry_active;
extern char name_entry[RANKING_NAME_BYTES];
extern int name_entry_chars;
extern int ranking_highlight;
extern bool ranking_save_failed;
extern bool ranking_panel_open;
extern bool show_debug;

// feel.c: tremor, flash, anel, impacto, pop, particulas e hit-stop (#221)
extern float feel_flash_time;
extern double feel_hit_stop;
// 1.0 no tremor normal, menos em "tremor reduzido" (OPCOES, 3.0)
extern float feel_shake_scale;
void feel_trigger();
void feel_update(float dt);
float feel_offset_x();
float feel_offset_y();
void draw_feel_world();
// Task 7: entrada, golpe forte e morte do chefe, o nivel grande do feel
void feel_boss_intro(void);
void feel_boss_hit(float x, float y);
void feel_boss_down(float x, float y);

// world.c: mapa, correntes, perigos, agentes, projeteis, saida e mira
ALLEGRO_BITMAP* species_sprite(Species species, int variant);
ALLEGRO_BITMAP* bacteria_sprite(Shape shape, int variant);
float view_x(float x);
float view_y(float y);
float view_offset(float camera_coord);
ALLEGRO_COLOR laser_color(Laser laser);
void draw_phase_map(float x, float y, float h);
void draw_game();
// world.c: aviso "[E] verbo" do interagivel mais proximo (02/12)
void draw_interact_prompt(void);

// boss_draw.c (Task 7): o chefe da sala, por cima dos agentes
void draw_boss(void);
// cartao de entrada: fica na tela ate BOSS_CARD_TIME e e desenhado por ultimo;
// boss_card_visible diz ao aviso e as falas para descerem dele
void draw_boss_card(void);
bool boss_card_visible(void);

#endif
