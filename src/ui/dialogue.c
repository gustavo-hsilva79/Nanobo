// conversas e falas (contrato do 3.0, 29/11): stubs neutros, a Task 5 desenha
#include "dialogue.h"

void conversation_open(const char* id)
{
    (void)id;
}

bool conversation_open_now(void)
{
    return false;
}

void conversation_press(void)
{
}

void conversation_skip(void)
{
}

void conversation_tick(float dt)
{
    (void)dt;
}

void draw_conversation(void)
{
}

void barks_tick(float dt)
{
    (void)dt;
}

void draw_barks(void)
{
}
