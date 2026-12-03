#ifndef NANOBO_LEVEL_H
#define NANOBO_LEVEL_H

// salas de texto em tiles do 3.0 (contrato, 29/11): grade do orgao, colisao,
// trava, portas e transicao. sem Allegro; o desenho mora em render/tiles.c
#include <stdbool.h>

#include "../entities/entities.h"

#define TILE 16
#define ROOM_COLS 40
#define ROOM_ROWS 20
#define ROOM_PX_W 640
#define ROOM_PX_H 320
#define LEVEL_GRID_W 4
#define LEVEL_GRID_H 3
#define LEVEL_MAX_ROOMS 8
#define ROOM_TRANSITION_TIME 0.35f

// calma ao entrar na sala (02/12): nenhum inimigo acorda nem ataca nos
// primeiros 2 s, para o jogador ver o mapa e ler o aviso da sala
#define ROOM_CALM_TIME 2.0f

// entrada da sala do chefe: o nanobo entra fundo (nao nasce na porta nem sob a
// faixa de cima, onde ficam a barra de vida e o cartao de entrada), QA de 01/12
#define BOSS_ENTRY_DEPTH 140.0f
#define BOSS_ENTRY_TOP 112.0f

typedef enum { ROOM_ENTRY, ROOM_COMBAT, ROOM_PUZZLE, ROOM_ITEM, ROOM_REST, ROOM_REWARD, ROOM_BOSS } RoomType;
typedef enum { TILE_FLOOR, TILE_WALL, TILE_DOOR, TILE_VALVE, TILE_CUTTABLE,
               TILE_MUCUS, TILE_VESSEL, TILE_PEDESTAL, TILE_REST, TILE_STATION, TILE_EXAM,
               TILE_EXIT, TILE_CELL_ANCHOR, TILE_ALLY_ANCHOR, TILE_BOSS_ANCHOR, TILE_START,
               TILE_ENCOUNTER } TileKind;

typedef struct
{
    char name[32];
    int gx, gy;                         // posicao na grade do orgao
    RoomType type;
    float target_time;                  // alvo: (s) do cabecalho
    int puzzle;                         // PuzzleKind (puzzle.h); PUZZLE_NONE sem puzzle
    int fever;                          // cabecalho "febre: sim" (02/12): ritmo acelerado
    char notice[96];                    // cabecalho "aviso: ..." mostrado ao entrar (02/12)
    float flow_dx, flow_dy;             // fluxo: <dir> (unitario); 0 usa a proxima sala
    int encounter_of_anchor[10];        // encontros: 1=A 2=B -> indice 0.. do modelo; -1 sem
    char grid[ROOM_ROWS][ROOM_COLS + 1];
} RoomDef;

bool level_parse_room(const char* text, RoomDef* out, char* err, int err_len); // pura
TileKind level_tile_kind(char c);                    // legenda da spec §5.3; desconhecido -> TILE_FLOOR e parse falha
int level_wall_mask(const RoomDef* r, int row, int col); // N=1 E=2 S=4 O=8: vizinho e parede ou borda
bool level_load_organ(int organ);                    // le phases[organ].room_files; false com mensagem
void level_unload(void);
int level_room_count(void);
const RoomDef* level_room(int i);
int level_current_room(void);
int level_room_at(float wx, float wy);               // -1 fora de sala
float level_room_origin_x(int room);                 // gx * ROOM_PX_W
float level_room_origin_y(int room);
// sentido do fluxo da sala, unitario; sem "fluxo:" herda a proxima sala do orgao
void level_room_flow(int room, float* dx, float* dy);
TileKind level_tile_at(float wx, float wy);
// colisao pela grade da sala: ponto, circulo e o empurrao para fora dos solidos
bool point_in_solid(float x, float y);
bool circle_hits_solid(float x, float y, float r);
// o circulo encosta numa porta fechada da sala: o jato do chefe nao empurra
// o nanobo para dentro dela (02/12)
bool level_circle_hits_closed_door(float x, float y, float r);
void push_out_of_solids(float* x, float* y, float r);
// rede de seguranca do nanobo: centro em parede ou fora da sala atual vai para
// o chao livre mais perto (nunca o canto, que e parede)
void level_keep_player_in_room(void);
bool level_room_locked(int room);
bool level_room_contained(int room);
bool level_room_solved(int room);                    // puzzle da sala ja resolvido (02/12)
bool level_room_visited(int room);
void level_set_puzzle_solved(int room);
const char* level_puzzle_instruction(int room);   // NULL fora de sala de puzzle
void level_contain_room(int room);                    // QA: a sala cai contida
bool level_door_open(int room, int row, int col);
bool level_valve_open(int room, int row, int col);   // ritmo heart_period(patient_vitals)
bool level_room_has_valve(int room);                 // a sala tem A, S ou V (cuspide do chefe)
void level_cut(int room, int row, int col);          // TILE_CUTTABLE vira chao (Bisturi)
void level_update(float dt);                         // trava, portas, deteccao de saida -> transicao
bool level_transition_active(void);
float level_transition_progress(void);               // 0..1
int level_transition_from(void);
int level_transition_to(void);
bool level_exit_open(void);                          // TILE_EXIT abre quando o chefe cai
bool level_player_on_exit(void);
// calma ao entrar na sala: true nos primeiros ROOM_CALM_TIME depois de entrar
bool level_room_calm(void);
// QA: a calma da entrada termina agora (teste que precisa do alerta imediato)
void level_clear_room_calm(void);

// coluna do tipo de sala na folha icones_mapa.png (03/12): entrada 0, desafio
// 1, descanso 2, item 3, chefe 4, recompensa 5; -1 sem icone. pura, para o
// minimapa e o mapa da pausa
int map_icon_column(RoomType type);

// ganchos de teste (contrato): instala n salas a partir do texto, como o orgao
// atual, sem ler arquivo; false se alguma nao passa no parse. e troca a sala
// atual sem transicao
bool level_load_rooms_from_text(const char* const* texts, int n);
void level_set_current_room(int room);

#endif
