# Nanobô 3.0: desenho (29/11/2026)

> **Aprovado pelo dono em 29/11/2026.** O plano de implementação está em `docs/superpowers/plans/2026-11-29-nanobo3.md`. A avaliação do jogo atual e a pesquisa estão nos apêndices A e B.

## Contexto

Depois de jogar a Fase 1 da branch `feat/evolucao-relatorio`, o dono pediu duas coisas:

- **remover** o Desafio do Dia, o tempo de leitura do scanner e os protocolos opcionais;
- **transformar o Nanobô** num jogo mais elaborado e divertido, inspirado em dungeon crawlers e equilibrado com o ritmo arcade.

O mapa atual é um corredor de 3 telas com a mesma planta em todas as fases, e o fundo pintado não tem papel no jogo. Os inimigos têm pouca variedade de comportamento, só existe uma voz na história, e os menus são texto em caixas.

**Decisões do dono (29/11):**

| Tema | Decisão |
|---|---|
| Prazo | **tudo antes da entrega de 02/12, sem cortes** |
| Conteúdo | o **Léo** (4 órgãos) e **outros pacientes**: malária, Chagas e tuberculose (caso final) |
| Casos | **cada paciente é um caso**: uma partida arcade com Top 10 próprio, e a tuberculose é liberada por último |
| Munição | antibióticos comuns **infinitos**; Reserva, consumíveis e itens **finitos** |
| Narrativa | o **Nanobô e uma médica por rádio**, com retrato |
| Partida | **arcade de uma vez só**, sem save de partida |
| Ritmo | **equilibrar com jogos arcade; o jogo não deve ser longo demais** |
| Execução | **contrato antes, e todas as frentes em paralelo** |
| Entrega | **tudo ou nada**: o 3.0 inteiro, ou a `master` 1.0.0 |

**Depois da aprovação:**
1. Este desenho vai para `docs/superpowers/specs/2026-11-29-nanobo3-design.md` (commit).
2. As notas das pesquisas vão para `.hermes/pesquisa-nanobo3-2026-11-29/`.
3. O plano de implementação é escrito tarefa por tarefa (skill writing-plans), começando pelo contrato.
4. A execução é feita por agentes em worktrees (skill subagent-driven-development), com revisão por tarefa.
5. Nada de push ou merge na `master` sem pedido do dono.

## 1. Intenção

Um jogo arcade de ação e investigação dentro do corpo, com cara de dungeon crawler. Em cada sala o jogador lê o invasor e escolhe o tratamento certo sob pressão. Cada órgão tem uma ideia nova, um puzzle rápido e um chefe que é a prova daquele órgão.

A biologia continua sendo a regra do jogo, como diz o princípio do *Immune Attack*: **tudo no corpo se comporta como na natureza (simplificado e rotulado), e só o robô é ficção**.

### Objetivos

- Partidas curtas e rejogáveis:
  - órgão de 5 a 6 min, caso do Léo de cerca de 25 min, outros casos de 6 a 8 min;
  - placar, nota e Top 10 por caso.
- Exploração com variedade de salas (combate, puzzle, item, posto e chefe), num mapa de tiles que tem papel no jogo.
- 7 chefes com base em patologia real, cada um com aviso antes de todo ataque e testando o que o órgão ensinou.
- Mais conteúdo biológico: protozoários (malária, Chagas), uma micobactéria (tuberculose), a microbiota aliada e espécies com traço próprio.
- Mais diálogo (Nanobô e médica), sem pop-up que pause no meio do combate.
- Menus refeitos para 1280×720, com uma fonte própria que tem maiúsculas acentuadas.

### Não objetivos

- Save de partida.
- Geração procedural de mapas.
- Árvore de upgrades.
- Mundo aberto.
- Multiplayer.
- Quiz.
- Mudar o motor (C11 + Allegro 5) ou a resolução.

### Antiobjetivos (fracasso mesmo funcionando)

- Partida que se arrasta: sala de mais de 60 s em média, ou órgão de mais de 7 min.
- Aluno travado sem saída: chefe impossível, puzzle sem solução, falta de munição que impede terminar.
- Conteúdo biológico errado ou enganoso (ver §8.6).
- Texto demais no meio da ação.
- Build instável na entrega. **A `master` 1.0.0 continua entregável até o build novo passar na regressão.**

## 2. Restrições

- **Prazo:** entrega em **02/12/2026**. Hoje é 29/11, e o ponto de decisão sobre qual build vai é a **noite de 01/12**.
- **Código:**
  - C11, MSVC /W4 com 0 avisos e Allegro 5.2.11;
  - texto em UTF-8, arquivos em CRLF;
  - toda string nova registrada em `textos-do-jogo.md`.
- **Memória:** ≤ 100 MB de RAM (hoje o pico é 90,62 MB). Os mapas pintados saem (cerca de 15 MB cada) e entram os tiles (cerca de 1 MB por atlas).
- **Instalador:** o `.vdproj` precisa listar todo arquivo novo (bloco File mais entrada Hierarchy).
- **Base:** a branch `feat/evolucao-relatorio` (2bbea5e) depois das remoções. A `master` não muda até o merge, que é decisão do dono.
- **Equipe:** o dono joga e revisa, e os agentes implementam. Não há teste com alunos antes da entrega.

## 3. Abordagens consideradas

| Abordagem | Troca | Escolha |
|---|---|---|
| **Salas escritas em texto** (grade de caracteres), tile de 16 px escolhido pelos vizinhos ao carregar | os agentes escrevem salas direto, e o dono edita no Bloco de Notas; o visual depende de bons tiles e adereços | **escolhida (decisão minha, avisada ao dono)** |
| Editor Tiled com exportação CSV | mais visual para quem edita à mão, mas os agentes não desenham no Tiled | descartada |
| Mapa por algoritmo (estilo Isaac) | variedade infinita, mas exige centenas de salas e quebra puzzles que dependem da ordem | descartada |
| Manter os mapas pintados, com mais telas | cada mapa pinta uns 15 MB e estoura a memória | descartada |
| **Contrato antes, tudo em paralelo** | todas as frentes começam juntas, e há risco de integração | **escolhida pelo dono** |
| Motor primeiro, conteúdo depois | menos retrabalho, mas perde quase 1 dos 3 dias | descartada pelo dono |

## 4. Forma da partida (arcade)

1. **O menu leva a CASOS**, um quadro do hospital com um cartão por paciente:
   - **Caso 1, Léo:** 4 órgãos, cerca de 25 min.
   - **Caso 2, malária:** 1 dungeon, cerca de 7 min.
   - **Caso 3, Chagas:** 1 dungeon, cerca de 7 min.
   - **Caso 4, tuberculose:** 1 dungeon, cerca de 8 min, o caso final.
   - Os casos 1 a 3 ficam abertos desde o início. **O 4 abre quando os três primeiros forem vencidos uma vez.** O progresso fica salvo em `nanobo_progresso.txt`, e a tecla de QA (Debug) libera tudo.
2. **Uma partida é um caso, do começo ao fim, sem save.** Cada caso tem Top 10 próprio, em `nanobo_ranking_<caso>.txt` no formato atual. O `nanobo_ranking.txt` antigo fica no disco e não é importado.
3. **Continuar (fliperama):** quando a integridade ou os vitais zeram, aparece "CONTINUAR? 9…0".
   - O jogador pode continuar até 3 vezes por partida.
   - Continuar recomeça o órgão atual da primeira sala, com a **pontuação cortada pela metade** e os vitais com piso de 60.
   - Recusar, ou o contador chegar a zero, leva ao Game Over do caso: a equipe retira o Nanobô e ninguém morre.
4. **Pontuação arcade:**
   - continua valendo o que existe: +10 por ameaça, −5 por resistência e bônus pelos vitais;
   - **bônus de sala:** conter abaixo do tempo-alvo e sem dano;
   - **combo:** decisões certas seguidas (arma certa no primeiro tiro) multiplicam os pontos, até ×4, e o erro zera;
   - **bônus de chefe:** por tempo e vitais.
5. **Nota por órgão** (S/A/B/C, como carimbo nos Resultados), calculada sobre pontos, tempo, vitais e erros. Os limites são calibrados em teste.
6. **Duração-alvo:**
   - sala ≤ 60 s;
   - órgão de 5 salas mais o chefe ≈ 5 a 6 min;
   - o tempo-alvo de cada sala fica no arquivo dela.

## 5. Dungeon: estrutura, salas e mapa

### 5.1 Estrutura de cada órgão

- **O Léo tem 5 salas mais o chefe por órgão; os outros casos, 6 salas mais o chefe.**
- O fluxo é quase linear, com **um desvio opcional** (uma sala de recompensa com bônus de pontos ou carga), para não haver vai-e-volta.
- Os quatro tempos da Nintendo, como no esquema abaixo.
- **O item vem cedo (sala 2)**, porque em vários órgãos ele é a única cura (Perfuração, Ziehl-Neelsen, Cura radical). Nenhuma sala que trava pode exigir o que o jogador ainda não tem.

| Sala | Tipo | Papel |
|---|---|---|
| 1 | entrada | **introduz** a ideia do órgão e a **pegadinha** em área segura: a arma comum falha diante do invasor novo. A sala **nunca trava**. É a técnica do "corvo": mostrar o perigo antes |
| 2 | item e posto | o **item do órgão** num pedestal, mais reparo e recarga da Reserva e do Pulso |
| 3 | combate | **desenvolve**, já com o item |
| 4 | puzzle | o puzzle do órgão (≤ 45 s), que usa o item; a porta de avanço só abre quando ele é resolvido |
| 5 | combate | a **virada**: combina regras |
| (6) | combate | só nos casos 2–4 |
| desvio | recompensa | opcional |
| chefe | arena | **conclui** |

**Ameaças escondidas e a trava (decisão minha):**
- Conta para a trava a ameaça escondida **com relógio**, aquela que vai sair sozinha: o vírus na célula ou o ninho de amastigotas.
- A **dormente sem relógio não conta** (o hipnozoíto). O preço de deixá-la é a consequência própria dela: a recaída no chefe.
- Na malária, as salas do fígado vêm **depois** do pedestal da Cura radical.

### 5.2 Salas e telas

- **Cada sala ocupa exatamente uma tela:** 640×320 unidades do mundo, 40×20 tiles de 16 px, desenhada em 2×.
- As salas ficam numa grade (até 4×3 por órgão) e se ligam por portas nas bordas.
- **Transição:** o Nanobô passa pela porta, a tela desliza em 0,35 s com a simulação parada e as ameaças da sala nova nascem.
- **Só a sala atual é simulada.** As outras guardam o estado. Isso torna obsoleta a regra da divisão mais lenta em sala não visitada (`UNVISITED_DIVISION_FACTOR`), que sai.
- **Trava (regra atual):**
  - a sala de combate trava ao entrar com ameaça e abre quando contida;
  - a sala de puzzle trava a saída de avanço até ser resolvida;
  - as salas de item, posto e recompensa nunca travam.
- **Minimapa:** fica no HUD e mostra a sala atual, as visitadas, as não contidas, o chefe e o item. Na pausa ele aparece ampliado.
- **O destino deixa de ser um ponto amarelo.** A saída do órgão é uma passagem desenhada (vaso ou válvula) que se abre na sala do chefe depois da vitória.

### 5.3 Formato da sala (contrato)

Um arquivo de texto UTF-8 por sala, em `assets/salas/<caso>/<orgao>_<n>.txt`: cabeçalho `chave: valor` e depois a grade de 20 linhas por 40 colunas.

```
sala: leo_sangue_2
grade: 1 0
tipo: combate            # entrada | combate | puzzle | item | posto | recompensa | chefe
alvo: 45                 # tempo-alvo em s (bônus)
encontros: 1=A 2=B       # âncora (dígito na grade) = modelo de encontro do caso
corrente: > 40           # direção e velocidade das células de corrente desta sala
---
########################################
#......................................#
...
```

**Legenda mínima** (o motor pode acrescentar):

| Caractere | Significado |
|---|---|
| `#` | parede (o tile pelos vizinhos, com 16 variações de borda) |
| `.` | chão (com variações de decoração sorteadas) |
| `D` | porta na borda (trava e destrava) |
| `V` | válvula (porta de mão única no ritmo do coração) |
| `~` | corrente (direção no cabeçalho) |
| `C` | obstáculo cortável pelo Bisturi (coágulo, fibrina ou hifa seca) |
| `m` | muco ou esteira |
| `c` | célula fixa do paciente |
| `a` | aliado (microbiota, macrófago) |
| `v` | vaso (alvo da hifa) |
| `P` | pedestal de item |
| `H` | posto (reparo e recarga) |
| `S` | estação de laboratório (coloração) |
| `B` | âncora do chefe |
| `@` | partida do Nanobô (só na sala 1) |
| `0`–`9` | âncoras de encontro |

- A colisão vem da grade, e a parede é sólida para o Nanobô, os agentes e os tiros (regra atual).
- O código de geometria fixa de `dungeon.c` é substituído.
- O conteúdo de cada caso (lista de salas, encontros, armas, item, chefe e música) fica numa tabela em C, `src/entities/entities.c`, no padrão das `phases[]`.

### 5.4 Tiles e arte do mapa

- **Um atlas por órgão** (cerca de 256×256): 16 variações de parede, 4 ou mais de chão, porta, válvula, corrente, muco e obstáculo cortável.
- **Adereços grandes pintados** como sprites por cima (válvula cardíaca, alvéolo, vilosidade, granuloma), para quebrar a grade.
- **Desenho:** `al_hold_bitmap_drawing` com sub-bitmaps, sem filtro linear, e só a sala visível (mais a vizinha durante a transição).
- **Arte gerada por scripts Lua no Aseprite**, no padrão de `../Nanobo-testes/gerar_*.lua`.
- Os mapas `mapa_fase*.png` saem do carregamento e ficam no disco.

## 6. Combate, armas e itens

### 6.1 Armas por caso

**Regra:** as armas são infinitas, salvo onde está indicado, e cada uma é "regra do jogo, inspirada em…". O **item do órgão** fica com o jogador até o fim do caso.

**Caso Léo:**

| Órgão | Armas | Item do órgão |
|---|---|---|
| Sangue → coração | Ruptura, Dissolução, Reserva (2 cargas por órgão) | **Bisturi**, uma ferramenta do robô. Corta coágulo e fibrina, tira a armadura do chefe, e serve de novo no pulmão para cortar as amarras da hifa. Inspirado na cirurgia, que é tratamento real da endocardite e do aspergiloma |
| Vias aéreas | Neutralização (anticorpos) | **Ataque T** |
| Pulmão | Ruptura (sem efeito em fungo: é a lição) | **Perfuração** (antifúngico) |
| Intestino | Ruptura (mata o *C. difficile*, mas também a microbiota que acertar) | **Espectro estreito**, inspirado nos antibióticos de espectro estreito (o tiro atravessa os aliados) |

**Outros casos:**

| Caso | Armas | Item do órgão |
|---|---|---|
| Malária | **Esquizonticida**, inspirada na cloroquina (age no parasita dentro da hemácia) | **Cura radical**, inspirada na primaquina (age no hipnozoíto escondido no fígado) |
| Chagas | **Tripanocida**, inspirada no benznidazol (melhor na fase aguda) | **Ataque T** (destrói a célula do músculo com ninho) |
| Tuberculose | Ruptura e Dissolução (sem efeito no bacilo de Koch: a pegadinha) | **Coloração de Ziehl-Neelsen**, um módulo do scanner que revela o BAAR e libera o **Tratamento combinado**, inspirado no esquema RIPE |

**A tabela de efeito arma × espécie** (dose, sem efeito ou especial) passa a ser dados em C. O erro continua travando o disparo por 2 s.

### 6.2 Itens finitos (cerca de 6 tipos)

- **Reserva:** 2 cargas por órgão; recarrega no posto.
- **Pulso magnético:** uma bomba arcade e ferramenta do robô. Destrói todos os tiros inimigos e empurra os agentes da tela. Tem 1 carga por órgão, recarrega no posto e cai na sala de recompensa.
- **Reparo:** +30 de integridade. Cai com chance numa sala de combate contida, com "piedade" crescente.
- **Soro:** +10 de vitais. Raro: sala de recompensa e posto.
- **Item do órgão:** 1 por órgão, no pedestal da sala 2.
- **Nenhum chefe pode ficar impossível:** toda arena tem o item do órgão garantido, e a arma básica é infinita.

## 7. Puzzles (1 sala por órgão, mais elementos nas salas de combate)

**Princípio:** a pegadinha é uma **concepção errada comum**, e a revelação é a biologia certa. Cada puzzle se resolve em até 45 s e é ensinado pela própria sala.

| Órgão | Sala de puzzle | Elementos nas salas de combate |
|---|---|---|
| **Léo, sangue → coração** | **Estação de coloração de Gram**: cristal violeta, iodo, álcool e safranina, na ordem. Álcool demais faz a Gram+ parecer Gram−, e o resultado revela o Gram da sala | **válvulas** no ritmo do coração (aceleram com vitais baixos); **dilema da endotoxina** (levar a Gram− para a corrente antes de eliminar); **quorum sensing** (N cocos juntos por T s viram biofilme, e a defesa X separa) |
| **Léo, vias aéreas** | **Células infectadas escondidas**: grade de células, Ataques T contados, dedução pelo scanner | **escada mucociliar** (esteira) |
| **Léo, pulmão** | **Corrida da hifa**: a hifa cresce rumo ao vaso, e o Bisturi e a Perfuração decidem a ordem | o esporo pequeno escapa da esteira de muco |
| **Léo, intestino** | **Ponte de plasmídeo**: uma doadora resistente passa resistência por pilus; corte a ligação ou elimine a doadora primeiro | **proteger a microbiota aliada** |
| **Malária** | **Ciclo sincronizado**: as hemácias estouram juntas a cada ciclo, com o termômetro da febre como aviso, e é preciso tratar entre ciclos | hipnozoítos escondidos no fígado (scanner mais Cura radical) |
| **Chagas** | **Interceptar**: os tripomastigotas correm para as células do músculo e precisam ser parados antes de invadir | válvulas no ritmo cardíaco (reuso) |
| **Tuberculose** | **Estação de Ziehl-Neelsen** (reuso da estação, com outros reagentes: carbolfucsina com calor, álcool-ácido e azul de metileno) | **macrófago cavalo de Troia** (qual macrófago aliado carrega bacilo) |

## 8. Casos, espécies e chefes

### 8.1 Arquétipos de comportamento (reuso do que existe)

O conteúdo novo reaproveita comportamentos que já existem:

| Arquétipo | Base existente | Exemplos novos |
|---|---|---|
| perseguidor | bacilo | **tripomastigota** (persegue em arrancadas e **não se divide**) |
| colonizador que atira | coco | — |
| deriva | vírus livre | merozoíto |
| **escondido no hospedeiro e estoura** | o vírus lisogênico | hemácia com esquizonte, célula do fígado com hipnozoíto, célula do músculo com ninho de amastigotas, macrófago com bacilo |
| brotamento | levedura | — |
| crescimento e parede | bolor e hifa | — |
| esporo dormente | esporo do fungo | esporo do *C. difficile* (germina quando a microbiota cai) |
| **aliado** (novo) | — | microbiota, macrófago. Não é alvo, e o tiro nele custa como o tiro em célula |

### 8.2 Caso 1: Léo Martins Ferreira, 16 anos (cadeia de causa e efeito)

1. **Sangue → coração (bactérias).**
   - O que existe hoje, mais as válvulas.
   - **Chefe: vegetação da endocardite** (*S. aureus* numa válvula):
     - a arena abre e fecha no ritmo do coração, e a corrente vai num sentido só;
     - uma armadura de plaquetas e fibrina (Bisturi) protege um núcleo em biofilme (3 doses, com a regra de 2 doses e resistência);
     - o chefe solta cocos;
     - "êmbolos" fogem pela corrente para a saída, e o êmbolo não interceptado custa vitais.
2. **Escolha da rota (a cena ROUTE atual vira o mapa do corpo):** vias aéreas ou pulmão primeiro, com os custos de espera atuais.
3. **Vias aéreas (vírus).**
   - O vírus da fase passa a ser o **VSR (vírus sincicial respiratório)**, com os textos ajustados.
   - **Chefe: sincício.**
     - É a célula gigante que funde as vizinhas saudáveis.
     - Os núcleos são os pontos fracos: scanear e aplicar o Ataque T.
     - A rajada de vírus tem aviso.
     - É preciso proteger as vizinhas neutralizando os vírus livres.
4. **Pulmão (fungos).**
   - O que existe hoje, com a Perfuração como item.
   - **Chefe: colônia invasiva de *Aspergillus*.**
     - As hifas correm até o vaso.
     - O Bisturi corta as amarras, e a Perfuração fere o núcleo.
     - Leques de esporos.
5. **Intestino (consequência dos antibióticos).**
   - A microbiota aliada inicial diminui conforme o uso de antibiótico no caso: cargas de Reserva e tiros errados. É o mesmo tipo de elo que vitais → esporos.
   - O *C. difficile* germina dos esporos nos lugares sem aliado (competição por espaço).
   - **Chefe: pseudomembrana do *C. difficile*.**
     - Manchas de toxina tornam o chão lento.
     - Os esporos acordam quando um aliado morre.
     - O Espectro estreito acerta só o patógeno.
6. **Alta do Léo**, entrada do nome e Top 10 do caso.

### 8.3 Caso 2: malária (paciente de 15 anos de uma comunidade ribeirinha do Amazonas, *P. vivax*)

- **Salas do fígado:** hepatócitos com hipnozoítos escondidos (scanner mais Cura radical).
- **Salas do sangue:** hemácias infectadas que estouram em ciclo sincronizado, com o termômetro da febre e vitais caindo a cada estouro.
- **Chefe: esquizonte.**
  - Ondas de merozoítos.
  - É preciso proteger as hemácias.
  - **Hipnozoíto deixado para trás no fígado volta como recaída** na 2ª fase do chefe. É a consequência de não usar a Cura radical.
- **Prevenção na abertura e no fim:** mosquiteiro, repelente e o mosquito *Anopheles*.

### 8.4 Caso 3: Chagas (paciente de 17 anos do interior do Pará, suco de açaí contaminado)

- **Sangue:** tripomastigotas rápidos que não se dividem.
- **Músculo do coração:** células com ninhos de amastigotas que estouram.
- **Chefe: ninho de amastigotas** no ritmo do coração.
  - **Relógio de fase aguda para crônica:** se a luta demora, o Tripanocida passa a valer metade, porque o benznidazol é mais eficaz na fase aguda.
- **Prevenção:** a transmissão pelo açaí é evitável com o branqueamento do fruto; o barbeiro transmite pelas **fezes**.

### 8.5 Caso 4: tuberculose (caso final; paciente de 18 anos de São Paulo, contato em casa)

- Na sala 1, o Gram falha ("inconclusivo") e a Ruptura e a Dissolução não fazem efeito, sem trava.
- Na sala 2, o jogador encontra a **coloração de Ziehl-Neelsen** (BAAR), que libera o Tratamento combinado.
- A estação de Ziehl-Neelsen da sala 4 aplica a coloração a uma sala inteira.
- **Regra do tratamento longo:** cada bacilo pede uma série de doses espaçadas. Parar no meio gera **TB resistente** (só a Reserva elimina). É a lição "o tratamento dura no mínimo 6 meses; não pare quando melhorar".
- **Chefe final: granuloma.**
  1. Muralha de macrófagos: descobrir quais carregam bacilo, sem atirar nos saudáveis.
  2. O centro caseoso abre, e os bacilos escapam (risco de disseminação).
  3. O núcleo.

### 8.6 Precisão (regras para todo texto novo)

- **Antibiótico não age em vírus, protozoário nem verme.** Cada caso tem a sua classe de remédio, como regra do jogo inspirada em remédio real.
- **"Lisogênico" é termo de fago.** O hipnozoíto fala em dormência. O VSR **não** fica latente (correção de 30/11): o tempo do vírus dentro da célula representa a multiplicação antes da ruptura; a latência só aparece como comparação (vírus da catapora).
- **A tuberculose é BAAR (álcool-ácido-resistente) e cora mal pelo Gram.** Não chamar de Gram−. O tratamento dura no mínimo 6 meses.
- **Chagas:** o barbeiro transmite pelas fezes, o tripomastigota do sangue não se divide, e o tratamento é melhor na fase aguda.
- **Malária:** no Brasil é sobretudo *P. vivax*. O hipnozoíto causa recaída, e a malária não passa por contato.
- **O *C. difficile* é comensal que cresce demais** depois do antibiótico.
- **Granuloma, febre e inflamação são defesa do corpo,** não inimigo.
- **O VSR é grave em bebês e idosos.** No Léo ele pesa porque a defesa está fraca.
- **Toda afirmação nova tem fonte em `conteudo-biologico.md`.** O que estiver só em trecho de busca é conferido antes de virar texto.

## 9. Narrativa e diálogo

### 9.1 Personagens (nomes provisórios, o dono pode trocar)

- **A médica:** **Dra. Helena Prado**, infectologista da equipe, com retrato de 64×64 desenhado em 2×. Ela fala por rádio com o Nanobô.
- **O Nanobô** continua com a voz do diário.
- **Os pacientes:** os casos 2–4 ganham ficha e retrato.

### 9.2 Canais de texto

| Canal | Quando aparece | Pausa o jogo? |
|---|---|---|
| **Conversa** | abertura do caso, entrada de cada órgão, item, início e fim do chefe, e nas transições de sala | só durante a transição ou fora do combate; ENTER avança e ESC pula |
| **Fala de uma linha** | primeiro erro de arma, vitais baixos, nuvem de endotoxina, sala fechou… | não; 2,5 s no alto da faixa do mundo, com prioridade e no máximo 2 vezes cada |

- A conversa tem retrato à esquerda, nome e texto com máquina de escrever.
- As **Anotações atuais (CC-01 a CC-09)** deixam de pausar no meio do combate. O evento dispara uma fala na hora, e a página inteira vira conversa na próxima transição de sala.
- **Cenas no hospital** entre os órgãos: 2 a 3 falas nos Resultados, com a arte do hospital.

### 9.3 Fichário (substitui o DIÁRIO)

- **Aba Agentes:** cada espécie começa como silhueta e abre por camadas:
  1. nome e forma (camada 1 do scan);
  2. grupo e estrutura (camada 2);
  3. comportamento (depois de 3 eliminações);
  4. nota clínica e prevenção (depois do chefe ou do caso).
- **Aba Armas:** a regra do jogo e o remédio que inspirou cada arma.
- **Aba Conversas:** reler.
- É salvo em `nanobo_diario.txt` (formato v2, lendo o v1).

## 10. Interface e menus (1280×720)

- **Fonte própria em bitmap:**
  - `al_grab_font_from_bitmap`, pelo addon de imagem que já é usado, sem TTF;
  - ASCII mais Latin-1, com maiúsculas acentuadas e descendentes, no traço pixel em 2×;
  - medida por `ui_text_width` (regra atual).
  - Isso acaba com a armadilha das maiúsculas acentuadas: botões como OPÇÕES e FICHÁRIO passam a ser possíveis.
  - O registro de larguras de `textos-do-jogo.md` é recontado.
- **Título:**
  - logo NANOBÔ e Nanobô animado (spritesheet) sobre hemácias em deriva;
  - **coluna de botões:** JOGAR (vai para CASOS), FICHÁRIO, COMO JOGAR, RECORDES (Top 10 por caso, com abas), OPÇÕES e SAIR;
  - setas e mouse, como hoje.
- **CASOS:** cartões de paciente com retrato, nome, idade, cidade, órgãos, melhor pontuação e cadeado; o cartão escolhido abre a ficha e a conversa de abertura.
- **OPÇÕES:** volume da música e dos efeitos, tela cheia, tremor de tela (ligado ou reduzido) e velocidade do texto, salvos em `nanobo_opcoes.txt`.
- **COMO JOGAR:** páginas ilustradas com os próprios sprites (controles, scanner, armas, salas e itens, chefes), em vez de blocos de texto.
- **HUD:**
  - continuam as duas linhas embaixo;
  - entram o minimapa, os ícones de Reserva, Pulso e item, e o combo;
  - na sala do chefe, a barra do chefe com o nome no alto.
- **Pausa:** minimapa ampliado, CONTINUAR, COMO JOGAR, FICHÁRIO e **VOLTAR AO MENU** (a #195 enfim).
- **Resultados do órgão:** a nota em carimbo, o detalhamento dos pontos, "O que anotei" e a cena do hospital.
- **CONTINUAR? 9…0** e Game Over do caso.
- **Vitória do caso:** a alta do paciente, a entrada do nome e o Top 10.
- **Saem:** DESAFIO DO DIA, PROTOCOLOS, DIARIO (que vira FICHÁRIO) e a linha de recorde do menu, que passa para RECORDES.

## 11. Game feel e áudio

### 11.1 Game feel

Ampliar `src/render/feel.c` por **nível de importância**:

| Nível | Eventos e efeitos |
|---|---|
| **Pequeno** | porta que fecha ou abre (tremor leve e som), pegar item (pulo da escala com sobressalto) |
| **Médio** | dose certa, combo subindo |
| **Grande** | entrada do chefe (cartão de nome e ronco); golpe forte no chefe; morte do chefe (parada de 0,15 s, flash, explosão de partículas); carimbo da nota |

- O tremor respeita a opção de tremor de tela.

### 11.2 Áudio

- **Música:**
  - 1 trilha por caso, mais a do chefe e a do menu;
  - geradas por um script de síntese chiptune (Python, módulo `wave`), em loops de 30 a 60 s;
  - o dono pode trocar depois.
- **Efeitos novos:** porta, transição, item, aviso de ataque do chefe, morte do chefe, combo, carimbo e o "bip" da fala.

## 12. Remoções (primeiro passo)

| O que sai | Onde vive | Efeito colateral |
|---|---|---|
| **Desafio do Dia** | `daily_*` e a ressemeadura em `gameplay.c/.h`, o botão em `ui_kit.c`, as linhas no briefing e na Vitória, os testes do harness (incluindo o do ano bissexto) e a documentação | o menu provisório cai para 4 botões até o redesenho |
| **Tempo de leitura do scanner** (pulso de 0,5 s) | `SCAN_PULSE_TIME`, `scan_pulse_*` e o cancelamento (dano e nuvem) em `gameplay.c`; a barra em `hud.c`; o bot leitor adaptado | a leitura volta a ser instantânea |
| **Protocolos opcionais** | o enum `Protocol`, as bases e o `protocol_final_score`; o painel; a linha da Vitória; `PROTOCOLS=1` no harness | os **selos da fase** ficam |
| **Divisão mais lenta em sala não visitada** | `UNVISITED_DIVISION_FACTOR` | consequência do §5.2: só a sala atual roda |

## 13. O que fica

- O laço explorar, escanear (2 camadas, instantâneo), identificar e decidir.
- As duas barras.
- As regras de 2 doses, 6 s e resistência.
- A trava de 2 s na arma errada.
- Os comportamentos atuais dos inimigos.
- O orçamento de divisões.
- Os selos.
- A honestidade "regra do jogo, inspirada em…".
- O harness como portão de regras.
- A estrutura de módulos (`src/core`, `entities`, `gameplay`, `render`, `ui`).

## 14. Execução (contrato antes, frentes em paralelo)

### 14.1 Contrato (29/11, à noite)

O contrato vira o arquivo de spec e cabeçalhos com stubs. Ele fixa:

- o formato da sala (§5.3) e a tabela de caso;
- a interface do chefe (início, atualização, desenho e fases);
- a dos itens;
- a da tabela arma × espécie;
- a das conversas e falas (com IDs de texto);
- a da fonte;
- **a lista de assets com nome e tamanho.**

Assim a arte e o código combinam sem esperar um pelo outro.

### 14.2 Isolamento

- **Cada frente trabalha num `git worktree` próprio**, com uma junção (`mklink /J`) para a pasta `packages` da árvore principal. Isso resolve o build em worktree.
- A integração acontece numa branch `feat/nanobo3`, várias vezes por dia, conduzida pelo coordenador.
- **Arquivos novos por área, para reduzir conflito:**
  - `src/gameplay/level.c` (salas, grade e colisão);
  - `boss.c`;
  - `items.c`;
  - `puzzle.c`;
  - `src/render/tiles.c`;
  - `src/ui/dialogue.c`.
- O `gameplay.c` recebe só os ganchos.
- Todo arquivo novo entra no `.vcxproj`, nos `.filters` e no `build_harness.sh`.

### 14.3 Frentes

| Frente | Conteúdo | Depende de |
|---|---|---|
| F0 Remoções | §12 | — |
| F1 Motor de salas | carregar sala, escolher tile pelos vizinhos, desenhar, colisão, grade, transição, tipos de sala, minimapa, saída | contrato |
| F2 Interface | fonte, menus (§10), conversas e falas, opções | contrato |
| F3 Arte | 7 atlas, adereços, 7 chefes, espécies novas, retratos, ícones, folha da fonte | lista de assets |
| F4 Texto e biologia | todas as falas e páginas do Fichário, com fonte; registro em `textos-do-jogo.md` e `conteudo-biologico.md` | §8.6 |
| F5 Combate | tabela arma × espécie, armas novas, arquétipos, itens, Pulso, combo, nota, continuar, Top 10 por caso | contrato |
| F6 Chefes | a interface comum e os 7 chefes | F1, F5 (com sprite provisório) |
| F7 Dungeons | as 45 salas e as mecânicas de puzzle (§7) | F1 |
| F8 Áudio | música e efeitos | lista de assets |
| F9 Integração e QA | merges, build, harness, instalador, memória, regressão, documentação | todas |

### 14.4 Ordem do conteúdo

O **Léo completo e jogável primeiro**, depois malária, Chagas e tuberculose. Em qualquer momento, o que existe já é jogável.

### 14.5 Calendário

| Quando | O quê |
|---|---|
| **29/11, noite** | aprovação, spec, plano, F0; começam F1, F2, F3, F4 e F8 |
| **30/11** | F1 pronto; F5, F6 e F7 do Léo; **o dono joga o caso do Léo à noite** |
| **01/12** | os casos 2–4 e o polimento; **à noite, segundo teste**, instalador, memória, regressão e **decisão de qual build vai** |
| **02/12, manhã** | regressão final, documentação e entrega |

**Critério de entrega (decisão do dono): tudo ou nada.**
- Vai o 3.0 **inteiro**, com os 4 casos completos, se passar no build com 0 avisos, no harness, na regressão, na memória ≤ 100 MB e no instalador.
- Se não passar, vai a `master` 1.0.0.
- Não há versão parcial nem caso escondido.
- Por isso todo o tempo de 30/11 e 01/12 vai para o conteúdo, e o empacotamento fica para a noite de 01/12.

### 14.6 Verificação

- **A cada integração:**
  - build Debug e Release com 0 avisos;
  - `build_harness.sh` com casos novos (sala, colisão por tile, tabela de efeito, itens, combo e nota, continuar, fases do chefe, puzzles);
  - `conferir_textos.py` com 0 erros.
- **No fim:**
  - `qa_jogo.ps1` com capturas de todas as telas e de uma sala de cada órgão;
  - pico de memória ≤ 100 MB (`medir_memoria.ps1`);
  - instalador regerado e instalado;
  - regressão (`qa-regressao-final.md`).
- **Balanceamento:**
  - os bots antigos da Fase 1 medem um mapa que deixa de existir; são adaptados só para salas de combate isoladas;
  - os tempos-alvo e as notas são calibrados nos dois testes do dono.

## 15. Deixado ao construtor

- Números de velocidade, vida, tempo de aviso, cadência e limites de nota (com os alvos de duração do §4).
- O desenho exato de cada sala.
- O desenho dos glifos.
- A composição da música.
- Os detalhes de cada ataque de chefe dentro do que o §8 descreve.
- Os nomes provisórios.
- As cores de interface dentro da paleta atual.

## 16. Riscos

- **Escopo contra 3 dias:**
  - é o maior risco: chegar a 02/12 com um build incompleto ou instável;
  - **proteção:** a `master` 1.0.0 continua pronta, e a decisão é na noite de 01/12, tudo ou nada;
  - o dono aceitou que, se o 3.0 não fechar inteiro, o trabalho dos 3 dias não entra na entrega.
- **Precisão do conteúdo novo** sem tempo de revisão: regras do §8.6, fonte obrigatória e revisão do dono nos testes.
- **Conflitos de merge** em `gameplay.c` e `main.c`: arquivos novos por área, só ganchos no núcleo e integração frequente.
- **Balanceamento sem teste com alunos:** tempos-alvo, continuar e "nenhum chefe impossível".
- **Instalador e memória:** muitos arquivos novos. A lista do `.vdproj` é gerada por script, e a memória é medida a cada integração.

---

## Apêndice A. Avaliação do jogo atual (29/11)

- **Narrativa:**
  - forças: o Léo, o Nanobô que aprende, o diário e "ninguém morre";
  - fraquezas: uma voz só, um canal só (pop-up que pausa) e uma história que avança pouco.
- **Mapa:**
  - corredor de 3 telas, com a mesma planta nas 3 fases e o destino sempre no canto inferior direito;
  - o fundo pintado não tem papel no jogo, e as paredes são retângulos por cima dele (captura `T5/porta_fechada.png`);
  - cada mapa pintado custa uns 15 MB.
- **Inimigos:**
  - força: o comportamento ensina biologia;
  - fraquezas: 6 espécies e só 2 comportamentos na Fase 1; nenhuma elite nem chefe; o jogador (200 px/s) é mais rápido que tudo (70 px/s).
- **Objetivos:** toda fase pede "elimine X e chegue ao destino".
- **Interface:**
  - texto em caixas na fonte 8×8 em 2×;
  - o menu tem o meio vazio, e o "como jogar" é um bloco de texto;
  - a tela de rota (silhueta do Léo) é a mais promissora;
  - faltam opções, enciclopédia e mapa.
- **Coerência:**
  - o destino é um ponto amarelo;
  - "o Nanobô aprende", mas não melhora mecanicamente;
  - a pontuação mede eliminação, não tratamento.
- **Pontos que o dono não citou:** tipografia, progressão, áudio, opções e acessibilidade, ensinar pelo nível, conteúdo em arquivo de dados, falta de teste com pessoas, verbo de esquiva.

## Apêndice B. Pesquisa (29/11; as fontes completas estavam nos relatórios das três pesquisas)

- **Estrutura de dungeon:**
  - Aonuma: jogo, depois tema, depois item ([Kotaku](https://kotaku.com/how-a-zelda-dungeon-is-made-1686291960));
  - o modelo "aranha" e a chave como conhecimento ([Game Developer](https://gamedeveloper.com/design/depicting-the-level-design-of-a-legend-of-zelda-dungeon), [Tunic](https://gamedeveloper.com/design/tunic-interview));
  - grafo de cadeados ([Boris the Brave](https://www.boristhebrave.com/2021/02/27/lock-and-key-dungeons));
  - Isaac com 7–8 salas nos primeiros andares ([Boris the Brave](https://boristhebrave.com/2020/09/12/dungeon-generation-in-binding-of-isaac));
  - Gungeon com salas à mão ligadas por fluxos ([Boris the Brave](https://www.boristhebrave.com/2019/07/28/dungeon-generation-in-enter-the-gungeon));
  - transição de tela do Anodyne ([Melos](https://buttondown.com/melodicambient/archive/2012-anodyne-screen-transitions-legend)).
- **Tiles:**
  - Tiled e terrenos ([doc](https://doc.mapeditor.org/en/stable/manual/terrain/));
  - `al_hold_bitmap_drawing` para atlas ([Allegro](https://liballeg.org/a5docs/trunk/graphics.html));
  - o "blob" de 47 e a variação de tiles ([Boris the Brave](https://www.boristhebrave.com/2021/11/14/classification-of-tilesets/)).
- **Munição:**
  - o Gungeon tem arma inicial infinita e drop de piedade ([wiki](https://enterthegungeon.wiki.gg/wiki/Pickup));
  - escassez é difícil de acertar ([Game Developer](https://www.gamedeveloper.com/design/building-i-enter-the-gungeon-i-s-dungeon-climbing-spin-off-i-exit-the-gungeon-i-));
  - munição vira economia ([C-Dogs](https://cxong.github.io/2015/05/ammo-is-a-resource)).
- **Puzzles:**
  - pegadinha e revelação ([notas GMTK](https://notes.hamatti.org/gaming/puzzle-game-design));
  - os quatro tempos ([MCV](https://www.mcvuk.com/development/video-nintendos-level-design-secrets-in-four-steps));
  - tutorial invisível ([Game Developer](https://gamedeveloper.com/design/methods-of-creating-invisible-tutorials));
  - clareza no Into the Breach ([Game Developer](https://gamedeveloper.com/design/-i-into-the-breach-i-dev-on-ui-design-sacrifice-cool-ideas-for-the-sake-of-clarity-every-time-)).
- **Chefes:**
  - o chefe como prova ([Mike Stout](https://www.gamedeveloper.com/design/boss-battle-design-and-structure));
  - "Boss Up" ([GDC Vault](https://www.gdcvault.com/play/1024921/Boss-Up-Boss-Battle-Design));
  - legibilidade ([Game Developer](https://www.gamedeveloper.com/game-platforms/designing-for-difficulty-readability-in-arpgs));
  - aviso antes do ataque ([Game Developer](https://gamedeveloper.com/design/enemy-attacks-and-telegraphing)).
- **Scan e enciclopédia:**
  - Metroid Prime ([Source Gaming](https://www.sourcegaming.info/2017/06/28/holism-metroid-prime-and-the-scan-visor/));
  - Hades ([Game Developer](https://gamedeveloper.com/design/how-supergiant-weaves-narrative-rewards-into-i-hades-i-cycle-of-perpetual-death));
  - falas curtas ([Game Developer](https://www.gamedeveloper.com/design/adding-life-to-worlds-with-dialogue-barks)).
- **Jogos educativos:**
  - Immune Attack ([Wikipedia](https://en.wikipedia.org/wiki/Immune_Attack));
  - integração intrínseca ([KQED](https://www.kqed.org/mindshift/20765/whats-the-secret-sauce-to-a-great-educational-game));
  - e-Bug ([JMIR](https://games.jmir.org/2017/1/e5));
  - avaliação embutida ([Shute](https://myweb.fsu.edu/vshute/pdf/sa.pdf)).
- **Biologia:**
  - **Coração e coagulação:** endocardite ([MSD](https://www.msdmanuals.com/pt/profissional/doen%C3%A7as-cardiovasculares/endocardite/endocardite-infecciosa)); válvulas ([OpenStax A&P 19.1](https://openstax.org/books/anatomy-and-physiology-2e/pages/19-1-heart-anatomy)); hemostasia ([OpenStax A&P 18.5](https://openstax.org/books/anatomy-and-physiology-2e/pages/18-5-hemostasis)).
  - **Fungos e vírus:** aspergilose ([MSD](https://www.msdmanuals.com/pt/profissional/doen%C3%A7as-infecciosas/fungos/aspergilose)); VSR ([OpenStax 22.3](https://openstax.org/books/microbiology/pages/22-3-viral-infections-of-the-respiratory-tract)).
  - **Tuberculose:** [OpenStax 22.2](https://openstax.org/books/microbiology/pages/22-2-bacterial-infections-of-the-respiratory-tract), [Min. Saúde](https://www.gov.br/saude/pt-br/assuntos/saude-de-a-a-z/t/tuberculose); Ziehl-Neelsen ([OpenStax 2.4](https://openstax.org/books/microbiology/pages/2-4-staining-microscopic-specimens)).
  - **Malária:** [CDC DPDx](https://www.cdc.gov/dpdx/malaria/index.html), [OpenStax 25.4](https://openstax.org/books/microbiology/pages/25-4-parasitic-infections-of-the-circulatory-and-lymphatic-systems), [OMS](https://www.who.int/news-room/fact-sheets/detail/malaria).
  - **Chagas:** [CDC DPDx](https://www.cdc.gov/dpdx/trypanosomiasisamerican/index.html), [Min. Saúde](https://www.gov.br/saude/pt-br/assuntos/saude-de-a-a-z/d/doenca-de-chagas).
  - ***C. difficile*:** [CDC](https://www.cdc.gov/c-diff/about/index.html), [OpenStax 24.3](https://openstax.org/books/microbiology/pages/24-3-bacterial-infections-of-the-gastrointestinal-tract).
  - **Mecanismos:** quorum sensing e biofilme ([OpenStax 9.1](https://openstax.org/books/microbiology/pages/9-1-how-microbes-grow)); conjugação ([OpenStax 11.6](https://openstax.org/books/microbiology/pages/11-6-how-asexual-prokaryotes-achieve-genetic-diversity)); MRSA ([OpenStax 14.5](https://openstax.org/books/microbiology/pages/14-5-drug-resistance)); microbiota e barreiras ([OpenStax 17.1](https://openstax.org/books/microbiology/pages/17-1-physical-defenses)).
  - **ENEM e BNCC:** o ENEM cobra mais esquistossomose, malária e Chagas *(trecho, [DOAJ](https://doaj.org/article/10348a237c8b47d2b374eecb913d6721))*; BNCC EM13CNT207, 301, 310 e 202 (espelho [profez](https://profez.com.br/bncc/ciencias-da-natureza-e-suas-tecnologias/1-ano-em/em13cnt207); conferir no PDF do MEC).
