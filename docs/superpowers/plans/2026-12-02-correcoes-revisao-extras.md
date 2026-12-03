# Correções da revisão dos extras (plano, 02/12)

## Contexto
- **Origem:** a revisão em dois eixos de `feat/nanobo3` contra `master` (12 commits, 31 arquivos).
  - Os achados foram conferidos no código.
  - A spec é `docs/superpowers/specs/2026-12-02-extras-design.md`.
- **Decisões do dono (02/12, noite):**
  - O resultado do G6PD vira **conversa**.
  - A linha do mecanismo vale **por arma**: some depois de 3 acertos e volta depois de 2 erros seguidos.
  - Os extras de balanceamento ficam e são **registrados**.
  - O nome da arma vem de **uma função só**: longo no aviso, curto na roda só se não couber.
- **Prazo:** tudo entra antes do teste jogando da manhã de 03/12. Esse teste já cobre a roda, o inventário e o G6PD.
- **Execução:**
  - Ramo `fix/revisao-extras`, saído de `feat/nanobo3`, nesta árvore.
  - Um subagente por tarefa, com revisão entre elas.
  - Um commit por tarefa, só com o assunto (Conventional Commits, em português, sem corpo).
  - No fim, `merge: integra revisao-extras` em `feat/nanobo3`.
  - **Sem push.**
- **Testes:** ficam fora do repositório, em `../Nanobo-testes/t3`. Antes de editar um `t_*.c`, guarde uma cópia `.bak-2026-12-02b`.

## Tarefas, em ordem de prioridade

### T1 — O centro da roda não pode nomear o alvo (spec, achado c1)
**Arquivo:** `src/gameplay/gameplay.c:11304-11334` (`wheel_mechanism_text`).

**Textos que mudam** (até 34 caracteres, só o mecanismo):

| Laser | Hoje | Novo |
|---|---|---|
| `LASER_RESERVE` | mata a resistente | antibiótico de última linha |
| `LASER_NEUTRALIZE` | anticorpo: prende o vírus livre | anticorpos grudam e bloqueiam |
| `LASER_LYSE` | destrói a célula infectada lida | rompe a membrana por dentro |
| `LASER_PERFORATE` | abre poros no fungo | abre poros na membrana |
| `LASER_SCALPEL` | corta fibrina e hifas | lâmina: corte físico |
| `LASER_SCHIZONTICIDE` | age no esquizonte | bloqueia a digestão do heme |
| `LASER_RADICAL` | atinge o hipnozoíto | estresse oxidativo no parasita |
| `LASER_TRYPANOCIDE` | age no tripomastigota | gera radicais livres |

Ruptura, Dissolução, Espectro estreito e Combinado ficam como estão.

**Mudanças:**
- Atualizar o comentário acima da função.
- Atualizar os IDs correspondentes em `docs/game-design/textos-do-jogo.md` (texto e contagem).

**Teste** (`t_roda.c`, perto da linha 100): para cada laser, a linha não contém nenhuma destas palavras: `Gram`, `vírus`, `célula`, `fungo`, `resistente`, `esquizonte`, `hipnozoíto`, `tripomastigota`, `hifa`.

**Commit:** `fix(ui): linha do mecanismo da roda sem nomear o alvo`

### T2 — G6PD: o resultado vira conversa e a arma é anunciada (spec, achados a1 e a3)
**Conversa nova** em `src/ui/dialogue_texts.c`:
- `g6pd_malaria_lines` com `{ SPEAKER_DOCTOR, "G6PD normal: a primaquina é segura para a Ana." }`.
- `CONVERSATION_ROW(g6pd_malaria)` junto das `item_*` (perto da linha 506).
- Em `conversation_title` (linha 802), um ramo `g6pd_` que devolve `"Exame · G6PD"`.

**Em `src/gameplay/items.c`:**
- Extrair de `collect()` (linhas 375-387) a função `static void announce_organ_weapon(void)`. Ela pede a conversa `item_<chave>` e mostra `"[4] " + laser_name(...)` (ver T5).
- O `static char item_toast[64]` sai do bloco solto e vai para o topo do arquivo.
- No primeiro exame, `g6pd_exam_press` (linha 614):
  1. chama `conversation_request("g6pd_malaria")`;
  2. chama `announce_organ_weapon()`, que já enfileira a conversa `item_malaria` e mostra o aviso "[4] Cura radical".
- Com o exame já feito, apertar E de novo repete o resultado como aviso, como faz hoje.
- O id da conversa sai da chave do caso, com `snprintf("g6pd_%s")`.
- `grant_organ_item` (a entrada no chefe sem passar pela sala) continua sem conversa. A spec só pede o texto da equipe, e esse texto já existe.

**Mudanças nos textos:**
- Registrar em `textos-do-jogo.md` a linha nova e o título "Exame · G6PD".
- O aviso "G6PD normal: …" fica só para a repetição.

**Teste** (`t_g6pd.c`, linhas 226-247):
- O primeiro exame deixa a fila de conversas com `g6pd_malaria` e depois `item_<chave>`, nessa ordem (`conversation_take`).
- O aviso é "[4] Cura radical".
- No segundo E, o aviso contém "G6PD normal".

**Commit:** `fix(malaria): resultado do G6PD em conversa e arma anunciada no exame`

### T3 — O aviso "o Pulso agora fica no F" sai sem depender do Q (spec, achado a4)
**Hoje:** o aviso só sai em `inventory_cycle_next` (`items.c:998-1004`), quando o jogador aperta Q (`main.c:2374-2380`).

**Mudanças:**
- Criar `bool inventory_pulse_tip_take(void)` em `items.c`/`items.h`. Ela devolve `true` uma vez por partida, com a flag `pulse_tip_shown` (já zerada na linha 242), e só quando o Pulso está no inventário.
- O `main.c` chama a função a cada quadro de `GAME`, sem diálogo nem card na tela. Quando ela devolve `true`, chama `show_feedback("o Pulso agora fica no F")`.
- O caminho do Q continua e usa a mesma flag, então o aviso nunca sai duas vezes.
- O texto não muda e já está registrado.

**Teste** (`t_inventario.c`):
- A função devolve `true` uma vez e depois `false`.
- Depois de um Q que já mostrou o aviso, ela devolve `false`.
- Depois de `reset_match`, ela devolve `true` de novo.

**Commit:** `fix(ui): aviso do Pulso no F aparece uma vez por partida sem depender do Q`

### T4 — A linha do mecanismo vale por arma: 3 acertos e 2 erros (spec, achado a2)
**Em `src/gameplay/gameplay.c:11336-11389`:**
- Trocar o `wheel_hint` por um estado por órgão com:
  - `int hits[LASER_COUNT]`;
  - `int miss_streak[LASER_COUNT]`;
  - `int organ`.
- Criar `void wheel_hint_record(Laser laser, bool correct)`:
  - um acerto soma 1 em `hits` e zera `miss_streak`;
  - um erro soma 1 em `miss_streak`;
  - quando `miss_streak >= WHEEL_HINT_MISSES` (2), `hits` volta a 0 e `miss_streak` zera.
- Criar `bool wheel_hint_visible(Laser laser)`. Ela devolve `hits[laser] < WHEEL_HINT_HITS` (3) e zera o estado quando o `phase_index` muda.
- Em `gameplay.h:435-436`, `WHEEL_HINT_OPENS` e `WHEEL_HINT_RETURNS` saem, e entram `WHEEL_HINT_HITS 3` e `WHEEL_HINT_MISSES 2`.
- `wheel_hint_open` e `wheel_hint_open_now` saem.

**Como contar** (sem mexer nos cerca de 15 lugares que já contam):
- Em `hit_projectiles()` (linha 1981), guardar antes do laço:
  - o laser do projétil em vigor;
  - os valores de `progress.correct_decisions` e `progress.wrong_decisions`.
- No topo de cada volta do laço, antes do `continue` dos inativos, creditar a diferença ao laser guardado e guardar os valores do novo projétil.
- Depois do laço, creditar uma última vez.
- Os acertos no chefe passam por `boss_hit`, que fica dentro desse laço, então também contam.

**Em `src/main.c`:**
- Sai o `wheel_show_hint` (linhas 1436, 1459, 1561 e 1838).
- `draw_wheel` deixa de receber a flag.
- Em `src/ui/hud.c:1201`, só se desenha `wheel_mechanism_text(picked)` quando `wheel_hint_visible(picked)` é verdadeiro.

**Teste:** reescrever `t_roda.c:77-85` para cobrir:
- a linha aparece com 0, 1 e 2 acertos e some no 3º;
- um erro isolado não a traz de volta;
- dois erros seguidos trazem;
- um acerto entre os erros zera a sequência;
- as armas não se misturam;
- trocar de órgão zera tudo.

**Commit:** `fix(gameplay): linha do mecanismo some por acertos e volta por erros da mesma arma`

### T5 — O nome da arma vem de uma função só (padrões, smell 2)
**Em `src/gameplay/gameplay.c`/`gameplay.h`** (regra pura, testável no t3):
- `const char* laser_name(Laser)` devolve "Tratamento combinado" para `LASER_COMBINED`.
- `const char* laser_short_name(Laser)` devolve "Combinado" para `LASER_COMBINED` e o mesmo que `laser_name` para as outras.

**Saem as cópias:**
- `wheel_name` em `hud.c:1074-1106`;
- o `static laser_name` de `screens.c:253-284`;
- `organ_weapon_name` em `items.c:328-350`.

**Na roda:**
- A fatia usa `laser_name`.
- Ela passa a `laser_short_name` só se `ui_text_width(nome)` passar da largura livre do lado da fatia.
- A largura livre é uma constante nova `WHEEL_NAME_MAX_W` em `hud.c`, calculada a partir do `wheel_name_at` e do painel.

**No fichário** (`screens.c:1540, 1547`):
- O nome passa a ser "Tratamento combinado".
- Conferir com `ui_text_width` que ele cabe no título. Se não couber, o fichário usa `laser_short_name`.

**Mudanças nos textos:** registrar em `textos-do-jogo.md` o nome longo no fichário e no aviso "[4]".

**Teste** (`t_roda.c` ou `t_items.c`): os dois nomes de `LASER_COMBINED`, e para as outras armas `laser_short_name == laser_name`.

**Commit:** `refactor(ui): nome da arma vem de uma funcao so`

### T6 — Detalhes de padrão (padrões, achados 1 e 6)
- **Transições do inventário:**
  - Em `docs/planejamento/fluxo-estados.md`, uma linha `INVENTORY` com GAME→INVENTORY pela tecla I.
  - A saída INVENTORY→GAME usa as teclas que `main.c:2569`/`3256` já tratam. Conferir quais são antes de escrever.
  - Na linha `GAME`, acrescentar "I → `INVENTORY`".
  - Atualizar a seção "Allowed transitions" do `AGENTS.md`. Essa mudança é só local, porque o arquivo está no `.gitignore`.
- **Assinatura:** em `src/render/world.c:1277`, `void draw_interact_prompt()` passa a `void draw_interact_prompt(void)`.
- **Texto da Cura radical no códex:** `codex.c:321` tem cerca de 150 caracteres.
  - Medir no códex se o texto quebra dentro da ficha.
  - Só encurtar se transbordar. Nesse caso, registrar em `textos-do-jogo.md`.

**Commits** (um por assunto):
- `docs: inclui o inventario no fluxo de estados`
- `style(render): draw_interact_prompt com prototipo void`
- se o texto do códex precisar encurtar: `fix(ui): texto da cura radical cabe na ficha do codex`

### T7 — Registrar o que entrou além da spec (achados b1-b3, c2 e a5)
**Na spec `2026-12-02-extras-design.md`, nova seção "Decisões de 02/12 durante a construção":**
- **Dano de contato:**
  - ×0,75 no primeiro órgão e ×1,2 nos demais (`gameplay.h:255,257`).
- **Aviso fixo de 0,6 s (`TELEGRAPH_TIME`):**
  - vale para a levedura, o merozoíto e o micobactério;
  - o `BACILLUS_RECOVERY` é de 0,8 s.
- **Dica de perigo do Pulso:** `pulse_hint_due`/`draw_pulse_hint`.
- **Faixa do jato:** fica acesa durante todo o `veg_jet_timer`, não só no começo da sístole. Isso é aceito.
- **Segurar com barra:** o caminho existe, mas o posto de exame é toque. O primeiro dispositivo irreversível vai usá-lo.

No `docs/game-design/decisoes.md`, uma entrada curta que aponta para essa seção.

**Commit:** `docs: registra decisoes de balanceamento dos extras`

## O que não vai ser corrigido
| Achado | Motivo |
|---|---|
| `items.c` grande demais e a roda dividida em três arquivos | Refatorar na véspera da apresentação traz risco sem ganho para o jogador. Fica registrado como dívida. |
| O mesmo `switch` em `codex_weapon_text`/`wheel_mechanism_text` | Os textos são diferentes de propósito: um é a ficha, o outro a linha curta. |
| `typedef struct` em linha única no `options.h` | É o estilo que já existia na linha original. O AGENTS.md proíbe reformatar. |

## Verificação
1. **Build Debug x64** com o MSBuild do `AGENTS.md`: a última linha deve ser `-> ...\x64\Debug\Nanobo.exe`, com **0 warnings**. Antes, feche o `Nanobo.exe`.
2. **Release** também com 0 warnings.
3. **t3:** `NANOBO_SRC="<raiz>" bash ../Nanobo-testes/t3/build_tests.sh`, com todas as áreas passando. Se o `.sh` falhar pelo cmd, rode o `build.bat` gerado pelo caminho completo.
4. **Harness antigo:** `bash ../Nanobo-testes/build_harness.sh` sem nenhuma falha.
5. **Textos:** `python ../Nanobo-testes/conferir_textos.py` sem string desenhada fora do registro.
6. **CRLF:** em cada arquivo tocado, as duas contagens são iguais, com o comando do `AGENTS.md`.
7. **Acréscimos ao roteiro do teste jogando de 03/12 de manhã:**
   - roda aberta com o centro mostrando só o mecanismo;
   - a linha some depois de 3 acertos com a mesma arma e volta depois de 2 erros;
   - o posto de G6PD abre a conversa "G6PD normal…", depois a conversa da Cura radical e o aviso "[4] Cura radical";
   - o aviso do Pulso no F sai sozinho na primeira entrada;
   - o nome longo e o curto do Combinado no caso da TB.
