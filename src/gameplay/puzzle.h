#ifndef NANOBO_PUZZLE_H
#define NANOBO_PUZZLE_H

// puzzle da sala do orgao (contrato do 3.0, 29/11) e a estacao de coloracao
#include <stdbool.h>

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

// consultas e ganchos do 3.0 (Task 9): a interface e as regras de gameplay
// usam estas funcoes sem conhecer o estado interno do puzzle
bool station_available(void);             // a sala atual pede coloracao e nao foi resolvida
void station_open(void);                  // abre a sobreposicao (tecla E no tile S)
void station_close(void);                 // fecha sem resolver
bool station_tile_center(float* x, float* y); // centro do 'S' da sala atual
bool station_player_near(void);           // no 'S', no tile a frente ou a 1,5 tile do S
bool station_is_zn(void);                 // a estacao e Ziehl-Neelsen (nao Gram)
float station_hold_progress(void);        // 0..1 do alcool segurado, para a barra
bool puzzle_is(PuzzleKind kind);          // o puzzle ativo e deste tipo
int puzzle_hidden_charges(void);          // cargas do Ataque T na sala escondida; -1 fora
float puzzle_cycle_progress(void);        // 0..1 do ciclo de 8 s; -1 fora do ciclo
float puzzle_cycle_warning(void);         // 0..1 nos ultimos 2 s, para o termometro
int puzzle_pilus_count(void);             // pares ligados pelo pilus; 0 sem plasmideo
bool puzzle_pilus_pair(int i, float* x1, float* y1, float* x2, float* y2);
float puzzle_pilus_left(void);            // segundos ate a resistencia passar; 0 sem pilus
int puzzle_nest_count(void);              // ninhos vivos no interceptar; -1 fora
bool puzzle_controls_agent(int index);    // o puzzle move ou faz crescer este agente

// ganchos chamados pelo gameplay (fire, hit_projectiles, virus_tool_hit)
bool puzzle_lyse_fired(void);             // um Ataque T saiu na sala escondida; false sem carga
bool puzzle_lyse_hit(int cell);           // true quando cobrou a celula saudavel
bool puzzle_scalpel_cut(float x, float y); // o Bisturi cortou o pilus do plasmideo

// o ninho do interceptar cobre a celula: o tiro nele tem prioridade (fix round 1)
int puzzle_intercept_nest_on_cell(int cell);

// antibiograma da sala de Gram (03/12): colher 2 amostras (bacterias lidas ate
// a camada 2), corar com os reagentes embaralhados e ler a placa de agar de
// cada amostra; o Ziehl-Neelsen continua so com a coloracao, na ordem 1 a 4
#define ANTIBIOGRAM_SAMPLES 2
#define ANTIBIOGRAM_WRONG_VITALS 10.0f    // disco errado na placa
#define ANTIBIOGRAM_HALO_BIG 14.0f        // halo do disco que age, em px da arte
#define ANTIBIOGRAM_HALO_SMALL 3.0f       // halo dos outros discos
#define ANTIBIOGRAM_DISCS 3
int puzzle_samples(void);                 // amostras colhidas no Gram; -1 fora dele
int station_slot_reagent(int slot);       // reagente (0..3) mostrado na posicao 0..3
void station_key_down(int slot);          // tecla 1..4 (posicao 0..3) com a estacao aberta
void station_key_up(int slot);            // soltou a tecla: fecha o alcool segurado
bool station_plate_stage(void);           // a coloracao acabou: a estacao mostra a placa
int station_plate_index(void);            // placa da vez: 0 ou 1
int station_plate_disc(int slot);         // disco (Laser) na posicao 0..2; -1 fora da placa
float station_plate_halo(int slot);       // halo do disco: 14 o que age, 3 os outros
const char* station_plate_sample_name(void); // nome da bacteria da placa da vez
void station_pick_disc(int slot);         // escolhe o disco; o errado custa 10 vitais

#endif
