// textos do fichario (contrato do 3.0, 29/11): por agente, 4 tiers, e por
// arma; vazio ate a Task 14 escrever os textos
#include "ui.h"

#include <stddef.h>

int codex_agent_count(void)
{
    return 0;
}

const char* codex_agent_name(int i)
{
    (void)i;
    return NULL;
}

const char* codex_agent_text(const char* agent_name, int tier)
{
    (void)agent_name;
    (void)tier;
    return NULL;
}

const char* codex_weapon_text(Laser laser)
{
    (void)laser;
    return NULL;
}
