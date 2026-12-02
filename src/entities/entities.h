#ifndef NANOBO_ENTITIES_H
#define NANOBO_ENTITIES_H

#include <stdbool.h>

// quantos agentes o encontro da Fase 1 tem: 3 bacterias Gram+, 3 Gram- e 3 celulas
#define NUM_AGENTES 9

// vagas do array de agentes: no 3.0 so a sala atual (spec §5.2); a divisao
// binaria ocupa as vagas seguintes, uma por filha (#217)
#define MAX_AGENTS 24  // so a sala atual (spec §5.2)

// orgaos do 3.0: 0 sangue, 1 vias, 2 pulmao, 3 intestino, 4 malaria,
// 5 chagas, 6 tb, 7 figado, 8 porta de entrada, 9 linfonodo; os tres ultimos
// sao o segundo orgao dos casos 2 a 4 (spec de conteudo de 01/12, §1.1)
#define PHASE_COUNT 10  // orgaos: 0 sangue, 1 vias, 2 pulmao, 3 intestino, 4 malaria, 5 chagas, 6 tb, 7 figado, 8 porta de entrada, 9 linfonodo

// mundo do 3.0: grade de ate 4x3 salas de 640x320
#define WORLD_W 2560   // grade de ate 4x3 salas de 640x320
#define WORLD_H 960

// raio de desenho e de colisao dos agentes em pixels (metade do sprite de 32x32)
#define AGENT_RADIUS 16

// velocidade dos agentes da Fase 1 em pixels por segundo
#define AGENT_SPEED 30

// celula saudavel anda na metade da velocidade dos agentes: lenta e sem perseguir
#define CELL_SPEED 15

// especie do agente: define o texto do scanner e o desenho dele
typedef enum
{
    SPECIES_GRAM_POSITIVE = 0,
    SPECIES_GRAM_NEGATIVE = 1,
    SPECIES_CELL = 2,
    SPECIES_VIRUS = 3,
    SPECIES_YEAST = 4,
    SPECIES_MOLD = 5,
    SPECIES_SPORE = 6, // esporo de bolor pousado: germina numa colonia nova (#229)
    // 3.0 (contrato, 29/11): ids estaveis, sempre no fim
    SPECIES_MICROBIOTA = 7,    // aliado do intestino
    SPECIES_MACROPHAGE = 8,    // aliado; pode levar bacilo da TB
    SPECIES_CDIFF = 9,         // bacilo Gram+ do intestino
    SPECIES_CDIFF_SPORE = 10,
    SPECIES_PLASMODIUM = 11,   // estagio em Agent.stage
    SPECIES_TRYPANOSOMA = 12,
    SPECIES_MYCOBACTERIUM = 13
} Species;

// forma da bacteria: a camada 1 do scanner revela so isto (#214)
// a forma sozinha nao decide a arma: a fase mistura cocos e bacilos dos dois grupos
typedef enum
{
    SHAPE_NONE = 0,
    SHAPE_COCCUS = 1,
    SHAPE_BACILLUS = 2
} Shape;

// resistencia de combate dos agentes: quantos acertos validos ate neutralizar (#49)
#define BACTERIA_RESISTANCE 2

// celula saudavel nao tem resistencia de combate: nenhum acerto a remove (#14)
#define CELL_RESISTANCE 0

// virus da Fase 2 minima: um acerto de qualquer arma neutraliza (#M4)
#define VIRUS_RESISTANCE 1

// tempo do virus lisogenico dentro da celula antes do eclipse, em segundos (#84);
// era 12 s, e os bots da Fase 2 pediram 10 (#89)
#define LYSOGENIC_TIME 10.0f

// meio periodo do piscar do virus lisogenico: opaco, depois semitransparente (#84)
#define LYSOGENIC_BLINK 0.25f

// estado do virus da Fase 2 (#84, #85, revisao de 14/11): dentro da celula ele
// e lisogenico e depois entra no eclipse; a celula rompe e os virus saem livres,
// derivando no muco ate infectar outra celula
typedef enum
{
    VIRUS_LYSOGENIC = 0,
    VIRUS_ECLIPSE = 1,
    VIRUS_FREE = 2
} VirusState;

// sprites por especie, sorteados no nascimento do agente (#211)
// o mesmo numero em todo grupo, senao a variante vira pista do Gram
#define SPRITE_VARIANTS 2

// ferramenta escolhida pelo jogador: Ruptura (Gram+), Dissolucao (Gram-) e,
// so na Fase 1, a Reserva, que elimina qualquer bacteria com uma dose (#62, #216);
// na Fase 2, a Neutralizacao (anticorpos no virus livre) e a Lise (celula infectada) (#88)
typedef enum
{
    LASER_GRAM_POSITIVE = 0,
    LASER_GRAM_NEGATIVE = 1,
    LASER_RESERVE = 2,
    LASER_NEUTRALIZE = 3,
    LASER_LYSE = 4,
    LASER_PERFORATE = 5, // Fase 3: antifungico que perfura a parede de quitina
    // 3.0 (contrato, 29/11); o Ataque T continua LASER_LYSE
    LASER_SCALPEL = 6,
    LASER_NARROW = 7,
    LASER_SCHIZONTICIDE = 8,
    LASER_RADICAL = 9,
    LASER_TRYPANOCIDE = 10,
    LASER_COMBINED = 11
} Laser;

// orgao sem item que libere arma: Phase.item_laser fica assim
#define LASER_NONE ((Laser)-1)

// estagio do agente no 3.0: livre, escondido no hospedeiro (com relogio),
// dormente (sem relogio, nao conta para a trava) ou estourando; o gametócito
// da malaria e a forma sexual que foge para a borda da sala (spec 01/12 §3)
typedef enum { STAGE_FREE = 0, STAGE_HIDDEN = 1, STAGE_DORMANT = 2, STAGE_BURSTING = 3,
               STAGE_GAMETOCYTE = 4 } AgentStage;

// casos do 3.0: o Leo (orgaos 0 a 3) e os outros tres pacientes
typedef enum { CASE_LEO, CASE_MALARIA, CASE_CHAGAS, CASE_TB, CASE_COUNT } CaseId;

// item do orgao, no pedestal da sala 2
typedef enum { ITEM_NONE, ITEM_SCALPEL, ITEM_T_ATTACK, ITEM_PERFORATE, ITEM_NARROW,
               ITEM_RADICAL, ITEM_ZIEHL } OrganItem;

// chefe de cada orgao, na ordem dos orgaos
typedef enum { BOSS_VEGETATION, BOSS_SYNCYTIUM, BOSS_ASPERGILLUS, BOSS_PSEUDOMEMBRANE,
               BOSS_SCHIZONT, BOSS_AMASTIGOTE_NEST, BOSS_GRANULOMA,
               BOSS_MEROSOME, BOSS_CHAGOMA, BOSS_CASEOUS_NODE, BOSS_COUNT } BossKind;

// quantos projeteis podem existir ao mesmo tempo
#define MAX_PROJECTILES 4

// velocidade do projetil em pixels por segundo (#63)
#define PROJECTILE_SPEED 320

// raio de desenho e de colisao do projetil em pixels
#define PROJECTILE_RADIUS 3

// estado da IA dos invasores: vagar, alerta (o nanobo perto ou tiro levado) e
// segurado (a bacteria do tutorial ate o primeiro scan) (#235)
typedef enum
{
    AI_WANDER = 0,
    AI_ALERT = 1,
    AI_HOLD = 2
} AiState;

// agente do encontro
typedef struct
{
    const char* name;
    int id;
    int resistance; // quantos acertos validos ate neutralizar (#49)
    float x;
    float y;
    float dx; // direcao em x
    float dy; // direcao em y
    int speed;
    Species species; // SPECIES_*
    int layers; // camadas que o scanner ja revelou
    bool identified;
    float dose_timer; // prazo da 2a dose; 0 sem tratamento pela metade (#215)
    bool resistant; // tratamento incompleto: o antibiotico certo nao age mais (#215)
    float direction_timer; // tempo ate a proxima mudanca de direcao
    float impulse_timer; // tempo restante do empurrao da defesa (#17)
    bool active;
    VirusState virus_state; // so vale para SPECIES_VIRUS (#84)
    float lysogenic_timer; // tempo que falta do lisogenico ou do eclipse (#84, #85)
    int generation; // 0 nos virus da fase; a eclosao soma 1 (#86)
    int host_cell; // indice da celula hospedeira, -1 sem celula (#89)
    int variant; // sprite sorteado no nascimento, de 0 a SPRITE_VARIANTS - 1 (#211)
    Shape shape; // coco ou bacilo; SHAPE_NONE fora das bacterias (#214)
    float division_timer; // tempo ate a proxima divisao (bacteria, #217) ou brotamento (levedura, #228)
    AiState ai_state; // vagar, alerta ou segurado (#235)
    float lost_timer; // tempo com o nanobo longe, ate perder o alerta (#235)
    float attack_timer; // tempo ate o proximo ataque (#235)
    float windup; // aviso antes do ataque; maior que 0 enquanto avisa (#235)
    float lunge_timer; // investida do bacilo em curso (#235)
    int target_cell; // celula que o coco procura ou coloniza; -1 sem alvo (#235)
    bool colonizing; // coco preso numa celula, ferindo-a (#235)
    float colonize_time; // tempo colonizando, para o biofilme (#237)
    float cell_health; // vida da celula do paciente (#235)
    float home_x; // casa da celula do paciente: deriva e foge sem sair do raio dela (02/12)
    float home_y;
    bool home_set; // true quando a casa foi gravada na colocacao da sala
    float press_timer; // tempo que o nanobo preso empurra esta celula (02/12)
    bool nudging; // celula saudavel deslizando para o lado para o nanobo passar (02/12)
    bool biofilm_extra; // ja ganhou a dose a mais por estar no biofilme (#237)
    int hypha_len; // segmentos da hifa do bolor, de 0 a HYPHA_MAX (#229)
    float hypha_dx; // direcao unitaria da hifa, fixada quando a colonia nasce (#229)
    float hypha_dy;
    float hypha_timer; // tempo ate o proximo segmento da hifa (#229)
    float spore_timer; // tempo ate a proxima rajada de esporos (#229)
    float germinate_timer; // esporo pousado: tempo ate germinar em colonia (#229)
    int stage; // AgentStage do 3.0; STAGE_FREE nos agentes de hoje
    float stage_timer; // tempo que falta no estagio (escondido ate estourar)
    bool ally; // microbiota e macrofago: nao e alvo, o tiro custa como em celula
    int doses_needed; // doses espacadas que o agente pede (tratamento longo da TB)
    int doses_taken;
    bool misread; // a estacao de Gram exagerou o alcool: Gram+ lido como Gram- (#F7a)
    bool mdr; // bacilo multirresistente: a serie do combinado pede 6 doses (spec 01/12 §3)

    // ataques assinatura (02/12): aviso em curso, recarga do ataque proprio,
    // esconderijo do merozoito e a senoide do tripomastigota
    float windup_total;     // duracao do aviso atual; 0 sem aviso
    float recovery_timer;   // recuperacao do bacilo depois da investida
    float special_timer;    // relogio do ataque proprio (aglomerado, broto, esconderijo)
    float special_cooldown; // recarga do ataque proprio
    int hide_cell;          // celula onde o merozoito se esconde; -1 sem alvo
    float hidden_timer;     // segundos sem poder ser alvo (merozoito escondido)
    float zig_timer;        // fase da senoide do tripomastigota
} Agent;

// composicao de uma fase: uma linha por agente que ela coloca no mundo (#M4)
typedef struct
{
    Species species;
    const char* name;
    int id;
    int host; // id da celula hospedeira do virus, 0 sem celula (#89)
    Shape shape; // forma da bacteria; SHAPE_NONE fora das bacterias (#214)
} PhaseAgent;

// o nanobo nasce na faixa 0 e anda para a direita ate o destino (D7)
#define PLAYER_START_X 96.0f
#define PLAYER_START_Y 256.0f

// papel de um membro no encontro; a especie e sorteada dentro do papel (D7)
typedef enum
{
    ROLE_COCCUS,
    ROLE_BACILLUS,
    ROLE_CELL,
    ROLE_INFECTED_CELL,
    ROLE_YEAST,
    ROLE_MOLD,
    // 3.0 (contrato, 29/11), sempre no fim
    ROLE_ALLY,
    ROLE_HOST_PARASITE,
    ROLE_PARASITE_FREE,
    ROLE_SPORE_DORMANT,
    ROLE_MACROPHAGE,
    // inimigos novos (spec 01/12 §3), sempre no fim
    ROLE_GAMETOCYTE,
    ROLE_INFECTED_MACROPHAGE,
    ROLE_MDR
} Role;

#define ROLE_COUNT 14

// vaga do modelo: o papel e o deslocamento em px a partir da ancora da faixa
typedef struct
{
    Role role;
    float dx;
    float dy;
} EncounterSlot;

// modelo de encontro: ate ENCOUNTER_SLOTS vagas numa faixa (4 no 3.0)
#define ENCOUNTER_SLOTS 4

typedef struct
{
    int count;
    EncounterSlot slots[ENCOUNTER_SLOTS];
} Encounter;

// fase jogavel: titulo, composicao, quantos agentes ela tem, as correntezas
// e os modelos de encontro sorteados por faixa (D7)
typedef struct
{
    const char* title;
    const PhaseAgent* members;
    int count;
    const Encounter* encounters;
    int encounter_count;
    // 3.0 (contrato, 29/11): o orgao que a fase e dentro do caso
    const char* key;                 // "leo_sangue", prefixo das salas e do atlas
    CaseId case_id;
    const char* const* room_files;   // "assets/salas/leo/sangue_1.txt", ...
    int room_count;
    Laser tools[3]; int tool_count;  // teclas 1..3 antes do item
    OrganItem item; Laser item_laser; // arma que o item libera (LASER_SCALPEL...), ou LASER_NONE
    BossKind boss;
    const char* tileset;             // "assets/sprites/tiles/leo_sangue.png"
    int music;                       // 0 menu, 1 leo, 2 malaria, 3 chagas, 4 tb, 5 chefe
} Phase;

extern const Phase phases[PHASE_COUNT];

// nome do hepatocito: o hipnozoito prefere esse hospedeiro no figado (Task 11)
extern const char* const hepatocyte_name;

// nomes de membro que marcam o papel especial no modelo de encontro (spec 01/12
// §3): a especie sozinha nao distingue o gametócito do merozoíto nem o MDR do
// bacilo comum, e o papel do modelo vem do nome
extern const char* const gametocyte_name;
extern const char* const infected_macrophage_name;
extern const char* const mdr_bacillus_name;

// chaves do fichario: o nome que o jogo usa em todo agente e no chefe e a chave
// da ficha no codex.c. A tabela mora aqui (sem Allegro) para o t3 conferir que
// todo nome que pode nascer tem ficha e que toda ficha tem como abrir
int codex_key_count(void);
const char* codex_key_name(int i);
int codex_key_index(const char* name);

// ficha do caso: paciente, idade, cidade e a faixa de orgaos que ele joga; o
// segundo orgao dos casos 2 a 4 fica em organ_second (-1 nos outros). O artigo
// e o primeiro nome entram nas frases do paciente (02/12): "o Léo recebeu
// alta", "a Ana recebeu alta", sem montar o nome na tela
typedef struct { const char* key; const char* patient; int age; const char* city;
                 int organ_first; int organ_count; int organ_second;
                 const char* article; const char* first_name; } CaseInfo;
extern const CaseInfo cases[CASE_COUNT];

extern Agent agents[MAX_AGENTS];
extern int identified_count;

// raio de colisao do nanobo em pixels: o sprite de 48x48 tem a cabeca e o corpo
// num circulo de 18; o anel magnetico embaixo nao conta (#240)
#define PLAYER_RADIUS 18

// lado do quadro do spritesheet do nanobo: 48 px, 8 quadros por direcao (#240)
#define PLAYER_FRAME 48

// sinais vitais do paciente: a barra do HUD vai de 0 a 100 (#218)
#define PLAYER_MAX_HEALTH 100.0f

// aceleracao e frenagem do nanobo em pixels por segundo ao quadrado (#179)
#define PLAYER_ACCEL 1200.0f
#define PLAYER_DECEL 1600.0f

// direcao para onde o nanobo olha, usada pelo disparo (#63)
typedef enum
{
    PLAYER_FACING_UP = 0,
    PLAYER_FACING_DOWN = 1,
    PLAYER_FACING_LEFT = 2,
    PLAYER_FACING_RIGHT = 3
} Facing;

// struct do player
typedef struct
{
    float x;
    float y;
    float speed; // velocidade maxima em pixels por segundo (#179)
    float vx;    // velocidade atual em x, sobe e desce pelo delta time (#179)
    float vy;    // velocidade atual em y, sobe e desce pelo delta time (#179)
    Facing facing;
    float health; // sinais vitais do paciente, de 0 a PLAYER_MAX_HEALTH (#218)
    Laser laser; // LASER_* escolhido pelo jogador (#62)
} Nanobo;

extern Nanobo player;

// projetil vivo na tela: nasce no disparo e some no impacto (#63)
typedef struct
{
    bool active;
    float x;
    float y;
    float dx; // direcao unitaria em x
    float dy; // direcao unitaria em y
    Laser laser; // raio escolhido no momento do disparo
} Projectile;

extern Projectile projectiles[MAX_PROJECTILES];

// projeteis inimigos: a toxina do coco agora; o esporo do bolor e o virus da
// rajada usam o mesmo array nas Fases 2 e 3 (#236)
#define MAX_ENEMY_SHOTS 32
#define ENEMY_SHOT_RADIUS 4

typedef enum
{
    SHOT_TOXIN = 0,
    SHOT_SPORE = 1,
    SHOT_VIRION = 2,
    SHOT_CASEUM = 3, // cuspe caseoso do linfonodo, com alcance (02/12)
    SHOT_BUD = 4,    // broto cuspido pela levedura (02/12)
    SHOT_HOMING = 5, // tiro teleguiado do bacilo de Koch (02/12)
    SHOT_CLUMP = 6   // virion do pulso do aglomerado: e so tiro, nao vira virus (02/12)
} EnemyShotKind;

typedef struct
{
    bool active;
    EnemyShotKind kind;
    float x;
    float y;
    float dx; // direcao unitaria
    float dy;
    float speed;
    float damage; // integridade que tira do nanobo
    float life;   // segundos ate sumir sozinho
} EnemyShot;

extern EnemyShot enemy_shots[MAX_ENEMY_SHOTS];

// perigos no mapa: o biofilme da colonia de cocos e a nuvem de endotoxina da
// Gram- eliminada (#237)
#define MAX_HAZARDS 16

typedef enum
{
    HAZARD_BIOFILM = 0,
    HAZARD_ENDOTOXIN = 1
} HazardKind;

typedef struct
{
    bool active;
    HazardKind kind;
    float x;
    float y;
    float radius;
    float life;  // segundos que faltam; o biofilme so conta depois da colonia
    int owner;   // celula do biofilme; -1 na nuvem
} Hazard;

extern Hazard hazards[MAX_HAZARDS];

// camera: canto superior esquerdo da faixa visivel do mundo
typedef struct
{
    float x;
    float y;
} Camera;

extern Camera camera;

#endif
