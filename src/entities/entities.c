#include "entities.h"

// NULL da tabela de correntezas das fases sem correnteza (#237)
#include <stddef.h>
#include <string.h>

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

// Fase 5, malaria: esquizontes dentro das hemacias, hipnozoitos dormentes no
// figado (host negativo = dormente, sem relogio), merozoitos livres e os
// gametocitos da forma sexual (spec 01/12 §3); as celulas hospedeiras sao
// hemacias e hepatocitos (spec §8.3)
static const PhaseAgent phase_five_agents[] =
{
    { SPECIES_PLASMODIUM, "Esquizonte", 1, 11, SHAPE_NONE },
    { SPECIES_PLASMODIUM, "Esquizonte", 2, 12, SHAPE_NONE },
    { SPECIES_PLASMODIUM, "Hipnozoíto", 3, -1, SHAPE_NONE },
    { SPECIES_PLASMODIUM, "Hipnozoíto", 4, -1, SHAPE_NONE },
    { SPECIES_PLASMODIUM, "Merozoíto", 5, 0, SHAPE_NONE },
    { SPECIES_PLASMODIUM, "Merozoíto", 6, 0, SHAPE_NONE },
    // o gametócito e o merozoíto de mesmo nome de especie; quem o distingue e
    // o STAGE_GAMETOCYTE no modelo de encontro (spec 01/12 §3)
    { SPECIES_PLASMODIUM, "Gametócito", 7, 0, SHAPE_NONE },
    { SPECIES_PLASMODIUM, "Gametócito", 8, 0, SHAPE_NONE },
    { SPECIES_CELL, "Hemácia", 11, 0, SHAPE_NONE },
    { SPECIES_CELL, "Hemácia", 12, 0, SHAPE_NONE },
    { SPECIES_CELL, "Hemácia", 13, 0, SHAPE_NONE },
    { SPECIES_CELL, "Hepatócito", 14, 0, SHAPE_NONE },
    { SPECIES_CELL, "Hepatócito", 15, 0, SHAPE_NONE }
};

// Fase 6, Chagas: tripomastigotas livres no sangue, ninhos de amastigotas
// dentro das celulas do musculo e o macrofago infectado com uma amastigota
// escondida (spec 01/12 §3, spec §8.4)
static const PhaseAgent phase_six_agents[] =
{
    { SPECIES_TRYPANOSOMA, "Ninho de amastigotas", 1, 11, SHAPE_NONE },
    { SPECIES_TRYPANOSOMA, "Ninho de amastigotas", 2, 12, SHAPE_NONE },
    { SPECIES_TRYPANOSOMA, "Tripomastigota", 3, 0, SHAPE_NONE },
    { SPECIES_TRYPANOSOMA, "Tripomastigota", 4, 0, SHAPE_NONE },
    { SPECIES_TRYPANOSOMA, "Tripomastigota", 5, 0, SHAPE_NONE },
    // o macrofago infectado leva o tripomastigota escondido (host = id do
    // macrofago) e o entrega a celula do musculo ao encostar
    { SPECIES_MACROPHAGE, "Macrófago infectado", 6, 0, SHAPE_NONE },
    { SPECIES_TRYPANOSOMA, "Amastigota", 7, 6, SHAPE_NONE },
    { SPECIES_CELL, "Célula do músculo", 11, 0, SHAPE_NONE },
    { SPECIES_CELL, "Célula do músculo", 12, 0, SHAPE_NONE },
    { SPECIES_CELL, "Célula do músculo", 13, 0, SHAPE_NONE }
};

// nome do hepatocito: o hipnozoito prefere esse hospedeiro no figado (Task 11)
const char* const hepatocyte_name = "Hepatócito";

// nomes que marcam o papel especial no modelo de encontro (spec 01/12 §3)
const char* const gametocyte_name = "Gametócito";
const char* const infected_macrophage_name = "Macrófago infectado";
const char* const mdr_bacillus_name = "Bacilo MDR";

// Fase 7, tuberculose: macrofagos aliados, dois deles carregando o bacilo de
// Koch escondido, bacilos livres e o MDR (spec 01/12 §3, spec §8.5)
static const PhaseAgent phase_seven_agents[] =
{
    { SPECIES_MACROPHAGE, "Macrófago", 1, 0, SHAPE_NONE },
    { SPECIES_MACROPHAGE, "Macrófago", 2, 0, SHAPE_NONE },
    { SPECIES_MACROPHAGE, "Macrófago", 3, 0, SHAPE_NONE },
    { SPECIES_MYCOBACTERIUM, "Bacilo de Koch", 4, 1, SHAPE_BACILLUS },
    { SPECIES_MYCOBACTERIUM, "Bacilo de Koch", 5, 2, SHAPE_BACILLUS },
    { SPECIES_MYCOBACTERIUM, "Bacilo de Koch", 6, 0, SHAPE_BACILLUS },
    { SPECIES_MYCOBACTERIUM, "Bacilo de Koch", 7, 0, SHAPE_BACILLUS },
    { SPECIES_MYCOBACTERIUM, "Bacilo de Koch", 8, 0, SHAPE_BACILLUS },
    { SPECIES_MYCOBACTERIUM, "Bacilo MDR", 11, 0, SHAPE_BACILLUS },
    { SPECIES_CELL, "Célula alveolar", 9, 0, SHAPE_NONE },
    { SPECIES_CELL, "Célula alveolar", 10, 0, SHAPE_NONE }
};

// Fase 5, malaria: A = hemacia com esquizonte e vizinha; B = esquizonte e
// merozoito; C = figado com hipnozoito e merozoito; D = dois hipnozoitos;
// E = merozoito sozinho; F = hipnozoito sozinho (teste e sala segura);
// G = duas hemacias infectadas, uma saudavel e um merozoito (puzzle do ciclo);
// H = gametocito + hemacia; I = dois gametocitos (spec 01/12 §3)
// 02/12: os modelos das salas 3 e 5 (B, C, D, H, I) ganham um parasita a mais;
// A e G ficam com o puzzle do ciclo, que conta celulas no t_level
static const Encounter phase_five_encounters[] =
{
    { 2, { { ROLE_INFECTED_CELL, 0.0f, 0.0f }, { ROLE_CELL, 60.0f, 0.0f } } },
    { 4, { { ROLE_INFECTED_CELL, -50.0f, 0.0f }, { ROLE_PARASITE_FREE, 50.0f, 0.0f }, { ROLE_CELL, 0.0f, 20.0f },
           { ROLE_PARASITE_FREE, 50.0f, -60.0f } } },
    { 4, { { ROLE_CELL, 0.0f, 0.0f }, { ROLE_SPORE_DORMANT, 0.0f, 0.0f }, { ROLE_PARASITE_FREE, 50.0f, 0.0f },
           { ROLE_PARASITE_FREE, 0.0f, 70.0f } } },
    { 4, { { ROLE_CELL, 0.0f, 0.0f }, { ROLE_SPORE_DORMANT, -30.0f, 0.0f }, { ROLE_SPORE_DORMANT, 30.0f, 0.0f },
           { ROLE_SPORE_DORMANT, 0.0f, -40.0f } } },
    { 1, { { ROLE_PARASITE_FREE, 0.0f, 0.0f } } },
    { 1, { { ROLE_SPORE_DORMANT, 0.0f, 0.0f } } },
    { 4, { { ROLE_INFECTED_CELL, -60.0f, 0.0f }, { ROLE_INFECTED_CELL, 0.0f, 0.0f },
           { ROLE_CELL, 60.0f, 0.0f }, { ROLE_PARASITE_FREE, 0.0f, 30.0f } } },
    { 3, { { ROLE_GAMETOCYTE, 0.0f, 0.0f }, { ROLE_CELL, 60.0f, 0.0f },
           { ROLE_GAMETOCYTE, -60.0f, 40.0f } } },
    { 3, { { ROLE_GAMETOCYTE, -40.0f, 0.0f }, { ROLE_GAMETOCYTE, 40.0f, 0.0f },
           { ROLE_GAMETOCYTE, 0.0f, 60.0f } } }
};

// Fase 6, Chagas: A = celula com ninho e vizinha; B = tripomastigota e celula;
// C = dois tripomastigotas; D = ninho e tripomastigota; E = tripomastigota
// sozinho; F = ninho sozinho; G = interceptar (livres e celulas);
// H = macrofago infectado + 2 celulas do musculo; I = macrofago infectado +
// tripomastigota (spec 01/12 §3)
// 02/12: os modelos das salas 3 e 5 (B, C, D, H, I) ganham um tripomastigota a
// mais; A e G ficam com o puzzle do interceptar
static const Encounter phase_six_encounters[] =
{
    { 2, { { ROLE_INFECTED_CELL, 0.0f, 0.0f }, { ROLE_CELL, 60.0f, 0.0f } } },
    { 3, { { ROLE_PARASITE_FREE, -40.0f, 0.0f }, { ROLE_CELL, 40.0f, 0.0f },
           { ROLE_PARASITE_FREE, 0.0f, 70.0f } } },
    { 3, { { ROLE_PARASITE_FREE, -40.0f, -20.0f }, { ROLE_PARASITE_FREE, 40.0f, 20.0f },
           { ROLE_PARASITE_FREE, 0.0f, 60.0f } } },
    { 3, { { ROLE_INFECTED_CELL, 0.0f, 0.0f }, { ROLE_PARASITE_FREE, 50.0f, 0.0f },
           { ROLE_PARASITE_FREE, -50.0f, 50.0f } } },
    { 1, { { ROLE_PARASITE_FREE, 0.0f, 0.0f } } },
    { 1, { { ROLE_INFECTED_CELL, 0.0f, 0.0f } } },
    { 4, { { ROLE_PARASITE_FREE, -60.0f, 0.0f }, { ROLE_PARASITE_FREE, 0.0f, 0.0f },
           { ROLE_CELL, 40.0f, 40.0f }, { ROLE_CELL, -40.0f, 40.0f } } },
    { 4, { { ROLE_INFECTED_MACROPHAGE, 0.0f, 0.0f }, { ROLE_CELL, 60.0f, 0.0f },
           { ROLE_CELL, -60.0f, 0.0f }, { ROLE_PARASITE_FREE, 0.0f, 70.0f } } },
    { 3, { { ROLE_INFECTED_MACROPHAGE, 0.0f, 0.0f }, { ROLE_PARASITE_FREE, 60.0f, 0.0f },
           { ROLE_PARASITE_FREE, -60.0f, 0.0f } } }
};

// Fase 7, tuberculose: A = bacilo livre com macrofago; B = macrofago com
// bacilo escondido e um livre; C = dois macrofagos; D = dois macrofagos com
// bacilos (estacao de Ziehl-Neelsen); E = dois bacilos livres; F = macrofago;
// G = bacilo livre sozinho; H = MDR + macrofago; I = MDR + bacilo livre
// (spec 01/12 §3)
// 02/12: os modelos das salas 3 e 5 ganham um bacilo livre a mais; em D, que ja
// tem as 4 vagas, um macrofago vira o bacilo (a contagem de hostis sobe 1)
static const Encounter phase_seven_encounters[] =
{
    { 3, { { ROLE_PARASITE_FREE, 0.0f, 0.0f }, { ROLE_MACROPHAGE, 50.0f, 0.0f },
           { ROLE_PARASITE_FREE, 0.0f, 70.0f } } },
    { 4, { { ROLE_MACROPHAGE, -40.0f, 0.0f }, { ROLE_HOST_PARASITE, 0.0f, 0.0f },
           { ROLE_PARASITE_FREE, 40.0f, 20.0f }, { ROLE_PARASITE_FREE, -50.0f, 60.0f } } },
    { 4, { { ROLE_MACROPHAGE, -50.0f, 0.0f }, { ROLE_MACROPHAGE, 50.0f, 0.0f },
           { ROLE_HOST_PARASITE, 0.0f, 0.0f }, { ROLE_PARASITE_FREE, 0.0f, 70.0f } } },
    { 4, { { ROLE_MACROPHAGE, -60.0f, 0.0f }, { ROLE_PARASITE_FREE, 60.0f, 0.0f },
           { ROLE_HOST_PARASITE, -60.0f, 0.0f }, { ROLE_HOST_PARASITE, 60.0f, 0.0f } } },
    { 2, { { ROLE_PARASITE_FREE, -40.0f, 0.0f }, { ROLE_PARASITE_FREE, 40.0f, 0.0f } } },
    { 1, { { ROLE_MACROPHAGE, 0.0f, 0.0f } } },
    { 1, { { ROLE_PARASITE_FREE, 0.0f, 0.0f } } },
    { 3, { { ROLE_MDR, 0.0f, 0.0f }, { ROLE_MACROPHAGE, 60.0f, 0.0f },
           { ROLE_PARASITE_FREE, -60.0f, 0.0f } } },
    { 3, { { ROLE_MDR, 0.0f, 0.0f }, { ROLE_PARASITE_FREE, 60.0f, 0.0f },
           { ROLE_PARASITE_FREE, -60.0f, 60.0f } } }
};

// Figado (segundo orgao da malaria, spec de conteudo de 01/12 §1.3 e §3):
// hipnozoitos dormentes e escondidos no hepatocito, o esquizonte hepatico (que
// torna a celula hospedeira uma celula infectada) e merozoitos livres
static const PhaseAgent phase_liver_agents[] =
{
    { SPECIES_PLASMODIUM, "Hipnozoíto", 1, -1, SHAPE_NONE },
    { SPECIES_PLASMODIUM, "Hipnozoíto", 2, -1, SHAPE_NONE },
    { SPECIES_PLASMODIUM, "Hipnozoíto", 3, 11, SHAPE_NONE },
    { SPECIES_PLASMODIUM, "Hipnozoíto", 4, 12, SHAPE_NONE },
    { SPECIES_PLASMODIUM, "Esquizonte", 5, 13, SHAPE_NONE },
    { SPECIES_PLASMODIUM, "Merozoíto", 6, 0, SHAPE_NONE },
    { SPECIES_PLASMODIUM, "Merozoíto", 7, 0, SHAPE_NONE },
    { SPECIES_CELL, "Hepatócito", 11, 0, SHAPE_NONE },
    { SPECIES_CELL, "Hepatócito", 12, 0, SHAPE_NONE },
    { SPECIES_CELL, "Hepatócito", 13, 0, SHAPE_NONE },
    { SPECIES_CELL, "Hepatócito", 14, 0, SHAPE_NONE },
    { SPECIES_CELL, "Hepatócito", 15, 0, SHAPE_NONE }
};

// A = hepatocito com hipnozoito + merozoito; B = esquizonte hepatico (o
// hepatocito infectado) + hepatocito; C = 2 hipnozoitos dormentes; D =
// merozoito sozinho; E = hepatocito com hipnozoito (puzzle); F = o dormente
// sozinho (sala segura e teste). 02/12: um parasita a mais nas salas 3 e 5
static const Encounter phase_liver_encounters[] =
{
    { 4, { { ROLE_CELL, -40.0f, 0.0f }, { ROLE_HOST_PARASITE, -40.0f, 0.0f },
           { ROLE_PARASITE_FREE, 40.0f, 0.0f }, { ROLE_PARASITE_FREE, 40.0f, 70.0f } } },
    { 3, { { ROLE_INFECTED_CELL, -40.0f, 0.0f }, { ROLE_CELL, 40.0f, 0.0f },
           { ROLE_HOST_PARASITE, 0.0f, 70.0f } } },
    { 3, { { ROLE_SPORE_DORMANT, -40.0f, 0.0f }, { ROLE_SPORE_DORMANT, 40.0f, 0.0f },
           { ROLE_SPORE_DORMANT, 0.0f, 60.0f } } },
    { 2, { { ROLE_PARASITE_FREE, 0.0f, 0.0f }, { ROLE_PARASITE_FREE, 70.0f, 0.0f } } },
    { 2, { { ROLE_CELL, 0.0f, 0.0f }, { ROLE_HOST_PARASITE, 0.0f, 0.0f } } },
    { 1, { { ROLE_SPORE_DORMANT, 0.0f, 0.0f } } }
};

// Porta de entrada do Chagas (spec de conteudo de 01/12 §1.3 e §3): a derme
// com celulas da pele, o macrofago infectado e os tripomastigotas livres
static const PhaseAgent phase_entry_agents[] =
{
    { SPECIES_TRYPANOSOMA, "Ninho de amastigotas", 1, 11, SHAPE_NONE },
    { SPECIES_TRYPANOSOMA, "Ninho de amastigotas", 2, 12, SHAPE_NONE },
    { SPECIES_TRYPANOSOMA, "Tripomastigota", 3, 0, SHAPE_NONE },
    { SPECIES_TRYPANOSOMA, "Tripomastigota", 4, 0, SHAPE_NONE },
    { SPECIES_TRYPANOSOMA, "Tripomastigota", 5, 0, SHAPE_NONE },
    { SPECIES_MACROPHAGE, "Macrófago infectado", 6, 0, SHAPE_NONE },
    { SPECIES_TRYPANOSOMA, "Amastigota", 7, 6, SHAPE_NONE },
    { SPECIES_CELL, "Célula da pele", 11, 0, SHAPE_NONE },
    { SPECIES_CELL, "Célula da pele", 12, 0, SHAPE_NONE },
    { SPECIES_CELL, "Célula da pele", 13, 0, SHAPE_NONE },
    { SPECIES_CELL, "Célula da pele", 14, 0, SHAPE_NONE }
};

// A = tripomastigota + celula; B = 2 tripomastigotas; C = macrofago infectado
// + celula; D = ninho + tripomastigota (a celula que abriga o ninho entra
// junto); E = tripomastigota sozinho; F = interceptar (2 livres e 2 celulas)
// 02/12: um tripomastigota a mais nas salas 3 e 5; E e F ficam com o puzzle
static const Encounter phase_entry_encounters[] =
{
    { 3, { { ROLE_PARASITE_FREE, -40.0f, 0.0f }, { ROLE_CELL, 40.0f, 0.0f },
           { ROLE_PARASITE_FREE, 0.0f, 70.0f } } },
    { 3, { { ROLE_PARASITE_FREE, -40.0f, -20.0f }, { ROLE_PARASITE_FREE, 40.0f, 20.0f },
           { ROLE_PARASITE_FREE, 0.0f, 60.0f } } },
    { 3, { { ROLE_INFECTED_MACROPHAGE, 0.0f, 0.0f }, { ROLE_CELL, 60.0f, 0.0f },
           { ROLE_PARASITE_FREE, -60.0f, 60.0f } } },
    { 4, { { ROLE_CELL, -40.0f, 0.0f }, { ROLE_HOST_PARASITE, -40.0f, 0.0f },
           { ROLE_PARASITE_FREE, 40.0f, 0.0f }, { ROLE_PARASITE_FREE, 40.0f, 70.0f } } },
    { 1, { { ROLE_PARASITE_FREE, 0.0f, 0.0f } } },
    { 4, { { ROLE_PARASITE_FREE, -60.0f, 0.0f }, { ROLE_PARASITE_FREE, 0.0f, 0.0f },
           { ROLE_CELL, 40.0f, 40.0f }, { ROLE_CELL, -40.0f, 40.0f } } }
};

// Linfonodo hilar (segundo orgao da TB, spec de conteudo de 01/12 §1.3 e §3):
// macrofagos com o bacilo escondido, bacilos livres e o MDR; a celula
// endotelial forra o seio linfatico da arena
static const PhaseAgent phase_node_agents[] =
{
    { SPECIES_MYCOBACTERIUM, "Bacilo de Koch", 1, 31, SHAPE_BACILLUS },
    { SPECIES_MYCOBACTERIUM, "Bacilo de Koch", 2, 32, SHAPE_BACILLUS },
    { SPECIES_MYCOBACTERIUM, "Bacilo de Koch", 3, 0, SHAPE_BACILLUS },
    { SPECIES_MYCOBACTERIUM, "Bacilo de Koch", 4, 0, SHAPE_BACILLUS },
    { SPECIES_MYCOBACTERIUM, "Bacilo MDR", 5, 0, SHAPE_BACILLUS },
    { SPECIES_MACROPHAGE, "Macrófago", 31, 0, SHAPE_NONE },
    { SPECIES_MACROPHAGE, "Macrófago", 32, 0, SHAPE_NONE },
    { SPECIES_MACROPHAGE, "Macrófago", 33, 0, SHAPE_NONE },
    { SPECIES_CELL, "Célula endotelial", 11, 0, SHAPE_NONE },
    { SPECIES_CELL, "Célula endotelial", 12, 0, SHAPE_NONE }
};

// A = macrofago com bacilo + bacilo livre; B = 2 macrofagos; C = MDR +
// macrofago; D = 2 bacilos livres; E = estacao ZN (2 macrofagos com bacilo);
// F = macrofago sozinho (sala de recompensa)
// 02/12: um bacilo livre a mais nas salas 3 e 5; E e F ficam com o puzzle
static const Encounter phase_node_encounters[] =
{
    { 4, { { ROLE_MACROPHAGE, -40.0f, 0.0f }, { ROLE_HOST_PARASITE, -40.0f, 0.0f },
           { ROLE_PARASITE_FREE, 40.0f, 0.0f }, { ROLE_PARASITE_FREE, 40.0f, 70.0f } } },
    { 3, { { ROLE_MACROPHAGE, -50.0f, 0.0f }, { ROLE_MACROPHAGE, 50.0f, 0.0f },
           { ROLE_PARASITE_FREE, 0.0f, -70.0f } } },
    { 3, { { ROLE_MDR, 0.0f, 0.0f }, { ROLE_MACROPHAGE, 60.0f, 0.0f },
           { ROLE_PARASITE_FREE, -60.0f, 60.0f } } },
    { 3, { { ROLE_PARASITE_FREE, -40.0f, 0.0f }, { ROLE_PARASITE_FREE, 40.0f, 0.0f },
           { ROLE_PARASITE_FREE, 0.0f, 70.0f } } },
    { 4, { { ROLE_MACROPHAGE, -60.0f, 0.0f }, { ROLE_MACROPHAGE, 60.0f, 0.0f },
           { ROLE_HOST_PARASITE, -60.0f, 0.0f }, { ROLE_HOST_PARASITE, 60.0f, 0.0f } } },
    { 1, { { ROLE_MACROPHAGE, 0.0f, 0.0f } } }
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

// salas dos casos 2 a 4 (Task 11): seis salas e o chefe, uma tela por sala; o
// desvio opcional _d entra no fim, como nas salas do Leo (spec 01/12 §1.4)
static const char* const malaria_rooms[] =
{
    "assets/salas/malaria/malaria_1.txt",
    "assets/salas/malaria/malaria_2.txt",
    "assets/salas/malaria/malaria_3.txt",
    "assets/salas/malaria/malaria_4.txt",
    "assets/salas/malaria/malaria_5.txt",
    "assets/salas/malaria/malaria_6.txt",
    "assets/salas/malaria/malaria_7.txt",
    "assets/salas/malaria/malaria_d.txt"
};

static const char* const chagas_rooms[] =
{
    "assets/salas/chagas/chagas_1.txt",
    "assets/salas/chagas/chagas_2.txt",
    "assets/salas/chagas/chagas_3.txt",
    "assets/salas/chagas/chagas_4.txt",
    "assets/salas/chagas/chagas_5.txt",
    "assets/salas/chagas/chagas_6.txt",
    "assets/salas/chagas/chagas_7.txt",
    "assets/salas/chagas/chagas_d.txt"
};

static const char* const tb_rooms[] =
{
    "assets/salas/tb/tb_1.txt",
    "assets/salas/tb/tb_2.txt",
    "assets/salas/tb/tb_3.txt",
    "assets/salas/tb/tb_4.txt",
    "assets/salas/tb/tb_5.txt",
    "assets/salas/tb/tb_6.txt",
    "assets/salas/tb/tb_7.txt",
    "assets/salas/tb/tb_d.txt"
};

// segundo orgao dos casos 2 a 4 (spec de conteudo de 01/12, §1.4): seis salas e
// o chefe, mais o desvio _d; os arquivos sao os que as salas ja desenharam
static const char* const figado_rooms[] =
{
    "assets/salas/malaria/figado_1.txt",
    "assets/salas/malaria/figado_2.txt",
    "assets/salas/malaria/figado_3.txt",
    "assets/salas/malaria/figado_4.txt",
    "assets/salas/malaria/figado_5.txt",
    "assets/salas/malaria/figado_6.txt",
    "assets/salas/malaria/figado_d.txt"
};

static const char* const entrada_rooms[] =
{
    "assets/salas/chagas/entrada_1.txt",
    "assets/salas/chagas/entrada_2.txt",
    "assets/salas/chagas/entrada_3.txt",
    "assets/salas/chagas/entrada_4.txt",
    "assets/salas/chagas/entrada_5.txt",
    "assets/salas/chagas/entrada_6.txt",
    "assets/salas/chagas/entrada_d.txt"
};

static const char* const linfonodo_rooms[] =
{
    "assets/salas/tb/linfonodo_1.txt",
    "assets/salas/tb/linfonodo_2.txt",
    "assets/salas/tb/linfonodo_3.txt",
    "assets/salas/tb/linfonodo_4.txt",
    "assets/salas/tb/linfonodo_5.txt",
    "assets/salas/tb/linfonodo_6.txt",
    "assets/salas/tb/linfonodo_d.txt"
};

// quantas linhas a tabela tem, sem contar a mao
#define ENCOUNTERS_OF(table) ((int)(sizeof(table) / sizeof(table[0])))

// orgaos 4 a 6 ainda sem conteudo (contrato, 29/11): uma celula do paciente
// para o build passar; a Task 11 preenche membros e encontros
static const PhaseAgent placeholder_agents[] =
{
    { SPECIES_CELL, "Célula endotelial", 1, 0, SHAPE_NONE }
};

static const Encounter placeholder_encounters[] =
{
    { 1, { { ROLE_CELL, 0.0f, 0.0f } } }
};

// a ordem das fases e a ordem dos orgaos (0 sangue ... 9 linfonodo); a rota do
// Leo joga os quatro primeiros (phase_count() em gameplay.c) e os casos 2 a 4
// jogam o segundo orgao (7 a 9) e depois o de hoje. os orgaos 0 a 3 tem as
// dungeons do Leo (Task 10); o nome do arquivo usa o nome curto do orgao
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
    { "Fase 5", phase_five_agents, (int)(sizeof(phase_five_agents) / sizeof(phase_five_agents[0])),
      phase_five_encounters, ENCOUNTERS_OF(phase_five_encounters),
      "malaria", CASE_MALARIA, malaria_rooms,
      (int)(sizeof(malaria_rooms) / sizeof(malaria_rooms[0])),
      { LASER_SCHIZONTICIDE }, 1,
      ITEM_NONE, LASER_RADICAL, BOSS_SCHIZONT,
      "assets/sprites/tiles/malaria.png", 2 },
    { "Fase 6", phase_six_agents, (int)(sizeof(phase_six_agents) / sizeof(phase_six_agents[0])),
      phase_six_encounters, ENCOUNTERS_OF(phase_six_encounters),
      "chagas", CASE_CHAGAS, chagas_rooms,
      (int)(sizeof(chagas_rooms) / sizeof(chagas_rooms[0])),
      { LASER_TRYPANOCIDE }, 1,
      ITEM_NONE, LASER_LYSE, BOSS_AMASTIGOTE_NEST,
      "assets/sprites/tiles/chagas.png", 3 },
    { "Fase 7", phase_seven_agents, (int)(sizeof(phase_seven_agents) / sizeof(phase_seven_agents[0])),
      phase_seven_encounters, ENCOUNTERS_OF(phase_seven_encounters),
      "tb", CASE_TB, tb_rooms,
      (int)(sizeof(tb_rooms) / sizeof(tb_rooms[0])),
      { LASER_GRAM_POSITIVE, LASER_GRAM_NEGATIVE, LASER_RESERVE }, 3,
      ITEM_ZIEHL, LASER_COMBINED, BOSS_GRANULOMA,
      "assets/sprites/tiles/tb.png", 4 },
    // segundo orgao dos casos 2 a 4 (spec de conteudo de 01/12, §1.1): ele
    // vem primeiro na run e entrega o item do caso; o orgao de hoje herda
    { "Fase 8", phase_liver_agents, (int)(sizeof(phase_liver_agents) / sizeof(phase_liver_agents[0])),
      phase_liver_encounters, ENCOUNTERS_OF(phase_liver_encounters),
      "malaria_figado", CASE_MALARIA, figado_rooms,
      (int)(sizeof(figado_rooms) / sizeof(figado_rooms[0])),
      { LASER_SCHIZONTICIDE }, 1,
      ITEM_RADICAL, LASER_RADICAL, BOSS_MEROSOME,
      "assets/sprites/tiles/malaria_figado.png", 2 },
    { "Fase 9", phase_entry_agents, (int)(sizeof(phase_entry_agents) / sizeof(phase_entry_agents[0])),
      phase_entry_encounters, ENCOUNTERS_OF(phase_entry_encounters),
      "chagas_entrada", CASE_CHAGAS, entrada_rooms,
      (int)(sizeof(entrada_rooms) / sizeof(entrada_rooms[0])),
      { LASER_TRYPANOCIDE }, 1,
      ITEM_T_ATTACK, LASER_LYSE, BOSS_CHAGOMA,
      "assets/sprites/tiles/chagas_entrada.png", 3 },
    { "Fase 10", phase_node_agents, (int)(sizeof(phase_node_agents) / sizeof(phase_node_agents[0])),
      phase_node_encounters, ENCOUNTERS_OF(phase_node_encounters),
      "tb_linfonodo", CASE_TB, linfonodo_rooms,
      (int)(sizeof(linfonodo_rooms) / sizeof(linfonodo_rooms[0])),
      { LASER_GRAM_POSITIVE, LASER_GRAM_NEGATIVE, LASER_RESERVE }, 3,
      ITEM_NONE, LASER_COMBINED, BOSS_CASEOUS_NODE,
      "assets/sprites/tiles/tb_linfonodo.png", 4 }
};

// casos (spec §8-9): os pacientes 2 a 4 tiveram os nomes definidos na Task 14;
// cada um joga dois orgaos (o novo primeiro), sem tela de rota
const CaseInfo cases[CASE_COUNT] =
{
    { "leo", "Léo Martins Ferreira", 16, "", 0, 4, -1, "o", "Léo" },
    { "malaria", "Ana Beatriz Souza", 15, "comunidade ribeirinha do Amazonas", 7, 2, 4, "a", "Ana" },
    { "chagas", "João Pedro Almeida", 17, "interior do Pará", 8, 2, 5, "o", "João" },
    { "tb", "Gabriel Rocha", 18, "São Paulo", 6, 2, 9, "o", "Gabriel" }
};

// chaves do fichario na ordem das fichas do codex.c (29/11, addendum de 02/12):
// o codex.c guarda so os textos, por indice; o nome que o jogo usa em todo
// agente e chefe e esta chave. Um nome que nasce sem chave fica sem ficha no
// FICHARIO, e o t3 confere as duas pontas
static const char* const codex_keys[] =
{
    "Staphylococcus aureus",
    "Streptococcus pyogenes",
    "Clostridium tetani",
    "Escherichia coli",
    "Moraxella catarrhalis",
    "Pseudomonas aeruginosa",
    "Célula endotelial",
    "VSR",
    "Célula epitelial",
    "Levedura (Cryptococcus)",
    "Bolor (Aspergillus)",
    "Célula alveolar",
    "Microbiota do intestino",
    "Macrófago",
    "Clostridioides difficile",
    "Esporo de C. difficile",
    "Merozoíto",
    "Hemácia",
    "Tripomastigota",
    "Ninho de amastigotas",
    "Bacilo de Koch",
    "Esporo de bolor",
    "Hepatócito",
    "Célula do músculo",
    "Célula intestinal",
    "Esporozoíto",
    "Esquizonte",
    "Hipnozoíto",
    "Gametócito",
    "Amastigota",
    "Macrófago infectado",
    "Bacilo MDR",
    "BAAR",
    "MDR e adesão",
    "Sinal de Romaña",
    "Complexo de Ghon",
    "Vegetação da endocardite",
    "Sincício do VSR",
    "Colônia de Aspergillus",
    "Pseudomembrana do C. difficile",
    "Esquizonte da malária",
    "Granuloma da tuberculose",
    "Merossomo",
    "Chagoma de inoculação",
    "Linfonodo caseoso",
    "Célula da pele",
    "êmbolo"
};

int codex_key_count(void)
{
    return (int)(sizeof(codex_keys) / sizeof(codex_keys[0]));
}

const char* codex_key_name(int i)
{
    if (i < 0 || i >= codex_key_count())
    {
        return NULL;
    }

    return codex_keys[i];
}

int codex_key_index(const char* name)
{
    int i;

    if (name == NULL)
    {
        return -1;
    }

    for (i = 0; i < codex_key_count(); i++)
    {
        if (strcmp(codex_keys[i], name) == 0)
        {
            return i;
        }
    }

    return -1;
}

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
