#include "entities.h"

// NULL da tabela de correntezas das fases sem correnteza (#237)
#include <stddef.h>

// composicao da Fase 1: 3 bacterias Gram+, 3 Gram- e 3 celulas do paciente
// as formas se cruzam com o Gram: 2 cocos e 1 bacilo Gram+, 1 coco e 2 bacilos Gram- (#214)
// no vaso sanguineo, a celula do paciente e a do endotelio que forra o vaso
static const PhaseAgent phase_one_agents[] =
{
    { SPECIES_GRAM_POSITIVE, "Staphylococcus aureus", 1, 0, SHAPE_COCCUS },
    { SPECIES_GRAM_NEGATIVE, "Escherichia coli", 2, 0, SHAPE_BACILLUS },
    { SPECIES_CELL, "Célula endotelial", 3, 0, SHAPE_NONE },
    { SPECIES_GRAM_POSITIVE, "Streptococcus pyogenes", 4, 0, SHAPE_COCCUS },
    { SPECIES_GRAM_NEGATIVE, "Moraxella catarrhalis", 5, 0, SHAPE_COCCUS },
    { SPECIES_CELL, "Célula endotelial", 6, 0, SHAPE_NONE },
    { SPECIES_GRAM_POSITIVE, "Clostridium tetani", 7, 0, SHAPE_BACILLUS },
    { SPECIES_GRAM_NEGATIVE, "Pseudomonas aeruginosa", 8, 0, SHAPE_BACILLUS },
    { SPECIES_CELL, "Célula endotelial", 9, 0, SHAPE_NONE }
};

// Fase 2, vias aereas: tres virus lisogenicos dentro de celulas do epitelio e
// duas celulas livres (gdd.md, 13/11); cada virus nasce dentro da celula
// hospedeira, ligada pelo id dela (#89); o texto do 3.0 chama o virus de VSR
static const PhaseAgent phase_two_agents[] =
{
    { SPECIES_VIRUS, "VSR", 1, 4 },
    { SPECIES_VIRUS, "VSR", 2, 5 },
    { SPECIES_VIRUS, "VSR", 3, 6 },
    { SPECIES_CELL, "Célula epitelial", 4, 0 },
    { SPECIES_CELL, "Célula epitelial", 5, 0 },
    { SPECIES_CELL, "Célula epitelial", 6, 0 },
    { SPECIES_CELL, "Célula epitelial", 7, 0 },
    { SPECIES_CELL, "Célula epitelial", 8, 0 }
};

// Fase 3, pulmao: quatro leveduras, duas colonias de bolor e tres celulas
// alveolares; fungo nao tem host nem forma de bacteria
static const PhaseAgent phase_three_agents[] =
{
    { SPECIES_YEAST, "Levedura (Cryptococcus)", 1, 0, SHAPE_NONE },
    { SPECIES_YEAST, "Levedura (Cryptococcus)", 2, 0, SHAPE_NONE },
    { SPECIES_YEAST, "Levedura (Cryptococcus)", 3, 0, SHAPE_NONE },
    { SPECIES_YEAST, "Levedura (Cryptococcus)", 4, 0, SHAPE_NONE },
    { SPECIES_MOLD, "Bolor (Aspergillus)", 5, 0, SHAPE_NONE },
    { SPECIES_MOLD, "Bolor (Aspergillus)", 6, 0, SHAPE_NONE },
    { SPECIES_CELL, "Célula alveolar", 7, 0, SHAPE_NONE },
    { SPECIES_CELL, "Célula alveolar", 8, 0, SHAPE_NONE },
    { SPECIES_CELL, "Célula alveolar", 9, 0, SHAPE_NONE }
};

// Fase 4, intestino: o C. difficile e os esporos dormentes, a microbiota aliada
// e as celulas do intestino (spec §8.2.5); o numero de aliados que nasce na
// sala 1 vem de microbiota_start()
static const PhaseAgent phase_four_agents[] =
{
    { SPECIES_CDIFF, "Clostridioides difficile", 1, 0, SHAPE_BACILLUS },
    { SPECIES_CDIFF, "Clostridioides difficile", 2, 0, SHAPE_BACILLUS },
    { SPECIES_CDIFF, "Clostridioides difficile", 3, 0, SHAPE_BACILLUS },
    { SPECIES_CDIFF_SPORE, "Esporo de C. difficile", 4, 0, SHAPE_NONE },
    { SPECIES_CDIFF_SPORE, "Esporo de C. difficile", 5, 0, SHAPE_NONE },
    { SPECIES_MICROBIOTA, "Microbiota do intestino", 6, 0, SHAPE_BACILLUS },
    { SPECIES_MICROBIOTA, "Microbiota do intestino", 7, 0, SHAPE_COCCUS },
    { SPECIES_MICROBIOTA, "Microbiota do intestino", 8, 0, SHAPE_BACILLUS },
    { SPECIES_CELL, "Célula intestinal", 9, 0, SHAPE_NONE },
    { SPECIES_CELL, "Célula intestinal", 10, 0, SHAPE_NONE }
};

// modelos de encontro da Fase 1, deslocamentos a partir da ancora da faixa (D7);
// fecham a composicao em A+A+A ou A+B+C, em qualquer ordem de faixas
static const Encounter phase_one_encounters[] =
{
    // A, colonia na parede
    { 3, { { ROLE_CELL, 0.0f, 0.0f }, { ROLE_COCCUS, -44.0f, 0.0f }, { ROLE_BACILLUS, 90.0f, -70.0f } } },
    // B, dupla de bacilos
    { 3, { { ROLE_BACILLUS, -70.0f, -50.0f }, { ROLE_BACILLUS, 70.0f, 50.0f }, { ROLE_CELL, 0.0f, 130.0f } } },
    // C, cocos em par
    { 3, { { ROLE_COCCUS, -55.0f, 0.0f }, { ROLE_COCCUS, 55.0f, 0.0f }, { ROLE_CELL, 0.0f, -130.0f } } },
    // D, um bacilo sozinho na entrada: o corvo mostra o perigo sem travar (spec §5.1)
    { 1, { { ROLE_BACILLUS, 0.0f, 0.0f } } }
};

// Fase 2: V1 poe a celula livre a NEIGHBOR_GAP (140 px) da infectada; V1+V1+V2
static const Encounter phase_two_encounters[] =
{
    // V1, infectada com a vizinha
    { 2, { { ROLE_INFECTED_CELL, -70.0f, 0.0f }, { ROLE_CELL, 70.0f, 0.0f } } },
    // V2, infectada sozinha
    { 1, { { ROLE_INFECTED_CELL, 0.0f, 0.0f } } }
};

// Fase 3: F1+F1+F2
static const Encounter phase_three_encounters[] =
{
    // F1, bolor com levedura e celula
    { 3, { { ROLE_MOLD, -90.0f, -60.0f }, { ROLE_CELL, 60.0f, 60.0f }, { ROLE_YEAST, 90.0f, -90.0f } } },
    // F2, par de leveduras
    { 3, { { ROLE_YEAST, -70.0f, -40.0f }, { ROLE_YEAST, 70.0f, 40.0f }, { ROLE_CELL, 0.0f, -120.0f } } },
    // F3, a levedura sozinha da entrada: a Ruptura nao age nela (spec §5.1)
    { 1, { { ROLE_YEAST, 0.0f, 0.0f } } }
};

// Fase 4, intestino: A = C. difficile + microbiota + celula; B = par de
// C. difficile + celula; C = esporo dormente + C. difficile + microbiota;
// D = dois esporos + celula; E/F = um C. difficile (entrada e puzzle)
static const Encounter phase_four_encounters[] =
{
    { 3, { { ROLE_BACILLUS, -50.0f, 0.0f }, { ROLE_ALLY, 50.0f, 0.0f }, { ROLE_CELL, 0.0f, 70.0f } } },
    { 3, { { ROLE_BACILLUS, -60.0f, -40.0f }, { ROLE_BACILLUS, 60.0f, 40.0f }, { ROLE_CELL, 0.0f, 90.0f } } },
    { 3, { { ROLE_SPORE_DORMANT, -60.0f, 0.0f }, { ROLE_BACILLUS, 60.0f, 0.0f }, { ROLE_ALLY, 0.0f, 60.0f } } },
    { 3, { { ROLE_SPORE_DORMANT, -40.0f, 0.0f }, { ROLE_SPORE_DORMANT, 40.0f, 0.0f }, { ROLE_CELL, 0.0f, 60.0f } } },
    { 1, { { ROLE_BACILLUS, 0.0f, 0.0f } } },
    { 1, { { ROLE_BACILLUS, 0.0f, 0.0f } } }
};

// salas do Leo (Task 10): cinco salas, o chefe e o desvio opcional _d, uma
// tela por sala, lidas por level_load_organ na ordem do arquivo
static const char* const sangue_rooms[] =
{
    "assets/salas/leo/sangue_1.txt",
    "assets/salas/leo/sangue_2.txt",
    "assets/salas/leo/sangue_3.txt",
    "assets/salas/leo/sangue_4.txt",
    "assets/salas/leo/sangue_5.txt",
    "assets/salas/leo/sangue_6.txt",
    "assets/salas/leo/sangue_d.txt"
};

static const char* const vias_rooms[] =
{
    "assets/salas/leo/vias_1.txt",
    "assets/salas/leo/vias_2.txt",
    "assets/salas/leo/vias_3.txt",
    "assets/salas/leo/vias_4.txt",
    "assets/salas/leo/vias_5.txt",
    "assets/salas/leo/vias_6.txt",
    "assets/salas/leo/vias_d.txt"
};

static const char* const pulmao_rooms[] =
{
    "assets/salas/leo/pulmao_1.txt",
    "assets/salas/leo/pulmao_2.txt",
    "assets/salas/leo/pulmao_3.txt",
    "assets/salas/leo/pulmao_4.txt",
    "assets/salas/leo/pulmao_5.txt",
    "assets/salas/leo/pulmao_6.txt",
    "assets/salas/leo/pulmao_d.txt"
};

static const char* const intestino_rooms[] =
{
    "assets/salas/leo/intestino_1.txt",
    "assets/salas/leo/intestino_2.txt",
    "assets/salas/leo/intestino_3.txt",
    "assets/salas/leo/intestino_4.txt",
    "assets/salas/leo/intestino_5.txt",
    "assets/salas/leo/intestino_6.txt",
    "assets/salas/leo/intestino_d.txt"
};

// quantas linhas a tabela tem, sem contar a mao
#define ENCOUNTERS_OF(table) ((int)(sizeof(table) / sizeof(table[0])))

// orgaos 4 a 6 ainda sem conteudo (contrato, 29/11): uma celula do paciente
// para o build passar; a Task 11 preenche membros e encontros
static const PhaseAgent placeholder_agents[] =
{
    { SPECIES_CELL, "Célula do paciente", 1, 0, SHAPE_NONE }
};

static const Encounter placeholder_encounters[] =
{
    { 1, { { ROLE_CELL, 0.0f, 0.0f } } }
};

// a ordem das fases e a ordem dos orgaos (0 sangue ... 6 tb); a rota do Leo
// joga os quatro primeiros (phase_count() em gameplay.c). os orgaos 0 a 3 tem
// as dungeons do Leo (Task 10); o nome do arquivo usa o nome curto do orgao
// (assets/salas/leo/sangue_<n>.txt, vias, pulmao, intestino;
// assets/salas/malaria/malaria_<n>.txt, chagas/chagas_<n>.txt, tb/tb_<n>.txt),
// e os ids das conversas usam a key
const Phase phases[PHASE_COUNT] =
{
    { "Fase 1", phase_one_agents, NUM_AGENTES,
      phase_one_encounters, ENCOUNTERS_OF(phase_one_encounters),
      "leo_sangue", CASE_LEO, sangue_rooms, (int)(sizeof(sangue_rooms) / sizeof(sangue_rooms[0])),
      { LASER_GRAM_POSITIVE, LASER_GRAM_NEGATIVE, LASER_RESERVE }, 3,
      ITEM_SCALPEL, LASER_SCALPEL, BOSS_VEGETATION,
      "assets/sprites/tiles/leo_sangue.png", 1 },
    { "Fase 2", phase_two_agents, 8,
      phase_two_encounters, ENCOUNTERS_OF(phase_two_encounters),
      "leo_vias", CASE_LEO, vias_rooms, (int)(sizeof(vias_rooms) / sizeof(vias_rooms[0])),
      { LASER_NEUTRALIZE }, 1,
      ITEM_T_ATTACK, LASER_LYSE, BOSS_SYNCYTIUM,
      "assets/sprites/tiles/leo_vias.png", 1 },
    { "Fase 3", phase_three_agents, 9,
      phase_three_encounters, ENCOUNTERS_OF(phase_three_encounters),
      "leo_pulmao", CASE_LEO, pulmao_rooms, (int)(sizeof(pulmao_rooms) / sizeof(pulmao_rooms[0])),
      { LASER_GRAM_POSITIVE }, 1,
      ITEM_PERFORATE, LASER_PERFORATE, BOSS_ASPERGILLUS,
      "assets/sprites/tiles/leo_pulmao.png", 1 },
    { "Fase 4", phase_four_agents, 10,
      phase_four_encounters, ENCOUNTERS_OF(phase_four_encounters),
      "leo_intestino", CASE_LEO, intestino_rooms, (int)(sizeof(intestino_rooms) / sizeof(intestino_rooms[0])),
      { LASER_GRAM_POSITIVE, LASER_RESERVE }, 2,
      ITEM_NARROW, LASER_NARROW, BOSS_PSEUDOMEMBRANE,
      "assets/sprites/tiles/leo_intestino.png", 1 },
    { "Fase 5", placeholder_agents, 1,
      placeholder_encounters, ENCOUNTERS_OF(placeholder_encounters),
      "malaria", CASE_MALARIA, NULL, 0,
      { LASER_SCHIZONTICIDE }, 1,
      ITEM_RADICAL, LASER_RADICAL, BOSS_SCHIZONT,
      "assets/sprites/tiles/malaria.png", 2 },
    { "Fase 6", placeholder_agents, 1,
      placeholder_encounters, ENCOUNTERS_OF(placeholder_encounters),
      "chagas", CASE_CHAGAS, NULL, 0,
      { LASER_TRYPANOCIDE }, 1,
      ITEM_T_ATTACK, LASER_LYSE, BOSS_AMASTIGOTE_NEST,
      "assets/sprites/tiles/chagas.png", 3 },
    { "Fase 7", placeholder_agents, 1,
      placeholder_encounters, ENCOUNTERS_OF(placeholder_encounters),
      "tb", CASE_TB, NULL, 0,
      { LASER_GRAM_POSITIVE, LASER_GRAM_NEGATIVE }, 2,
      ITEM_ZIEHL, LASER_COMBINED, BOSS_GRANULOMA,
      "assets/sprites/tiles/tb.png", 4 }
};

// casos (spec §8-9): os pacientes 2 a 4 tiveram os nomes definidos na Task 14
const CaseInfo cases[CASE_COUNT] =
{
    { "leo", "Léo Martins Ferreira", 16, "", 0, 4 },
    { "malaria", "Ana Beatriz Souza", 15, "comunidade ribeirinha do Amazonas", 4, 1 },
    { "chagas", "João Pedro Almeida", 17, "interior do Pará", 5, 1 },
    { "tb", "Gabriel Rocha", 18, "São Paulo", 6, 1 }
};

// o array nasce vazio: start_phase() preenche os slots da fase em cada run
Agent agents[MAX_AGENTS];

int identified_count = 0;

// camera no canto do mundo; o update_match move ela atras do nanobo
Camera camera = { 0.0f, 0.0f };

// nenhum projetil vivo antes do primeiro disparo da partida
Projectile projectiles[MAX_PROJECTILES];

// nenhum projetil inimigo antes do primeiro ataque (#236)
EnemyShot enemy_shots[MAX_ENEMY_SHOTS];

// nenhum perigo no mapa antes do primeiro biofilme ou nuvem (#237)
Hazard hazards[MAX_HAZARDS];

// inicializar player
Nanobo player = { .x = PLAYER_START_X, .y = PLAYER_START_Y, .speed = 200.0f, .vx = 0.0f, .vy = 0.0f,
                  .facing = PLAYER_FACING_DOWN,
                  .health = PLAYER_MAX_HEALTH, .laser = LASER_GRAM_POSITIVE };
