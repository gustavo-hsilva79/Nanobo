# Nanobô — textos do jogo (M4)

> **Criado em:** 03/11/2026. Fontes das regras: `docs/game-design/ensino-e-aprendizagem.md` (§"Feedback por situação" e §"Regras para qualquer texto"), `docs/game-design/decisoes.md` (armas, coloração e camada 1, 03/11 noite) e as issues #105, #198 e #200.
> Todo texto novo entra aqui com ID, tela, limite de caracteres e de onde vem a regra. Nenhum texto usa PBP, transpeptidase, LPS ou ligações cruzadas.
> **Atualizado em:** 15/11/2026 — conferência por script contra `src/main.c` e `src/gameplay/gameplay.c` (#212): o registro espelha o build. Texto novo entra aqui no mesmo commit; o passo de conferência está no fim da seção 2.

## 1. Feedback da decisão (HUD da fase, `src/gameplay/gameplay.c`)

| ID | Situação | Texto | Caracteres | Origem |
|---|---|---|---|---|
| FB-01 | primeira dose do antibiótico certo (Gram+ ou Gram-) | `primeira dose: complete o tratamento` | 36 | #215 (FB2-05) |
| FB-01b | prazo da 2ª dose venceu, Gram+ | `tratamento incompleto: <x:resistente> à <wR:Ruptura>` | 43 | #215 (FB2-06); saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| FB-01c | prazo da 2ª dose venceu, Gram- | `tratamento incompleto: <x:resistente> à <wD:Dissolução>` | 46 | #215 (FB2-06); saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| FB-02 | antibiótico do tratamento numa resistente, Gram+ | `<x:resistente> à <wR:Ruptura>: use a <wS:Reserva>` | 35 | #215; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| FB-02b | antibiótico do tratamento numa resistente, Gram- | `<x:resistente> à <wD:Dissolução>: use a <wS:Reserva>` | 38 | #215; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| FB-03 | acerto que elimina, agente identificado | `ameaça <g:eliminada>: <g:+10 pontos>` | 28 | já existia (#66); "eliminada" no lugar de "neutralizada" no redesenho de 28/11 (verbo único, dono em 26/11) |
| FB-04 | acerto que elimina sem identificação | `<g:eliminada> sem identificar: o bônus de 9/9 se perdeu` | 51 | já existia (#67); "eliminada" no redesenho de 28/11 |
| FB-05 | antibiótico errado depois de ler só a forma (camada 1) | `a forma não define o grupo: veja a coloração` | 44 | #215 (FB2-02) |
| FB-06 | Dissolução em Gram+ | `a <p:Gram+> não tem membrana externa para a <wD:Dissolução>` | 50 | #215 (FB2-04) |
| FB-07 | Ruptura em Gram- | `a membrana externa barrou a <wR:Ruptura>` | 35 | #215 (FB2-03) |
| FB-08 | célula do paciente ferida por qualquer arma (-15 vitais); o aviso nomeia o paciente do caso e a ameaça do órgão (02/12) | `você <x:feriu> uma célula d%s %s: é célula do corpo, não é %s` | 61 | casos 1 a 4: `cases[].article` e `cases[].first_name`; o último `%s` vem de `organ_threat_reason()`: bactéria, vírus, fungo, protozoário ou bacilo |
| FB-11 | Reserva elimina uma resistente | `a <wS:Reserva> eliminou a resistente: <g:+10 pontos>` | 43 | #216; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| FB-12 | Reserva gasta numa bactéria comum | `<wS:Reserva> numa bactéria comum: guarde para a resistente` | 53 | #216 (uso racional); saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| FB-13 | disparo da Reserva sem carga | `<wS:Reserva> esgotada` | 16 | #216 (FB2-07); saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| FB-14 | uma bactéria se dividiu | `uma bactéria se dividiu em duas` | 31 | #217 (FB2-13) |
| FB-10 | contato com invasor (bactéria ou vírus) | `contato com invasor: <x:perdi integridade>` | 39 | #11; #218; #234 (duas barras) |
| FB-15 | célula do paciente perdida (colonizada ou rompida) | `uma célula do paciente foi <x:destruída>: <x:-20 vitais>` | 48 | #234; "do Léo" no redesenho de 28/11; texto geral em 30/11 (casos 2 a 4) |
| FB-16 | toxina do coco acerta o Nanobô | `toxina do coco: <x:-8 de integridade>` | 33 | #236 |
| FB-17 | a defesa destrói um projétil inimigo | `a defesa destruiu a toxina` | 26 | #236 |
| FB-18 | primeira dose numa bactéria dentro do biofilme | `o biofilme protege a bactéria: ela pede mais uma dose` | 53 | #237 |
| FB-19 | o Nanobô dentro da nuvem de endotoxina | `endotoxina da <r:Gram->: saia da nuvem` | 34 | #237 |
| FB-20 | Neutralização prende um vírus livre | `anticorpos prenderam o vírus: <g:+10 pontos>` | 40 | #88 |
| FB-21 | Neutralização numa célula infectada | `o vírus está dentro da célula: use o <wT:Ataque T>` | 45 | #88 (FB2-09) |
| FB-22 | Neutralização numa célula saudável (sem custo) | `anticorpos não se prendem à célula do paciente` | 46 | #88 |
| FB-23 | Ataque T numa célula infectada ainda não lida (não dispara) | `leia a célula antes do <wT:Ataque T>` | 31 | #88 |
| FB-24 | Ataque T sem célula infectada no caminho (não dispara) | `o <wT:Ataque T> só age em célula infectada` | 37 | #88 |
| FB-25 | projétil do Ataque T acerta um vírus livre | `o <wT:Ataque T> age na célula infectada, não no vírus livre` | 54 | #88 |
| FB-26 | Ataque T tira a célula infectada | `<wT:Ataque T>: a célula infectada saiu sem romper: <x:-5 vitais>` | 55 | #88 |
| FB-27 | antibiótico num vírus | `antibiótico não age em vírus` | 28 | #88 (FB2-08) |
| FB-28 | vírus livre infecta uma célula | `um vírus entrou numa célula: ela está infectada` | 47 | #85 |
| FB-29 | a célula infectada rompe no fim do eclipse | `a célula se rompeu: 6 vírus livres (ciclo lítico)` | 49 | #86 (FB2-10, com os 6 de 14/11) |
| FB-30 | a defesa destrói um vírus da rajada | `a defesa destruiu o vírus da rajada` | 35 | #86 |
| FB-31 | vírus da rajada acerta o Nanobô | `vírus da rajada: <x:-6 de integridade>` | 34 | #86 |
| FB-32 | antibiótico (Ruptura ou Dissolução) num fungo, na hifa ou no esporo pousado; trava o disparo | `a parede do fungo é de quitina: antibiótico não age` | 51 | #230 (FB2-11) |
| FB-33 | 1ª dose de Perfuração na levedura: sobram 2 de resistência | `cápsula enfraquecida: faltam 2 doses` | 36 | #230; contagem certa desde a revisão final de 25/11 (era `mais uma dose`) |
| FB-33b | 2ª dose de Perfuração na levedura: sobra 1 de resistência | `cápsula enfraquecida: falta 1 dose` | 34 | revisão final de 25/11 |
| FB-34 | a levedura brota e nasce outra (só se não houver feedback no quadro) | `a levedura brotou: nasceu outra` | 31 | #228 (FB2-14) |
| FB-35 | o Nanobô toca um segmento da hifa (a defesa não protege) | `hifa: <x:-10 de integridade>` | 24 | #229 |
| FB-36 | Perfuração na hifa, não na base: corta o segmento da ponta, sem pontos | `corte a base da colônia` | 23 | #229 (FB2-12) |
| FB-37 | esporo do bolor acerta o Nanobô (some sem pousar) | `esporo do bolor: <x:-8 de integridade>` | 34 | #229 |
| FB-38 | a defesa destrói um esporo em voo | `a defesa destruiu o esporo` | 26 | #229 |
| FB-39 | Perfuração elimina um esporo pousado: ameaça a menos, sem pontos (decisão do dono, 25/11) | `esporo destruído` | 16 | #229 |
| FB-40 | Perfuração elimina uma colônia que germinou de esporo: ameaça a menos, sem pontos (decisão do dono, 25/11) | `colônia germinada destruída: sem pontos` | 39 | revisão final de 25/11 |
| FB-41 | Eliminar a filha de uma divisão: ameaça a menos, sem pontos | `filha eliminada: sem pontos` | 27 | decisão do dono de 27/11 (contenção) |
| FB-42 | Eliminar um broto de levedura: ameaça a menos, sem pontos | `broto eliminado: sem pontos` | 27 | decisão do dono de 27/11 (contenção) |
| FB-43 | chegar ao destino só com resistentes e sem Reserva: a equipe as isola | `a equipe isolou as resistentes: <x:-15 vitais cada>` | 47 | decisão de 27/11 (contenção), D1; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| FB-44 | Reserva elimina uma resistente nascida da divisão (filha): sem pontos | `a <wS:Reserva> eliminou a resistente: sem pontos` | 43 | revisão final de 27/11 (contenção); variante da FB-11; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| FB-45 | o Nanobô entra numa sala com ameaça: as portas dela fecham (`src/gameplay/level.c`; com outra mensagem na tela, espera ela sair) | `a sala se fechou: contenha a infecção` | 37 | D8a, 28/11 |
| FB-46 | a sala travada fica sem ameaça: as portas abrem (espera a mensagem da vez, como a FB-45; `src/gameplay/level.c`) | `sala contida: a passagem abriu` | 30 | D8a, 28/11 |
| FB-47 | sala de combate contida que não é a sala da saída: o caminho segue para a próxima | `sala contida: siga para a próxima` | 33 | Task 2, 30/11 |
| FB-48 | sala de puzzle trancada até o desafio ser resolvido (aviso genérico, sem puzzle identificado) | `resolva o desafio da sala para seguir` | 37 | Task 2, 30/11 |
| FB-48b | sala de puzzle do antibiograma (sangue) | `colha 2 amostras: leia duas bactérias da sala até o fim` | 55 | 03/12: o antibiograma substitui a coloração de Gram com a ordem na tela |
| FB-48c | sala de puzzle do Ziehl-Neelsen | `na estação: [E]; 1, 2, segure o 3 e o 4 revela o BAAR` | 51 | Task 9; 02/12: instrução de uma linha ao entrar |
| FB-48d | sala das células escondidas | `use o <wT:Ataque T> nas células infectadas desta sala` | 49 | Task 9; 02/12: instrução de uma linha ao entrar |
| FB-48e | sala da ponte de plasmídeo | `corte o pilus com o <wR:Bisturi> (Tab) ou elimine a doadora` | 54 | Task 9; 02/12: instrução de uma linha ao entrar; 03/12: diz onde está o Bisturi no intestino (a tecla 4 é o Espectro estreito) e a segunda saída |
| FB-48f | sala do ciclo sincronizado | `trate as hemácias com o <wS:Esquizonticida> antes do ciclo` | 55 | Task 9; 02/12: instrução de uma linha ao entrar |
| FB-48g | sala da hifa rumo ao vaso | `destrua a colônia com a <wF:Perfuração> antes da hifa` | 51 | Task 9; 02/12: instrução de uma linha ao entrar |
| FB-48h | sala de interceptação dos tripomastigotas | `intercepte os tripomastigotas antes das células marcadas` | 54 | Task 9; 02/12: instrução de uma linha ao entrar |
| FB-48i | prefixo do toast da sala de puzzle (raia ui1, 02/12) | `desafio: %s` | 9 | o primeiro aviso da sala ganha o tipo e fica 5 s; o texto base é a FB-48b a FB-48h |
| FB-49 | posto da sala 2: o aviso lista só o que o posto repôs (integridade e Pulso coletado) | `posto: recarreguei a integridade e o Pulso` · `posto: recarreguei a integridade` · `posto: recarreguei o Pulso` · `posto: nada a recarregar` | 37 / 29 / 25 / 23 | Task 10, 30/11; 02/12: sem citar a Reserva nos órgãos que não a têm; 03/12: as variantes da Reserva saíram com ela |
| FB-50 | dica do Pulso, uma vez por partida, no HUD da fase (4 s) | `F: o pulso destrói os tiros inimigos e afasta os invasores` | 58 | raia ui1, 02/12: com carga e 3 tiros inimigos a menos de 160 px ou integridade abaixo de 40; 02/12: a tecla virou F |
| FB-51 | broto cuspido pela levedura acerta o Nanobô (02/12) | `broto da levedura: <x:-6 de integridade>` | 36 | raia ia, 02/12 (ataque assinatura da levedura) |
| FB-52 | tiro teleguiado do bacilo de Koch acerta o Nanobô (02/12) | `tiro do bacilo: <x:-6 de integridade>` | 33 | raia ia, 02/12 (ataque assinatura da micobactéria) |
| FB-53 | virion do pulso do aglomerado de vírus acerta o Nanobô (02/12) | `vírus do aglomerado: <x:-6 de integridade>` | 38 | raia ia, 02/12 (ataque assinatura do vírus livre) |
| FB-54 | a defesa ativa destrói o broto da levedura (02/12) | `a defesa destruiu o broto da levedura` | 37 | raia ia, 02/12 |
| FB-55 | a defesa ativa destrói o tiro teleguiado (02/12) | `a defesa destruiu o tiro do bacilo` | 34 | raia ia, 02/12 |
| FB-56 | a defesa ativa destrói o virion do aglomerado (02/12) | `a defesa destruiu o vírus do aglomerado` | 39 | raia ia, 02/12 |

**Hífen, não menos tipográfico.** "Gram-" usa hífen ASCII (U+002D). O "−" (U+2212) que a spec traz não existe na fonte embutida (Latin-1): na tela ele saía como `^`, visto no QA de 03/11 e corrigido no commit `5e7cc75`. Ao editar estes textos, não reintroduza U+2212.

## 1.1 Abertura da narrativa (cena `BRIEFING`, #244)

Desenhada **em toda partida**: `MENU → BRIEFING → GAME`, e também depois de `VITÓRIA` e de `GAME OVER`. Desde 26/11 a cena mostra a abertura na caixa de diálogo do diário (ficha do hospital e Anotação 0, 3 páginas cada, textos aprovados pelo dono em 26/11): `ENTER`, `ESPAÇO` ou clique avançam; `ESC` pula tudo para a fase; o fim da Anotação 0 entra na Fase 1. A cada entrada em `BRIEFING` a abertura recomeça da ficha. Os IDs AB-01 a AB-08 substituem NR-01 a NR-14 e os botões e o passo do briefing de 15/11 (BR-02, BR-03, BR-05 e BR-06 saíram). Linhas de até 67 caracteres desde x = 80; texto final depende de aprovação do dono. O paciente se chama Léo (nome do interlúdio, IL-02).

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| BR-04 | abertura, rodapé (y = 24, centrado) | `[enter] ou [clique] avança · [esc] pula` | 33 | #103 |
| AB-01 | cabeçalho da ficha, sem retrato | `Hospital · ficha do paciente` | 28 | #244 |
| AB-02a | ficha, página 1 de 3 | `Paciente: {Léo Martins Ferreira}, 16 anos.` | 40 | #244 |
| AB-02b |  | `Chegou ao hospital com febre alta.` | 34 | #244 |
| AB-03 | página 2 de 3 | `Exames: uma {infecção} que se espalha pelo sangue.` | 48 | #244 |
| AB-04a | página 3 de 3 | `Conduta: testar um {nanorrobô} médico, ainda protótipo,` | 53 | #244 |
| AB-04b |  | `dentro do corpo de Léo.` | 23 | #244 |
| AB-05 | cabeçalho da Anotação 0, com retrato | `Nanobô · Anotação 0` | 19 | #244 |
| AB-06a | Anotação 0, página 1 de 3 | `{Sistema ligado}! Minha memória está vazia.` | 41 | #244 |
| AB-06b |  | `Minha missão: aprender a reconhecer as ameaças e eliminá-las.` | 61 | #244 |
| AB-07a | página 2 de 3 | `Meu paciente é o {Léo}, de 16 anos, com febre alta.` | 49 | #244 |
| AB-07b |  | `Estou dentro do sangue dele.` | 28 | #244 |
| AB-08a | página 3 de 3 | `Vou descobrir o que está {atacando} o Léo.` | 40 | #244 |
| AB-08b |  | `Anoto aqui tudo o que aprender, até os meus erros.` | 50 | #244 |
| NR-15 | — | `sinais vitais: %s (%d) · a seguir: %s` | — | #244; saiu em 28/11: substituída pela RS-01 |
| NR-16 | — | o `%s` do NR-15 depois da Fase 2 era `fungos no pulmão` | — | #227; saiu em 28/11: substituída pela RS-01 |
| RS-01 | interlúdio: Resultados entre as fases, subtítulo (y 46) | `vitais do Léo: %s (%d) · a seguir: %s`, com `escolha a rota` depois da Fase 1 (D8c) e, depois da segunda fase jogada, a que sobrou: `vírus nas vias aéreas` ou `fungos no pulmão` (`estável` ≥ 70% do máximo de 130, `em observação` 40% a 70%, `grave` < 40%, já com o piso de 60) | até 67 | redesenho de 28/11; substitui a NR-15 e a NR-16; `escolha a rota` desde a rota pelo corpo (28/11) |
| RS-02 | Resultados da última fase, subtítulo (y 46) | `vitais do Léo: %s (%d)` (mesmos estados da RS-01, com os vitais reais, sem o piso de 60) | até 34 | redesenho de 28/11; substitui a CT-30; a alta aparece na Vitória |

Os textos do briefing de 04/11 (BR-07 a BR-19, sobre a coloração de Gram e as armas) saíram do jogo em 15/11 e ficam no histórico do git.

## 1.2 Rota pelo corpo (cena `ROUTE`, D8c, 28/11)

Depois dos Resultados da Fase 1. O corpo do Léo (`corpo.png`, 160×320 em escala 2) fica à esquerda, de x 48 a 368; a coluna das escolhas fica à direita, centrada em x 832, num painel de 880 px. A maior linha (RO-10, 53 caracteres) ocupa 848 px. Os botões são caixa alta só ASCII. O custo vem em vermelho (`<r:...>`).

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| RO-01 | título da coluna (y 56) | `Rota pelo corpo` | 15 | D8c |
| RO-02 | vitais (y 100, `UI_DIM`) | `vitais d%s %s: %s (%d)`; artigo e primeiro nome do caso (estados da RS-01, já com o piso de 60) | até 36 | D8c; 02/12: a rota usa o paciente do caso; ex.: `vitais do Léo: estável (72)` |
| RO-03 | pergunta (y 144) | `Qual órgão o Nanobô trata agora?` | 32 | D8c |
| RO-04 | a espera (y 176, `UI_DIM`) | `O outro espera, e a infecção dele avança.` | 41 | D8c |
| RO-05 | botão de cima | `VIAS AEREAS` | 11 | D8c |
| RO-06 | órgão do botão de cima (âmbar com foco ou cursor) | `vírus nas vias aéreas` | 21 | D8c; mesmo texto da RS-01 |
| RO-07 | custo do botão de cima | `deixar o pulmão por último: <r:+1 esporo no chão>` | 45 | D8c |
| RO-08 | botão de baixo | `PULMAO` | 6 | D8c |
| RO-09 | órgão do botão de baixo (âmbar com foco ou cursor) | `fungos no pulmão` | 16 | D8c; mesmo texto da RS-01 |
| RO-10 | custo do botão de baixo | `deixar as vias aéreas por último: <r:vírus 3 s mais cedo>` | 53 | D8c |
| RO-11 | rodapé (y 648) | `[setas] escolhem · [enter] ou [clique] confirma` | 41 | D8c; teclas em caixinha |
| RO-12 | embaixo do corpo (`UI_GREEN`), com o anel verde no coração | `sangue: tratado` | 15 | D8c |

## 1.3 Combate, aliados e itens (3.0, task 6)

Feedback da fase e leituras do scanner que a task 6 acrescenta. As falas curtas (barks) da task 5 têm registro próprio; o pulo do coletável e o do combo são números sobre o mundo (`feel.c`).

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| FB3-01 | tiro que acerta um aliado (custa 15 vitais, como a célula) | `você <x:feriu> um aliado: <x:-15 vitais>` | 32 | task 6; spec 8.1 (aliado não é alvo) |
| FB3-02 | tiro de antibiótico num esporo dormente do C. difficile | `o esporo dormente resiste: elimine a microbiota primeiro` | 56 | task 6; spec 8.1 |
| FB3-03 | a microbiota caiu e o esporo do C. difficile germinou | `a microbiota caiu: o esporo do C. difficile germinou` | 52 | task 6; spec 8.1 |
| SC-14 | scanner, camada 1, microbiota | `aliado: microbiota do intestino` | 31 | task 6; spec 8.1 |
| SC-15 | scanner, camada 1, macrófago | `aliado: macrófago do sistema imune` | 34 | task 6; spec 8.1 |
| SC-16 | scanner, camada 2, aliado | `aliado: não é alvo · o tiro nele custa vitais` | 45 | task 6; spec 8.1 |
| SC-17 | scanner, camada 1, esporo dormente do C. difficile | `esporo dormente · resiste ao antibiótico` | 40 | task 6; spec 8.1 |
| SC-18 | scanner, camada 2, C. difficile | `<p:Gram+> · bacilo formador de esporo · %s` | 37 + nome | task 6; spec 8.1 |
| SC-19 | scanner, linha da explicação, microbiota | `procarionte · membro da microbiota: não atacar` | 45 | task 6; spec 8.1 |
| SC-20 | scanner, linha da explicação, macrófago | `eucarionte · célula de defesa do corpo: não atacar` | 51 | task 6; spec 8.1 |
| FB3-04 | pulo do abate e do combo sobre o mundo | `+%d` / `+%d x%d` (`+10 x2`) | 3 a 6 | task 6; spec 4.4 |
| FB3-05 | pulo do coletável (reparo, soro, carga, item do órgão) | `+%d` / `+1` / `item` | 2 a 4 | task 6; spec 6.2 |
| FB3-06 | Bisturi num agente que não é bolor (não corta nada) | `o <wR:Bisturi> só corta hifa e fibrina` | 34 | task 6, fix round 1; item do órgão do sangue |
| FB3-07 | Bisturi num TILE_CUTTABLE (fibrina/coágulo) | `o <wR:Bisturi> cortou a fibrina` | 29 | task 6, fix round 1; `level_cut` (task 2) |

## 1.4 Conversas e falas (F2c, 29/11)

Caixa de 1180×200 no rodapé, retrato à esquerda e texto com máquina de escrever; a fala de uma linha fica 2,5 s no alto da faixa do mundo. Os textos de cada conversa e de cada fala são provisórios até a Task 14 (contrato §1.7); os ids são montados pelo jogo (`anotacao_<n>`, `entrada_<orgao>`), não desenhados.

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| CV-01 | nome da médica na conversa | `Dra. Helena Prado` | 16 | spec §9.1 |
| CV-02 | rodapé da conversa | `ENTER avança · ESC pula` | 21 | F2c |
| CV-03 | — | `texto provisório da conversa` | 27 | F2c; saiu em 30/11: a Task 14 escreveu as conversas (§1.5) |
| CV-04 | — | `fala provisória` | 14 | F2c; saiu em 30/11: a Task 14 escreveu as falas (§1.5) |
| CV-05 | id da anotação pedida pelo card | `anotacao_%d` | 12 | contrato §1.7 |
| CV-06 | id da conversa de entrada do órgão | `entrada_%s` | 10 | contrato §1.7 |

## 1.5 Conversas, falas e fichário do Nanobô 3.0 (Task 14)

> **Criado em 30/11/2026.** Os textos de `src/ui/dialogue_texts.c` e `src/ui/codex.c`, na voz da **Dra. Helena Prado** (explica e pergunta), do **Nanobô** (primeira pessoa, anota o que aprende e admite o erro) e do **paciente** (só na abertura do caso e na alta). Limites conferidos com a fonte de 30/11: cada linha tem no máximo 68 caracteres (provisório para 1100 px medidos por `ui_text_width`), a entrada de órgão tem até 4 falas, o chefe e o item até 3, e a fala curta até 56 caracteres. Toda arma é **regra do jogo, inspirada em** um remédio ou uma prática real. As afirmações biológicas e as fontes estão em `conteudo-biologico.md` §"Nanobô 3.0".

> As nove anotações (`anotacao_1` a `anotacao_9`) correspondem aos conceitos das Anotações 1 a 9 do 2.0 (CC-01 a CC-09), reescritas sem citar o Léo para valerem nos quatro casos. Os textos antigos dos cards continuam em `src/ui/ui_kit.c` até a Task 4 remover o diário; por isso as linhas CC-xx seguem registradas na §3.1.

### Aberturas dos casos (`abertura_<caso>`)

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| CA-01a | `abertura_leo` · fala 1 | `Doutora, eu estou com febre alta desde ontem e não melhora.` | 59 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |
| CA-01b | `abertura_leo` · fala 2 | `Léo, 16 anos. O sangue dele está com uma infecção bacteriana.` | 61 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |
| CA-01c | `abertura_leo` · fala 3 | `Nanobô, você começa pelo sangue do Léo. Pronto?` | 47 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |
| CA-01d | `abertura_leo` · fala 4 | `Sistema ligado! Vou anotar tudo o que aprender, até os erros.` | 61 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |
| CA-02a | `abertura_malaria` · fala 1 | `Doutora, a febre volta em dias alternados e eu sinto frio.` | 58 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |
| CA-02b | `abertura_malaria` · fala 2 | `Ana Beatriz, 15 anos, de uma comunidade ribeirinha do Amazonas.` | 63 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |
| CA-02c | `abertura_malaria` · fala 3 | `A malária vem da picada da fêmea do Anopheles, não do contato.` | 62 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |
| CA-02d | `abertura_malaria` · fala 4 | `No fígado podem dormir hipnozoítos do P. vivax. Vou procurar!` | 61 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |
| CA-03a | `abertura_chagas` · fala 1 | `Doutora, eu tenho febre desde a semana passada e não melhora.` | 61 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |
| CA-03b | `abertura_chagas` · fala 2 | `João Pedro, 17 anos, do interior do Pará. Ele tomou açaí da feira.` | 66 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |
| CA-03c | `abertura_chagas` · fala 3 | `O barbeiro transmite o parasita pelas fezes, não pela picada.` | 61 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |
| CA-03d | `abertura_chagas` · fala 4 | `Anotado: procurar tripomastigotas no sangue e ninhos no coração.` | 64 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |
| CA-04a | `abertura_tb` · fala 1 | `Doutora, eu tosso há semanas e perdi peso. Meu pai teve TB.` | 59 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |
| CA-04b | `abertura_tb` · fala 2 | `Gabriel, 18 anos, de São Paulo. O contato foi dentro de casa.` | 61 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |
| CA-04c | `abertura_tb` · fala 3 | `A TB passa por aerossóis; o tratamento dura 6 meses ou mais.` | 60 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |
| CA-04d | `abertura_tb` · fala 4 | `O Gram falha aqui: preciso da coloração de Ziehl-Neelsen.` | 57 | Abertura do caso; o paciente fala e a médica explica (spec §8.2–8.5) |

### Entrada de cada órgão (`entrada_<orgao>`)

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| EN-01a | `entrada_leo_sangue` · fala 1 | `As bactérias estão no sangue do Léo.` | 36 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-01b | `entrada_leo_sangue` · fala 2 | `Leia a forma e o Gram antes de escolher a arma.` | 47 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-01c | `entrada_leo_sangue` · fala 3 | `A sala se fecha quando há ameaça: contenha a infecção para abrir.` | 65 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-01d | `entrada_leo_sangue` · fala 4 | `Vou anotar cada espécie que encontrar. Primeiro, o sangue!` | 58 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-02a | `entrada_leo_vias` · fala 1 | `O Léo pegou o VSR. Ele infecta as células que forram os brônquios.` | 66 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-02b | `entrada_leo_vias` · fala 2 | `Vírus livre: Neutralização. Célula infectada: Ataque T, após ler.` | 65 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-02c | `entrada_leo_vias` · fala 3 | `Antibiótico não age em vírus. Anotei isso no meu fichário!` | 58 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-03a | `entrada_leo_pulmao` · fala 1 | `Os esporos do Aspergillus chegaram ao pulmão do Léo.` | 52 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-03b | `entrada_leo_pulmao` · fala 2 | `Muita gente inala esporos sem adoecer; a defesa do Léo está fraca.` | 66 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-03c | `entrada_leo_pulmao` · fala 3 | `Fungo tem núcleo e quitina: antibiótico de bactéria não tem alvo.` | 65 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-04a | `entrada_leo_intestino` · fala 1 | `O antibiótico mexeu com a microbiota do intestino do Léo.` | 57 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-04b | `entrada_leo_intestino` · fala 2 | `A microbiota é aliada e compete por espaço com o C. difficile.` | 62 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-04c | `entrada_leo_intestino` · fala 3 | `Sem aliados, o esporo germina. Vou proteger a microbiota!` | 57 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-05a | `entrada_malaria` · fala 1 | `Fígado e sangue. Os hipnozoítos dormem no fígado.` | 49 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-05b | `entrada_malaria` · fala 2 | `No sangue, os esquizontes estouram as hemácias em ciclo.` | 56 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-05c | `entrada_malaria` · fala 3 | `A febre vem em ondas porque os estouros são sincronizados.` | 58 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-06a | `entrada_chagas` · fala 1 | `No sangue, os tripomastigotas nadam e não se dividem.` | 53 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-06b | `entrada_chagas` · fala 2 | `No músculo do coração, os ninhos de amastigotas se multiplicam.` | 63 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-06c | `entrada_chagas` · fala 3 | `O Tripanocida age no sangue; o Ataque T, no ninho.` | 50 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-07a | `entrada_tb` · fala 1 | `A micobactéria tem parede cerosa: o Gram fica inconclusivo.` | 59 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-07b | `entrada_tb` · fala 2 | `Na sala 2 há uma coloração de Ziehl-Neelsen. Procure a estação.` | 63 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |
| EN-07c | `entrada_tb` · fala 3 | `BAAR: álcool-ácido-resistente. Anotei o nome e a cor.` | 53 | Entrada do órgão; a médica explica e pergunta (spec §9.2) |

### Item de cada órgão (`item_<orgao>`)

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| IT-01a | `item_leo_sangue` · fala 1 | `Achei um bisturi! Regra do jogo: corta fibrina e hifas.` | 55 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-01b | `item_leo_sangue` · fala 2 | `Inspirado na cirurgia: às vezes a válvula precisa de reparo.` | 60 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-01c | `item_leo_sangue` · fala 3 | `Não é antibiótico: use o bisturi na armadura da vegetação.` | 58 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-02a | `item_leo_vias` · fala 1 | `Ataque T liberado! Regra do jogo: destrói a célula infectada.` | 61 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-02b | `item_leo_vias` · fala 2 | `Inspirado no linfócito T, que elimina células infectadas.` | 57 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-02c | `item_leo_vias` · fala 3 | `Custa vitais do Léo: leia a célula antes de usar.` | 49 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-03a | `item_leo_pulmao` · fala 1 | `Perfuração liberada! Regra do jogo: fura a membrana do fungo.` | 61 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-03b | `item_leo_pulmao` · fala 2 | `Inspirada na anfotericina B: ela abre poros no fungo.` | 53 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-03c | `item_leo_pulmao` · fala 3 | `O remédio real também pode fazer mal ao paciente.` | 49 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-04a | `item_leo_intestino` · fala 1 | `Espectro estreito! Regra do jogo: poupa a microbiota aliada.` | 60 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-04b | `item_leo_intestino` · fala 2 | `Inspirado nos antibióticos de espectro estreito.` | 48 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-04c | `item_leo_intestino` · fala 3 | `Na vida real, o espectro é do remédio, não uma regra fixa.` | 58 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-05a | `item_malaria_figado` · fala 1 | `Cura radical! Regra do jogo: atinge o hipnozoíto no fígado.` | 59 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-05b | `item_malaria_figado` · fala 2 | `Inspirada no tratamento da fase hepática da malária.` | 52 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-05c | `item_malaria_figado` · fala 3 | `Sem ela, o hipnozoíto dorme e a doença pode voltar.` | 51 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-06a | `item_chagas_entrada` · fala 1 | `Regra do jogo: o Ataque T destrói a célula com amastigotas.` | 59 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-06b | `item_chagas_entrada` · fala 2 | `Custa vitais: o ninho fica no músculo do coração.` | 49 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-07a | `item_tb_linfonodo` · fala 1 | `A coloração de Ziehl-Neelsen! Ela libera o Tratamento combinado.` | 64 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-07b | `item_tb_linfonodo` · fala 2 | `Calor e carbolfucsina: as BAAR ficam vermelhas, o resto azul.` | 61 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |
| IT-07c | `item_tb_linfonodo` · fala 3 | `Na parede cerosa, use a coloração de Ziehl-Neelsen.` | 51 | Item do órgão; regra do jogo inspirada em remédio ou cirurgia (spec §6.1) |

### Chefes (`chefe_<orgao>_inicio` e `chefe_<orgao>_fim`)

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| CH-01a | `chefe_leo_sangue_inicio` · fala 1 | `Vegetação: plaquetas e fibrina em volta de S. aureus.` | 53 | Início e fim do chefe (spec §8.2–8.5) |
| CH-01b | `chefe_leo_sangue_inicio` · fala 2 | `Corte a armadura com o Bisturi e trate o núcleo em biofilme.` | 60 | Início e fim do chefe (spec §8.2–8.5) |
| CH-01c | `chefe_leo_sangue_inicio` · fala 3 | `Ela solta cocos e êmbolos fogem pela corrente. Intercepte!` | 58 | Início e fim do chefe (spec §8.2–8.5) |
| CH-02a | `chefe_leo_sangue_fim` · fala 1 | `Válvula livre! Anotei: a vegetação nasce do endotélio ferido.` | 61 | Início e fim do chefe (spec §8.2–8.5) |
| CH-02b | `chefe_leo_sangue_fim` · fala 2 | `Bom trabalho. O corpo tentou reparar a válvula e criou abrigo.` | 62 | Início e fim do chefe (spec §8.2–8.5) |
| CH-02c | `chefe_leo_sangue_fim` · fala 3 | `O sangue está tratado. O próximo órgão espera.` | 46 | Início e fim do chefe (spec §8.2–8.5) |
| CH-03a | `chefe_leo_vias_inicio` · fala 1 | `Sincício: o VSR fundiu as células numa só, com vários núcleos.` | 62 | Início e fim do chefe (spec §8.2–8.5) |
| CH-03b | `chefe_leo_vias_inicio` · fala 2 | `Os núcleos são o ponto fraco. Use o Ataque T neles.` | 51 | Início e fim do chefe (spec §8.2–8.5) |
| CH-03c | `chefe_leo_vias_inicio` · fala 3 | `E neutralize os vírus livres antes que infectem as vizinhas!` | 60 | Início e fim do chefe (spec §8.2–8.5) |
| CH-04a | `chefe_leo_vias_fim` · fala 1 | `O sincício caiu! Anotei: a proteína do VSR funde as células.` | 60 | Início e fim do chefe (spec §8.2–8.5) |
| CH-04b | `chefe_leo_vias_fim` · fala 2 | `O brônquio está limpo. O Léo ainda está com a defesa baixa.` | 59 | Início e fim do chefe (spec §8.2–8.5) |
| CH-04c | `chefe_leo_vias_fim` · fala 3 | `Cuidado: os esporos aproveitam a defesa fraca.` | 46 | Início e fim do chefe (spec §8.2–8.5) |
| CH-05a | `chefe_leo_pulmao_inicio` · fala 1 | `A colônia invasiva do Aspergillus: as hifas correm para o vaso.` | 63 | Início e fim do chefe (spec §8.2–8.5) |
| CH-05b | `chefe_leo_pulmao_inicio` · fala 2 | `Corte as amarras com o Bisturi e fure o núcleo com a Perfuração.` | 64 | Início e fim do chefe (spec §8.2–8.5) |
| CH-05c | `chefe_leo_pulmao_inicio` · fala 3 | `Leques de esporos vêm aí! Não deixe a hifa alcançar o vaso.` | 59 | Início e fim do chefe (spec §8.2–8.5) |
| CH-06a | `chefe_leo_pulmao_fim` · fala 1 | `Colônia contida! Anotei: o risco vem da defesa fraca.` | 53 | Início e fim do chefe (spec §8.2–8.5) |
| CH-06b | `chefe_leo_pulmao_fim` · fala 2 | `O pulmão está limpo. Mas o antibiótico mexeu no intestino.` | 58 | Início e fim do chefe (spec §8.2–8.5) |
| CH-06c | `chefe_leo_pulmao_fim` · fala 3 | `A microbiota do Léo caiu. O C. difficile vai aproveitar.` | 56 | Início e fim do chefe (spec §8.2–8.5) |
| CH-07a | `chefe_leo_intestino_inicio` · fala 1 | `Pseudomembrana: fibrina, células mortas e leucócitos.` | 53 | Início e fim do chefe (spec §8.2–8.5) |
| CH-07b | `chefe_leo_intestino_inicio` · fala 2 | `As toxinas ferem o epitélio. Esporos acordam sem aliados.` | 57 | Início e fim do chefe (spec §8.2–8.5) |
| CH-07c | `chefe_leo_intestino_inicio` · fala 3 | `O Espectro estreito acerta o C. difficile e poupa a microbiota!` | 63 | Início e fim do chefe (spec §8.2–8.5) |
| CH-08a | `chefe_leo_intestino_fim` · fala 1 | `Desfeita! Anotei: o C. difficile já vivia no intestino.` | 55 | Início e fim do chefe (spec §8.2–8.5) |
| CH-08b | `chefe_leo_intestino_fim` · fala 2 | `Comensal: cresce demais quando o antibiótico derruba a microbiota.` | 66 | Início e fim do chefe (spec §8.2–8.5) |
| CH-08c | `chefe_leo_intestino_fim` · fala 3 | `A microbiota volta aos poucos. O Léo está estável.` | 50 | Início e fim do chefe (spec §8.2–8.5) |
| CH-09a | `chefe_malaria_inicio` · fala 1 | `O esquizonte estoura as hemácias em ondas sincronizadas.` | 56 | Início e fim do chefe (spec §8.2–8.5) |
| CH-09b | `chefe_malaria_inicio` · fala 2 | `Proteja as hemácias e ataque o esquizonte com o Esquizonticida.` | 63 | Início e fim do chefe (spec §8.2–8.5) |
| CH-09c | `chefe_malaria_inicio` · fala 3 | `Se sobrou hipnozoíto no fígado, ele volta como recaída!` | 55 | Início e fim do chefe (spec §8.2–8.5) |
| CH-10a | `chefe_malaria_fim` · fala 1 | `Ciclo parado! A febre vinha do estouro sincronizado.` | 52 | Início e fim do chefe (spec §8.2–8.5) |
| CH-10b | `chefe_malaria_fim` · fala 2 | `Boa. Verifique o fígado: nenhum hipnozoíto pode ficar.` | 54 | Início e fim do chefe (spec §8.2–8.5) |
| CH-10c | `chefe_malaria_fim` · fala 3 | `Cura radical feita. Sem recaída desta vez!` | 42 | Início e fim do chefe (spec §8.2–8.5) |
| CH-11a | `chefe_chagas_inicio` · fala 1 | `O ninho de amastigotas pulsa no ritmo do coração.` | 49 | Início e fim do chefe (spec §8.2–8.5) |
| CH-11b | `chefe_chagas_inicio` · fala 2 | `O Tripanocida age no sangue; o Ataque T, no ninho.` | 50 | Início e fim do chefe (spec §8.2–8.5) |
| CH-11c | `chefe_chagas_inicio` · fala 3 | `No jogo, a luta longa vira fase crônica e o remédio vale menos.` | 63 | Início e fim do chefe (spec §8.2–8.5) |
| CH-12a | `chefe_chagas_fim` · fala 1 | `Ninho eliminado! O tripomastigota do sangue não se divide.` | 58 | Início e fim do chefe (spec §8.2–8.5) |
| CH-12b | `chefe_chagas_fim` · fala 2 | `O coração do João Pedro aguentou. O tratamento segue.` | 53 | Início e fim do chefe (spec §8.2–8.5) |
| CH-12c | `chefe_chagas_fim` · fala 3 | `E o açaí só depois do branqueamento. Anote isso.` | 48 | Início e fim do chefe (spec §8.2–8.5) |
| CH-13a | `chefe_tb_inicio` · fala 1 | `O granuloma: uma muralha de macrófagos em volta do bacilo.` | 58 | Início e fim do chefe (spec §8.2–8.5) |
| CH-13b | `chefe_tb_inicio` · fala 2 | `É defesa do corpo, não inimigo. Descubra quem carrega bacilo.` | 61 | Início e fim do chefe (spec §8.2–8.5) |
| CH-13c | `chefe_tb_inicio` · fala 3 | `Não atirar nos macrófagos saudáveis! Anotei.` | 44 | Início e fim do chefe (spec §8.2–8.5) |
| CH-14a | `chefe_tb_fim` · fala 1 | `O núcleo caiu! Anotei: o granuloma é defesa, não inimigo.` | 57 | Início e fim do chefe (spec §8.2–8.5) |
| CH-14b | `chefe_tb_fim` · fala 2 | `O tratamento combinado venceu, mas não pode parar.` | 50 | Início e fim do chefe (spec §8.2–8.5) |
| CH-14c | `chefe_tb_fim` · fala 3 | `Seis meses no mínimo. Parar no meio seleciona resistentes.` | 58 | Início e fim do chefe (spec §8.2–8.5) |

#### Barra do chefe e avisos do combate (Task 7)

A barra fica no alto da faixa do mundo (`src/ui/hud.c`); o cartão de entrada, o aviso do ataque e o desenho do corpo são de `src/render/boss_draw.c`. O nome só entra na barra depois da 1ª camada lida (`boss.scanned_layers > 0`); antes, a barra mostra `?`. Os avisos abaixo são o feedback curto de `src/gameplay/boss.c`, na mesma fonte e no mesmo medidor dos FB.

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| CH-15a | barra do chefe, antes da 1a camada | `?` | 1 | Task 7 |
| CH-15b | cartão de entrada do chefe, assinatura | `chefe` | 5 | Task 7 |
| CH-15c | nome na barra do chefe: `BOSS_VEGETATION` | `Vegetação da endocardite` | 24 | Task 7; spec §8.2 |
| CH-15d | nome na barra do chefe: `BOSS_SYNCYTIUM` | `Sincício do VSR` | 15 | Task 7; spec §8.2 |
| CH-15e | nome na barra do chefe: `BOSS_ASPERGILLUS` | `Colônia de Aspergillus` | 22 | Task 7; spec §8.2 |
| CH-15f | nome na barra do chefe: `BOSS_PSEUDOMEMBRANE` | `Pseudomembrana do C. difficile` | 30 | Task 7; spec §8.2 |
| CH-15g | nome na barra do chefe: `BOSS_SCHIZONT` | `Esquizonte da malária` | 21 | Task 8; spec §8.3 |
| CH-15h | nome na barra do chefe: `BOSS_AMASTIGOTE_NEST` | `Ninho de amastigotas` | 20 | Task 8; spec §8.4 |
| CH-15i | nome na barra do chefe: `BOSS_GRANULOMA` | `Granuloma da tuberculose` | 24 | Task 8; spec §8.5 |
| CH-16a | vegetação, tiro fora do Bisturi na casca | `a armadura de fibrina resiste: corte com o <wR:Bisturi>` | 50 | Task 7 |
| CH-16b | vegetação, a casca cai e abre o núcleo | `a casca caiu: agora o núcleo em biofilme` | 40 | Task 7 |
| CH-16c | vegetação, o êmbolo chega à saída | `um êmbolo chegou à saída: <x:-8 vitais>` | 35 | Task 7 |
| CH-16d | vegetação, o prazo da 2a dose venceu | `o núcleo ficou <x:resistente>: use a <wS:Reserva>` | 40 | Task 7; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| CH-16e | vegetação, a Reserva tira a resistência | `a <wS:Reserva> tirou a resistência do núcleo` | 39 | Task 7; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| CH-16f | vegetação, Reserva no núcleo sem resistência | `<wS:Reserva> no núcleo: guarde para a resistente` | 43 | Task 7; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| CH-16g | vegetação, antibiótico no núcleo resistente | `o núcleo está <x:resistente>: use a <wS:Reserva>` | 39 | Task 7; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| CH-16h | vegetação, arma errada no núcleo em biofilme | `o núcleo em biofilme pede <wR:Ruptura>` | 33 | Task 7 |
| CH-17b | sincício, arma errada nos núcleos | `os núcleos pedem o <wT:Ataque T>` | 27 | Task 7 |
| CH-17c | sincício, Ataque T num núcleo sem leitura | `leia o núcleo antes do <wT:Ataque T>` | 31 | Task 7 |
| CH-18a | Aspergillus, a hifa alcança o vaso | `a hifa alcançou o vaso: <x:-15 vitais>` | 34 | Task 7 |
| CH-18b | Aspergillus, uma amarra cortada | `amarra cortada: ainda faltam as outras` | 38 | Task 7 |
| CH-18c | Aspergillus, a última amarra cortada | `as amarras caíram: agora a <wF:Perfuração>` | 37 | Task 7 |
| CH-18d | Aspergillus, Bisturi sem amarras | `as amarras já caíram: use a <wF:Perfuração>` | 38 | Task 7 |
| CH-18e | Aspergillus, Perfuração com amarras de pé | `corte as amarras do <wR:Bisturi> antes de furar o núcleo` | 51 | Task 7 |
| CH-18f | Aspergillus, arma errada no núcleo | `o fungo pede a <wF:Perfuração> no núcleo` | 35 | Task 7 |
| CH-19a | pseudomembrana, arma errada no núcleo | `o núcleo pede <wN:Espectro estreito> ou <wR:Ruptura>` | 42 | Task 7 |
| CH-20a | — | `Objetivo: derrote o chefe` | — | Task 7; saiu em 01/12 (QA): com o chefe vivo a barra de vida e o cartao de entrada ja ocupam o alto, e nenhum toast entra ali |
| CH-20b | aviso de objetivo depois do abate, com a saída aberta | `saída aberta: siga para a saída` | 30 | Task 7; revisão round 1 |
| CH-21a | esquizonte, recaída dos hipnozoítos | `recaída: os hipnozoítos esquecidos voltaram` | 43 | Task 8 |
| CH-21b | esquizonte, onda de merozoítos | `uma onda de merozoítos: proteja as hemácias` | 43 | Task 8 |
| CH-21c | esquizonte, arma errada | `o esquizonte pede o <wS:Esquizonticida>` | 34 | Task 8 |
| CH-21d | ninho, arma errada | `o ninho pede o <wT:Ataque T>; o <wS:Tripanocida> age no sangue` | 52 | Task 8 |
| CH-21e | granuloma, a muralha cai e o centro abre | `a muralha abriu: o centro caseoso vai soltar bacilos` | 52 | Task 8 |
| CH-21f | granuloma, os 4 bacilos escapam | `4 bacilos escaparam: o núcleo está exposto` | 42 | Task 8 |
| CH-21g | granuloma, tiro no corpo durante a muralha | `a muralha de macrófagos protege o núcleo` | 40 | Task 8 |
| CH-21h | granuloma, tiro no corpo durante o aviso do centro | `espere o centro caseoso abrir` | 29 | Task 8 |
| CH-21i | granuloma, leitura antes de atirar nos macrófagos | `leia a muralha antes de atirar nos macrófagos` | 45 | Task 8 |
| CH-21j | granuloma, um macrófago com bacilo caiu | `um macrófago com bacilo caiu` | 28 | Task 8 |
| CH-21k | granuloma, núcleo resistente | `o núcleo ficou <x:resistente>: só a <wS:Reserva>` | 39 | Task 8; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| CH-21l | granuloma, a Reserva elimina o núcleo resistente | `a <wS:Reserva> eliminou o núcleo resistente` | 38 | Task 8; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| CH-21m | granuloma, Reserva no núcleo ainda sem resistência | `guarde a <wS:Reserva> para a resistência` | 35 | Task 8; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| CH-21n | granuloma, arma errada no núcleo | `o núcleo do granuloma pede o <wS:Tratamento combinado>` | 49 | Task 8 |
| CH-21o | granuloma, dose antes do espaço mínimo | `espace as doses: pelo menos 1,5 s` | 33 | Task 8 |
| CH-21p | sutura do scanner, macrófago com bacilo | `aliado · carrega bacilo da TB` | 30 | Task 8; a linha 2 do macrófago na muralha |
| CH-22 | qualquer chefe: o corpo encosta no Nanobô (a colisão empurra e o toque custa a integridade de um contato) | `o corpo do chefe fere: <x:perdi integridade>` | 44 | QA de 01/12; vale para os sete chefes |

### Cenas no hospital (`hospital_<orgao>`)

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| HS-01a | `hospital_leo_sangue` · fala 1 | `A infecção no sangue cedeu. Léo está estável.` | 45 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-01b | `hospital_leo_sangue` · fala 2 | `Anotei: a válvula foi atacada e o corpo tentou reparar.` | 55 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-01c | `hospital_leo_sangue` · fala 3 | `Agora, vias aéreas ou pulmão? Você escolhe.` | 43 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-02a | `hospital_leo_vias` · fala 1 | `VSR contido. Léo respira melhor, mas a defesa segue baixa.` | 58 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-02b | `hospital_leo_vias` · fala 2 | `O próximo órgão espera. Vou continuar anotando.` | 47 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-03a | `hospital_leo_pulmao` · fala 1 | `O pulmão respondeu. A defesa do Léo continua fraca.` | 51 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-03b | `hospital_leo_pulmao` · fala 2 | `O antibiótico do sangue mexeu na microbiota do intestino.` | 57 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-03c | `hospital_leo_pulmao` · fala 3 | `A microbiota caiu. O C. difficile pode aproveitar.` | 50 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-04a | `hospital_leo_intestino` · fala 1 | `A pseudomembrana saiu e a microbiota começa a voltar.` | 53 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-04b | `hospital_leo_intestino` · fala 2 | `Levei sustos, mas anotei tudo. O Léo está melhor!` | 49 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-05a | `hospital_malaria` · fala 1 | `A febre cedeu com o Esquizonticida. A Ana está estável.` | 55 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-05b | `hospital_malaria` · fala 2 | `Fígado sem hipnozoíto e sangue sem esquizonte. Anotado!` | 55 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-06a | `hospital_chagas` · fala 1 | `O coração está estável; o ninho caiu com o Ataque T.` | 52 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-06b | `hospital_chagas` · fala 2 | `Ninho eliminado e sangue limpo. Ele pode ir para casa.` | 54 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-07a | `hospital_tb` · fala 1 | `O Gabriel respondeu ao Tratamento combinado.` | 44 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-07b | `hospital_tb` · fala 2 | `Mas ele não pode parar: são seis meses, no mínimo.` | 50 | Cena no hospital entre os órgãos (spec §9.2) |
| HS-07c | `hospital_tb` · fala 3 | `O granuloma era defesa. Anotei isso com cuidado.` | 48 | Cena no hospital entre os órgãos (spec §9.2) |

### Anotações (`anotacao_<n>`)

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| AN-01a | `anotacao_1` · fala 1 | `Li uma bactéria até o fim. A forma não basta:` | 45 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-01b | `anotacao_1` · fala 2 | `existe coco Gram+ e coco Gram-. Quem mostra o grupo` | 51 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-01c | `anotacao_1` · fala 3 | `é a coloração de Gram, um corante de laboratório.` | 49 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-01d | `anotacao_1` · fala 4 | `Parede grossa segura o roxo; parede fina perde e fica rosa.` | 59 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-02a | `anotacao_2` · fala 1 | `Anotado: uma bactéria pode resistir ao antibiótico.` | 51 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente; 03/12: sem Reserva e sem resistência por tratamento incompleto |
| AN-02b | `anotacao_2` · fala 2 | `A bactéria resistiu: o mesmo antibiótico não age mais nela.` | 59 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| AN-02c | `anotacao_2` · fala 3 | `Na vida real, o tratamento mal feito seleciona as resistentes.` | 62 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-02d | `anotacao_2` · fala 4 | `A Reserva age na resistente, mas tem só 2 cargas por fase.` | 58 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| AN-03a | `anotacao_3` · fala 1 | `Aquele bacilo veio atrás de mim. Ele tem flagelo:` | 49 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-03b | `anotacao_3` · fala 2 | `um chicote que gira e o faz nadar.` | 34 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-03c | `anotacao_3` · fala 3 | `No jogo, o coco não nada: gruda no tecido.` | 42 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-03d | `anotacao_3` · fala 4 | `Na natureza há exceções; aqui, todo bacilo nada.` | 48 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-04a | `anotacao_4` · fala 1 | `Fiquei preso numa gosma: o biofilme.` | 36 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-04b | `anotacao_4` · fala 2 | `Bactérias grudadas fazem uma camada pegajosa.` | 45 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-04c | `anotacao_4` · fala 3 | `Dentro dela o antibiótico entra devagar e age menos.` | 52 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-04d | `anotacao_4` · fala 4 | `Regra do jogo: no biofilme a bactéria pede uma dose a mais.` | 59 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-05a | `anotacao_5` · fala 1 | `Ai! Aquela nuvem veio de uma Gram- eliminada.` | 45 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-05b | `anotacao_5` · fala 2 | `A membrana externa dela guarda uma toxina.` | 42 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-05c | `anotacao_5` · fala 3 | `Ela causa inflamação e febre no corpo.` | 38 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-05d | `anotacao_5` · fala 4 | `Inflamação é defesa do corpo, não inimiga. Melhor sair da nuvem!` | 64 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-06a | `anotacao_6` · fala 1 | `Um vírus. Ele não é célula: sem parede nem ribossomos próprios.` | 63 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-06b | `anotacao_6` · fala 2 | `Só se multiplica dentro de uma célula, usando os ribossomos dela.` | 65 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-06c | `anotacao_6` · fala 3 | `Antibiótico não age nele: não trata gripe nem resfriado.` | 56 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-06d | `anotacao_6` · fala 4 | `A Neutralização leva anticorpos que prendem o vírus livre.` | 58 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-07a | `anotacao_7` · fala 1 | `Alguns vírus ficam latentes, como o da catapora nos nervos.` | 59 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-07b | `anotacao_7` · fala 2 | `O VSR se multiplica dentro da célula antes de rompê-la.` | 55 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-07c | `anotacao_7` · fala 3 | `É isso que o tempo no jogo representa: a multiplicação.` | 55 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-07d | `anotacao_7` · fala 4 | `O Ataque T destrói a célula infectada antes que ela se rompa.` | 61 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-08a | `anotacao_8` · fala 1 | `Estes esporos são de Aspergillus, um bolor comum no ar.` | 55 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-08b | `anotacao_8` · fala 2 | `A maioria das pessoas respira esporos e não adoece.` | 51 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-08c | `anotacao_8` · fala 3 | `O risco vem da defesa fraca, não de respirar mais esporos.` | 58 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-08d | `anotacao_8` · fala 4 | `Regra do jogo: defesa fraca aparece como mais esporos no chão.` | 62 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-09a | `anotacao_9` · fala 1 | `Um fungo. Ele tem núcleo, como as células do corpo.` | 51 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-09b | `anotacao_9` · fala 2 | `A parede dele é de quitina: antibiótico de bactéria não tem alvo.` | 65 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-09c | `anotacao_9` · fala 3 | `A membrana tem ergosterol; a nossa tem colesterol.` | 50 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |
| AN-09d | `anotacao_9` · fala 4 | `A Perfuração se inspira na anfotericina B e abre poros.` | 55 | Anotação do Nanobô; conceitos CC-01 a CC-09 sem citar o paciente |

### Altas (`alta_<caso>`)

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| AL-01a | `alta_leo` · fala 1 | `Doutora, eu vou para casa? A febre passou!` | 42 | Alta do caso; o paciente fala e a médica orienta a prevenção |
| AL-01b | `alta_leo` · fala 2 | `Ainda não: o antibiótico continua no hospital por semanas.` | 58 | Alta do caso; o paciente fala e a médica orienta a prevenção |
| AL-01c | `alta_leo` · fala 3 | `Levo o fichário cheio de anotações. Obrigado, Léo!` | 50 | Alta do caso; o paciente fala e a médica orienta a prevenção |
| AL-02a | `alta_malaria` · fala 1 | `Vou tomar o remédio até o fim, doutora. A malária pode voltar?` | 62 | Alta do caso; o paciente fala e a médica orienta a prevenção |
| AL-02b | `alta_malaria` · fala 2 | `Pode, se o hipnozoíto ficar. Por isso a Cura radical é importante.` | 66 | Alta do caso; o paciente fala e a médica orienta a prevenção |
| AL-02c | `alta_malaria` · fala 3 | `Em casa, use mosquiteiro e repelente. O mosquito é o Anopheles.` | 63 | Alta do caso; o paciente fala e a médica orienta a prevenção |
| AL-02d | `alta_malaria` · fala 4 | `E o meu fichário ganhou uma página nova sobre o P. vivax!` | 57 | Alta do caso; o paciente fala e a médica orienta a prevenção |
| AL-03a | `alta_chagas` · fala 1 | `Doutora, vou tomar o benznidazol até o fim?` | 43 | Alta do caso; o paciente fala e a médica orienta a prevenção |
| AL-03b | `alta_chagas` · fala 2 | `Sim, até o fim. O tratamento é melhor na fase aguda.` | 52 | Alta do caso; o paciente fala e a médica orienta a prevenção |
| AL-03c | `alta_chagas` · fala 3 | `Açaí só depois do branqueamento. O barbeiro transmite pelas fezes.` | 66 | Alta do caso; o paciente fala e a médica orienta a prevenção |
| AL-03d | `alta_chagas` · fala 4 | `O coração do João Pedro aguentou. Anotado!` | 42 | Alta do caso; o paciente fala e a médica orienta a prevenção |
| AL-04a | `alta_tb` · fala 1 | `Seis meses de remédio? Vou até o fim.` | 37 | Alta do caso; o paciente fala e a médica orienta a prevenção |
| AL-04b | `alta_tb` · fala 2 | `No SUS o tratamento é gratuito. Não pare quando melhorar.` | 57 | Alta do caso; o paciente fala e a médica orienta a prevenção |
| AL-04c | `alta_tb` · fala 3 | `A BCG é dada ao nascer.` | 23 | Alta do caso; o paciente fala e a médica orienta a prevenção |
| AL-04d | `alta_tb` · fala 4 | `O granuloma era defesa do corpo. Esta eu não vou esquecer!` | 58 | Alta do caso; o paciente fala e a médica orienta a prevenção |

### Game over (`gameover_<caso>`)

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| GO-05a | `gameover_leo` · fala 1 | `O Léo caiu demais: a equipe retirou o Nanobô.` | 45 | Game over: a equipe retira o Nanobô e o paciente segue o tratamento |
| GO-05b | `gameover_leo` · fala 2 | `Anotei os meus erros. Vamos tentar de novo?` | 43 | Game over: a equipe retira o Nanobô e o paciente segue o tratamento |
| GO-06a | `gameover_malaria` · fala 1 | `A Ana está grave. A equipe retirou o Nanobô do corpo.` | 53 | Game over: a equipe retira o Nanobô e o paciente segue o tratamento |
| GO-06b | `gameover_malaria` · fala 2 | `A malária venceu esta rodada. Anotei os erros.` | 46 | Game over: a equipe retira o Nanobô e o paciente segue o tratamento |
| GO-07a | `gameover_chagas` · fala 1 | `O João Pedro piorou: retiramos o Nanobô.` | 40 | Game over: a equipe retira o Nanobô e o paciente segue o tratamento |
| GO-07b | `gameover_chagas` · fala 2 | `Não consegui. Vou anotar o que errei e voltar.` | 46 | Game over: a equipe retira o Nanobô e o paciente segue o tratamento |
| GO-08a | `gameover_tb` · fala 1 | `O Gabriel precisou de cuidados intensivos. Retiramos o Nanobô.` | 62 | Game over: a equipe retira o Nanobô e o paciente segue o tratamento |
| GO-08b | `gameover_tb` · fala 2 | `A TB resistiu. Anotei cada erro para a próxima.` | 47 | Game over: a equipe retira o Nanobô e o paciente segue o tratamento |

### Falas curtas (`BARK_*`, duas variantes)

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| BK-01a | `BARK_WRONG_WEAPON` · variante 1 | `arma errada: leia o alvo antes de atirar` | 40 | Spec §9.2; fala de uma linha, sem pausar |
| BK-01b | `BARK_WRONG_WEAPON` · variante 2 | `essa arma não age aqui: confira a leitura` | 41 | Spec §9.2; fala de uma linha, sem pausar |
| BK-02a | `BARK_LOW_VITALS` · variante 1 | `vitais baixos: evite ferir células` | 34 | Spec §9.2; fala de uma linha, sem pausar |
| BK-02b | `BARK_LOW_VITALS` · variante 2 | `a barra do coração está no fim: cuidado` | 39 | Spec §9.2; fala de uma linha, sem pausar |
| BK-03a | `BARK_ENDOTOXIN` · variante 1 | `nuvem de endotoxina: saia dela!` | 31 | Spec §9.2; fala de uma linha, sem pausar |
| BK-03b | `BARK_ENDOTOXIN` · variante 2 | `a toxina da Gram- está no ar: saia da nuvem` | 43 | Spec §9.2; fala de uma linha, sem pausar |
| BK-04a | `BARK_ROOM_LOCKED` · variante 1 | `a sala se fechou: contenha a infecção` | 37 | Spec §9.2; fala de uma linha, sem pausar |
| BK-04b | `BARK_ROOM_LOCKED` · variante 2 | `portas travadas: elimine as ameaças` | 35 | Spec §9.2; fala de uma linha, sem pausar |
| BK-05a | `BARK_ROOM_CLEARED` · variante 1 | `sala contida: a passagem abriu` | 30 | Spec §9.2; fala de uma linha, sem pausar |
| BK-05b | `BARK_ROOM_CLEARED` · variante 2 | `limpo! As portas abriram` | 24 | Spec §9.2; fala de uma linha, sem pausar |
| BK-06a | `BARK_RESISTANT` · variante 1 | `resistente: use a Reserva` | 25 | Spec §9.2; fala de uma linha, sem pausar; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| BK-06b | `BARK_RESISTANT` · variante 2 | `ela resistiu: só a Reserva agora` | 32 | Spec §9.2; fala de uma linha, sem pausar; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| BK-07a | `BARK_BIOFILM` · variante 1 | `biofilme: a bactéria pede uma dose a mais` | 41 | Spec §9.2; fala de uma linha, sem pausar |
| BK-07b | `BARK_BIOFILM` · variante 2 | `a gosma protege: mais uma dose` | 30 | Spec §9.2; fala de uma linha, sem pausar |
| BK-08a | `BARK_NO_EFFECT` · variante 1 | `sem efeito: esse alvo não é bactéria` | 36 | Spec §9.2; fala de uma linha, sem pausar |
| BK-08b | `BARK_NO_EFFECT` · variante 2 | `não funcionou: confira o que é o alvo` | 37 | Spec §9.2; fala de uma linha, sem pausar |
| BK-09a | `BARK_ITEM` · variante 1 | `item do órgão: peguei!` | 22 | Spec §9.2; fala de uma linha, sem pausar |
| BK-09b | `BARK_ITEM` · variante 2 | `achei o item deste órgão` | 24 | Spec §9.2; fala de uma linha, sem pausar |
| BK-10a | `BARK_BOSS_PHASE` · variante 1 | `o chefe mudou de fase!` | 22 | Spec §9.2; fala de uma linha, sem pausar |
| BK-10b | `BARK_BOSS_PHASE` · variante 2 | `atenção: nova fase do chefe` | 27 | Spec §9.2; fala de uma linha, sem pausar |
| BK-11a | `BARK_ALLY_HIT` · variante 1 | `feri um aliado: -15 vitais` | 26 | Spec §9.2; fala de uma linha, sem pausar |
| BK-11b | `BARK_ALLY_HIT` · variante 2 | `a microbiota é aliada: não atirar nela` | 38 | Spec §9.2; fala de uma linha, sem pausar |
| BK-12a | `BARK_HYPNOZOITE_LEFT` · variante 1 | `sobrou hipnozoíto: a malária pode voltar` | 40 | Spec §9.2; fala de uma linha, sem pausar |
| BK-12b | `BARK_HYPNOZOITE_LEFT` · variante 2 | `deixei um hipnozoíto dormindo no fígado` | 39 | Spec §9.2; fala de uma linha, sem pausar |
| BK-13a | `BARK_CHRONIC` · variante 1 | `fase crônica: o remédio vale menos` | 34 | Spec §9.2; fala de uma linha, sem pausar |
| BK-13b | `BARK_CHRONIC` · variante 2 | `no jogo, a fase virou crônica` | 29 | Spec §9.2; fala de uma linha, sem pausar |
| BK-14a | `BARK_TB_STOPPED` · variante 1 | `parei o tratamento: o bacilo se recupera!` | 41 | Spec §9.2; fala de uma linha, sem pausar; 03/12: a pausa só regenera a cápsula do linfonodo |
| BK-14b | `BARK_TB_STOPPED` · variante 2 | `dose atrasada: a TB ganhou tempo` | 32 | Spec §9.2; fala de uma linha, sem pausar; 03/12: a pausa só regenera a cápsula do linfonodo |
| BK-15a | `BARK_COMBO` · variante 1 | `combo: leitura certa!` | 21 | Spec §9.2; fala de uma linha, sem pausar |
| BK-15b | `BARK_COMBO` · variante 2 | `sequência certa: combo subindo` | 30 | Spec §9.2; fala de uma linha, sem pausar |
| BK-16a | `BARK_CARD` · variante 1 | `anotação nova: leio quando a sala acalmar` | 41 | Spec §9.2; fala de uma linha, sem pausar; 02/12: o card abre depois da luta |
| BK-16b | `BARK_CARD` · variante 2 | `guardei uma anotação para depois da luta` | 40 | Spec §9.2; fala de uma linha, sem pausar; 02/12: o card abre depois da luta |

### Fichário · agentes (`src/ui/codex.c`, 4 tiers)

Tier 1: nome e forma. Tier 2: grupo e estrutura. Tier 3: comportamento. Tier 4: nota clínica e prevenção (spec §9.3). Nas fichas dos dez chefes (FX-37 a FX-45 e o `Ninho de amastigotas`), o tier 2 diz por que a arma do órgão funcionou, porque é ele que a ficha dos resultados mostra.

> **01/12/2026:** o nome de cada ficha é a **chave do agente na fase** (`codex_note` recebe o mesmo nome de `phases[].members[].name`). Por isso `Hepatócito`, `Hemácia`, `Merozoíto`, `Tripomastigota` e `Bacilo de Koch` substituem `Célula do fígado`, `Hemácia infectada`, `Plasmódio`, `Trypanosoma cruzi` e `Mycobacterium tuberculosis` da lista canônica antiga. As fichas de conceito (BAAR, MDR e adesão, sinal de Romaña, complexo de Ghon) não têm agente: abrem com o primeiro encontro do caso que as usa, e os chefes novos (`Merossomo`, `Chagoma de inoculação`, `Linfonodo caseoso`) abrem quando o chefe começa.

| ID | Local | Texto | Caracteres | Origem |
| FX-01a | `Staphylococcus aureus` · nome | `Staphylococcus aureus` | 21 | Task 14; fonte em `conteudo-biologico.md` |
| FX-01b | `Staphylococcus aureus` · tier 1 | `Coco Gram+ em cachos, com forma esférica. A cor roxa vem do corante de Gram, não da bactéria: ela nasce cinza e é tingida na leitura.` | 133 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-01c | `Staphylococcus aureus` · tier 2 | `Procarionte: tem parede grossa de peptidoglicano e não tem membrana externa. É essa parede que segura o cristal violeta na coloração.` | 133 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-01d | `Staphylococcus aureus` · tier 3 | `Forma biofilme, uma camada pegajosa que dificulta a ação do antibiótico e das defesas. Muitos colonizadores da endocardite vivem assim.` | 135 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-01e | `Staphylococcus aureus` · tier 4 | `Pode causar endocardite, sobretudo em válvula já lesada. Muitas cepas resistem à penicilina, por isso o antibiótico real só vale com prescrição.` | 144 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-02a | `Streptococcus pyogenes` · nome | `Streptococcus pyogenes` | 22 | Task 14; fonte em `conteudo-biologico.md` |
| FX-02b | `Streptococcus pyogenes` · tier 1 | `Coco Gram+ em cadeias, arredondado. Como todo coco do jogo, ele não nada: é levado pelo sangue e adere ao tecido.` | 113 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-02c | `Streptococcus pyogenes` · tier 2 | `Procarionte com parede grossa de peptidoglicano e sem membrana externa. A parede retém o roxo da coloração de Gram.` | 115 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-02d | `Streptococcus pyogenes` · tier 3 | `Adere ao tecido por adesinas e produz toxinas que ferem as células. No jogo, ele coloniza e solta toxinas em vez de perseguir.` | 126 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-02e | `Streptococcus pyogenes` · tier 4 | `Causa faringite; o antibiótico só é usado com prescrição. A cor do Gram não diz se a bactéria causa doença nem indica tratamento.` | 129 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-03a | `Clostridium tetani` · nome | `Clostridium tetani` | 18 | Task 14; fonte em `conteudo-biologico.md` |
| FX-03b | `Clostridium tetani` · tier 1 | `Bacilo Gram+ em forma de bastão, anaeróbio: vive onde falta oxigênio. Forma esporos que duram anos no solo.` | 107 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-03c | `Clostridium tetani` · tier 2 | `Procarionte com parede grossa de peptidoglicano e sem membrana externa. O esporo é uma forma dormente e muito resistente.` | 121 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-03d | `Clostridium tetani` · tier 3 | `Entra por ferimentos e a toxina causa espasmos musculares. No jogo, nada e persegue o Nanobô como os outros bacilos.` | 116 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-03e | `Clostridium tetani` · tier 4 | `Prevenção: vacina. O tétano não passa de pessoa a pessoa, porque a toxina age no próprio ferimento.` | 99 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-04a | `Escherichia coli` · nome | `Escherichia coli` | 16 | Task 14; fonte em `conteudo-biologico.md` |
| FX-04b | `Escherichia coli` · tier 1 | `Bacilo Gram-, em forma de bastão. A maioria das cepas é inofensiva no intestino e ajuda a manter a microbiota.` | 110 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-04c | `Escherichia coli` · tier 2 | `Procarionte com parede fina sob membrana externa. É a membrana externa que faz o álcool tirar o roxo e deixar a bactéria rosa.` | 126 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-04d | `Escherichia coli` · tier 3 | `No jogo, nada e persegue o Nanobô. Algumas cepas causam diarreia; no sangue, a infecção é grave e pede tratamento.` | 114 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-04e | `Escherichia coli` · tier 4 | `A maioria é inofensiva no intestino; algumas cepas causam diarreia. A resistência é da bactéria, não do corpo.` | 110 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-05a | `Moraxella catarrhalis` · nome | `Moraxella catarrhalis` | 21 | Task 14; fonte em `conteudo-biologico.md` |
| FX-05b | `Moraxella catarrhalis` · tier 1 | `Diplococo Gram-: dois cocos juntos. Vive nas vias respiratórias e não é típico da corrente sanguínea.` | 101 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-05c | `Moraxella catarrhalis` · tier 2 | `Procarionte com parede fina sob membrana externa. O par de cocos é o que dá o nome de diplococo à forma.` | 104 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-05d | `Moraxella catarrhalis` · tier 3 | `Coloniza as vias respiratórias e causa otite em crianças. No jogo, é levado pelo sangue e adere ao tecido.` | 106 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-05e | `Moraxella catarrhalis` · tier 4 | `Também causa infecção pulmonar em adultos com DPOC ou defesa fraca. O antibiótico real só é usado com prescrição.` | 113 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-06a | `Pseudomonas aeruginosa` · nome | `Pseudomonas aeruginosa` | 22 | Task 14; fonte em `conteudo-biologico.md` |
| FX-06b | `Pseudomonas aeruginosa` · tier 1 | `Bacilo Gram- com flagelo polar, um chicote que gira e o faz nadar. É o flagelo que o deixa perseguir o Nanobô.` | 110 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-06c | `Pseudomonas aeruginosa` · tier 2 | `Procarionte com parede fina sob membrana externa. A membrana externa é o alvo da Dissolução no jogo.` | 100 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-06d | `Pseudomonas aeruginosa` · tier 3 | `Nada e forma biofilme; muitas cepas são multirresistentes. O biofilme protege a colônia e atrasa o antibiótico.` | 111 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-06e | `Pseudomonas aeruginosa` · tier 4 | `Causa infecções oportunistas, sobretudo em hospitais. A defesa fraca abre espaço para ele.` | 90 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-07a | `Célula endotelial` · nome | `Célula endotelial` | 17 | Task 14; fonte em `conteudo-biologico.md` |
| FX-07b | `Célula endotelial` · tier 1 | `Célula achatada que forra o vaso sanguíneo. É a primeira barreira entre o sangue e a parede do vaso.` | 100 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-07c | `Célula endotelial` · tier 2 | `Eucarionte com núcleo e sem parede celular. Forra também as válvulas do coração, separando o sangue do tecido.` | 110 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-07d | `Célula endotelial` · tier 3 | `Fica na parede do vaso; a lesão do endotélio inicia a coagulação. Ali nasce a vegetação da endocardite.` | 103 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-07e | `Célula endotelial` · tier 4 | `Não é alvo: feri-la custa vitais do paciente. Preserve a célula do corpo enquanto trata a infecção.` | 99 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-08a | `VSR` · nome | `VSR` | 3 | Task 14; fonte em `conteudo-biologico.md` |
| FX-08b | `VSR` · tier 1 | `Vírus pequeno e acelular, com material genético próprio. Não é célula: não tem parede, ribossomos nem metabolismo.` | 114 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-08c | `VSR` · tier 2 | `Sem parede, ribossomos nem metabolismo próprios. Para se multiplicar, ele usa os ribossomos da célula hospedeira.` | 113 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-08d | `VSR` · tier 3 | `O VSR funde células vizinhas num sincício gigante, com vários núcleos. É esse o chefe das vias aéreas.` | 102 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-08e | `VSR` · tier 4 | `Grave em bebês e idosos; antibiótico não age em vírus. No jogo, o tempo dentro da célula é a multiplicação.` | 107 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-09a | `Célula epitelial` · nome | `Célula epitelial` | 16 | Task 14; fonte em `conteudo-biologico.md` |
| FX-09b | `Célula epitelial` · tier 1 | `Célula ciliada que forra os brônquios. Os cílios empurram o muco rumo à garganta, na escada mucociliar.` | 103 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-09c | `Célula epitelial` · tier 2 | `Eucarionte com núcleo e sem parede celular. É a célula que o vírus usa para se multiplicar.` | 91 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-09d | `Célula epitelial` · tier 3 | `Os cílios empurram o muco rumo à garganta. O vírus não nada: é levado pelo muco até as células.` | 95 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-09e | `Célula epitelial` · tier 4 | `Preserve: o vírus usa a célula para se multiplicar. O Ataque T destrói a infectada e custa vitais do paciente.` | 110 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-10a | `Levedura (Cryptococcus)` · nome | `Levedura (Cryptococcus)` | 23 | Task 14; fonte em `conteudo-biologico.md` |
| FX-10b | `Levedura (Cryptococcus)` · tier 1 | `Fungo unicelular arredondado. É maior que a bactéria e tem núcleo, como as células do corpo.` | 92 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-10c | `Levedura (Cryptococcus)` · tier 2 | `Eucarionte: núcleo, parede de quitina e membrana com ergosterol. A nossa membrana tem colesterol, e isso torna o alvo seletivo.` | 127 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-10d | `Levedura (Cryptococcus)` · tier 3 | `Brota: a célula-filha nasce grudada e depois se solta. Cada broto conta como uma ameaça nova na fase.` | 101 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-10e | `Levedura (Cryptococcus)` · tier 4 | `Inalada do ambiente; não passa de pessoa a pessoa. A forma invasiva pesa mais em quem tem a defesa fraca.` | 105 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-11a | `Bolor (Aspergillus)` · nome | `Bolor (Aspergillus)` | 19 | Task 14; fonte em `conteudo-biologico.md` |
| FX-11b | `Bolor (Aspergillus)` · tier 1 | `Fungo filamentoso, formado por hifas longas. O conjunto de hifas se chama micélio, e é assim que ele cresce no pulmão.` | 118 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-11c | `Bolor (Aspergillus)` · tier 2 | `Eucarionte com parede de quitina; o conjunto é o micélio. A membrana tem ergosterol, um alvo que a célula humana não tem.` | 121 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-11d | `Bolor (Aspergillus)` · tier 3 | `As hifas crescem e soltam esporos no ar. Na aspergilose invasiva, a hifa corre para o vaso sanguíneo.` | 101 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-11e | `Bolor (Aspergillus)` · tier 4 | `Esporos inalados todo dia; não passam de pessoa a pessoa. O risco cresce com a defesa fraca, não com mais esporos.` | 114 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-12a | `Célula alveolar` · nome | `Célula alveolar` | 15 | Task 14; fonte em `conteudo-biologico.md` |
| FX-12b | `Célula alveolar` · tier 1 | `Célula do alvéolo, no fundo do pulmão. É volumosa e ajuda na troca de gases entre o ar e o sangue.` | 98 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-12c | `Célula alveolar` · tier 2 | `Eucarionte com núcleo e sem parede celular. É frágil às hifas e aos esporos que chegam ao fundo do pulmão.` | 106 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-12d | `Célula alveolar` · tier 3 | `No jogo, fica parada: preserve-a dos esporos e da hifa. A colônia invasiva pode alcançar o vaso a partir dela.` | 110 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-12e | `Célula alveolar` · tier 4 | `Preserve: o fungo invasivo pode alcançar o vaso. Cada célula perdida derruba os vitais do paciente.` | 99 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-13a | `Microbiota do intestino` · nome | `Microbiota do intestino` | 23 | Task 14; fonte em `conteudo-biologico.md` |
| FX-13b | `Microbiota do intestino` · tier 1 | `Bactéria aliada do intestino. A maioria das bactérias do corpo é inofensiva ou útil, e o jogo trata só as da infecção.` | 118 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-13c | `Microbiota do intestino` · tier 2 | `Procarionte; cada espécie tem a sua parede. A residente compete por sítios de ligação e nutrientes com os patógenos.` | 116 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-13d | `Microbiota do intestino` · tier 3 | `Compete por espaço e nutrientes com os patógenos. Sem aliados, o esporo do C. difficile encontra lugar para germinar.` | 117 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-13e | `Microbiota do intestino` · tier 4 | `Não é alvo. O antibiótico de largo espectro pode reduzi-la, e a microbiota pode levar meses para voltar.` | 104 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-14a | `Macrófago` · nome | `Macrófago` | 9 | Task 14; fonte em `conteudo-biologico.md` |
| FX-14b | `Macrófago` · tier 1 | `Célula de defesa grande, com braços. Chama-se fagocitose o ato de engolir micróbios, e é assim que ela age.` | 107 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-14c | `Macrófago` · tier 2 | `Eucarionte com núcleo; faz parte da defesa do corpo. Reconhece e fagocita os patógenos que encontra.` | 100 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-14d | `Macrófago` · tier 3 | `Engole micróbios por fagocitose. Na TB, pode abrigar o bacilo sem matá-lo, e é assim que a infecção se espalha.` | 111 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-14e | `Macrófago` · tier 4 | `Aliado. Na TB, pode abrigar o bacilo sem matá-lo; no granuloma, forma a muralha em volta do centro caseoso.` | 107 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-15a | `Clostridioides difficile` · nome | `Clostridioides difficile` | 24 | Task 14; fonte em `conteudo-biologico.md` |
| FX-15b | `Clostridioides difficile` · tier 1 | `Bacilo Gram+ formador de esporo. É comensal do intestino: já vivia ali antes do antibiótico.` | 92 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-15c | `Clostridioides difficile` · tier 2 | `Procarionte anaeróbio, com parede grossa de peptidoglicano. O esporo resiste meses a anos no ambiente.` | 102 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-15d | `Clostridioides difficile` · tier 3 | `É comensal: cresce demais quando a microbiota cai. As toxinas TcdA e TcdB ferem as células do intestino.` | 104 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-15e | `Clostridioides difficile` · tier 4 | `As toxinas ferem o intestino. Não vem do antibiótico: já vivia ali e aproveita a queda da microbiota.` | 101 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-16a | `Esporo de C. difficile` · nome | `Esporo de C. difficile` | 22 | Task 14; fonte em `conteudo-biologico.md` |
| FX-16b | `Esporo de C. difficile` · tier 1 | `Esporo oval e resistente do C. difficile. É uma forma dormente, feita para durar fora do corpo.` | 95 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-16c | `Esporo de C. difficile` · tier 2 | `Forma dormente; sobrevive meses a anos no ambiente. O antibiótico não age enquanto ele dorme.` | 93 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-16d | `Esporo de C. difficile` · tier 3 | `Germina quando a microbiota do intestino cai. No jogo, só germina onde falta aliado para competir.` | 98 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-16e | `Esporo de C. difficile` · tier 4 | `Enquanto dorme, resiste ao antibiótico: não é alvo. O risco cresce durante e depois do uso de antibiótico.` | 106 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-17a | `Merozoíto` · nome | `Merozoíto` | 9 | Task 14; fonte em `conteudo-biologico.md` |
| FX-17b | `Merozoíto` · tier 1 | `Forma do plasmódio que invade a hemácia. Nasce do esquizonte que estoura dentro da célula.` | 90 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-17c | `Merozoíto` · tier 2 | `Eucarionte; no Brasil, o P. vivax é o mais comum. O merozoíto é a forma que sai do estouro e busca outra hemácia.` | 113 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-17d | `Merozoíto` · tier 3 | `Merozoítos invadem hemácias; o esquizonte estoura em ciclo. É esse estouro sincronizado que causa a febre em ondas.` | 115 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-17e | `Merozoíto` · tier 4 | `Malária: febre em ciclos. Não passa por contato: vem da picada da fêmea do Anopheles, o mosquito.` | 97 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-18a | `Hemácia` · nome | `Hemácia` | 7 | Task 14; fonte em `conteudo-biologico.md` |
| FX-18b | `Hemácia` · tier 1 | `Hemácia do paciente; pode abrigar um esquizonte. É uma célula do sangue que o parasita usa para se multiplicar.` | 111 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-18c | `Hemácia` · tier 2 | `Célula do sangue; o parasita a usa para se multiplicar. Não tem parede, então o esquizonte cresce dentro dela.` | 110 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-18d | `Hemácia` · tier 3 | `O esquizonte se multiplica e rompe a hemácia em ciclo. Cada estouro libera merozoítos e derruba os vitais.` | 106 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-18e | `Hemácia` · tier 4 | `Proteja as hemácias: cada estouro derruba os vitais. O Esquizonticida age antes do ciclo, dentro da célula.` | 107 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-19a | `Tripomastigota` · nome | `Tripomastigota` | 14 | Task 14; fonte em `conteudo-biologico.md` |
| FX-19b | `Tripomastigota` · tier 1 | `Protozoário flagelado, alongado e móvel. O flagelo é um chicote que gira e o faz nadar pelo sangue.` | 99 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-19c | `Tripomastigota` · tier 2 | `Eucarionte; tripomastigota no sangue, amastigota no tecido. São duas formas do mesmo parasita no ciclo.` | 103 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-19d | `Tripomastigota` · tier 3 | `Persegue em arrancadas; não se divide no sangue. A multiplicação acontece dentro das células, como amastigota.` | 110 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-19e | `Tripomastigota` · tier 4 | `Chagas: o barbeiro transmite pelas fezes. O tratamento com benznidazol vale mais na fase aguda.` | 95 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-20a | `Ninho de amastigotas` · nome | `Ninho de amastigotas` | 20 | Task 14; fonte em `conteudo-biologico.md` |
| FX-20b | `Ninho de amastigotas` · tier 1 | `Ninho de amastigotas dentro de uma célula. É a forma redonda e sem flagelo que se multiplica no tecido.` | 103 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-20c | `Ninho de amastigotas` · tier 2 | `O Ataque T destrói a célula que abriga o ninho. Cada tiro custa vitais do paciente, por isso leia antes.` | 104 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-20d | `Ninho de amastigotas` · tier 3 | `Cresce no músculo e estoura em tripomastigotas. O coração é um dos órgãos mais atingidos na fase crônica.` | 105 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-20e | `Ninho de amastigotas` · tier 4 | `Chagas se trata melhor na fase aguda, com benznidazol. O médico decide o remédio e o tempo de tratamento.` | 105 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-21a | `Bacilo de Koch` · nome | `Bacilo de Koch` | 14 | Task 14; fonte em `conteudo-biologico.md` |
| FX-21b | `Bacilo de Koch` · tier 1 | `Bacilo fino e curvo, de crescimento lento. É o agente da tuberculose, transmitido por aerossóis.` | 96 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-21c | `Bacilo de Koch` · tier 2 | `BAAR: parede cerosa com ácidos micólicos; cora mal no Gram. Por isso o jogo pede a coloração de Ziehl-Neelsen.` | 110 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-21d | `Bacilo de Koch` · tier 3 | `Sobrevive dentro de macrófagos; o corpo o isola em granulomas. O granuloma é defesa, não inimigo.` | 97 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-21e | `Bacilo de Koch` · tier 4 | `TB: aerossóis, 6 meses de tratamento no SUS, BCG ao nascer. Parar no meio seleciona bacilos resistentes.` | 104 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-22a | `Esporo de bolor` · nome | `Esporo de bolor` | 15 | Task 14; fonte em `conteudo-biologico.md` |
| FX-22b | `Esporo de bolor` · tier 1 | `Esporo pequeno solto pelo bolor. É a forma dormente que o fungo usa para se espalhar no ar.` | 91 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-22c | `Esporo de bolor` · tier 2 | `Forma dormente do fungo; resiste no ambiente. Ao germinar, vira uma colônia de hifas no tecido.` | 95 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-22d | `Esporo de bolor` · tier 3 | `Germina e vira uma colônia nova de hifas. A maioria das pessoas inala esporos todo dia e não adoece.` | 100 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-22e | `Esporo de bolor` · tier 4 | `Inalado todo dia; o risco cresce com a defesa fraca. A aspergilose não passa de pessoa a pessoa.` | 96 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-23a | `Hepatócito` · nome | `Hepatócito` | 10 | Task 14; fonte em `conteudo-biologico.md` |
| FX-23b | `Hepatócito` · tier 1 | `Célula do fígado, volumosa e cheia de funções. É nela que o esporozoíto se instala no ciclo da malária.` | 103 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-23c | `Hepatócito` · tier 2 | `Eucarionte com núcleo e sem parede celular. Abriga o esquizonte hepático e o hipnozoíto dormente do P. vivax.` | 109 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-23d | `Hepatócito` · tier 3 | `Abriga o hipnozoíto dormente do P. vivax. O esquizonte hepático solta merozoítos em vesículas para o sangue.` | 108 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-23e | `Hepatócito` · tier 4 | `Preserve: o hipnozoíto pode voltar como recaída. A Cura radical age nas formas do fígado e evita isso.` | 102 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-24a | `Célula do músculo` · nome | `Célula do músculo` | 17 | Task 14; fonte em `conteudo-biologico.md` |
| FX-24b | `Célula do músculo` · tier 1 | `Célula muscular do coração, com fibras. É uma das células que o T. cruzi invade no Chagas.` | 90 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-24c | `Célula do músculo` · tier 2 | `Eucarionte com núcleo e sem parede celular. Dentro dela o parasita vira amastigota e forma o ninho.` | 99 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-24d | `Célula do músculo` · tier 3 | `Pode abrigar o ninho de amastigotas do T. cruzi. O ninho estoura em tripomastigotas e volta ao sangue.` | 102 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-24e | `Célula do músculo` · tier 4 | `Preserve: a lesão no coração leva à cardiomiopatia. O Chagas crônico pode atingir o coração anos depois.` | 104 | Task 14; fonte em `conteudo-biologico.md`; 02/12: texto ampliado |
| FX-25a | `Célula intestinal` · nome | `Célula intestinal` | 17 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-25b | `Célula intestinal` · tier 1 | `Célula que forra o intestino, com vilos. Fica em contato com a microbiota e com as toxinas do C. difficile.` | 107 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-25c | `Célula intestinal` · tier 2 | `Eucarionte com núcleo e sem parede celular. É a célula que a toxina do C. difficile fere e abre a lesão.` | 104 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-25d | `Célula intestinal` · tier 3 | `O C. difficile e as toxinas ferem esta célula. A lesão abre caminho para a diarreia e para a pseudomembrana.` | 108 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-25e | `Célula intestinal` · tier 4 | `Preserve: a lesão dela abre a porta para a toxina. A colite pseudomembranosa é uma complicação grave.` | 101 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-26a | `Esporozoíto` · nome | `Esporozoíto` | 11 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-26b | `Esporozoíto` · tier 1 | `Forma do plasmódio que o mosquito injeta no sangue. Ele chega ao fígado e entra no hepatócito.` | 94 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-26c | `Esporozoíto` · tier 2 | `Eucarionte; chega ao fígado e entra no hepatócito. Ali pode virar esquizonte ou hipnozoíto dormente.` | 100 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-26d | `Esporozoíto` · tier 3 | `No hepatócito vira esquizonte ou hipnozoíto dormente. O hipnozoíto é a forma que causa recaída.` | 95 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-26e | `Esporozoíto` · tier 4 | `A malária não passa por contato: vem da picada do Anopheles. Use mosquiteiro e repelente na prevenção.` | 102 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-27a | `Esquizonte` · nome | `Esquizonte` | 10 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-27b | `Esquizonte` · tier 1 | `Forma do plasmódio que se multiplica dentro da célula. Fica cheio de merozoítos até estourar.` | 93 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-27c | `Esquizonte` · tier 2 | `Eucarionte; no fígado e na hemácia, cheio de merozoítos. É a forma que o Esquizonticida ataca no sangue.` | 104 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-27d | `Esquizonte` · tier 3 | `No fígado vira esquizonte hepático; na hemácia estoura em ciclo. O estouro sincronizado causa a febre em ondas.` | 111 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-27e | `Esquizonte` · tier 4 | `O Esquizonticida age nele. A febre vem do estouro sincronizado, por isso ela chega em ciclos.` | 93 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-28a | `Hipnozoíto` · nome | `Hipnozoíto` | 10 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-28b | `Hipnozoíto` · tier 1 | `Forma dormente do P. vivax no hepatócito. Fica parado por meses e pode voltar como recaída.` | 91 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-28c | `Hipnozoíto` · tier 2 | `Eucarionte, parado por meses; o esporozoíto o origina. O P. vivax e o P. ovale têm esta forma.` | 94 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-28d | `Hipnozoíto` · tier 3 | `Dorme no fígado e pode voltar: é a recaída da malária. O tratamento comum do sangue não o atinge.` | 97 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-28e | `Hipnozoíto` · tier 4 | `Só a Cura radical o atinge. Sem ela, a doença volta mesmo depois de o sangue ficar limpo do parasita.` | 101 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-29a | `Gametócito` · nome | `Gametócito` | 10 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-29b | `Gametócito` · tier 1 | `Forma sexual do plasmódio na hemácia, redonda no P. vivax. Ela não se replica no sangue humano.` | 95 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-29c | `Gametócito` · tier 2 | `Eucarionte; nasce da forma assexuada na hemácia. Só o mosquito continua o ciclo a partir dela.` | 94 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-29d | `Gametócito` · tier 3 | `Não ataca: foge para a borda, esperando o mosquito. Se ficar encostado na borda, a transmissão acontece.` | 104 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-29e | `Gametócito` · tier 4 | `O mosquito leva esta forma. A Cura radical o elimina no jogo; no sangue, ele espera o vetor.` | 92 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-30a | `Amastigota` · nome | `Amastigota` | 10 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-30b | `Amastigota` · tier 1 | `Forma do T. cruzi dentro da célula: redonda, sem flagelo. Ela se multiplica no tecido por divisão binária.` | 106 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-30c | `Amastigota` · tier 2 | `Eucarionte; multiplica-se por divisão binária no tecido. Depois volta a tripomastigota e sai para o sangue.` | 107 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-30d | `Amastigota` · tier 3 | `Forma o ninho no músculo e volta a tripomastigota. O ninho no coração pode levar à cardiomiopatia.` | 98 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-30e | `Amastigota` · tier 4 | `O Ataque T destrói a célula com o ninho. Tratar na fase aguda dá mais chance ao benznidazol.` | 92 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-31a | `Macrófago infectado` · nome | `Macrófago infectado` | 19 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-31b | `Macrófago infectado` · tier 1 | `Macrófago com amastigotas dentro, no coração e na pele. O T. cruzi entra e escapa da fagocitose.` | 96 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-31c | `Macrófago infectado` · tier 2 | `Eucarionte de defesa; o T. cruzi escapa da fagocitose. Em vez de morrer, o parasita se multiplica dentro dele.` | 110 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-31d | `Macrófago infectado` · tier 3 | `Anda devagar até a célula do músculo e passa o ninho. É um aliado tomado pelo parasita, não um inimigo comum.` | 109 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-31e | `Macrófago infectado` · tier 4 | `O Ataque T o elimina. Tirar um macrófago custa vitais; leia antes para não gastar à toa na sala.` | 96 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-32a | `Bacilo MDR` · nome | `Bacilo MDR` | 10 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-32b | `Bacilo MDR` · tier 1 | `Bacilo de Koch multirresistente no pulmão e no linfonodo. É o mesmo bacilo, em tom mais escuro no jogo.` | 103 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-32c | `Bacilo MDR` · tier 2 | `BAAR; a resistência veio de tratamento irregular. As drogas comuns da TB não o eliminam no jogo.` | 96 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-32d | `Bacilo MDR` · tier 3 | `Pede 6 doses do tratamento combinado, em vez das 4 do bacilo comum.` | 67 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado; 03/12: sem Reserva e sem resistência por tratamento incompleto |
| FX-32e | `Bacilo MDR` · tier 4 | `Tratamento irregular gera MDR. Adesão até o fim é a melhor prevenção.` | 69 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado; 03/12: sem Reserva e sem resistência por tratamento incompleto |
| FX-33a | `BAAR` · nome | `BAAR` | 4 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-33b | `BAAR` · tier 1 | `No Ziehl-Neelsen fica vermelha; o resto fica azul. BAAR quer dizer álcool-ácido-resistente.` | 91 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-33c | `BAAR` · tier 2 | `A parede cerosa de ácidos micólicos retém o corante. Por isso o calor e a carbolfucsina são necessários.` | 104 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-33d | `BAAR` · tier 3 | `O Gram fica inconclusivo: o jogo pede a coloração certa. A micobactéria cora mal ou de forma variável no Gram.` | 110 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-33e | `BAAR` · tier 4 | `Não é Gram-: a micobactéria é BAAR, e o Gram falha. A distinção muda a arma e o exame pedido.` | 93 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-34a | `MDR e adesão` · nome | `MDR e adesão` | 12 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-34b | `MDR e adesão` · tier 1 | `Multirresistente: sobrevive aos remédios comuns da TB. Adesão é tomar as doses no ritmo prescrito até o fim.` | 108 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-34c | `MDR e adesão` · tier 2 | `Nasce de tratamento irregular, com doses atrasadas ou paradas. O esquema dura no mínimo 6 meses e é gratuito no SUS.` | 116 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-34d | `MDR e adesão` · tier 3 | `Pede 6 doses seguidas do combinado. A adesão é a mesma lição de qualquer antibiótico.` | 85 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado; 03/12: sem Reserva e sem resistência por tratamento incompleto |
| FX-34e | `MDR e adesão` · tier 4 | `Adesão até o fim evita a MDR. Na vida real, o caso pede avaliação médica.` | 73 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado; 03/12: sem Reserva e sem resistência por tratamento incompleto |
| FX-35a | `Sinal de Romaña` · nome | `Sinal de Romaña` | 15 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-35b | `Sinal de Romaña` · tier 1 | `Inchaço de uma pálpebra, na porta de entrada do Chagas. É unilateral e marca a fase aguda.` | 90 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-35c | `Sinal de Romaña` · tier 2 | `Não é o parasita: é a inflamação da mucosa invadida. O edema palpebral aparece onde o T. cruzi entrou.` | 102 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-35d | `Sinal de Romaña` · tier 3 | `Marca a fase aguda: nela o Tripanocida vale mais. O chagoma é o mesmo tipo de reação na pele.` | 93 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-35e | `Sinal de Romaña` · tier 4 | `Chagas se trata melhor na fase aguda, com benznidazol. O médico decide o remédio e o acompanhamento.` | 100 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-36a | `Complexo de Ghon` · nome | `Complexo de Ghon` | 16 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-36b | `Complexo de Ghon` · tier 1 | `Foco no pulmão mais o linfonodo que o drena. Juntos, formam o complexo de Ghon da primo-infecção.` | 97 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-36c | `Complexo de Ghon` · tier 2 | `Lesão calcificada que guarda bacilos viáveis por anos. Por isso a TB pode reativar muito depois.` | 96 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-36d | `Complexo de Ghon` · tier 3 | `No jogo, liga o pulmão ao linfonodo hilar do caso. O linfonodo drena o foco e recebe os bacilos.` | 96 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-36e | `Complexo de Ghon` · tier 4 | `Pode reativar anos depois: tratar com o esquema completo. A BCG ao nascer ajuda na prevenção.` | 93 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-37a | `Vegetação da endocardite` · nome | `Vegetação da endocardite` | 24 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-37b | `Vegetação da endocardite` · tier 1 | `Vegetação na válvula: plaquetas e fibrina em volta de bactérias. Ela nasce do endotélio lesado.` | 95 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-37c | `Vegetação da endocardite` · tier 2 | `A capa de fibrina barra o antibiótico; o Bisturi a corta. A cirurgia é a inspiração do item do órgão.` | 101 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-37d | `Vegetação da endocardite` · tier 3 | `Solta cocos e êmbolos que fogem pela corrente. Cada êmbolo pode levar a infecção a outro órgão.` | 95 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-37e | `Vegetação da endocardite` · tier 4 | `Antibiótico por semanas; cirurgia quando o caso pede. A válvula pode precisar de reparo ou troca.` | 97 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-38a | `Sincício do VSR` · nome | `Sincício do VSR` | 15 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-38b | `Sincício do VSR` · tier 1 | `No brônquio, célula gigante com vários núcleos, fundida pelo VSR. A proteína do vírus funde as células.` | 103 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-38c | `Sincício do VSR` · tier 2 | `Os núcleos são o alvo: o Ataque T destrói a célula fundida. É a mesma lógica da célula infectada.` | 97 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-38d | `Sincício do VSR` · tier 3 | `Solta vírus livres: neutralize antes que infectem as vizinhas. O sincício é o chefe das vias aéreas.` | 100 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-38e | `Sincício do VSR` · tier 4 | `Antibiótico não age em vírus; a defesa fraca pesa. O VSR é grave em bebês e em idosos, sobretudo.` | 97 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-39a | `Colônia de Aspergillus` · nome | `Colônia de Aspergillus` | 22 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-39b | `Colônia de Aspergillus` · tier 1 | `Colônia invasiva de hifas, correndo para o vaso. A aspergilose invasiva é diferente do aspergiloma.` | 99 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-39c | `Colônia de Aspergillus` · tier 2 | `O Bisturi corta as amarras; a Perfuração fura o núcleo. A Perfuração se inspira na anfotericina B.` | 98 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-39d | `Colônia de Aspergillus` · tier 3 | `Solta leques de esporos; a hifa cresce para o vaso. A invasão do vaso causa trombose e necrose.` | 95 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-39e | `Colônia de Aspergillus` · tier 4 | `Antifúngico quando o caso pede; a cirurgia é uma opção. O médico decide o remédio, e o jogo não nomeia nenhum.` | 110 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-40a | `Pseudomembrana do C. difficile` · nome | `Pseudomembrana do C. difficile` | 30 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-40b | `Pseudomembrana do C. difficile` · tier 1 | `Placa de fibrina, células mortas e leucócitos no intestino. É a colite pseudomembranosa do C. difficile.` | 104 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-40c | `Pseudomembrana do C. difficile` · tier 2 | `O Espectro estreito acerta o C. difficile e poupa a microbiota. É uma regra do jogo inspirada na classe.` | 104 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-40d | `Pseudomembrana do C. difficile` · tier 3 | `As toxinas deixam o chão lento; esporos acordam sem aliados. A microbiota caiu e abriu espaço para o comensal.` | 110 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-40e | `Pseudomembrana do C. difficile` · tier 4 | `C. difficile já vivia ali: cresce quando a microbiota cai. O risco é maior durante e no mês seguinte ao antibiótico.` | 116 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-41a | `Esquizonte da malária` · nome | `Esquizonte da malária` | 21 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-41b | `Esquizonte da malária` · tier 1 | `Esquizonte que estoura as hemácias em ondas sincronizadas. É o chefe do sangue na malária.` | 90 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-41c | `Esquizonte da malária` · tier 2 | `O Esquizonticida age nele; proteja as hemácias do estouro. Cada estouro custa vitais do paciente.` | 97 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-41d | `Esquizonte da malária` · tier 3 | `Ondas de merozoítos; hipnozoíto deixado volta na 2ª fase. A recaída vem do fígado, não do sangue.` | 97 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-41e | `Esquizonte da malária` · tier 4 | `Antimaláricos; o hipnozoíto pede um remédio à parte. No jogo, é a Cura radical que o atinge.` | 92 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-42a | `Granuloma da tuberculose` · nome | `Granuloma da tuberculose` | 24 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-42b | `Granuloma da tuberculose` · tier 1 | `No pulmão, muralha de macrófagos (defesa) com centro caseoso. O corpo isola o bacilo quando a inflamação falha.` | 111 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-42c | `Granuloma da tuberculose` · tier 2 | `Leia os macrófagos e use o Tratamento combinado no centro. O granuloma é defesa, não inimigo.` | 93 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-42d | `Granuloma da tuberculose` · tier 3 | `O centro abre e os bacilos escapam: contenha a disseminação. A ruptura pode levar a TB miliar.` | 94 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-42e | `Granuloma da tuberculose` · tier 4 | `Seis meses ou mais, sem parar. A vacina BCG é dada ao nascer, e o tratamento é gratuito no SUS.` | 95 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-43a | `Merossomo` · nome | `Merossomo` | 9 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-43b | `Merossomo` · tier 1 | `Vesícula do hepatócito que leva merozoítos ao sinusoide. É o mecanismo que liga o fígado ao sangue.` | 99 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-43c | `Merossomo` · tier 2 | `Brota a cada 7 s: só na membrana aberta as armas agem. É regra do jogo, inspirada no brotamento real.` | 101 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-43d | `Merossomo` · tier 3 | `Solta 3 merozoítos por brotamento; o sinusoide empurra. A corrente do vaso leva os parasitas adiante.` | 101 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-43e | `Merossomo` · tier 4 | `Antimaláricos da fase hepática da malária. No jogo, a Cura radical é a arma que age nas formas do fígado.` | 105 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-44a | `Chagoma de inoculação` · nome | `Chagoma de inoculação` | 21 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-44b | `Chagoma de inoculação` · tier 1 | `Nódulo inflamatório na pele, na entrada do parasita. O T. cruzi entra pela pele lesada ou pela mucosa.` | 102 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-44c | `Chagoma de inoculação` · tier 2 | `Cada nódulo pede leitura e Ataque T; sem nódulos, o núcleo abre. É regra do jogo para o chefe.` | 94 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-44d | `Chagoma de inoculação` · tier 3 | `Incha e solta tripomastigotas; o anel fere a cada 5 s. Na pálpebra, o inchaço é o sinal de Romaña.` | 98 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-44e | `Chagoma de inoculação` · tier 4 | `Na pálpebra é o sinal de Romaña. Tratar na fase aguda é a melhor chance para o benznidazol.` | 91 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-45a | `Linfonodo caseoso` · nome | `Linfonodo caseoso` | 17 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12" |
| FX-45b | `Linfonodo caseoso` · tier 1 | `Linfonodo hilar com necrose caseosa e cápsula fibrosa. Os bacilos chegam dentro de macrófagos.` | 94 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-45c | `Linfonodo caseoso` · tier 2 | `A cápsula só cai com doses do Combinado em ritmo, sem pausa. A pausa longa regenera a cápsula.` | 94 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-45d | `Linfonodo caseoso` · tier 3 | `Drena bacilos pela linfa e cospe material caseoso. O linfonodo drena o foco do pulmão para o corpo.` | 99 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
| FX-45e | `Linfonodo caseoso` · tier 4 | `Mesmo esquema combinado, com adesão até o fim. O tratamento dura no mínimo 6 meses, sem pausa.` | 94 | 01/12; fonte em `conteudo-biologico.md` §"Fichário do 01/12"; 02/12: texto ampliado |
### Ficha do chefe nos resultados (`src/ui/screens.c`)

Depois da derrota do chefe do órgão, o painel de 3 linhas ocupa o lugar da caixa de diálogo (spec de conteúdo de 01/12, §4): o nome vem de `boss_name(kind)` e cada linha é um tier do fichário daquele chefe (`codex_agent_text`: tier 1, tier 2 e tier 4). A conversa da médica é desenhada depois, por cima; quando ela fecha, a ficha aparece. 02/12: com os tiers ampliados, o painel passou a 1180x304 (y 400..704) e cada linha quebra em até 3 linhas de 20 px.

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| FCH-01 | cabeçalho do painel | `FICHA DO CHEFE · %s` | 18 | 01/12; nome de `boss_name(kind)` |
| FCH-02 | rótulo da 1ª linha | `o que era` | 9 | 01/12; texto no tier 1 do chefe |
| FCH-03 | rótulo da 2ª linha | `por que a arma agiu` | 19 | 01/12; texto no tier 2 do chefe |
| FCH-04 | rótulo da 3ª linha | `tratamento real` | 14 | 01/12; texto no tier 4 do chefe |

### Fichário · armas (`src/ui/codex.c`)

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| FW-01 | `LASER_GRAM_POSITIVE` | `Regra do jogo: quebra a parede Gram+. Inspirada na penicilina.` | 62 | Task 14; regra do jogo inspirada em remédio real |
| FW-02 | `LASER_GRAM_NEGATIVE` | `Regra do jogo: age na membrana Gram-. Inspirada nas polimixinas.` | 64 | Task 14; regra do jogo inspirada em remédio real |
| FW-03 | `LASER_RESERVE` | `Regra do jogo: mata a resistente. Como os antibióticos de reserva.` | 66 | Task 14; regra do jogo inspirada em remédio real; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| FW-04 | `LASER_NEUTRALIZE` | `Regra do jogo: prende o vírus livre. Inspirada nos anticorpos.` | 62 | Task 14; regra do jogo inspirada em remédio real |
| FW-05 | `LASER_LYSE` | `Regra do jogo: destrói a célula infectada, como o linfócito T.` | 62 | Task 14; regra do jogo inspirada em remédio real |
| FW-06 | `LASER_PERFORATE` | `Regra do jogo: abre poros no fungo. Inspirada na anfotericina B.` | 64 | Task 14; regra do jogo inspirada em remédio real |
| FW-07 | `LASER_SCALPEL` | `Regra do jogo: corta fibrina e hifas. Inspirado na cirurgia.` | 60 | Task 14; regra do jogo inspirada em remédio real |
| FW-08 | `LASER_NARROW` | `Regra do jogo: poupa a microbiota. Como os de espectro estreito.` | 64 | Task 14; regra do jogo inspirada em remédio real |
| FW-09 | `LASER_SCHIZONTICIDE` | `Regra do jogo: age no esquizonte. Inspirada nos antimaláricos.` | 62 | Task 14; regra do jogo inspirada em remédio real |
| FW-10 | `LASER_RADICAL` | `Regra do jogo: atinge o hipnozoíto. Inspirada na fase hepática. Antes da primaquina, o teste de G6PD: sem a enzima, o remédio rompe as hemácias.` | 144 | Task 14; regra do jogo inspirada em remédio real; 02/12: nota do teste de G6PD (Q20) |
| FW-11 | `LASER_TRYPANOCIDE` | `Regra do jogo: age no tripomastigota. Inspirada no benznidazol.` | 63 | Task 14; regra do jogo inspirada em remédio real |
| FW-12 | `LASER_COMBINED` | `Regra do jogo: 4 doses. Inspirado na isoniazida e na rifampicina.` | 65 | Task 14; regra do jogo inspirada em remédio real |

### Fichas dos pacientes (`src/entities/entities.c`)

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| CS-01 | caso 1 · nome | `Léo Martins Ferreira` | 20 | Task 14; contrato §1.1 |
| CS-02 | caso 2 · nome | `Ana Beatriz Souza` | 17 | Task 14; contrato §1.1 |
| CS-03 | caso 3 · nome | `João Pedro Almeida` | 18 | Task 14; contrato §1.1 |
| CS-04 | caso 4 · nome | `Gabriel Rocha` | 13 | Task 14; contrato §1.1 |
| CS-05 | caso 2 · cidade | `comunidade ribeirinha do Amazonas` | 33 | Task 14; contrato §1.1 |
| CS-06 | caso 3 · cidade | `interior do Pará` | 16 | Task 14; contrato §1.1 |
| CS-07 | caso 4 · cidade | `São Paulo` | 9 | Task 14; contrato §1.1 |

## 2. Controles, HUD e dicas (`src/main.c`)

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| CT-01 | título da cena como jogar (HW-00, y 16) | `Como jogar` | 10 | #201; o painel saiu do menu em 28/11 (MN-05), fica o título da cena |
| CT-02 | — | `Movimentação` | — | #201; saiu do menu em 28/11 (MN-05): o conteúdo foi para a cena como jogar (HW-01 a HW-04) |
| CT-03 | — | `setas ou WASD mover · cursor mirar` | — | #201; saiu do menu em 28/11 (MN-05): o conteúdo foi para a cena como jogar (HW-01 a HW-04) |
| CT-04 | — | `Combate` | — | #201; saiu do menu em 28/11 (MN-05): o conteúdo foi para a cena como jogar (HW-01 a HW-04) |
| CT-05 | — | `botão esquerdo atirar · botão direito escanear` | — | #201; saiu do menu em 28/11 (MN-05): o conteúdo foi para a cena como jogar (HW-01 a HW-04) |
| CT-06 | — | `Equipamentos` | — | #201; saiu do menu em 28/11 (MN-05): o conteúdo foi para a cena como jogar (HW-01 a HW-04) |
| CT-07 | — | `1, 2, 3 ou roda: trocar de arma` | — | #201 + #216; saiu do menu em 28/11 (MN-05): o conteúdo foi para a cena como jogar (HW-01 a HW-04) |
| CT-08 | — | `1: Ruptura - age na parede celular` | — | decisão 03/11 (noite); saiu do menu em 28/11 (MN-05): o conteúdo foi para a cena como jogar (HW-01 a HW-04) |
| CT-08b | — | `2: Dissolução - age na camada externa` | — | decisão 03/11 (noite); saiu do menu em 28/11 (MN-05): o conteúdo foi para a cena como jogar (HW-01 a HW-04) |
| CT-09 | — | `Objetivo da missão` | — | #201; saiu do menu em 28/11 (MN-05): o conteúdo foi para a cena como jogar (HW-01 a HW-04) |
| CT-10 | — | `neutralizar as %d bactérias e chegar ao destino` | — | #201; saiu do menu em 28/11 (MN-05): o conteúdo foi para a cena como jogar (HW-01 a HW-04) |
| CT-11 | — | `identificar os %d agentes vale +%d pontos` | — | #201; saiu do menu em 28/11 (MN-05): o conteúdo foi para a cena como jogar (HW-01 a HW-04) |
| CT-11b | — | `bônus de vitais` · `+%d` | — | #218; saiu em 28/11: substituída pela RS-04 |
| RS-04 | resultados, painel de pontos; vitória e game over, painel de números | `bônus pelos vitais` · `+%d` | 18 | redesenho de 28/11; em 30/11 o texto passou a valer para qualquer paciente (casos 2 a 4) |
| CT-11c | HUD, coluna de vida (x 8 a 92) | duas barras de 10 segmentos sem número nem rótulo: linha 0, ícone do Nanobô + bateria da integridade (ciano); linha 1, coração pulsando + ECG dos vitais do paciente (verde ≥ 60, âmbar ≥ 30, vermelho abaixo) | — | #218; #234; redesenho de 28/11 (HD-01) |
| CT-11d | mundo, acima do agente da dica | `[botão direito]: escanear` (some no primeiro scan; volta no tiro num invasor sem leitura) | 23 | #219 |
| CT-11e | — | `conceito` / `enter ou clique para continuar` | — | #222; saíram em 25/11: a caixa do diário (§3.1) tem cabeçalho, contador `n/N` e triângulo |
| CT-11f | caixa do diário, título no cabeçalho (DG-01, DG-02) | `Coloração de Gram` (CC-01) / `Resistência` (CC-02) | 17 / 11 | #222; linhas em §3.1; 03/12: sem Reserva e sem resistência por tratamento incompleto |
| CT-12 | — | `enter ou clique para começar` | — | #201; saiu em 28/11: substituída pela MN-04 |
| MN-04 | menu, rodapé dos botões | `[setas] escolhem · [enter] confirma` | 31 | redesenho de 28/11 (MN-01); substitui a CT-12 |
| CT-13 | menu, rodapé | `[F11] tela cheia` | 14 | #201 |
| QA-01 | leitura do F1, canto de cima à direita, qualquer cena e build | `fps %d · quadro %.1f ms` (`fps 60 · quadro 1.8 ms`) | 22 a 25 | revisão de 27/11: medição da otimização; o resto da leitura de QA continua só no Debug |
| CT-14 | HUD, linha 1, à direita | `ameaças %d/%d · identificados %d/%d` (`ameaças 0/6 · identificados 0/9`); na sala que não conta ameaça (entrada, item, posto, recompensa) fica só `identificados %d/%d` | 31 (até 35) | #199; juntas na mesma linha em 15/11 (#243); o contador de identificados conta só ameaças desde o QA de 01/12 |
| CT-15 | — | `identificados %d/%d` | — | entrou na CT-14 em 15/11 (#243) |
| CT-16 | HUD, linha 1, a partir de x 100 | `pontos %d` + `·` + tempo mm:ss (`pontos 9999 · 99:59`) | 9 (até 19 com o tempo) | #199; #243; desceu para a linha 1 em 28/11 (HD-01) |
| CT-17 | HUD, linha 0 | `pronto` / `recarga` / `travado` / `defesa` | 6 / 7 / 7 / 6 | #199; #215 (trava); #216 (Reserva sem carga); 03/12: `esgotada` saiu com a Reserva |
| CT-18 a CT-21 | — | `Nenhum alvo`, `Aproxime-se de um agente para escanear.`, `botão direito sobre o agente`, `Alvo neutralizado`, `Chegue perto de outro agente.` | — | saíram em 15/11 (#243): sem alvo, a ficha do scanner some; a dica do tutorial no mundo ensina o botão direito |
| CT-22 | scanner, alvo no alcance | `Alvo detectado` | 14 | #199 |
| SC-03 | scanner, alvo no alcance, linha 1 | `[botão direito]: escanear` | 23 | redesenho de 28/11; substitui a CT-23 |
| SC-04 | scanner, alvo no alcance, linha 2 | `cada clique revela uma camada` | 29 | redesenho de 28/11; substitui a CT-24 |
| SC-02 | scanner, 1 camada | `Leitura incompleta` | 18 | redesenho de 28/11; substitui a CT-25 (os marcadores mostram o que falta) |
| SC-05 | scanner, 1 camada, bactéria | `[botão direito] de novo: revela a coloração de Gram` | 49 | redesenho de 28/11; substitui a CT-26 |
| CT-27 | scanner, identificado | `Identificação concluída` | 23 | #199 |
| CT-29 | scanner, cabeçalho | `célula` / `bactéria` | 6 / 7 | #199 |
| CT-30 | — | `resumo da fase` | — | #202; saiu em 28/11: substituída pela RS-02 |
| CT-31 | resultados e game over (`pontos`) | `pontos` | 6 | #202; o segundo rótulo (`ameaças neutralizadas`, 21) foi trocado pela RS-03 em 28/11: nos resultados na Task 8 e na vitória e no game over na Task 9 |
| RS-03 | resultados, painel principal; vitória e game over, painel de números | `ameaças eliminadas` | 18 | redesenho de 28/11; substitui a CT-31b nas três telas; casa com a RR-09 e a OB-04 |
| CT-32 | vitória, painel da esquerda; resultados, painel de pontos | `agentes identificados` / `bônus de identificação` | 21 / 22 | #202; no game over a linha de identificados virou a CT-32b no QA de 01/12 |
| CT-32b | resultados, coluna da nota; game over, painel de números | `ameaças lidas %d/%d` / `ameaças identificadas` | até 18 / 21 | QA de 01/12: o mesmo par do HUD, contando só ameaças do órgão (sem as células) |
| CT-33 | resultados | `não obtido` | 10 | #202 |
| CT-34 | resultados | `[enter] também continua` | 21 | #202 |
| CT-35 | vitória | `Vitória` | 7 | #202 |
| CT-36 | HUD, linha 0, à direita | `<wR:Ruptura> · parede` / `<wD:Dissolução> · membrana` | 16 / 21 | decisão 03/11 (noite); #216; a arma com o alvo dela em 15/11 (#243); 03/12: a variante da Reserva saiu |
| CT-36b | HUD, linha 0, Fase 2 | `<wN:Neutralização> · vírus livre` / `<wT:Ataque T> · célula infectada` | 27 / 27 | #88; #243 |
| CT-36c | HUD, linha 0, Fase 3 | `<wF:Perfuração> · antifúngico` | 24 | #230 |
| CT-37 | resultados, título do painel do relatório | `O que anotei` | 12 | #202, build de 04/11; voz do Nanobô desde 26/11; encurtado em 30/11 com o painel novo |
| CT-36d | HUD, linha 0, item do órgão (sangue) | `<wR:Bisturi> · corta amarras` | 23 | task 6; spec 6.1 |
| CT-36e | HUD, linha 0, item do órgão (intestino) | `<wN:Espectro estreito> · Gram+` | 25 | task 6; spec 6.1 |
| CT-36f | HUD, linha 0, arma do caso 2 | `<wS:Esquizonticida> · dentro da hemácia` | 35 | task 6; spec 6.1 |
| CT-36g | HUD, linha 0, item do órgão (malária) | `<wS:Cura radical> · hipnozoíto` | 25 | task 6; spec 6.1 |
| CT-36h | HUD, linha 0, arma do caso 3 | `<wS:Tripanocida> · tripomastigota` | 29 | task 6; spec 6.1 |
| CT-36i | HUD, linha 0, item do órgão (tuberculose) | `<wS:Tratamento combinado> · bacilo de Koch` | 37 | task 6; spec 6.1 |
| CT-36j | HUD, linha 0, à direita, na luta do chefe | `%s · %s`: a arma da CT-36 a CT-36i com o nome do chefe (`Tripanocida` + `Chagoma de inoculação`) | 7 | fim do card, 02/12; sem o texto da fase, vale o nome do chefe |
| CT-47 | HUD, linha 0, a partir de x 200, com combo acima de 1 | `combo x%d` (`combo x4`) | 8 | task 6; spec 4.4 |
| CT-48 | HUD, linha 1, depois do tempo; tampa `[Q]` em ciano apagada sem carga, seguida do disco e de `pulso %d` | `pulso %d` (`pulso 1`) | 7 | task 6; spec 6.2; raia ui1, 02/12: a tecla do Pulso virou tampa do kit |
| CT-38 a CT-41 | — | contadores e frase de revisão do painel de 04/11 | — | saíram com o relatório por objetivo (#210, #223); os textos atuais são as RR-01 a RR-10 da §2.2 |
| CT-42 | — | `neutralize os vírus e vá ao destino` | — | Fase 2 mínima (04/11); encurtada em 15/11 (#243); saiu do HUD em 28/11 (HD-01): vira uma variante do aviso de objetivo OB-01 |
| CT-42b | — | `elimine os fungos e vá ao destino` | — | #227; saiu do HUD em 28/11 (HD-01): vira uma variante do aviso de objetivo OB-01 |
| SC-06 | scanner, camada 1, vírus, célula e fungo | `[botão direito] de novo: conclui a leitura` | 40 | redesenho de 28/11; substitui a CT-43 |
| SC-11 | scanner, marcador da camada 1 (linha de estado, à direita) | `forma` | 5 | redesenho de 28/11; quadrado 6×6 apagado `UI_SLOT`, aceso `UI_AMBER` |
| SC-12 | scanner, marcador da camada 2, bactéria | `Gram e espécie` | 14 | redesenho de 28/11; aceso `UI_AMBER`, verde com a identificação |
| SC-13 | scanner, marcador da camada 2, vírus, célula e fungo | `estrutura` | 9 | redesenho de 28/11; aceso `UI_AMBER`, verde com a identificação |
| CT-44 | scanner, categoria (só sem leitura; a variante `célula infectada` saiu da linha 0 do cartão em 27/11) | `vírus` / `célula` | 5 / 6 | Fase 2 mínima (04/11); #87 |
| CT-44b | scanner, categoria, fungo (levedura, bolor e esporo pousado) | `fungo` | 5 | #228 |
| CT-45 | resultados, título | `Órgão %d concluído · %s` | até 45 | em 30/11 o número é a ordem jogada e o `%s` é o nome curto do órgão; substitui `Fase %d concluída` |
| CT-46 | vitória / game over | `tempo total` / `recorde` | 11 / 7 | Recorde mínimo (04/11) |
| CT-47 | — | `recorde %d · %s` / `nenhum recorde ainda` | — | Top 10 (#34), 15/11; a linha do menu saiu em 30/11: o recorde passou para o painel RECORDES, por caso |
| CT-48 | menu, subtítulo | `DEFENDA O ORGANISMO` | 19 | varredura de 05/11 |
| CT-49 | — | `interprete as informações do scanner antes de atacar` | — | varredura de 05/11; saiu do menu em 28/11 (MN-05): o conteúdo foi para a cena como jogar (HW-01 a HW-04) |
| CT-50 | — | `neutralize as bactérias e vá ao destino` | — | varredura de 05/11; encurtada em 15/11 (#243); saiu do HUD em 28/11 (HD-01): vira uma variante do aviso de objetivo OB-01 |
| CT-51 | — | `vá ao destino` | — | varredura de 05/11; #243; saiu do HUD em 28/11 (HD-01): vira uma variante do aviso de objetivo OB-01 |
| CT-52 | mundo / marca de destino | `destino` | 7 | varredura de 05/11; saiu no 3.0 (01/12): a saída do órgão é a passagem desenhada, não a marca |
| OB-01 | aviso de objetivo, topo do mundo (Fase 1) | `Objetivo: elimine as bactérias e derrote o {chefe}` | 48 | redesenho de 28/11; substitui a CT-50; `{chefe}` em âmbar; 3.0 (01/12): o órgão termina no chefe |
| OB-02 | aviso de objetivo, topo do mundo (Fase 2) | `Objetivo: elimine os vírus e derrote o {chefe}` | 44 | redesenho de 28/11; substitui a CT-42; `{chefe}` em âmbar; 3.0 (01/12): o órgão termina no chefe |
| OB-03 | aviso de objetivo, topo do mundo (Fase 3) | `Objetivo: elimine os fungos e derrote o {chefe}` | 45 | redesenho de 28/11; substitui a CT-42b; `{chefe}` em âmbar; 3.0 (01/12): o órgão termina no chefe |
| OB-04 | aviso de objetivo, ameaças zeradas e a sala ainda aberta | `Ameaças eliminadas! Siga para a próxima sala` | 44 | 3.0 (01/12): troca o `destino` do 2.x pelo fluxo de salas; também é o texto das fases sem meta própria |
| OB-05 | aviso de objetivo, só sobram resistentes e a Reserva acabou | `Sem {Reserva}: a equipe isola as resistentes (-15 vitais cada)` | 60 | decisão de 27/11 (contenção), D1; 3.0 (01/12): sem `destino`, a isolação é da equipe ao conter a sala; `Reserva` em âmbar; no lugar da OB-04; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| CT-53 | — | `PAUSE` | — | varredura de 05/11; saiu em 28/11: substituída pela PA-01 |
| CT-54 | — | `esc para voltar` | — | varredura de 05/11; saiu em 28/11: substituída pela PA-06 |
| PA-01 | pausa, título (y 62) | `PAUSA` | 5 | redesenho de 28/11; substitui a CT-53. 02/12: painel de 1120x640 (x 80 a 1200, y 40 a 680) |
| PA-02 | pausa, linha da fase (`UI_AMBER`, y 110): o número da ordem jogada e o órgão | `Fase %d · %s` | até 30 | redesenho de 28/11; montada por `snprintf` desde a rota pelo corpo (D8c): `Fase 2 · fungos no pulmão` com o pulmão em 2º |
| PA-02a | o `%s` da PA-02 na fase do sangue | `bactérias no sangue` | 19 | redesenho de 28/11 |
| PA-02b | o `%s` da PA-02 na fase das vias aéreas | `vírus nas vias aéreas` | 21 | redesenho de 28/11 |
| PA-02c | o `%s` da PA-02 na fase do pulmão | `fungos no pulmão` | 16 | redesenho de 28/11 |
| PA-03a | pausa, objetivo da Fase 1, linha 1 (y 400) | `Elimine as bactérias do sangue do Léo e derrote o chefe.` | 56 | redesenho de 28/11; 3.0 (01/12): o órgão termina no chefe |
| PA-03b | pausa, objetivo da Fase 1, linha 2 (y 140) | `<p:Gram+>: <wR:Ruptura>. <r:Gram->: <wD:Dissolução>.` | 34 | redesenho de 28/11; mapeamento de arma do glossário (regra do jogo); 03/12: sem Reserva e sem resistência por tratamento incompleto |
| PA-03c | pausa, objetivo da Fase 1, linha 3 (y 156) | `Leia antes de disparar. Ler todos vale <g:+15 pontos>.` | 50 | redesenho de 28/11; o 15 é o `IDENTIFICATION_BONUS` |
| PA-03d | pausa, objetivo da Fase 2, linha 1 | `Elimine os vírus nas vias aéreas do Léo e derrote o chefe.` | 58 | redesenho de 28/11; 3.0 (01/12): o órgão termina no chefe |
| PA-03e | pausa, objetivo da Fase 2, linha 2 | `Vírus livre: <wN:Neutralização>. Célula infectada: <wT:Ataque T>.` | 55 | redesenho de 28/11 |
| PA-03f | pausa, objetivo da Fase 2, linha 3 | `Leia a célula antes: o <wT:Ataque T> custa vitais do Léo.` | 52 | redesenho de 28/11; `LYSE_VITALS` 5 |
| PA-03g | pausa, objetivo da Fase 3, linha 1 | `Elimine os fungos no pulmão do Léo e derrote o chefe.` | 53 | redesenho de 28/11; 3.0 (01/12): o órgão termina no chefe |
| PA-03h | pausa, objetivo da Fase 3, linha 2 | `Antibiótico não tem alvo no fungo: use a <wF:Perfuração>.` | 52 | redesenho de 28/11 |
| PA-03i | pausa, objetivo da Fase 3, linha 3 | `No bolor, mire na base da colônia, não na hifa.` | 47 | redesenho de 28/11; RT-18 |
| PA-04a | pausa, lembrete de teclas, linha 1 (`UI_DIM`, y 624) | `[WASD] mover · [clique] dispara · [botão direito] lê · [Tab] roda` | 65 | redesenho de 28/11; 02/12: a roda de armas entra no Tab |
| PA-04b | pausa, lembrete de teclas, linha 2 (`UI_DIM`, y 652) | `[X] defesa · [F] item · [Q] troca · [I] inventário · [E] usar` | 61 | 02/12: o item vai para o F, o Q troca, o I abre o inventário e o E interage |
| PA-05 | pausa, segundo botão (x 656, y 492, ao lado do CONTINUAR em x 304; a segunda fileira fica em y 556) | `COMO JOGAR` | 10 | redesenho de 28/11; o mesmo literal da MN-01; de volta do como jogar, o foco cai nele |
| PA-06 | pausa, canto superior direito do painel (y 62, alinhado à direita; QA de 02/12) | `[esc] continua` | 12 | redesenho de 28/11; substitui a CT-54 |
| PA-07 | pausa, legenda do mapa (abaixo do mapa, y 366) | `entrada` · `desafio` · `descanso` · `item` · `recompensa` · `chefe` · `você` | 7 / 7 / 8 / 4 / 10 / 5 / 4 | 02/12: os seis ícones 16x16 da folha `icones_mapa.png` (`draw_pause_legend`); 03/12: a `recompensa` (coluna 5) entra entre o item e o chefe, e os sete se espalham por igual até a borda do painel |
| PA-08 | pausa, título acima da miniatura do mapa (x 112, y 120); o órgão vem de `phase_short_name` | `mapa do órgão · %s` | até 40 | 02/12: substitui o `mapa do órgão` da UI2-10; a linha do mapa usa a miniatura real das salas |
| CT-55 | — | `INICIAR` | — | varredura de 05/11; saiu em 30/11: o botão virou `JOGAR` e abre CASOS |
| CT-56 | pausa/resultados, botão | `CONTINUAR` | 9 | varredura de 05/11 |
| CT-57 | — | `NOVA PARTIDA` | — | varredura de 05/11; saiu em 30/11: a vitória volta ao menu e o game over escolhe o caso ou o menu |
| CT-58 | — | `o paciente recebeu alta: missão cumprida` | — | #244; saiu em 28/11: substituída pela VI-02 |
| VI-02 | vitória, subtítulo centrado (y 76), sobre o quarto de dia (`hospital_vitoria.png` com véu de alfa 150) | `%s %s recebeu alta e vai para casa.`; o artigo vem de cases[].article no início da frase | até 60 | em 30/11 a alta usa `cases[current_case()].patient` e vale para os quatro casos; 02/12: artigo e gênero (`a Ana`); ex.: `O Léo Martins Ferreira recebeu alta e vai para casa.` |
| VI-03 | vitória, linha do Nanobô em ciano, centrada (y 54) | `Anotei tudo o que aprendi. Obrigado por me guiar!` | 49 | redesenho de 28/11 (VI-01), voz do Nanobô por decisão do dono; os painéis desceram 16 px (y 58 → 74) e o botão de 268 para 276 |
| VI-04 | vitória, painel do nome, sob a caixa (y 240), só com a entrada ativa | `até 10 letras · [backspace] apaga` | 31 | redesenho de 28/11 (VI-01); o nome aceita qualquer caractere do Latin-1 |
| CT-59 | vitória, linha de estatística | `pontuação final` | 15 | varredura de 05/11 |
| CT-60 | vitória, rodapé depois do nome | `[enter] volta ao menu` | 20 | varredura de 05/11; atualizado em 30/11 para o fluxo VICTORY → MENU |
| CT-61 | game over, título | `GAME OVER` | 9 | varredura de 05/11 |
| CT-62 | — | `os sinais vitais caíram demais: a equipe retirou o Nanobô` / `o Nanobô foi danificado: a equipe o retirou do corpo` | — | #218; #234; #244; saiu em 28/11: substituída pelas GO-02a e GO-02b |
| GO-02a | game over, causa (y 104), vitais em 0, sobre o quarto em luz baixa (`hospital_gameover.png` com véu de alfa 100) | `Os vitais do paciente caíram demais: a equipe retirou o Nanobô.` | 62 | redesenho de 28/11 (GO-01); em 30/11 deixou de citar o Léo, porque vale para os quatro casos |
| GO-02b | game over, causa (y 52), integridade do Nanobô em 0 | `O Nanobô foi danificado: a equipe o retirou do corpo.` | 53 | redesenho de 28/11 (GO-01); substitui a CT-62b |
| GO-03 | game over, linha fixa (y 136) | `O paciente segue no tratamento convencional do hospital.` | 55 | redesenho de 28/11 (GO-01); em 30/11 deixou de citar o Léo; não há morte |
| GO-04 | game over, linha do Nanobô em ciano (y 84) | `Anotei os meus erros. Vamos tentar de novo?` | 43 | redesenho de 28/11 (GO-01), voz do Nanobô por decisão do dono; o painel desceu 32 px (y 72 → 104), o botão de 204 para 216 e o rodapé de 248 para 260 |
| CT-63 | game over, rodapé | `[enter] também escolhe o caso` | 29 | varredura de 05/11; atualizado em 30/11 para o fluxo GAME OVER → CASES |
| CT-64 | menu, botão | `RECORDES` | 8 | #197 |
| MN-01 | menu, botão de cima à direita (ao lado do INICIAR) / pausa, segundo botão | `COMO JOGAR` | 10 | redesenho de 28/11 (linhas do menu: CT-48, CT-55, MN-01, CT-64, MN-04, CT-47, CT-13); abre a cena como jogar. Substitui o antigo MN-03 |
| CT-65 | painel do Top 10, título | `Top 10` | 6 | #197 |
| CT-66 | painel do Top 10, vazio | `nenhum recorde ainda` / `vença uma partida` | 20 / 17 | #197; a segunda linha saiu em 28/11: substituída pela MN-07 |
| MN-07 | painel do Top 10 aberto pelo RECORDES no menu, vazio (segunda linha; na Vitória o painel vazio mostra só a primeira linha) | `vença um caso para entrar aqui` | 30 | redesenho de 28/11 (MN-06); em 30/11 deixou de citar o Léo, porque o painel tem aba por caso |
| CT-67 | painel do Top 10 no menu, rodapé | `[enter] ou [esc] fecha` | 18 | #197; o painel do Diário sem anotação usa o mesmo rodapé (D8f) |
| DI-01 | — | `DIARIO` | — | D8f, 28/11; saiu em 30/11: o botão virou FICHÁRIO (3.0) |
| DI-02 | painel do diário, título (âmbar) | `Diário` | 6 | D8f |
| DI-03 | painel do diário, sem nenhuma anotação lida (cinza, centrado) | `nenhuma anotação ainda` | 22 | D8f; o rodapé é a CT-67 |
| DI-04 | painel do diário, rodapé com anotações (as teclas em caixinha) | `[setas] escolhem · [enter] abre · [esc] fecha` | 39 | D8f; o clique numa linha também abre e o clique fora do painel fecha |
| DI-05 | caixa de dialogo aberta pelo diário, cabeçalho de anotação; `%s` é o tema DG-01 a DG-09 | `Nanobô · Diário · %s` | até 40 | D8f; o interlúdio mantém o cabeçalho DG-10; sem número, porque a ordem de abertura é a da partida |
| DI-06 | painel do diário, linha do interlúdio IL-02 (vírus em 2º) | `Enquanto isso, no hospital · vírus, fase 2` | 42 | D8f; os quatro interlúdios têm o mesmo cabeçalho (DG-10), então a linha diz o que contam e a ordem em que a fase foi jogada |
| DI-07 | painel do diário, linha do interlúdio IL-03 (fungos em 3º) | `Enquanto isso, no hospital · fungo, fase 3` | 42 | D8f |
| DI-08 | painel do diário, linha do interlúdio IL-04 (vírus em 3º, rota PULMAO) | `Enquanto isso, no hospital · vírus, fase 3` | 42 | D8f |
| DI-09 | painel do diário, linha do interlúdio IL-05 (fungos em 2º, rota PULMAO) | `Enquanto isso, no hospital · fungo, fase 2` | 42 | D8f |
| CT-68 | vitória, entrada de nome | `novo recorde no Top 10!` | 23 | #81 |
| CT-69 | vitória, entrada de nome | `digite seu nome e tecle [enter]` | 29 | #81 |
| CT-70 | vitória, depois do nome | `posição %d no Top 10` | 20 | #81 |
| CT-71 | vitória, fora do Top 10 | `a pontuação não entrou no Top 10` | 32 | #79 |
| CT-72 | vitória, gravação falhou | `não foi possível gravar o recorde` | 33 | #80 |
| CT-73 | nome padrão no ranking | `Jogador` (nome vazio) / `Recorde` (recorde antigo importado) | 7 / 7 | #78, #81 |

**Conferência no QA (#212, desde 15/11).** Na raiz do repositório, rode `python -I ../Nanobo-testes/conferir_textos.py .`. O script cruza todo literal de string de `src/main.c` e `src/gameplay/gameplay.c` com este registro, nos dois sentidos: lista o texto desenhado sem linha aqui e a linha daqui cujo texto saiu do código.
- **Resultado esperado:** `0 literais sem linha no registro, 0 linhas sem texto no codigo`, com código de saída 0.
- **Fica de fora:** o que não é desenhado (mensagens de `_Static_assert`, `printf` de erro, caminhos e o formato do arquivo do ranking) e as linhas de QA sob `#ifdef _DEBUG`. O título `NANOBÔ` é o caso especial da §2.1, um bitmap montado por `make_text_bitmap`.
- **Histórico:** a varredura de 05/11 foi manual e trouxe a CT-48 a CT-63. A de 15/11 tirou a CT-38 a CT-41, que tinham saído do código, e registrou os nomes das bactérias (RT-05c).

### Como jogar (cena `HOWTO`, redesenho de 28/11)

Cena própria, aberta pelo botão COMO JOGAR (MN-01) do menu e da pausa; volta para a cena de origem. Título CT-01 em y 16; painel em y 104 com o título da página em `UI_AMBER` em x 120, o contador à direita (x 616) e até 6 linhas em `UI_TEXT` a partir de x 120, a cada 16 px (limite de 60 caracteres, 480 px). `{termo}` sai em âmbar e `[tecla]` em tampa de tecla (`draw_marked_text`, §2.1). Rodapé centrado em y 336.

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| HW-00a | painel, contador à direita | `%d/%d` (`1/5`) | 3 | redesenho de 28/11; a cena passou a 5 páginas em 30/11 |
| HW-00b | rodapé, páginas 1 a 3 | `[enter], [espaço] ou [clique] avança · [setas] trocam · [esc] volta` | 57 | redesenho de 28/11 |
| HW-00c | rodapé, última página | `[enter], [espaço] ou [clique] volta · [setas] trocam · [esc] volta` | 56 | redesenho de 28/11; a última página passou a ser a 5 em 30/11 |
| HW-01 | página 1, título | `Controles` | 9 | redesenho de 28/11; título novo em 30/11 |
| HW-01a | página 1, linha 1 | `[Setas] ou [WASD]: mover o Nanobô.` | 30 | redesenho de 28/11 |
| HW-01b | página 1, linha 2 | `[Mouse]: mirar. [Clique]: disparar a arma.` | 43 | redesenho de 28/11; 02/12: a página lista E, F, Q, I e Tab |
| HW-01c | página 1, linha 3 | `[Botão direito]: ler o alvo. [X]: defesa.` | 44 | redesenho de 28/11; 02/12: defesa resumida para caber o E |
| HW-01d | página 1, linha 4 | `[E]: pegar item e usar a estação à frente.` | 43 | 02/12: a tecla de interação |
| HW-01e | página 1, linha 5 | `[F]: usar o item. [Q]: trocar o item.` | 39 | 02/12: item no F, troca no Q |
| HW-01f | página 1, linha 6 | `[I]: inventário. [Tab]: roda de armas (1 a 4).` | 50 | 02/12: inventário no I e a roda no Tab |
| HW-01g | página 1, linha 7 | `[Esc]: pausa. [F11]: tela cheia.` | 32 | redesenho de 28/11 |
| HW-02 | página 2, título | `Scanner` | 7 | redesenho de 28/11; título novo em 30/11 |
| HW-02a | página 2, linha 1 | `[Botão direito] num agente: eu leio uma camada por vez.` | 53 | redesenho de 28/11 |
| HW-02b | página 2, linha 2 | `Camada 1: a {forma}. Coco, bacilo, levedura, bolor...` | 51 | redesenho de 28/11; `forma` em âmbar |
| HW-02c | página 2, linha 3 | `Camada 2: a {coloração de Gram} e o nome da espécie.` | 50 | redesenho de 28/11; `coloração de Gram` em âmbar |
| HW-02d | página 2, linha 4 | `A forma não basta: existe coco <p:Gram+> e coco <r:Gram->.` | 50 | redesenho de 28/11 |
| HW-02e | página 2, linha 5 | `Com as duas camadas lidas, o agente está identificado.` | 54 | redesenho de 28/11 |
| HW-02f | página 2, linha 6 | `Identificar todos os agentes da fase vale <g:+15 pontos>.` | 53 | redesenho de 28/11; o 15 é o `IDENTIFICATION_BONUS` |
| HW-03 | página 3, título | `Armas e itens` | 13 | redesenho de 28/11; título novo em 30/11 |
| HW-03a | página 3, linha 1 | `[1], [2] e [3]: armas da fase. [4]: item do órgão.` | 49 | redesenho de 28/11; 02/12: a tecla 4 é sempre o item do órgão |
| HW-03b | página 3, linha 2 | `[roda do mouse]: passa por todas as armas.` | 44 | redesenho de 28/11; 02/12: a roda percorre as armas e os itens |
| HW-03c | página 3, linha 3 | `O item do órgão vem na sala 2 e vale até o fim do caso.` | 54 | 3.0, 30/11 |
| HW-03d | página 3, linha 4 | `Bisturi corta coágulo; Perfuração vence a quitina do fungo.` | 59 | 3.0, 30/11 |
| HW-03e | página 3, linha 5 | `Cada bactéria pede 2 doses da arma certa.` | 41 | redesenho de 28/11; 03/12: sai o prazo de 6 s com a resistência por dose incompleta |
| HW-03f | página 3, linha 6 | `Regra do jogo: as armas se inspiram em remédios reais.` | 54 | redesenho de 28/11 |
| HW-04 | página 4, título | `Salas e puzzles` | 15 | 3.0, 30/11 |
| HW-04a | página 4, linha 1 | `Cada sala ocupa uma tela; a porta abre quando a ameaça cai.` | 56 | 3.0, 30/11 |
| HW-04b | página 4, linha 2 | `Sala de combate trava ao entrar: contenha a infecção.` | 51 | 3.0, 30/11 |
| HW-04c | página 4, linha 3 | `A sala de puzzle só abre a passagem depois de resolvida.` | 53 | 3.0, 30/11 |
| HW-04d | página 4, linha 4 | `O item do órgão fica no pedestal da sala 2.` | 41 | 3.0, 30/11 |
| HW-04e | página 4, linha 5 | `A pausa mostra o minimapa do órgão e as salas visitadas.` | 54 | 3.0, 30/11 |
| HW-04f | página 4, linha 6 | `Perdeu? Tente novamente: recomeça o órgão atual.` | 48 | 3.0, 30/11; 03/12: o CONTINUAR? virou TENTE NOVAMENTE? |
| HW-05 | página 5, título | `Chefes` | 6 | 3.0, 30/11 |
| HW-05a | página 5, linha 1 | `O chefe avisa antes de atacar: veja o clarão e saia.` | 50 | 3.0, 30/11 |
| HW-05b | página 5, linha 2 | `Leia o chefe: sem a primeira camada, o dano cai pela metade.` | 61 | 3.0, 30/11 |
| HW-05c | página 5, linha 3 | `Use a arma do órgão e o item do caso na fraqueza.` | 47 | 3.0, 30/11 |
| HW-05d | página 5, linha 4 | `A barra do chefe fica no alto da tela; ela tem três fases.` | 55 | 3.0, 30/11 |
| HW-05e | página 5, linha 5 | `Bisturi tira a armadura; Perfuração fura a quitina.` | 52 | 3.0, 30/11 |
| HW-05f | página 5, linha 6 | `Chefe derrotado: a passagem do órgão se abre.` | 44 | 3.0, 30/11 |

### Textos do scanner (`src/main.c` + `src/gameplay/gameplay.c`)

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| RT-01 | scanner, camada 1, coco | `forma: coco (esférica)` (sem amostra de cor) | 22 | #214, design 2.0 |
| RT-02 | scanner, camada 1, bacilo | `forma: bacilo (bastão)` (sem amostra de cor) | 22 | #214, design 2.0 |
| SC-08 | scanner, camada 1, célula | `célula do paciente · eucarionte` (sem amostra de cor) | 31 | #214; redesenho de 28/11; texto geral em 30/11 (casos 2 a 4); substitui a RT-03 |
| RT-04 | scanner, camada 2, Gram+ (amostra roxa) | `<p:Gram+> · parede grossa, sem membrana externa · %s` (`... · Streptococcus pyogenes`) | 46 + nome (até 68) | #214, design 2.0 |
| RT-05 | scanner, camada 2, Gram- (amostra rosa) | `<r:Gram-> · parede fina sob membrana externa · %s` (`... · Pseudomonas aeruginosa`) | 43 + nome (até 65) | #214, design 2.0 |
| RT-05c | scanner, camada 2, o `%s` da RT-04 e da RT-05 (`phases[]` em `src/entities/entities.c`) | Gram+: `Staphylococcus aureus` / `Streptococcus pyogenes` / `Clostridium tetani`; Gram-: `Moraxella catarrhalis` / `Escherichia coli` / `Pseudomonas aeruginosa` | 21 / 22 / 18; 21 / 16 / 22 | #214; registrado na #212 |
| RT-05b | scanner, camada 2, célula | `núcleo guarda o DNA · mitocôndrias · não atacar` | 47 | #214, design 2.0 |
| RT-06 | scanner, linha de estado | ` · alvo sob o cursor` (ciano) / ` · última leitura` (apagado) | 20 / 17 | #199, build de 04/11 |
| RT-07 | scanner, camada 2, revisão bactéria (Gram+ e Gram-) | `procarionte · sem núcleo: DNA solto no nucleoide` | 48 | #214, OA1 |
| RT-08b | scanner, camada 2, revisão célula | `eucarionte: tem núcleo, como as células do corpo` | 48 | #214, OA1 |
| RT-08c | scanner, camada 2, revisão fungo (levedura, bolor e esporo) | `eucarionte: fungo, núcleo e parede de quitina` | 45 | revisão de 27/11: o fungo caía na RT-08b, que o chama de célula do corpo |
| RT-09 | scanner, camada 1, vírus livre | `vírus livre · deriva no muco` | 28 | #87 |
| SC-09 | scanner, camada 2, vírus livre | `acelular: sem parede, ribossomos nem metabolismo próprios` | 57 | #87 (OA6); redesenho de 28/11 (decisão 6 de 25/11); substitui a RT-10 |
| SC-10 | scanner, camada 2, revisão, vírus livre | `só se multiplica dentro de uma célula` | 37 | #87; redesenho de 28/11; texto geral em 30/11 (casos 2 a 4); substitui a RT-11 |
| RT-12 | scanner, camada 1, célula infectada | `célula infectada · vírus lisogênico · %d s` (`... · 10 s`) / `célula infectada · eclipse: vai romper` | 42 / 38 | #87 |
| RT-13 | scanner, camada 2, célula infectada | `lisogênico · %d s · o vírus espera dentro da célula` / `eclipse · o vírus fez cópias dentro da célula` | 51 / 45 | #87 (OA7) |
| RT-14 | scanner, camada 2, revisão, célula infectada | `no lítico a célula se rompe e solta novos vírus` | 47 | #87 |
| RT-15 | scanner, camada 1, levedura (sem amostra de cor) | `forma: levedura (arredondada, brota)` | 36 | #228 |
| RT-16 | scanner, camada 2, levedura e esporo pousado (sem amostra de cor) | `eucarionte · parede de quitina · membrana com ergosterol` | 56 | #228; esporo na #229 |
| RT-17 | scanner, camada 1, colônia de bolor (sem amostra de cor) | `forma: bolor (filamentos)` | 25 | #229 |
| RT-18 | scanner, camada 2, colônia de bolor (sem amostra de cor) | `eucarionte · parede de quitina · corte a base da colônia` | 56 | #229 |
| RT-19 | scanner, camada 1, esporo pousado (sem amostra de cor) | `esporo de bolor · vai germinar` | 30 | #229 |

> **Escala desde 27/11:** a tela lógica passou a 1280×720 e a fonte embutida é desenhada em 2×, então cada caractere ocupa 16 px de tela. As medidas em px desta seção estão na escala de 640×360 (multiplique por 2 para o código atual); as contagens de caracteres e os limites por linha não mudam.

**Limite:** a fonte embutida é de **8 px por caractere** (medido com `al_get_text_width`, não estimado) e a área útil da ficha do scanner é de 588 px, a partir de `text_x = 36`. Desde 15/11 (#243), o HUD tem duas linhas, com estas folgas no pior caso:
- **linha 0:** sobram 20 px entre o tempo e a arma (`Neutralização · vírus livre`, `recarga`, pontos de 3 dígitos);
- **linha 1:** sobram 32 px entre o objetivo da Fase 1 e os contadores com 2 dígitos.
 A linha mais longa desenhada na fase é a RT-04 com *Streptococcus pyogenes*: **68 caracteres** (544 px) mais a amostra de 12 px, 556 px no total (medido em 13/11, #214). A mais longa do briefing tem 54 (432 px, dentro dos 548 px do painel) e a dos resultados, 36 (288 px). Nenhuma passa da área do painel em 640×360. A RT-08 (revisão Gram- separada) saiu em 13/11: Gram+ e Gram- compartilham a RT-07, porque a revisão agora fala do procarionte, não do grupo.

### Selos do protocolo (aviso de objetivo e Resultados, D3)

Três selos por fase, na ordem `k = 0, 1, 2` do `seal_achieved(k)` (`src/gameplay/gameplay.c`). Os rótulos moram só no `seal_label(k)` de `src/ui/ui_kit.c`, lido pelo aviso de objetivo (`src/render/world.c`) e pelos Resultados (`src/ui/screens.c`). O aviso das OB-01 a OB-03 ganha a PR-10 como segunda linha em `UI_DIM`; a placa passa de 32 para 56 px e as duas linhas ficam centradas. A mais longa, a da Fase 2, tem 77 caracteres (1232 px), 1264 px com o `UI_PAD` dos dois lados, dentro dos 1280 px. Nos Resultados, o painel PR-11 fica em x 856 a 1216, y 416 a 620, com uma linha por selo a cada 26 px a partir de y 466; a maior linha tem 36 caracteres (576 px) e cabe nos 336 px do painel. O protocolo opcional saiu no 3.0; os selos ficam.

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| PR-01 | selo 0, fase com bactéria (`wrong_decisions == 0`) | `nenhum erro de arma` | 19 | decisão de 27/11 (contenção), D3; selos novos de 03/12 (decisão do dono 5) |
| PR-02 | selo 1, fase com bactéria | `nenhuma célula perdida` | 22 | decisão de 27/11 (contenção), D3 |
| PR-03 | selo 2, fase com bactéria (`unread_hits == 0`) | `tudo lido antes do tiro` | 23 | decisão de 27/11 (contenção), D3; selos novos de 03/12 (decisão do dono 5): o tiro do jogador numa ameaça com menos de 2 camadas lidas quebra o selo |
| PR-04 | selo 0, fase de vírus | `nenhuma célula rompida` | 22 | decisão de 27/11 (contenção), D3 |
| PR-05 | selo 1, fase de vírus | `anticorpo só em vírus` | 21 | decisão de 27/11 (contenção), D3 |
| PR-06 | selo 2, fase de vírus | `sem nova infecção` | 17 | decisão de 27/11 (contenção), D3; trocado em 28/11: era `vitais 70+`, que já nascia perdido para quem chegava à Fase 2 com menos de 70 |
| PR-07 | selo 0, fase de fungos | `só <wF:Perfuração> no fungo` | 22 | decisão de 27/11 (contenção), D3; `Perfuração` na cor da arma |
| PR-08 | selo 1, fase de fungos | `bolor sem esporos` | 17 | decisão de 27/11 (contenção), D3 |
| PR-09 | selo 2, fase de fungos | `células intactas` | 16 | decisão de 27/11 (contenção), D3 |
| PR-10 | aviso de objetivo, segunda linha das OB-01 a OB-03 (`UI_DIM`) | `Protocolo: %s · %s · %s`, com os três rótulos da fase (prefixo `Protocolo: `, 11) | 69 / 77 / 72 (Fases 1, 2 e 3) | decisão de 27/11 (contenção), D3 |
| PR-11 | Resultados, título do painel (`UI_AMBER`, y 432) | `Selos da fase` | 13 | decisão de 27/11 (contenção), D3; em 30/11 o protocolo opcional saiu e o painel passou a mostrar só os selos |
| PR-12 | Resultados, selo cumprido | `%s: <g:cumprido>` | — | decisão de 27/11 (contenção), D3; saiu em 30/11: os Resultados mostram a contagem de selos, e os nomes ficam no aviso de objetivo |
| PR-13 | Resultados, selo não cumprido | `%s: <x:não cumprido>` | — | decisão de 27/11 (contenção), D3; saiu em 30/11 junto com a PR-12 |

## 2.1 Regra de tipografia (medida em 03/11/2026)

**Maiúscula acentuada desenha (fonte própria, 30/11, Nanobô 3.0).** A fonte embutida do Allegro devolvia glifo errado para `Í`, `Ç`, `Ã`, `Ó` maiúsculos (`FASE 1 CONCLUÍDA` saía `CONCLU f DA`). Desde 30/11 a interface usa a fonte de bitmap `assets/fonts/nanobo_fonte.png`, feita à mão por `../Nanobo-testes/gerar_fonte.py`: os glifos de `32` a `126` e de `160` a `255` (Latin-1 inteiro, `À` a `Ý` e `à` a `ÿ` incluídos), 12 linhas de altura (maiúscula na 3 a 9, acento nas linhas 0 a 2, cedilha e descendentes nas 10 e 11), **largura proporcional** e 1 px de espaçamento, desenhada em 2×. `ê` e `ô` deixaram de ficar apertados: o circunflexo tem 3 px de largura e uma linha livre antes da letra. A fonte embutida só sobrou na leitura do F1 e no bitmap do título `NANOBÔ`.

**Largura em pixels, não em caracteres (30/11).** Cada glifo tem a sua largura (de 1 a 6 px na fonte, de 2 a 12 px na tela), então **o orçamento de uma linha é medido em pixels com `ui_text_width`**, nunca por contagem de caracteres. As colunas «Caracteres» das tabelas continuam como referência de tamanho; os limites antigos de «8 px por caractere» (16 px na tela) são teto conservador: a média da fonte nova é de 5 a 6 px por caractere (10 a 12 na tela). A caixa de texto do jogo continua de 8 linhas (`ui_line_height()` = 16 px na tela): `ui_text` sobe o desenho 3 linhas, para a maiúscula cair onde caía com a fonte embutida, e o acento das maiúsculas invade a linha de cima.

Regras que valem para todo texto novo:

- Títulos e rótulos em **caixa de frase** (`Fase 1 concluída`, `Objetivo da missão`, `Identificação concluída`).
- Caixa alta pode ter acento (`PULMÃO`, `VIAS AÉREAS`, `DIÁRIO`), desde que o glifo conste do Latin-1 (30/11). Prefira a caixa de frase para títulos e rótulos longos.
- Maiúscula acentuada é permitida em todo texto novo. `NANOBÔ` continua desenhado em bitmap ampliado 3×, a partir da fonte embutida.
- **Tecla em caixinha (27/11, decisão do dono):** o nome de tecla ou botão vem entre colchetes (`[enter]`, `[botão direito]`) e é desenhado como tampa de tecla: nome em `UI_KEY` numa caixa de 14 px de altura com borda `UI_KEY` e fundo `UI_INK`, 3 px de folga de cada lado. Os colchetes não aparecem nem contam nos caracteres (como as chaves do `{termo}`), mas cada tecla soma **+6 px** à largura da linha (`marked_text_width`). Só nomes de tecla/botão levam colchetes, nunca verbos.
- **Cor por marca (27/11, decisão do dono):** `<c:texto>` pinta só o trecho entre `<c:` e `>` com a cor do código, no alfa da cor base (como o `{termo}`); as marcas não aparecem nem contam nos caracteres nem na largura, e não se aninham (nada de marca dentro de `{termo}` ou de outra marca). Mesmo parser do `{termo}` e da `[tecla]` (`draw_dialog_line`, `draw_marked_text`, `draw_marked_text_aligned`, `marked_text_width`, `dialog_visible_chars`). Códigos:

  | Código | Uso | Cor |
  |---|---|---|
  | `p` | `Gram+` | `UI_PURPLE` (roxo do cristal violeta) |
  | `r` | `Gram-` | `UI_PINK` (rosa da safranina) |
  | `g` | ganho: `+N pontos`, `eliminada` como resultado da ação | `UI_GREEN` |
  | `x` | perda: `-N vitais`, `-N de integridade`, `resistente`/`resistiram` como consequência, `errei`, `feriu`, `destruída` | `UI_RED` |
  | `wR` `wD` `wS` | Ruptura, Dissolução e as armas âmbar (Esquizonticida, Cura radical, Tripanocida, Tratamento combinado; a Reserva saiu em 03/12) | `laser_color()`: `UI_PURPLE`, `UI_PINK`, `UI_AMBER` |
  | `wN` `wT` `wF` | Neutralização, Ataque T, Perfuração | `laser_color()`: `UI_CYAN`, `UI_GREEN`, `UI_WARM` |

  A arma sai na mesma cor da mira e do tiro. Ex.: `<p:Gram+>: <wR:Ruptura>.`, `anticorpos prenderam o vírus: <g:+10 pontos>`.
- Antes de commitar texto novo, rodar `python -c "print([c for c in 'TEXTO' if ord(c) > 0xFF])"` (codepoint fora de Latin-1 vira `^` na tela).

## 2.2 Relatório da fase (resultados, #210 e #223)

Desde 26/11 o painel se chama `O que anotei nesta fase` (23 caracteres) e as linhas falam na voz do Nanobô, em primeira pessoa (aprovadas pelo dono em 26/11). Desde 14/11 (#223), o painel fala em linguagem de jogador, sem os códigos internos "OA1:" a "OA4:". São cinco linhas de 14 px, uma por conteúdo, com os números da partida (`MatchProgress`), geradas por `results_report_line` em `src/main.c`. A maior linha tem 42 caracteres (336 px, com contadores de dois dígitos) e cabe nos 344 px do painel (43 caracteres); a da Fase 2, `Ataque T: %d células contidas a tempo`, tem 38 com dois dígitos (304 px). As mensagens OA-01 a OA-04 da #210 saíram do código.

| ID | Linha | Texto | Caracteres | Contador |
|---|---|---|---:|---|
| RR-01 | 1, fase com bactéria | `li %d <p:Gram+> e %d <r:Gram-> até a coloração` | 37 | `scans_gram_positive`, `scans_gram_negative` |
| RR-02 | 2, fase com bactéria | `tratei %d bactérias até o fim` | 28 | `treatments_completed`; 03/12: a parte das resistentes saiu |
| RR-03 | 3, fase com bactéria | `não errei nenhum antibiótico` / `<x:errei %d antibióticos> (%d pela forma)` | 28 / 37 | `wrong_decisions`, `shape_guesses` |
| RR-04 | 4, fase com bactéria | `li cada ameaça antes do tiro` / `<x:%d tiros sem leitura completa>` | 28 / 28 | `unread_hits` (selo PR-03); 03/12: no lugar da linha da Reserva e do isolamento |
| RR-05 | 5, fase com bactéria | `acertei %d células do paciente por engano` | 40 | `cell_attacks`; em 30/11 deixou de citar o Léo |
| RR-06 | 1, fase de vírus | `prendi %d vírus livres com anticorpos` | 36 | `viruses_neutralized` (#88) |
| RR-07 | 2, fase de vírus | `<wT:Ataque T>: contive %d células a tempo` | 35 | `cells_lysed` (#88) |
| RR-08 | 3, fase de vírus | `%d células romperam no ciclo lítico` | 35 | `cells_burst` (#86) |
| RR-09 | 4, fase de vírus | `eliminei %d de %d ameaças` | 24 | ameaças da fase, com os vírus da rajada |
| RR-10 | 5, fase de vírus | `anotei: vírus sem parede nem ribossomos` | 39 | — (OA6) |
| RR-11 | 1, fase de fungos | `eliminei %d leveduras` | 21 | `yeasts_eliminated` (#232) |
| RR-12 | 2, fase de fungos | `eliminei %d colônias (com as germinadas)` | 40 | `molds_eliminated`; a colônia que germinou de esporo conta (#232) |
| RR-13 | 3, fase de fungos | `gastei %d tiros de antibiótico em fungo` | 39 | `antibiotic_on_fungus`: tiro em levedura, colônia, hifa ou esporo (#232) |
| RR-14 | 4, fase de fungos | `esporos pela defesa fraca do paciente: %d` / com o esporo da espera da rota `esporos: %d pela defesa fraca, +%d da espera` | 41 / 42 | a carga da abertura sem a espera, `spore_load_current() - spore_wait_current()` (#231, #232); a variante sai quando o pulmão ficou por último numa rota escolhida (D8c); em 30/11 deixou de citar o Léo |
| RR-15 | 5, fase de fungos | `anotei: fungo tem quitina e ergosterol` | 38 | — (frase fixa) |
| RR-16 | 1, órgão dos casos 2 a 4 | `li %d de %d ameaças do órgão` | 28 | `identified_threats()`, `identification_threat_goal()`; 02/12 |
| RR-17 | 2, órgão dos casos 2 a 4 | `errei a arma %d vezes` | 20 | `wrong_decisions`; 02/12 |
| RR-18 | 3, órgão dos casos 2 a 4 | `perdi %d células do paciente` | 27 | `cells_lost`; 02/12 |
| RR-19 | 4, malária (sangue e fígado) | `hipnozoítos ainda no fígado: %d` | 30 | `hypnozoites_left()`; a recaída do chefe; 02/12 |
| RR-20 | 5, malária (sangue e fígado) | `gametócitos escaparam: %d` | 25 | `gametocytes_escaped`; 02/12 |
| RR-21 | 4, Chagas (porta de entrada e sangue) | `ninhos estouraram no músculo: %d` | 32 | `cells_burst`; 02/12 |
| RR-22 | 5, Chagas (porta de entrada e sangue) | `acertei %d células do paciente por engano` | 40 | `cell_attacks`; mesma RR-05; 02/12 |
| RR-23 | 4, TB (pulmão e linfonodo) | `tratei %d bacilos até o fim` | 26 | `treatments_completed`; 03/12: no lugar das cargas da Reserva |
| RR-24 | 5, TB (pulmão e linfonodo) | `MDR: %d tratados` | 15 | `mdr_treated`; 03/12: o MDR não fica mais resistente no meio da série |

**Leitura dos contadores:** um tratamento completo é uma bactéria eliminada com as duas doses do antibiótico certo; a dose dada não vence (03/12). `unread_hits` conta o tiro do jogador que acertou uma ameaça com menos de 2 camadas lidas (03/12). `shape_guesses` conta o antibiótico errado dado depois de ler só a forma (FB-05).

**Regra de tipografia:** seguir a seção 2.1. Utilizar hífen ASCII em `Gram-`; maiúsculas acentuadas são permitidas desde 30/11.

**Fonte:** Issue #210 — Resumo por objetivo na tela de Resultados (RF-07).

## 3. Nanobô 2.0 — rascunhos (13/11/2026)

> **Rascunhos, ainda não estão no código.** Regras em `ensino-e-aprendizagem.md` (§"Nanobô 2.0"). Os cards têm 3 linhas de até 70 caracteres (contagem abaixo, feita com Python). Os textos de HUD e ficha seguem a regra da seção 2.1: a fonte embutida foi mantida em 15/11. Os IDs `CC-` são cards de conceito, `FB2-` são feedback do 2.0 e `FE-` são armas.

### 3.1 Cards de conceito

> **Caixa de diálogo desde 25/11 (diário):** cada card é uma entrada do Diário do Nanobô (ou um interlúdio), desenhada na caixa da faixa de baixo (x = 16 a 624, y = 264 a 352) com retrato 48×48, cabeçalho e até 3 linhas por página, de 1 a 4 páginas. As linhas começam em x = 80 e vão até x = 616: **67 caracteres** (536 px), com a mesma largura nas entradas sem retrato. O termo-chave de cada página vem entre chaves (`{termo}`), sai em âmbar e **não conta** nos caracteres; o `conferir_textos.py` tira as chaves antes de comparar. O texto aparece a 40 caracteres/s; o rodapé mostra `n/N`, um triângulo piscando com a página completa e `fechar` na última. Os títulos de antes viraram parte do cabeçalho (DG-01 a DG-09); textos provisórios até a aprovação do dono.
>
> **No código desde 14/11 (#222):** CC-01 abre na primeira leitura completa de bactéria e CC-02 abria na primeira bactéria resistente (sem gatilho desde 03/12, quando a resistência por tratamento incompleto saiu). Cada card aparece uma vez por partida, sobre a fase parada, com as linhas desenhadas a partir de x = 56 num painel de 576 px; a maior (CC-02a, 66 caracteres) ocupa 528 px. CC-05 e CC-06 estão no código desde 25/11 (#232): CC-05 abre ao entrar na Fase 3 e CC-06 na 1ª leitura completa de fungo ou no 1º antibiótico num fungo, o que vier primeiro.
>
> **Rota pelo corpo (28/11, D8c):** a IL-02 e a IL-03 valem para a ordem de hoje (vias aéreas em 2º, pulmão em 3º). Com o pulmão escolhido em 2º, a fase de fungos abre com a IL-05 (`CARD_INTERLUDE_3_EARLY`) e a de vírus, em 3º, com a IL-04 (`CARD_INTERLUDE_2_LATE`). Os dois cards novos ficam no fim do enum (11 e 12), para os números do diário não mudarem; na fila, todo interlúdio passa na frente das anotações e nenhum leva número.
>
> **Fase 2 no código desde 14/11 (#87, #88):** CC-03 abre na primeira leitura de um vírus livre, no primeiro vírus preso pelos anticorpos ou no primeiro antibiótico num vírus. CC-04 abre na primeira leitura de uma célula infectada ou na primeira célula que rompe, para quem não leu. Títulos: `Vírus não é célula` (18) e `Lisogênico e lítico` (19).
>
> **Numeração (26/11):** o número da anotação segue a **ordem de descoberta na partida** (a 1ª que abre é a 1, a seguinte a 2, e assim por diante; recomeça em 1 a cada partida; o interlúdio não conta e a abertura é a Anotação 0). Os números nas linhas CC abaixo são só a ordem usual de uma partida; no jogo o número vem de `card_note_number()` e o cabeçalho é o DG-13. CC-01 ganhou a página 2 (jogo simplifica: todas as bactérias juntas no sangue; armas inspiradas em antibióticos reais) e CC-04 a página 3 (lisogênico e lítico foram descritos em bacteriófagos; aqui são comparação), em 26/11.
>
> **Textos aprovados (26/11):** as linhas abaixo são o inventário revisado pelo dono, linha a linha, com as fontes de cada conceito em `conteudo-biologico.md`. Dois ajustes da revisão: a Anotação 0 troca o entusiasmo pela missão (AB-06b) e o CC-07a diz `me atacou` no lugar de `deu um bote`.

| ID | Card / quando aparece | Linha | Car. |
|---|---|---|---:|
| CC-01a | Nanobô · Anotação 1 · Coloração de Gram · 1ª leitura completa de bactéria · página 1 de 4 | Li uma bactéria até o fim. A forma não basta: | 45 |
| CC-01b |  | existe coco <p:Gram+> e coco <r:Gram->. Quem mostra o grupo | 51 |
| CC-01c |  | é a {coloração de Gram}, um corante de laboratório. | 49 |
| CC-01d | página 2 de 4 | O corante roxo fica preso ou sai conforme a parede. | 51 |
| CC-01e |  | <p:Gram+>: parede grossa de {peptidoglicano}, o roxo fica. | 52 |
| CC-01f |  | <r:Gram->: parede fina e membrana externa; perde o roxo, fica rosa. | 63 |
| CC-01g | página 3 de 4 | Anotado: no jogo, todas aparecem juntas no sangue para | 54 |
| CC-01h |  | {simplificar}. A Moraxella vive nas vias respiratórias, | 53 |
| CC-01i |  | e o Clostridium tetani entra por ferimentos. | 44 |
| CC-01j | página 4 de 4 | Minhas armas são {regra do jogo}, inspiradas em antibióticos | 58 |
| CC-01k |  | reais, como a penicilina. Na vida real há exceções: | 51 |
| CC-01l |  | muitas cepas de S. aureus resistem à penicilina. | 48 |
| CC-02a | Nanobô · Anotação 2 · Resistência · sem gatilho desde 03/12 (só aparece no diário de quem já a tinha) · página 1 de 3 | Anotado! Uma bactéria pode {resistir} ao antibiótico: | 51 |
| CC-02b |  | o mesmo remédio não age mais nela | 33 |
| CC-02c |  | nem nas filhas dela. | 20 |
| CC-02d | página 2 de 3 | Regra do jogo: duas doses do antibiótico certo. | 47 |
| CC-02e |  | Na vida real, um tratamento mal feito faz {seleção}: | 50 |
| CC-02f |  | morrem as sensíveis e sobram as que já resistiam. | 49 |
| CC-02g | página 3 de 3 | As sobreviventes se multiplicam e passam a resistência | 54 |
| CC-02h |  | para as filhas. Com antibiótico de verdade, a regra é: | 54 |
| CC-02i |  | {siga a prescrição até o fim}. | 28 |
| CC-03a | Nanobô · Anotação 6 · Vírus não é célula · 1ª leitura de vírus ou 1º antibiótico em vírus · página 1 de 4 | Um {vírus}. Ele não é célula: não tem parede, | 43 |
| CC-03b |  | nem metabolismo, nem ribossomos próprios. | 41 |
| CC-03c | página 2 de 4 | Ele só se multiplica {dentro de uma célula}, | 42 |
| CC-03d |  | usando os ribossomos dela. | 26 |
| CC-03e | página 3 de 4 | {Antibiótico} não age nele: não trata gripe nem resfriado. | 56 |
| CC-03f |  | Se gastei um tiro de antibiótico aqui, errei... anotado! | 56 |
| CC-03g | página 4 de 4 | A <wN:Neutralização> leva {anticorpos}: eles se prendem ao vírus | 57 |
| CC-03h |  | livre e o impedem de entrar nas células. | 40 |
| CC-03i |  | No corpo, quem faz anticorpos são os linfócitos B. | 50 |
| CC-04a | Nanobô · Anotação 7 · Lisogênico e lítico · 1ª leitura de célula infectada · página 1 de 4 | Aquela célula do Léo tinha um vírus escondido dentro. | 53 |
| CC-04b |  | {Lisogênico}: o vírus fica na célula sem destruí-la ainda. | 56 |
| CC-04c | página 2 de 4 | {Lítico}: o vírus faz cópias, a célula se rompe | 45 |
| CC-04d |  | e libera vírus novos, que infectam outras células. | 50 |
| CC-04e | página 3 de 4 | O {Ataque T} destrói a célula infectada antes que ela | 51 |
| CC-04f |  | se rompa, como faz o linfócito T no corpo. | 42 |
| CC-04g |  | No jogo, ele custa um pouco dos vitais do Léo. | 46 |
| CC-04h | página 4 de 4 | Anotado: lisogênico e lítico foram descritos em vírus de | 56 |
| CC-04i |  | bactérias, os {bacteriófagos}. Aqui servem de comparação. | 55 |
| CC-04j |  | Em nós, o mais parecido é o vírus da catapora, nos nervos. | 58 |
| CC-05a | Nanobô · Anotação 8 · Organismo enfraquecido · início da Fase 3, depois do IL-03 · página 1 de 3 | Estes {esporos} são de Aspergillus, um bolor comum no ar. | 55 |
| CC-05b |  | A maioria das pessoas respira esporos e não adoece. | 51 |
| CC-05c | página 2 de 3 | Fungos {oportunistas} se instalam com mais facilidade | 51 |
| CC-05d |  | em quem está com a defesa enfraquecida. | 39 |
| CC-05e |  | O risco vem da defesa fraca, não de respirar mais esporos. | 58 |
| CC-05f | página 3 de 3 | O Léo está com a {defesa} fraca. Regra do jogo: aqui, | 51 |
| CC-05g |  | defesa mais fraca aparece como mais esporos no chão. | 52 |
| CC-06a | Nanobô · Anotação 9 · Fungo · 1ª leitura de fungo · página 1 de 4 | Um fungo. Ele tem núcleo, como as células do Léo: | 49 |
| CC-06b |  | é um {eucarionte}, bem diferente de uma bactéria. | 47 |
| CC-06c | página 2 de 4 | A parede dele é de {quitina}, não de peptidoglicano. | 50 |
| CC-06d |  | Antibiótico de bactéria não tem alvo nele. | 42 |
| CC-06e |  | Se gastei antibiótico aqui, errei... anotado! | 45 |
| CC-06f | página 3 de 4 | A membrana dele tem {ergosterol}; a nossa tem colesterol. | 55 |
| CC-06g |  | Essa diferença é o alvo de muitos antifúngicos. | 47 |
| CC-06h | página 4 de 4 | A {Perfuração} se inspira na anfotericina B: ela se prende | 56 |
| CC-06i |  | ao ergosterol e abre poros na membrana do fungo. | 48 |
| CC-06j |  | Esse remédio de verdade também pode fazer mal ao paciente. | 58 |
| CC-07a | Nanobô · Anotação 3 · Flagelo · 1ª investida de um bacilo (14/11; no código desde a #235) · página 1 de 3 | Aquele bacilo veio atrás de mim e me atacou. | 44 |
| CC-07b |  | Ele tem {flagelo}, um chicote que gira e o faz nadar. | 51 |
| CC-07c | página 2 de 3 | O coco não nada sozinho: ele {gruda} no tecido | 44 |
| CC-07d |  | e fica ali, soltando toxinas que ferem as células. | 50 |
| CC-07e | página 3 de 3 | Anotado: na natureza há {exceções}. Aqui, todo bacilo | 51 |
| CC-07f |  | do jogo nada e todo coco gruda. | 31 |
| CC-08a | Nanobô · Anotação 4 · Biofilme · 1º contato do Nanobô com um biofilme (14/11; no código desde a #237) · página 1 de 3 | Fiquei preso numa gosma. Bactérias grudadas fazem | 49 |
| CC-08b |  | uma camada pegajosa: o {biofilme}. | 32 |
| CC-08c | página 2 de 3 | Dentro dele, o antibiótico {age menos}: entra devagar, | 52 |
| CC-08d |  | e as bactérias de dentro funcionam mais devagar. | 48 |
| CC-08e | página 3 de 3 | Regra do jogo: no biofilme a bactéria pede uma {dose} a mais, | 59 |
| CC-08f |  | e eu ando devagar. | 18 |
| CC-09a | Nanobô · Anotação 5 · Endotoxina · 1º contato do Nanobô com uma nuvem (14/11; no código desde a #237) · página 1 de 3 | Ai, aquela nuvem me feriu. Ela veio de uma <r:Gram-> eliminada. | 59 |
| CC-09b |  | A membrana externa da <r:Gram-> guarda uma {toxina}. | 46 |
| CC-09c | página 2 de 3 | Quando a <r:Gram-> morre ou se divide, essa toxina se solta | 55 |
| CC-09d |  | e causa {inflamação} e febre no corpo. | 36 |
| CC-09e | página 3 de 3 | Regra do jogo: a nuvem me fere enquanto dura. | 45 |
| CC-09f |  | Anotado: {sair da nuvem} bem rápido. | 34 |
| IL-02a | Enquanto isso, no hospital · início da Fase 2, antes de qualquer anotação · sem retrato · página 1 de 2 | A infecção no sangue de Léo cedeu. Mas, na enfermaria, | 54 |
| IL-02b |  | ele pegou um {vírus respiratório}. | 32 |
| IL-02c | página 2 de 2 | O Nanobô segue para as {vias aéreas} dele, onde o vírus | 53 |
| IL-02d |  | infecta as células que forram os brônquios. | 43 |
| IL-03a | Enquanto isso, no hospital · início da Fase 3, antes do CC-05 · sem retrato · página 1 de 3 | O vírus foi contido, mas Léo segue com as {defesas} fracas. | 57 |
| IL-03b | página 2 de 3 | {Esporos de bolor}, que estão no ar, | 34 |
| IL-03c |  | chegam ao pulmão dele. | 22 |
| IL-03d | página 3 de 3 | O Nanobô desce até o {pulmão} para agir antes que | 47 |
| IL-03e |  | o fungo se instale. | 19 |
| IL-04a | Enquanto isso, no hospital · início da fase de vírus jogada em 3º (rota PULMAO, D8c), antes de qualquer anotação · sem retrato · página 1 de 2 | O {fungo} foi contido, mas, na enfermaria, Léo pegou um | 53 |
| IL-04b |  | {vírus respiratório}. | 19 |
| IL-04c | página 2 de 2 (o mesmo texto da IL-02c) | O Nanobô segue para as {vias aéreas} dele, onde o vírus | 53 |
| IL-04d |  | infecta as células que forram os brônquios. | 43 |
| IL-05a | Enquanto isso, no hospital · início da fase de fungos jogada em 2º (rota PULMAO, D8c), antes do CC-05 · sem retrato · página 1 de 3 | A infecção no sangue cedeu, mas Léo ficou com as {defesas} fracas. | 64 |
| IL-05b | página 2 de 3 (as páginas 2 e 3 são as da IL-03) | {Esporos de bolor}, que estão no ar, | 34 |
| IL-05c |  | chegam ao pulmão dele. | 22 |
| IL-05d | página 3 de 3 | O Nanobô desce até o {pulmão} para agir antes que | 47 |
| IL-05e |  | o fungo se instale. | 19 |

#### Caixa de diálogo: cabeçalho e rodapé (25/11)

| ID | Onde | Texto | Car. | Nota |
|---|---|---|---:|---|
| DG-01 | tema da anotação, depois de `Nanobô · Anotação N · ` (DG-13) | `Coloração de Gram` | 17 | |
| DG-02 | tema da anotação, depois de `Nanobô · Anotação N · ` (DG-13) | `Resistência` | 11 | 03/12: era `Resistência e Reserva` |
| DG-03 | tema da anotação, depois de `Nanobô · Anotação N · ` (DG-13) | `Flagelo` | 7 | |
| DG-04 | tema da anotação, depois de `Nanobô · Anotação N · ` (DG-13) | `Biofilme` | 8 | |
| DG-05 | tema da anotação, depois de `Nanobô · Anotação N · ` (DG-13) | `Endotoxina` | 10 | |
| DG-06 | tema da anotação, depois de `Nanobô · Anotação N · ` (DG-13) | `Vírus não é célula` | 18 | |
| DG-07 | tema da anotação, depois de `Nanobô · Anotação N · ` (DG-13) | `Lisogênico e lítico` | 19 | |
| DG-08 | tema da anotação, depois de `Nanobô · Anotação N · ` (DG-13) | `Organismo enfraquecido` | 22 | |
| DG-09 | tema da anotação, depois de `Nanobô · Anotação N · ` (DG-13) | `Fungo` | 5 | |
| DG-10 | cabeçalho dos interlúdios IL-02 a IL-05 | `Enquanto isso, no hospital` | 26 | sem retrato |
| DG-11 | rodapé, à direita (x = 616) | `%d/%d` (`1/2`) | 3 | página atual e total |
| DG-12 | rodapé, última página completa, à esquerda do contador | `fechar` | 6 | em `UI_AMBER`, no lugar do triângulo |
| DG-13 | cabeçalho da anotação, x = 80, em `UI_DIM`; `%d` é a ordem em que a anotação abre na partida (1, 2, ...) e `%s` o tema DG-01 a DG-09 | `Nanobô · Anotação %d · %s` | 25 | o interlúdio não leva número (DG-10); a abertura é a Anotação 0 |

### 3.2 Armas (menu "como jogar" e HUD)

| ID | Texto | Fase |
|---|---|---|
| FE-01 | Ruptura · antibiótico de parede: impede a bactéria de montar a parede | 1 |
| FE-02 | Dissolução · antibiótico de membrana: desfaz a membrana externa das Gram- | 1 |
| FE-03 | Reserva · antibiótico de reserva: age na resistente, poucas cargas | 1 (saiu em 03/12) |
| FE-04 | Neutralização · anticorpos: prendem o vírus livre | 2 |
| FE-05 | Ataque T · destrói a célula infectada já lida, como o linfócito T | 2 |
| FE-06 | Perfuração · antifúngico: abre poros na membrana do fungo | 3 |

### 3.3 Feedback do 2.0

| ID | Situação | Texto |
|---|---|---|
| FB2-01 | Tiro na célula do paciente | você feriu uma célula do paciente: ela tem núcleo, não é bactéria |
| FB2-02 | Arma escolhida pela forma, no grupo errado | a forma não define o grupo: veja a coloração |
| FB2-03 | Ruptura numa Gram− | a membrana externa barrou a Ruptura |
| FB2-04 | Dissolução numa Gram+ | a Gram+ não tem membrana externa para a Dissolução |
| FB2-05 | 1ª dose certa | primeira dose: complete o tratamento (no código: FB-01; o "ª" não foi testado na fonte embutida) |
| FB2-06 | Resistência surgiu | tratamento incompleto: resistente à Ruptura (ou à Dissolução) (saiu em 03/12) |
| FB2-07 | Reserva sem carga | Reserva esgotada (saiu em 03/12) |
| FB2-08 | Antibiótico em vírus | antibiótico não age em vírus |
| FB2-09 | Neutralização num lisogênico | o vírus está dentro da célula: use o Ataque T |
| FB2-10 | Eclosão | a célula se rompeu: 3 vírus livres (ciclo lítico) |
| FB2-11 | Antibiótico em fungo | a parede do fungo é de quitina: antibiótico não age |
| FB2-12 | Tiro na ponta da hifa | corte a base da colônia |
| FB2-13 | Bactéria se dividiu | uma bactéria se dividiu em duas |
| FB2-14 | Levedura brotou | a levedura brotou: nasceu outra |

**Narrativa** (abertura, interlúdios, final, game over): rascunhos no [`gdd.md`](gdd.md) §"Nanobô 2.0". Eles entram aqui com ID quando forem desenhados.

## 3.1 Formato das salas de texto (motor, 3.0; não desenhado)

As chaves e os valores aceitos pelo parser de `src/gameplay/level.c` (contrato
§1.2). Não aparecem na tela; entram no registro porque o script de
conferência varre todo literal de `src/` e o formato é contrato.

| ID | Uso | Texto | Caracteres | Origem |
|---|---|---|---|---|
| LV-01 | `tipo:` de sala | `combate` | 7 | contrato §1.2 |
| LV-02 | `tipo:` de sala | `puzzle` | 6 | contrato §1.2 |
| LV-03 | `tipo:` de sala | `item` | 4 | contrato §1.2 |
| LV-04 | `tipo:` de sala | `posto` | 5 | contrato §1.2 |
| LV-05 | `tipo:` de sala | `recompensa` | 10 | contrato §1.2 |
| LV-06 | `tipo:` de sala | `chefe` | 5 | contrato §1.2 |
| LV-07 | `puzzle:` | `zn` | 2 | contrato §1.2 |
| LV-08 | `puzzle:` | `escondidas` | 10 | contrato §1.2 |
| LV-09 | `puzzle:` | `plasmideo` | 9 | contrato §1.2 |
| LV-10 | `puzzle:` | `interceptar` | 11 | contrato §1.2 |
| LV-11 | cabeçalho da sala | `grade` | 5 | contrato §1.2 |
| LV-12 | cabeçalho da sala | `encontros` | 10 | contrato §1.2 |
| LV-13 | cabeçalho da sala | `corrente` | 8 | contrato §1.2 |
| LV-14 | cabeçalho da sala | `puzzle` | 6 | contrato §1.2 |
| LV-15 | cabeçalho da sala | `febre` | 5 | 02/12; ritmo acelerado enquanto houver ameaça viva (`level.c`) |
| LV-16 | cabeçalho da sala | `aviso` | 5 | 02/12; toast mostrado na entrada da sala (`level.c`) |

## 5. Telas do Nanobô 3.0 (30/11/2026, Task 4)

Registro das telas de casos, opções, fichário, continuar e dos textos que passaram a valer para os quatro casos. As teclas aparecem entre colchetes e o script de conferência remove as marcas antes de comparar (`[enter]` vira `enter`, `{termo}` vira `termo`).

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| UI2-01 | cartão de CASOS e ficha, órgãos de cada caso | `sangue · vias aéreas · pulmão · intestino` · `malária` · `doença de Chagas` · `tuberculose` | 43 / 7 / 16 / 11 | 3.0, 30/11; `cases[]` e `case_organ_text` |
| UI2-02 | fichário, aba Armas: nomes das armas novas | `Bisturi` · `Espectro estreito` · `Esquizonticida` · `Cura radical` · `Tripanocida` · `Tratamento combinado` | 7 / 17 / 15 / 12 / 11 / 20 | 3.0, 30/11; 02/12: o Combinado passa ao nome longo; `laser_name` (gameplay.c), o curto `Combinado` (9) só na roda se o longo não couber (`laser_short_name`) |
| UI2-03 | menu, rodapé | `uma partida é um caso, do começo ao fim` · `[setas] trocam o caso · [enter] ou [esc] fecha` | 39 / 51 | 3.0, 30/11 |
| UI2-04 | CASOS, cartões e rodapé | `CASOS` · `escolha o paciente` · `%d anos` · `melhor: %d` · `sem recorde ainda` · `vença os 3 casos` · `[setas] escolhem · [enter] abre a ficha · [esc] volta` · `os casos 1 a 3 estão abertos; o 4 abre com os três vencidos` · `abertura_%s` | 5 / 18 / 8 / 11 / 18 / 16 / 55 / 63 / 11 | 3.0, 30/11; `draw_cases` |
| UI2-05 | OPÇÕES | `OPÇÕES` · `Música` · `Efeitos` · `Tela cheia` · `Tremor de tela` · `Velocidade do texto` · `%d%%` · `ligada` · `desligada` · `reduzido` · `lenta` · `normal` · `rápida` · `setas esquerda e direita ajustam · cima e baixo escolhem · [esc] volta e salva` | 6 / 6 / 7 / 10 / 14 / 19 / 4 / 6 / 9 / 8 / 5 / 6 / 6 / 75 | 3.0, 30/11; `draw_options` |
| UI2-06 | FICHÁRIO | `FICHÁRIO` · `Agentes` · `Conversas` · `???` · `fichário vazio: leia e elimine ameaças` · `espécie ainda não observada` · `leia mais uma camada com o scanner` · `forma` · `grupo e estrutura` · `comportamento` · `clínica e prevenção` · `arma ainda não catalogada: a nota entra com o caso` · `nenhuma conversa ouvida ainda` · `setas: lista · pgup/pgdn: texto · esc volta` · `[setas] trocam aba e lista · [esc] volta` | 8 / 7 / 9 / 3 / 38 / 27 / 34 / 5 / 17 / 13 / 19 / 50 / 29 / 43 / 40 | 3.0, 30/11; `draw_codex`; 02/12: a ficha mostra todas as camadas e a conversa inteira, com rolagem |
| UI2-07 | CONTINUAR? | `TENTE NOVAMENTE?` · `tentativas sem limite` · `tentar de novo recomeça o órgão atual do começo` · `pontos e vitais voltam aos do início do órgão` · `[enter] tenta de novo · [esc] recusa` | 10 / 22 / 62 / 42 / 28 | 3.0, 30/11; `draw_continue` |
| UI2-08 | abertura dos casos 2 a 4 e conversa do hospital | `hospital_%s` · `Paciente: %s, %d anos.` · `Cidade: %s.` · `não informada` · `Órgão em foco: %s.` · `A equipe prepara o {Nanobô} para examinar o foco da infecção.` · `A conversa de abertura apresenta o caso; [enter] segue para o órgão.` | 11 / 21 / 11 / 13 / 17 / 59 / 61 | 3.0, 30/11; `start_opening` e `results_enter` |
| UI2-09 | pausa, nome curto do órgão nos casos novos | `bactérias no intestino` · `malária no sangue` · `tuberculose no pulmão` | 21 / 17 / 22 | 3.0, 30/11; `phase_short_name` |
| UI2-10 | pausa, objetivos genéricos e minimapa | `Elimine as ameaças do órgão e derrote o chefe.` · `Leia antes de disparar e use a arma certa.` · `A sala trava ao entrar com ameaça; contenha a infecção.` · `mapa do órgão` | 46 / 43 / 52 / 13 | 3.0, 30/11; `draw_pause`; 02/12: as linhas de teclas saíram para PA-04a e PA-04b |
| UI2-11 | resultados do órgão | `Órgão %d concluído · %s` · `vitais do paciente: %s (%d) · a seguir: %s` · `vitais do paciente: %s (%d)` · `Pontos do órgão` · `pontos do órgão` · `ameaças eliminadas` · `bônus de sala` · `combo` · `bônus de chefe` · `vitais do paciente` · `bônus pelos vitais` · `bônus de identificação` · `não obtido` · `erros de arma` · `Selos da fase: %d/%d` · `NOTA DO ÓRGÃO` · `tempo do órgão: %02d:%02d` · `tempo, vitais e erros` · `LÉO` · `MALÁRIA` · `CHAGAS` · `TB` · `vença um caso para entrar aqui` · `esporos pela defesa fraca do paciente: %d` · `acertei %d células do paciente por engano` | 25 / 39 / 27 / 16 / 16 / 18 / 13 / 5 / 14 / 18 / 18 / 22 / 10 / 13 / 21 / 13 / 26 / 23 / 3 / 7 / 6 / 2 / 30 / 41 / 40 | 3.0, 30/11; `draw_results` |
| UI2-12 | vitória e game over dos casos | `O %s recebeu alta e vai para casa.` · `[enter] volta ao menu` · `Os vitais do paciente caíram demais: a equipe retirou o Nanobô.` · `O paciente segue no tratamento convencional do hospital.` · `[enter] também escolhe o caso` | 34 / 20 / 62 / 55 / 29 | 3.0, 30/11; `draw_victory` e `draw_game_over` |
| UI2-13 | botões das telas novas | `JOGAR` · `FICHÁRIO` · `OPÇÕES` · `SAIR` · `VOLTAR AO MENU` · `ESCOLHER CASO` · `VOLTAR` · `RECUSAR` | 5 / 8 / 6 / 4 / 14 / 13 / 6 / 7 | 3.0, 30/11; `screen_buttons` |
| UI2-14 | tela de tentar de novo, botão | `TENTE NOVAMENTE` | 15 | 03/12: troca o CONTINUAR quando o Nanobô cai sem completar o órgão |
| UI2-15 | arquivos de opções, progresso e fichário | `NANOBO-OPCOES 1` · `musica` · `efeitos` · `tela_cheia` · `tremor_reduzido` · `texto` · `NANOBO-PROGRESSO 1` · `anotacao_%d` | 15 / 6 / 7 / 10 / 15 / 5 / 18 / 12 | 3.0, 30/11; formato dos arquivos, não desenhado |

## 6. Puzzles da Task 9 (F7a, 30/11/2026)

Registro das falas dos puzzles, do HUD novo e da sobreposição da estação de coloração (`src/gameplay/puzzle.c`, `src/gameplay/gameplay.c`, `src/render/world.c` e `src/ui/hud.c`). A regra é a spec §7; o texto da estação ensina a ordem dos reagentes e o tempo do álcool.

| ID | Onde | Texto | Caracteres | Origem |
|---|---|---|---|---|
| PZ-01 | feedback | `Gram- · leitura da estação: álcool demais · %s` | 46 | Task 9; camada 2 da Gram+ depois do álcool demais; o scanner corrige |
| PZ-02 | feedback | `esquizonticida: a célula infectada saiu sem romper: -5 vitais` | 61 | Task 9; ciclo sincronizado, tratamento entre ciclos |
| PZ-03 | feedback | `o esquizonticida só age na célula infectada` | 43 | Task 9; ciclo sincronizado, célula saudável |
| PZ-04 | feedback | `a coloração certa: Gram+ de novo` | 32 | Task 9; releitura do scanner corrige a estação |
| PZ-05 | feedback | `coloração errada: a sequência recomeça` | 38 | Task 9; estação, reagente fora de ordem |
| PZ-06 | feedback | `Ziehl-Neelsen pronto: os BAAR da sala estão revelados` | 53 | Task 9; estação ZN resolvida |
| PZ-07 | feedback | `álcool demais: as Gram+ da sala vão parecer Gram-` | 49 | Task 9; estação Gram resolvida com álcool demais |
| PZ-08 | feedback | `coloração de Gram pronta: as bactérias da sala estão lidas` | 58 | Task 9; estação Gram resolvida certa |
| PZ-09 | feedback | `célula saudável: o Ataque T custa 15 vitais` | 43 | Task 9; sala das células escondidas, carga em célula saudável |
| PZ-10 | feedback | `pilus cortado: a resistência não passa` | 38 | Task 9; sala do plasmídeo, Bisturi no pilus |
| PZ-11 | feedback | `um ninho se formou na célula do músculo` | 39 | Task 9; sala do interceptar, tripomastigota toca a célula |
| PZ-12 | feedback | `as células infectadas saíram: a passagem abriu` | 46 | Task 9; sala das células escondidas resolvida |
| PZ-13 | feedback | `acabaram as cargas: a sala recomeçou` | 36 | Task 9; sala das células escondidas sem cargas |
| PZ-14 | feedback | `o pilus passou a resistência: as vizinhas pedem 2 doses a mais` | 62 | Task 9; sala do plasmídeo depois de 15 s (6 s até 03/12); 03/12: a vizinha que recebe o plasmídio pede 2 doses a mais (sem a Reserva) |
| PZ-15 | feedback | `a sala está contida: sem resistentes` | 36 | Task 9; sala do plasmídeo resolvida |
| PZ-16 | feedback | `nenhuma célula infectada: o ciclo parou` | 39 | Task 9; ciclo sincronizado resolvido |
| PZ-17 | feedback | `o ciclo rompeu as células juntas` | 32 | Task 9; ciclo sincronizado a cada 8 s |
| PZ-18 | feedback | `a hifa alcançou o vaso: -10 vitais` | 34 | Task 9; sala da corrida da hifa, chegada ao vaso |
| PZ-19 | feedback | `a colônia caiu: a hifa parou` | 28 | Task 9; sala da corrida da hifa resolvida |
| PZ-20 | feedback | `as células do músculo estão livres` | 34 | Task 9; sala do interceptar resolvida |
| PZ-21 | HUD da fase | `CICLO` | 5 | Task 9; rótulo do termômetro do ciclo sincronizado |
| PZ-22 | HUD da fase | `Ataque T: %d cargas` | 19 | Task 9; cargas restantes na sala das células escondidas |
| PZ-23 | HUD da fase | `pilus: %d s` | 11 | Task 9; contagem até a resistência passar no plasmídeo |
| PZ-24 | estação, botão | `Cristal violeta` | 15 | 03/12: o número vem da posição embaralhada (`%d %s`) |
| PZ-25 | estação, botão | `Iodo` | 4 | 03/12: o número vem da posição embaralhada (`%d %s`) |
| PZ-26 | estação, botão | `Álcool (segure)` | 15 | 03/12: o número vem da posição embaralhada (`%d %s`) |
| PZ-27 | estação, botão | `Safranina` | 9 | 03/12: o número vem da posição embaralhada (`%d %s`) |
| PZ-28 | estação, botão | `1 Carbolfucsina` | 15 | Task 9; reagente 1 da coloração de Ziehl-Neelsen |
| PZ-29 | estação, botão | `2 Calor` | 7 | Task 9; reagente 2 da coloração de Ziehl-Neelsen |
| PZ-30 | estação, botão | `3 Álcool-ácido (segure)` | 23 | Task 9; reagente 3 da coloração de Ziehl-Neelsen, segurado |
| PZ-31 | estação, botão | `4 Azul de metileno` | 18 | Task 9; reagente 4 da coloração de Ziehl-Neelsen |
| PZ-32 | estação, título | `Estação de coloração` | 20 | Task 9; título da sobreposição |
| PZ-33 | estação, dica | `siga a ordem dos reagentes` | 26 | Task 9; lembrete da ordem |
| PZ-34 | estação, aviso | `álcool demais: a Gram+ parece Gram-` | 35 | Task 9; aviso de resultado errado |
| PZ-35 | estação, dica | `no álcool-ácido, segure 0,5 a 1,5 s` | 35 | Task 9; tempo do reagente 3 no ZN |
| PZ-36 | estação, dica | `no álcool, segure 0,5 a 1,5 s` | 29 | Task 9; tempo do reagente 3 no Gram |
| PZ-37 | estação, rodapé | `1 a 4 escolhem · E fecha` | 24 | Task 9; teclas da sobreposição |
| PZ-38 | feedback | `o Ataque T está sem cargas nesta sala` | 38 | Task 9, fix round 1; tiro recusado sem gastar a recarga |
| PZ-39 | feedback | `um ninho rompeu: um tripomastigota escapou de novo` | 50 | Task 9, fix round 1; revisado em 02/12: ninho sem tripomastigota livre nao recomeca a sala, o mais antigo rompe e custa 10 vitais |
| PZ-40 | nome do agente no scanner | `Merozoíto` | 9 | Task 9, fix round 1; ameaça solta pelo estouro do ciclo |
| PZ-41 | feedback | `segure o 3 por meio segundo (álcool)` | 37 | raia mapa1, 02/12; toque curto no 3 no Gram: mantém o passo do álcool e ensina a segurar |
| PZ-42 | feedback | `amostras colhidas: leve-as à estação` | 36 | 03/12, antibiograma |
| PZ-43 | feedback | `faltam amostras: leia 2 bactérias da sala` | 41 | 03/12, antibiograma |
| PZ-44 | feedback | `coloração pronta: escolha o disco de halo grande` | 48 | 03/12, antibiograma |
| PZ-45 | feedback | `segure o álcool por meio segundo` | 32 | 03/12, antibiograma |
| PZ-46 | feedback | `halo pequeno: esse remédio não age nessa bactéria` | 49 | 03/12, antibiograma |
| PZ-47 | feedback | `halo grande: esse remédio age; agora a placa 2` | 46 | 03/12, antibiograma |
| PZ-48 | feedback | `sem bactérias para colher: a sala recomeçou` | 43 | 03/12, antibiograma |
| PZ-49 | mundo, contador | `amostras: %d de %d` | 18 | 03/12, antibiograma |
| PZ-50 | estação, título | `Antibiograma` | 12 | 03/12, antibiograma |
| PZ-51 | estação, placa | `placa %d de %d` | 14 | 03/12, antibiograma |
| PZ-52 | estação, botão | `%d %s` | 5 | 03/12, antibiograma |
| PZ-53 | estação, legenda | `halo grande: o remédio age` | 26 | 03/12, antibiograma |
| PZ-54 | estação, rodapé | `1 a 3 escolhem o disco · E fecha` | 32 | 03/12, antibiograma |
| PZ-55 | estação, dica | `a ordem da coloração está no fichário` | 37 | 03/12, antibiograma |
| PZ-56 | fichário, conceito | `Ordem da coloração: cristal violeta, iodo, álcool e safranina. A estação do sangue pede essa sequência.` | 103 | 03/12, antibiograma |
| PZ-57 | fichário, conceito | `A parede grossa da Gram+ prende o roxo do cristal violeta com o iodo. Na Gram-, o álcool tira o roxo e a safranina deixa rosa.` | 126 | 03/12, antibiograma |
| PZ-58 | fichário, conceito | `O passo delicado é o álcool: segure de 0,5 a 1,5 s. Com álcool demais, a Gram+ perde o roxo e parece Gram-.` | 107 | 03/12, antibiograma |
| PZ-59 | fichário, conceito | `No antibiograma, a bactéria cresce na placa com discos de remédio. O halo grande mostra o que age; a escolha real é do médico.` | 126 | 03/12, antibiograma |

O termômetro do ciclo (`CICLO`) e a contagem do pilus (`pilus: %d s`) dividem o canto superior com o contador de cargas; a sobreposição da estação ocupa a faixa do mundo e fecha com [E].

## Textos dos casos 2 a 4 (Task 11, 30/11)

| ID | Uso | Texto | Caracteres | Origem |
|---|---|---|---|---|
| AR-01 | nome do agente no scanner | `Tripomastigota` | 14 | Task 11; casos 2 a 4; ameaça livre de Chagas |
| AR-02 | nome do agente no scanner | `Bacilo de Koch` | 14 | Task 11; casos 2 a 4; bacilo da TB, livre ou escondido |
| AR-03 | scanner, camada 1, hemácia infectada | `hemácia infectada · esquizonte · %d s` | 37 | Task 11; casos 2 a 4; tempo até o estouro do ciclo |
| AR-04 | scanner, camada 1, célula com ninho | `célula do músculo com ninho · %d s` | 34 | Task 11; casos 2 a 4; tempo até o estouro do ninho |
| AR-05 | scanner, camada 1, hipnozoíto | `hipnozoíto dormente · sem relógio` | 33 | Task 11; casos 2 a 4; dormente sem relógio, não trava a sala |
| AR-06 | scanner, camada 1, esquizonte escondido | `esquizonte dentro da hemácia` | 28 | Task 11; casos 2 a 4; parasita escondido na hemácia |
| AR-07 | scanner, camada 1, merozoíto livre | `forma: protozoário · merozoíto` | 30 | Task 11; casos 2 a 4; parasita livre da malária |
| AR-08 | scanner, camada 1, ninho escondido | `ninho de amastigotas na célula do músculo` | 41 | Task 11; casos 2 a 4; parasita escondido no músculo |
| AR-09 | scanner, camada 1, tripomastigota livre | `forma: protozoário · tripomastigota` | 35 | Task 11; casos 2 a 4; parasita livre de Chagas |
| AR-10 | scanner, camada 2, macrófago com bacilo | `macrófago com BAAR no interior: não é saudável` | 46 | Task 11; casos 2 a 4; revelado pelo Ziehl-Neelsen |
| AR-11 | scanner, camada 2, hipnozoíto | `hipnozoíto · dormente no fígado · só a <wR:Cura radical>` | 51 | Task 11; casos 2 a 4; a arma que age no dormente |
| AR-12 | scanner, camada 2, esquizonte | `esquizonte · ciclo no sangue · o esquizonticida age nele` | 56 | Task 11; casos 2 a 4; arma do caso 2 |
| AR-13 | scanner, camada 2, merozoíto | `merozoíto · parasita do sangue · o ciclo estoura a hemácia` | 58 | Task 11; casos 2 a 4; parasita livre da malária |
| AR-14 | scanner, camada 2, ninho | `ninho de amastigotas · a célula do músculo se rompe` | 51 | Task 11; casos 2 a 4; parasita escondido de Chagas |
| AR-15 | scanner, camada 2, tripomastigota | `tripomastigota · não se divide no sangue` | 40 | Task 11; casos 2 a 4; precisão de Chagas |
| AR-16 | scanner, camada 2, micobacteria antes do Ziehl | `Gram inconclusivo · cora mal pelo Gram` | 38 | Task 11; casos 2 a 4; TB é BAAR, não Gram- |
| AR-17 | scanner, camada 2, micobacteria depois do Ziehl | `BAAR · álcool-ácido-resistente · %s` | 35 | Task 11; casos 2 a 4; nome do bacilo |
| AR-18 | scanner, camada 2, hemácia infectada | `esquizonte no sangue · o ciclo rompe a hemácia` | 46 | Task 11; casos 2 a 4; aviso do ciclo |
| AR-19 | scanner, camada 2, célula com ninho | `ninho de amastigotas · o Ataque T destrói a célula` | 50 | Task 11; casos 2 a 4; arma do caso 3 |
| AR-20 | scanner, motivo da camada 2, micobacteria | `procarionte · BAAR: parede com ácidos micólicos` | 47 | Task 11; casos 2 a 4; precisão de TB |
| AR-21 | scanner, motivo da camada 2, hipnozoíto | `eucarionte · dormente no fígado: a recaída da malária` | 53 | Task 11; casos 2 a 4; consequência de não tratar |
| AR-22 | scanner, motivo da camada 2, merozoíto | `eucarionte · parasita do sangue, não é bactéria` | 47 | Task 11; casos 2 a 4; protozoário |
| AR-23 | scanner, motivo da camada 2, ninho | `eucarionte · ninho no músculo: o coração sofre` | 46 | Task 11; casos 2 a 4; consequência de Chagas |
| AR-24 | scanner, motivo da camada 2, tripomastigota | `eucarionte · flagelado no sangue, não é bactéria` | 48 | Task 11; casos 2 a 4; protozoário |
| AR-25 | scanner, motivo da camada 2, hemácia infectada | `no ciclo a hemácia se rompe e solta merozoítos` | 46 | Task 11; casos 2 a 4; ciclo da malária |
| AR-26 | scanner, motivo da camada 2, célula com ninho | `o ninho se rompe e solta tripomastigotas` | 40 | Task 11; casos 2 a 4; ciclo de Chagas |
| AR-27 | feedback, TB resistente | `bacilo resistente: o combinado não age mais; use a <wS:Reserva>` | 58 | Task 11; casos 2 a 4; tratamento interrompido; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| AR-28 | feedback, dose cedo demais | `espere 1,5 s entre as doses do tratamento combinado` | 51 | Task 11; casos 2 a 4; série de 4 doses |
| AR-29 | feedback, TB eliminada | `tratamento combinado completo: o bacilo de Koch caiu` | 52 | Task 11; casos 2 a 4; fim da série |
| AR-30 | feedback, série da TB | `dose %d de %d do tratamento combinado` | 37 | Task 11; casos 2 a 4; progresso das doses |
| AR-31 | feedback, macrófago-carrier destruído | `macrófago com BAAR destruído: os bacilos saíram livres` | 54 | Task 11; casos 2 a 4; Ataque T no macrofago certo |
| AR-32 | feedback, macrofago saudável atingido | `você destruiu um macrófago saudável: <x:-15 vitais>` | 47 | Task 11; casos 2 a 4; custo de errar o alvo |
| AR-33 | feedback, arma errada no hipnozoíto | `hipnozoíto dormente: só a <wR:Cura radical>` | 38 | Task 11; casos 2 a 4; o esquizonticida não age no dormente |
| AR-34 | feedback, Cura radical fora do dormente | `a <wR:Cura radical> só age no hipnozoíto dormente` | 44 | Task 11; casos 2 a 4; a arma não é um antibiótico geral |
| AR-35 | feedback, Ruptura/Dissolução na micobacteria | `Gram inconclusivo: o bacilo de Koch cora mal pelo Gram` | 54 | Task 11; casos 2 a 4; precisão de TB |
| AR-36 | feedback, estouro do esquizonte | `o esquizonte estourou a hemácia: saíram 2 merozoítos` | 52 | Task 11; casos 2 a 4; ciclo da malária |
| AR-37 | feedback, estouro do ninho | `o ninho estourou: 3 tripomastigotas no músculo` | 46 | Task 11; casos 2 a 4; ciclo de Chagas |
| AR-38 | feedback, TB resistente | `tratamento interrompido: o bacilo ficou <x:resistente>; só a <wS:Reserva>` | 64 | Task 11; casos 2 a 4; lição do tratamento longo; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| AR-39 | scanner, camada 1, gametócito | `gametócito · forma sexual, arredondada` | 38 | spec 01/12 §3; inimigo novo da malária |
| AR-40 | scanner, camada 2, gametócito | `gametócito · a forma que o mosquito ingere` | 42 | spec 01/12 §3; a forma sexual no sangue |
| AR-41 | scanner, motivo da camada 2, gametócito | `forma sexual: só a <wR:Cura radical> elimina` | 45 | 02/12: a camada 2 diz o que a forma sexual significa, sem repetir o texto da AR-40 |
| AR-42 | scanner, camada 1, macrófago infectado | `macrófago infectado · amastigotas no interior` | 45 | spec 01/12 §3; Chagas |
| AR-43 | scanner, camada 2, macrófago infectado | `macrófago com amastigotas no interior: não é saudável` | 53 | spec 01/12 §3; o Ataque T age nele |
| AR-44 | scanner, motivo da camada 2, macrófago infectado | `eucarionte · o parasita vive dentro do macrófago` | 48 | spec 01/12 §3 |
| AR-45 | scanner, camada 2, MDR depois do Ziehl | `BAAR multirresistente · %s` | 26 | spec 01/12 §3; o nome do bacilo vem do entities.c |
| AR-46 | feedback, arma errada no gametócito | `essa arma não age aqui` | 22 | spec 01/12 §3; só a Cura radical age |
| AR-47 | feedback, macrófago ferido | `você <x:feriu> um macrófago: <x:-15 vitais>` | 35 | spec 01/12 §3; tiro que não é o Ataque T |
| AR-48 | feedback, macrófago infectado destruído | `macrófago infectado destruído: <x:-5 vitais>` | 40 | spec 01/12 §3; Ataque T nas amastigotas |
| AR-49 | feedback, gametócito escapou | `o gametócito escapou para a borda: <x:-10 vitais>` | 45 | spec 01/12 §3; transmissão ao mosquito |
| AR-50 | feedback, macrófago entrega o ninho | `o macrófago entregou o ninho à célula do músculo` | 48 | spec 01/12 §3; o macrófago vira aliado |
| AR-51 | nome do agente, gametócito | `Gametócito` | 10 | spec 01/12 §3; nome no scanner e no fichário |
| AR-52 | nome do agente, macrófago infectado | `Macrófago infectado` | 19 | spec 01/12 §3 |
| AR-53 | nome do agente, amastigota | `Amastigota` | 10 | spec 01/12 §3; o parasita escondido no macrófago |
| AR-54 | nome do agente, bacilo MDR | `Bacilo MDR` | 10 | spec 01/12 §3; a camada 2 diz BAAR multirresistente |

### Segundo órgão dos casos 2–4 e chefes novos (01/12)

Spec de conteúdo de 01/12, §1 e §2. O segundo órgão entra na frente do órgão de hoje, e os três chefes novos seguem as convenções do T7/T8 (aviso de 0,8 s e ficha no fichário).

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| OR-01 | pausa, nome curto do órgão, malária no fígado | `malária no fígado` | 17 | spec 01/12 §1.1; `phase_short_name` |
| OR-02 | pausa, nome curto do órgão, porta de entrada do Chagas | `Chagas: porta de entrada` | 24 | spec 01/12 §1.1; `phase_short_name` |
| OR-03 | pausa, nome curto do órgão, linfonodo da TB | `tuberculose no linfonodo` | 24 | spec 01/12 §1.1; `phase_short_name` |
| OR-04 | feedback, brotamento do merossomo | `o merossomo brotou: a membrana está <x:aberta>` | 42 | spec 01/12 §2; a janela de 3 s |
| OR-05 | feedback, membrana do merossomo fechada | `a membrana está fechada: espere o brotamento` | 44 | spec 01/12 §2 |
| OR-06 | feedback, arma do merossomo | `a membrana aberta pede a <wC:Cura radical>` | 37 | spec 01/12 §2 |
| OR-07 | feedback, nódulos do chagoma | `os nódulos pedem o <wT:Ataque T>` | 27 | spec 01/12 §2 |
| OR-08 | feedback, nódulo sem leitura | `leia o nódulo antes do <wT:Ataque T>` | 31 | spec 01/12 §2 |
| OR-09 | feedback, nódulos já caíram | `os nódulos já caíram: use o <wS:Tripanocida>` | 39 | spec 01/12 §2 |
| OR-10 | feedback, nódulo rompido | `nódulo rompido: <x:-5 vitais>, 2 amastigotas expostas` | 49 | spec 01/12 §2 |
| OR-11 | feedback, núcleo do chagoma aberto | `os nódulos caíram: o núcleo do chagoma abriu` | 44 | spec 01/12 §2 |
| OR-12 | feedback, anel do inchaço | `o anel inflamado apertou: <x:-8 de integridade>` | 43 | spec 01/12 §2 |
| OR-13 | feedback, anel do inchaço longe | `o anel inflamado passou longe` | 29 | spec 01/12 §2 |
| OR-14 | feedback, arma do núcleo do chagoma | `o núcleo do chagoma pede o <wS:Tripanocida>` | 38 | spec 01/12 §2 |
| OR-15 | feedback, cápsula regenerada | `pausa longa: a cápsula fibrosa regenerou 1` | 42 | spec 01/12 §2; adesão ao tratamento |
| OR-16 | feedback, cuspe caseoso | `cuspe caseoso: <x:-8 de integridade>` | 42 | spec 01/12 §2 |
| OR-17 | feedback, cápsula do linfonodo | `a cápsula do linfonodo pede o <wS:Tratamento combinado>` | 50 | spec 01/12 §2 |
| OR-18 | feedback, núcleo caseoso | `o núcleo caseoso pede o <wS:Tratamento combinado>` | 44 | spec 01/12 §2 |
| OR-19 | feedback, ritmo das doses | `espace as doses: pelo menos 1,5 s` | 33 | spec 01/12 §2 |
| OR-20 | feedback, cápsula caiu | `a cápsula caiu: o núcleo caseoso está exposto` | 45 | spec 01/12 §2 |
| OR-21 | conversa `chefe_malaria_figado_inicio`, fala 1 | `O merossomo leva merozoítos do hepatócito ao sinusoide.` | 55 | spec 01/12 §2 |
| OR-22 | conversa `chefe_malaria_figado_inicio`, fala 2 | `Ele brota a cada 7 s: só com a membrana aberta as armas agem.` | 61 | spec 01/12 §2 |
| OR-23 | conversa `chefe_malaria_figado_inicio`, fala 3 | `Cura radical na membrana aberta; o Esquizonticida vale metade.` | 62 | spec 01/12 §2 |
| OR-24 | conversa `chefe_malaria_figado_fim`, fala 1 | `O merossomo caiu! Os merozoítos pararam de ir ao sangue.` | 56 | spec 01/12 §2 |
| OR-25 | conversa `chefe_malaria_figado_fim`, fala 2 | `Boa: o fígado era o reservatório. Nenhum hipnozoíto pode ficar.` | 63 | spec 01/12 §2 |
| OR-26 | conversa `chefe_malaria_figado_fim`, fala 3 | `A Cura radical age justamente nas formas hepáticas.` | 51 | spec 01/12 §2 |
| OR-27 | conversa `chefe_chagas_entrada_inicio`, fala 1 | `O chagoma é o nódulo onde o parasita entrou pela pele.` | 54 | spec 01/12 §2 |
| OR-28 | conversa `chefe_chagas_entrada_inicio`, fala 2 | `Cada nódulo pede leitura e Ataque T; o núcleo, o Tripanocida.` | 61 | spec 01/12 §2 |
| OR-29 | conversa `chefe_chagas_entrada_inicio`, fala 3 | `E o anel inflamado fere a cada 5 s. Vou ficar longe!` | 52 | spec 01/12 §2 |
| OR-30 | conversa `chefe_chagas_entrada_fim`, fala 1 | `Chagoma contido! As amastigotas do nódulo caíram.` | 49 | spec 01/12 §2 |
| OR-31 | conversa `chefe_chagas_entrada_fim`, fala 2 | `Na pálpebra, esse inchaço é o sinal de Romaña.` | 46 | spec 01/12 §2 |
| OR-32 | conversa `chefe_chagas_entrada_fim`, fala 3 | `O benznidazol é melhor na fase aguda. Tratar agora é a chave.` | 61 | spec 01/12 §2 |
| OR-33 | conversa `chefe_tb_linfonodo_inicio`, fala 1 | `O linfonodo drena o foco do pulmão: é o complexo de Ghon.` | 57 | spec 01/12 §2 |
| OR-34 | conversa `chefe_tb_linfonodo_inicio`, fala 2 | `A cápsula fibrosa só cai com o Combinado, dose a dose.` | 54 | spec 01/12 §2 |
| OR-35 | conversa `chefe_tb_linfonodo_inicio`, fala 3 | `Sem pausa longa, senão a cápsula regenera. Anotei!` | 50 | spec 01/12 §2 |
| OR-36 | conversa `chefe_tb_linfonodo_fim`, fala 1 | `Linfonodo contido! O complexo de Ghon ficou sem o dreno.` | 56 | spec 01/12 §2 |
| OR-37 | conversa `chefe_tb_linfonodo_fim`, fala 2 | `Necrose caseosa é o que a cápsula guardava por dentro.` | 54 | spec 01/12 §2 |
| OR-38 | conversa `chefe_tb_linfonodo_fim`, fala 3 | `O mesmo esquema combinado, com adesão até o fim.` | 48 | spec 01/12 §2 |
| OR-39 | Célula da pele · nome | `Célula da pele` | 14 | spec 01/12 §3; a derme da porta de entrada |
| OR-40 | Célula da pele · tier 1 | `Célula da derme, entre as fibras de colágeno. É uma das portas de entrada do T. cruzi no Chagas.` | 96 | spec 01/12 §3; 02/12: texto ampliado |
| OR-41 | Célula da pele · tier 2 | `Eucarionte com núcleo e sem parede celular. Na porta de entrada, pode abrigar o parasita do Chagas.` | 99 | spec 01/12 §3; 02/12: texto ampliado |
| OR-42 | Célula da pele · tier 3 | `Na porta de entrada, pode abrigar o T. cruzi. A inflamação local forma o chagoma na pele e dói.` | 95 | spec 01/12 §3; 02/12: texto ampliado |
| OR-43 | Célula da pele · tier 4 | `O chagoma é a inflamação da entrada; preserve a célula. Feri-la custa vitais do paciente no jogo.` | 97 | spec 01/12 §3; 02/12: texto ampliado |


## 1.6 Fichário e balanceamento de 02/12

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| FXA2-01 | chave da arma no fichário | `arma_ruptura` | 12 | 02/12; aba Armas (laser_codex_id) |
| FXA2-02 | chave da arma no fichário | `arma_dissolucao` | 15 | 02/12; aba Armas (laser_codex_id) |
| FXA2-03 | chave da arma no fichário | `arma_reserva` | 12 | 02/12; aba Armas (laser_codex_id); saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| FXA2-04 | chave da arma no fichário | `arma_neutralizacao` | 18 | 02/12; aba Armas (laser_codex_id) |
| FXA2-05 | chave da arma no fichário | `arma_ataque_t` | 13 | 02/12; aba Armas (laser_codex_id) |
| FXA2-06 | chave da arma no fichário | `arma_perfuracao` | 15 | 02/12; aba Armas (laser_codex_id) |
| FXA2-07 | chave da arma no fichário | `arma_bisturi` | 12 | 02/12; aba Armas (laser_codex_id) |
| FXA2-08 | chave da arma no fichário | `arma_espectro` | 13 | 02/12; aba Armas (laser_codex_id) |
| FXA2-09 | chave da arma no fichário | `arma_esquizonticida` | 19 | 02/12; aba Armas (laser_codex_id) |
| FXA2-10 | chave da arma no fichário | `arma_cura_radical` | 17 | 02/12; aba Armas (laser_codex_id) |
| FXA2-11 | chave da arma no fichário | `arma_tripanocida` | 16 | 02/12; aba Armas (laser_codex_id) |
| FXA2-12 | chave da arma no fichário | `arma_combinado` | 14 | 02/12; aba Armas (laser_codex_id) |
| FB3-20 | contato com invasor no 1º órgão | `contato com invasor: <x:perdi integridade>` | 38 | 02/12; o dano cai pela metade |
| CH-22b | qualquer chefe: o corpo encosta no Nanobô | `o corpo do chefe fere: <x:perdi integridade>` | 40 | 02/12; o dano cai pela metade no 1º órgão |
| OR-16 | cuspe caseoso acerta o Nanobô | `cuspe caseoso: <x:-8 de integridade>` | 32 | 02/12; agora é projétil de 180 px |
| OR-17 | defesa ativa destrói o cuspe caseoso | `a defesa destruiu o cuspe caseoso` | 33 | 02/12 |
| FX2-01 | ficha do êmbolo · o que era | `Coágulo que se solta da vegetação e viaja na corrente. Um trombo solto recebe o nome de êmbolo.` | 95 | 02/12; codex.c |
| FX2-02 | ficha do êmbolo · composição | `Plaquetas, fibrina e bactérias presas umas nas outras. A fibrina vem do fibrinogênio pela trombina.` | 99 | 02/12; codex.c |
| FX2-03 | ficha do êmbolo · risco | `Leva a infecção a outro ponto do corpo; a corrente o carrega. Pode atingir rins, baço e cérebro.` | 96 | 02/12; codex.c |
| FX2-04 | ficha do êmbolo · tratamento | `Na endocardite, o êmbolo é uma complicação grave. Chegar à saída custa vitais no jogo da válvula.` | 97 | 02/12; codex.c |
| EN-08a | `entrada_malaria_figado` · fala 1 | `Este é o fígado da Ana: os esporozoítos invadiram hepatócitos.` | 62 | 02/12; spec de conteúdo §1.3 |
| EN-08b | `entrada_malaria_figado` · fala 2 | `O esquizonte hepático solta merozoítos em vesículas, os merossomos.` | 67 | 02/12; spec de conteúdo §1.3 |
| EN-08c | `entrada_malaria_figado` · fala 3 | `A Cura radical age nas formas do fígado. Vou anotar!` | 52 | 02/12; spec de conteúdo §1.3 |
| EN-09a | `entrada_chagas_entrada` · fala 1 | `Estamos na pele, na porta de entrada do T. cruzi.` | 49 | 02/12; spec de conteúdo §1.3 |
| EN-09b | `entrada_chagas_entrada` · fala 2 | `No local se forma o chagoma; na pálpebra, o sinal de Romaña.` | 60 | 02/12; spec de conteúdo §1.3 |
| EN-09c | `entrada_chagas_entrada` · fala 3 | `O benznidazol, o Tripanocida, vale mais na fase aguda.` | 54 | 02/12; spec de conteúdo §1.3 |
| EN-10a | `entrada_tb_linfonodo` · fala 1 | `O bacilo chegou ao linfonodo hilar dentro de macrófagos.` | 56 | 02/12; spec de conteúdo §1.3 |
| EN-10b | `entrada_tb_linfonodo` · fala 2 | `O complexo de Ghon é o foco do pulmão mais este linfonodo.` | 58 | 02/12; spec de conteúdo §1.3 |
| EN-10c | `entrada_tb_linfonodo` · fala 3 | `A necrose caseosa e a cápsula fibrosa pedem o mesmo esquema.` | 60 | 02/12; spec de conteúdo §1.3 |
| CT-01 | título da conversa no fichário | `Abertura · %s` | 13 | 02/12; conversation_title |
| CT-02 | título da conversa no fichário | `Entrada · %s` | 12 | 02/12; conversation_title |
| CT-03 | título da conversa no fichário | `Item · %s` | 9 | 02/12; conversation_title |
| CT-04 | título da conversa no fichário | `Hospital · %s` | 13 | 02/12; conversation_title |
| CT-05 | título da conversa no fichário | `Chefe · %s (%s)` | 15 | 02/12; conversation_title |
| CT-06 | título da conversa no fichário | `Anotação %s · %s` | 17 | 02/12; conversation_title |
| CT-07 | título da conversa no fichário | `Alta · %s` | 9 | 02/12; conversation_title |
| CT-08 | título da conversa no fichário | `Game over · %s` | 14 | 02/12; conversation_title |
| CT-09 | nome do chefe no título da conversa | `Endocardite` · `Sincício` · `Aspergillus` · `Pseudomembrana` · `Esquizonte` · `Merossomo` · `Ninho` · `Chagoma` · `Granuloma` · `Linfonodo` | 11 / 9 / 11 / 13 / 11 / 9 / 5 / 7 / 9 / 9 | 02/12; conversation_title e `boss_title` |

## Ciclo cardíaco do coração (02/12)

| ID | Situação | Texto | Caracteres | Origem |
|---|---|---|---|---|
| CIC-01 | primeira vez que a valva mitral (A) fecha na cara do Nanobô, na partida | `valva mitral: abre quando o ventrículo relaxa. espere a diástole` | 64 | 02/12; design §"Textos", `valve_consolidation` (gameplay.c) |
| CIC-02 | primeira vez que a valva aórtica (S) fecha na cara do Nanobô, na partida | `valva aórtica: abre quando o ventrículo contrai. entre na sístole` | 65 | 02/12; design §"Textos", `valve_consolidation` (gameplay.c) |
| CIC-03 | tiro na vegetação coberta pela cúspide, uma vez por luta | `na sístole a cúspide cobre a vegetação: atire na diástole` | 57 | 02/12; design §"Chefe (vegetação)", `vegetation_hit` (boss.c) |
| CIC-04 | aviso ao entrar na sala antes do chefe (cabeçalho `aviso:` de `sangue_5.txt`) | `a valva com vegetação está adiante: ela não fecha direito` | 57 | 02/12; design §"Progressão nas salas de sangue do Léo" |

## Roda de armas (02/12)

A roda complementa as teclas 1–4 e mostra, por fatia, o ícone, o nome e a tecla da **Arma** do órgão; o painel abaixo da roda mostra o mecanismo da Arma destacada e o estado da recarga. Nenhuma linha nomeia o alvo (`Gram+`, espécie, "funciona em") e nenhuma fatia é ordenada por probabilidade. As linhas têm no máximo 34 caracteres e são escritas só para a roda, apenas com o mecanismo, em `wheel_mechanism_text()` (`src/gameplay/gameplay.c`).

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| RD-01 | roda, mecanismo da Ruptura | `rompe a parede` | 14 | 02/12; `wheel_mechanism_text` |
| RD-02 | roda, mecanismo da Dissolução | `dissolve a membrana externa` | 28 | 02/12; `wheel_mechanism_text` |
| RD-03 | roda, mecanismo da Reserva | `antibiótico de última linha` | 27 | 02/12; `wheel_mechanism_text`; saiu em 03/12 (sem Reserva e sem resistência por tratamento incompleto) |
| RD-04 | roda, mecanismo da Neutralização | `anticorpos grudam e bloqueiam` | 29 | 02/12; `wheel_mechanism_text` |
| RD-05 | roda, mecanismo do Ataque T | `rompe a membrana por dentro` | 27 | 02/12; `wheel_mechanism_text` |
| RD-06 | roda, mecanismo da Perfuração | `abre poros na membrana` | 22 | 02/12; `wheel_mechanism_text` |
| RD-07 | roda, mecanismo do Bisturi | `lâmina: corte físico` | 20 | 02/12; `wheel_mechanism_text` |
| RD-08 | roda, mecanismo do Espectro estreito | `poupa a microbiota` | 18 | 02/12; `wheel_mechanism_text` |
| RD-09 | roda, mecanismo do Esquizonticida | `bloqueia a digestão do heme` | 27 | 02/12; `wheel_mechanism_text` |
| RD-10 | roda, mecanismo da Cura radical | `estresse oxidativo no parasita` | 30 | 02/12; `wheel_mechanism_text` |
| RD-11 | roda, mecanismo do Tripanocida | `gera radicais livres` | 20 | 02/12; `wheel_mechanism_text` |
| RD-12 | roda, mecanismo do Combinado | `4 doses combinadas` | 18 | 02/12; `wheel_mechanism_text` |
| RD-13 | OPÇÕES, linha da roda e o custo do alternar | `Roda de armas` · `segurar: toque volta` · `alternar: sem volta-rápida` | 13 / 20 / 25 | 02/12; `draw_options` |
| RD-14 | OPÇÕES, tempo na roda | `Tempo na roda` · `desacelerar` · `pausar` | 13 / 12 / 7 | 02/12; `draw_options` |
| RD-15 | roda, estado da recarga abaixo do mecanismo | `reserva %d de %d` · `pronto` · `recarga` | 16 / 6 / 7 | 02/12; `draw_wheel` |
| RD-16 | arquivo de opções (não desenhado) | `roda` · `roda_tempo` | 4 / 10 | 02/12; formato do arquivo em `options.c` |
| RD-17 | roda, nome da fatia do Combinado (curto só se o longo passar de `WHEEL_NAME_MAX_W`) | `Tratamento combinado` · `Combinado` | 20 / 9 | 02/12; `wheel_name`, `laser_name`, `laser_short_name` |
| RD-18 | aviso da tecla 4 ao pegar o item do órgão (tuberculose) | `[4] %s` | 4 | 02/12; `announce_organ_weapon`; na tuberculose sai `[4] Tratamento combinado` |

## Inventário e tecla E (02/12)

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| INV-01 | inventário (`draw_inventory`), título do painel | `Inventário` | 10 | 02/12; tela que pausa a fase (Q5, Q12, Q15) |
| INV-02 | inventário, descrição do Pulso no painel da direita | `destrói os tiros inimigos e afasta os invasores da sala` | 55 | 02/12; `items_start_organ` |
| INV-03 | inventário, cargas do item destacado | `cargas %d` | 9 | 02/12 |
| INV-04 | inventário, espaço ainda vazio destacado | `espaço vazio` | 12 | 02/12 |
| INV-05 | inventário, rodapé, moldura do item selecionado | `moldura âmbar: o item que o [F] usa` | 35 | 02/12 |
| INV-06 | inventário, rodapé, teclas | `[setas] mover · [enter] ou [clique] escolher · [I] fechar` | 57 | 02/12 |
| INV-07 | HUD, linha 1, item selecionado depois do disco e da tampa `[F]` | `%s %d` (`Pulso 1`) | 5 | 02/12; substitui `pulso %d` (CT-48) e a tecla Q |
| INV-08 | aviso do Pulso no F, uma vez por partida: sai sozinho com o Pulso no inventário, sem conversa nem cartão aberto, ou no primeiro Q se ele vier antes | `o Pulso agora fica no F` | 23 | 02/12; 03/12 sai sozinho; `inventory_pulse_tip_take` (chamada em `main.c` na partida) e `inventory_cycle_next`, que dividem `pulse_tip_shown` |
| INV-09 | aviso ao pegar a arma do órgão no pedestal | `[4] %s` (`[4] Bisturi`) | 6 | 02/12; fix 8 da revisão do mapa 1; mesmo texto da RD-18, que o registra (`announce_organ_weapon`, chamada por `collect` e `g6pd_exam_press`) |
| INV-10 | conversa pedida ao pegar a arma do órgão | `item_%s` | 7 | 02/12; fix 8; ids `item_leo_sangue` e os demais de `dialogue_texts.c` |
| INV-11 | E longe da estação, numa sala de puzzle | `chegue perto da estação e aperte E` | 34 | 02/12; fix 1 da revisão do mapa 1 (`interact_press`) |
| INV-12 | verbo do aviso do E na estação | `estação` | 7 | 02/12; o aviso desenha `[E] estação` (`draw_interact_prompt`) |
| INV-13 | verbo do aviso do E num item de sala | `pegar` | 5 | 02/12; o aviso desenha `[E] pegar` |
| INV-14 | aviso do E de longe, a até 3 tiles (`UI_DIM`) | `%s · chegue perto` | 17 | 03/12; `interact_hint_verb`, `INTERACT_HINT_REACH` 48 px; o verbo é o do INV-12/13 ou do GPD-06 |

## Itens do F de 03/12: Sonda e Barreira de muco

Caem no chão (drop da sala de combate contida e sala de recompensa `_d`) e a coleta põe o item no inventário; o **F** usa o selecionado e o **Q** troca.

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| ITM-01 | nome da Sonda no inventário e no HUD (linha 1, `%s %d`) | `Sonda` | 5 | 03/12; `collect` em `items.c`, id `INVENTORY_PROBE_ID` 2 |
| ITM-02 | descrição da Sonda no painel do inventário | `lê a 1ª camada de tudo na sala` | 30 | 03/12; `scan_room_first_layer` |
| ITM-03 | nome da Barreira de muco no inventário e no HUD (`%s %d`; sem espaço, o HUD fica só com o número) | `Barreira de muco` | 16 | 03/12; id `INVENTORY_BARRIER_ID` 3 |
| ITM-04 | descrição da Barreira de muco no painel do inventário | `3 s sem dano` | 12 | 03/12; `grant_invulnerability(BARRIER_TIME)` |
| ITM-05 | aviso do F com a Sonda numa sala sem ameaça por ler (a carga fica) | `nada para a sonda ler nesta sala` | 32 | 03/12; `use_selected_item` |
| ITM-06 | aviso do anel do chagoma com a Barreira de muco ativa | `a barreira de muco segurou o anel` | 33 | 03/12; `chagoma_swell` em `boss.c`, irmão da OR-12/OR-13 |

## Teste de G6PD no fígado da malária (02/12)

O pedestal da sala de item do fígado entrega o kit do teste com o **E**; o posto de exame gasta o kit e libera a **Cura radical** (tecla 4). Antes do teste, a tecla 4 avisa e não troca a arma (Q17, Q20).

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| GPD-01 | aviso da tecla 4 antes do teste de G6PD (`select_organ_tool`) | `faça o teste de G6PD antes da primaquina` | 40 | Q17/Q20, 02/12 |
| GPD-02 | aviso do E no posto de exame sem o kit (`g6pd_exam_press`) | `pegue o kit de teste no pedestal` | 32 | Q20, 02/12 |
| GPD-03 | aviso que repete o resultado normal no segundo E do posto de exame (`g6pd_exam_press`) | `G6PD normal: a primaquina é segura para %s %s.` (`para a Ana`) | 46 | Q20, 02/12; só na repetição, o primeiro exame abre a conversa GPD-08; `cases[]` dá o artigo e o primeiro nome |
| GPD-04 | nome do kit no inventário e no pedestal (`place_g6pd`) | `Kit de teste de G6PD` | 20 | Q20, 02/12; item de sala |
| GPD-05 | descrição do kit no painel do inventário | `mede a enzima que protege as hemácias da primaquina` | 51 | Q20, 02/12 |
| GPD-06 | verbo do aviso do E no posto de exame | `exame` | 5 | 02/12; o aviso desenha `[E] exame` |
| GPD-07 | aviso ao entrar no chefe sem o teste (a equipe fez o exame) | `a equipe fez o teste de G6PD: primaquina liberada` | 49 | Q20, 02/12; `grant_organ_item` |
| GPD-08 | `g6pd_malaria` · fala 1 (primeiro exame, conversa do Doutor) | `G6PD normal: a primaquina é segura para a Ana.` | 46 | 02/12; `g6pd_exam_press`, depois vem a conversa do item e o aviso `[4] Cura radical` |
| GPD-09 | título da conversa no fichário (`conversation_title`, ramo `g6pd_`) | `Exame · G6PD` | 12 | 02/12 |
| GPD-10 | id da conversa pedida no primeiro exame | `g6pd_%s` | 7 | 02/12; `%s` é a chave do caso (`g6pd_malaria`) |

## Ponte de plasmídeo (03/12)

A primeira entrada na sala 4 do intestino do Léo abre a conversa `sala_plasmideo` e a ficha de conceito `Plasmídeo` no tier 4. A conversa toca com a sala travada e congela o mundo, então o pilus só conta depois dela. As frases de biologia têm fonte em `conteudo-biologico.md` §"Plasmídeo e conjugação".

| ID | Onde | Texto | Caracteres | Origem |
|---|---|---|---|---|
| PLA-01 | `sala_plasmideo` · fala 1 (Doutora) | `A bactéria de onde saem as linhas carrega um plasmídeo.` | 55 | 03/12 |
| PLA-02 | `sala_plasmideo` · fala 2 (Doutora) | `É um anel de DNA extra, com um gene que resiste ao antibiótico.` | 63 | 03/12 |
| PLA-03 | `sala_plasmideo` · fala 3 (Nanobô) | `E o pilus é a ponte que copia esse DNA para as vizinhas!` | 56 | 03/12 |
| PLA-04 | `sala_plasmideo` · fala 4 (Doutora) | `Em 15 s elas resistem: corte o pilus ou elimine a doadora.` | 58 | 03/12 |
| PLA-05 | `sala_plasmideo` · fala 5 (Nanobô) | `O Bisturi está na roda, no Tab. Anotei o plasmídeo no fichário.` | 63 | 03/12 |
| PLA-06 | id da conversa pedida na primeira entrada na sala (`enter_room`, `level.c`) | `sala_plasmideo` | 14 | 03/12 |
| PLA-07 | prefixo das conversas que tocam na sala travada (`conversation_take`) | `sala_` | 5 | 03/12 |
| PLA-08 | título da conversa no fichário (`conversation_title`) | `Sala · plasmídeo` | 16 | 03/12 |
| PLA-09 | `Plasmídeo` · nome da ficha (`codex_keys`, aberta no tier 4 na primeira entrada) | `Plasmídeo` | 9 | 03/12 |
| PLA-10 | `Plasmídeo` · tier 1 | `Anel de DNA extra, separado do cromossomo da bactéria. Pode levar genes de resistência a antibióticos.` | 102 | 03/12 |
| PLA-11 | `Plasmídeo` · tier 2 | `Na conjugação, a doadora liga um pilus à vizinha e passa por ele uma cópia do plasmídeo.` | 88 | 03/12 |
| PLA-12 | `Plasmídeo` · tier 3 | `A vizinha passa a resistir sem mutação própria. É assim que a resistência se espalha rápido entre bactérias.` | 108 | 03/12 |
| PLA-13 | `Plasmídeo` · tier 4 | `No jogo, corte o pilus com o Bisturi ou elimine a doadora antes. Na vida real, antibiótico só com prescrição.` | 109 | 03/12 |

## Scanner fora de alcance (03/12)

Achado da design review de 03/12: mirar ou clicar num agente além de `SCAN_RANGE` (130) não dava retorno nenhum. O texto é um só (`SCAN_FAR_TEXT` em `gameplay.h`), usado nos dois lugares.

| ID | Local | Texto | Caracteres | Origem |
|---|---|---|---|---|
| SC-21 | ficha curta do scanner (`draw_far_card`, `hud.c`): cursor sobre um agente fora do alcance, sem a ficha normal; retrato e uma linha em `UI_AMBER`, no lado em que a ficha normal ficaria | `longe demais: chegue perto para ler` | 35 | design review de 03/12; `far_card_target`, `scan_far_target_at` |
| FB-57 | clique num agente fora do alcance (`scan_at`): não revela camada; espera a mensagem da vez (`show_feedback`) e não entra duas vezes na fila | `longe demais: chegue perto para ler` | 35 | design review de 03/12; mesmo texto da SC-21 |
