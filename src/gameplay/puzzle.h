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

#endif
