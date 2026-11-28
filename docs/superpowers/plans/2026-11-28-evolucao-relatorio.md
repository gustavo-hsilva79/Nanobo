# Evolução do relatório Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Implementar o que falta do relatório de auditoria de 27/11: bots da Fase 3, alerta compartilhado, pulso do scanner, encontros compostos e o D8 completo (salas, paredes, arte por órgão, rota, protocolos, semente diária, diário no menu).

**Architecture:** Regras puras em `src/gameplay/` (sem Allegro, cobertas pelo harness em `../Nanobo-testes/`), dados em `src/entities/`, desenho em `src/render/` e `src/ui/`, fluxo de cenas em `src/core/game.c`. Duas casas novas dentro de `src/gameplay/`: `dungeon.c` (salas, paredes, portas, colisão) e `diary.c` (persistência do diário). Cada etapa é calibrada com os bots antes da seguinte.

**Tech Stack:** C11 (MSVC, `/W4`, `/utf-8`), Allegro 5.2.11, MSBuild, harness C próprio, Aseprite em modo batch para arte.

**Spec:** `docs/superpowers/specs/2026-11-28-evolucao-relatorio-design.md` (valores exatos de cada regra; ler a seção do item antes de cada tarefa).

## Global Constraints

- Branch `feat/evolucao-relatorio`. Nunca commitar na `master`, nunca fazer push nem merge.
- Arquivos do repositório são CRLF: editar por âncora, nunca reescrever arquivo inteiro; conferir com `python -c "import pathlib; b=pathlib.Path('ARQ').read_bytes(); print(b.count(b'\r\n'), b.count(b'\n'))"` (os dois números iguais). Arquivo novo também em CRLF.
- Fontes em UTF-8. Texto desenhado: sem maiúscula acentuada (botões em caixa alta só ASCII: `DIARIO`, `PULMAO`, `VIAS AEREAS`), hífen ASCII, fonte embutida de 16 px por caractere na tela de 1280×720; medir com `ui_text_width`.
- Todo texto novo desenhado entra em `docs/game-design/textos-do-jogo.md` com ID e contagem; `python -I ../Nanobo-testes/conferir_textos.py .` tem de dar `0 literais sem linha no registro, 0 linhas sem texto no codigo`.
- Estilo: C11, 4 espaços, chaves Allman, `snake_case` em inglês, comentários novos em português minúsculo e curtos. Sem dependência nova, sem tabela de ponteiro de função, sem refatorar o que a tarefa não pede.
- `src/gameplay/*.c` não inclui Allegro.
- Build: `"/c/Program Files/Microsoft Visual Studio/18/Community/MSBuild/Current/Bin/MSBuild.exe" Nanobo.vcxproj -p:Configuration=Debug -p:Platform=x64 -t:Build -v:minimal -nologo` e o mesmo com `Release`; 0 avisos de compilador (o MSB8028 de `Nanobo\x64\Debug\` é ambiental). Fechar o jogo antes (`Stop-Process -Name Nanobo -Force`).
- Harness (fora do git; há cópia `.bak-2026-11-28`): `TMPDIR="$TEMP" bash ../Nanobo-testes/build_harness.sh`; se o passo do cmd falhar, `cd "$TEMP/nanobo-harness" && cmd.exe //c "$(cygpath -w "$TEMP/nanobo-harness/build.bat")" && ./harness.exe`. Esperado: `N passaram, 0 falharam`, com N maior que o da tarefa anterior.
- Bots: `harness.exe bots 1000` (Fase 1: leitor 55–75 %, chute ≤ 10 %), `bots2 1000 77` e `bots2 1000 60` (registrar), `bots3 1000 70` (registrar, a partir da Tarefa 1). Cada tarefa que mexe em regra roda e registra os números no relatório.
- Arquivo `.c` novo: entra no `<ClCompile>` do `Nanobo.vcxproj` e do `.filters`, no `cp` e na linha `cl` do `../Nanobo-testes/build_harness.sh`, e na lista do `.agents/skills/beginner-like-code/SKILL.md` (local).
- Asset novo: carregado em `load_resources()` (`src/main.c`), registrado em `assets/catalogo-recursos.md` e no `instalador/Nanobo.Instalador.vdproj` (mesmo formato das entradas existentes: bloco em `"File"` e `"Entry"` em `"Hierarchy"`, chave `_` + 32 hex única).
- Commits em Conventional Commits, uma linha, em português, sem corpo e sem `Co-Authored-By`.
- Documentação de cada regra nova em `docs/game-design/decisoes.md` (seção "Evolução do relatório (28/11/2026)", um item por tarefa) e onde a regra vive hoje (`gdd.md`, `scanner.md`, `fase2-virus.md`, `fase3-fungos.md`).

## Review Focus

- **Pulso cancelado no quadro em que conclui:** dano e fim do pulso no mesmo `update_match` não podem revelar a camada; teste "pulso cancelado por dano nao revela" na Tarefa 3.
- **Sala que nunca abre:** sala com só resistentes e Reserva zerada, ou com tiro inimigo em voo preso na parede, tem de abrir; testes "sala abre com so resistentes sem reserva" e "tiro preso na parede some" na Tarefa 5.
- **Agente nascendo dentro de parede ou pilar:** âncora sorteada mais deslocamento do modelo nunca pode cair em retângulo sólido; teste "nenhum agente nasce em parede" (1000 sementes) na Tarefa 5.
- **Ordem da rota mudando a carga de esporos e os vírus:** a fase de fungos em 2º usa os vitais do fim da Fase 1; testes "esporos usam os vitais da fase anterior" e "virus por ultimo comeca 3 s mais curto" na Tarefa 7.
- **Arquivo do diário corrompido ou de outro formato:** carga tolera arquivo ausente, vazio, cabeçalho errado e número fora da faixa; testes na Tarefa 10.

---

### Task 1: Bots da Fase 3

**Files:**
- Modify: `../Nanobo-testes/harness_combate.c` (novo `bot3_game`, `run_bots3`, comando `bots3` no `main`)
- Modify: `docs/game-design/ensino-e-aprendizagem.md` (subseção "Bots da Fase 3 (28/11)")

**Interfaces:**
- Consumes: as funções públicas de `gameplay.h` (`reset_match`, `start_next_phase`, `update_match`, `scan_at`, `shoot_toward`, `select_tool`, `threats_left`, `phase_completed`, `patient_vitals`, `progress.spore_bursts`, `agents[]`, `agents_total`).
- Produces: comando `harness.exe bots3 N VITAIS` que imprime `leitor: vence ... rajadas de esporos por partida ...` e `chute : ...`, no formato de `run_bots2`.

- [ ] **Step 1:** Escrever `bot3_game(int reader, unsigned int seed, float vitals, BotStats* stats)` levando o jogo à Fase 3 do mesmo jeito que `bot2_game` chega à Fase 2 (`reset_match`, `start_next_phase` duas vezes, vitais forçados para `VITAIS` antes da segunda chamada para a carga de esporos), com fechamento dos cards pendentes (`dismiss_card` até `pending_card() == CARD_NONE`), limite de 300 s, mesma visão, mira e reação dos bots existentes. Leitor: escaneia até a camada 2 antes de atirar, usa `LASER_PERFORATE` (`select_tool(1)`) em fungo, vai antes nas colônias de bolor (`SPECIES_MOLD`) e depois nas leveduras e esporos. Chute: não escaneia; a cada disparo sorteia `select_tool(1)` ou `select_tool(2)`.
- [ ] **Step 2:** `run_bots3(int games, float vitals)` com sementes `3000u + g` e a linha de saída com vitórias, mortes, tempos esgotados, `rajadas de esporos por partida` (de `progress.spore_bursts`), tempo e vitais médios da vitória. Comando `bots3` no `main`.
- [ ] **Step 3:** Compilar o harness e rodar `./harness.exe` (os casos de hoje continuam 606/0), depois `./harness.exe bots3 1000 70` e `./harness.exe bots3 1000 50`. Esperado: as duas linhas impressas; o leitor vence mais que o chute (se não vencer, o bot está errado: corrigir o bot, não o jogo).
- [ ] **Step 4:** Registrar os números em `ensino-e-aprendizagem.md` como linha de base, sem meta de ajuste, e o comando no `AGENTS.md` (local, ignorado pelo git).
- [ ] **Step 5:** Commit: `git add docs/game-design/ensino-e-aprendizagem.md && git commit -m "docs: registra a linha de base dos bots da fase 3"`

### Task 2: Alerta compartilhado

**Files:**
- Modify: `src/gameplay/gameplay.h` (constante), `src/gameplay/gameplay.c` (`hit_projectiles`, novo `alert_kin`)
- Test: `../Nanobo-testes/harness_combate.c`
- Docs: `decisoes.md`, `gdd.md` (linha da IA)

**Interfaces:**
- Produces: `#define SHARED_ALERT_RANGE 160.0f` em `gameplay.h`; `static void alert_kin(int index)` em `gameplay.c`, chamado onde hoje "levar tiro acorda o invasor que vagava (#235)".

- [ ] **Step 1: testes que falham** — com `match_time = AI_GRACE_TIME`, dois cocos Gram+ a 100 px, tiro certo no primeiro: `check("tiro acorda o vizinho da mesma especie", agents[b].ai_state == AI_ALERT)`; vizinho a 300 px: `check("vizinho longe continua vagando", ... == AI_WANDER)`; vizinho Gram− a 100 px: `check("outra especie nao acorda", ... == AI_WANDER)`; vizinho em `AI_HOLD`: `check("bacteria segurada nao acorda pelo vizinho", ... == AI_HOLD)`; com `match_time = 1.0`: `check("alerta compartilhado espera a calma do inicio", ... == AI_WANDER)`.
- [ ] **Step 2:** Rodar o harness; os cinco falham ou o primeiro falha.
- [ ] **Step 3:** Implementar `alert_kin` com as regras da spec (§D5b).
- [ ] **Step 4:** Harness inteiro passa; rodar os bots das Fases 1, 2 e 3. Se a Fase 1 sair da meta, ajustar `SHARED_ALERT_RANGE` dentro de 120–200 e registrar o valor usado.
- [ ] **Step 5:** Docs e commit: `git commit -m "feat(gameplay): acorda os invasores da mesma especie perto do atingido"`

### Task 3: Pulso do scanner (D6, #209)

**Files:**
- Modify: `src/gameplay/gameplay.h`, `src/gameplay/gameplay.c` (`scan_at`, `reveal_layer`, `damage_player`, `fire`, `update_match`, `start_phase`)
- Modify: `src/ui/hud.c` (barra de progresso no cartão do scanner)
- Test: `../Nanobo-testes/harness_combate.c` (e os bots: o bot espera o pulso)
- Docs: `scanner.md` §pulsos, `decisoes.md`, `textos-do-jogo.md` se houver texto novo

**Interfaces:**
- Produces em `gameplay.h`: `#define SCAN_PULSE_TIME 0.75f`; `bool scan_pulse_active(void)`; `float scan_pulse_progress(void)` (0 a 1; 0 sem pulso); `int scan_pulse_target(void)` (-1 sem pulso).

- [ ] **Step 1: testes que falham** — `check("pulso nao revela na hora", layers == 0 logo depois de scan_at)`; depois de `run(SCAN_PULSE_TIME + 0.05)`: `check("pulso revela no fim", layers == 1)`; `check("nanobo parado durante o pulso", deslocamento < 1 px com key_right segurada)`; `check("sem disparo durante o pulso", nenhum projetil apos shoot_toward)`; dano de contato no meio: `check("pulso cancelado por dano nao revela", layers == 0 && !scan_pulse_active())`; dano no mesmo quadro em que o pulso fecharia: mesma asserção; alvo afastado além de `SCAN_RANGE`: `check("alvo fora do alcance cancela o pulso", ...)`; dois `scan_at` seguidos: `check("dois cliques nao enfileiram camadas", layers == 1 apos o pulso)`; `reset_match()` no meio: `check("reset zera o pulso", !scan_pulse_active())`; card pendente: `check("card congela o pulso", progresso igual antes e depois de run com card aberto)`.
- [ ] **Step 2:** Rodar; falham.
- [ ] **Step 3:** Implementar conforme a spec (§D6): `scan_at` só inicia o pulso; `update_match` conta o tempo (depois do retorno do card), zera a velocidade e o pedido de direção do Nanobô enquanto ativo, cancela pelas condições e revela no fim com `reveal_layer`; `damage_player` que tira integridade cancela; `fire` recusa durante o pulso.
- [ ] **Step 4:** Ajustar os bots para esperar o fim do pulso antes de clicar de novo; harness inteiro passa (os casos antigos de scan passam a rodar o pulso antes de conferir a camada). Rodar os bots; fora da meta, `SCAN_PULSE_TIME` dentro de 0,5–0,75.
- [ ] **Step 5:** `hud.c`: barra de progresso no cartão do scanner enquanto `scan_pulse_active()`, com a largura proporcional a `scan_pulse_progress()`; build Debug e Release; captura do cartão com o pulso pela metade (Debug, `../Nanobo-testes/qa_jogo.ps1`).
- [ ] **Step 6:** Docs e commit: `git commit -m "feat(gameplay): faz o scan custar um pulso de 0,75 s parado"`

### Task 4: Encontros compostos e composição sorteada (D7)

**Files:**
- Modify: `src/entities/entities.h` (`Role`, `EncounterSlot`, `Encounter`, campos novos em `Phase`, `ROOM_COUNT`, `ROOM_W`), `src/entities/entities.c` (modelos e combinações da spec)
- Modify: `src/gameplay/gameplay.c` (`place_agents` e o bloco das células livres em `start_phase`; nascimento do Nanobô em (96, 256)); `src/entities/entities.c` (posição inicial do `player`)
- Test: harness (bot_route e casos que dependem do nascimento em (960, 256))
- Docs: `gdd.md` (pontos de nascimento), `decisoes.md`, `fase2-virus.md` (vizinha)

**Interfaces:**
- Produces em `entities.h`:
  - `#define ROOM_COUNT 3`, `#define ROOM_W 640`, `#define PLAYER_START_X 96.0f`, `#define PLAYER_START_Y 256.0f`
  - `typedef enum { ROLE_COCCUS, ROLE_BACILLUS, ROLE_CELL, ROLE_INFECTED_CELL, ROLE_YEAST, ROLE_MOLD } Role;`
  - `typedef struct { Role role; float dx; float dy; } EncounterSlot;`
  - `#define ENCOUNTER_SLOTS 3` e `typedef struct { int count; EncounterSlot slots[ENCOUNTER_SLOTS]; } Encounter;`
  - em `Phase`: `const Encounter* encounters; int encounter_count;`
- Produces em `gameplay.h`: `int agent_room(int index);` (faixa 0–2 pelo x do agente) e `float room_anchor_x(int room); float room_anchor_y(int room);` (âncoras sorteadas da fase atual).

- [ ] **Step 1: testes que falham** — em 1000 sementes por fase: `check("cada faixa recebe um encontro", toda faixa tem pelo menos um agente da composicao)`; `check("composicao da fase 1 nao muda", 3 Gram+, 3 Gram-, 3 cocos, 3 bacilos, 3 celulas)`; `check("fase 2 mantem tres celulas infectadas e duas livres")`; `check("fase 3 mantem 4 leveduras, 2 bolores e 3 celulas")`; `check("celula livre da fase 2 fica a NEIGHBOR_GAP da infectada", |dx| == 140 && dy == 0)` no modelo V1; `check("agentes dentro da faixa e longe da borda")`; `check("bacteria do tutorial varia de especie", em 1000 sementes aparece mais de uma especie)`; `check("nanobo nasce em (96, 256)")`.
- [ ] **Step 2:** Rodar; falham.
- [ ] **Step 3:** Dados dos modelos e combinações exatamente como a spec (§D7). `place_agents`: sorteia âncoras, sorteia modelos até a soma de papéis bater com a composição (no máximo 64 tentativas; um `_Static_assert` ou teste garante que existe combinação), embaralha as faixas, atribui a cada vaga um membro sorteado do papel. O tutorial continua no `TUTORIAL_OFFSET` do Nanobô. Remove `valid_points` e `NUM_VALID_POINTS` (e o assert que os usa).
- [ ] **Step 4:** Atualizar `bot_route` (rota da esquerda para a direita pelas âncoras) e os casos do harness que assumem o nascimento antigo; harness inteiro passa; bots das três fases. Fora da meta: as âncoras e os deslocamentos dos modelos podem ser ajustados em até 40 px; registrar.
- [ ] **Step 5:** Build Debug/Release, captura do começo das três fases, docs e commit: `git commit -m "feat(gameplay): troca os pontos fixos por encontros compostos por faixa"`

### Task 5: Salas, paredes e portas (D8a)

**Files:**
- Create: `src/gameplay/dungeon.c` (estado das portas e das salas, colisão círculo × retângulo)
- Modify: `src/entities/entities.h` (`Wall`), `src/gameplay/gameplay.h` (API); a geometria (paredes, pilares e portas da spec, iguais nas três fases) é uma tabela `static const` em `dungeon.c`, `src/gameplay/gameplay.c` (chamadas em `start_phase`, `update_match`, projéteis, tiros inimigos, hifa, pouso do esporo, movimento dos agentes)
- Modify: `Nanobo.vcxproj`, `Nanobo.vcxproj.filters`, `../Nanobo-testes/build_harness.sh`, `.agents/skills/beginner-like-code/SKILL.md`
- Test: harness (casos e bots passando pelas portas)
- Docs: `gdd.md`, `decisoes.md`, `textos-do-jogo.md` (as duas mensagens)

**Interfaces:**
- Produces em `entities.h`: `typedef struct { float x0; float y0; float x1; float y1; } Wall;`, `#define WALL_THICK 32`, `#define DOOR_Y0 192.0f`, `#define DOOR_Y1 320.0f`, `#define ROOM_ENTER_MARGIN 48.0f`.
- Produces em `gameplay.h` (implementados em `dungeon.c`):
  - `void dungeon_start_phase(void);` (portas abertas, nenhuma sala contida nem travada)
  - `void dungeon_update(void);` (trava e destrava; chamada no `update_match` depois do movimento)
  - `int solid_count(void); Wall solid_at(int i);` (paredes, pilares e portas fechadas da fase atual, na ordem: paredes, pilares, portas)
  - `int door_count(void); Wall door_rect(int i); bool door_closed(int i);`
  - `int room_of(float x); bool room_locked(int room); bool room_contained(int room);`
  - `bool point_in_solid(float x, float y);`
  - `bool circle_hits_solid(float x, float y, float r);`
  - `void push_out_of_solids(float* x, float* y, float r);`

- [ ] **Step 1: testes que falham** — `check("nanobo nao atravessa a parede", x < 624 - PLAYER_RADIUS + 1 depois de correr para a direita fora da porta)`; `check("nanobo passa pela porta aberta")`; `check("entrar na sala com ameaca fecha as portas")`; `check("sala contida abre as portas")`; `check("sala contida nao trava de novo")`; `check("sala abre com so resistentes sem reserva")`; `check("projetil some na parede")`; `check("tiro preso na parede some")` (toxina disparada contra a parede); `check("hifa para antes da parede")`; `check("esporo nao pousa em parede")`; `check("nenhum agente nasce em parede", 1000 sementes x 3 fases)`; `check("destino alcancavel", o bot leitor chega ao destino numa fase sem ameacas)`.
- [ ] **Step 2:** Rodar; falham.
- [ ] **Step 3:** Implementar `dungeon.c` e as chamadas, com a geometria e as regras da spec (§D8a); mensagens pelo `set_feedback` existente (expor um wrapper em `gameplay.h` só se necessário). Se algum modelo do D7 cair num pilar, mover o pilar dentro da sala (a spec fixa o canto; registrar a mudança).
- [ ] **Step 4:** Bots atravessam pelas portas (rota com pontos de porta em y 256); harness inteiro passa; bots das três fases; registrar o efeito. Fora da meta da Fase 1, ajustar primeiro `DOOR_Y0/DOOR_Y1` (porta até 192 px) e depois os deslocamentos do D7; registrar.
- [ ] **Step 5:** Desenho provisório: `world.c` desenha cada sólido como retângulo cheio na cor do HUD (a arte vem na Tarefa 6); build Debug/Release; captura com uma porta fechada.
- [ ] **Step 6:** Docs e commit: `git commit -m "feat(gameplay): divide a fase em salas com paredes e portas que fecham"`

### Task 6: Arte da geometria por órgão (D8b)

**Files:**
- Create: `../Nanobo-testes/gerar_paredes.lua`, `assets/sprites/parede_fase1.png`, `parede_fase2.png`, `parede_fase3.png` (32×32), `assets/sprites/porta.png` (32×64, quadro 0 fechada, quadro 1 aberta)
- Modify: `src/main.c` (`load_resources`, `free_resources`), `src/render/render.h`, `src/render/world.c` (ladrilhar `solid_at` e desenhar `door_rect`), `assets/catalogo-recursos.md`, `instalador/Nanobo.Instalador.vdproj`, `docs/planejamento/qa-memoria.md`

**Interfaces:**
- Consumes: `solid_count`, `solid_at`, `door_count`, `door_rect`, `door_closed`, `current_phase` (Tarefa 5).

- [ ] **Step 1:** Escrever `gerar_paredes.lua` no estilo de `gerar_mapa_fase3.lua` (paleta e luz no alto à esquerda dos mapas da fase): vaso (endotélio rosado sobre músculo), cartilagem (anel azulado-pérola), septo alveolar (rosa-claro com capilar vermelho). Gerar com `"/c/Program Files/Aseprite/bin/aseprite.exe" -b --script ../Nanobo-testes/gerar_paredes.lua`. Conferir tamanhos (32×32 e 32×64).
- [ ] **Step 2:** Carregar os quatro PNG em `load_resources` (falha de carga sai com 1, como os outros), liberar em `free_resources`, desenhar: ladrilho da fase repetido em cada sólido que não é porta; porta fechada com o quadro 0 esticado na altura da porta, aberta com o quadro 1 translúcido. A ordem de desenho é a dos mapas: depois do fundo, antes dos agentes.
- [ ] **Step 3:** Build Debug/Release com 0 avisos; capturas das três fases com uma porta fechada e uma aberta (`qa_jogo.ps1`, teclas de QA `F`/`ENTER` para passar de fase); medir a memória do Release com `medir_memoria.ps1` iniciado antes do jogo; pico ≤ 100 MB registrado em `qa-memoria.md`.
- [ ] **Step 4:** `catalogo-recursos.md`, entradas no `.vdproj`; `powershell -NoProfile -ExecutionPolicy Bypass -File instalador\gerar_instalador.ps1 -SemBuild` confere a lista (o `.msi` gerado fica em `dist/`, ignorado pelo git).
- [ ] **Step 5:** Commit: `git commit -m "feat(render): desenha paredes, pilares e portas com a arte de cada orgao"`

### Task 7: Rota pelo corpo (D8c)

**Files:**
- Modify: `src/scenes/scenes.h` (`GAME_SCENE_ROUTE` entre `GAME_SCENE_HOWTO` e `GAME_SCENE_EXIT`), `src/core/game.c` (transições e limite superior)
- Modify: `src/gameplay/gameplay.h/.c` (ordem das fases, custos de espera, carga de esporos generalizada, cards novos)
- Modify: `src/ui/screens.c` (tela da rota; Resultados "a seguir: escolha a rota"), `src/ui/ui_kit.c` (botões da rota; textos dos cards novos), `src/ui/ui.h`, `src/ui/layout.h`, `src/main.c` (desenho e entrada da cena; carga do `corpo.png`)
- Create: `assets/sprites/corpo.png` (gerado por `../Nanobo-testes/gerar_corpo.lua`), entrada no `.vdproj` e no catálogo
- Test: harness (cenas e regras)
- Docs: `fluxo-estados.md`, `gdd.md`, `fase3-fungos.md` (carga), `decisoes.md`, `textos-do-jogo.md`

**Interfaces:**
- Produces em `gameplay.h`:
  - `#define ROUTE_WAIT_LYSOGENIC 3.0f`, `#define ROUTE_WAIT_SPORES 1`
  - `bool route_choice_pending(void);` (true depois da Fase 1, antes de escolher)
  - `int route_option(int k);` (k = 0 ou 1: índice da fase, 1 = vírus, 2 = fungos)
  - `void choose_route(int phase_index);` (fixa a ordem: a escolhida em 2º, a outra em 3º)
  - `int phase_position(int phase_index);` (1, 2 ou 3 na ordem jogada)
  - `CARD_INTERLUDE_2_LATE` e `CARD_INTERLUDE_3_EARLY` no `ConceptCard`, antes de `CARD_COUNT`
- `start_next_phase()` passa a seguir a ordem escolhida; `has_next_phase()` continua certo nas duas ordens.

- [ ] **Step 1: testes que falham** — `check("resultados da fase 1 vao para a rota", game_set_scene(GAME_SCENE_ROUTE) aceita a partir de RESULTS)`; `check("rota vai para o jogo")`; `check("depois da segunda fase nao ha rota")`; `check("escolher fungos joga a fase 3 em segundo", current_phase() == 3 depois de choose_route(2) e start_next_phase())`; `check("virus por ultimo comeca 3 s mais curto", lysogenic_timer do primeiro virus == LYSOGENIC_TIME - 3)`; `check("fungos por ultimo ganham um esporo", spore_load_current() == spore_load(...) + 1, com teto)`; `check("esporos usam os vitais da fase anterior", fungos em 2o com vitais 55 no fim da fase 1 abrem com spore_load(55, reserva))`; `check("interludio do virus em terceiro usa o card proprio")`; `check("ordem de hoje nao muda os interludios")`.
- [ ] **Step 2:** Rodar; falham.
- [ ] **Step 3:** Regras e cena conforme a spec (§D8c). A tela da rota: título, `corpo.png` centrado com o órgão tratado marcado, vitais atuais, os dois botões e uma linha de custo embaixo de cada um ("deixar o pulmão por último: +1 esporo no chão" / "deixar as vias aéreas por último: vírus 3 s mais cedo"); setas, ENTER e clique como nas outras telas. `corpo.png`: silhueta de 160×320 no estilo da arte do hospital, gerada por `gerar_corpo.lua` no Aseprite batch.
- [ ] **Step 4:** Harness inteiro e bots; build Debug/Release; capturas: Resultados da Fase 1, rota com foco em cada botão, interlúdio de cada ordem.
- [ ] **Step 5:** Docs (fluxo de estados com a cena nova) e commit: `git commit -m "feat: deixa o jogador escolher a rota pelo corpo depois da fase 1"`

### Task 8: Protocolos (D8d) e menu em duas linhas

**Files:**
- Modify: `src/gameplay/gameplay.h/.c` (estado dos protocolos, valores efetivos, pontuação final), `src/ui/ui_kit.c` (`menu_items` em duas linhas, ação por rótulo, painel), `src/ui/screens.c` (painel e linha na Vitória), `src/ui/layout.h`, `src/main.c` (teclas 1–4 com o painel aberto)
- Test: harness
- Docs: `gdd.md`, `decisoes.md`, `textos-do-jogo.md`

**Interfaces:**
- Produces em `gameplay.h`:
  - `typedef enum { PROTOCOL_FAST_DIVISION, PROTOCOL_SINGLE_RESERVE, PROTOCOL_SHORT_CYCLE, PROTOCOL_FAST_HYPHA, PROTOCOL_COUNT } Protocol;`
  - `void protocol_set(Protocol p, bool on); bool protocol_active(Protocol p); int protocol_count(void);`
  - `float division_time_base(void); int reserve_charges_max(void); float lysogenic_time_base(void); float hypha_time_base(void);` (9 / 1 / 7 / 3,5 com o protocolo, as constantes sem ele)
  - `#define PROTOCOL_SCORE_BONUS 0.25f` e `int protocol_final_score(int base);` (base × (1 + 0,25 × ativos), arredondado para baixo)

- [ ] **Step 1: testes que falham** — `check("sem protocolo os valores sao os de hoje")`; para cada protocolo: `check("divisao acelerada divide em 9 +- 3 s")`, `check("reserva unica tem uma carga")`, `check("ciclo curto tem lisogenico de 7 s")`, `check("hifa veloz cresce a cada 3,5 +- 1 s")`; `check("selo da reserva usa o total do protocolo")`; `check("pontuacao final soma 25% por protocolo", protocol_final_score(300) == 450 com dois ativos)`; `check("reset_match nao desliga protocolo")`.
- [ ] **Step 2:** Rodar; falham.
- [ ] **Step 3:** Trocar cada uso de `DIVISION_TIME`, `RESERVE_CHARGES`, `LYSOGENIC_TIME`, `HYPHA_TIME` nas regras pelos valores efetivos; aplicar `protocol_final_score` na entrada da Vitória (`activate_button`, caso `GAME_SCENE_RESULTS`, antes do `ranking_qualifies`).
- [ ] **Step 4:** Menu em duas linhas (spec, "Menu final"), já com as posições das seis vagas; nesta tarefa entram INICIAR, PROTOCOLOS, COMO JOGAR e RECORDES, e a ação passa a ser escolhida pelo rótulo (`strcmp`). Painel dos protocolos: título, as quatro linhas com `[1]`–`[4]`, estado ligado/desligado e o efeito, a linha do bônus total, "enter ou esc fecha". Vitória: "protocolos: N (+X%)" quando N > 0.
- [ ] **Step 5:** Harness, bots sem protocolo (iguais aos da Tarefa 7) e uma linha de cada fase com todos ligados (registrar); build; capturas do menu e do painel; docs e commit: `git commit -m "feat: acrescenta protocolos opcionais com bonus de pontos"`

### Task 9: Semente diária (D8e)

**Files:**
- Modify: `src/gameplay/gameplay.h/.c` (`daily_seed`, estado do desafio), `src/ui/ui_kit.c` (botão DESAFIO DO DIA), `src/ui/screens.c` (linha na Vitória e no briefing), `src/main.c` (data de hoje e `srand`)
- Test: harness
- Docs: `gdd.md`, `decisoes.md`, `textos-do-jogo.md`

**Interfaces:**
- Produces em `gameplay.h`: `unsigned int daily_seed(int year, int month, int day);` (determinística, sem relógio), `void set_daily_challenge(bool on, int day, int month); bool daily_challenge(void); int daily_day(void); int daily_month(void);`

- [ ] **Step 1: testes que falham** — `check("mesma data, mesma semente")`; `check("datas diferentes, sementes diferentes", em 366 dias de 2026 nao ha repeticao)`; `check("mesma semente, mesma disposicao", srand(daily_seed(2026,12,2)); reset_match() duas vezes dao os mesmos x, y, especie e variante de todo agente)`.
- [ ] **Step 2:** Rodar; falham.
- [ ] **Step 3:** Implementar; o botão chama `srand(daily_seed(...))` com a data local de `time()`/`localtime_s`, liga o desafio e segue como INICIAR; INICIAR desliga o desafio e semeia pelo relógio como hoje (`main.c:1544`).
- [ ] **Step 4:** Harness; build; capturas do menu e da Vitória do desafio; docs e commit: `git commit -m "feat: acrescenta o desafio do dia com semente pela data"`

### Task 10: Diário no menu (D8f)

**Files:**
- Create: `src/gameplay/diary.c` (estado e arquivo)
- Modify: `src/gameplay/gameplay.h`, `src/gameplay/gameplay.c` (`dismiss_card` desbloqueia), `src/ui/ui_kit.c` (botão DIARIO, painel, reaproveitar `diary_entries` e a caixa de diálogo), `src/ui/screens.c`, `src/main.c` (caminho, carga no início, gravação ao sair de `GAME` e ao fechar)
- Modify: `Nanobo.vcxproj`, `.filters`, `build_harness.sh`, `SKILL.md` local
- Test: harness
- Docs: `gdd.md`, `decisoes.md`, `textos-do-jogo.md`, `docs/planejamento/release.md` (o arquivo fica depois da desinstalação, como o ranking)

**Interfaces:**
- Produces em `gameplay.h`: `void diary_set_path(const char* path); void diary_load(void); bool diary_save(void); void diary_unlock(ConceptCard card); bool diary_unlocked(ConceptCard card); int diary_unlocked_count(void);`

- [ ] **Step 1: testes que falham** — `check("card lido fica desbloqueado")`; `check("diario grava e le de volta")`; `check("arquivo ausente vale diario vazio")`; `check("arquivo vazio vale diario vazio")`; `check("cabecalho errado vale diario vazio")`; `check("numero fora da faixa e ignorado")`; `check("reset_match nao apaga o diario")`.
- [ ] **Step 2:** Rodar; falham.
- [ ] **Step 3:** Implementar no formato da spec (§D8f), com gravação por `.tmp` e troca como `ranking_save`. Painel DIARIO: lista das anotações desbloqueadas pelo título (o `title` de `diary_entries`), setas escolhem, ENTER abre as páginas, ESC volta; sem nenhuma, "nenhuma anotação ainda". Menu com as seis vagas da spec.
- [ ] **Step 4:** Harness; build; capturas do menu completo, do painel e de uma anotação aberta; conferir que `nanobo_diario.txt` aparece na pasta depois de uma partida (e não entra na distribuição: acrescentar `nanobo_diario*` aos proibidos do `instalador/montar_distribuicao.ps1`).
- [ ] **Step 5:** Docs e commit: `git commit -m "feat: guarda as anotacoes lidas e deixa reler o diario pelo menu"`

### Task 11: Calibração final, regressão da branch e documentação

**Files:**
- Modify: `docs/game-design/ensino-e-aprendizagem.md`, `decisoes.md`, `gdd.md`, `docs/planejamento/qa-memoria.md`, `docs/planejamento/qa-regressao-final.md` (seção "Branch feat/evolucao-relatorio"), `README.md` (menu, controles e fases), `AGENTS.md` (local)

- [ ] **Step 1:** Bots das três fases sobre a branch inteira (1000 partidas, vitais 77 e 60 na Fase 2, 70 e 50 na Fase 3, com e sem protocolos); se a Fase 1 sair da meta, voltar ao botão da tarefa que mais mexeu (registrado nos relatórios) e ajustar.
- [ ] **Step 2:** Roteiro de telas (Debug, `qa_jogo.ps1`): menu com seis botões, cada painel, partida completa pelas duas rotas, Game Over e reinício; memória do Release com `medir_memoria.ps1` (pico ≤ 100 MB).
- [ ] **Step 3:** `conferir_textos.py` 0/0; Debug e Release com 0 avisos; harness inteiro.
- [ ] **Step 4:** Documentos atualizados com os números finais; o README explica o menu novo; `qa-regressao-final.md` ganha a seção da branch com o que foi e o que não foi verificado.
- [ ] **Step 5:** Commit: `git commit -m "docs: registra a calibracao e a regressao da evolucao do relatorio"`
