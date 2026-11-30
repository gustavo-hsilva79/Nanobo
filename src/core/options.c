// opcoes (contrato do 3.0, 29/11): stub que so poe o padrao; a Task 4 le e
// grava o arquivo
#include "options.h"

Options options = { 80, 80, false, false, 1 };

void options_set_path(const char* path)
{
    (void)path;
}

void options_load(void)
{
    options.music_volume = 80;
    options.sfx_volume = 80;
    options.fullscreen = false;
    options.reduced_shake = false;
    options.text_speed = 1;
}

bool options_save(void)
{
    return false;
}
