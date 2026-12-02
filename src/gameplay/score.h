#ifndef NANOBO_SCORE_H
#define NANOBO_SCORE_H

// pontuacao arcade do 3.0 (contrato, 29/11): combo, bonus de sala, nota do
// orgao e continues
#include <stdbool.h>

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

// Task 6: o maximo de pontos e a soma dos tempos-alvo do orgao (a nota usa)
void score_set_organ_par(int max_points, float target_time);
int organ_points(void);                   // pontos feitos no orgao atual

// quebra dos resultados (fix round 1): bonus de sala, combo e chefe no orgao
int organ_room_bonus(void);
int organ_combo_bonus(void);
int organ_boss_bonus(void);
void score_add_boss_bonus(int points);    // Task 7 chama quando o chefe cai

// combo subindo e o multiplicador do ultimo abate, para o feel.c
unsigned int combo_event_id(void);
int last_kill_multiplier(void);

// Task 9 (fix round 1): foto dos contadores internos no comeco do puzzle; o
// recomeco da sala devolve o combo e a quebra da nota ao estado da entrada
typedef struct
{
    int combo_streak;
    int room_points;
    int combo_points;
    int boss_points;
    int last_multiplier;
} ScoreSnapshot;

void score_snapshot(ScoreSnapshot* out);
void score_restore(const ScoreSnapshot* in);

#endif
