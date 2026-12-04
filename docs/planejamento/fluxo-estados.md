# Nanobô — Estados e transições principais

Este documento define o fluxo geral da máquina de estados previsto em #7/#98. As transições específicas entre telas e fases serão integradas pela #20 e suas subtarefas.

## Estados

| Estado | Entrada | Saída permitida |
|---|---|---|
| `MENU` | Inicialização do jogo, volta do `HOWTO`, do `CODEX` e de `OPTIONS`, e volta da `VICTORY`/`GAME OVER`/`PAUSE` | JOGAR → `CASES`; FICHÁRIO → `CODEX`; COMO JOGAR → `HOWTO`; RECORDES abre painel; OPÇÕES → `OPTIONS`; SAIR → `EXIT` |
| `CASES` | JOGAR no `MENU` | O cartão escolhido abre a ficha e a conversa → `BRIEFING`; `ESC` → `MENU` |
| `BRIEFING` | Cartão de `CASES` | Terminar a ficha da abertura → `GAME`; `ESC` pula → `GAME` |
| `GAME` | Fim do briefing, retomada de `PAUSE`, `CONTINUE` aceito, fase seguinte de `RESULTS` ou `ROUTE` | `ESC` ou perda de foco → `PAUSE`; `I` → `INVENTORY`; órgão concluído → `RESULTS`; integridade ou vitais zerados → `CONTINUE` |
| `INVENTORY` | `I` em `GAME` (pausa a fase; o mundo fica congelado atrás do painel) | `I` ou `ESC` → `GAME`; `ENTER`, `ESPAÇO`, `F` ou clique escolhem o espaço e voltam → `GAME` |
| `CONTINUE` | Fim de `GAME` por dano | `ENTER` → `GAME` (recomeça o órgão; sem limite desde 03/12); `ESC` ou contador em 0 → `GAME OVER` |
| `PAUSE` | `ESC` ou perda de foco em `GAME`, volta do `HOWTO`/`CODEX` abertos por ela | Retomar → `GAME`; COMO JOGAR → `HOWTO`; FICHÁRIO → `CODEX`; VOLTAR AO MENU → `MENU` |
| `HOWTO` | COMO JOGAR no `MENU` ou na `PAUSE`; a cena grava a origem ao entrar | Voltar (`ESC`, ou avançar na última página) → a origem: `MENU` ou `PAUSE`, nunca a outra |
| `CODEX` | FICHÁRIO no `MENU` ou na `PAUSE`; a cena grava a origem ao entrar | Voltar (`ESC` ou VOLTAR) → a origem: `MENU` ou `PAUSE` |
| `RESULTS` | Conclusão de um órgão em `GAME` | Rota pendente (1º órgão do Léo) → `ROUTE`; há próximo órgão → `GAME`; último órgão → `VICTORY`, gravando a vitória do caso |
| `ROUTE` | `CONTINUAR` nos Resultados do 1º órgão do Léo (D8c) | Escolher `VIAS AEREAS` ou `PULMAO` → `GAME`, no órgão escolhido |
| `VICTORY` | Conclusão do último órgão do caso em `RESULTS` | `ENTER`/botão → `MENU` |
| `GAME OVER` | `CONTINUE` recusado ou contador em 0 | `ESCOLHER CASO` → `CASES`; `MENU` → `MENU` |
| `OPTIONS` | OPÇÕES no `MENU` | VOLTAR ou `ESC` → `MENU`, gravando `nanobo_opcoes.txt` |
| `EXIT` | SAIR no `MENU` | encerra o processo, como fechar a janela |

## Regras do fluxo

- `MENU` é o estado inicial. O menu tem seis botões em coluna (JOGAR, FICHÁRIO, COMO JOGAR, RECORDES, OPÇÕES e SAIR); RECORDES abre um painel com abas por caso, sem trocar de cena.
- Uma partida é um caso, do começo ao fim, sem save. `CASES` mostra os quatro pacientes; os casos 1 a 3 ficam abertos desde o início e o 4 (TB) abre quando os três primeiros forem vencidos uma vez (`nanobo_progresso.txt`; a tecla de QA libera sem gravar).
- Cada caso tem Top 10 próprio, em `nanobo_ranking_leo.txt`, `nanobo_ranking_malaria.txt`, `nanobo_ranking_chagas.txt` e `nanobo_ranking_tb.txt`; o `nanobo_ranking.txt` antigo fica no disco e não é importado.
- A pausa só pode ser solicitada durante `GAME`; retomar restaura `GAME` sem reiniciar o órgão. VOLTAR AO MENU abandona a partida.
- A conclusão de um órgão leva a `RESULTS`, que mostra a nota em carimbo, o detalhamento dos pontos, "O que anotei", os selos e a conversa do hospital. Depois do 1º órgão do Léo, `RESULTS` passa antes pela `ROUTE`, onde o jogador escolhe a ordem dos órgãos 2 e 3; o intestino é sempre o 4º. Os outros casos têm um órgão só.
- Quando a integridade do Nanobô ou os vitais do paciente zeram, `GAME` vai para `CONTINUE`, nunca direto para `GAME OVER`. A tela mostra TENTE NOVAMENTE? 9…0, um número por segundo (até 03/12, CONTINUAR?).
  - `ENTER` chama `use_continue()`: `restart_organ()` recomeça o órgão atual e a pontuação e os vitais voltam aos do começo do órgão, sem penalidade (TENTE NOVAMENTE, 03/12).
  - `ESC` ou o contador em zero levam a `GAME OVER`.
  - Desde 03/12 não há limite de tentativas: `continues_left()` e `CONTINUES_MAX` saíram do código.
- `GAME OVER` não grava recorde; só a `VICTORY` grava, depois da entrada de nome no Top 10 do caso, e marca `case_mark_won()` + `progress_save()`.
- Estados fora de `GAME` não atualizam a lógica da partida; `CONTINUE` e `GAME OVER` também não. O `CONTINUE` só corre o contador no `main.c`.
- Fechar a janela encerra o processo, sem exigir uma transição para outro estado; SAIR usa `EXIT` e faz o mesmo.

## Implementação atual (30/11/2026, Nanobô 3.0)

`src/core/game.c` implementa a tabela, `HOWTO` e `CODEX` incluídos. O enum `GameScene` (`src/scenes/scenes.h`) tem `MENU`, `BRIEFING`, `GAME`, `PAUSE`, `RESULTS`, `VICTORY`, `GAME_OVER`, `HOWTO`, `ROUTE`, `CASES`, `OPTIONS`, `CODEX`, `CONTINUE` e `EXIT`; qualquer par fora da tabela é ignorado pela máquina de estados. `game_set_scene()` aceita `EXIT` apenas a partir do `MENU`.

- `MENU → CASES → BRIEFING → GAME` é o caminho de toda partida. `BRIEFING` monta a ficha do caso escolhido (o Léo mantém a abertura aprovada de 26/11; os casos 2 a 4 usam `cases[]`) e `press_opening()` entra no órgão.
- `start_case(c)` zera a run, troca o Top 10 para o arquivo do caso e chama `reset_match()`, que entra no `organ_first`. O Léo joga quatro órgãos (`phase_count()` 4: sangue, vias aéreas ou pulmão, o outro, intestino); malária, Chagas e TB jogam um órgão.
- `GAME → CONTINUE` é automático quando `player.health <= 0` ou `patient_vitals <= 0`; o `main.c` guarda qual barra zerou para a tela de Game Over. A tecla G de QA (Debug) força `CONTINUE` para testar a tela.
- `restart_organ()` está em `gameplay.c`; ele repõe o órgão com `start_phase()` e restaura os totais da run, para a tentativa nova não contar duas vezes em `run_progress`. Ele depende de `use_continue()` para devolver a pontuação e os vitais do começo do órgão.
- O `HOWTO` tem 5 páginas ilustradas (controles, scanner, armas e itens, salas e puzzles, chefes). O `CODEX` tem as abas Agentes, Armas e Conversas; os agentes começam como silhueta até a camada 1 e a aba Conversas relê o que foi ouvido. `game_codex_origin()` grava a origem, como `game_howto_origin()`.
- `PAUSE` mostra o minimapa ampliado das três faixas do mundo e quatro botões (CONTINUAR, COMO JOGAR, FICHÁRIO, VOLTAR AO MENU). `RESULTS` usa a cena do hospital, o carimbo de `organ_rank()`, o detalhamento de pontos, "O que anotei" e os selos; a conversa `hospital_<orgao>` é pedida com `conversation_open()` (Task 5 desenha).
- `VICTORY` mostra a alta do paciente do caso, a entrada de nome e o Top 10 do caso. `GAME OVER` oferece ESCOLHER CASO ou MENU; ninguém morre: a equipe retira o Nanobô.
- Persistência na pasta do jogo: `nanobo_diario.txt` v2 (fichário), `nanobo_progresso.txt` (`V <caso>`), `nanobo_opcoes.txt` (`NANOBO-OPCOES 1` e as cinco chaves) e um ranking por caso. Todos usam `.tmp` e o `.bak` quando a troca é interrompida.
- `F`, `G`, `H`, `J`, `K` e `L` são teclas de QA e existem somente no build Debug; o Release não tem atalho de estado.

## Fora desta definição

Esta máquina não define conteúdo das telas, regras de vitória/derrota, dados apresentados em `RESULTS` ou a integração da progressão. Essas responsabilidades permanecem nas Issues de interface e fluxo da #20.
