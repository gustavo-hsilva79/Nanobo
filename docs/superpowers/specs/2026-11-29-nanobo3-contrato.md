# Nanobô 3.0: contract (Task 1, 30/11/2026)

Every later task codes against this file. A signature changes only through the coordinator. The authority behind it is `2026-11-29-nanobo3-design.md` (the spec) and the Task 1 section of `docs/superpowers/plans/2026-11-29-nanobo3.md`. The headers in `src/` are the source of truth; this file copies them so an agent can read only this.

**State after Task 1:** every new function is a stub that compiles and returns a neutral value (`false`, `0`, `-1`, `NULL`, `""`, `EFFECT_NONE`, `RANK_C`). The exceptions with real behaviour: `level_tile_kind` (the full legend), `options_load` (puts the defaults), `combo_multiplier` (1), `continues_left` (`CONTINUES_MAX`) and `case_unlocked` (cases 1–3 open, TB closed: the state with no progress file).

## 0. Transitional rules (until the owning tasks land)

| What | Now | Who changes it |
|---|---|---|
| `PHASE_COUNT` | 7, but `phase_count()` returns `ROUTE_PHASES` (3, a `#define` in `gameplay.c`); the route, `has_next_phase` and `phase_position` use `ROUTE_PHASES`, so the match still ends after phase 3 | Tasks 4/10 (case flow) |
| `phases[3..6]` | placeholder: 1 `SPECIES_CELL` member ("Célula do paciente") and 1 encounter with 1 `ROLE_CELL` slot; new fields already filled | Task 11 |
| `room_files` / `room_count` | `NULL` / 0 in all 7 phases | Task 2 (`sangue_1..6`), Tasks 10/11 |
| `WORLD_W/H` | 2560×960 as specified; the 2.x strip world lives on as `LEGACY_WORLD_W` 1920 / `LEGACY_WORLD_H` 512 (`entities.h`), used by `gameplay.c` (clamps, camera, projectile bounds, spawn clamps), `DESTINATION_X/Y` in `gameplay.h` and `dungeon.c` | Task 2 (switches to the rooms of `level.c` and removes `LEGACY_*`) |
| `point_in_solid`, `circle_hits_solid`, `push_out_of_solids` | declared in both `gameplay.h` and `level.h` (compatible duplicate declarations), **defined in `dungeon.c`**; `level.c` does not define them | Task 2 moves the definitions to `level.c`, deletes `dungeon.c` and the `gameplay.h` copies |
| new scenes | `GAME_SCENE_CASES/OPTIONS/CODEX/CONTINUE` exist in `scenes.h` (after `ROUTE`, before `EXIT`); `game_set_scene` still ignores anything after `ROUTE` | Task 4 |
| barks | `bark_emit`, `bark_take`, `bark_reset_organ`, `conversation_request`, `conversation_take` are stubs at the end of `gameplay.c` | Task 5 |
| `phases[1].tools` | only `{ LASER_NEUTRALIZE }`: `LASER_LYSE` is the organ item (`item_laser`), per spec §6.1. **Task 6 must keep `item_laser` usable while `level_room_count() == 0`** (the legacy strip world has no pedestal), or phase 2 (infected cells need Lyse) can't be won. Same for every organ whose item is the only cure | Task 6 |

## 1.1 `entities.h` (additions)

```c
#define MAX_AGENTS 24  // so a sala atual (spec §5.2)
#define PHASE_COUNT 7  // orgaos: 0 sangue, 1 vias, 2 pulmao, 3 intestino, 4 malaria, 5 chagas, 6 tb
#define WORLD_W 2560   // grade de ate 4x3 salas de 640x320
#define WORLD_H 960
#define LEGACY_WORLD_W 1920   // mundo de faixas do 2.x, ate a Task 2
#define LEGACY_WORLD_H 512
#define ENCOUNTER_SLOTS 4     // era 3

// Species (ids estaveis, no fim):
//   SPECIES_MICROBIOTA = 7, SPECIES_MACROPHAGE = 8, SPECIES_CDIFF = 9,
//   SPECIES_CDIFF_SPORE = 10, SPECIES_PLASMODIUM = 11, SPECIES_TRYPANOSOMA = 12,
//   SPECIES_MYCOBACTERIUM = 13
// Laser: LASER_SCALPEL = 6, LASER_NARROW = 7, LASER_SCHIZONTICIDE = 8,
//   LASER_RADICAL = 9, LASER_TRYPANOCIDE = 10, LASER_COMBINED = 11
//   (o Ataque T continua LASER_LYSE)
#define LASER_NONE ((Laser)-1)   // item_laser de orgao sem arma nova

typedef enum { STAGE_FREE = 0, STAGE_HIDDEN = 1, STAGE_DORMANT = 2, STAGE_BURSTING = 3 } AgentStage;
typedef enum { CASE_LEO, CASE_MALARIA, CASE_CHAGAS, CASE_TB, CASE_COUNT } CaseId;
typedef enum { ITEM_NONE, ITEM_SCALPEL, ITEM_T_ATTACK, ITEM_PERFORATE, ITEM_NARROW,
               ITEM_RADICAL, ITEM_ZIEHL } OrganItem;
typedef enum { BOSS_VEGETATION, BOSS_SYNCYTIUM, BOSS_ASPERGILLUS, BOSS_PSEUDOMEMBRANE,
               BOSS_SCHIZONT, BOSS_AMASTIGOTE_NEST, BOSS_GRANULOMA, BOSS_COUNT } BossKind;

// Agent ganha, no fim: int stage; float stage_timer; bool ally; int doses_needed; int doses_taken;
// Role ganha, no fim: ROLE_ALLY, ROLE_HOST_PARASITE, ROLE_PARASITE_FREE,
//   ROLE_SPORE_DORMANT, ROLE_MACROPHAGE; ROLE_COUNT 11

// Phase ganha, depois de encounter_count (inicializadores posicionais):
    const char* key;                 // "leo_sangue", prefixo das salas e do atlas
    CaseId case_id;
    const char* const* room_files;   // "assets/salas/leo/sangue_1.txt", ...
    int room_count;
    Laser tools[3]; int tool_count;  // teclas 1..3 antes do item
    OrganItem item; Laser item_laser; // arma que o item libera (LASER_SCALPEL...), ou LASER_NONE
    BossKind boss;
    const char* tileset;             // "assets/sprites/tiles/leo_sangue.png"
    int music;                       // 0 menu, 1 leo, 2 malaria, 3 chagas, 4 tb, 5 chefe

typedef struct { const char* key; const char* patient; int age; const char* city;
                 int organ_first; int organ_count; } CaseInfo;
extern const CaseInfo cases[CASE_COUNT];
```

**`phases[]` as filled by Task 1** (spec §6.1):

| i | title | key | case | tools (keys 1..3) | item | item_laser | boss | music |
|---|---|---|---|---|---|---|---|---|
| 0 | Fase 1 | `leo_sangue` | LEO | GRAM_POSITIVE, GRAM_NEGATIVE, RESERVE | SCALPEL | SCALPEL | VEGETATION | 1 |
| 1 | Fase 2 | `leo_vias` | LEO | NEUTRALIZE | T_ATTACK | LYSE | SYNCYTIUM | 1 |
| 2 | Fase 3 | `leo_pulmao` | LEO | GRAM_POSITIVE | PERFORATE | PERFORATE | ASPERGILLUS | 1 |
| 3 | Fase 4 | `leo_intestino` | LEO | GRAM_POSITIVE | NARROW | NARROW | PSEUDOMEMBRANE | 1 |
| 4 | Fase 5 | `malaria` | MALARIA | SCHIZONTICIDE | RADICAL | RADICAL | SCHIZONT | 2 |
| 5 | Fase 6 | `chagas` | CHAGAS | TRYPANOCIDE | T_ATTACK | LYSE | AMASTIGOTE_NEST | 3 |
| 6 | Fase 7 | `tb` | TB | GRAM_POSITIVE, GRAM_NEGATIVE | ZIEHL | COMBINED | GRANULOMA | 4 |

`tileset` is `assets/sprites/tiles/<key>.png`. Phases 0–2 keep their members, currents and encounters; `select_tool` still uses the old per-phase mapping until Task 6 reads `tools`. Note that `phases[1].tools` drops `LASER_LYSE` (it is the organ item now): the current game does not read `tools` yet, so phase 2 still plays with both keys.

**`cases[]`:**

| CaseId | key | patient | age | city | organ_first | organ_count |
|---|---|---|---|---|---|---|
| CASE_LEO | `leo` | Léo Martins Ferreira | 16 | `""` (not in the spec) | 0 | 4 |
| CASE_MALARIA | `malaria` | Paciente 2 | 15 | comunidade ribeirinha do Amazonas | 4 | 1 |
| CASE_CHAGAS | `chagas` | Paciente 3 | 17 | interior do Pará | 5 | 1 |
| CASE_TB | `tb` | Paciente 4 | 18 | São Paulo | 6 | 1 |

Task 14 names patients 2–4.

## 1.2 `src/gameplay/level.h`

```c
#define TILE 16
#define ROOM_COLS 40
#define ROOM_ROWS 20
#define ROOM_PX_W 640
#define ROOM_PX_H 320
#define LEVEL_GRID_W 4
#define LEVEL_GRID_H 3
#define LEVEL_MAX_ROOMS 8
#define ROOM_TRANSITION_TIME 0.35f

typedef enum { ROOM_ENTRY, ROOM_COMBAT, ROOM_PUZZLE, ROOM_ITEM, ROOM_REST, ROOM_REWARD, ROOM_BOSS } RoomType;
typedef enum { TILE_FLOOR, TILE_WALL, TILE_DOOR, TILE_VALVE, TILE_CURRENT, TILE_CUTTABLE,
               TILE_MUCUS, TILE_VESSEL, TILE_PEDESTAL, TILE_REST, TILE_STATION, TILE_EXIT,
               TILE_CELL_ANCHOR, TILE_ALLY_ANCHOR, TILE_BOSS_ANCHOR, TILE_START, TILE_ENCOUNTER } TileKind;

typedef struct
{
    char name[32];
    int gx, gy;                         // posicao na grade do orgao
    RoomType type;
    float target_time;                  // alvo: (s) do cabecalho
    int puzzle;                         // PuzzleKind (puzzle.h); PUZZLE_NONE sem puzzle
    float current_vx, current_vy;       // corrente: <dir> <velocidade>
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
TileKind level_tile_at(float wx, float wy);
bool point_in_solid(float x, float y);               // definidos em dungeon.c ate a Task 2
bool circle_hits_solid(float x, float y, float r);
void push_out_of_solids(float* x, float* y, float r);
bool level_room_locked(int room);
bool level_room_contained(int room);
bool level_room_visited(int room);
void level_set_puzzle_solved(int room);
bool level_door_open(int room, int row, int col);
bool level_valve_open(int room, int row, int col);   // ritmo heart_period(patient_vitals)
void level_cut(int room, int row, int col);          // TILE_CUTTABLE vira chao (Bisturi)
void level_update(float dt);                         // trava, portas, deteccao de saida -> transicao
bool level_transition_active(void);
float level_transition_progress(void);               // 0..1
int level_transition_from(void);
int level_transition_to(void);
bool level_exit_open(void);                          // TILE_EXIT abre quando o chefe cai
bool level_player_on_exit(void);
```

Test hooks (contract, no file I/O):

```c
bool level_load_rooms_from_text(const char* const* texts, int n); // parse + instala n salas como o orgao atual; false se alguma falha
void level_set_current_room(int room);                            // troca a sala atual sem transicao
```

`level.h` includes `entities.h`, not `gameplay.h`. Note `level_wall_mask` returns 0..15 and is the atlas column of row 0.

**Added by Task 2 (aprovado pelo coordenador):**

```c
void level_contain_room(int room);                 // QA/chefe: a sala cai contida sem esperar o relogio
void room_agents_restore(const Agent* saved, int count, int initial); // gameplay.h: guarda/restaura a sala
void gameplay_sfx(SfxEvent kind);                  // gameplay.h: evento de audio sem Allegro (porta/transicao)
int threats_neutralized(void);                     // gameplay.h: abates do orgao para o HUD (kills/total)
```

Task 2 also removed `phases[].currents`/`current_count` and the `Current` type: a correnteza agora vem do cabecalho `corrente:` e dos tiles `~` da sala.

### Room file grammar

- One UTF-8 file per room, `assets/salas/<caso>/<orgao>_<n>.txt`. **File names use the short organ name**, not `phases[].key`: `assets/salas/leo/sangue_<n>.txt`, `leo/vias_<n>.txt`, `leo/pulmao_<n>.txt`, `leo/intestino_<n>.txt`, `assets/salas/malaria/malaria_<n>.txt`, `assets/salas/chagas/chagas_<n>.txt`, `assets/salas/tb/tb_<n>.txt`. `phases[].room_files` lists these paths (filled by Tasks 2/10/11). Conversation ids and the atlas use `phases[].key` (`leo_sangue`, …).
- Header lines `chave: valor`. Keys: `sala`, `grade`, `tipo`, `alvo`, `encontros`, `corrente`, `puzzle`. `#` starts a comment in the header.
  - `sala: leo_sangue_2` (≤ 31 chars, goes to `RoomDef.name`)
  - `grade: 1 0` (gx gy, inside 4×3)
  - `tipo: entrada|combate|puzzle|item|posto|recompensa|chefe` → `ROOM_ENTRY|COMBAT|PUZZLE|ITEM|REST|REWARD|BOSS`
  - `alvo: 45` (target time in s)
  - `encontros: 1=A 2=B` (anchor digit = encounter model `A`=0, `B`=1… of `phases[organ].encounters`; unused anchors are -1)
  - `corrente: > 40` (direction `>`, `<`, `v`, `^` and speed in px/s for the `~` cells)
  - `puzzle: gram|zn|escondidas|hifa|plasmideo|ciclo|interceptar` → `PUZZLE_GRAM|ZN|HIDDEN|HYPHA|PLASMID|CYCLE|INTERCEPT`
- Then a line `---`, then **exactly 20 lines of 40 characters**. Fewer lines, a wider line or an unknown character fail the parse with a clear message in `err` (Task 2 tests: "linhas", "caractere").

**Legend** (`level_tile_kind`):

| Char | Meaning | TileKind |
|---|---|---|
| `#` | wall | TILE_WALL |
| `.` | floor | TILE_FLOOR |
| `D` | door | TILE_DOOR |
| `V` | valve | TILE_VALVE |
| `~` | current | TILE_CURRENT |
| `C` | cuttable | TILE_CUTTABLE |
| `m` | mucus | TILE_MUCUS |
| `v` | vessel | TILE_VESSEL |
| `P` | pedestal | TILE_PEDESTAL |
| `H` | rest station | TILE_REST |
| `S` | lab station | TILE_STATION |
| `X` | exit | TILE_EXIT |
| `c` | patient cell | TILE_CELL_ANCHOR |
| `a` | ally | TILE_ALLY_ANCHOR |
| `B` | boss | TILE_BOSS_ANCHOR |
| `@` | start | TILE_START |
| `0`–`9` | encounter anchor | TILE_ENCOUNTER |

Any other character returns `TILE_FLOOR` from `level_tile_kind`; the parser must reject it.

## 1.3 `src/gameplay/items.h`

```c
typedef enum { PICKUP_REPAIR, PICKUP_SERUM, PICKUP_RESERVE, PICKUP_PULSE, PICKUP_ORGAN_ITEM } PickupKind;
#define MAX_PICKUPS 8
#define REPAIR_AMOUNT 30.0f
#define SERUM_AMOUNT 10.0f
#define PULSE_CHARGES 1
typedef struct { bool active; PickupKind kind; float x, y; } Pickup;
extern Pickup pickups[MAX_PICKUPS];

typedef enum { EFFECT_NONE, EFFECT_DOSE, EFFECT_KILL, EFFECT_CUT } ShotEffect;
ShotEffect laser_effect(Laser laser, Species species, int stage, bool resistant); // pura, tabela em dados

void items_reset_case(void);
void items_start_organ(int organ);        // Reserva 2, Pulso 1, item do orgao ainda nao pego
void items_update(float dt);              // coleta por contato (raio do nanobo + 10)
int spawn_pickup(PickupKind kind, float x, float y);
bool has_organ_item(void);                // o item do orgao atual ja foi pego
bool case_has_item(OrganItem item);       // pego em algum orgao do caso (Bisturi vale no pulmao)
int pulse_charges(void);
bool use_pulse(void);                     // tecla Q: destroi enemy_shots e empurra agentes da sala
void items_room_cleared(int room);        // drop com piedade: 15% + 15% por sala sem drop, teto 80%
```

## 1.4 `src/gameplay/score.h`

```c
#define COMBO_MAX 4
#define CONTINUES_MAX 3
typedef enum { RANK_C, RANK_B, RANK_A, RANK_S } Rank;
void score_reset_case(void);
void score_start_organ(void);
void combo_register(bool correct);        // arma certa no primeiro tiro sobe; erro zera
int combo_multiplier(void);               // 1..COMBO_MAX
int score_add_kill(int base);             // aplica o multiplicador e soma; devolve o que somou
int room_bonus(float elapsed, float target, bool took_damage); // 20 se elapsed<=target, +10 sem dano
Rank organ_rank(int organ_score, float organ_time, float vitals, int errors); // limites: secao 1.9
int continues_left(void);
bool use_continue(void);                  // false quando acabou; corta a pontuacao pela metade
```

## 1.5 `src/gameplay/boss.h`

```c
typedef struct
{
    BossKind kind;
    bool active, defeated;
    float x, y, radius;
    float hp, hp_max;
    int phase;                // 0..2
    float timer, windup;      // windup > 0: aviso visivel (0,6..1,0 s)
    int attack;               // ataque em preparo, por chefe
    int scanned_layers;       // 0 sem leitura: dano pela metade ate a 1a camada
    float hurt_flash;
} Boss;
extern Boss boss;
void boss_start(BossKind kind, float x, float y);
void boss_update(float dt);
bool boss_hit(Laser laser, float x, float y);     // true consome o tiro
bool boss_scan(float x, float y);                 // true se o cursor esta no chefe
bool boss_active(void);
bool boss_defeated(void);
const char* boss_name(BossKind kind);             // "Vegetação da endocardite" etc. (stub: "")
float boss_hp_fraction(void);
void boss_reset(void);
```

Drawing in `src/render/boss_draw.c` (Task 7, a new `ClCompile`): `void draw_boss(void);` is **already declared** in `render.h`.

## 1.6 `src/gameplay/puzzle.h`

```c
typedef enum { PUZZLE_NONE, PUZZLE_GRAM, PUZZLE_ZN, PUZZLE_HIDDEN, PUZZLE_HYPHA,
               PUZZLE_PLASMID, PUZZLE_CYCLE, PUZZLE_INTERCEPT } PuzzleKind;
void puzzle_start(int room, PuzzleKind kind);
void puzzle_update(float dt);
bool puzzle_solved(void);
void puzzle_reset(void);
// estacao de coloracao (gram e zn): sobreposicao de 4 passos
bool station_active(void);
int station_step(void);                   // 0..3
void station_press(int reagent);          // ordem certa avanca; errada recomeca
void station_hold_decolor(bool held);     // segurar o alcool; > 1,5 s descolore demais
bool station_overdone(void);              // resultado errado: Gram+ parece Gram-
```

## 1.7 Barks and conversations

In `src/gameplay/gameplay.h` (stubs at the end of `gameplay.c`, Task 5 implements; gameplay emits without Allegro):

```c
typedef enum { BARK_NONE, BARK_WRONG_WEAPON, BARK_LOW_VITALS, BARK_ENDOTOXIN, BARK_ROOM_LOCKED,
               BARK_ROOM_CLEARED, BARK_RESISTANT, BARK_BIOFILM, BARK_NO_EFFECT, BARK_ITEM,
               BARK_BOSS_PHASE, BARK_ALLY_HIT, BARK_HYPNOZOITE_LEFT, BARK_CHRONIC, BARK_TB_STOPPED,
               BARK_COMBO, BARK_CARD, BARK_COUNT } BarkId;
void bark_emit(BarkId id);
BarkId bark_take(void);     // fila de 4; a ui consome
void bark_reset_organ(void); // no inicio de cada orgao: zera a fila e o teto de repeticao (2 por id)
void conversation_request(const char* id);   // pedida pelo jogo; a ui toca na proxima transicao
const char* conversation_take(void);
```

`src/ui/dialogue.h` (includes `gameplay.h`):

```c
typedef enum { SPEAKER_NANOBO, SPEAKER_DOCTOR, SPEAKER_PATIENT } Speaker;
typedef struct { Speaker speaker; const char* text; } DialogueLine;
typedef struct { const char* id; int count; const DialogueLine* lines; } Conversation;
const Conversation* conversation_find(const char* id);   // NULL se nao existe
const char* bark_text(BarkId id, int variant);            // NULL se nao existe
void conversation_open(const char* id);
bool conversation_open_now(void);
void conversation_press(void);
void conversation_skip(void);
void conversation_tick(float dt);
void draw_conversation(void);
void barks_tick(float dt);
void draw_barks(void);
```

`conversation_find` and `bark_text` live in `src/ui/dialogue_texts.c` (the data file); the rest in `src/ui/dialogue.c`.

**Conversation ids** (Task 14 writes the texts; a missing id is a no-op): `abertura_<caso>`; per organ `entrada_<orgao>`, `item_<orgao>`, `chefe_<orgao>_inicio`, `chefe_<orgao>_fim`, `hospital_<orgao>`; per former concept card `anotacao_<cc>`; case endings `alta_<caso>`, `gameover_<caso>`. `<caso>` is `cases[].key`, `<orgao>` is `phases[].key`.

## 1.8 Codex, progress and options

In `gameplay.h`, defined in `src/gameplay/diary.c` (stubs; Task 4 implements):

```c
void codex_note(const char* agent_name, int tier);   // tier 1..4
int codex_tier(const char* agent_name);
void codex_hear(const char* conversation_id);
bool codex_heard(const char* conversation_id);
bool case_unlocked(CaseId c);                         // TB so com 1..3 vencidos
void case_mark_won(CaseId c);
bool progress_save(void);
void progress_load(void);
void qa_unlock_all(void);                              // Debug: libera sem gravar
```

- `nanobo_diario.txt` v2: `NANOBO-DIARIO 2`, then lines `S <tier> <nome>` and `C <id>`. It reads v1 (card numbers turn into `C anotacao_<n>`).
- `nanobo_progresso.txt`: `NANOBO-PROGRESSO 1`, then `V <caso>`.

Also in `gameplay.h`, defined in `ranking.c` (stub): `void ranking_select_case(CaseId c);` switches the path to `nanobo_ranking_<leo|malaria|chagas|tb>.txt` and reloads.

`src/core/options.h` (no Allegro):

```c
typedef struct { int music_volume; int sfx_volume; bool fullscreen; bool reduced_shake; int text_speed; } Options;
extern Options options;   // padrao: 80, 80, false, false, 1 (0 lenta, 1 normal, 2 rapida)
void options_set_path(const char* path);
void options_load(void);  // arquivo ausente ou corrompido -> padrao
bool options_save(void);
```

File: `nanobo_opcoes.txt`, format `NANOBO-OPCOES 1`, then `chave valor` lines.

**Codex texts** (`src/ui/codex.c`, declared in `src/ui/ui.h`; added by Task 1 because the brief named the file but no API):

```c
int codex_agent_count(void);
const char* codex_agent_name(int i);
const char* codex_agent_text(const char* agent_name, int tier);  // NULL quando nao existe
const char* codex_weapon_text(Laser laser);
```

**Tiles** (`src/render/tiles.h`, Task 2): `void tiles_load(int organ); void tiles_free(void); void tiles_draw_room(int room, float ox, float oy);`

**Scenes** (`src/scenes/scenes.h`): `GAME_SCENE_CASES`, `GAME_SCENE_OPTIONS`, `GAME_SCENE_CODEX`, `GAME_SCENE_CONTINUE`, in this order, after `GAME_SCENE_ROUTE` and before `GAME_SCENE_EXIT`.

## 1.9 Values pinned by the spec

| What | Value |
|---|---|
| Continues | 3 |
| Score on continue | halved |
| Vitals after continue | floor of 60 |
| Combo | ×1 to ×4 |
| Room bonus | +20 within the target time, +10 with no damage |
| Repair | +30 integrity |
| Serum | +10 vitals |
| Reserve | 2 charges per organ |
| Pulse | 1 charge per organ |
| Transition | 0.35 s |
| Boss attack warning | 0.6–1.0 s |
| Rooms per organ | Léo: 5 + boss; other cases: 6 + boss; plus an optional side room |
| Organ item | in room 2 |
| Initial rank thresholds | S ≥ 90% of the organ's max points and time ≤ 1.0× the sum of target times; A ≥ 70%; B ≥ 45%; C otherwise (recalibrated in the playtests) |

## 1.10 Asset list

**Tile atlas per organ:** `assets/sprites/tiles/<key>.png`, 256×256, 16×16 tiles (16 columns × 16 rows; only rows 0–3 are used).

| Row | Columns |
|---|---|
| 0 | 16 walls; column = `level_wall_mask` (N=1, E=2, S=4, W=8: neighbour is wall or edge) |
| 1 | 8 floor variants (columns 0–7), picked by `(row*31+col*17)%8` |
| 2 | 0 closed door, 1 open door, 2 closed valve, 3 open valve, 4 cuttable, 5 mucus, 6 vessel, 7 pedestal, 8 rest station, 9 lab station, 10 closed exit, 11 open exit |
| 3 | current arrows: 0–1 right, 2–3 left, 4–5 down, 6–7 up (2 frames each) |

Keys (7 atlases): `leo_sangue`, `leo_vias`, `leo_pulmao`, `leo_intestino`, `malaria`, `chagas`, `tb`.

**Bosses:** `assets/sprites/chefes/<kind>.png`, 2 frames side by side, each 96×96 (so 192×96); the granuloma 128×128 frames (256×128). File names by `BossKind`: `vegetacao`, `sincicio`, `aspergillus`, `pseudomembrana`, `esquizonte`, `ninho_amastigota`, `granuloma` (provisional names, Task 13 may confirm; the code takes them from one table).

**New species** (`assets/sprites/<nome>.png`, 32×32, 2 variants `_a/_b`):
- `microbiota_a/b`, `macrofago_a/b`, `cdiff_a/b`, `esporo_cdiff`;
- `plasmodio_a/b` (free merozoite, 16×16) and `hemacia_infectada`;
- `tripanossomo_a/b`, `ninho_amastigota`, `micobacteria_a/b`.

**Portraits** (`assets/sprites/retratos/`, 64×64 each): `medica`, `nanobo`, `leo`, `paciente2`, `paciente3`, `paciente4`.

**Icons** (16×16 each, `assets/sprites/`): `icone_bisturi`, `icone_pulso`, `icone_espectro`, `icone_esquizonticida`, `icone_cura_radical`, `icone_tripanocida`, `icone_combinado`, `icone_ziehl`, `icone_reparo`, `icone_soro`.

**Font:** `assets/fonts/nanobo_fonte.png` (layout in Task 3).

**Big props:** `assets/sprites/aderecos/<key>_<n>.png`, up to 4 per organ, ≤ 128×128.

**Audio:**
- music `assets/audio/music/menu.wav`, `leo.wav`, `malaria.wav`, `chagas.wav`, `tb.wav`, `chefe.wav` (22050 Hz mono 16-bit, 30–60 s loop; index = `Phase.music`: 0 menu, 1 leo, 2 malaria, 3 chagas, 4 tb, 5 chefe);
- SFX `assets/audio/sfx/porta.wav`, `transicao.wav`, `item.wav`, `aviso.wav`, `chefe_morte.wav`, `combo.wav`, `carimbo.wav`, `bip.wav`.

**Rooms:** `assets/salas/<caso>/<orgao>_<n>.txt` (grammar in 1.2).

## Tests

Outside the repository, `../Nanobo-testes/t3/`:

```bash
NANOBO_SRC=/c/nanobo-wt/t2 bash "/c/Users/GIGABYTE/OneDrive - SENAC - SP/SENAC/Projetos/2° Semestre/Projeto Integrador/Nanobo-testes/t3/build_tests.sh" level
```

- Areas: `contrato` (Task 1 values, in `harness_main.c`), `level` (T2), `items`/`score` (T6), `boss` (T7), `puzzle` (T9), `progress` (T4), `barks` (T5); no area = all.
- The `contrato` area enforces, for all 7 phases, `phases[i].boss == i`, `count >= 1` and `encounter_count >= 1` (Task 11 must keep it).
- `build_tests.sh` also copies `<tree>/assets/salas` (when it exists) next to `t3.exe`, so `level_load_organ` reads rooms by the same relative path as the game; `ui/` and `render/` are not compiled, so dialogue/codex texts are not tested there. Each task edits only its own `t_<area>.c` (`void run_<area>_tests(void)`), with `CHECK(cond)` or `CHECK_NAMED("nome", cond)` from `t3.h`.
- The build compiles every `.c` in `src/gameplay`, `src/entities` and `src/core` of the given tree (no `ui/`, no `render/`), so a new gameplay file is picked up without editing the script.
- The old harness: `NANOBO_SRC=<tree> TMPDIR="$TEMP" bash ../Nanobo-testes/build_harness.sh` (same globbing; builds in `$TMPDIR/nanobo-harness-<tree name>` so parallel worktrees don't collide; 701 tests on 30/11).
