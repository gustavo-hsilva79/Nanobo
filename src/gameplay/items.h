#ifndef NANOBO_ITEMS_H
#define NANOBO_ITEMS_H

// itens do 3.0 (contrato, 29/11): coletaveis, Reserva, Pulso, item do orgao
// e a tabela de efeito arma x especie em dados
#include <stdbool.h>

#include "../entities/entities.h"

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
bool has_organ_item(void);
bool organ_item_absent(void);             // orgao sem item proprio (o caso herdou)
bool pedestal_pickup_active(void);        // o Pulso que substitui o pedestal esta no chao
void grant_organ_item(void);             // entrega o item do orgao se ainda faltar (sala do chefe)                // o item do orgao atual ja foi pego
bool case_has_item(OrganItem item);       // pego em algum orgao do caso (Bisturi vale no pulmao)
int pulse_charges(void);
bool use_pulse(void);                     // tecla Q: destroi enemy_shots e empurra agentes da sala
void items_room_cleared(int room);        // drop com piedade: 15% + 15% por sala sem drop, teto 80%

// Task 6: o sorteio puro do drop e a chance de agora (testes e HUD)
int drop_chance(void);                    // em %: 15 + 15 por sala sem drop, teto 80
bool items_drop_roll(int roll);           // roll de 0 a 99 ja sorteado; true se caiu

// evento da ultima coleta, para o feel.c (pulo da escala) sem Allegro aqui
unsigned int pickup_event_id(void);
void pickup_event_info(float* x, float* y, PickupKind* kind);

#endif
