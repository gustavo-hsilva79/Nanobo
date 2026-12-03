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

// a quebra dos resultados: o que o orgao rendeu em cada fonte (3.0, fix round 1)
static int organ_room_points = 0;
static int organ_combo_points = 0;
static int organ_boss_points = 0;

// combo subindo e o multiplicador do ultimo abate, para o feel.c
static unsigned int combo_events = 0;
static int last_multiplier = 1;

void score_reset_case(void)
{
    combo_streak = 0;
    continues_used = 0;
    organ_start_score = 0;
    organ_room_points = 0;
    organ_combo_points = 0;
    organ_boss_points = 0;
    last_multiplier = 1;
}

void score_start_organ(void)
{
    combo_streak = 0;
    organ_start_score = score;
    organ_room_points = 0;
    organ_combo_points = 0;
    organ_boss_points = 0;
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

    // o que o combo acrescentou sobre o valor base vai para a quebra da nota
    if (points > base)
    {
        organ_combo_points = organ_combo_points + (points - base);
    }

    return points;
}

// +20 dentro do tempo-alvo, +10 sem dano (secao 1.9); quem chama soma no score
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

    organ_room_points = organ_room_points + bonus;
    return bonus;
}

// bonus de chefe (Task 7 chama quando o chefe cai); soma no score e na quebra
void score_add_boss_bonus(int points)
{
    if (points > 0)
    {
        score = score + points;
        organ_boss_points = organ_boss_points + points;
    }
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

int organ_room_bonus(void)
{
    return organ_room_points;
}

int organ_combo_bonus(void)
{
    return organ_combo_points;
}

int organ_boss_bonus(void)
{
    return organ_boss_points;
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

// tente novamente (03/12): os pontos e os vitais do comeco do orgao, sem
// penalidade, e o orgao de novo da primeira sala
bool use_continue(void)
{
    if (continues_used >= CONTINUES_MAX)
    {
        return false;
    }

    continues_used = continues_used + 1;
    score = organ_start_score;
    patient_vitals = organ_start_vitals();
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

// Task 9: foto e volta dos contadores internos no recomeco do puzzle
void score_snapshot(ScoreSnapshot* out)
{
    out->combo_streak = combo_streak;
    out->room_points = organ_room_points;
    out->combo_points = organ_combo_points;
    out->boss_points = organ_boss_points;
    out->last_multiplier = last_multiplier;
}

void score_restore(const ScoreSnapshot* in)
{
    combo_streak = in->combo_streak;
    organ_room_points = in->room_points;
    organ_combo_points = in->combo_points;
    organ_boss_points = in->boss_points;
    last_multiplier = in->last_multiplier;
}
