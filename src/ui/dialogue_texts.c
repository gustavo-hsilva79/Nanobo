// textos das conversas e das falas (contrato do 3.0, 29/11): so dados, sem
// desenho. a Task 14 troca os provisorios pelos textos aprovados.
#include "dialogue.h"

#include <stddef.h>
#include <string.h>

// provisorios: um por conversa e um para as duas variantes de cada fala
#define CONVERSATION_PLACEHOLDER "texto provisório da conversa"
#define BARK_PLACEHOLDER "fala provisória"

#define CONVERSATION_LINES(name, speaker) \
    static const DialogueLine name##_lines[] = { { speaker, CONVERSATION_PLACEHOLDER } }

// abertura dos casos
CONVERSATION_LINES(abertura_leo, SPEAKER_DOCTOR);
CONVERSATION_LINES(abertura_malaria, SPEAKER_DOCTOR);
CONVERSATION_LINES(abertura_chagas, SPEAKER_DOCTOR);
CONVERSATION_LINES(abertura_tb, SPEAKER_DOCTOR);

// entrada de cada orgao
CONVERSATION_LINES(entrada_leo_sangue, SPEAKER_DOCTOR);
CONVERSATION_LINES(entrada_leo_vias, SPEAKER_DOCTOR);
CONVERSATION_LINES(entrada_leo_pulmao, SPEAKER_DOCTOR);
CONVERSATION_LINES(entrada_leo_intestino, SPEAKER_DOCTOR);
CONVERSATION_LINES(entrada_malaria, SPEAKER_DOCTOR);
CONVERSATION_LINES(entrada_chagas, SPEAKER_DOCTOR);
CONVERSATION_LINES(entrada_tb, SPEAKER_DOCTOR);

// item de cada orgao
CONVERSATION_LINES(item_leo_sangue, SPEAKER_DOCTOR);
CONVERSATION_LINES(item_leo_vias, SPEAKER_DOCTOR);
CONVERSATION_LINES(item_leo_pulmao, SPEAKER_DOCTOR);
CONVERSATION_LINES(item_leo_intestino, SPEAKER_DOCTOR);
CONVERSATION_LINES(item_malaria, SPEAKER_DOCTOR);
CONVERSATION_LINES(item_chagas, SPEAKER_DOCTOR);
CONVERSATION_LINES(item_tb, SPEAKER_DOCTOR);

// chefe de cada orgao
CONVERSATION_LINES(chefe_leo_sangue_inicio, SPEAKER_DOCTOR);
CONVERSATION_LINES(chefe_leo_sangue_fim, SPEAKER_DOCTOR);
CONVERSATION_LINES(chefe_leo_vias_inicio, SPEAKER_DOCTOR);
CONVERSATION_LINES(chefe_leo_vias_fim, SPEAKER_DOCTOR);
CONVERSATION_LINES(chefe_leo_pulmao_inicio, SPEAKER_DOCTOR);
CONVERSATION_LINES(chefe_leo_pulmao_fim, SPEAKER_DOCTOR);
CONVERSATION_LINES(chefe_leo_intestino_inicio, SPEAKER_DOCTOR);
CONVERSATION_LINES(chefe_leo_intestino_fim, SPEAKER_DOCTOR);
CONVERSATION_LINES(chefe_malaria_inicio, SPEAKER_DOCTOR);
CONVERSATION_LINES(chefe_malaria_fim, SPEAKER_DOCTOR);
CONVERSATION_LINES(chefe_chagas_inicio, SPEAKER_DOCTOR);
CONVERSATION_LINES(chefe_chagas_fim, SPEAKER_DOCTOR);
CONVERSATION_LINES(chefe_tb_inicio, SPEAKER_DOCTOR);
CONVERSATION_LINES(chefe_tb_fim, SPEAKER_DOCTOR);

// cena no hospital entre os orgaos
CONVERSATION_LINES(hospital_leo_sangue, SPEAKER_DOCTOR);
CONVERSATION_LINES(hospital_leo_vias, SPEAKER_DOCTOR);
CONVERSATION_LINES(hospital_leo_pulmao, SPEAKER_DOCTOR);
CONVERSATION_LINES(hospital_leo_intestino, SPEAKER_DOCTOR);
CONVERSATION_LINES(hospital_malaria, SPEAKER_DOCTOR);
CONVERSATION_LINES(hospital_chagas, SPEAKER_DOCTOR);
CONVERSATION_LINES(hospital_tb, SPEAKER_DOCTOR);

// as nove anotacoes antigas (CC-01 a CC-09), na voz do Nanobo
CONVERSATION_LINES(anotacao_1, SPEAKER_NANOBO);
CONVERSATION_LINES(anotacao_2, SPEAKER_NANOBO);
CONVERSATION_LINES(anotacao_3, SPEAKER_NANOBO);
CONVERSATION_LINES(anotacao_4, SPEAKER_NANOBO);
CONVERSATION_LINES(anotacao_5, SPEAKER_NANOBO);
CONVERSATION_LINES(anotacao_6, SPEAKER_NANOBO);
CONVERSATION_LINES(anotacao_7, SPEAKER_NANOBO);
CONVERSATION_LINES(anotacao_8, SPEAKER_NANOBO);
CONVERSATION_LINES(anotacao_9, SPEAKER_NANOBO);

// fim de caso
CONVERSATION_LINES(alta_leo, SPEAKER_PATIENT);
CONVERSATION_LINES(alta_malaria, SPEAKER_PATIENT);
CONVERSATION_LINES(alta_chagas, SPEAKER_PATIENT);
CONVERSATION_LINES(alta_tb, SPEAKER_PATIENT);
CONVERSATION_LINES(gameover_leo, SPEAKER_DOCTOR);
CONVERSATION_LINES(gameover_malaria, SPEAKER_DOCTOR);
CONVERSATION_LINES(gameover_chagas, SPEAKER_DOCTOR);
CONVERSATION_LINES(gameover_tb, SPEAKER_DOCTOR);

static const Conversation conversations[] =
{
#define CONVERSATION_ROW(name) \
    { #name, (int)(sizeof(name##_lines) / sizeof(name##_lines[0])), name##_lines },
    CONVERSATION_ROW(abertura_leo)
    CONVERSATION_ROW(abertura_malaria)
    CONVERSATION_ROW(abertura_chagas)
    CONVERSATION_ROW(abertura_tb)
    CONVERSATION_ROW(entrada_leo_sangue)
    CONVERSATION_ROW(entrada_leo_vias)
    CONVERSATION_ROW(entrada_leo_pulmao)
    CONVERSATION_ROW(entrada_leo_intestino)
    CONVERSATION_ROW(entrada_malaria)
    CONVERSATION_ROW(entrada_chagas)
    CONVERSATION_ROW(entrada_tb)
    CONVERSATION_ROW(item_leo_sangue)
    CONVERSATION_ROW(item_leo_vias)
    CONVERSATION_ROW(item_leo_pulmao)
    CONVERSATION_ROW(item_leo_intestino)
    CONVERSATION_ROW(item_malaria)
    CONVERSATION_ROW(item_chagas)
    CONVERSATION_ROW(item_tb)
    CONVERSATION_ROW(chefe_leo_sangue_inicio)
    CONVERSATION_ROW(chefe_leo_sangue_fim)
    CONVERSATION_ROW(chefe_leo_vias_inicio)
    CONVERSATION_ROW(chefe_leo_vias_fim)
    CONVERSATION_ROW(chefe_leo_pulmao_inicio)
    CONVERSATION_ROW(chefe_leo_pulmao_fim)
    CONVERSATION_ROW(chefe_leo_intestino_inicio)
    CONVERSATION_ROW(chefe_leo_intestino_fim)
    CONVERSATION_ROW(chefe_malaria_inicio)
    CONVERSATION_ROW(chefe_malaria_fim)
    CONVERSATION_ROW(chefe_chagas_inicio)
    CONVERSATION_ROW(chefe_chagas_fim)
    CONVERSATION_ROW(chefe_tb_inicio)
    CONVERSATION_ROW(chefe_tb_fim)
    CONVERSATION_ROW(hospital_leo_sangue)
    CONVERSATION_ROW(hospital_leo_vias)
    CONVERSATION_ROW(hospital_leo_pulmao)
    CONVERSATION_ROW(hospital_leo_intestino)
    CONVERSATION_ROW(hospital_malaria)
    CONVERSATION_ROW(hospital_chagas)
    CONVERSATION_ROW(hospital_tb)
    CONVERSATION_ROW(anotacao_1)
    CONVERSATION_ROW(anotacao_2)
    CONVERSATION_ROW(anotacao_3)
    CONVERSATION_ROW(anotacao_4)
    CONVERSATION_ROW(anotacao_5)
    CONVERSATION_ROW(anotacao_6)
    CONVERSATION_ROW(anotacao_7)
    CONVERSATION_ROW(anotacao_8)
    CONVERSATION_ROW(anotacao_9)
    CONVERSATION_ROW(alta_leo)
    CONVERSATION_ROW(alta_malaria)
    CONVERSATION_ROW(alta_chagas)
    CONVERSATION_ROW(alta_tb)
    CONVERSATION_ROW(gameover_leo)
    CONVERSATION_ROW(gameover_malaria)
    CONVERSATION_ROW(gameover_chagas)
    CONVERSATION_ROW(gameover_tb)
#undef CONVERSATION_ROW
};

// duas variantes por fala; BARK_NONE fica sem texto
#define BARK_VARIANTS 2
static const char* const bark_texts[BARK_COUNT][BARK_VARIANTS] =
{
    [BARK_WRONG_WEAPON] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER },
    [BARK_LOW_VITALS] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER },
    [BARK_ENDOTOXIN] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER },
    [BARK_ROOM_LOCKED] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER },
    [BARK_ROOM_CLEARED] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER },
    [BARK_RESISTANT] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER },
    [BARK_BIOFILM] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER },
    [BARK_NO_EFFECT] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER },
    [BARK_ITEM] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER },
    [BARK_BOSS_PHASE] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER },
    [BARK_ALLY_HIT] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER },
    [BARK_HYPNOZOITE_LEFT] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER },
    [BARK_CHRONIC] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER },
    [BARK_TB_STOPPED] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER },
    [BARK_COMBO] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER },
    [BARK_CARD] = { BARK_PLACEHOLDER, BARK_PLACEHOLDER }
};

const Conversation* conversation_find(const char* id)
{
    int i;

    if (id == NULL)
    {
        return NULL;
    }

    for (i = 0; i < (int)(sizeof(conversations) / sizeof(conversations[0])); i++)
    {
        if (strcmp(conversations[i].id, id) == 0)
        {
            return &conversations[i];
        }
    }

    return NULL;
}

const char* bark_text(BarkId id, int variant)
{
    int variants;

    if (id <= BARK_NONE || id >= BARK_COUNT || variant < 0)
    {
        return NULL;
    }

    variants = (int)(sizeof(bark_texts[id]) / sizeof(bark_texts[id][0]));

    if (variant >= variants)
    {
        return NULL;
    }

    return bark_texts[id][variant];
}
