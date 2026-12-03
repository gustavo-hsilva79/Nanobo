# Nanobô — Conteúdo biológico e objetivos de aprendizagem

> **Estado:** Aprovado pela dupla (Gustavo & Eric). Conteúdo factual e textos curtos de scanner revisados e validados, atendendo ao critério de aceite da Issue #2.

> **Estado em 18/10/2026:** os dados da Fase 1 desta tabela estão implementados no jogo (resistência 2 para bactéria, célula não destrutível, laser por espécie, célula lenta e ataque à célula custando 1 vida). O conteúdo da Fase 2 continua apenas planejado.
>
> **Revisão de 03/11/2026:** alinhado à Spec de ensino ([`ensino-e-aprendizagem.md`](ensino-e-aprendizagem.md)) e ao escopo do M4 — nível dos termos, textos do scanner e simplificações do jogo.
>
> **Revisão de 03/11/2026 (noite):** a camada 1 passa a trazer a coloração **roxo/vermelho** junto do **nome do agente**; as armas passam a se chamar **Ruptura** e **Dissolução**; "rosa" fica como sinônimo do resultado vermelho. Com o nome na tela, o jogo passa a nomear espécies — o texto abaixo separa o que é identificação do que é classificação clínica.

> **Revisão de 25/11/2026:** conteúdo conferido com fontes (relatório de pesquisa de 25/11, com as notas em `.hermes/research_notes/`) e decisões do dono do mesmo dia, em [`decisoes.md`](decisoes.md) §"Narrativa e conteúdo (25/11/2026)". Mudam as espécies da Fase 1 (*Moraxella catarrhalis* no lugar de *Neisseria meningitidis*; *Clostridium tetani* no lugar de *Bacillus cereus*), o rótulo das armas ("regra do jogo, inspirada em"), o texto da resistência (seleção), a nota de analogia dos ciclos virais e a escala dos sprites ("fora de escala"). As afirmações verificadas estão em §"Verificação com fontes (25/11/2026)", as fontes em §"Fontes da revisão de 25/11/2026" e o que falta em §"Não verificado". **Nenhum texto do jogo foi alterado**: as redações novas ficam marcadas como **pendente de redação** até o dono aprová-las.

Este documento limita o conteúdo ao que apoia a decisão do jogador. Separa fatos biológicos de regras abstratas do jogo e registra lacunas como **[PENDÊNCIA]**.

## Nanobô 2.0 — conteúdo vigente (13/11/2026)

> **Vigente.** Acrescenta e substitui, onde conflitar, o conteúdo das seções do M4 abaixo. Os objetivos e textos estão em [`ensino-e-aprendizagem.md`](ensino-e-aprendizagem.md) (§"Nanobô 2.0"); a visão do jogo, no [`gdd.md`](gdd.md). Nível de ensino médio, sem termos moleculares no HUD.

### Fase 1 — bactérias na corrente sanguínea

- **Espécies** (misturam forma e Gram para a forma não decidir a arma):

  | Forma | Gram+ | Gram− |
  |---|---|---|
  | Coco | *Staphylococcus aureus*, *Streptococcus pyogenes* | *Moraxella catarrhalis* (diplococo) |
  | Bacilo | *Clostridium tetani* | *Escherichia coli*, *Pseudomonas aeruginosa* |

  - **Troca de 25/11:** *Moraxella catarrhalis* substitui *Neisseria meningitidis* e *Clostridium tetani* substitui *Bacillus cereus*, porque as duas antigas contrariavam a regra das armas (§"Espécies e a regra das armas"). *S. aureus* fica, com a nota de que muitas cepas resistem à penicilina.
  - **No jogo, todas as espécies aparecem juntas no sangue, por simplicidade.** Na vida real, *M. catarrhalis* vive nas vias respiratórias e *C. tetani* entra por ferimentos; não são típicas de corrente sanguínea (**Anotação a redigir, pendente de redação**).

- **Gram:** o corante roxo (cristal violeta) fica retido na parede grossa de peptidoglicano da Gram+. Na Gram− (parede fina e membrana externa), o álcool remove o roxo, e o segundo corante deixa a bactéria rosa. A cor vem do corante de laboratório, não da bactéria: o sprite é neutro e é tingido depois da 2ª camada.
- **Antibióticos, como regra de jogo:**
  - **Ruptura** (de parede, inspirada nos β-lactâmicos, como a penicilina) impede a montagem da parede e age na Gram+; a membrana externa da Gram− costuma dificultar a entrada de várias drogas ([OpenStax 14.3](https://openstax.org/books/microbiology/pages/14-3-mechanisms-of-antibacterial-drugs); [CDC](https://www.cdc.gov/antimicrobial-resistance/about/index.html));
  - **Dissolução** (de membrana, inspirada nas polimixinas) **desorganiza** a membrana externa, que só a Gram− tem (OpenStax 14.3; "desfaz" é metáfora);
  - **Reserva** representa os antibióticos de reserva, usados quando os comuns falham, e é limitada para ensinar o uso racional. Até a Reserva pode deixar de funcionar se for usada à toa ([Bull. WHO 2025](https://pmc.ncbi.nlm.nih.gov/articles/PMC12706710/));
  - **O rótulo é "regra do jogo, simplificada, inspirada em penicilina e polimixina; na vida real há exceções e resistência"**. A divisão "Ruptura na Gram+, Dissolução na Gram−" não é farmacologia: não existe antibiótico real "de parede" ou "de membrana" com eficácia dividida assim por Gram.
- **Resistência:** a bactéria que sobrevive a um tratamento incompleto (1 dose de 2) se multiplica, e o mesmo antibiótico deixa de agir. **A mecânica das 2 doses e dos 6 s é regra do jogo**, não biologia: na realidade, a resistência surge por mutação ou por troca de genes e é **selecionada** pelo uso desnecessário ou mal feito: o antibiótico mata as sensíveis, as que já eram resistentes sobrevivem, se multiplicam e passam a resistência às filhas ([Fiocruz/IOC](https://www.ioc.fiocruz.br/noticias/cartilha-alerta-para-os-riscos-da-resistencia-aos-antibioticos); [Agência Brasil, 23/11/2026](https://agenciabrasil.ebc.com.br/saude/noticia/2026-11/uso-racional-de-antibioticos-pode-diminuir-bacterias-resistentes)). A divisão binária (uma bactéria vira duas) passa o DNA completo, e a resistência com ele ([OpenStax 9.1](https://openstax.org/books/microbiology/pages/9-1-how-microbes-grow)). A frase de saúde pública do jogo é **"siga a prescrição até o fim"**, alinhada à Agência Brasil e à Anvisa; o jogo não afirma que parar cedo cause resistência, ponto contestado na literatura ([BMJ 2017](https://www.bmj.com/content/358/bmj.j3418)). A resistência é da bactéria, não do corpo ([CDC](https://www.cdc.gov/antimicrobial-resistance/about/index.html)).
- **Microbiota:** a maioria das bactérias do corpo é inofensiva ou útil; o jogo trata só as que causam a infecção.
- **Comportamento pela forma (14/11):**
  - os bacilos do jogo (*E. coli*, *P. aeruginosa*, *C. tetani*) têm **flagelo** e nadam, por isso perseguem o Nanobô;
  - os cocos (*Staphylococcus*, *Streptococcus*, *Moraxella*) não têm flagelo: são levados pelo sangue, aderem ao tecido, colonizam e produzem **toxinas** que lesam as células.
  - Simplificação: há exceções na natureza, mas a regra vale para as seis espécies do jogo. Flagelo por espécie: *P. aeruginosa* (um flagelo polar) tem fonte; *C. tetani* tem fonte única (flagelos peritríquios, algumas cepas imóveis); a ausência de flagelo nos cocos e o flagelo da *E. coli* são **não verificados** em fonte lida (§"Não verificado"). Os cocos aderem por adesinas ([OpenStax 15.3](https://openstax.org/books/microbiology/pages/15-3-virulence-factors-of-bacterial-and-viral-pathogens)); "levado pelo sangue" é simplificação.
- **Biofilme:** bactérias aderidas produzem uma matriz (polissacarídeos) em que o antibiótico age menos, por difusão lenta e metabolismo baixo ([OpenStax 9.1](https://openstax.org/books/microbiology/pages/9-1-how-microbes-grow)). A proteção contra o sistema imune **não foi verificada** em fonte lida; não escrever isso em texto fixo sem fonte. No jogo, a bactéria dentro do biofilme pede uma dose a mais e a mancha deixa o Nanobô lento.
- **Endotoxina:** o **LPS** (lipopolissacarídeo) da membrana externa das Gram- é liberado quando a célula morre ou se divide e causa inflamação e febre ([OpenStax 15.3](https://openstax.org/books/microbiology/pages/15-3-virulence-factors-of-bacterial-and-viral-pathogens)); que o **antibiótico** acelere essa liberação não foi verificado. No jogo, a Gram- eliminada deixa uma nuvem que fere o Nanobô. **LPS fica de fora do texto do jogador** (decisão de 25/11): lá vira **"toxina da membrana externa"**; este documento mantém o termo técnico com a fonte.
- **Escala:** os sprites são **ilustrativos, fora de escala** (decisão de 25/11, substitui "escala biológica"); só a **ordem vírus < bactéria < célula** é mantida (vírus 16, bactéria 32, levedura 40, célula 64 px). Os tamanhos reais citados antes (vírus ~0,1 µm, bactéria 1–2 µm, célula humana 10–20 µm) são conhecimento geral **sem fonte lida** e não aparecem como medida do jogo; a razão real é muito maior que a dos sprites. Os tempos do jogo (12 s de divisão, 6 s de biofilme, 10 s de lisogênico) também não são tempos reais: a *E. coli* dobra em até ~20 min no laboratório ([OpenStax 9.1](https://openstax.org/books/microbiology/pages/9-1-how-microbes-grow)).

### Fase 2 — vírus nas vias aéreas

- **Ambiente e agente:** um vírus respiratório (como o da gripe) infecta o epitélio dos brônquios.
- **Muco e cílios:** o epitélio dos brônquios tem células com cílios que empurram o muco para cima, a "escada mucociliar". O vírus não nada: é levado pelo muco até as células. No jogo, a correnteza do muco empurra os vírus livres e o Nanobô.
- **O vírus não é célula:** é **acelular**, sem metabolismo nem ribossomos **próprios** (os ribossomos que traduzem o RNA viral são os da célula hospedeira), e só se multiplica dentro de uma célula ([Fiocruz/EPSJV, cap. 2](https://www.epsjv.fiocruz.br/sites/default/files/cap2.pdf)). Antibióticos agem em estruturas bacterianas e não tratam gripe nem resfriado ([SBI, 30/06/2026](https://infectologia.org.br/noticias/antibiotico-nao-trata-gripe-riscos-da-automedicacao-e-resistencia-bacteriana/)). Por isso, o antibiótico não age nele.
- **Ciclos (analogia didática dos bacteriófagos):** os ciclos lisogênico e lítico são descritos nos livros para **vírus de bactérias** ([OpenStax Microbiology 6.2](https://openstax.org/books/microbiology/pages/6-2-the-viral-life-cycle)); no jogo servem de analogia. **A nota entra no jogo** na Anotação da 1ª célula infectada (**pendente de redação**; decisão de 25/11).
  - **lisogênico:** o material genético do vírus fica na célula sem destruí-la por um tempo. Em vírus humanos o análogo real é a **latência** (herpes simples, varicela-zóster, que fica nos nervos e pode voltar como herpes-zóster, e Epstein-Barr; OpenStax 6.2). **Não foi achada fonte que atribua estado lisogênico ou latente ao vírus da gripe**; o jogo não afirma isso;
  - **lítico:** o vírus faz cópias, a célula se rompe e libera vírus novos, que infectam outras células. Nas células ciliadas do epitélio respiratório a infecção mata por morte celular, e não por "encher e estourar" ([PMC7516383](https://pmc.ncbi.nlm.nih.gov/articles/PMC7516383/), trecho); a ruptura do jogo é simplificação.
- **Imunidade adaptativa:**
  - os **anticorpos** (produzidos por linfócitos B e plasmócitos) se prendem ao vírus livre e o impedem de entrar nas células ([SBI/Fiocruz Rene Rachou](https://exposicaocovid19.sbi.org.br/imunidade/)); é a **Neutralização** do jogo. "O vírus some" é imagem de jogo: na vida real o vírus neutralizado fica inativo e é eliminado por fagócitos, e a resposta leva dias, não segundos (prazo exato não verificado);
  - o **linfócito T citotóxico** reconhece e destrói células infectadas; é a arma hoje chamada **Lise**, aplicada pelo Nanobô. **O nome será trocado** (proposta: **"Ataque T"**, que evoca o linfócito T): "lise" é, no ensino médio, o rompimento da célula pelo vírus no ciclo lítico, e o nome confundia as duas coisas. A troca no código é posterior; até lá, este e os demais documentos ainda dizem "Lise".
  - O jogo não tem aliados: o Nanobô faz os dois papéis, e os cards dizem quem faz isso no corpo.

### Fase 3 — fungos no pulmão

- **Fungos são eucariontes:** têm núcleo, como as nossas células. A parede é de **quitina**, e não de peptidoglicano; que o antibiótico antibacteriano "não age por causa da quitina" é inferência razoável (alvo ausente), **sem fonte**: o texto seguro é "antibiótico de bactéria não tem alvo no fungo". A membrana tem **ergosterol** (a nossa tem colesterol), que é o alvo de muitos antifúngicos ([OpenStax Microbiology, Fungi](https://openstax.org/books/microbiology/pages/5-3-fungi)). O contraste com o colesterol explica por que o alvo é seletivo.
- **Perfuração** (inspirada na **anfotericina B**, um poliênico que se liga ao ergosterol e forma poros; [Pharmacology 2e](https://pressbooks.pub/uwecpharmacology2e/chapter/3-15-antifungals/), fonte secundária): o antifúngico do jogo. Descreve só os poliênicos: os azóis reduzem a produção de ergosterol e as equinocandinas atuam na parede. A anfotericina B é nefrotóxica, o que combina com a Perfuração custar vitais; o jogo não diz que o antifúngico é inofensivo.
- **Levedura:** *Cryptococcus neoformans*, unicelular, inalada; multiplica-se por **brotamento** (uma célula-filha cresce grudada e se solta).
- **Bolor:** *Aspergillus fumigatus*, formado por filamentos (**hifas**) que crescem e soltam **esporos** (no texto do jogo, "esporo", não "conídio"), que viram colônias novas. O conjunto de hifas é o micélio (OpenStax, Fungi).
- **Oportunismo:** os esporos estão no ar, a maioria das pessoas os inala sem adoecer, e a forma invasiva atinge sobretudo quem tem a defesa enfraquecida ([CDC, aspergilose](https://www.cdc.gov/aspergillosis/about/); [CDC, prevenção](https://www.cdc.gov/aspergillosis/prevention)). **Enquadramento correto (CC-05c): o risco vem da defesa fraca, não de mais esporos inalados**; a redação "quanto pior o paciente chega, mais esporos se instalam" inverte a causa e vira "quanto mais fraco o paciente, mais fácil para os esporos se instalarem" (**pendente de redação**). Em texto de criptococo, não escrever que ele "só" aproveita organismo enfraquecido: *C. gattii* também afeta pessoas saudáveis ([MSD Manual](https://www.msdmanuals.com/pt/casa/infec%C3%A7%C3%B5es/infec%C3%A7%C3%B5es-f%C3%BAngicas/criptococose); [Ministério da Saúde](https://www.gov.br/saude/pt-br/assuntos/saude-de-a-a-z/c/criptococose)). No jogo, a carga inicial de esporos depende dos sinais vitais ao fim da Fase 2 e das cargas de Reserva gastas: é **regra de jogo**. O jogo **não afirma** que o antibiótico causa aspergilose; o CDC liga "doses altas de antibióticos" a risco fúngico em geral, não à aspergilose especificamente ([CDC, fatores de risco](https://www.cdc.gov/fungal/risk-factors/index.html)).

## Nanobô 3.0 — casos, órgãos e chefes (30/11/2026)

> **Vigente para o 3.0.** Base: a pesquisa de 29/11 em `.hermes/pesquisa-nanobo3-2026-11-29/biologia-fases-chefes.md` e as fontes já verificadas nas seções do 2.0 acima. O método da pesquisa: "(snippet)" é o que foi visto só no resumo de busca; o resto foi lido na página. As afirmações só com trecho de busca ou marcadas **NÃO verificado** não entram em texto do jogo com nome de remédio nem com mecanismo incerto, conforme a spec §8.6. O jogo apresenta toda arma como **regra do jogo, inspirada em** um remédio ou uma prática real; nenhuma arma recomenda tratamento.

### Léo — coração e a vegetação da endocardite

- **Como a vegetação nasce:** o endotélio lesado libera fator tecidual e o corpo monta uma vegetação estéril de plaquetas e fibrina; os micróbios aderem por adesinas, se multiplicam e a vegetação amadurece ([MSD Manual, endocardite infecciosa](https://www.msdmanuals.com/pt/profissional/doen%C3%A7as-cardiovasculares/endocardite/endocardite-infecciosa)).
- **Biofilme:** muitos colonizadores produzem biofilmes de polissacarídeos que os protegem das defesas imunitárias e impedem a penetração de antibióticos (mesma página).
- **Agentes:** *S. aureus* e estreptococos causam 80–90% dos casos; *S. aureus* é dos poucos que infectam válvulas normais. O lado esquerdo (aórtico, mitral) é o mais comum; o direito (tricúspide) é típico em usuários de droga injetável. Fragmentos viram êmbolos para rins, baço e cérebro (pulmão, no lado direito) (MSD).
- **Tratamento real:** antibiótico IV prolongado (cerca de 2 a 8 semanas) e cirurgia quando necessário (desbridamento, reparo ou troca de válvula) (MSD). **Fibrinolítico não é tratamento de endocardite**; o Bisturi do jogo representa a cirurgia.
- **Válvula e fluxo:** as válvulas garantem o fluxo unidirecional ([OpenStax A&P 2e, 19.1](https://openstax.org/books/anatomy-and-physiology-2e/pages/19-1-heart-anatomy)).
- **Coágulo:** a fibrina vem do fibrinogênio pela trombina, e a plasmina degrada a fibrina; um pedaço de trombo que se solta é um êmbolo ([OpenStax A&P 2e, 18.5](https://openstax.org/books/anatomy-and-physiology-2e/pages/18-5-hemostasis)).
- **No jogo:** a arena abre e fecha no ritmo do coração e a corrente vai num sentido só; a armadura de plaquetas e fibrina só cai com o Bisturi (item do órgão), e o núcleo em biofilme pede 3 doses do antibiótico, com a regra de 2 doses e resistência. O chefe solta cocos; os êmbolos que chegam à saída custam vitais. **Regra do jogo**, com a cirurgia como inspiração.

### Vias aéreas — VSR e o sincício

- **Sincício:** a proteína de superfície do VSR funde células do hospedeiro em "multinucleated giant cells called syncytia". Quase todos se infectam até os 2 anos; é grave em bebês e, em adultos, costuma ser como um resfriado ([OpenStax Microbiology, 22.3](https://openstax.org/books/microbiology/pages/22-3-viral-infections-of-the-respiratory-tract)). A spec §8.6 acrescenta os idosos ao grupo de risco; o jogo diz "bebês e idosos".
- **Proteína F e epitélio:** a proteína F na membrana da célula infectada promove a fusão célula-célula; a descamação do epitélio e a obstrução de bronquíolos aparecem em trecho de busca ([PMC3749528](https://pmc.ncbi.nlm.nih.gov/articles/PMC3749528)) — **snippet**, não usado como mecanismo no texto do jogo.
- **Brasil:** o VSR causa cerca de 80% das bronquiolites em menores de 2 anos, e o SUS incorporou nirsevimabe para prematuros e vacina para gestantes (trecho de busca, [Agência Brasil](https://agenciabrasil.ebc.com.br/saude/noticia/2025-02/sus-incorpora-vacina-contra-virus-sincicial-respiratorio)) — **snippet**; o jogo não cita números nem vacinas.
- **No Léo:** aos 16 anos a infecção costuma ser leve; no jogo ela pesa porque a defesa dele está fraca (spec §8.6). **No jogo:** o vírus livre é neutralizado por anticorpos; a célula infectada é destruída pelo Ataque T; o tempo do vírus dentro da célula representa a multiplicação antes da ruptura; o chefe é o sincício, com núcleos como ponto fraco e uma rajada de vírus com aviso. **Regra do jogo.**
- **Latência:** o VSR não estabelece latência; no jogo, o tempo do vírus dentro da célula representa a multiplicação antes da ruptura. A comparação com a catapora (latência real, nos nervos) fica só na anotação 7 e não descreve o VSR.

### Pulmão — Aspergillus invasivo

- **Aspergiloma ≠ aspergilose invasiva:** o aspergiloma é uma bola fúngica pulmonar cavitária, muitas vezes sequela de uma condição prévia como a tuberculose; é uma massa de hifas que geralmente fica na cavidade, pode causar hemoptise e **não responde à terapia antifúngica sistêmica**; a cirurgia pode ser necessária. A aspergilose invasiva é angioinvasiva, ocorre em neutropênicos e é tratada com voriconazol ([MSD Manual, aspergilose](https://www.msdmanuals.com/pt/profissional/doen%C3%A7as-infecciosas/fungos/aspergilose)).
- **Frequência:** cerca de 70% dos aspergilomas vêm de TB prévia, em trecho de busca ([PMC8560104](https://pmc.ncbi.nlm.nih.gov/articles/PMC8560104)) — **snippet**; não usado no jogo.
- **Esporos:** estão em todo lugar e são inalados todo dia; a aspergilose **não passa de pessoa a pessoa** ([CDC, aspergilose](https://www.cdc.gov/aspergillosis/about/index.html)).
- **Invasão:** conídios de *Aspergillus* de 2–3 µm escapam da depuração mucociliar; as hifas invadem o epitélio e depois os vasos, com trombose e necrose ([PMC4823921](https://pmc.ncbi.nlm.nih.gov/articles/PMC4823921/)).
- **No Léo (defesa fraca):** o chefe é a **colônia invasiva** (a corrida da hifa até o vaso), não o aspergiloma de cavidade. **No jogo:** as hifas correm para o vaso, o Bisturi corta as amarras, a Perfuração fere o núcleo e o chefe solta leques de esporos. **Regra do jogo.**
- **A Perfuração:** inspirada na anfotericina B, que se liga ao ergosterol e forma poros (ver §"Fase 3 — fungos no pulmão"). O jogo **não afirma** que a anfotericina B é o tratamento da aspergilose invasiva: a referência clínica acima cita o voriconazol, e a arma do jogo é uma regra inspirada no mecanismo dos poliênicos.

### Intestino — *C. difficile* e a pseudomembrana

- **Comensal que cresce demais:** o *C. difficile* cresce quando a microbiota normal é perturbada pelo uso prolongado de antibiótico; o transplante fecal tem mais de 90% de sucesso ([OpenStax Microbiology, 24.3](https://openstax.org/books/microbiology/pages/24-3-bacterial-infections-of-the-gastrointestinal-tract)).
- **Risco e esporo:** o risco é até 10 vezes maior durante o antibiótico e no mês seguinte; a disrupção da microbiota pode durar meses; os esporos sobrevivem meses a anos ([CDC, *C. diff*](https://www.cdc.gov/c-diff/about/index.html)).
- **Competição:** a microbiota residente compete por sítios de ligação e nutrientes ([OpenStax Microbiology, 17.1](https://openstax.org/books/microbiology/pages/17-1-physical-defenses)).
- **Toxinas:** as toxinas TcdA e TcdB matam células epiteliais; a colite pseudomembranosa é uma pseudomembrana de fibrina, células mortas e leucócitos (OpenStax 24.3).
- **Espectro estreito:** o antibiótico de espectro estreito que poupa a microbiota (exemplo citado na pesquisa) está **NÃO verificado**; o jogo não nomeia remédio e usa a classe como regra.
- **No jogo:** a microbiota aliada cai com o antibiótico do caso, com a Reserva gasta e com tiros errados; o esporo germina nos lugares sem aliado (competição por espaço); a pseudomembrana é o chefe, com manchas de toxina que deixam o chão lento e esporos que acordam quando um aliado morre. **Regra do jogo.**

### Malária — *Plasmodium vivax*

- **Brasil:** cerca de 99,9% dos casos de 2023 estavam na Amazônia e o *P. vivax* respondia por 80–84% (trecho de busca, [Boletim Epidemiológico, MS](https://www.gov.br/saude/pt-br/centrais-de-conteudo/publicacoes/boletins/epidemiologicos/edicoes/2024/boletim-epidemiologico-volume-55-no-01)) — **snippet**. A spec §8.6 fixa "no Brasil é sobretudo *P. vivax*"; o jogo não cita porcentagens.
- **Vetor:** a malária é transmitida pela fêmea do *Anopheles*; o *P. vivax* domina fora da África subsaariana; há ACT para *P. falciparum* e as vacinas RTS,S e R21 ([OMS, malária](https://www.who.int/news-room/fact-sheets/detail/malaria)).
- **Ciclo:** esporozoítos → fígado (esquizontes → merozoítos) → hemácias (o esquizonte rompe e libera merozoítos); gametócitos vão para o mosquito; *P. vivax* e *P. ovale* têm **hipnozoítos dormentes no fígado**, que causam recaídas ([CDC DPDx, malária](https://www.cdc.gov/dpdx/malaria/index.html)).
- **Febre em ciclo:** a liberação sincronizada causa febre em ciclos de cerca de 2 dias (terçã, vivax/ovale) ou 3 dias (quartã, malariae) ([OpenStax Microbiology, 25.4](https://openstax.org/books/microbiology/pages/25-4-parasitic-infections-of-the-circulatory-and-lymphatic-systems)).
- **Tratamento real:** o esquema do SUS para vivax (dois remédios, um deles para atingir os hipnozoítos, com teste de G6PD antes) está só em trecho de busca ([MS, esquemas de tratamento](https://www.gov.br/saude/pt-br/centrais-de-conteudo/publicacoes/svsa/malaria/tratamento/esquemas-recomendados-para-o-tratamento-da-malaria-no-brasil.pdf)) — **snippet**; o jogo não nomeia esses remédios. A **Cura radical** é a regra do jogo para o hipnozoíto, inspirada no tratamento da fase hepática.
- **No jogo:** salas do fígado com hepatócitos e hipnozoítos; salas do sangue com hemácias que estouram em ciclo e o termômetro da febre; chefe esquizonte com ondas de merozoítos; o hipnozoíto deixado para trás volta como recaída na 2ª fase do chefe. **Regra do jogo.**

### Chagas — *Trypanosoma cruzi*

- **Transmissão:** vetorial (fezes do barbeiro em ferida ou mucosa), oral (alimento ou bebida contaminados), congênita, transfusão/transplante e acidental. Fase aguda: febre prolongada e sinal na porta de entrada; fase crônica (anos depois): cardíaca ou digestiva. Tratamento: benznidazol (SUS), com nifurtimox como alternativa ([Ministério da Saúde, doença de Chagas](https://www.gov.br/saude/pt-br/assuntos/saude-de-a-a-z/d/doenca-de-chagas)).
- **Fases e eficácia:** nifurtimox e benznidazol são eficazes na fase aguda e muito menos na crônica; 20–30% desenvolvem a doença crônica (OpenStax 25.4).
- **Ciclo:** tripomastigotas nas fezes do barbeiro entram pela lesão da picada ou pela mucosa, invadem células e viram amastigotas, que se multiplicam por divisão binária, viram tripomastigotas e vão ao sangue; **tripomastigotas do sangue não se replicam**; o músculo leva a megaesôfago, megacólon e cardiomiopatia ([CDC DPDx, tripanossomíase americana](https://www.cdc.gov/dpdx/trypanosomiasisamerican/index.html)).
- **Via oral:** a transmissão oral por açaí e caldo de cana aparece como cerca de 70% dos casos agudos no Brasil em trecho de busca ([Afya](https://portal.afya.com.br/infectologia/acai-contaminado-trypanosoma-cruzi-doenca-de-chagas-e-encontrado-em-10-das-amostras-no-rj-e-pa)) — **snippet**; o jogo não cita o número, só a via oral do açaí.
- **CD8:** o papel dos linfócitos T CD8 no controle do *T. cruzi* está **NÃO verificado** nesta pesquisa; não entra em texto.
- **No jogo:** tripomastigotas rápidos que não se dividem; células do músculo com ninhos de amastigotas que estouram; chefe ninho de amastigotas no ritmo do coração, com o relógio de fase aguda para crônica (no jogo, depois de 90 s o Tripanocida vale metade). **Regra do jogo**, com o benznidazol como inspiração. O Ataque T no Chagas é só regra do jogo: o texto não liga o linfócito T citotóxico ao *T. cruzi* (o papel dos CD8 não foi verificado).

### Tuberculose — *Mycobacterium tuberculosis*

- **Bacilo e parede:** é um bastão "acid-fast", não esporulado, com parede rica em ácidos micólicos cerosos; sobrevive e se multiplica **dentro de macrófagos**; as lesões isoladas formam tubérculos (granulomas) com centro caseoso; a ruptura dissemina (TB miliar); lesões calcificadas (complexo de Ghon) guardam bactérias viáveis que podem reativar; o crescimento é lento. Drogas: isoniazida, rifampicina, etambutol e pirazinamida; existem MDR-TB e XDR-TB ([OpenStax Microbiology, 22.2](https://openstax.org/books/microbiology/pages/22-2-bacterial-infections-of-the-respiratory-tract)).
- **Granuloma:** são "pockets of infected tissue walled off and surrounded by WBCs" quando a inflamação aguda falha ([OpenStax Microbiology, 17.5](https://openstax.org/books/microbiology/pages/17-5-inflammation-and-fever)). É **defesa do corpo**, não inimigo (spec §8.6).
- **Ziehl-Neelsen:** carbolfucsina com calor → álcool-ácido → azul de metileno; os álcool-ácido-resistentes ficam vermelho/rosa e os outros ficam azuis, por causa dos ácidos micólicos ([OpenStax Microbiology, 2.4](https://openstax.org/books/microbiology/pages/2-4-staining-microscopic-specimens)).
- **Gram:** a micobactéria cora mal ou de forma variável no Gram, em trecho de busca ([Microbe Online](https://microbeonline.com/mycobacterium-overview/)) — **snippet**; a spec §8.6 fixa a regra: é BAAR, não Gram−, e o texto diz "cora mal pelo Gram".
- **Brasil:** "bacilo de Koch"; transmissão por aerossóis (tosse, fala); o tratamento "dura no mínimo 6 meses", é gratuito e só no SUS; tratamento irregular pode gerar TB resistente; BCG ao nascer; mais de 84 mil casos novos e cerca de 6 mil mortes por ano ([Ministério da Saúde, tuberculose](https://www.gov.br/saude/pt-br/assuntos/saude-de-a-a-z/t/tuberculose)).
- **No jogo:** na sala 1 o Gram falha ("inconclusivo") e a Ruptura e a Dissolução não fazem efeito, sem trava; na sala 2 a coloração de Ziehl-Neelsen libera o Tratamento combinado; a estação da sala 4 aplica a coloração a uma sala inteira; cada bacilo pede uma série de doses espaçadas, e parar no meio gera TB resistente (só a Reserva elimina). Chefe granuloma: muralha de macrófagos (descobrir quais carregam bacilo), centro caseoso que abre e núcleo. **Regra do jogo.**

### Aliados — microbiota e macrófago

- **Microbiota:** a residente compete por sítios de ligação e nutrientes (OpenStax 17.1); a maior parte das bactérias do corpo é inofensiva ou útil. No jogo ela é aliada: não é alvo, e o tiro nela custa vitais como o tiro numa célula (spec §8.1).
- **Macrófago:** faz fagocitose e reconhecimento de patógenos ([OpenStax Microbiology, 17.4](https://openstax.org/books/microbiology/pages/17-4-pathogen-recognition-and-phagocytosis)); na TB pode abrigar o bacilo sem matá-lo (OpenStax 22.2). No jogo é aliado; o granuloma é uma muralha de macrófagos.
- **Regra do jogo:** a carga inicial da microbiota do intestino cai com a Reserva gasta no caso e com tiros errados (`microbiota_start`, Task 10); o esporo do *C. difficile* só germina onde falta aliado.

### Armas — regra do jogo, inspirada em

| Arma | Regra do jogo | Inspiração real | Fonte |
|---|---|---|---|
| Ruptura | quebra a parede da Gram+ | antibióticos que impedem a montagem da parede, como a penicilina | [OpenStax 14.3](https://openstax.org/books/microbiology/pages/14-3-mechanisms-of-antibacterial-drugs) |
| Dissolução | age na membrana externa da Gram- | polimixinas, que desorganizam a membrana externa | [OpenStax 14.3](https://openstax.org/books/microbiology/pages/14-3-mechanisms-of-antibacterial-drugs) |
| Reserva | mata a resistente, com 2 cargas por órgão | antibióticos de reserva, usados quando os comuns falham | [Bull. WHO 2025](https://pmc.ncbi.nlm.nih.gov/articles/PMC12706710/) |
| Neutralização | prende o vírus livre | anticorpos neutralizantes | [SBI/Fiocruz](https://exposicaocovid19.sbi.org.br/imunidade/) |
| Ataque T | destrói a célula infectada, custando vitais | linfócito T citotóxico | [OpenStax 6.2](https://openstax.org/books/microbiology/pages/6-2-the-viral-life-cycle) |
| Perfuração | abre poros na membrana do fungo | anfotericina B, que se liga ao ergosterol | [Pharmacology 2e](https://pressbooks.pub/uwecpharmacology2e/chapter/3-15-antifungals/) |
| Bisturi | corta fibrina e hifas | cirurgia: desbridamento e troca de válvula | [MSD, endocardite](https://www.msdmanuals.com/pt/profissional/doen%C3%A7as-cardiovasculares/endocardite/endocardite-infecciosa) |
| Espectro estreito | acerta o *C. difficile* e poupa a microbiota | antibióticos de espectro estreito, que poupam a microbiota | classe: [OpenStax 24.3](https://openstax.org/books/microbiology/pages/24-3-bacterial-infections-of-the-gastrointestinal-tract); remédio específico **NÃO verificado** |
| Esquizonticida | age no esquizonte dentro da hemácia | remédios antimaláricos que atuam no sangue | classe: [CDC DPDx](https://www.cdc.gov/dpdx/malaria/index.html); nomes do esquema do SUS são **snippet** e não entram |
| Cura radical | atinge o hipnozoíto no fígado | tratamento da fase hepática da malária | [CDC DPDx](https://www.cdc.gov/dpdx/malaria/index.html); nomes são **snippet** e não entram |
| Tripanocida | age no tripomastigota do sangue | benznidazol | [MS, Chagas](https://www.gov.br/saude/pt-br/assuntos/saude-de-a-a-z/d/doenca-de-chagas) |
| Tratamento combinado | 4 doses espaçadas no bacilo | isoniazida, rifampicina, etambutol e pirazinamida | [OpenStax 22.2](https://openstax.org/books/microbiology/pages/22-2-bacterial-infections-of-the-respiratory-tract) |

### Prevenção nas altas

- **Malária:** mosquiteiro, repelente e o mosquito *Anopheles*, que transmite pela picada da fêmea ([OMS](https://www.who.int/news-room/fact-sheets/detail/malaria)); a malária não passa por contato (spec §8.6).
- **Chagas:** branqueamento do açaí e o barbeiro, que transmite pelas **fezes** ([MS](https://www.gov.br/saude/pt-br/assuntos/saude-de-a-a-z/d/doenca-de-chagas); [CDC DPDx](https://www.cdc.gov/dpdx/trypanosomiasisamerican/index.html)).
- **Tuberculose:** no mínimo 6 meses de tratamento, gratuito no SUS, e a vacina BCG ao nascer ([MS](https://www.gov.br/saude/pt-br/assuntos/saude-de-a-a-z/t/tuberculose)).

### Fichário — nomes canônicos das espécies

Os nomes abaixo são os canônicos do fichário; o código usa exatamente estes em `phases[].members[].name` e em `codex_note` para as notas casarem. Revisão de 01/12: os cinco nomes de célula e parasita passaram a ser os do jogo, e não os da lista da Task 11 (`Hepatócito` no lugar de `Célula do fígado`, `Hemácia` no lugar de `Hemácia infectada`, `Merozoíto` no lugar de `Plasmódio`, `Tripomastigota` no lugar de `Trypanosoma cruzi` e `Bacilo de Koch` no lugar de `Mycobacterium tuberculosis`).

- `Staphylococcus aureus`, `Streptococcus pyogenes`, `Clostridium tetani`, `Escherichia coli`, `Moraxella catarrhalis`, `Pseudomonas aeruginosa`;
- `Célula endotelial`, `Célula epitelial`, `Célula alveolar`, `Célula intestinal`, `Hepatócito`, `Célula do músculo`;
- `VSR`, `Levedura (Cryptococcus)`, `Bolor (Aspergillus)`, `Esporo de bolor`;
- `Microbiota do intestino`, `Macrófago`, `Clostridioides difficile`, `Esporo de C. difficile`;
- `Merozoíto`, `Esquizonte`, `Hipnozoíto`, `Esporozoíto`, `Gametócito`;
- `Hemácia`, `Tripomastigota`, `Amastigota`, `Ninho de amastigotas`, `Macrófago infectado`;
- `Bacilo de Koch`, `Bacilo MDR`.

Os dez chefes são `Vegetação da endocardite`, `Sincício do VSR`, `Colônia de Aspergillus`, `Pseudomembrana do C. difficile`, `Esquizonte da malária`, `Ninho de amastigotas`, `Granuloma da tuberculose`, `Merossomo`, `Chagoma de inoculação` e `Linfonodo caseoso`; o nome é o de `boss_name(kind)`.

### Fichário do 01/12 — formas e fichas de conceito

Acrescenta o que as fichas novas afirmam, com a fonte ao lado. O que é **regra do jogo** está marcado assim.

- **Esporozoíto e hipnozoíto:** o mosquito injeta esporozoítos; eles invadem hepatócitos e dão esquizontes hepáticos ou **hipnozoítos dormentes**, que causam recaída no *P. vivax* e no *P. ovale* ([CDC DPDx, malária](https://www.cdc.gov/dpdx/malaria/index.html)).
- **Merossomo:** o esquizonte hepático libera merozoítos dentro de **merossomos**, vesículas que brotam do hepatócito e alcançam os sinusoides ([Sturm et al., *Science* 313, 2006](https://www.science.org/doi/10.1126/science.1129720)). É mecanismo, não texto de remédio: no jogo, o Merossomo é um chefe e a Cura radical é a arma que age nele (**regra do jogo**).
- **Gametócito:** é a forma **sexual**, que não se replica no sangue humano; só o mosquito a leva e continua o ciclo ([CDC DPDx, malária](https://www.cdc.gov/dpdx/malaria/index.html)). Forma arredondada no *P. vivax*; no jogo não ataca e foge para a borda (**regra do jogo**).
- **Chagoma de inoculação e sinal de Romaña:** o *T. cruzi* entra pela pele lesada ou pela mucosa; a porta de entrada pode inflamar e formar o **chagoma**, e na pálpebra o **sinal de Romaña** (edema palpebral unilateral) ([CDC DPDx, tripanossomíase americana](https://www.cdc.gov/dpdx/trypanosomiasisamerican/index.html)). No jogo, o chagoma tem nódulos que pedem leitura e Ataque T (**regra do jogo**).
- **Amastigota e macrófago infectado:** tripomastigotas invadem células, entre elas macrófagos, viram amastigotas e se multiplicam por divisão binária; o macrófago não elimina o parasita ([CDC DPDx, tripanossomíase americana](https://www.cdc.gov/dpdx/trypanosomiasisamerican/index.html); [OpenStax 25.4](https://openstax.org/books/microbiology/pages/25-4-parasitic-infections-of-the-circulatory-and-lymphatic-systems)). No jogo, o macrófago infectado leva o ninho até a célula do músculo (**regra do jogo**).
- **Complexo de Ghon e linfonodo caseoso:** a lesão pulmonar mais o linfonodo que a drena formam o **complexo de Ghon**; o centro é **caseoso**, a lesão é isolada por uma parede de células de defesa, e lesões calcificadas guardam bacilos viáveis que podem reativar ([OpenStax 22.2](https://openstax.org/books/microbiology/pages/22-2-bacterial-infections-of-the-respiratory-tract); [OpenStax 17.5](https://openstax.org/books/microbiology/pages/17-5-inflammation-and-fever)). No jogo, a cápsula do linfonodo só cai com doses do Tratamento combinado **em ritmo**, e a pausa longa a regenera (**regra do jogo**).
- **MDR e adesão:** existem TB multirresistente (MDR-TB) e extensivamente resistente (XDR-TB) ([OpenStax 22.2](https://openstax.org/books/microbiology/pages/22-2-bacterial-infections-of-the-respiratory-tract)); o tratamento irregular pode gerar TB resistente, e o esquema dura no mínimo 6 meses, gratuito no SUS ([Ministério da Saúde, tuberculose](https://www.gov.br/saude/pt-br/assuntos/saude-de-a-a-z/t/tuberculose)). No jogo, o bacilo MDR pede 6 doses seguidas e a pausa longa o torna resistente, com só a Reserva o eliminando (**regra do jogo**). **Adesão** é tomar as doses no ritmo prescrito até o fim; o jogo ensina isso e não simula dose nem prazo reais.
- **BAAR:** a parede com ácidos micólicos retém o corante de Ziehl-Neelsen, e a micobactéria cora mal pelo Gram (ver §"Ziehl-Neelsen" e a regra da spec §8.6). A ficha não chama a micobactéria de Gram−.

### O que foi cortado por falta de fonte

- **CD8 no Chagas:** **NÃO verificado**; não entra em texto.
- **Antibiótico de espectro estreito que poupa a microbiota (exemplo citado):** **NÃO verificado**; o jogo usa a classe, sem nomear remédio.
- **Números da malária no Brasil (99,9% na Amazônia, 80–84% vivax):** **snippet**; o jogo só diz que o *P. vivax* é o mais comum.
- **Esquema do SUS para vivax (nomes e teste de G6PD):** **snippet**; o jogo não nomeia os remédios.
- **Cerca de 70% dos casos agudos de Chagas por via oral:** **snippet**; o jogo cita a via oral do açaí sem número.
- **VSR no Brasil (80% das bronquiolites, nirsevimabe, vacina materna):** **snippet**; não entra no jogo.
- **Cerca de 70% dos aspergilomas após TB:** **snippet**; não entra no jogo.
- **PfEMP1 e "knobs" do *P. falciparum*:** **snippet**; não usado (o caso é vivax).
- **"Eclipse" em virologia:** **NÃO verificado**; o 3.0 não usa o termo. A latência aparece só como comparação com a catapora, e o VSR é descrito como multiplicação dentro da célula antes da ruptura.
- **Flagelo da *E. coli* e ausência de flagelo nos cocos:** **NÃO verificado** em fonte lida; o texto do fichário descreve o comportamento do jogo, não o flagelo real de cada espécie.
- **Cápsula do *Cryptococcus* como proteção contra as 3 doses:** metáfora de jogo; a cápsula do *Cryptococcus* como proteção está **NÃO verificada** em fonte aberta, então o fichário não a cita.

### Fontes da pesquisa de 29/11

- [MSD Manual, endocardite infecciosa](https://www.msdmanuals.com/pt/profissional/doen%C3%A7as-cardiovasculares/endocardite/endocardite-infecciosa); [aspergilose](https://www.msdmanuals.com/pt/profissional/doen%C3%A7as-infecciosas/fungos/aspergilose).
- [OpenStax A&P 2e, 18.5 hemostasia](https://openstax.org/books/anatomy-and-physiology-2e/pages/18-5-hemostasis) e [19.1 coração](https://openstax.org/books/anatomy-and-physiology-2e/pages/19-1-heart-anatomy).
- OpenStax Microbiology: [2.4 coloração](https://openstax.org/books/microbiology/pages/2-4-staining-microscopic-specimens), [17.1 defesas](https://openstax.org/books/microbiology/pages/17-1-physical-defenses), [17.4 fagocitose](https://openstax.org/books/microbiology/pages/17-4-pathogen-recognition-and-phagocytosis), [17.5 inflamação e febre](https://openstax.org/books/microbiology/pages/17-5-inflammation-and-fever), [22.2 bactérias respiratórias](https://openstax.org/books/microbiology/pages/22-2-bacterial-infections-of-the-respiratory-tract), [22.3 vírus respiratórios](https://openstax.org/books/microbiology/pages/22-3-viral-infections-of-the-respiratory-tract), [24.3 bactérias gastrointestinais](https://openstax.org/books/microbiology/pages/24-3-bacterial-infections-of-the-gastrointestinal-tract), [25.4 parasitoses do sangue](https://openstax.org/books/microbiology/pages/25-4-parasitic-infections-of-the-circulatory-and-lymphatic-systems).
- CDC: [aspergilose](https://www.cdc.gov/aspergillosis/about/index.html), [*C. diff*](https://www.cdc.gov/c-diff/about/index.html), [DPDx malária](https://www.cdc.gov/dpdx/malaria/index.html), [DPDx tripanossomíase americana](https://www.cdc.gov/dpdx/trypanosomiasisamerican/index.html).
- Ministério da Saúde: [Chagas](https://www.gov.br/saude/pt-br/assuntos/saude-de-a-a-z/d/doenca-de-chagas), [tuberculose](https://www.gov.br/saude/pt-br/assuntos/saude-de-a-a-z/t/tuberculose), [boletim de malária 2024](https://www.gov.br/saude/pt-br/centrais-de-conteudo/publicacoes/boletins/epidemiologicos/edicoes/2024/boletim-epidemiologico-volume-55-no-01) (snippet), [esquemas de tratamento da malária](https://www.gov.br/saude/pt-br/centrais-de-conteudo/publicacoes/svsa/malaria/tratamento/esquemas-recomendados-para-o-tratamento-da-malaria-no-brasil.pdf) (snippet).
- [OMS, malária](https://www.who.int/news-room/fact-sheets/detail/malaria).
- PMC: [3749528](https://pmc.ncbi.nlm.nih.gov/articles/PMC3749528) (snippet), [8560104](https://pmc.ncbi.nlm.nih.gov/articles/PMC8560104) (snippet), [4823921](https://pmc.ncbi.nlm.nih.gov/articles/PMC4823921/); [Afya, açaí e Chagas](https://portal.afya.com.br/infectologia/acai-contaminado-trypanosoma-cruzi-doenca-de-chagas-e-encontrado-em-10-das-amostras-no-rj-e-pa) (snippet); [Agência Brasil, VSR](https://agenciabrasil.ebc.com.br/saude/noticia/2025-02/sus-incorpora-vacina-contra-virus-sincicial-respiratorio) (snippet); [Microbe Online, Mycobacterium](https://microbeonline.com/mycobacterium-overview/) (snippet).

## Fase 1 — bactérias e células próprias

| Agente | Tipo no jogo | Resistência do jogo | Informação curta para o scanner |
|---|---|---:|---|
| Bactéria Gram-positiva do cenário | Ameaça no cenário da missão | 2 pontos de resistência | pulso 1: “roxo · Staphylococcus aureus” (nome do agente); pulso 2: “Gram+ · parede espessa, rica em peptidoglicano”, com a revisão “Essa parede mais espessa distingue este grupo.” |
| Bactéria Gram-negativa do cenário | Ameaça no cenário da missão | 2 pontos de resistência | pulso 1: “vermelho · Escherichia coli”; pulso 2: “Gram- · parede fina sob membrana externa”, com a revisão “A membrana externa adicional distingue este grupo.” |
| Célula saudável própria | Célula a preservar; não é alvo | Não se aplica; ataques não a destroem | pulso 1: “célula do organismo · Célula epitelial”, sem coloração; pulso 2: “célula saudável do próprio organismo: preserve-a”, com a revisão “preserve a célula: as duas armas ferem o próprio organismo” |

Os textos do pulso 1 e do pulso 2 descrevem diferenças gerais do envelope celular: Gram− tem camada relativamente fina de peptidoglicano sob membrana externa; Gram+ tipicamente tem parede espessa e não possui essa membrana externa ([OpenStax Biology 2e](https://openstax.org/books/biology-2e/pages/22-2-structure-of-prokaryotes-bacteria-and-archaea)). Essas pistas apoiam a escolha da arma correspondente, conforme a regra do jogo registrada na #105.

### Nível do conteúdo no M4

| Conceito | Nível | O que o jogador vê |
|---|---|---|
| Resultado da coloração de Gram | Essencial | roxo ou vermelho (rosa), com o limite de que a cor não diz se a bactéria causa doença nem indica tratamento |
| Gram-positiva | Essencial | parede celular mais espessa, rica em peptidoglicano |
| Gram-negativa | Essencial | parede mais fina e uma camada externa extra (membrana externa explicada como camada com lipídios e açúcares) |
| Peptidoglicano | Essencial, introdutório | material de açúcares e peptídeos que faz parte da parede bacteriana |
| Armas Ruptura e Dissolução | Essencial, como regra do jogo | Ruptura mira a parede; Dissolução age na camada extra das Gram−; não equivale a escolher antibiótico real |
| Arma e célula própria | Essencial, como regra do jogo | no jogo, qualquer arma pode ferir a célula (−1 vida); isso não descreve efeitos de medicamentos reais |
| Nome do agente | Identificação, não classificação | o nome científico exibido identifica o agente do cenário; não diz o grupo Gram, não indica doença e não recomenda tratamento |
| Etapas da coloração | Para ir além | cristal violeta, iodo, álcool e safranina, nessa ordem; não é critério de vitória |
| Ligações cruzadas, transpeptidase, PBP | Para ir além | detalhes moleculares, apenas em material opcional e com fonte técnica |
| LPS, polimixina, efeitos clínicos | Para ir além | exemplos técnicos; não aparecem no feedback curto |
| Exceções da coloração e espécies | Fora do MVP | o jogo não representa exceções; nomeia os agentes do cenário na camada 1, sem inferir patogenicidade |

A classificação de nível é uma **estimativa pedagógica**: a BNCC do Ensino Médio organiza competências amplas e não lista peptidoglicano, LPS ou PBP como conteúdos obrigatórios. A presença da parede, do peptidoglicano e da distinção Gram+ / Gram− em materiais de preparação para o ENEM sustenta a inclusão como conteúdo escolar, não como prescrição curricular oficial.

### Simplificações do jogo

- A matriz Ruptura/Dissolução é uma regra de balanceamento e aprendizagem, não a eficácia de uma classe real de antibióticos.
- Ruptura e Dissolução são nomes de efeito, não de medicamentos, e a escolha da arma não recomenda tratamento.
- No jogo, as duas armas ferem a célula própria (D1); isso não diz que medicamentos reais sejam seguros nem perigosos.
- O nome do agente é identificação do cenário: não implica que a espécie cause doença, nem que toda bactéria do jogo seja patogênica.
- Os 2 pontos de “resistência” são pontos de combate, não resistência antimicrobiana.
- A coloração tem exceções e não identifica espécie, causa de doença nem tratamento.
- Nem toda bactéria causa doença; as ameaças são agentes do cenário.
- Dose, tempo de ação, diagnóstico e efeitos adversos não são simulados.

**Resistência** é um atributo abstrato de combate do jogo: cada acerto correto reduz um ponto; a bactéria requer dois acertos corretos para ser neutralizada, conforme #49. Não significa resistência a antibióticos nem permite inferir suscetibilidade médica a partir da coloração de Gram ([CDC — antimicrobial resistance](https://www.cdc.gov/antimicrobial-resistance/about/index.html); [CDC NARMS — glossary](https://www.cdc.gov/narms/glossary/index.html)). A célula própria não é destruída por ataques, conforme #49.

As bactérias do cenário são ameaças **da missão**, e o material não afirma que todas as bactérias causam doença. **Resolvido em 03/11 (noite):** com o nome na camada 1, a lista passou a ser conteúdo visível e foi revisada — *Bacillus subtilis* (não patogênico) saiu e entrou *Streptococcus pyogenes* (Gram+); *Escherichia coli* ficou como exemplo canônico de Gram−. Os seis binômios são **agentes do cenário**, e o briefing carrega a linha "os agentes desta missão são ameaças do cenário; nem toda bactéria causa doença". A tolerância imunológica ao próprio reduz respostas contra tecidos próprios, mas pode falhar em doenças autoimunes ([NCBI Bookshelf — Immunobiology](https://www.ncbi.nlm.nih.gov/books/NBK27174/)); portanto, “não atacar” é explicitamente uma regra da missão.

## Fase 2 — vírus

| Agente | Tipo no jogo | Resistência do jogo | Informação curta para o scanner |
|---|---|---:|---|
| Vírus da fase | Ameaça no contexto da missão | 1 ponto de resistência | “Vírus precisa de uma célula hospedeira para se multiplicar.” |

O texto descreve uma propriedade geral: vírus dependem de células hospedeiras para replicar-se ([NCBI Bookshelf — Introduction to Virology](https://www.ncbi.nlm.nih.gov/books/NBK8098/); [MedlinePlus — Viral Infections](https://medlineplus.gov/viralinfections.html)). “Ameaça” e a resistência de um ponto são classificações/valores de gameplay, não afirmações de que todo vírus infecta qualquer célula ou causa doença.

Os estados lisogênico e lítico, a transição temporizada e a multiplicação limitada estão descritos na #83; o modelo didático de ciclos virais está resumido pela [OpenStax Microbiology](https://openstax.org/books/microbiology/pages/6-2-the-viral-life-cycle). O scanner precisa informar o estado atual sem recomendar uma ação; os detalhes de cada pulso/camada e as consequências exatas da decisão permanecem **[PENDÊNCIA]** da dupla/PoC (#83, #87 e #88). O objetivo abaixo não antecipa esses detalhes.

## Objetivos de aprendizagem observáveis

### Fase 1

| OA | O jogador será capaz de… | Evidência no jogo |
|---|---|---|
| OA1 | interpretar o que o resultado roxo ou vermelho (rosa) indica | lê o resultado e identifica o grupo, sem inferir doença ou tratamento a partir do nome |
| OA2 | comparar as camadas externas e localizar o peptidoglicano | explica a diferença em palavras próprias e reconhece onde fica o peptidoglicano |
| OA3 | relacionar a estrutura observada ao alvo da arma | escolhe a arma correspondente e explica o alvo do jogo |
| OA4 | reconhecer e preservar a célula própria | evita atacar a célula e não conclui que a regra do jogo isenta medicamentos reais de efeitos adversos |

A evidência de aprendizagem é separada da pontuação geral: os contadores em memória da partida (#200) alimentam o resumo por objetivo (#174), e o pré/pós-teste P1–P4 pertence ao playtest do M5 (#134–#137).

### Fase 2

1. **Interpretar o ciclo viral mostrado no jogo.** O jogador distingue os estados lisogênico e lítico com base nas pistas disponibilizadas e relaciona o estado à transição/multiplicação observável. Evidência prevista: estado identificado e resposta do jogador registrada durante o encontro. **[PENDÊNCIA]** A pista exata do scanner, a decisão associada e as consequências a observar dependem da revisão das regras de #83/#87/#88.

Para cada fase, a evidência de aprendizagem deve ser separada de pontuação geral. **[PENDÊNCIA]** Definir limiar de sucesso e quais dados da partida serão registrados antes de considerar os objetivos avaliados.

## Revisão necessária antes do fechamento

- [x] Os dois integrantes revisaram e aprovaram os textos factuais e de scanner.
- [x] O nível do conteúdo do M4 foi separado entre essencial, “para ir além” e fora do MVP (03/11/2026).
- [x] A equipe revisou a lista de espécies exibida na camada 1 e o enquadramento como "agentes do cenário" (03/11, noite).
- [ ] A equipe confirmou os pulsos do scanner, decisões observáveis e evidências da Fase 2, sem conflitar com #83.
- [ ] A equipe definiu o limiar de sucesso da avaliação (o protocolo P1–P4 está proposto para o M5).

## Verificação com fontes (25/11/2026)

Veredito geral da pesquisa: nenhuma afirmação dos documentos foi achada errada; os problemas são de **enquadramento**. Marcação: **(trecho)** = lido só no resumo de uma busca, página não aberta por completo; **NV** = sem fonte lida. Termos acima do ensino médio (LPS, β-lactamase, transpeptidase) ficam **só aqui**, com fonte; não vão para o texto do jogador.

### OA1 e OA2: procarionte × eucarionte, forma e coloração de Gram

- Gram+ roxa e Gram− rosa/vermelha: cristal violeta, iodo, descolorante e safranina; a parede espessa da Gram+ retém o complexo roxo e a fina da Gram− o perde ([OpenStax Microbiology 2.4](https://openstax.org/books/microbiology/pages/2-4-staining-microscopic-specimens)). O teste tem limites (cultura velha pode parecer Gram−).
- Gram+ com parede espessa de peptidoglicano; Gram− com parede fina sob uma membrana externa, onde fica o LPS ([OpenStax Microbiology 14.3](https://openstax.org/books/microbiology/pages/14-3-mechanisms-of-antibacterial-drugs)). Fraseado escolar: [Prepara ENEM](https://www.preparaenem.com/biologia/bacterias-gram-positivas-e-negativas.htm) (não é autoridade).
- **Ajuste de CC-01a** ("um corante roxo tinge a parede"): "No laboratório, o corante roxo fica preso ou sai conforme a parede da bactéria." (**pendente de redação**.)
- "A forma não determina o Gram": correto; há coco Gram− (*Moraxella*, o meningococo) e coco Gram+ (*Staphylococcus*) ([CDC, meningococo](https://www.cdc.gov/meningococcal/about/index.html)). Nenhuma fonte tem a frase pronta.
- Núcleo × nucleoide e "bactéria sem núcleo" (OA1): **NV**, mas é biologia padrão do ensino médio.
- BNCC: os OA não aparecem nomeados (a base é por competências); o repositório os liga à competência 3 e à habilidade EM13CNT301 por reprodução secundária ([profez](https://profez.com.br/bncc/ciencias-da-natureza-e-suas-tecnologias/3-ano-em/em13cnt301)); o texto do MEC não foi aberto.

### OA3: as armas

- β-lactâmicos (penicilinas, cefalosporinas, carbapenêmicos) bloqueiam a ligação cruzada do peptidoglicano; como inibem a parede, são bactericidas, e a célula humana não faz peptidoglicano, o que torna o alvo seletivo. Penicilinas naturais agem sobretudo em Gram+; a vancomicina só em Gram+. Polimixinas desorganizam a membrana externa das Gram−, a ação não é seletiva, pode lesar rim e sistema nervoso, e a colistina é "droga de último recurso" ([OpenStax 14.3](https://openstax.org/books/microbiology/pages/14-3-mechanisms-of-antibacterial-drugs)).
- **Reserva:** a classificação AWaRe da OMS define "Reserva" como last-resort, para multirresistentes; a lista de 2025 traz 10 de Reserva, entre eles colistina e polimixina B, e a resistência à colistina em *Klebsiella* cresce ([Bull. WHO 2025](https://pmc.ncbi.nlm.nih.gov/articles/PMC12706710/)); a definição está em revisão pela OMS (prevista para 2027). Analogia brasileira, "não usar uma bala de canhão para matar uma formiga" ([Agência Brasil, 23/11/2026](https://agenciabrasil.ebc.com.br/saude/noticia/2026-11/uso-racional-de-antibioticos-pode-diminuir-bacterias-resistentes)).
- **Regra do jogo, com rótulo:** a divisão "Ruptura na Gram+, Dissolução na Gram−" é simplificação aceitável como regra de jogo e **enganosa se lida como farmacologia**; por isso o rótulo "regra do jogo, simplificada, inspirada em" e o "em geral".

### Espécies e a regra das armas

Esta foi a descoberta mais forte: a regra falhava em *N. meningitidis* (inverte os dois lados) e em *B. cereus*, e era frágil em *S. aureus*. Tabela das **seis espécies atuais**, com o que as fontes dizem na vida real:

| Espécie (forma · Gram) | Penicilina (Ruptura) | Polimixina (Dissolução) | Segue a regra? | Fontes |
|---|---|---|---|---|
| *S. aureus* (coco · +) | **a maioria resiste** (β-lactamase *blaZ*): só 13,5% de 3.083 isolados dos EUA em 2013 eram sensíveis (trecho); 85–90% hospitalar e 65–70% comunitária em 2001 (trecho); MRSA tem PBP alterada | não age (Gram+) | **Parcial.** Gram+ correto, mas a penicilina simples falha. **Nota no jogo: "muitas cepas resistem à penicilina"** | [PMC6886895](https://pmc.ncbi.nlm.nih.gov/articles/PMC6886895) (URL a conferir), [CDC EID 2001](https://www.cdc.gov/eid/article/7/2/pdfs/70-0178.pdf) (PDF deu 404) |
| *S. pyogenes* (coco · +) | **sensível**: "nunca houve relato" de resistência clínica no grupo A; penicilina ou amoxicilina é a escolha | não age | **Sim** | [CDC, faringite](https://www.cdc.gov/groupastrep/diseases-hcp/strep-throat.html) |
| *M. catarrhalis* (diplococo · −) | **resiste**: mais de 95% dos isolados clínicos, por β-lactamase (BRO-1/BRO-2); cefalosporinas de 2ª e 3ª geração funcionam | a maioria das cepas é sensível à colistina, algumas resistentes (página arquivada do CDC, trecho; sem ponto de corte oficial) | **Sim**, com a fonte da polimixina fraca | [PMC7029268](https://pmc.ncbi.nlm.nih.gov/articles/PMC7029268), [CDC arquivo 2009](https://webarchive.library.unt.edu/eot2008/20090111022708/http:/www.cdc.gov/std/Gonorrhea/lab/Mcat.htm) |
| *C. tetani* (bacilo · +) | **sensível**: penicilina G cristalina ou metronidazol, sem evidência clara de superioridade | não age em Gram+ | **Sim** | [Guia de Vigilância em Saúde, MS, 6ª ed. 2023](https://www.sjp.pr.gov.br/wp-content/uploads/2024/07/TETANO-ACIDENTAL-GUIA-DE-VIGILANCIA-EM-SAUDE.pdf); polimixina: [PMC8406936](https://www.ncbi.nlm.nih.gov/pmc/articles/PMC8406936/), [PMC6519339](https://pmc.ncbi.nlm.nih.gov/articles/PMC6519339) |
| *E. coli* (bacilo · −) | variável (não pesquisado) | polimixinas agem em *E. coli*, *Klebsiella* e *Pseudomonas* (trecho) | **Sim** para a Dissolução | [PMC6440778](https://pmc.ncbi.nlm.nih.gov/articles/PMC6440778), [MSD Vet](https://www.msdvetmanual.com/pharmacology/antibacterial-agents/polymyxins) |
| *P. aeruginosa* (bacilo · −) | resistente à penicilina G simples (**NV**) | colistina/polimixina como último recurso em cepas multirresistentes (trecho) | **Sim** | [CDC, Pseudomonas](https://www.cdc.gov/pseudomonas-aeruginosa/about/index.html) |

Fatos de apoio:

- *S. aureus* é portador nasal comum, até 30% da população ([PubMed 30349525](https://pubmed.ncbi.nlm.nih.gov/30349525/), trecho); cerca de 1 em 10 pessoas carrega o meningococo na garganta sem adoecer ([CDC](https://www.cdc.gov/meningococcal/about/index.html)). A maioria das *E. coli* é inofensiva e útil no intestino, e só algumas cepas causam doença ([CDC, E. coli](https://www.cdc.gov/ecoli/about/index.html)); uma linha de Anotação pode dizer "no intestino quase sempre é útil; esta cepa é a que causa doença".
- *M. catarrhalis*: diplococo Gram−, colonizador comum das vias respiratórias superiores, causa otite média em crianças e infecção respiratória baixa em adultos com DPOC ou imunossuprimidos ([PMC7029268](https://pmc.ncbi.nlm.nih.gov/articles/PMC7029268)); não móvel (provável; [PMC163240](https://pmc.ncbi.nlm.nih.gov/articles/PMC163240), fonte primária não aberta); bacteremia é incomum (**NV**).
- *C. tetani*: bacilo Gram+ anaeróbio, esporulado, esporos persistem no ambiente por anos; reservatório no solo e no intestino de animais; os esporos entram por ferimentos e a toxina (tetanospasmina) causa espasmos; incubação típica de 5 a 15 dias; não passa de pessoa a pessoa (Guia MS, acima). Flagelos peritríquios em material universitário ([e-Disciplinas USP](https://edisciplinas.usp.br/mod/resource/view.php?id=2686866), trecho; algumas cepas são imóveis). A prevenção principal é a vacina ([CDC](https://www.cdc.gov/tetanus/hcp/clinical-guidance/index.html) diz que antibiótico não é recomendado para prevenir tétano em ferimento).
- **Limite da substituição:** *C. tetani* é anaeróbio de ferimentos e *M. catarrhalis* vem do trato respiratório; nenhuma das duas é típica de corrente sanguínea. No jogo é licença de simplificação, dita numa Anotação.
- **Espécies antes e por que saíram:** *N. meningitidis* é tratada com penicilina G ou ceftriaxona, mesmo sendo Gram−, e não responde à polimixina (o ágar Thayer-Martin usa colistina para eliminar outros Gram− que *Neisseria* tolera) ([MSD pt-BR](https://www.msdmanuals.com/pt-br/profissional/doen%C3%A7as-infecciosas/cocos-e-cocobacilos-gram-negativos/doen%C3%A7as-meningoc%C3%B3cicas), [CDC clínico](https://www.cdc.gov/meningococcal/hcp/clinical-guidance)); *B. cereus* é Gram+ com β-lactamase potente e resistência marcada a β-lactâmicos ([Clin. Microbiol. Rev., PMC2863360](https://pmc.ncbi.nlm.nih.gov/articles/PMC2863360/), trecho).
- **Alternativas pesquisadas e não usadas:** *Listeria monocytogenes* (Gram+ bacilo, ampicilina/penicilina como padrão; melhor ligação com infecção invasiva, menos conhecida; [CDC](https://www.cdc.gov/listeria/about/index.html)), *Corynebacterium diphtheriae* (bacilo Gram+, sensível à penicilina) e *Acinetobacter baumannii* (cocobacilo Gram−, usada com polimixina).

### OA4: resistência e uso racional

- O mecanismo é seleção: "o antibiótico mata as mais fraquinhas, mas as resistentes sobrevivem e tomam o espaço" ([Agência Brasil](https://agenciabrasil.ebc.com.br/saude/noticia/2026-11/uso-racional-de-antibioticos-pode-diminuir-bacterias-resistentes)). A Anvisa, citando a OMS, aponta o uso indevido e excessivo como principal fator ([Anvisa 2020](https://www.gov.br/anvisa/pt-br/assuntos/noticias-anvisa/2020/resistencia-microbiana-saiba-o-que-e-e-como-evitar)). A Fiocruz diz que vem de alterações aleatórias no material genético ou da aquisição de genes ([Fiocruz/IOC](https://www.ioc.fiocruz.br/noticias/cartilha-alerta-para-os-riscos-da-resistencia-aos-antibioticos)). O traço é herdável e o germe é que resiste, não o corpo ([CDC](https://www.cdc.gov/antimicrobial-resistance/about/index.html)).
- Posição brasileira: "siga a prescrição". A literatura internacional contesta que "parar cedo" cause resistência ([BMJ 2017](https://www.bmj.com/content/358/bmj.j3418); réplica pedindo cautela no [One Health Trust](https://onehealthtrust.org/news-media/blog/should-you-finish-the-course-of-antibiotics/), só resultado de busca). O jogo adota "siga a prescrição até o fim" e **não entra na controvérsia**. A frase da Anvisa "interromper tratamentos... nunca é uma boa ideia" **não apareceu no corpo da página**: não citar.
- **Ajustes (pendentes de redação):**
  - OA4: "Tratamento mal feito deixa sobreviventes; as que sobrevivem se multiplicam e passam a resistência às filhas", e a mecânica de 2 doses e 6 s apresentada **como regra do jogo**;
  - CC-02b "Esta ficou resistente...": "Esta resistiu: o mesmo antibiótico não age mais nela nem nas filhas." ("ficou" sugere mudança por exposição);
  - CC-02c: acrescentar "até a Reserva pode deixar de funcionar";
  - "mutação ou troca de genes, selecionada pelo uso desnecessário ou mal feito".
- Defesas bacterianas: flagelo gira (CC-07a "chicote que gira" é metáfora aceitável), cápsula ajuda a evitar fagocitose, biofilme é matriz de polissacarídeos, endotoxina é o LPS da Gram− ([OpenStax 3.3, 9.1 e 15.3](https://openstax.org/books/microbiology/pages/15-3-virulence-factors-of-bacterial-and-viral-pathogens)). CC-08a/b e CC-09a corretos; CC-09b ("até pelo antibiótico") correto na essência, "pelo antibiótico" **NV**.

### Plasmídeo e conjugação (sala da ponte de plasmídeo, 03/12)

- Na **conjugação**, o DNA passa direto de uma bactéria para outra por um **pilus de conjugação**, que aproxima as duas células; a doadora copia o plasmídeo e manda a cópia, e a receptora passa a ser doadora também ([OpenStax Microbiology 11.6](https://openstax.org/books/microbiology/pages/11-6-how-asexual-prokaryotes-achieve-genetic-diversity)).
- Os **plasmídeos R** levam genes de resistência a antimicrobianos junto com os genes que controlam a própria transferência; a conjugação de plasmídeos R é um mecanismo importante de espalhamento da resistência entre bactérias (mesma fonte, "Consequences and Applications of Conjugation" e resumo do capítulo 11).
- **No jogo:** a doadora liga 3 vizinhas por pilus; em 15 s as vizinhas passam a pedir 2 doses a mais. Cortar o pilus com o Bisturi ou eliminar a doadora antes impede a passagem. **Regra do jogo:** o tempo, as 2 doses e o corte pelo Bisturi; na vida real não se corta pilus, e o que freia a resistência é o uso racional do antibiótico.
- Textos que usam esta seção: a conversa `sala_plasmideo` e a ficha `Plasmídeo` (PLA-01 a PLA-13 em `textos-do-jogo.md`).

### OA5 a OA7: anticorpos, vírus acelular, lisogênico e lítico

- Vírus: parasitas intracelulares obrigatórios, só ácido nucleico e capsídeo (às vezes envelope) ([Fiocruz/EPSJV, cap. 2](https://www.epsjv.fiocruz.br/sites/default/files/cap2.pdf)); [Brasil Escola](https://brasilescola.uol.com.br/biologia/virus-2.htm) (trecho).
- **RT-10:** "acelular: sem parede, ribossomos nem metabolismo" é absoluto demais; vira "acelular: sem metabolismo nem ribossomos próprios" (ASCII, sem acento maiúsculo; **pendente de redação**). CC-03a e RR-10 estão corretos.
- Anticorpos neutralizantes bloqueiam a entrada do vírus ([SBI/Fiocruz Rene Rachou](https://exposicaocovid19.sbi.org.br/imunidade/)); são produzidos por linfócitos B e plasmócitos ([PMC8706198](https://pmc.ncbi.nlm.nih.gov/articles/PMC8706198/), trecho). Dentro da célula atua o linfócito T citotóxico; sem antígeno viral, o anticorpo não tem alvo na célula saudável. Complemento opcional em 70 caracteres: "Anticorpos são feitos por plasmócitos (linfócitos B)."
- **Ciclos:** no lítico o fago faz cópias e a célula se rompe; no lisogênico o genoma do fago se integra como prófago, passa às filhas e fica latente até ser induzido (OpenStax 6.2). **CC-04a** ("fica dentro da célula, sem destruí-la ainda") é enganosa sem o rótulo de analogia; sugestão: "Escondido na célula, como o vírus da catapora fica nos nervos" (**pendente de redação**).
- **RT-13b** ("eclipse"): "eclipse" é conceito de virologia, **NV** em fonte lida; explicar em uma linha. O texto legado de `fase2-virus.md` ("o vírus de dentro eclode em até 3 novos"; "todo vírus nasce lisogênico") é enganoso (a célula libera os vírus) e já foi substituído em 14/11. "Célula rompe e solta 6 vírus": o 6 é de gameplay (uma célula produz muito mais). "irreversível: lisogênico → lítico não volta" é regra de jogo (nos fagos a indução é possível). Custo de −5 vitais da Lise: **NV** (dano colateral coerente com o jogo).
- Cenário: muco levado pelos cílios rumo à faringe está correto (resultados de busca, fontes em inglês e de baixa autoridade) e as células ciliadas são alvo de vírus respiratórios ([PMC11920889](https://pmc.ncbi.nlm.nih.gov/articles/PMC11920889/), trecho). "O vírus livre infecta qualquer célula livre" é simplificação (na realidade exige receptor específico).

### OA8: fungos

- Parede de quitina, membrana com ergosterol (a animal usa colesterol); levedura é unicelular, bolor é feito de hifas e o conjunto de hifas é o micélio ([OpenStax Microbiology, Fungi](https://openstax.org/books/microbiology/pages/5-3-fungi)); concordam materiais universitários brasileiros ([USP e-Disciplinas](https://edisciplinas.usp.br/pluginfile.php/6242027/mod_resource/content/1/Caract.%20ger.%20fungos%20Fisioterapia2021.pdf), [UFS](https://cesad.ufs.br/ORBI/public/uploadCatalago/10303304042012Microbiologia_Geral_Aula_9.pdf), ambos só por resumo de busca).
- Antifúngicos: poliênicos (anfotericina B, nistatina) ligam-se ao ergosterol e formam poros; azóis reduzem a produção de ergosterol; equinocandinas atuam na parede ([Pharmacology 2e](https://pressbooks.pub/uwecpharmacology2e/chapter/3-15-antifungals/), trecho, fonte secundária).
- *Cryptococcus* é inalado, vive em solo com fezes de pombo (*C. neoformans*) ou em árvores (*C. gattii*), atinge sobretudo imunodeprimidos, mas *C. gattii* também afeta pessoas saudáveis, e a doença não passa de pessoa a pessoa (MSD Manual e Ministério da Saúde, links acima). Aspergilose vem da inalação de esporos de um mofo comum (CDC, links acima).
- **Lacuna de conteúdo (gancho opcional OA3 e OA8):** a maioria dos fungos é inofensiva ou útil, e a penicilina vem de um fungo, *Penicillium*, descoberto por Fleming em 1928; a cepa original está na coleção de fungos da Fiocruz ([Folha de Pernambuco](https://www.folhape.com.br/noticias/fiocruz-colecao-de-fungos-da-instituicao-completa-100-anos-de/253773/), jornal, fonte secundária).
- Cápsula da levedura como proteção contra as 3 doses: metáfora de jogo; cápsula do *Cryptococcus* como proteção **NV** em fonte aberta. "Hifa invade o tecido": simplificação (o CDC fala de doença "invasiva" sem detalhar hifas).

## Referências

- [OpenStax Biology 2e — Structure of Prokaryotes](https://openstax.org/books/biology-2e/pages/22-2-structure-of-prokaryotes-bacteria-and-archaea): estrutura de bactérias e diferenças gerais entre envelopes Gram+ e Gram−.
- [PrePara ENEM — Bactérias Gram-positivas e negativas](https://www.preparaenem.com/biologia/bacterias-gram-positivas-e-negativas.htm) e [Manual do Enem — Bactérias](https://querobolsa.com.br/enem/biologia/bacteria): referências de preparação para o ENEM sobre cores e diferenças gerais entre os grupos, incluindo parede e peptidoglicano.
- [Ministério da Saúde — Técnica de coloração de Gram](https://bvsms.saude.gov.br/bvs/publicacoes/0107tecnica_gram.pdf): referência factual do procedimento; não é usada para atribuir nível escolar.
- [OpenStax Microbiology, 14.3 — Mechanisms of Antibacterial Drugs](https://openstax.org/books/microbiology/pages/14-3-mechanisms-of-antibacterial-drugs): PBP, transpeptidase, ligações cruzadas, LPS e polimixinas; usado só no aprofundamento opcional.
- [BNCC do Ensino Médio — MEC](https://portal.mec.gov.br/docman/abril-2018-pdf/85121-bncc-ensino-medio/file): competências amplas de Ciências da Natureza; não enumera peptidoglicano, LPS ou PBP como conteúdos obrigatórios.
- [NCBI Bookshelf — Introduction to Virology](https://www.ncbi.nlm.nih.gov/books/NBK8098/): vírus dependem da célula hospedeira para multiplicação.
- [CDC — About Antimicrobial Resistance](https://www.cdc.gov/antimicrobial-resistance/about/index.html) e [CDC NARMS — Glossary](https://www.cdc.gov/narms/glossary/index.html): resistência antimicrobiana é distinta do atributo de combate do jogo e é avaliada em relação a medicamentos/microrganismos.
- [MedlinePlus — Viral Infections](https://medlineplus.gov/viralinfections.html): vírus usam células para se multiplicar; efeitos variam.
- [OpenStax Microbiology — The Viral Life Cycle](https://openstax.org/books/microbiology/pages/6-2-the-viral-life-cycle): referências didáticas sobre ciclos lítico e lisogênico.
- [NCBI Bookshelf — Immunobiology: Self-tolerance and its loss](https://www.ncbi.nlm.nih.gov/books/NBK27174/): tolerância imunológica ao próprio e autoimunidade. A frase “não atacar” acima é uma regra do jogo, não a alegação biológica de que a tolerância nunca falha.

## Fontes da revisão de 25/11/2026

Fontes brasileiras primeiro. Todas já estão citadas acima, no ponto em que sustentam cada afirmação; esta é a lista única.

**Brasileiras**
- [Ministério da Saúde, Guia de Vigilância em Saúde, 6ª ed. 2023 (tétano acidental)](https://www.sjp.pr.gov.br/wp-content/uploads/2024/07/TETANO-ACIDENTAL-GUIA-DE-VIGILANCIA-EM-SAUDE.pdf): *C. tetani*, penicilina G, vacina.
- [MSD Manual pt-BR, doenças meningocócicas](https://www.msdmanuals.com/pt-br/profissional/doen%C3%A7as-infecciosas/cocos-e-cocobacilos-gram-negativos/doen%C3%A7as-meningoc%C3%B3cicas) e [criptococose](https://www.msdmanuals.com/pt/casa/infec%C3%A7%C3%B5es/infec%C3%A7%C3%B5es-f%C3%BAngicas/criptococose); [Ministério da Saúde, criptococose](https://www.gov.br/saude/pt-br/assuntos/saude-de-a-a-z/c/criptococose).
- [Agência Brasil, 23/11/2026](https://agenciabrasil.ebc.com.br/saude/noticia/2026-11/uso-racional-de-antibioticos-pode-diminuir-bacterias-resistentes); [Anvisa 2020](https://www.gov.br/anvisa/pt-br/assuntos/noticias-anvisa/2020/resistencia-microbiana-saiba-o-que-e-e-como-evitar); [Fiocruz/IOC](https://www.ioc.fiocruz.br/noticias/cartilha-alerta-para-os-riscos-da-resistencia-aos-antibioticos); [SBI, 30/06/2026](https://infectologia.org.br/noticias/antibiotico-nao-trata-gripe-riscos-da-automedicacao-e-resistencia-bacteriana/).
- [SBI/Fiocruz Rene Rachou, imunidade](https://exposicaocovid19.sbi.org.br/imunidade/); [Fiocruz/EPSJV, cap. 2](https://www.epsjv.fiocruz.br/sites/default/files/cap2.pdf); [Brasil Escola, vírus](https://brasilescola.uol.com.br/biologia/virus-2.htm) (trecho).
- [USP e-Disciplinas, fungos](https://edisciplinas.usp.br/pluginfile.php/6242027/mod_resource/content/1/Caract.%20ger.%20fungos%20Fisioterapia2021.pdf) e [UFS, Microbiologia Geral](https://cesad.ufs.br/ORBI/public/uploadCatalago/10303304042012Microbiologia_Geral_Aula_9.pdf) (trecho); [Folha de Pernambuco, Fleming e a coleção da Fiocruz](https://www.folhape.com.br/noticias/fiocruz-colecao-de-fungos-da-instituicao-completa-100-anos-de/253773/) (jornal).
- [Prepara ENEM, Gram](https://www.preparaenem.com/biologia/bacterias-gram-positivas-e-negativas.htm) (fraseado escolar).

**Internacionais**
- OpenStax Microbiology: [2.4 coloração](https://openstax.org/books/microbiology/pages/2-4-staining-microscopic-specimens), [6.2 ciclo viral](https://openstax.org/books/microbiology/pages/6-2-the-viral-life-cycle), [9.1 crescimento](https://openstax.org/books/microbiology/pages/9-1-how-microbes-grow), [14.3 antibacterianos](https://openstax.org/books/microbiology/pages/14-3-mechanisms-of-antibacterial-drugs), [15.3 virulência](https://openstax.org/books/microbiology/pages/15-3-virulence-factors-of-bacterial-and-viral-pathogens), [5.3 fungos](https://openstax.org/books/microbiology/pages/5-3-fungi).
- CDC: [resistência](https://www.cdc.gov/antimicrobial-resistance/about/index.html), [meningococo](https://www.cdc.gov/meningococcal/about/index.html) e [guia clínico](https://www.cdc.gov/meningococcal/hcp/clinical-guidance), [faringite por *S. pyogenes*](https://www.cdc.gov/groupastrep/diseases-hcp/strep-throat.html), [*Pseudomonas*](https://www.cdc.gov/pseudomonas-aeruginosa/about/index.html), [*E. coli*](https://www.cdc.gov/ecoli/about/index.html), [tétano](https://www.cdc.gov/tetanus/hcp/clinical-guidance/index.html), [*Listeria*](https://www.cdc.gov/listeria/about/index.html), [aspergilose](https://www.cdc.gov/aspergillosis/about/) e [prevenção](https://www.cdc.gov/aspergillosis/prevention), [fatores de risco fúngicos](https://www.cdc.gov/fungal/risk-factors/index.html), [EID 2001](https://www.cdc.gov/eid/article/7/2/pdfs/70-0178.pdf) (PDF deu 404) e [arquivo 2009, *Moraxella*](https://webarchive.library.unt.edu/eot2008/20090111022708/http:/www.cdc.gov/std/Gonorrhea/lab/Mcat.htm) (trecho).
- [Bull. WHO 2025, AWaRe](https://pmc.ncbi.nlm.nih.gov/articles/PMC12706710/); [BMJ 2017](https://www.bmj.com/content/358/bmj.j3418); [One Health Trust](https://onehealthtrust.org/news-media/blog/should-you-finish-the-course-of-antibiotics/) (trecho).
- PMC: [7029268](https://pmc.ncbi.nlm.nih.gov/articles/PMC7029268) (*Moraxella*), [163240](https://pmc.ncbi.nlm.nih.gov/articles/PMC163240), [6886895](https://pmc.ncbi.nlm.nih.gov/articles/PMC6886895) (URL a conferir), [6440778](https://pmc.ncbi.nlm.nih.gov/articles/PMC6440778), [8406936](https://www.ncbi.nlm.nih.gov/pmc/articles/PMC8406936/), [6519339](https://pmc.ncbi.nlm.nih.gov/articles/PMC6519339), [2863360](https://pmc.ncbi.nlm.nih.gov/articles/PMC2863360/), [8706198](https://pmc.ncbi.nlm.nih.gov/articles/PMC8706198/), [7516383](https://pmc.ncbi.nlm.nih.gov/articles/PMC7516383/), [11920889](https://pmc.ncbi.nlm.nih.gov/articles/PMC11920889/); [PubMed 30349525](https://pubmed.ncbi.nlm.nih.gov/30349525/); [MSD Vet, polimixinas](https://www.msdvetmanual.com/pharmacology/antibacterial-agents/polymyxins); [Pharmacology 2e, antifúngicos](https://pressbooks.pub/uwecpharmacology2e/chapter/3-15-antifungals/).

## Não verificado

Lacunas da pesquisa de 25/11. Nada abaixo deve entrar em texto fixo do jogo como fato sem fonte.

- **Sem fonte lida (NV):** núcleo × nucleoide e hemácia madura sem núcleo (OA1); ausência de flagelo em *S. aureus*, *S. pyogenes* e *Moraxella* (só fontes de nível médio ou inferência; o meningococo usava pili tipo IV); flagelo da *E. coli*; Gram de *E. coli*, *P. aeruginosa* e *S. pyogenes* (conhecimento padrão); habitat e microbiota de *S. pyogenes* e *P. aeruginosa*; penicilina em *E. coli* e *P. aeruginosa*; porinas; proteção do biofilme contra o sistema imune; liberação de endotoxina pelo antibiótico; cápsula do *Cryptococcus*; "eclipse" em virologia; prazo real da resposta primária; tamanhos de vírus e células; dano colateral da Lise; bacteremia por *M. catarrhalis* e por *C. tetani*; ponto de corte da colistina para *M. catarrhalis*.
- **Só por resumo de busca (conferir antes de citar):** os 13,5% (a URL PMC6886895 foi atribuída pela ordem dos resultados) e os 85–90% e 65–70% do CDC EID 2001 (PDF deu 404); polimixina e *Neisseria* (PMC6440778 e MSD Vet); as páginas USP, UFS e Pharmacology 2e; vários PMC de imunologia e influenza; o arquivo do CDC sobre *Moraxella*; a frase da Anvisa sobre interromper tratamentos, **não confirmada**.
- **Fontes não abertas:** PDF do Ministério da Saúde sobre Gram, texto oficial da BNCC (MEC), PAN-BR 2026-2030, PDF da Fiocruz sobre resistência, livro AWaRe, notícia da Anvisa de 2024, páginas do CFF. Não há fonte brasileira de nível médio (livro do PNLD, BNCC) para fungos, nem material do Butantan ou da Fiocruz sobre ciclos virais e vacina; a base brasileira é forte em resistência, anticorpos e criptococose e quase ausente em morfologia e flagelo.
- **Próximo passo recomendado:** abrir o PDF do Ministério da Saúde sobre Gram e a OpenStax Biology 2e (caps. 4 e 22) para fechar OA1 e a membrana externa.
