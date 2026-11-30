// textos do fichario (contrato do 3.0, 29/11): por agente, 4 tiers, e por
// arma; tier 1 nome e forma, 2 grupo e estrutura, 3 comportamento, 4 nota
// clinica e prevencao (spec §9.3). cada frase tem fonte em conteudo-biologico.md
#include "ui.h"

#include <stddef.h>
#include <string.h>

typedef struct
{
    const char* name;
    const char* tier[4];
} CodexEntry;

// a ordem e a do encontro: bacterias do sangue, celulas, virus, fungos,
// aliados do intestino, casos 2 a 4 e o esporo do bolor
static const CodexEntry codex_entries[] =
{
    { "Staphylococcus aureus",
      { "Coco Gram+, em cachos. Forma esférica.",
        "Procarionte. Parede grossa de peptidoglicano, sem membrana externa.",
        "Forma biofilme, que dificulta o antibiótico e as defesas.",
        "Pode causar endocardite. Muitas cepas resistem à penicilina." } },
    { "Streptococcus pyogenes",
      { "Coco Gram+, em cadeias.",
        "Procarionte. Parede grossa de peptidoglicano, sem membrana externa.",
        "Adere ao tecido e produz toxinas que ferem as células.",
        "Causa faringite; o antibiótico só é usado com prescrição." } },
    { "Clostridium tetani",
      { "Bacilo Gram+, em forma de bastão.",
        "Procarionte anaeróbio; forma esporos que duram anos no solo.",
        "Entra por ferimentos; a toxina causa espasmos.",
        "Prevenção: vacina. Não passa de pessoa a pessoa." } },
    { "Escherichia coli",
      { "Bacilo Gram-, em forma de bastão.",
        "Procarionte. Parede fina sob membrana externa.",
        "No jogo, nada e persegue o Nanobô.",
        "A maioria é inofensiva no intestino; algumas cepas causam diarreia." } },
    { "Moraxella catarrhalis",
      { "Diplococo Gram-: dois cocos juntos.",
        "Procarionte. Parede fina sob membrana externa.",
        "Coloniza as vias respiratórias e causa otite em crianças.",
        "Também causa infecção pulmonar em adultos com DPOC ou defesa fraca." } },
    { "Pseudomonas aeruginosa",
      { "Bacilo Gram-, com flagelo polar.",
        "Procarionte. Parede fina sob membrana externa.",
        "Nada e forma biofilme; muitas cepas são multirresistentes.",
        "Causa infecções oportunistas, sobretudo em hospitais." } },
    { "Célula endotelial",
      { "Célula achatada que forra o vaso sanguíneo.",
        "Eucarionte com núcleo; não tem parede.",
        "Fica na parede do vaso; a lesão do endotélio inicia a coagulação.",
        "Não é alvo: feri-la custa vitais do paciente." } },
    { "Vírus respiratório",
      { "Vírus pequeno, acelular, com material genético próprio.",
        "Sem parede, ribossomos nem metabolismo próprios.",
        "O VSR funde células vizinhas num sincício gigante.",
        "Grave em bebês e idosos; antibiótico não age em vírus." } },
    { "Célula epitelial",
      { "Célula ciliada que forra os brônquios.",
        "Eucarionte com núcleo; não tem parede.",
        "Os cílios empurram o muco rumo à garganta.",
        "Preserve: o vírus usa a célula para se multiplicar." } },
    { "Levedura (Cryptococcus)",
      { "Fungo unicelular arredondado.",
        "Eucarionte: núcleo, parede de quitina e membrana com ergosterol.",
        "Brota: a célula-filha nasce grudada e depois se solta.",
        "Inalada do ambiente; não passa de pessoa a pessoa." } },
    { "Bolor (Aspergillus)",
      { "Fungo filamentoso: hifas longas.",
        "Eucarionte com parede de quitina; o conjunto é o micélio.",
        "As hifas crescem e soltam esporos no ar.",
        "Esporos inalados todo dia; não passam de pessoa a pessoa." } },
    { "Célula alveolar",
      { "Célula do alvéolo, no fundo do pulmão.",
        "Eucarionte com núcleo; não tem parede.",
        "No jogo, fica parada: preserve-a dos esporos e da hifa.",
        "Preserve: o fungo invasivo pode alcançar o vaso." } },
    { "Microbiota do intestino",
      { "Bactéria aliada do intestino.",
        "Procarionte; cada espécie tem a sua parede.",
        "Compete por espaço e nutrientes com os patógenos.",
        "Não é alvo. O antibiótico de largo espectro pode reduzi-la." } },
    { "Macrófago",
      { "Célula de defesa grande, com braços.",
        "Eucarionte com núcleo; faz parte da defesa do corpo.",
        "Engole micróbios por fagocitose.",
        "Aliado. Na TB, pode abrigar o bacilo sem matá-lo." } },
    { "Clostridioides difficile",
      { "Bacilo Gram+ formador de esporo.",
        "Procarionte anaeróbio; o esporo resiste meses no ambiente.",
        "É comensal: cresce demais quando a microbiota cai.",
        "As toxinas ferem o intestino. Não vem do antibiótico: já vivia ali." } },
    { "Esporo de C. difficile",
      { "Esporo oval e resistente do C. difficile.",
        "Forma dormente; sobrevive meses a anos no ambiente.",
        "Germina quando a microbiota do intestino cai.",
        "Enquanto dorme, resiste ao antibiótico: não é alvo." } },
    { "Plasmódio",
      { "Protozoário unicelular do gênero Plasmodium.",
        "Eucarionte; no Brasil, o P. vivax é o mais comum.",
        "Merozoítos invadem hemácias; o esquizonte estoura em ciclo.",
        "Malária: febre em ciclos. Não passa por contato." } },
    { "Hemácia infectada",
      { "Hemácia do paciente com um esquizonte dentro.",
        "Célula do sangue; o parasita usa a hemácia para se multiplicar.",
        "O esquizonte se multiplica e rompe a hemácia em ciclo.",
        "Proteja as hemácias: cada estouro derruba os vitais." } },
    { "Trypanosoma cruzi",
      { "Protozoário flagelado, alongado e móvel.",
        "Eucarionte; tripomastigota no sangue, amastigota no tecido.",
        "Persegue em arrancadas; não se divide no sangue.",
        "Chagas: barbeiro transmite pelas fezes. Melhor tratar na fase aguda." } },
    { "Ninho de amastigotas",
      { "Ninho de amastigotas dentro de uma célula.",
        "Eucariontes; multiplicam-se por divisão binária.",
        "Cresce no músculo e estoura em tripomastigotas.",
        "É o alvo do Ataque T. O Tripanocida age no sangue." } },
    { "Mycobacterium tuberculosis",
      { "Bacilo fino e curvo, de crescimento lento.",
        "BAAR: parede cerosa com ácidos micólicos; cora mal no Gram.",
        "Sobrevive dentro de macrófagos; o corpo o isola em granulomas.",
        "TB: aerossóis, 6 meses de tratamento no SUS, BCG ao nascer." } },
    { "Esporo de bolor",
      { "Esporo pequeno solto pelo bolor.",
        "Forma dormente do fungo; resiste no ambiente.",
        "Germina e vira uma colônia nova de hifas.",
        "Inalado todo dia; o risco cresce com a defesa fraca." } },
    { "Célula do fígado",
      { "Célula do fígado, volumosa e cheia de funções.",
        "Eucarionte com núcleo; não tem parede.",
        "Abriga o hipnozoíto dormente do P. vivax.",
        "Preserve: o hipnozoíto pode voltar como recaída." } },
    { "Célula do músculo",
      { "Célula muscular do coração, com fibras.",
        "Eucarionte com núcleo; não tem parede.",
        "Pode abrigar o ninho de amastigotas do T. cruzi.",
        "Preserve: a lesão no coração leva à cardiomiopatia." } }
};

int codex_agent_count(void)
{
    return (int)(sizeof(codex_entries) / sizeof(codex_entries[0]));
}

const char* codex_agent_name(int i)
{
    if (i < 0 || i >= codex_agent_count())
    {
        return NULL;
    }

    return codex_entries[i].name;
}

const char* codex_agent_text(const char* agent_name, int tier)
{
    int i;

    if (agent_name == NULL || tier < 1 || tier > 4)
    {
        return NULL;
    }

    for (i = 0; i < codex_agent_count(); i++)
    {
        if (strcmp(codex_entries[i].name, agent_name) == 0)
        {
            return codex_entries[i].tier[tier - 1];
        }
    }

    return NULL;
}

const char* codex_weapon_text(Laser laser)
{
    switch (laser)
    {
    case LASER_GRAM_POSITIVE:
        return "Regra do jogo: quebra a parede Gram+. Inspirada na penicilina.";
    case LASER_GRAM_NEGATIVE:
        return "Regra do jogo: age na membrana Gram-. Inspirada nas polimixinas.";
    case LASER_RESERVE:
        return "Regra do jogo: mata a resistente. Como os antibióticos de reserva.";
    case LASER_NEUTRALIZE:
        return "Regra do jogo: prende o vírus livre. Inspirada nos anticorpos.";
    case LASER_LYSE:
        return "Regra do jogo: destrói a célula infectada, como o linfócito T.";
    case LASER_PERFORATE:
        return "Regra do jogo: abre poros no fungo. Inspirada na anfotericina B.";
    case LASER_SCALPEL:
        return "Regra do jogo: corta fibrina e hifas. Inspirado na cirurgia.";
    case LASER_NARROW:
        return "Regra do jogo: poupa a microbiota. Como os de espectro estreito.";
    case LASER_SCHIZONTICIDE:
        return "Regra do jogo: age no esquizonte. Inspirada nos antimaláricos.";
    case LASER_RADICAL:
        return "Regra do jogo: atinge o hipnozoíto. Inspirada na fase hepática.";
    case LASER_TRYPANOCIDE:
        return "Regra do jogo: age no tripomastigota. Inspirada no benznidazol.";
    case LASER_COMBINED:
        return "Regra do jogo: 4 doses. Inspirado na isoniazida e na rifampicina.";
    default:
        return NULL;
    }
}
