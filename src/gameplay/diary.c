// fichario (3.0, antes o diario D8f) e progresso dos casos, os dois na pasta
// do jogo, relativos como os assets e o ranking.
// nanobo_diario.txt v2: "NANOBO-DIARIO 2", linhas "S <camada> <nome>" (agente
// e a camada do fichario, 1 a 4) e "C <id>" (conversa ouvida). Le o v1
// ("NANOBO-DIARIO 1" e um numero de card por linha): o card vira "C anotacao_<conceito>".
// nanobo_progresso.txt: "NANOBO-PROGRESSO 1" e uma linha "V <caso>" por caso vencido
#include "gameplay.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DIARY_HEADER_V1 "NANOBO-DIARIO 1"
#define DIARY_HEADER_V2 "NANOBO-DIARIO 2"
#define PROGRESS_HEADER "NANOBO-PROGRESSO 1"

// teto do fichario em memoria: sobra para as especies e conversas do 3.0
#define CODEX_MAX_AGENTS 48
#define CODEX_NAME_BYTES 48
#define CODEX_MAX_HEARD 192
#define CODEX_ID_BYTES 40
#define CODEX_TIER_MAX 4

static char agent_names[CODEX_MAX_AGENTS][CODEX_NAME_BYTES];
static int agent_tiers[CODEX_MAX_AGENTS];
static int agent_count = 0;
static char heard_ids[CODEX_MAX_HEARD][CODEX_ID_BYTES];
static int heard_count = 0;
static char diary_path[512] = "nanobo_diario.txt";

// progresso: casos vencidos ao menos uma vez e a liberacao de QA, que nao grava
static bool case_won_flag[CASE_COUNT];
static bool qa_unlocked = false;
static char progress_path[512] = "nanobo_progresso.txt";

void diary_set_path(const char* path)
{
    if (path != NULL && path[0] != '\0')
    {
        snprintf(diary_path, sizeof(diary_path), "%s", path);
    }
}

// abre o arquivo; sem ele, tenta a copia .bak que a gravacao interrompida
// entre as duas trocas de nome deixa para tras
static FILE* open_with_backup(const char* path)
{
    FILE* file = NULL;
    char backup[520];

    if (fopen_s(&file, path, "r") == 0 && file != NULL)
    {
        return file;
    }

    snprintf(backup, sizeof(backup), "%s.bak", path);

    if (fopen_s(&file, backup, "r") == 0 && file != NULL)
    {
        return file;
    }

    return NULL;
}

// troca o .tmp ja gravado pelo arquivo: o antigo vira .bak durante a troca e
// volta se ela falhar, como no ranking
static bool swap_in(const char* temp, const char* path)
{
    FILE* file = NULL;
    char backup[520];
    bool had_old = false;

    snprintf(backup, sizeof(backup), "%s.bak", path);

    if (fopen_s(&file, path, "r") == 0 && file != NULL)
    {
        fclose(file);
        remove(backup);
        had_old = rename(path, backup) == 0;
    }

    if (rename(temp, path) != 0)
    {
        if (had_old)
        {
            rename(backup, path);
        }

        remove(temp);
        return false;
    }

    remove(backup);
    return true;
}

// tira o fim de linha
static void trim_line(char* line)
{
    size_t n = strlen(line);

    while (n > 0 && (line[n - 1] == '\n' || line[n - 1] == '\r' || line[n - 1] == ' '))
    {
        n--;
        line[n] = '\0';
    }
}

static int find_agent(const char* agent_name)
{
    int i;

    for (i = 0; i < agent_count; i++)
    {
        if (strcmp(agent_names[i], agent_name) == 0)
        {
            return i;
        }
    }

    return -1;
}

// a camada so sobe, de 1 a 4; nome vazio, grande demais ou fichario cheio e ignorado
void codex_note(const char* agent_name, int tier)
{
    int i;

    if (agent_name == NULL || agent_name[0] == '\0' || tier < 1
        || strlen(agent_name) >= CODEX_NAME_BYTES)
    {
        return;
    }

    if (tier > CODEX_TIER_MAX)
    {
        tier = CODEX_TIER_MAX;
    }

    i = find_agent(agent_name);

    if (i < 0)
    {
        if (agent_count >= CODEX_MAX_AGENTS)
        {
            return;
        }

        i = agent_count;
        agent_count = agent_count + 1;
        snprintf(agent_names[i], CODEX_NAME_BYTES, "%s", agent_name);
        agent_tiers[i] = 0;
    }

    if (tier > agent_tiers[i])
    {
        agent_tiers[i] = tier;
    }
}

int codex_tier(const char* agent_name)
{
    int i;

    if (agent_name == NULL)
    {
        return 0;
    }

    i = find_agent(agent_name);
    return i < 0 ? 0 : agent_tiers[i];
}

bool codex_heard(const char* conversation_id)
{
    int i;

    if (conversation_id == NULL)
    {
        return false;
    }

    for (i = 0; i < heard_count; i++)
    {
        if (strcmp(heard_ids[i], conversation_id) == 0)
        {
            return true;
        }
    }

    return false;
}

void codex_hear(const char* conversation_id)
{
    if (conversation_id == NULL || conversation_id[0] == '\0'
        || strlen(conversation_id) >= CODEX_ID_BYTES || strchr(conversation_id, ' ') != NULL
        || heard_count >= CODEX_MAX_HEARD || codex_heard(conversation_id))
    {
        return;
    }

    snprintf(heard_ids[heard_count], CODEX_ID_BYTES, "%s", conversation_id);
    heard_count = heard_count + 1;
}

// conversas ouvidas, na ordem em que foram ouvidas (aba Conversas)
int codex_heard_count(void)
{
    return heard_count;
}

const char* codex_heard_id(int i)
{
    return i >= 0 && i < heard_count ? heard_ids[i] : NULL;
}

// fichario sem nada: o main nao cria o arquivo a toa
bool codex_empty(void)
{
    return agent_count == 0 && heard_count == 0;
}

// o card antigo e a conversa "anotacao_<n>" (contrato §1.7)
static void card_id(ConceptCard card, char* out, size_t size)
{
    // id fixo do conceito (mesma tabela do queue_card); interludio fica com o enum
    int concept = card_concept_number(card);
    snprintf(out, size, "anotacao_%d", concept > 0 ? concept : (int)card);
}

void diary_unlock(ConceptCard card)
{
    char id[CODEX_ID_BYTES];

    if (card >= 0 && card < CARD_COUNT)
    {
        card_id(card, id, sizeof(id));
        codex_hear(id);
    }
}

bool diary_unlocked(ConceptCard card)
{
    char id[CODEX_ID_BYTES];

    if (card < 0 || card >= CARD_COUNT)
    {
        return false;
    }

    card_id(card, id, sizeof(id));
    return codex_heard(id);
}

int diary_unlocked_count(void)
{
    int count = 0;
    int i;

    for (i = 0; i < CARD_COUNT; i++)
    {
        if (diary_unlocked((ConceptCard)i))
        {
            count = count + 1;
        }
    }

    return count;
}

// linha do v1: um numero de card
static void load_v1_line(const char* line)
{
    char* rest = NULL;
    long value = strtol(line, &rest, 10);

    // sem numero, com lixo depois dele ou fora da faixa: ignorada
    if (rest == line || value < 0 || value >= CARD_COUNT
        || (*rest != '\n' && *rest != '\r' && *rest != '\0'))
    {
        return;
    }

    diary_unlock((ConceptCard)value);
}

// linha do v2: "S <camada> <nome>" ou "C <id>"
static void load_v2_line(char* line)
{
    trim_line(line);

    if (line[0] == 'S' && line[1] == ' ')
    {
        char* rest = NULL;
        long tier = strtol(line + 2, &rest, 10);

        if (rest != line + 2 && *rest == ' ' && tier >= 1 && tier <= CODEX_TIER_MAX)
        {
            codex_note(rest + 1, (int)tier);
        }
    }
    else if (line[0] == 'C' && line[1] == ' ')
    {
        codex_hear(line + 2);
    }
}

void diary_load(void)
{
    FILE* file = open_with_backup(diary_path);
    char line[128];
    bool v2;

    agent_count = 0;
    heard_count = 0;

    if (file == NULL)
    {
        return;
    }

    // sem um dos cabecalhos o arquivo e de outro formato: vale fichario vazio
    if (fgets(line, sizeof(line), file) == NULL)
    {
        fclose(file);
        return;
    }

    v2 = strncmp(line, DIARY_HEADER_V2, strlen(DIARY_HEADER_V2)) == 0;

    if (!v2 && strncmp(line, DIARY_HEADER_V1, strlen(DIARY_HEADER_V1)) != 0)
    {
        fclose(file);
        return;
    }

    // 3.0: o import v1 (Task 4) usa o id fixo do conceito, nao o numero do
    // enum: CARD_GRAM..CARD_FUNGUS (2..10) viram anotacao_1..9
    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (v2)
        {
            load_v2_line(line);
        }
        else
        {
            load_v1_line(line);
        }
    }

    fclose(file);
}

// grava sempre no v2, num .tmp trocado pelo antigo
bool diary_save(void)
{
    FILE* file = NULL;
    char temp[sizeof(diary_path) + 8];
    int i;
    bool ok;

    snprintf(temp, sizeof(temp), "%s.tmp", diary_path);

    if (fopen_s(&file, temp, "w") != 0 || file == NULL)
    {
        return false;
    }

    ok = fprintf(file, "%s\n", DIARY_HEADER_V2) > 0;

    for (i = 0; i < agent_count && ok; i++)
    {
        ok = fprintf(file, "S %d %s\n", agent_tiers[i], agent_names[i]) > 0;
    }

    for (i = 0; i < heard_count && ok; i++)
    {
        ok = fprintf(file, "C %s\n", heard_ids[i]) > 0;
    }

    ok = fclose(file) == 0 && ok;

    // o arquivo antigo so sai depois que o novo ficou inteiro
    if (!ok)
    {
        remove(temp);
        return false;
    }

    return swap_in(temp, diary_path);
}

// o TB abre com os casos 1 a 3 vencidos uma vez; a tecla de QA abre tudo
bool case_unlocked(CaseId c)
{
    if (c < CASE_LEO || c >= CASE_COUNT)
    {
        return false;
    }

    if (qa_unlocked || c != CASE_TB)
    {
        return true;
    }

    return case_won_flag[CASE_LEO] && case_won_flag[CASE_MALARIA] && case_won_flag[CASE_CHAGAS];
}

bool case_won(CaseId c)
{
    return c >= CASE_LEO && c < CASE_COUNT && case_won_flag[c];
}

// so marca na memoria: quem chama grava com progress_save
void case_mark_won(CaseId c)
{
    if (c >= CASE_LEO && c < CASE_COUNT)
    {
        case_won_flag[c] = true;
    }
}

// grava so as vitorias de verdade: a liberacao de QA nunca vai para o arquivo
bool progress_save(void)
{
    FILE* file = NULL;
    char temp[sizeof(progress_path) + 8];
    int i;
    bool ok;

    snprintf(temp, sizeof(temp), "%s.tmp", progress_path);

    if (fopen_s(&file, temp, "w") != 0 || file == NULL)
    {
        return false;
    }

    ok = fprintf(file, "%s\n", PROGRESS_HEADER) > 0;

    for (i = 0; i < CASE_COUNT && ok; i++)
    {
        if (case_won_flag[i])
        {
            ok = fprintf(file, "V %s\n", cases[i].key) > 0;
        }
    }

    ok = fclose(file) == 0 && ok;

    if (!ok)
    {
        remove(temp);
        return false;
    }

    return swap_in(temp, progress_path);
}

// ausente ou de outro formato vale "nunca jogou": 1 a 3 abertos, TB fechado
void progress_load(void)
{
    FILE* file;
    char line[64];
    int i;

    for (i = 0; i < CASE_COUNT; i++)
    {
        case_won_flag[i] = false;
    }

    qa_unlocked = false;
    file = open_with_backup(progress_path);

    if (file == NULL)
    {
        return;
    }

    if (fgets(line, sizeof(line), file) == NULL
        || strncmp(line, PROGRESS_HEADER, strlen(PROGRESS_HEADER)) != 0)
    {
        fclose(file);
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        trim_line(line);

        if (line[0] != 'V' || line[1] != ' ')
        {
            continue;
        }

        // caso desconhecido: a linha e ignorada
        for (i = 0; i < CASE_COUNT; i++)
        {
            if (strcmp(line + 2, cases[i].key) == 0)
            {
                case_won_flag[i] = true;
            }
        }
    }

    fclose(file);
}

void qa_unlock_all(void)
{
    qa_unlocked = true;
}
