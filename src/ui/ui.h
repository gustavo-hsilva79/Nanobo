#ifndef NANOBO_UI_H
#define NANOBO_UI_H

// interface: kit de paineis, botoes e texto (ui_kit.c), HUD e ficha do scanner
// (hud.c) e as telas fora da fase (screens.c) (27/11)
#include "../render/render.h"
#include "../gameplay/level.h"

// como jogar: quantas paginas a cena tem (3.0: 5, com chefes)
#define HOWTO_PAGES 5

// botao de interface: retangulo, rotulo e os estados visuais
typedef struct
{
    float x;
    float y;
    float w;
    float h;
    const char* label;
} UiButton;

// uma entrada: cabecalho, paginas de ate 3 linhas e o termo entre chaves
typedef struct
{
    const char* header;
    int pages;
    const char* lines[DIALOG_MAX_PAGES][3];
    bool portrait;          // retrato do Nanobo (anotacao)
    bool patient_portrait;  // retrato do paciente do caso (ficha dos casos)
} DialogEntry;

// abertura (#244): ficha do hospital e Anotacao 0, na caixa, com estado proprio
// fora da fila de cards; textos aprovados em 26/11, registrados em textos-do-jogo.md §1.1
#define OPENING_ENTRIES 2

// ui_kit.c
// desenho da interface: texto e arte em 1x ampliados por UI_SCALE (27/11)
void ui_text(ALLEGRO_COLOR color, float x, float y, int flags, const char* text);
int ui_text_width(const char* text);
int ui_line_height(void);
int ui_text_scaled_height(float scale);
void ui_bitmap(ALLEGRO_BITMAP* bitmap, float x, float y, int flags);
void ui_tinted_bitmap(ALLEGRO_BITMAP* bitmap, ALLEGRO_COLOR tint, float x, float y, int flags);
void ui_bitmap_region(ALLEGRO_BITMAP* bitmap, float sx, float sy, float sw, float sh,
    float x, float y, int flags);
void ui_tinted_bitmap_region(ALLEGRO_BITMAP* bitmap, ALLEGRO_COLOR tint,
    float sx, float sy, float sw, float sh, float x, float y, int flags);
int ui_bitmap_w(ALLEGRO_BITMAP* bitmap);
int ui_bitmap_h(ALLEGRO_BITMAP* bitmap);
float to_logical_x(float window_x);
float to_logical_y(float window_y);
void draw_panel(float x, float y, float w, float h, ALLEGRO_COLOR fill, ALLEGRO_COLOR border);
void draw_rule(float center_x, float y, float w, ALLEGRO_COLOR color);
// tampa de tecla desenhada no texto marcado ([tecla]); devolve o x depois dela
float ui_key_cap(float x, float y, const char* name, float alpha);
// mapa do orgao (02/12): miniatura real das salas, em cache por escala
int organ_map_width(int scale);
int organ_map_height(int scale);
void draw_organ_map(float x, float y, int scale, bool big);
void draw_room_icon(RoomType type, float cx, float cy, int size);
void organ_map_free(void);
void ui_text_scaled(ALLEGRO_COLOR color, float x, float y, int flags, const char* text, float scale);
int button_hit(const UiButton* button, float x, float y);
const UiButton* screen_buttons(int* count);
void draw_buttons(const UiButton* buttons, int count);
void ui_move_focus(int step);
void activate_button(int index);
extern DialogState card_dialog;
extern ConceptCard card_dialog_entry;
void dialog_open_entry(DialogState* d, const DialogEntry* e);
void sync_card_dialog();
void press_card_dialog();
void skip_card_dialog();
// diario do menu (D8f): painel com a lista das anotacoes lidas e a caixa de leitura
extern bool diary_panel_open;
void diary_panel_show(void);
void diary_panel_move(int step);
void diary_panel_enter(void);
void diary_panel_back(void);
void diary_panel_click(float lx, float ly);
void diary_panel_tick(float dt);
void draw_diary_panel(void);
ALLEGRO_COLOR faded_color(ALLEGRO_COLOR color, float alpha);
void draw_marked_text(float x, float y, ALLEGRO_COLOR base, const char* text);
int marked_text_width(const char* text);
void draw_marked_text_aligned(float x, float y, ALLEGRO_COLOR base, int flags, const char* text);
const char* seal_label(int k);
void draw_dialog(const DialogEntry* e, const DialogState* d);
void draw_concept_card();

// screens.c: retrato 64x64 do paciente do caso (arte em assets/sprites/retratos)
ALLEGRO_BITMAP* case_portrait(CaseId c);

// hud.c
void draw_stat(float x, float y, float right, const char* label, const char* value, ALLEGRO_COLOR color);
int scan_card_target(bool* from_cursor);
float scan_card_y(int target);
void draw_scan_card(int target, bool from_cursor, float card_y);
int far_card_target(void);
float far_card_y(int target);
void draw_far_card(int target, float card_y);
void draw_hud();
bool station_overlay_click(int button, float lx, float ly);
void station_overlay_release(void);

// roda de armas (02/12): anel de 145 px no meio da tela, com a zona morta a
// 22% do raio (o vetor do mouse so escolhe uma fatia depois dela)
#define WHEEL_RADIUS 145.0f
#define WHEEL_DEADZONE 0.22f
// desenho da roda: as fatias por tecla, a tecla destacada (0 sem destaque) e a
// linha do mecanismo quando ela entra nesta abertura
void draw_wheel(const Laser slots[WHEEL_SLOTS], int highlight);

// dialogue.c (3.0): zera a fala corrente ao trocar de orgao ou sair da fase
void barks_reset(void);

// screens.c
void draw_menu();
extern DialogState opening_dialog;
void start_opening(void);
void press_opening();
void draw_briefing();
void draw_pause();
void howto_return();
void howto_advance();
void draw_howto();

// screens.c: inventario (02/12), tela que pausa a fase e escolhe o item do F
void inventory_enter(void);
void draw_inventory(void);
void inventory_move(int drow, int dcol);
void inventory_hover(float lx, float ly);
void inventory_choose(void);
bool inventory_click(float lx, float ly);
void draw_results();
void draw_route();
void draw_victory();
void draw_game_over();

// screens.c 3.0: casos, opcoes, fichario, continuar e o painel de recordes
void cases_enter(void);
void draw_cases(void);
void case_open(CaseId c);

void options_enter(void);
void draw_options(void);
void options_move(int step);
void options_adjust(int step);
bool options_click(float x, float y);
void options_leave(void);

void codex_enter(void);
void draw_codex(void);
void codex_move(int step);
void codex_tab(int step);
void codex_press(void);
void codex_back(void);
bool codex_click(float x, float y);
// rolagem do texto da ficha (02/12): pgup/pgdn e a roda sobre o painel da
// direita; a lista continua nas setas. pages > 0 desce
void codex_scroll(int pages);

void continue_enter(void);
void continue_tick(float dt);
void draw_continue(void);
void continue_press(void);
void continue_decline(void);

void results_enter(void);

// ficha do chefe nos resultados (02/12): ela abre antes da conversa da medica
bool results_boss_sheet_open(void);
void results_boss_sheet_dismiss(void);

void ranking_panel_show(void);
void ranking_panel_move(int step);
void ranking_panel_close(void);
bool ranking_panel_click(float x, float y);

// codex.c (3.0): textos do fichario por agente (4 tiers) e por arma; a Task 14
// escreve os textos, a Task 4 desenha as abas. NULL quando nao existe
int codex_agent_count(void);
const char* codex_agent_name(int i);
const char* codex_agent_text(const char* agent_name, int tier);
const char* codex_weapon_text(Laser laser);

#endif
