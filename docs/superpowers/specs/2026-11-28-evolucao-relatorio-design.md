# Evolução do relatório de auditoria — design (28/11/2026)

Origem: o relatório de auditoria de 27/11 (`C:\Users\GIGABYTE\.claude\plans\pasted-content-id-3beb-audito-optimized-cosmos-of-e8620048-884f-4e0e-b104-4205ab39c94b.md`), itens D5 (alerta compartilhado), D6, D7, a oportunidade C8 (bots da Fase 3) e D8. Os itens D1, D2, D3 (i), D4 e a toxina do D5 já estão na `master`.

Decisões do dono em 28/11: (1) todo este trabalho fica na branch `feat/evolucao-relatorio`; a `master` continua sendo o build de entrega (`6787f3f`, instalador 1.0.0), e o merge é decisão do dono; (2) o D8 é a versão **completa**: salas que se fecham, paredes com colisão, geometria por órgão, rota pelo corpo, protocolos, semente diária e diário no menu.

## Ordem e por quê

1. **Bots da Fase 3** — a medida vem antes da mudança: todo item seguinte mexe na dificuldade, e a Fase 3 não tem medida.
2. **Alerta compartilhado** — a menor mudança de IA; calibra com os bots que existem.
3. **D6, pulso do scanner** — muda o ritmo de todas as fases; tem de estar no lugar antes de os encontros serem calibrados.
4. **D7, encontros compostos** — troca os 12 pontos por grupos com papéis, um grupo por faixa de 640 px; essas faixas viram as salas do D8.
5. **D8a, salas, paredes e portas** — a regra (colisão, trava e abertura), sobre os encontros do D7.
6. **D8b, arte das paredes por órgão** — desenho e recursos da geometria do D8a.
7. **D8c, rota pelo corpo** — escolha da ordem das Fases 2 e 3, com custo de espera.
8. **D8d, protocolos** — modificadores opcionais no menu, com bônus de pontos.
9. **D8e, semente diária** — o desafio do dia, reproduzível.
10. **D8f, diário no menu** — anotações lidas guardadas em arquivo e relidas pelo menu.
11. **Calibração final e documentação** — bots das três fases sobre tudo junto, memória, capturas, registros.

## Regras

### C8 — bots da Fase 3 (harness, fora do repositório)
- `harness.exe bots3 N VITAIS`: leitor (lê o fungo até a camada 2, usa a Perfuração no fungo, prioriza a colônia de bolor antes de a hifa encher) e chute (não lê; alterna Ruptura e Perfuração ao acaso). Mesma visão, mira e reação dos bots das Fases 1 e 2.
- Saída no formato das outras: vitórias, mortes, tempos esgotados, rajadas de esporos por partida, tempo e vitais da vitória.
- Sem meta de ajuste nesta etapa: os números entram como linha de base em `ensino-e-aprendizagem.md`.

### D5b — alerta compartilhado
- Quando um projétil acerta um invasor (o ponto em que hoje "levar tiro acorda o invasor"), todo agente ativo **da mesma espécie** a até `SHARED_ALERT_RANGE` = 160 px do atingido, em `AI_WANDER`, passa a `AI_ALERT` com `lost_timer` 0.
- Não acorda: espécie diferente, célula, agente em `AI_HOLD` (bactéria do tutorial), vírus dentro da célula. Respeita `AI_GRACE_TIME` como o alerta por proximidade.
- Meta dos bots: Fase 1 leitor 55–75 %, chute ≤ 10 %. Fora disso, `SHARED_ALERT_RANGE` pode ir de 120 a 200.

### D6 — pulso do scanner (#209)
- `SCAN_PULSE_TIME` = 0,75 s. Um clique válido de scan começa o pulso; a camada só é revelada no fim.
- Nota de 29/11: o valor final é 0,5 s (ver `docs/game-design/decisoes.md`, "Pulso do scanner").
- Durante o pulso o Nanobô não anda pelas teclas (a velocidade vai a zero na hora) e não atira; a correnteza ainda o empurra.
- O pulso é cancelado sem revelar quando: a integridade do Nanobô leva dano; o alvo morre ou sai do alcance `SCAN_RANGE`; a fase acaba.
- Cliques durante o pulso são ignorados (não enfileiram camadas). A pausa congela o pulso (o `update_match` só roda em `GAME`); card de conceito também congela.
- O cartão do scanner mostra o progresso do pulso. `reset_match` e `start_phase` zeram o pulso.
- Meta dos bots igual à do D5b. Fora dela, `SCAN_PULSE_TIME` pode ir de 0,5 a 0,75.

### D7 — encontros compostos e composição sorteada
- O mundo tem três faixas de 640 px (`ROOM_COUNT` 3, `ROOM_W` 640); cada fase recebe **um encontro por faixa**, sorteado de uma tabela de modelos da fase, até a soma dos papéis bater com a composição da fase.
- Papéis: coco (qualquer Gram), bacilo (qualquer Gram), célula, célula infectada (hospeda um vírus), levedura, bolor. A espécie é sorteada dentro do papel entre os membros da fase: a composição continua a mesma (Fase 1: 3 Gram+ e 3 Gram−, 3 cocos e 3 bacilos, 3 células; Fase 2: 3 vírus em 3 células infectadas, 2 células livres; Fase 3: 4 leveduras, 2 bolores, 3 células), e o cruzamento forma × Gram fica preservado porque as espécies não mudam.
- Modelos (deslocamentos em px a partir da âncora da faixa):
  - Fase 1 — **A "colônia na parede"**: célula (0, 0), coco (−44, 0), bacilo (90, −70). **B "dupla de bacilos"**: bacilo (−70, −50), bacilo (70, 50), célula (0, 130). **C "cocos em par"**: coco (−55, 0), coco (55, 0), célula (0, −130). Combinações válidas: A+A+A e A+B+C (em qualquer ordem de faixas).
  - Fase 2 — **V1**: célula infectada (−70, 0), célula livre (70, 0) (a vizinha a `NEIGHBOR_GAP` 140 px). **V2**: célula infectada (0, 0). Combinação: V1+V1+V2.
  - Fase 3 — **F1**: bolor (−90, −60), célula (60, 60), levedura (90, −90). **F2**: levedura (−70, −40), levedura (70, 40), célula (0, −120). Combinação: F1+F1+F2.
- Âncora da faixa k: x = 320 + 640·k + sorteio em ±40, y = 256 + sorteio em ±40. Todo agente fica dentro do mundo e da faixa, a pelo menos `CELL_RADIUS` + 8 das bordas.
- O Nanobô passa a nascer em (96, 256), na faixa 0, e o destino continua em (1856, 448): a fase vira um caminho da esquerda para a direita. A bactéria do tutorial é a primeira bactéria do encontro da faixa 0, colocada no deslocamento `TUTORIAL_OFFSET` do Nanobô, como hoje; deixa de ser sempre a *S. aureus*.
- As células livres da Fase 2 deixam de usar a regra "vizinha do lado do meio": o modelo V1 já as põe a `NEIGHBOR_GAP` da infectada.
- Metas dos bots das Fases 1 e 2 como antes; a Fase 3 registra o número.

### D8a — salas, paredes e portas
- Cada faixa é uma sala. Entre as salas há uma parede vertical de 32 px (x 624–656 e 1264–1296) com uma porta de 128 px (y 192–320). As bordas do mundo continuam sendo o limite.
- Obstáculos por órgão, dois pilares de 64×64 por sala, nos cantos opostos à âncora: superior em (x0 + 96, 48) e inferior em (x0 + 448, 400) de cada sala (x0 = 640·k), com o pilar inferior da sala 2 em (x0 + 352, 400) para deixar o destino livre. Pilares iguais nas três fases; o órgão muda só o desenho (D8b).
- Colisão: o Nanobô é empurrado para fora de parede, pilar e porta fechada (círculo contra retângulo); o agente bate e muda de direção; o projétil e o tiro inimigo somem ao entrar numa parede; a hifa para de crescer quando o próximo segmento cairia numa parede; o esporo que pousaria numa parede não pousa.
- Trava: quando o Nanobô entra numa sala ainda não contida (centro dele a mais de 48 px das duas paredes laterais da sala) e há ameaça nela, as portas dessa sala fecham. A sala está **contida** quando não há ameaça ativa dentro dela, ou quando as únicas que restam são bactérias resistentes e a Reserva acabou (como `resistant_isolation_pending`, por sala). Contida, as portas abrem e a sala nunca mais trava.
- Ameaça "dentro da sala" é a que tem o centro na faixa da sala; tiros em voo (vírus da rajada, esporos) contam na sala onde estão.
- Mensagens: ao fechar, "a sala se fechou: contenha a infecção"; ao abrir, "sala contida: a passagem abriu".
- A conclusão da fase não muda (zero ameaças, ou isolamento das resistentes, e o Nanobô no destino).
- Bots: a rota passa pelas portas; metas como antes, com o registro do quanto mudou.

### D8b — arte da geometria por órgão
- Paredes, pilares e portas desenhados a partir dos mesmos retângulos da regra (o desenho nunca diverge da colisão).
- Um ladrilho de 32×32 por órgão: `parede_fase1.png` (parede do vaso, endotélio), `parede_fase2.png` (anel de cartilagem do brônquio), `parede_fase3.png` (septo alveolar). Porta: `porta.png`, 32×64, dois quadros de 32×32 empilhados (membrana fechada e o contorno aberto). Gerados por `../Nanobo-testes/gerar_paredes.lua` no Aseprite em modo batch.
- Memória medida depois; pico ≤ 100 MB. O `.vdproj` ganha os arquivos novos.

### D8c — rota pelo corpo
- Depois dos Resultados da Fase 1, uma cena nova, **ROTA** (`GAME_SCENE_ROUTE`), mostra o corpo de Léo (`corpo.png`) com os três órgãos, o já tratado marcado, os vitais atuais e dois botões: **VIAS AEREAS** (vírus) e **PULMAO** (fungos). A fase escolhida vem agora; a outra fica por último.
- Custo da espera: a fase de vírus jogada por último começa com o lisogênico de cada vírus `ROUTE_WAIT_LYSOGENIC` = 3 s mais curto; a de fungos jogada por último ganha `ROUTE_WAIT_SPORES` = 1 esporo a mais no chão (dentro do teto `SPORE_LOAD_MAX`).
- A carga de esporos usa os vitais do fim da fase anterior à de fungos (antes do piso de 60), qualquer que seja a ordem.
- Interlúdios por ordem: a fase de vírus jogada em 3º e a de fungos jogada em 2º têm textos próprios (cards novos `CARD_INTERLUDE_2_LATE` e `CARD_INTERLUDE_3_EARLY`); os atuais valem para a ordem de hoje.
- A tela de Resultados da Fase 1 diz "a seguir: escolha a rota".
- Fluxo: `RESULTS → ROUTE` só quando faltam duas fases; `ROUTE → GAME`. Depois da segunda fase, `RESULTS → GAME` como hoje.

### D8d — protocolos
- Botão **PROTOCOLOS** no menu abre um painel (como o de RECORDES) com quatro protocolos opcionais, ligados e desligados com 1–4 ou clique:
  - **Divisão acelerada**: divisão a cada 9 ± 3 s (em vez de 12);
  - **Reserva única**: 1 carga de Reserva por fase (em vez de 2);
  - **Ciclo curto**: lisogênico de 7 s (em vez de 10);
  - **Hifa veloz**: um segmento de hifa a cada 3,5 ± 1 s (em vez de 5).
- Cada protocolo ativo soma 25 % à pontuação final da run, aplicada na entrada da Vitória (antes do Top 10). A Vitória mostra "protocolos: N (+X%)".
- Os protocolos valem até o jogo fechar (não vão para arquivo). Os selos que falam da Reserva usam o total de cargas do protocolo.
- Bots rodam sem protocolo (calibração intacta) e registram uma linha com todos ligados.

### D8e — semente diária
- Botão **DESAFIO DO DIA** no menu: semeia o sorteio com `daily_seed(ano, mês, dia)` antes do `reset_match`; **INICIAR** volta a semear pelo relógio.
- Mesma data, mesma disposição inicial (encontros, âncoras, sprites). A Vitória e o briefing mostram "desafio do dia DD/MM".

### D8f — diário no menu
- Toda anotação e interlúdio lidos numa partida ficam desbloqueados e são guardados em `nanobo_diario.txt`, na pasta do jogo (caminho relativo, como o ranking). Formato: `NANOBO-DIARIO 1` na primeira linha e um número de card por linha. Gravação por arquivo temporário e troca, como o ranking.
- Botão **DIARIO** no menu (caixa alta só ASCII) abre um painel com a lista das anotações desbloqueadas; ENTER abre as páginas na caixa de diálogo de sempre; ESC volta.

### Menu final
Duas linhas de três botões, na ordem de foco: **INICIAR**, **DESAFIO DO DIA**, **PROTOCOLOS** / **COMO JOGAR**, **RECORDES**, **DIARIO**. A ação do botão é escolhida pelo rótulo, não pela posição.

## Fora do escopo
Novas espécies, novos órgãos além dos três, sala com geometria procedural, ranking separado por protocolo ou por dia, protocolos em arquivo.
