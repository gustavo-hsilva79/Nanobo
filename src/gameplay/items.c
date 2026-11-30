// itens (contrato do 3.0, 29/11): stubs neutros, a Task 6 implementa
#include "items.h"

Pickup pickups[MAX_PICKUPS];

ShotEffect laser_effect(Laser laser, Species species, int stage, bool resistant)
{
    (void)laser;
    (void)species;
    (void)stage;
    (void)resistant;
    return EFFECT_NONE;
}

void items_reset_case(void)
{
}

void items_start_organ(int organ)
{
    (void)organ;
}

void items_update(float dt)
{
    (void)dt;
}

int spawn_pickup(PickupKind kind, float x, float y)
{
    (void)kind;
    (void)x;
    (void)y;
    return -1;
}

bool has_organ_item(void)
{
    return false;
}

bool case_has_item(OrganItem item)
{
    (void)item;
    return false;
}

int pulse_charges(void)
{
    return 0;
}

bool use_pulse(void)
{
    return false;
}

void items_room_cleared(int room)
{
    (void)room;
}
