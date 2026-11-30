# Nanobô — Estados e transições principais

Este documento define o fluxo geral da máquina de estados previsto em #7/#98. As transições específicas entre telas e fases serão integradas pela #20 e suas subtarefas.

## Estados

| Estado | Entrada | Saída permitida |
|---|---|---|
| `MENU` | Inicialização do jogo, retorno por reinício, quando essa opção for integrada, ou volta do `HOWTO` aberto pelo menu | Iniciar uma nova partida → `BRIEFING`; COMO JOGAR → `HOWTO` (RECORDES e DIARIO abrem painéis sobre o menu, sem trocar de estado) |
| `BRIEFING` | Início de partida vindo de `MENU`, `VICTORY` ou `GAME OVER` (**M4, #103/#106**) | Pular ou terminar os 3 cartões → `GAME` |
| `GAME` | Fim do briefing, retomada de `PAUSE` ou avanço vindo de `RESULTS` ou de `ROUTE` | Solicitar pausa → `PAUSE`; concluir fase → `RESULTS`; perder toda a vida → `GAME OVER` |
| `PAUSE` | Solicitação de pausa durante `GAME` ou volta do `HOWTO` aberto pela pausa | Retomar → `GAME`; COMO JOGAR → `HOWTO` |
| `HOWTO` | COMO JOGAR no `MENU` ou na `PAUSE` (redesenho de 28/11); a cena grava a origem ao entrar | Voltar (`ESC`, ou avançar na última página) → a origem: `MENU` ou `PAUSE`, nunca a outra |
| `RESULTS` | Conclusão de uma fase em `GAME` | Fase 1 concluída (rota pendente) → `ROUTE`; segunda fase concluída → `GAME`; terceira fase concluída → `VICTORY` |
| `ROUTE` | `CONTINUAR` nos Resultados da Fase 1 (D8c, 28/11) | Escolher `VIAS AEREAS` ou `PULMAO` → `GAME`, na fase escolhida |
| `VICTORY` | Conclusão da última fase em `RESULTS` | Iniciar nova partida → `BRIEFING` |
| `GAME OVER` | Condição de derrota durante `GAME` | Iniciar nova partida → `BRIEFING` |

## Regras do fluxo

- `MENU` é o estado inicial. O menu tem 4 botões (INICIAR, COMO JOGAR, RECORDES, DIARIO) desde 29/11; o desafio do dia e os protocolos opcionais saíram (Nanobô 3.0, Tarefa 0).
- A pausa só pode ser solicitada durante `GAME`; retomar restaura `GAME` sem reiniciar a partida.
- A conclusão de uma fase leva a `RESULTS`. A tela de resultados escolhe entre iniciar a próxima fase ou concluir a execução em `VICTORY`; depois da Fase 1 ela passa antes pela `ROUTE`, onde o jogador escolhe a ordem das Fases 2 e 3.
- `GAME OVER` ocorre quando a condição de derrota da fase é atingida.
- Uma nova partida iniciada em `VICTORY` ou `GAME OVER` reinicializa vida, pontuação da execução, agentes e demais dados transitórios, conforme #75, e passa pelo `BRIEFING` antes da fase. O hi-score persistente não é apagado.
- Estados terminais e `PAUSE` não atualizam a lógica da partida; apenas `GAME` executa a atualização do gameplay.
- Fechar a janela encerra o processo, sem exigir uma transição para outro estado.

## Implementação atual (04/11/2026)

`src/core/game.c` implementa as transições da tabela, `BRIEFING` incluído. O enum `GameScene` (`src/scenes/scenes.h`) tem `MENU`, `BRIEFING`, `GAME`, `PAUSE`, `RESULTS`, `VICTORY`, `GAME_OVER`, `HOWTO` (28/11), `ROUTE` (28/11, D8c) e `EXIT`, e qualquer par fora da tabela é ignorado pela máquina de estados. `EXIT` existe no enum, mas `game_set_scene()` só aceita cenas até `ROUTE`; fechar a janela encerra o processo.

- `MENU → BRIEFING → GAME` é o caminho de toda partida; `VICTORY → BRIEFING` e `GAME OVER → BRIEFING` fazem a partida nova passar pelo briefing outra vez.
- No briefing, `ENTER`, `→` ou clique avançam o cartão; no terceiro, `SEGUIR` entra na fase. `ESC` e `PULAR` vão direto para `GAME`. O cartão corrente volta a zero a cada entrada na cena.
- `GAME OVER` é alcançado de verdade quando `player.health == 0`.
- `RESULTS` é alcançado automaticamente quando a fase conclui (6 ameaças neutralizadas + Nanobô no destino na Fase 1; os vírus na Fase 2, #26/#70; os fungos na Fase 3, esporos inclusive); `CONTINUAR` carrega a fase seguinte quando `has_next_phase()` (Fase 2 depois da 1, Fase 3 depois da 2) e, na última fase, a 3, leva a `VICTORY`.
- O build tem três fases (`PHASE_COUNT` 3): bactérias, vírus e fungos (Fase 3 desde 25/11, `fase3-fungos.md`). Não existe mais a Fase 2 "mínima": a completa entrou em 14/11.
- **Decisão de 03/11/2026 (D2.1, `decisoes.md`):** a conclusão passa a exigir também a identificação dos agentes. Até a mudança ser implementada, a regra em vigor é a de #26/#70 acima; D2.1 e D2.2 ficam para o M5.
- `VICTORY` e `GAME OVER` iniciam nova partida com reset completo (#74/#75) e briefing.
- `F`, `G` e `H` são teclas de QA e existem somente no build Debug; o Release não tem atalho de estado (#76).
- Perder o foco da janela durante `GAME` entra em `PAUSE`; retomar é `ESC`.
- Não existe caminho de volta para `MENU`; nova partida em `VICTORY`/`GAME OVER` vai para `BRIEFING` e depois `GAME`.
- `PAUSE` congela os timers porque `update_match()` só roda em `GAME`.
- **Rota pelo corpo (28/11, D8c):** `ROUTE` fica entre `HOWTO` e `EXIT` no enum. `RESULTS → ROUTE` só existe enquanto `route_choice_pending()` (Fase 1 concluída, rota ainda não escolhida), e nesse caso `RESULTS → GAME` e `RESULTS → VICTORY` são recusados: a máquina de cenas lê a regra em `gameplay.h`. `ROUTE → GAME` é a única saída. Os botões chamam `choose_route(route_option(k))` e `start_next_phase()`; depois da segunda fase, `RESULTS → GAME` volta a valer como antes. A tecla F (Debug) segue o mesmo caminho: Resultados, rota e fase.
- **Como jogar (28/11):** `HOWTO` fica entre `GAME_OVER` e `EXIT` no enum, e `game_set_scene()` passa a aceitar cenas até `HOWTO`. As transições novas são `MENU → HOWTO`, `PAUSE → HOWTO`, `HOWTO → MENU` e `HOWTO → PAUSE`; `game.c` grava a origem ao entrar (`game_howto_origin()`) e só aceita a volta para ela. `GAME → HOWTO` não existe: na fase, o caminho é pela pausa. Aberto pela pausa, a partida continua parada (só `GAME` avança a lógica), a música e os efeitos também, e a volta cai na pausa. A página volta à 1 a cada entrada.

## Fora desta definição

Esta máquina não define conteúdo das telas, regras de vitória/derrota, dados apresentados em `RESULTS` ou a integração da progressão. Essas responsabilidades permanecem nas Issues de interface e fluxo da #20.
