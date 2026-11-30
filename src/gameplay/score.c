// pontuacao arcade do 3.0 (Task 6): combo, bonus de sala, nota do orgao e
// continues (spec §4)
#include "score.h"

#include <math.h>

#include "gameplay.h"

// decisoes certas seguidas (arma certa no primeiro tiro); o erro zera
static int combo_streak = 0;

// continues gastos na partida (no caso)
static int continues_used = 0;

// pontuacao quando o orgao comecou: a nota olha so o que o orgao rendeu
static int organ_start_score = 0;

// maximo de pontos do orgao e a soma dos tempos-alvo das salas; a nota mede
// contra eles (calibracao inicial, os playtests ajustam)
static int organ_max_points = 1;
static float organ_target_time = 1.0f;

// combo subindo e o multiplicador do ultimo abate, para o feel.c
static unsigned int combo_events = 0;
static int last_multiplier = 1;

void score_reset_case(void)
{
    combo_streak = 0;
    continues_used = 0;
    organ_start_score = 0;
    last_multiplier = 1;
}

void score_start_organ(void)
{
    combo_streak = 0;
    organ_start_score = score;
    last_multiplier = 1;
}

// cada 2 decisoes certas seguidas sobem o multiplicador em 1, ate x4
void combo_register(bool correct)
{
    int before = combo_multiplier();

    if (!correct)
    {
        combo_streak = 0;
        return;
    }

    combo_streak = combo_streak + 1;

    if (combo_multiplier() > before)
    {
        combo_events = combo_events + 1;
    }
}

int combo_multiplier(void)
{
    int m = 1 + combo_streak / 2;

    return m > COMBO_MAX ? COMBO_MAX : m;
}

int score_add_kill(int base)
{
    int points;

    last_multiplier = combo_multiplier();
    points = base * last_multiplier;
    score = score + points;
    return points;
}

// +20 dentro do tempo-alvo, +10 sem dano (secao 1.9)
int room_bonus(float elapsed, float target, bool took_damage)
{
    int bonus = 0;

    if (elapsed <= target)
    {
        bonus = bonus + 20;
    }

    if (!took_damage)
    {
        bonus = bonus + 10;
    }

    return bonus;
}

void score_set_organ_par(int max_points, float target_time)
{
    organ_max_points = max_points > 0 ? max_points : 1;
    organ_target_time = target_time > 0.0f ? target_time : 1.0f;
}

int organ_points(void)
{
    return score - organ_start_score;
}

// limites iniciais (secao 1.9): S >= 90% do maximo e tempo <= 1,0x o alvo;
// A >= 70%; B >= 45%; C abaixo. cada erro tira 3 pontos percentuais e o S
// pede vitais >= 60 (o piso do continue: quem precisou do resgate nao e S)
Rank organ_rank(int organ_score, float organ_time, float vitals, int errors)
{
    float percent = 100.0f * (float)organ_score / (float)organ_max_points - 3.0f * (float)errors;

    if (percent >= 90.0f && organ_time <= organ_target_time && vitals >= 60.0f)
    {
        return RANK_S;
    }

    if (percent >= 70.0f)
    {
        return RANK_A;
    }

    if (percent >= 45.0f)
    {
        return RANK_B;
    }

    return RANK_C;
}

int continues_left(void)
{
    return CONTINUES_MAX - continues_used;
}

// continuar: metade dos pontos, vitais com piso de 60 e o orgao de novo da
// primeira sala (spec §4.3)
bool use_continue(void)
{
    if (continues_used >= CONTINUES_MAX)
    {
        return false;
    }

    continues_used = continues_used + 1;
    score = score / 2;
    patient_vitals = fmaxf(patient_vitals, VITALS_MIN_BETWEEN);
    restart_organ();
    return true;
}

unsigned int combo_event_id(void)
{
    return combo_events;
}

int last_kill_multiplier(void)
{
    return last_multiplier;
}
