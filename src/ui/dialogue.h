#ifndef NANOBO_DIALOGUE_H
#define NANOBO_DIALOGUE_H

// conversas com a medica e falas de uma linha (contrato do 3.0, 29/11).
// ids: abertura_<caso>, entrada_<orgao>, item_<orgao>, chefe_<orgao>_inicio,
// chefe_<orgao>_fim, hospital_<orgao>, anotacao_<cc>, alta_<caso>, gameover_<caso>;
// id que nao existe nao faz nada
#include <stdbool.h>

#include "../gameplay/gameplay.h"

typedef enum { SPEAKER_NANOBO, SPEAKER_DOCTOR, SPEAKER_PATIENT } Speaker;
typedef struct { Speaker speaker; const char* text; } DialogueLine;
typedef struct { const char* id; int count; const DialogueLine* lines; } Conversation;
const Conversation* conversation_find(const char* id);   // NULL se nao existe
const char* bark_text(BarkId id, int variant);            // NULL se nao existe
void conversation_open(const char* id);
bool conversation_open_now(void);
void conversation_press(void);
void conversation_skip(void);
void conversation_tick(float dt);
void draw_conversation(void);
void barks_tick(float dt);
void draw_barks(void);

#endif
