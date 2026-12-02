// opcoes do jogador (3.0): nanobo_opcoes.txt na pasta do jogo, formato
// "NANOBO-OPCOES 1" e depois linhas "chave valor"; sem Allegro. arquivo
// ausente ou de outro formato vale o padrao inteiro; chave com valor ruim
// fica no padrao dela
#include "options.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OPTIONS_HEADER "NANOBO-OPCOES 1"

Options options = { 80, 80, false, false, 1, false, false };

static char options_path[512] = "nanobo_opcoes.txt";

void options_set_path(const char* path)
{
    if (path != NULL && path[0] != '\0')
    {
        snprintf(options_path, sizeof(options_path), "%s", path);
    }
}

static void options_defaults(void)
{
    options.music_volume = 80;
    options.sfx_volume = 80;
    options.fullscreen = false;
    options.reduced_shake = false;
    options.text_speed = 1;
    options.wheel_toggle = false;
    options.wheel_pause = false;
}

// le um inteiro de min a max; false com lixo ou fora da faixa
static bool parse_int(const char* text, int min, int max, int* out)
{
    char* rest = NULL;
    long value = strtol(text, &rest, 10);

    if (rest == text || (*rest != '\n' && *rest != '\r' && *rest != '\0')
        || value < min || value > max)
    {
        return false;
    }

    *out = (int)value;
    return true;
}

// uma linha "chave valor": so a chave conhecida com valor valido muda
static void apply_line(const char* line)
{
    const char* space = strchr(line, ' ');
    size_t key_len;
    int value;

    if (space == NULL)
    {
        return;
    }

    key_len = (size_t)(space - line);

    if (key_len == 6 && strncmp(line, "musica", 6) == 0)
    {
        if (parse_int(space + 1, 0, 100, &value))
        {
            options.music_volume = value;
        }
    }
    else if (key_len == 7 && strncmp(line, "efeitos", 7) == 0)
    {
        if (parse_int(space + 1, 0, 100, &value))
        {
            options.sfx_volume = value;
        }
    }
    else if (key_len == 10 && strncmp(line, "tela_cheia", 10) == 0)
    {
        if (parse_int(space + 1, 0, 1, &value))
        {
            options.fullscreen = value == 1;
        }
    }
    else if (key_len == 15 && strncmp(line, "tremor_reduzido", 15) == 0)
    {
        if (parse_int(space + 1, 0, 1, &value))
        {
            options.reduced_shake = value == 1;
        }
    }
    else if (key_len == 5 && strncmp(line, "texto", 5) == 0)
    {
        if (parse_int(space + 1, 0, 2, &value))
        {
            options.text_speed = value;
        }
    }
    // roda de armas (02/12): 0 = segurar, 1 = alternar; e o tempo na roda,
    // 0 = desacelerar, 1 = pausar; arquivo antigo sem a chave fica no padrao
    else if (key_len == 4 && strncmp(line, "roda", 4) == 0)
    {
        if (parse_int(space + 1, 0, 1, &value))
        {
            options.wheel_toggle = value == 1;
        }
    }
    else if (key_len == 10 && strncmp(line, "roda_tempo", 10) == 0)
    {
        if (parse_int(space + 1, 0, 1, &value))
        {
            options.wheel_pause = value == 1;
        }
    }
}

void options_load(void)
{
    FILE* file = NULL;
    char line[128];

    options_defaults();

    if (fopen_s(&file, options_path, "r") != 0 || file == NULL)
    {
        return;
    }

    // sem o cabecalho o arquivo e de outro formato: vale o padrao
    if (fgets(line, sizeof(line), file) == NULL
        || strncmp(line, OPTIONS_HEADER, strlen(OPTIONS_HEADER)) != 0)
    {
        fclose(file);
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        apply_line(line);
    }

    fclose(file);
}

bool options_save(void)
{
    FILE* file = NULL;
    FILE* old = NULL;
    char temp[sizeof(options_path) + 8];
    char backup[sizeof(options_path) + 8];
    bool ok;
    bool had_old = false;

    snprintf(temp, sizeof(temp), "%s.tmp", options_path);
    snprintf(backup, sizeof(backup), "%s.bak", options_path);

    if (fopen_s(&file, temp, "w") != 0 || file == NULL)
    {
        return false;
    }

    ok = fprintf(file, "%s\nmusica %d\nefeitos %d\ntela_cheia %d\ntremor_reduzido %d\ntexto %d\nroda %d\nroda_tempo %d\n",
        OPTIONS_HEADER, options.music_volume, options.sfx_volume, options.fullscreen ? 1 : 0,
        options.reduced_shake ? 1 : 0, options.text_speed,
        options.wheel_toggle ? 1 : 0, options.wheel_pause ? 1 : 0) > 0;
    ok = fclose(file) == 0 && ok;

    if (!ok)
    {
        remove(temp);
        return false;
    }

    // o antigo vira .bak durante a troca e volta se ela falhar, como no ranking
    if (fopen_s(&old, options_path, "r") == 0 && old != NULL)
    {
        fclose(old);
        remove(backup);
        had_old = rename(options_path, backup) == 0;
    }

    if (rename(temp, options_path) != 0)
    {
        if (had_old)
        {
            rename(backup, options_path);
        }

        remove(temp);
        return false;
    }

    remove(backup);
    return true;
}
