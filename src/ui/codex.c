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
// aliados do intestino, casos 2 a 4, as formas novas do 01/12, as fichas de
// conceito e os dez chefes (e, no fim, a celula da pele do segundo orgao do
// Chagas); o nome e a chave do agente na fase (codex_note)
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
    { "VSR",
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
    { "Merozoíto",
      { "Forma do plasmódio que invade a hemácia.",
        "Eucarionte; no Brasil, o P. vivax é o mais comum.",
        "Merozoítos invadem hemácias; o esquizonte estoura em ciclo.",
        "Malária: febre em ciclos. Não passa por contato." } },
    { "Hemácia",
      { "Hemácia do paciente; pode abrigar um esquizonte.",
        "Célula do sangue; o parasita a usa para se multiplicar.",
        "O esquizonte se multiplica e rompe a hemácia em ciclo.",
        "Proteja as hemácias: cada estouro derruba os vitais." } },
    { "Tripomastigota",
      { "Protozoário flagelado, alongado e móvel.",
        "Eucarionte; tripomastigota no sangue, amastigota no tecido.",
        "Persegue em arrancadas; não se divide no sangue.",
        "Chagas: barbeiro transmite pelas fezes. Melhor tratar na fase aguda." } },
    { "Ninho de amastigotas",
      { "Ninho de amastigotas dentro de uma célula.",
        "O Ataque T destrói a célula que abriga o ninho.",
        "Cresce no músculo e estoura em tripomastigotas.",
        "Chagas se trata melhor na fase aguda, com benznidazol." } },
    { "Bacilo de Koch",
      { "Bacilo fino e curvo, de crescimento lento.",
        "BAAR: parede cerosa com ácidos micólicos; cora mal no Gram.",
        "Sobrevive dentro de macrófagos; o corpo o isola em granulomas.",
        "TB: aerossóis, 6 meses de tratamento no SUS, BCG ao nascer." } },
    { "Esporo de bolor",
      { "Esporo pequeno solto pelo bolor.",
        "Forma dormente do fungo; resiste no ambiente.",
        "Germina e vira uma colônia nova de hifas.",
        "Inalado todo dia; o risco cresce com a defesa fraca." } },
    { "Hepatócito",
      { "Célula do fígado, volumosa e cheia de funções.",
        "Eucarionte com núcleo; não tem parede.",
        "Abriga o hipnozoíto dormente do P. vivax.",
        "Preserve: o hipnozoíto pode voltar como recaída." } },
    { "Célula do músculo",
      { "Célula muscular do coração, com fibras.",
        "Eucarionte com núcleo; não tem parede.",
        "Pode abrigar o ninho de amastigotas do T. cruzi.",
        "Preserve: a lesão no coração leva à cardiomiopatia." } },
    // celula que faltava na aba: o intestino do caso 1
    { "Célula intestinal",
      { "Célula que forra o intestino, com vilos.",
        "Eucarionte com núcleo; não tem parede.",
        "O C. difficile e as toxinas ferem esta célula.",
        "Preserve: a lesão dela abre a porta para a toxina." } },
    // formas do ciclo que o 01/12 põe no jogo
    { "Esporozoíto",
      { "Forma do plasmódio que o mosquito injeta no sangue.",
        "Eucarionte; chega ao fígado e entra no hepatócito.",
        "No hepatócito vira esquizonte ou hipnozoíto dormente.",
        "A malária não passa por contato: vem da picada do Anopheles." } },
    { "Esquizonte",
      { "Forma do plasmódio que se multiplica dentro da célula.",
        "Eucarionte; no fígado e na hemácia, cheio de merozoítos.",
        "No fígado vira esquizonte hepático; na hemácia estoura em ciclo.",
        "O Esquizonticida age nele. A febre vem do estouro sincronizado." } },
    { "Hipnozoíto",
      { "Forma dormente do P. vivax no hepatócito.",
        "Eucarionte, parado por meses; o esporozoíto o origina.",
        "Dorme no fígado e pode voltar: é a recaída da malária.",
        "Só a Cura radical o atinge. Sem ela, a doença volta." } },
    { "Gametócito",
      { "Forma sexual do plasmódio na hemácia, redonda no P. vivax.",
        "Eucarionte; nasce da forma assexuada na hemácia.",
        "Não ataca: foge para a borda, esperando o mosquito.",
        "O mosquito leva esta forma. A Cura radical o elimina." } },
    { "Amastigota",
      { "Forma do T. cruzi dentro da célula: redonda, sem flagelo.",
        "Eucarionte; multiplica-se por divisão binária no tecido.",
        "Forma o ninho no músculo e volta a tripomastigota.",
        "O Ataque T destrói a célula com o ninho. Tratar na fase aguda." } },
    { "Macrófago infectado",
      { "Macrófago com amastigotas dentro, no coração e na pele.",
        "Eucarionte de defesa; o T. cruzi escapa da fagocitose.",
        "Anda devagar até a célula do músculo e passa o ninho.",
        "O Ataque T o elimina. Tirar um macrófago custa vitais." } },
    { "Bacilo MDR",
      { "Bacilo de Koch multirresistente no pulmão e no linfonodo.",
        "BAAR; a resistência veio de tratamento irregular.",
        "Pede 6 doses seguidas: pausa longa o torna resistente.",
        "Tratamento irregular gera MDR. Só a Reserva o elimina." } },
    // fichas de conceito da TB e do Chagas (spec de conteudo, §4)
    { "BAAR",
      { "No Ziehl-Neelsen fica vermelha; o resto fica azul.",
        "A parede cerosa de ácidos micólicos retém o corante.",
        "O Gram fica inconclusivo: o jogo pede a coloração certa.",
        "Não é Gram-: a micobactéria é BAAR, e o Gram falha." } },
    { "MDR e adesão",
      { "Multirresistente: sobrevive aos remédios comuns da TB.",
        "Nasce de tratamento irregular, com doses atrasadas ou paradas.",
        "Pede 6 doses seguidas; a pausa longa o torna resistente.",
        "Adesão até o fim evita a MDR. Só a Reserva o elimina." } },
    { "Sinal de Romaña",
      { "Inchaço de uma pálpebra, na porta de entrada do Chagas.",
        "Não é o parasita: é a inflamação da mucosa invadida.",
        "Marca a fase aguda: nela o Tripanocida vale mais.",
        "Chagas se trata melhor na fase aguda, com benznidazol." } },
    { "Complexo de Ghon",
      { "Foco no pulmão mais o linfonodo que o drena.",
        "Lesão calcificada que guarda bacilos viáveis por anos.",
        "No jogo, liga o pulmão ao linfonodo hilar do caso.",
        "Pode reativar anos depois: tratar com o esquema completo." } },
    // os dez chefes: o que era, por que a arma funcionou e o tratamento
    // (a ficha dos resultados usa os tiers 1, 2 e 4)
    { "Vegetação da endocardite",
      { "Vegetação na válvula: plaquetas e fibrina em volta de bactérias.",
        "A capa de fibrina barra o antibiótico; o Bisturi a corta.",
        "Solta cocos e êmbolos que fogem pela corrente.",
        "Antibiótico por semanas; cirurgia quando o caso pede." } },
    { "Sincício do VSR",
      { "No brônquio, célula gigante com vários núcleos, fundida pelo VSR.",
        "Os núcleos são o alvo: o Ataque T destrói a célula fundida.",
        "Solta vírus livres: neutralize antes que infectem as vizinhas.",
        "Antibiótico não age em vírus; a defesa fraca pesa." } },
    { "Colônia de Aspergillus",
      { "Colônia invasiva de hifas, correndo para o vaso.",
        "O Bisturi corta as amarras; a Perfuração fura o núcleo.",
        "Solta leques de esporos; a hifa cresce para o vaso.",
        "Antifúngico quando o caso pede; a cirurgia é uma opção." } },
    { "Pseudomembrana do C. difficile",
      { "Placa de fibrina, células mortas e leucócitos no intestino.",
        "O Espectro estreito acerta o C. difficile e poupa a microbiota.",
        "As toxinas deixam o chão lento; esporos acordam sem aliados.",
        "C. difficile já vivia ali: cresce quando a microbiota cai." } },
    { "Esquizonte da malária",
      { "Esquizonte que estoura as hemácias em ondas sincronizadas.",
        "O Esquizonticida age nele; proteja as hemácias do estouro.",
        "Ondas de merozoítos; hipnozoíto deixado volta na 2ª fase.",
        "Antimaláricos; o hipnozoíto pede um remédio à parte." } },
    { "Granuloma da tuberculose",
      { "No pulmão, muralha de macrófagos (defesa) com centro caseoso.",
        "Leia os macrófagos e use o Tratamento combinado no centro.",
        "O centro abre e os bacilos escapam: contenha a disseminação.",
        "Seis meses ou mais, sem parar. Vacina BCG ao nascer." } },
    // os tres chefes do segundo orgao (spec de conteudo, §2)
    { "Merossomo",
      { "Vesícula do hepatócito que leva merozoítos ao sinusoide.",
        "Brota a cada 7 s: só na membrana aberta as armas agem.",
        "Solta 3 merozoítos por brotamento; o sinusoide empurra.",
        "Antimaláricos da fase hepática da malária." } },
    { "Chagoma de inoculação",
      { "Nódulo inflamatório na pele, na entrada do parasita.",
        "Cada nódulo pede leitura e Ataque T; sem nódulos, o núcleo abre.",
        "Incha e solta tripomastigotas; o anel fere a cada 5 s.",
        "Na pálpebra é o sinal de Romaña. Tratar na fase aguda." } },
    { "Linfonodo caseoso",
      { "Linfonodo hilar com necrose caseosa e cápsula fibrosa.",
        "A cápsula só cai com doses do Combinado em ritmo, sem pausa.",
        "Drena bacilos pela linfa e cospe material caseoso.",
        "Mesmo esquema combinado, com adesão até o fim." } },
    // a celula da derme, que o segundo orgao do Chagas usa nas salas
    { "Célula da pele",
      { "Célula da derme, entre as fibras de colágeno.",
        "Eucarionte com núcleo; não tem parede.",
        "Na porta de entrada, pode abrigar o T. cruzi.",
        "O chagoma é a inflamação da entrada; preserve a célula." } }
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
