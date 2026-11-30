// diario (D8f): anotacoes e interludios ja lidos, guardados em nanobo_diario.txt;
// formato NANOBO-DIARIO 1 e um numero de card por linha
#include "gameplay.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DIARY_HEADER "NANOBO-DIARIO 1"

// na pasta do jogo, relativo como os assets e o ranking
static bool unlocked[CARD_COUNT];
static char diary_path[512] = "nanobo_diario.txt";

void diary_set_path(const char* path)
{
    if (path != NULL && path[0] != '\0')
    {
        snprintf(diary_path, sizeof(diary_path), "%s", path);
    }
}

void diary_unlock(ConceptCard card)
{
    if (card >= 0 && card < CARD_COUNT)
    {
        unlocked[card] = true;
    }
}

bool diary_unlocked(ConceptCard card)
{
    return card >= 0 && card < CARD_COUNT && unlocked[card];
}

int diary_unlocked_count(void)
{
    int count = 0;
    int i;

    for (i = 0; i < CARD_COUNT; i++)
    {
        if (unlocked[i])
        {
            count = count + 1;
        }
    }

    return count;
}

// abre o diario; sem o arquivo, tenta a copia .bak que a gravacao
// interrompida entre as duas trocas de nome deixa para tras
static FILE* open_diary_file(void)
{
    FILE* file = NULL;
    char backup[sizeof(diary_path) + 8];

    if (fopen_s(&file, diary_path, "r") == 0 && file != NULL)
    {
        return file;
    }

    snprintf(backup, sizeof(backup), "%s.bak", diary_path);

    if (fopen_s(&file, backup, "r") == 0 && file != NULL)
    {
        return file;
    }

    return NULL;
}

void diary_load(void)
{
    FILE* file = open_diary_file();
    char line[64];
    int i;

    for (i = 0; i < CARD_COUNT; i++)
    {
        unlocked[i] = false;
    }

    if (file == NULL)
    {
        return;
    }

    // sem o cabecalho o arquivo e de outro formato: vale diario vazio
    if (fgets(line, sizeof(line), file) == NULL
        || strncmp(line, DIARY_HEADER, strlen(DIARY_HEADER)) != 0)
    {
        fclose(file);
        return;
    }

    // 3.0: o import v1 (Task 4) usa o id fixo do conceito, nao o numero do
    // enum: CARD_GRAM..CARD_FUNGUS (2..10) viram anotacao_1..9
    while (fgets(line, sizeof(line), file) != NULL)
    {
        char* rest = NULL;
        long value = strtol(line, &rest, 10);

        // sem numero, com lixo depois dele ou fora da faixa: ignorada
        if (rest == line || value < 0 || value >= CARD_COUNT
            || (*rest != '\n' && *rest != '\r' && *rest != '\0'))
        {
            continue;
        }

        unlocked[value] = true;
    }

    fclose(file);
}

bool diary_save(void)
{
    FILE* file = NULL;
    char temp[sizeof(diary_path) + 8];
    char backup[sizeof(diary_path) + 8];
    int i;
    bool ok;
    bool had_old;

    snprintf(temp, sizeof(temp), "%s.tmp", diary_path);
    snprintf(backup, sizeof(backup), "%s.bak", diary_path);

    if (fopen_s(&file, temp, "w") != 0 || file == NULL)
    {
        return false;
    }

    ok = fprintf(file, "%s\n", DIARY_HEADER) > 0;

    for (i = 0; i < CARD_COUNT && ok; i++)
    {
        if (unlocked[i])
        {
            ok = fprintf(file, "%d\n", i) > 0;
        }
    }

    ok = fclose(file) == 0 && ok;

    // o arquivo antigo so sai depois que o novo ficou inteiro
    if (!ok)
    {
        remove(temp);
        return false;
    }

    // o antigo vira .bak antes da troca: nenhum passo deixa o diario sem copia
    had_old = false;

    if (fopen_s(&file, diary_path, "r") == 0 && file != NULL)
    {
        fclose(file);
        remove(backup);
        had_old = rename(diary_path, backup) == 0;
    }

    if (rename(temp, diary_path) != 0)
    {
        // a troca falhou: o antigo volta para o lugar e o novo e descartado
        if (had_old)
        {
            rename(backup, diary_path);
        }

        remove(temp);
        return false;
    }

    remove(backup);
    return true;
}

// fichario e progresso do 3.0 (contrato, 29/11): stubs neutros. a Task 4
// grava o diario v2 e o nanobo_progresso.txt; sem progresso, o TB fica fechado
void codex_note(const char* agent_name, int tier)
{
    (void)agent_name;
    (void)tier;
}

int codex_tier(const char* agent_name)
{
    (void)agent_name;
    return 0;
}

void codex_hear(const char* conversation_id)
{
    (void)conversation_id;
}

bool codex_heard(const char* conversation_id)
{
    (void)conversation_id;
    return false;
}

bool case_unlocked(CaseId c)
{
    return c >= CASE_LEO && c < CASE_TB;
}

void case_mark_won(CaseId c)
{
    (void)c;
}

bool progress_save(void)
{
    return false;
}

void progress_load(void)
{
}

void qa_unlock_all(void)
{
}
