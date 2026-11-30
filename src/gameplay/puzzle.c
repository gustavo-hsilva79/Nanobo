// puzzles (contrato do 3.0, 29/11): stubs neutros, a Task 9 implementa
#include "puzzle.h"

void puzzle_start(int room, PuzzleKind kind)
{
    (void)room;
    (void)kind;
}

void puzzle_update(float dt)
{
    (void)dt;
}

bool puzzle_solved(void)
{
    return false;
}

void puzzle_reset(void)
{
}

bool station_active(void)
{
    return false;
}

int station_step(void)
{
    return 0;
}

void station_press(int reagent)
{
    (void)reagent;
}

void station_hold_decolor(bool held)
{
    (void)held;
}

bool station_overdone(void)
{
    return false;
}
