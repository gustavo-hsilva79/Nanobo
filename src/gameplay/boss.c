// chefe (contrato do 3.0, 29/11): stubs neutros, a Task 7 implementa;
// boss_name devolve vazio ate os nomes entrarem no registro de textos
#include "boss.h"

Boss boss;

void boss_start(BossKind kind, float x, float y)
{
    (void)kind;
    (void)x;
    (void)y;
}

void boss_update(float dt)
{
    (void)dt;
}

bool boss_hit(Laser laser, float x, float y)
{
    (void)laser;
    (void)x;
    (void)y;
    return false;
}

bool boss_scan(float x, float y)
{
    (void)x;
    (void)y;
    return false;
}

bool boss_active(void)
{
    return false;
}

bool boss_defeated(void)
{
    return false;
}

const char* boss_name(BossKind kind)
{
    (void)kind;
    return "";
}

float boss_hp_fraction(void)
{
    return 0.0f;
}

void boss_reset(void)
{
}
