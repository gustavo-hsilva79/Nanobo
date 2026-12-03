// textos do fichario (contrato do 3.0, 29/11): por agente, 4 tiers, e por
// arma; tier 1 nome e forma, 2 grupo e estrutura, 3 comportamento, 4 nota
// clinica e prevencao (spec §9.3). cada frase tem fonte em conteudo-biologico.md
#include "ui.h"

#include <stddef.h>
#include <string.h>

// a ficha guarda so os textos; o nome vem de codex_key_name(i), a mesma
// chave que o gameplay grava em codex_note (entities.c)
typedef struct
{
    const char* tier[4];
} CodexEntry;

// a ordem e a do encontro: bacterias do sangue, celulas, virus, fungos,
// aliados do intestino, casos 2 a 4, as formas novas do 01/12, as fichas de
// conceito e os dez chefes (e, no fim, a celula da pele do segundo orgao do
// Chagas); o nome e a chave do agente na fase (codex_note)
static const CodexEntry codex_entries[] =
{
    {
      { "Coco Gram+ em cachos, com forma esférica. A cor roxa vem do corante de Gram, não da bactéria: ela nasce cinza e é tingida na leitura.",
        "Procarionte: tem parede grossa de peptidoglicano e não tem membrana externa. É essa parede que segura o cristal violeta na coloração.",
        "Forma biofilme, uma camada pegajosa que dificulta a ação do antibiótico e das defesas. Muitos colonizadores da endocardite vivem assim.",
        "Pode causar endocardite, sobretudo em válvula já lesada. Muitas cepas resistem à penicilina, por isso o antibiótico real só vale com prescrição." } },
    {
      { "Coco Gram+ em cadeias, arredondado. Como todo coco do jogo, ele não nada: é levado pelo sangue e adere ao tecido.",
        "Procarionte com parede grossa de peptidoglicano e sem membrana externa. A parede retém o roxo da coloração de Gram.",
        "Adere ao tecido por adesinas e produz toxinas que ferem as células. No jogo, ele coloniza e solta toxinas em vez de perseguir.",
        "Causa faringite; o antibiótico só é usado com prescrição. A cor do Gram não diz se a bactéria causa doença nem indica tratamento." } },
    {
      { "Bacilo Gram+ em forma de bastão, anaeróbio: vive onde falta oxigênio. Forma esporos que duram anos no solo.",
        "Procarionte com parede grossa de peptidoglicano e sem membrana externa. O esporo é uma forma dormente e muito resistente.",
        "Entra por ferimentos e a toxina causa espasmos musculares. No jogo, nada e persegue o Nanobô como os outros bacilos.",
        "Prevenção: vacina. O tétano não passa de pessoa a pessoa, porque a toxina age no próprio ferimento." } },
    {
      { "Bacilo Gram-, em forma de bastão. A maioria das cepas é inofensiva no intestino e ajuda a manter a microbiota.",
        "Procarionte com parede fina sob membrana externa. É a membrana externa que faz o álcool tirar o roxo e deixar a bactéria rosa.",
        "No jogo, nada e persegue o Nanobô. Algumas cepas causam diarreia; no sangue, a infecção é grave e pede tratamento.",
        "A maioria é inofensiva no intestino; algumas cepas causam diarreia. A resistência é da bactéria, não do corpo." } },
    {
      { "Diplococo Gram-: dois cocos juntos. Vive nas vias respiratórias e não é típico da corrente sanguínea.",
        "Procarionte com parede fina sob membrana externa. O par de cocos é o que dá o nome de diplococo à forma.",
        "Coloniza as vias respiratórias e causa otite em crianças. No jogo, é levado pelo sangue e adere ao tecido.",
        "Também causa infecção pulmonar em adultos com DPOC ou defesa fraca. O antibiótico real só é usado com prescrição." } },
    {
      { "Bacilo Gram- com flagelo polar, um chicote que gira e o faz nadar. É o flagelo que o deixa perseguir o Nanobô.",
        "Procarionte com parede fina sob membrana externa. A membrana externa é o alvo da Dissolução no jogo.",
        "Nada e forma biofilme; muitas cepas são multirresistentes. O biofilme protege a colônia e atrasa o antibiótico.",
        "Causa infecções oportunistas, sobretudo em hospitais. A defesa fraca abre espaço para ele." } },
    {
      { "Célula achatada que forra o vaso sanguíneo. É a primeira barreira entre o sangue e a parede do vaso.",
        "Eucarionte com núcleo e sem parede celular. Forra também as válvulas do coração, separando o sangue do tecido.",
        "Fica na parede do vaso; a lesão do endotélio inicia a coagulação. Ali nasce a vegetação da endocardite.",
        "Não é alvo: feri-la custa vitais do paciente. Preserve a célula do corpo enquanto trata a infecção." } },
    {
      { "Vírus pequeno e acelular, com material genético próprio. Não é célula: não tem parede, ribossomos nem metabolismo.",
        "Sem parede, ribossomos nem metabolismo próprios. Para se multiplicar, ele usa os ribossomos da célula hospedeira.",
        "O VSR funde células vizinhas num sincício gigante, com vários núcleos. É esse o chefe das vias aéreas.",
        "Grave em bebês e idosos; antibiótico não age em vírus. No jogo, o tempo dentro da célula é a multiplicação." } },
    {
      { "Célula ciliada que forra os brônquios. Os cílios empurram o muco rumo à garganta, na escada mucociliar.",
        "Eucarionte com núcleo e sem parede celular. É a célula que o vírus usa para se multiplicar.",
        "Os cílios empurram o muco rumo à garganta. O vírus não nada: é levado pelo muco até as células.",
        "Preserve: o vírus usa a célula para se multiplicar. O Ataque T destrói a infectada e custa vitais do paciente." } },
    {
      { "Fungo unicelular arredondado. É maior que a bactéria e tem núcleo, como as células do corpo.",
        "Eucarionte: núcleo, parede de quitina e membrana com ergosterol. A nossa membrana tem colesterol, e isso torna o alvo seletivo.",
        "Brota: a célula-filha nasce grudada e depois se solta. Cada broto conta como uma ameaça nova na fase.",
        "Inalada do ambiente; não passa de pessoa a pessoa. A forma invasiva pesa mais em quem tem a defesa fraca." } },
    {
      { "Fungo filamentoso, formado por hifas longas. O conjunto de hifas se chama micélio, e é assim que ele cresce no pulmão.",
        "Eucarionte com parede de quitina; o conjunto é o micélio. A membrana tem ergosterol, um alvo que a célula humana não tem.",
        "As hifas crescem e soltam esporos no ar. Na aspergilose invasiva, a hifa corre para o vaso sanguíneo.",
        "Esporos inalados todo dia; não passam de pessoa a pessoa. O risco cresce com a defesa fraca, não com mais esporos." } },
    {
      { "Célula do alvéolo, no fundo do pulmão. É volumosa e ajuda na troca de gases entre o ar e o sangue.",
        "Eucarionte com núcleo e sem parede celular. É frágil às hifas e aos esporos que chegam ao fundo do pulmão.",
        "No jogo, fica parada: preserve-a dos esporos e da hifa. A colônia invasiva pode alcançar o vaso a partir dela.",
        "Preserve: o fungo invasivo pode alcançar o vaso. Cada célula perdida derruba os vitais do paciente." } },
    {
      { "Bactéria aliada do intestino. A maioria das bactérias do corpo é inofensiva ou útil, e o jogo trata só as da infecção.",
        "Procarionte; cada espécie tem a sua parede. A residente compete por sítios de ligação e nutrientes com os patógenos.",
        "Compete por espaço e nutrientes com os patógenos. Sem aliados, o esporo do C. difficile encontra lugar para germinar.",
        "Não é alvo. O antibiótico de largo espectro pode reduzi-la, e a microbiota pode levar meses para voltar." } },
    {
      { "Célula de defesa grande, com braços. Chama-se fagocitose o ato de engolir micróbios, e é assim que ela age.",
        "Eucarionte com núcleo; faz parte da defesa do corpo. Reconhece e fagocita os patógenos que encontra.",
        "Engole micróbios por fagocitose. Na TB, pode abrigar o bacilo sem matá-lo, e é assim que a infecção se espalha.",
        "Aliado. Na TB, pode abrigar o bacilo sem matá-lo; no granuloma, forma a muralha em volta do centro caseoso." } },
    {
      { "Bacilo Gram+ formador de esporo. É comensal do intestino: já vivia ali antes do antibiótico.",
        "Procarionte anaeróbio, com parede grossa de peptidoglicano. O esporo resiste meses a anos no ambiente.",
        "É comensal: cresce demais quando a microbiota cai. As toxinas TcdA e TcdB ferem as células do intestino.",
        "As toxinas ferem o intestino. Não vem do antibiótico: já vivia ali e aproveita a queda da microbiota." } },
    {
      { "Esporo oval e resistente do C. difficile. É uma forma dormente, feita para durar fora do corpo.",
        "Forma dormente; sobrevive meses a anos no ambiente. O antibiótico não age enquanto ele dorme.",
        "Germina quando a microbiota do intestino cai. No jogo, só germina onde falta aliado para competir.",
        "Enquanto dorme, resiste ao antibiótico: não é alvo. O risco cresce durante e depois do uso de antibiótico." } },
    {
      { "Forma do plasmódio que invade a hemácia. Nasce do esquizonte que estoura dentro da célula.",
        "Eucarionte; no Brasil, o P. vivax é o mais comum. O merozoíto é a forma que sai do estouro e busca outra hemácia.",
        "Merozoítos invadem hemácias; o esquizonte estoura em ciclo. É esse estouro sincronizado que causa a febre em ondas.",
        "Malária: febre em ciclos. Não passa por contato: vem da picada da fêmea do Anopheles, o mosquito." } },
    {
      { "Hemácia do paciente; pode abrigar um esquizonte. É uma célula do sangue que o parasita usa para se multiplicar.",
        "Célula do sangue; o parasita a usa para se multiplicar. Não tem parede, então o esquizonte cresce dentro dela.",
        "O esquizonte se multiplica e rompe a hemácia em ciclo. Cada estouro libera merozoítos e derruba os vitais.",
        "Proteja as hemácias: cada estouro derruba os vitais. O Esquizonticida age antes do ciclo, dentro da célula." } },
    {
      { "Protozoário flagelado, alongado e móvel. O flagelo é um chicote que gira e o faz nadar pelo sangue.",
        "Eucarionte; tripomastigota no sangue, amastigota no tecido. São duas formas do mesmo parasita no ciclo.",
        "Persegue em arrancadas; não se divide no sangue. A multiplicação acontece dentro das células, como amastigota.",
        "Chagas: o barbeiro transmite pelas fezes. O tratamento com benznidazol vale mais na fase aguda." } },
    {
      { "Ninho de amastigotas dentro de uma célula. É a forma redonda e sem flagelo que se multiplica no tecido.",
        "O Ataque T destrói a célula que abriga o ninho. Cada tiro custa vitais do paciente, por isso leia antes.",
        "Cresce no músculo e estoura em tripomastigotas. O coração é um dos órgãos mais atingidos na fase crônica.",
        "Chagas se trata melhor na fase aguda, com benznidazol. O médico decide o remédio e o tempo de tratamento." } },
    {
      { "Bacilo fino e curvo, de crescimento lento. É o agente da tuberculose, transmitido por aerossóis.",
        "BAAR: parede cerosa com ácidos micólicos; cora mal no Gram. Por isso o jogo pede a coloração de Ziehl-Neelsen.",
        "Sobrevive dentro de macrófagos; o corpo o isola em granulomas. O granuloma é defesa, não inimigo.",
        "TB: aerossóis, 6 meses de tratamento no SUS, BCG ao nascer. Parar no meio seleciona bacilos resistentes." } },
    {
      { "Esporo pequeno solto pelo bolor. É a forma dormente que o fungo usa para se espalhar no ar.",
        "Forma dormente do fungo; resiste no ambiente. Ao germinar, vira uma colônia de hifas no tecido.",
        "Germina e vira uma colônia nova de hifas. A maioria das pessoas inala esporos todo dia e não adoece.",
        "Inalado todo dia; o risco cresce com a defesa fraca. A aspergilose não passa de pessoa a pessoa." } },
    {
      { "Célula do fígado, volumosa e cheia de funções. É nela que o esporozoíto se instala no ciclo da malária.",
        "Eucarionte com núcleo e sem parede celular. Abriga o esquizonte hepático e o hipnozoíto dormente do P. vivax.",
        "Abriga o hipnozoíto dormente do P. vivax. O esquizonte hepático solta merozoítos em vesículas para o sangue.",
        "Preserve: o hipnozoíto pode voltar como recaída. A Cura radical age nas formas do fígado e evita isso." } },
    {
      { "Célula muscular do coração, com fibras. É uma das células que o T. cruzi invade no Chagas.",
        "Eucarionte com núcleo e sem parede celular. Dentro dela o parasita vira amastigota e forma o ninho.",
        "Pode abrigar o ninho de amastigotas do T. cruzi. O ninho estoura em tripomastigotas e volta ao sangue.",
        "Preserve: a lesão no coração leva à cardiomiopatia. O Chagas crônico pode atingir o coração anos depois." } },
    // celula que faltava na aba: o intestino do caso 1
    {
      { "Célula que forra o intestino, com vilos. Fica em contato com a microbiota e com as toxinas do C. difficile.",
        "Eucarionte com núcleo e sem parede celular. É a célula que a toxina do C. difficile fere e abre a lesão.",
        "O C. difficile e as toxinas ferem esta célula. A lesão abre caminho para a diarreia e para a pseudomembrana.",
        "Preserve: a lesão dela abre a porta para a toxina. A colite pseudomembranosa é uma complicação grave." } },
    // formas do ciclo que o 01/12 põe no jogo
    {
      { "Forma do plasmódio que o mosquito injeta no sangue. Ele chega ao fígado e entra no hepatócito.",
        "Eucarionte; chega ao fígado e entra no hepatócito. Ali pode virar esquizonte ou hipnozoíto dormente.",
        "No hepatócito vira esquizonte ou hipnozoíto dormente. O hipnozoíto é a forma que causa recaída.",
        "A malária não passa por contato: vem da picada do Anopheles. Use mosquiteiro e repelente na prevenção." } },
    {
      { "Forma do plasmódio que se multiplica dentro da célula. Fica cheio de merozoítos até estourar.",
        "Eucarionte; no fígado e na hemácia, cheio de merozoítos. É a forma que o Esquizonticida ataca no sangue.",
        "No fígado vira esquizonte hepático; na hemácia estoura em ciclo. O estouro sincronizado causa a febre em ondas.",
        "O Esquizonticida age nele. A febre vem do estouro sincronizado, por isso ela chega em ciclos." } },
    {
      { "Forma dormente do P. vivax no hepatócito. Fica parado por meses e pode voltar como recaída.",
        "Eucarionte, parado por meses; o esporozoíto o origina. O P. vivax e o P. ovale têm esta forma.",
        "Dorme no fígado e pode voltar: é a recaída da malária. O tratamento comum do sangue não o atinge.",
        "Só a Cura radical o atinge. Sem ela, a doença volta mesmo depois de o sangue ficar limpo do parasita." } },
    {
      { "Forma sexual do plasmódio na hemácia, redonda no P. vivax. Ela não se replica no sangue humano.",
        "Eucarionte; nasce da forma assexuada na hemácia. Só o mosquito continua o ciclo a partir dela.",
        "Não ataca: foge para a borda, esperando o mosquito. Se ficar encostado na borda, a transmissão acontece.",
        "O mosquito leva esta forma. A Cura radical o elimina no jogo; no sangue, ele espera o vetor." } },
    {
      { "Forma do T. cruzi dentro da célula: redonda, sem flagelo. Ela se multiplica no tecido por divisão binária.",
        "Eucarionte; multiplica-se por divisão binária no tecido. Depois volta a tripomastigota e sai para o sangue.",
        "Forma o ninho no músculo e volta a tripomastigota. O ninho no coração pode levar à cardiomiopatia.",
        "O Ataque T destrói a célula com o ninho. Tratar na fase aguda dá mais chance ao benznidazol." } },
    {
      { "Macrófago com amastigotas dentro, no coração e na pele. O T. cruzi entra e escapa da fagocitose.",
        "Eucarionte de defesa; o T. cruzi escapa da fagocitose. Em vez de morrer, o parasita se multiplica dentro dele.",
        "Anda devagar até a célula do músculo e passa o ninho. É um aliado tomado pelo parasita, não um inimigo comum.",
        "O Ataque T o elimina. Tirar um macrófago custa vitais; leia antes para não gastar à toa na sala." } },
    {
      { "Bacilo de Koch multirresistente no pulmão e no linfonodo. É o mesmo bacilo, em tom mais escuro no jogo.",
        "BAAR; a resistência veio de tratamento irregular. As drogas comuns da TB não o eliminam no jogo.",
        "Pede 6 doses do tratamento combinado, em vez das 4 do bacilo comum.",
        "Tratamento irregular gera MDR. Adesão até o fim é a melhor prevenção." } },
    // fichas de conceito da TB e do Chagas (spec de conteudo, §4)
    {
      { "No Ziehl-Neelsen fica vermelha; o resto fica azul. BAAR quer dizer álcool-ácido-resistente.",
        "A parede cerosa de ácidos micólicos retém o corante. Por isso o calor e a carbolfucsina são necessários.",
        "O Gram fica inconclusivo: o jogo pede a coloração certa. A micobactéria cora mal ou de forma variável no Gram.",
        "Não é Gram-: a micobactéria é BAAR, e o Gram falha. A distinção muda a arma e o exame pedido." } },
    {
      { "Multirresistente: sobrevive aos remédios comuns da TB. Adesão é tomar as doses no ritmo prescrito até o fim.",
        "Nasce de tratamento irregular, com doses atrasadas ou paradas. O esquema dura no mínimo 6 meses e é gratuito no SUS.",
        "Pede 6 doses seguidas do combinado. A adesão é a mesma lição de qualquer antibiótico.",
        "Adesão até o fim evita a MDR. Na vida real, o caso pede avaliação médica." } },
    {
      { "Inchaço de uma pálpebra, na porta de entrada do Chagas. É unilateral e marca a fase aguda.",
        "Não é o parasita: é a inflamação da mucosa invadida. O edema palpebral aparece onde o T. cruzi entrou.",
        "Marca a fase aguda: nela o Tripanocida vale mais. O chagoma é o mesmo tipo de reação na pele.",
        "Chagas se trata melhor na fase aguda, com benznidazol. O médico decide o remédio e o acompanhamento." } },
    {
      { "Foco no pulmão mais o linfonodo que o drena. Juntos, formam o complexo de Ghon da primo-infecção.",
        "Lesão calcificada que guarda bacilos viáveis por anos. Por isso a TB pode reativar muito depois.",
        "No jogo, liga o pulmão ao linfonodo hilar do caso. O linfonodo drena o foco e recebe os bacilos.",
        "Pode reativar anos depois: tratar com o esquema completo. A BCG ao nascer ajuda na prevenção." } },
    // os dez chefes: o que era, por que a arma funcionou e o tratamento
    // (a ficha dos resultados usa os tiers 1, 2 e 4)
    {
      { "Vegetação na válvula: plaquetas e fibrina em volta de bactérias. Ela nasce do endotélio lesado.",
        "A capa de fibrina barra o antibiótico; o Bisturi a corta. A cirurgia é a inspiração do item do órgão.",
        "Solta cocos e êmbolos que fogem pela corrente. Cada êmbolo pode levar a infecção a outro órgão.",
        "Antibiótico por semanas; cirurgia quando o caso pede. A válvula pode precisar de reparo ou troca." } },
    {
      { "No brônquio, célula gigante com vários núcleos, fundida pelo VSR. A proteína do vírus funde as células.",
        "Os núcleos são o alvo: o Ataque T destrói a célula fundida. É a mesma lógica da célula infectada.",
        "Solta vírus livres: neutralize antes que infectem as vizinhas. O sincício é o chefe das vias aéreas.",
        "Antibiótico não age em vírus; a defesa fraca pesa. O VSR é grave em bebês e em idosos, sobretudo." } },
    {
      { "Colônia invasiva de hifas, correndo para o vaso. A aspergilose invasiva é diferente do aspergiloma.",
        "O Bisturi corta as amarras; a Perfuração fura o núcleo. A Perfuração se inspira na anfotericina B.",
        "Solta leques de esporos; a hifa cresce para o vaso. A invasão do vaso causa trombose e necrose.",
        "Antifúngico quando o caso pede; a cirurgia é uma opção. O médico decide o remédio, e o jogo não nomeia nenhum." } },
    {
      { "Placa de fibrina, células mortas e leucócitos no intestino. É a colite pseudomembranosa do C. difficile.",
        "O Espectro estreito acerta o C. difficile e poupa a microbiota. É uma regra do jogo inspirada na classe.",
        "As toxinas deixam o chão lento; esporos acordam sem aliados. A microbiota caiu e abriu espaço para o comensal.",
        "C. difficile já vivia ali: cresce quando a microbiota cai. O risco é maior durante e no mês seguinte ao antibiótico." } },
    {
      { "Esquizonte que estoura as hemácias em ondas sincronizadas. É o chefe do sangue na malária.",
        "O Esquizonticida age nele; proteja as hemácias do estouro. Cada estouro custa vitais do paciente.",
        "Ondas de merozoítos; hipnozoíto deixado volta na 2ª fase. A recaída vem do fígado, não do sangue.",
        "Antimaláricos; o hipnozoíto pede um remédio à parte. No jogo, é a Cura radical que o atinge." } },
    {
      { "No pulmão, muralha de macrófagos (defesa) com centro caseoso. O corpo isola o bacilo quando a inflamação falha.",
        "Leia os macrófagos e use o Tratamento combinado no centro. O granuloma é defesa, não inimigo.",
        "O centro abre e os bacilos escapam: contenha a disseminação. A ruptura pode levar a TB miliar.",
        "Seis meses ou mais, sem parar. A vacina BCG é dada ao nascer, e o tratamento é gratuito no SUS." } },
    // os tres chefes do segundo orgao (spec de conteudo, §2)
    {
      { "Vesícula do hepatócito que leva merozoítos ao sinusoide. É o mecanismo que liga o fígado ao sangue.",
        "Brota a cada 7 s: só na membrana aberta as armas agem. É regra do jogo, inspirada no brotamento real.",
        "Solta 3 merozoítos por brotamento; o sinusoide empurra. A corrente do vaso leva os parasitas adiante.",
        "Antimaláricos da fase hepática da malária. No jogo, a Cura radical é a arma que age nas formas do fígado." } },
    {
      { "Nódulo inflamatório na pele, na entrada do parasita. O T. cruzi entra pela pele lesada ou pela mucosa.",
        "Cada nódulo pede leitura e Ataque T; sem nódulos, o núcleo abre. É regra do jogo para o chefe.",
        "Incha e solta tripomastigotas; o anel fere a cada 5 s. Na pálpebra, o inchaço é o sinal de Romaña.",
        "Na pálpebra é o sinal de Romaña. Tratar na fase aguda é a melhor chance para o benznidazol." } },
    {
      { "Linfonodo hilar com necrose caseosa e cápsula fibrosa. Os bacilos chegam dentro de macrófagos.",
        "A cápsula só cai com doses do Combinado em ritmo, sem pausa. A pausa longa regenera a cápsula.",
        "Drena bacilos pela linfa e cospe material caseoso. O linfonodo drena o foco do pulmão para o corpo.",
        "Mesmo esquema combinado, com adesão até o fim. O tratamento dura no mínimo 6 meses, sem pausa." } },
    // a celula da derme, que o segundo orgao do Chagas usa nas salas
    {
      { "Célula da derme, entre as fibras de colágeno. É uma das portas de entrada do T. cruzi no Chagas.",
        "Eucarionte com núcleo e sem parede celular. Na porta de entrada, pode abrigar o parasita do Chagas.",
        "Na porta de entrada, pode abrigar o T. cruzi. A inflamação local forma o chagoma na pele e dói.",
        "O chagoma é a inflamação da entrada; preserve a célula. Feri-la custa vitais do paciente no jogo." } },
    // minion da vegetacao da endocardite: o coagulo que corre pela corrente
    {
      { "Coágulo que se solta da vegetação e viaja na corrente. Um trombo solto recebe o nome de êmbolo.",
        "Plaquetas, fibrina e bactérias presas umas nas outras. A fibrina vem do fibrinogênio pela trombina.",
        "Leva a infecção a outro ponto do corpo; a corrente o carrega. Pode atingir rins, baço e cérebro.",
        "Na endocardite, o êmbolo é uma complicação grave. Chegar à saída custa vitais no jogo da válvula." } },
    // ficha de conceito do antibiograma (03/12): a estacao do sangue nao mostra
    // mais a ordem dos reagentes, ela fica aqui
    {
      { "Ordem da coloração: cristal violeta, iodo, álcool e safranina. A estação do sangue pede essa sequência.",
        "A parede grossa da Gram+ prende o roxo do cristal violeta com o iodo. Na Gram-, o álcool tira o roxo e a safranina deixa rosa.",
        "O passo delicado é o álcool: segure de 0,5 a 1,5 s. Com álcool demais, a Gram+ perde o roxo e parece Gram-.",
        "No antibiograma, a bactéria cresce na placa com discos de remédio. O halo grande mostra o que age; a escolha real é do médico." } },
    // ficha de conceito da ponte de plasmideo (03/12): abre na primeira entrada
    // na sala do intestino do Leo
    {
      { "Anel de DNA extra, separado do cromossomo da bactéria. Pode levar genes de resistência a antibióticos.",
        "Na conjugação, a doadora liga um pilus à vizinha e passa por ele uma cópia do plasmídeo.",
        "A vizinha passa a resistir sem mutação própria. É assim que a resistência se espalha rápido entre bactérias.",
        "No jogo, corte o pilus com o Bisturi ou elimine a doadora antes. Na vida real, antibiótico só com prescrição." } }

};

int codex_agent_count(void)
{
    int n = (int)(sizeof(codex_entries) / sizeof(codex_entries[0]));

    // o fichario nunca mostra mais fichas do que chaves existem
    return n < codex_key_count() ? n : codex_key_count();
}

const char* codex_agent_name(int i)
{
    if (i < 0 || i >= codex_agent_count())
    {
        return NULL;
    }

    return codex_key_name(i);
}

const char* codex_agent_text(const char* agent_name, int tier)
{
    int i = codex_key_index(agent_name);

    if (i < 0 || i >= codex_agent_count() || tier < 1 || tier > 4)
    {
        return NULL;
    }

    return codex_entries[i].tier[tier - 1];
}

const char* codex_weapon_text(Laser laser)
{
    switch (laser)
    {
    case LASER_GRAM_POSITIVE:
        return "Regra do jogo: quebra a parede Gram+. Inspirada na penicilina.";
    case LASER_GRAM_NEGATIVE:
        return "Regra do jogo: age na membrana Gram-. Inspirada nas polimixinas.";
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
        return "Regra do jogo: atinge o hipnozoíto. Inspirada na fase hepática. Antes da primaquina, o teste de G6PD: sem a enzima, o remédio rompe as hemácias.";
    case LASER_TRYPANOCIDE:
        return "Regra do jogo: age no tripomastigota. Inspirada no benznidazol.";
    case LASER_COMBINED:
        return "Regra do jogo: 4 doses. Inspirado na isoniazida e na rifampicina.";
    default:
        return NULL;
    }
}
