#ifndef NANOBO_ITEMS_H
#define NANOBO_ITEMS_H

// itens do 3.0 (contrato, 29/11): coletaveis, Pulso, item do orgao
// e a tabela de efeito arma x especie em dados
#include <stdbool.h>

#include "../entities/entities.h"

// a Sonda e a Barreira de muco entram no fim (03/12): os ids antigos ficam
typedef enum { PICKUP_REPAIR, PICKUP_SERUM, PICKUP_PULSE, PICKUP_ORGAN_ITEM,
               PICKUP_PROBE, PICKUP_BARRIER } PickupKind;
#define MAX_PICKUPS 8
#define REPAIR_AMOUNT 30.0f
#define SERUM_AMOUNT 10.0f
#define PULSE_CHARGES 1
typedef struct { bool active; PickupKind kind; float x, y; } Pickup;
extern Pickup pickups[MAX_PICKUPS];

typedef enum { EFFECT_NONE, EFFECT_DOSE, EFFECT_KILL, EFFECT_CUT } ShotEffect;
ShotEffect laser_effect(Laser laser, Species species, int stage); // pura, tabela em dados

void items_reset_case(void);
void items_start_organ(int organ);        // Pulso 1, item do orgao ainda nao pego
void items_update(float dt);              // coleta por contato (raio do nanobo + 10)
int spawn_pickup(PickupKind kind, float x, float y);
bool has_organ_item(void);
bool organ_item_absent(void);             // orgao sem item proprio (o caso herdou)
bool pedestal_pickup_active(void);        // o Pulso que substitui o pedestal esta no chao
void grant_organ_item(void);             // entrega o item do orgao se ainda faltar (sala do chefe)
bool case_has_item(OrganItem item);       // pego em algum orgao do caso (Bisturi vale no pulmao)
int pulse_charges(void);
bool use_pulse(void);                     // tecla Q: destroi enemy_shots e empurra agentes da sala
void items_room_cleared(int room);        // drop com piedade: 15% + 15% por sala sem drop, teto 80%

// Task 6: o sorteio puro do drop e a chance de agora (testes e HUD)
int drop_chance(void);                    // em %: 15 + 15 por sala sem drop, teto 80
bool items_drop_roll(int roll);           // roll de 0 a 99 ja sorteado; true se caiu
// tipo do drop (03/12), roll de 0 a 99: Reparo 35, Soro 25, Pulso 20, Sonda 10,
// Barreira 10. o items_room_cleared sorteia os dois rolls; aqui eles entram
// prontos (testes). devolve a vaga do coletavel ou -1 sem drop
PickupKind items_drop_kind(int roll);
int items_room_cleared_rolls(int drop_roll, int kind_roll);
bool pickup_on_pedestal(int slot);       // o Pulso do pedestal: o tiles.c ja o desenha

// evento da ultima coleta, para o feel.c (pulo da escala) sem Allegro aqui
unsigned int pickup_event_id(void);
void pickup_event_info(float* x, float* y, PickupKind* kind);

// inventario do 3.0 (02/12): ate 8 espacos, um item selecionado que o F usa.
// todo item vale so no orgao em que foi pego: trocar de orgao limpa a lista e
// devolve o Pulso com as cargas cheias (Q16)
#define INVENTORY_SLOTS 8
#define INVENTORY_PULSE_ID 0

// itens do F de 03/12: a Sonda le a 1a camada da sala, a Barreira de muco da
// 3 s sem dano; os dois caem no chao (drop e sala de recompensa)
#define INVENTORY_PROBE_ID 2
#define INVENTORY_BARRIER_ID 3
#define BARRIER_TIME 3.0f

typedef enum { INV_ICON_PULSE, INV_ICON_GENERIC, INV_ICON_KIT, INV_ICON_PROBE,
               INV_ICON_BARRIER } InventoryIcon;

void inventory_clear(void);
int inventory_add_item(int id, const char* name, const char* description,
    int charges, InventoryIcon icon);           // -1 sem espaco ou id repetido soma
int inventory_count(void);
int inventory_selected(void);
void inventory_select(int slot);                // fora da faixa nao muda nada
void inventory_cycle(void);                     // volta ao primeiro depois do ultimo
int inventory_item_id(int slot);
const char* inventory_name(int slot);
const char* inventory_description(int slot);
int inventory_charges(int slot);
InventoryIcon inventory_icon(int slot);
bool inventory_has(int id);
bool inventory_consume(int id);                 // gasta 1 carga; remove no zero
bool use_selected_item(void);                   // F: Pulso, Sonda ou Barreira de muco
bool inventory_cycle_next(void);                // Q: true quando mostra o aviso do Pulso
bool inventory_pulse_tip_take(void);            // true uma vez por partida: aviso do Pulso no F

// o teste de G6PD no figado da malaria (02/12, Q17/Q20): o pedestal da sala de
// item entrega o kit com o E, o posto de exame gasta o kit e libera a Cura
// radical; o kit e um item de sala e vale so neste orgao, como todo item (Q16)
#define G6PD_KIT_ID 1
#define G6PD_KIT_CHARGES 1

bool g6pd_organ(void);              // o orgao atual e o figado da malaria
bool g6pd_kit_present(void);        // o kit ainda esta no pedestal (desenho)
bool g6pd_test_done(void);          // o posto ja deu o resultado normal
bool select_organ_tool(void);       // tecla 4: trava antes do teste, com aviso

// tecla E do 3.0 (02/12): dispositivo ou item de sala "perto" quando o centro
// do Nanobo esta no tile dele, no tile logo a frente (player.facing) ou a ate
// INTERACT_REACH (1,5 tile, 03/12) do centro dele. um aviso por vez, o do mais proximo; empate fica com o da frente. toque para o
// que e instantaneo; segurar de 0,5 a 1 s (barra) para o irreversivel
#define MAX_INTERACTABLES 8
#define INTERACT_HOLD_MIN 0.5f
#define INTERACT_HOLD_MAX 1.0f

typedef enum { INTERACT_STATION, INTERACT_ITEM, INTERACT_DEVICE } InteractKind;

int interact_add(InteractKind kind, float x, float y, const char* verb, bool hold, int data);
int interact_add_room_item(float x, float y, const char* verb, int item_id,
    const char* name, const char* description, int charges, InventoryIcon icon);
void interact_clear(void);
void interact_remove(int handle);
bool interact_near(void);
const char* interact_prompt_verb(void);        // NULL sem interagivel perto
// aviso de longe (03/12): sem nada ao alcance do E, o interagivel mais proximo
// a ate INTERACT_HINT_REACH (3 tiles) do centro; NULL sem nenhum ali
#define INTERACT_HINT_REACH 48.0f
const char* interact_hint_verb(float* x, float* y);
bool interact_prompt_position(float* x, float* y); // mundo: centro do escolhido
bool interact_press(void);                     // E: age ou comeca a segurar
void interact_hold_release(void);              // soltou o E
void interact_tick(float dt);
float interact_hold_progress(void);            // 0..1 da barra de segurar
bool interact_activated(int handle);
unsigned int interact_event_id(void);          // sobe a cada acao concluida

#endif
