# Nanobô — vírus da Fase 2: estados, eclosão e multiplicação

> **Criado em:** 11/11/2026, fechando as pendências da #83. A issue pai é a #55; a implementação fica em #84 (estado lisogênico), #85 (transição), #86 (multiplicação), #87 (scanner) e #88 (combate e consequências). As decisões foram tomadas pelo dono na rodada de 11/11/2026 e estão registradas aqui com as consequências de cada escolha.
> Este arquivo é **regra**, não descrição do build: a Fase 2 mínima de 04/11 tem três vírus sem ciclo, que já andam sozinhos a `AGENT_SPEED` como qualquer agente ativo (`update_match`) e não eclodem (`decisoes.md`, "Dívida de implementação"). Onde o código divergir daqui, vale este documento.
> Cada item abaixo é decisão do dono em 11/11/2026, exceto o que estiver marcado `[PENDÊNCIA]` — mecanismo derivado pela dupla para tornar a decisão implementável, com dono e momento nomeados.

## Nanobô 2.0 — mudanças de 13/11/2026 (vigentes)

Decisões do dono em 13/11, que valem acima do texto de 11/11 abaixo:

- **Ambiente:** a Fase 2 acontece nas **vias aéreas** (epitélio dos brônquios), com um vírus respiratório e mapa próprio. Antes era "tecido" genérico com o mapa da Fase 1.
- **Eclipse:** fica (decidido em 12/11). `ECLIPSE_TIME` continua em aberto para a #85.
- **Eclosão:**
  - os até 3 vírus novos nascem **líticos e livres**, andando, e não lisogênicos como dizia a §"Multiplicação";
  - se um vírus livre tocar uma **célula livre** do paciente, ele a infecta e vira lisogênico dentro dela, com o tempo cheio;
  - sem célula livre, ele continua livre.
- **Nota de analogia (25/11/2026):** lisogênico e lítico são ciclos descritos em **bacteriófagos** ([OpenStax 6.2](https://openstax.org/books/microbiology/pages/6-2-the-viral-life-cycle)); no jogo são uma **analogia**, dita na Anotação da 1ª célula infectada do Diário (pendente de redação). Em vírus humanos o análogo real é a latência (herpes, varicela-zóster); não há fonte que a atribua ao vírus da gripe, e o jogo não afirma isso. Fatos corrigidos em [`conteudo-biologico.md`](conteudo-biologico.md) §"Verificação com fontes".
- **Armas:**
  - **Neutralização** (anticorpos) só atinge o vírus **livre**, e não alcança o lisogênico dentro da célula;
  - **Ataque T** destrói a **célula infectada já lida** pelo scan, custando poucos vitais (`VITALS_LYSE`, ponto de partida −5) e impedindo a eclosão; numa célula saudável ela não dispara;
  - o antibiótico (Ruptura, Dissolução, Reserva) não age em vírus.
- **Sem aliados:** o linfócito T não é um personagem; o Ataque T faz o papel dele, e o card (hoje Anotação do Diário) cita isso.
- **Nome do Ataque T (decisão de 25/11/2026, no código desde 26/11):** a arma que era a "Lise" passou a se chamar **"Ataque T"**, que evoca o linfócito T, porque "lise" é também o rompimento da célula no ciclo lítico e o nome confundia as duas coisas. Nomes do código (`LASER_LYSE`, `VITALS_LYSE`, `cells_lysed`) e do arquivo do ícone ficam.
- **Teto de 12 vírus vivos.** Resolve a [PENDÊNCIA] de "Capacidade do mundo": `MAX_AGENTS` sobe para 24.
- **Conflito com D2.1:** deixou de existir, porque a identificação não é mais condição de vitória. A célula hospedeira rompida só sai da conta do bônus de identificação.
- **Custo da ruptura:** a célula hospedeira rompida continua custando vitais (`VITALS_HOST_RUPTURE`, ponto de partida −10), agora na barra de vitais de 0 a 100, e não em corações.
- **Scanner:** as duas camadas e os textos da §"Scanner" abaixo continuam valendo, com a ficha nova do HUD; a célula infectada aparece como "célula infectada".

**Revisão de 14/11 (IA dos invasores, `gdd.md` §"Dificuldade"):**
- **Vírus livre:** não tem motor. Deriva na correnteza do muco, que sobe pela escada mucociliar, e infecta a célula livre que toca.
- **Eclosão:**
  - passa a ser uma **rajada radial de 6 vírus** a 110 px/s, no lugar dos até 3 vírus que andavam;
  - cada vírus da rajada tira 6 de integridade do Nanobô que encosta e depois vira vírus livre à deriva;
  - a defesa destrói os vírus da rajada que tocam o escudo.
- **Custos, nas duas barras:**
  - a célula hospedeira rompida é uma célula do paciente destruída e tira 20 dos vitais (substitui `VITALS_HOST_RUPTURE` −10);
  - o Ataque T continua custando 5 dos vitais.
- **Tamanho:** o vírus tem 16×16 (raio 7) e a célula 64×64 (raio 28), (ilustrativos, **fora de escala**, decisão de 25/11: só a ordem vírus < bactéria < célula é mantida; antes dizia "em escala biológica").

**Implementação de 14/11 (#85–#89), vigente.** O que está no build, acima do texto mais antigo deste arquivo:

- **Composição (#89):**
  - 3 vírus lisogênicos, cada um dentro da sua célula do epitélio, e 2 células livres;
  - cada célula livre nasce a 140 px de uma infectada (`NEIGHBOR_GAP`), na mesma altura, como no epitélio contínuo. Quando a infectada rompe, a rajada chega na vizinha. Desde 28/11 (D7) quem faz isso é o modelo de encontro **V1** (infectada em −70, livre em +70 da âncora da faixa); a fase fecha em V1+V1+V2, e a regra antiga "do lado do meio do mapa" saiu do `start_phase`;
  - duas faixas de muco (y de 80 a 130 e de 345 a 395) levam o Nanobô e os vírus livres para a direita, rumo à garganta. As faixas seguem as correntes de muco desenhadas no mapa `mapa_fase2.png`.
- **Estados (#84, #85):** `VIRUS_LYSOGENIC` e `VIRUS_ECLIPSE` ficam dentro da célula; `VIRUS_FREE` deriva no muco.
  - **Lisogênico:** **10 s** (`LYSOGENIC_TIME`, era 12; calibrado com os bots). Os três da fase começam escalonados em 10, 14 e 18 s (`LYSOGENIC_STAGGER` 4 s), para o jogador ter como chegar em cada um.
  - **Eclipse:** **2 s** (`ECLIPSE_TIME`). A célula pulsa vermelha com três cópias do vírus dentro: é o aviso de que vai romper.
  - **Fim do eclipse:** a célula rompe, sai de cena e custa 20 dos vitais. Saem 6 vírus numa rajada radial a 110 px/s, que voam 1 s (`BURST_FLIGHT`) e caem livres.
  - **Vírus de dentro:** não anda, não encosta no Nanobô, não leva tiro e não aparece no scan. Quem se lê é a célula. Ele vira a rajada, então sai da conta das ameaças, e cada vírus da rajada conta como ameaça desde que sai, ainda em voo.
- **Vírus livre (#85):** deriva a 25 px/s (`VIRUS_DRIFT_SPEED`), sem motor; a correnteza do muco o leva. Ao tocar uma célula saudável ele entra nela e fica lisogênico com o tempo cheio, e a célula precisa ser lida de novo. O contato fere o Nanobô (10).
- **Rajada (#86):**
  - o vírus da rajada que acerta o Nanobô tira 6 de integridade e cai livre ali mesmo;
  - a defesa o destrói, e esse vírus não nasce;
  - o teto é de 12 vírus vivos: o vírus que cai acima do teto se perde;
  - o vírus livre ocupa uma vaga do array fora da composição, reaproveitando as vagas vazias.
- **Armas (#88):** a Fase 2 tem só a Neutralização (tecla 1) e o Ataque T (tecla 2).
  - **Neutralização:** anticorpos. Prendem o vírus livre (+10). Não alcançam o vírus dentro da célula (FB-21) e **não ferem a célula do paciente**: anticorpo não ataca célula, então o tiro nela não custa vitais.
  - **Ataque T:** só dispara quando a primeira coisa no caminho do tiro é uma célula infectada com pelo menos uma camada lida. Numa célula saudável ou sem leitura ela não dispara e não gasta a recarga.
    - O acerto tira a célula sem rompê-la (−5 vitais) e elimina o vírus de dentro (+10).
    - O Ataque T também age no eclipse, a última janela.
  - **Antibiótico:** não existe na Fase 2. No código, ele não age em vírus (FB-27).
- **Scanner (#87):**
  - a célula infectada mostra o estado e o tempo nas duas camadas (RT-12, RT-13);
  - depois da leitura, um arco âmbar em volta dela mostra o tempo que falta;
  - ler a infectada até a 2ª camada identifica também o vírus da fase que está dentro;
  - o vírus livre se lê como qualquer agente (RT-09 a RT-11).
- **Bônus de identificação:** a meta passa a ser os agentes iniciais menos a célula infectada que saiu de cena sem leitura (rompida ou pelo Ataque T) e o vírus dela (`identification_goal`). Isso cumpre a regra de 13/11.
- **Conclusão:** zero vírus vivos, inclusive dentro de células e em voo, e o Nanobô no destino.
- **Calibração com os bots (#89):** a tabela está em `ensino-e-aprendizagem.md`.

## Estados

O vírus tem dois estados, e os dois são legíveis **no mundo, sem scanner** — é o que permite ao jogador decidir se vale gastar a leitura antes de se aproximar.

| estado | visual | movimento | pode ser neutralizado | transição |
|---|---|---|---|---|
| **lisogênico** | sprite do vírus piscando: alterna entre opaco e semitransparente no ritmo de `LYSOGENIC_BLINK` | parado; o empurrão da defesa continua valendo, como na Fase 2 mínima | **sim** — qualquer arma, 1 acerto (`VIRUS_RESISTANCE`) | ao fim de `LYSOGENIC_TIME` (12 s) entra no ciclo lítico |
| **lítico** | sprite opaco, sem piscar | anda sozinho a `AGENT_SPEED`, em direção aleatória, como o vírus da Fase 2 mínima | **sim** — qualquer arma, 1 acerto | não volta a lisogênico; eclode uma única vez; sai da cena quando neutralizado |

- Todo vírus da fase **nasce lisogênico**; os três da Fase 2 começam o encontro com o temporizador cheio.
- O contato fere nos dois estados. O vírus não persegue o Nanobô, nem depois de lítico: a perseguição continua sendo a do alerta por arma errada (`decisoes.md`, 04/11).
- O estado **não é uma camada do scanner**. A camada 1 repete o estado e o tempo porque é ali que o jogador lê o número, mas a pista principal é o piscar no mundo.
- Vírus criado por eclosão nasce **lisogênico**, com o temporizador cheio (ver "Ciclo lítico"): é o que faz a população crescer por geração.

## Transição lisogênico → lítico

- A condição é **só o tempo**: quando o temporizador lisogênico daquele vírus chega a zero, ele entra no ciclo lítico. Não há gatilho por proximidade, por scan nem por ataque.
- O temporizador é `LYSOGENIC_TIME`, **12 s**, constante ajustável em `src/entities/entities.h` ao lado das outras de combate. **Valor a validar no PoC** — 12 s é o ponto de partida, não um número fechado: se o jogador não conseguir ler o estado a tempo, o valor sobe; se a fase ficar parada, desce.
- O temporizador é **por vírus**, não por fase: cada agente tem o seu, e um vírus criado por eclosão começa com o valor cheio.
- Ele vive em `update_match` e **congela na pausa**, como os outros timers; `reset_match` e `start_phase` devolvem todo vírus ao estado lisogênico com o tempo cheio.
- Neutralizar o vírus antes do fim do temporizador **cancela a eclosão**: não nasce vírus novo e nenhuma célula morre. É a decisão "certa" que o estado lisogênico coloca na frente do jogador.
- A transição é **irreversível**: não existe caminho lítico → lisogênico para o mesmo vírus.

## Ciclo lítico

O ciclo tem três momentos, nesta ordem: eclipse, multiplicação e a vida lítica do vírus que eclodiu.

### Eclipse

- **Decisão do dono em 12/11/2026: o eclipse fica.** A proposta da dupla de 11/11 foi confirmada no lugar da eclosão imediata. No código, a #84 termina o lisogênico em `VIRUS_LYTIC_READY` (vírus opaco e parado) e a #85 abre o eclipse a partir desse estado. `ECLIPSE_TIME` continua em aberto.
- O fim do temporizador **não cria os vírus no mesmo quadro**. Abre um compasso curto em que o vírus para de piscar e continua no lugar; a célula hospedeira **ainda não se rompe**.
- A duração é `ECLIPSE_TIME`, constante própria: **valor em aberto** — curta o bastante para não parecer travamento, longa o bastante para o jogador ver o que aconteceu.
- Durante o eclipse o vírus já é lítico e **continua neutralizável**. Se for neutralizado antes do fim do compasso, a multiplicação é cancelada **e a célula hospedeira é salva**: nenhum vírus novo nasce, a célula fica na cena e o 1 de vida não é cobrado.
- O eclipse é a última janela para evitar a multiplicação e a ruptura da célula; a primeira é o temporizador lisogênico inteiro.

### Multiplicação

- Ao fim do eclipse nascem **até 3 vírus novos**, em volta do ponto da ruptura — ou do próprio vírus, quando não há célula viva —, sem nascer em cima do Nanobô nem fora da área jogável. Raio, ângulo e ordem de criação são da implementação (#86).
- Os novos nascem **lisogênicos**, com `LYSOGENIC_TIME` cheio, e `generation` igual à geração do pai mais 1.
- O vírus que eclodiu **continua lítico**, permanece na cena e **não eclode de novo**: uma marca de "já eclodiu" (nome livre para a implementação) fecha o ciclo dele.
- **No mesmo instante da multiplicação**, a célula hospedeira **se rompe, sai da cena e cobra 1 de vida** do Nanobô (ver "Consequências"). Ruptura, nascimento dos novos e perda de vida são um evento só: neutralizar o vírus durante o eclipse impede os três.
- Sem célula hospedeira viva na fase, a eclosão **só multiplica**: não há célula a romper e não há custo de vida.

### `generation`

- Campo inteiro no agente, zerado em `start_phase`: os três vírus da Fase 2 são **geração 0**.
- Cada eclosão cria vírus de **geração pai + 1**. O campo serve ao balanceamento e a um eventual teto global; a regra atual não depende dele para parar nada (ver "Multiplicação limitada").

## Multiplicação limitada

**Regra, em uma frase:** cada eclosão gera **até 3 vírus**; cada vírus eclode **uma única vez na partida**; a população cresce **por geração**, não por eclosões repetidas do mesmo vírus.

O que a regra impede e o que ela não impede:

- impede o **mesmo** vírus de eclodir duas vezes — não existe laço no próprio agente;
- **não** impede a cadeia entre gerações: os filhos eclodem uma vez cada, e os netos também.

Exemplo numérico, com 3 vírus na cena e 3 novos por eclosão, sem nenhum neutralizado:

| momento | vírus vivos | conta |
|---|---:|---|
| início | 3 | geração 0 |
| geração 0 eclode | 12 | 3 + 3 × 3 |
| geração 1 eclode | 39 | 12 + 9 × 3 |
| geração 2 eclode | 120 | 39 + 27 × 3 |

**Teto global: descartado em 11/11/2026.** A recomendação da rodada era o teto de **6** vírus vivos com só a geração 0 eclodindo; o dono decidiu que **cada vírus eclode uma vez e não há teto**. A consequência fica registrada, não escondida: sem neutralização, a população cresce 3 → 12 → 39 → 120 e a fase pode ficar **invencível**, porque a conclusão exige zerar os vírus vivos antes de chegar ao destino. **[PENDÊNCIA] de balanceamento:** se o playtest do M5 confirmar o problema, o teto global volta como alavanca, com 6 como valor de referência — dono: dupla, no playtest do M5.

**Capacidade do mundo: [PENDÊNCIA] de implementação.** A regra acima não cabe no array de agentes: `MAX_AGENTS` é **9** (`src/entities/entities.h:10`) e a Fase 2 já ocupa **6** slots (3 vírus + 3 células), então a primeira eclosão levaria a cena a **15** agentes (12 vírus + 3 células). Duas saídas possíveis, ambas fora desta tarefa: (a) subir `MAX_AGENTS` para pelo menos 15 e revisar o custo de memória; ou (b) impor um teto populacional que corte a multiplicação quando não houver slot livre — o que, na prática, reintroduz o teto global descartado acima. Dono: dupla, antes de #86. Nada foi alterado em `src/` aqui.

A multiplicação é, portanto, **pressão de tempo e de prioridade**: ela não acrescenta um estado de derrota novo — a partida continua terminando só com a vida em zero —, mas cria uma **segunda fonte de dano**, a espera, e encarece cada geração com mais tiros e mais vida (pela célula hospedeira).

## Scanner

O vírus mantém **duas camadas**, como os outros agentes, e a leitura continua sendo uma camada por ativação (`scanner.md` §4). O que muda é o conteúdo: o estado entra na **camada 1**, para o jogador decidir com o que lê primeiro.

| camada | quando | texto desenhado | caracteres |
|---|---|---|---:|
| 1 | vírus lisogênico | `vírus · Vírus da fase · lisogênico · %d s` | 41 (com 2 dígitos) |
| 1 | vírus lítico | `vírus · Vírus da fase · lítico` | 30 |
| 2, linha 1 | vírus lisogênico | `lisogênico · %d s · espera na célula e eclode em até 3 novos` | 60 |
| 2, linha 1 | vírus lítico | `lítico · não eclode de novo` | 27 |
| 2, linha 2 (revisão) | qualquer estado | `cada vírus eclode uma vez; a célula hospedeira morre` | 52 |

- O `%d s` é o **tempo restante** do lisogênico e aparece **nas duas camadas**: na 1 para quem ainda não leu, na primeira linha da 2 para quem já concluiu a leitura. O painel desenha **uma camada por vez** (`src/main.c:909-925`), então o contador sumiria justo quando o jogador termina de ler se existisse só na 1. No lítico não existe número.
- A categoria do painel continua `vírus`, sem amostra de coloração e sem anel: não há Gram.
- A camada 2 desenha **duas linhas curtas**, não uma frase: a decisão de 11/11/2026 pedia "o ciclo em uma frase", e o painel só comporta duas linhas de até 73 caracteres. O ciclo foi partido entre elas — a primeira traz estado, tempo e mecanismo; a segunda fecha a consequência. A camada 2 **não recomenda arma**: qualquer arma neutraliza o vírus.
- Os textos substituem `RT-09` (camada 1), `RT-10` e `RT-11` (camada 2) de `textos-do-jogo.md` (Fase 2 mínima de 04/11). A atualização de lá entra no commit que desenhar as strings (#87); este documento é a fonte da regra.
- A maior linha tem **60 caracteres**: 60 × 8 = 480 px, dentro dos 588 px úteis do painel (73 caracteres). Até descontando os 12 px do swatch que o painel desenha hoje, a linha cabe nos 576 px restantes. Nenhuma das cinco passa do limite da fonte — medido por contagem de caracteres, que é a unidade da fonte embutida.

## Consequências

### Pontuação

- **+10 por vírus neutralizado**, inclusive os que nasceram de uma eclosão; cada vírus conta uma vez, como qualquer ameaça (#66).
- A célula hospedeira **não pontua**: ela não é alvo do jogador e não pode ser neutralizada por ataque.
- O bônus de identificação da fase continua o da Fase 2 mínima (6/6 paga +15) e é medido em agentes identificados, não em vírus neutralizados.

### Célula hospedeira

- **No fim do eclipse**, o mesmo instante da multiplicação, a eclosão **rompe a célula hospedeira**: ela sai da cena e o Nanobô perde **1 de vida**, respeitando a invulnerabilidade de 1 s (#11). Neutralizar o vírus durante o eclipse evita a multiplicação **e** essa perda.
- A célula **não é ameaça para a conclusão da fase**: a Fase 2 conclui zerando os vírus vivos e chegando ao destino, e a célula não entra nessa conta. Perder a célula não bloqueia a vitória.
- **Qual célula morre: [PENDÊNCIA] regra derivada, não decidida.** O vínculo vírus↔célula é da composição da fase (#89). Os três vírus da Fase 2 nascem ligados às três células; um vírus criado por eclosão não tem célula própria e rompe a **célula viva mais próxima** no instante da ruptura. Se a célula ligada a um vírus de geração 0 já saiu da cena — rompida antes por um filho —, vale a célula viva mais próxima; sem nenhuma célula viva, não há morte nem custo de vida. O vínculo **não é desenhado antes da eclosão** — a pista de qual célula corre risco é a proximidade. A rodada de 11/11/2026 decidiu o custo, não o vínculo: a dupla confirma ou troca esta regra antes de #86.
- Se a célula rompida ainda não foi escaneada, o 6/6 da fase fica impossível e o +15 se perde — a mesma consequência da ameaça neutralizada sem identificação (#67).

### Segunda condição de derrota

- Esta é a divergência registrada em 11/11/2026: até aqui o MVP só perdia vida por **ação** (contato, tiro na célula própria). Com a célula hospedeira, o jogador perde vida por **espera** — por deixar o ciclo correr.
- A derrota continua sendo uma só, a vida em zero; o que muda é a existência de uma **segunda fonte de dano**, que não depende de o jogador errar um alvo. É nesse sentido — segunda fonte que leva à mesma derrota — que "segunda condição de derrota" é usada aqui, e é isso que **substitui, na Fase 2**, a frase de 25/10 em `decisoes.md` ("não existe ... segunda condição de derrota no MVP"). A Fase 1 continua sem segunda fonte.
- A nota da substituição está em `decisoes.md`, seção "Consequência de não atacar" (nota de 11/11/2026).

### Conflito aberto com D2.1

Com D2.1 (identificação obrigatória: 6/6 na Fase 2, M5), uma célula rompida antes de ser escaneada deixa a fase **inconcluível**: o 6/6 vira impossível e a conclusão passa a exigir a identificação. O caso precisa de uma saída antes de #84–#88 entrarem, e ela é decisão do dono: (a) a célula hospedeira não conta no 6/6; (b) a eclosão só acontece depois de a célula ser identificada; ou (c) a célula rompida conta como identificada. **[PENDÊNCIA]**, dono: dupla, antes da implementação.

### O que o jogador aprende

- o estado do vírus muda a prioridade: neutralizar o lisogênico agora evita até três vírus depois;
- a multiplicação não se repete no mesmo agente, mas é cumulativa entre gerações — esperar tem custo crescente;
- a célula hospedeira é o recurso que o vírus consome, e o jogador paga por isso com vida.

### O que o jogo não afirma

- que os vírus do cenário causem doença, ou que todo vírus infecte qualquer célula;
- que "lisogênico" e "lítico" na tela reproduzam o ciclo real em detalhe: o jogo não simula integração do genoma, replicação do DNA viral nem resposta imune — o estado lisogênico é representado por um vírus parado e piscando, com temporizador;
- que neutralizar um vírus corresponda a um tratamento, a um antiviral ou a uma conduta clínica; a arma é regra do jogo;
- que a célula hospedeira morta signifique dano ao organismo fora da ficção da missão.

## O que fica para depois do PoC

Números e ritmos, todos com dono: a dupla, no playtest do M5. Nenhum deles muda as regras acima.

| item | valor de partida | o que o número decide |
|---|---|---|
| `LYSOGENIC_TIME` | 12 s | quanto tempo o jogador tem para ler e agir antes da eclosão |
| `LYSOGENIC_BLINK` | 0,25 s de meio período (#84, 12/11/2026) | ritmo do piscar; precisa ler como "parado, mas ativo" |
| `ECLIPSE_TIME` | [PENDÊNCIA] (o eclipse fica, decisão de 12/11/2026) | o compasso entre o fim do temporizador e o nascimento dos novos |
| novos por eclosão | até 3, fixo ou sorteado | se toda eclosão dá 3 ou varia entre 1 e 3 |
| teto global de vírus vivos | sem teto hoje; referência 6 | se o crescimento por geração torna a fase invencível |
| posição e raio de nascimento | [PENDÊNCIA] | se os novos nascem legíveis e longe do Nanobô |
