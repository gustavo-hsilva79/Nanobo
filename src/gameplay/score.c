// pontuacao arcade (contrato do 3.0, 29/11): stubs neutros, a Task 6 implementa
#include "score.h"

void score_reset_case(void)
{
}

void score_start_organ(void)
{
}

void combo_register(bool correct)
{
    (void)correct;
}

int combo_multiplier(void)
{
    return 1;
}

int score_add_kill(int base)
{
    (void)base;
    return 0;
}

int room_bonus(float elapsed, float target, bool took_damage)
{
    (void)elapsed;
    (void)target;
    (void)took_damage;
    return 0;
}

Rank organ_rank(int organ_score, float organ_time, float vitals, int errors)
{
    (void)organ_score;
    (void)organ_time;
    (void)vitals;
    (void)errors;
    return RANK_C;
}

int continues_left(void)
{
    return CONTINUES_MAX;
}

bool use_continue(void)
{
    return false;
}
