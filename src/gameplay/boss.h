#ifndef NANOBO_BOSS_H
#define NANOBO_BOSS_H

// chefe do orgao (contrato do 3.0, 29/11); o desenho mora em
// src/render/boss_draw.c (Task 7), com draw_boss() declarado em render.h
#include <stdbool.h>

#include "../entities/entities.h"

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
const char* boss_name(BossKind kind);             // "Vegetação da endocardite" etc.
float boss_hp_fraction(void);
void boss_reset(void);

// QA da tecla F (02/12): marca o chefe como derrotado para a ficha dos
// Resultados aparecer mesmo quando o teste pula a luta
void boss_debug_defeat(void);

// leitura para o HUD e o desenho (Task 7): ameacas que o chefe soltou e as
// amarras do Aspergillus; -1 numa amarra cortada
int boss_threats_spawned(void);

// ciclo cardiaco do chefe da endocardite (02/12): a cuspide cobre a vegetacao
// na sistole e o jato reverso dura 0,3 s depois do fim dela; a faixa acesa e
// a area do jato na frente da valvula doente
bool boss_cycle_covered(void);
float boss_cycle_jet(void);
float boss_embolus_windup(void);   // aviso do embolo em curso, 0 fora dele (02/12)
bool boss_cycle_strip(float* x0, float* y0, float* x1, float* y1);
bool boss_cycle_strip_lit(void);

// desenho dos tres chefes do segundo orgao (02/12): a janela aberta do
// merossomo, os nodulos vivos do chagoma e o aviso do anel de 140 px
float boss_merosome_open(void);          // segundos de membrana aberta, 0 fechada
int boss_chagoma_nodules_left(void);
bool boss_chagoma_swell_warn(void);      // o anel de inchaco esta no aviso

// muralha do granuloma (Task 8): o tiro num macrofago da muralha; true consome
// o tiro (macrofago com bacilo e o Ataque T ou o Tratamento combinado) e o
// gameplay nao cobra os vitais do aliado. boss_macrophage_carrier diz quais dos
// 6 carregam bacilo depois da leitura; boss_fever_progress e o ciclo de 8 s do
// esquizonte para o termometro
bool boss_agent_hit(int index, Laser laser);
bool boss_macrophage_carrier(int index);
float boss_fever_progress(void);
int boss_mooring_count(void);
int boss_mooring_segments(int index);
void boss_mooring_point(int index, int step, float* x, float* y);
int boss_mooring_warning(void);                    // amarra no aviso do vaso

#endif
