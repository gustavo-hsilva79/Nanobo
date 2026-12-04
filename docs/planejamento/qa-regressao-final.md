# Nanobô — Regressão final (#37, #127 a #133)

Data: 28/11/2026, madrugada. Build: `master` em `6787f3f` (contenção, selos, toxina com antecipação), o mesmo empacotado no `dist\Nanobo-1.0.0.msi` regerado nesta data (ver `release.md`, "Atualização de 28/11").

Este registro reúne o que foi verificado de forma automática ou roteirizada nesta máquina. **Não substitui o teste manual da dupla**: o que exige ouvir, mirar ou julgar a sensação está listado em "O que esta regressão não cobre", no fim.

## 1. Ambiente e portões

| Portão | Resultado |
|---|---|
| `Release\|x64` (Rebuild pelo `montar_distribuicao.ps1`) | 0 avisos, 0 erros |
| `Debug\|x64` (Rebuild) | 0 avisos de compilador; só o MSB8028 das cópias de conflito do OneDrive em `Nanobo\x64\Debug\` (ambiental, conhecido) |
| Harness de regras (`../Nanobo-testes/build_harness.sh`) | **606 passaram, 0 falharam** |
| Bots da Fase 1 (`bots 1000`) | leitor vence 67%, chute 4% (meta: 55–75% e ≤ 10%); 2 tempos esgotados do leitor, 0,0 resistente sobrando |
| Bots da Fase 2 (`bots2 1000 77` / `60`) | leitor 100% / 98%, chute 7% / 0%; 0 derrotas pela integridade |
| Registro de textos (`conferir_textos.py`) | 0 literais sem linha, 0 linhas sem texto |
| Instalador (`gerar_instalador.ps1`) | `.vdproj` e `dist\Nanobo` conferem (55 arquivos); `.msi` gerado sem `ERROR`/`WARNING` |

Os roteiros de tela usaram `../Nanobo-testes/qa_jogo.ps1` (teclas e cliques sintéticos, capturas da janela) sobre o `x64\Debug\Nanobo.exe`, que tem as teclas de QA (`F` conclui a fase, `G` força o game over). A janela, a tela cheia e a memória usaram o `x64\Release\Nanobo.exe`. O `nanobo_ranking.txt` foi copiado antes e restaurado depois (a Vitória do roteiro gravou uma entrada de teste).

## 2. Menu, estados e reinício (#127)

| Critério | Resultado | Evidência |
|---|---|---|
| Menu inicia partida | ok: `ENTER` e clique em INICIAR levam ao briefing; `ESC` pula para a Fase 1 | roteiros A2 e C |
| Pausa congela e a retomada preserva o estado | ok: relógio em 00:02 na pausa, 00:02 depois de abrir e fechar o "Como jogar", 00:04 depois de 1,5 s de jogo retomado | roteiro C, capturas 02–05 |
| Resultados, Vitória e Game Over alcançáveis | ok: Resultados das três fases, Vitória com Top 10 e Game Over (tecla `G`) | roteiros A2 e C |
| Nova partida reinicia o estado transitório | ok: depois da Vitória e depois do Game Over, a Fase 1 abre com 0 pontos, 0/6 ameaças, 0/9 identificados e barras cheias | A2 captura 10, C captura 08 |
| Telas desenham sem texto cortado ou sobreposto | ok nas capturas de menu, briefing, Fase 1/2/3 com aviso de objetivo e protocolo, pausa, "Como jogar" (4 páginas), Recordes, Resultados ×3, Vitória com entrada de nome, Game Over | sheets em `.hermes/regressao-2026-11-28/` |
| Hover e foco de teclado distintos | ok: foco = borda âmbar; hover = fundo preenchido (menu com o cursor sobre COMO JOGAR e o foco em INICIAR) | primeira captura do menu |
| "Como jogar" abre do menu e da pausa e volta à origem | ok: do menu volta ao menu; da pausa volta à pausa com o jogo congelado | roteiros B e C |
| Interface íntegra ao redimensionar ao vivo | ok com a área cliente em 2560×1411 (inicial), 1278×709, 1938×1069 e 640×360, no menu e na Fase 1 | roteiro D |
| Janela não desce abaixo de 640×360 | ok: pedido de 300×200 resultou em área cliente de **640×360** | roteiro D |
| `F11` ida e volta | ok: 2560×1440 em tela cheia, volta para janela com a interface íntegra e o foco preservado | roteiro D, capturas 01–03 |
| HUD legível | ok nas três fases (integridade, vitais, pontos, tempo, arma, recarga, ameaças, identificados) | capturas de fase |

**Escala 3× e 4×:** com a tela de 1280×720 (27/11), o 3× e o 4× da base antiga de 640×360 correspondem a 1,5× e 2×, que foram cobertos (1938×1069 e 2560×1440). Um monitor 4K não estava disponível.

## 3. Gameplay e progressão (#128)

| Critério | Resultado |
|---|---|
| Partida inicia e permanece jogável | ok nas três fases |
| Progressão na ordem prevista | ok: Fase 1 (sangue) → Fase 2 (vias aéreas, com a narrativa "Enquanto isso, no hospital") → Fase 3 (pulmão, com a narrativa e a Anotação 1) → Vitória |
| Pontuação preservada entre fases | ok: 110 ao fim da Fase 1, 190 ao fim da Fase 2 e 300 ao fim da Fase 3; 300 na Vitória |
| Objetivos e selos | ok: o aviso de cada fase mostra o objetivo e os três selos da fase; os Resultados mostram o bloco "Protocolo da fase" |
| Conclusão e Game Over | ok |
| Regras de conclusão (contenção das resistentes, metas por fase) | cobertas pelo harness; a tecla `F` força a conclusão e não exercita a regra |

## 4. Combate, colisões e defesa (#130)

Na regressão automatizada de 28/11 não houve combate jogado por pessoa. As regras foram cobertas pelo harness, que passou inteiro: 10 casos de recarga, 4 de invulnerabilidade, 14 de defesa, 24 de dose, 32 de resistência (inclusive "contato na invulnerabilidade não tira integridade de novo", "defesa bloqueia sem gastar recarga", "defesa impede o dano" e a nova toxina com antecipação). Os bots das Fases 1 e 2 jogam com essas regras e ficaram nas metas. **Complemento manual de 30/11 (§10):** arma correta/errada, pontuação, munição, recarga, dano sem defesa e bloqueio de dano pela defesa foram aprovados. O teste manual complementa o harness; não isolou individualmente todos os cenários de contato persistente e defesa sob pressão.

## 5. Pontuação, bônus e Top 10 (#131)

- **Harness:** 39 casos de pontos e bônus (+10 por ameaça inicial, 0 por filha e broto, +15 com tudo identificado, bônus dos vitais, isolamento sem pontos) e 13 de ranking (10 posições, empate mantém o mais antigo em cima, `.tmp`/`.bak`).
- **Tela:** a Vitória pediu o nome ("novo recorde no Top 10!"), gravou 300 na posição 2, destacou a linha e mostrou "posição 2 no Top 10"; o painel RECORDES do menu e o "recorde 377 · Amaciante" do menu continuaram certos; a nova partida começou com 0 pontos sem apagar o ranking.
- **Bônus de identificação:** "não obtido" nas três fases do roteiro (0 lidos), como esperado.

## 6. Áudio e recursos (#132)

| Critério | Resultado |
|---|---|
| Recursos carregam | ok: o jogo só abre se todos os PNG e WAV carregarem (`load_resources()` sai com código 1 se faltar um); abriu em Debug, em Release e na pasta instalada pelo `.msi` |
| Troca de mapa por fase | ok: os três mapas apareceram em sequência sem travamento |
| Encerramento libera sem erro | ok: fechar pelo X (`WM_CLOSE`) encerrou o Release com **código 0** |
| Memória | pico de **90,01 MB** de working set no Release (meta ≤ 100 MB), última amostra 82,16 MB; 69 amostras em 40 s com menu, tela cheia, redimensionamento e Fase 1 |
| Música e SFX | na regressão automatizada não foram verificados de ouvido; **complemento manual de 30/11 (§10):** música de fundo e os seis SFX aprovados por escuta |

## 7. Falhas e observações

Nenhuma falha bloqueante. Registros:

1. **Projeto de instalação desatualizado (corrigido).** O `.vdproj` ainda listava `allegro_ttf-5.2.dll`, `icone_coracao.png` e `icone_defesa.png`, que o jogo não usa mais, e não tinha os 12 PNG do redesenho da interface de 28/11. O `gerar_instalador.ps1` recusou o build, como deve. O `.vdproj` foi atualizado (3 entradas removidas, 12 incluídas) e o instalador foi regerado.
2. **`F11` volta 4 px menor (cosmético).** A janela abriu maximizada em 2560×1411 e, depois de `F11` ida e volta, ficou em 2556×1407. A interface continua íntegra e responde.
3. **Glifo do `ê` apertado (anterior, da fonte).** "resistência" e "lê" mostram o circunflexo colado à letra na fonte embutida do Allegro. Já era assim antes; é legível.

## 8. O que esta regressão não cobre

- **Áudio de ouvido:** a lacuna da rodada de 28/11 foi coberta pelo teste manual de 30/11 (§10): música de fundo e os seis SFX foram ouvidos e aprovados.
- **Combate jogado:** o teste manual de 30/11 (§10) cobriu arma correta/errada, munição, recarga, dano sem defesa e bloqueio pela defesa. O contato persistente e a defesa sob pressão não foram isolados como casos próprios; permanecem parcialmente cobertos pelo harness (#130).
- **Selos e contenção:** o teste manual de 30/11 (§10) concluiu objetivos, selos e contenção naturalmente, sem atalho de QA. A rodada automatizada de 28/11, que usava `F`, não cobria esse fluxo jogado.
- **Máquina limpa** e **teste com pessoa externa:** não serão feitos. O dono decidiu em 04/12, e as #38, #136 a #138 e #162 a #164 foram excluídas.

## 9. Evidências

Fora do git, em `.hermes/regressao-2026-11-28/`: as folhas de capturas dos roteiros A2 (progressão completa), B (recordes e "Como jogar"), C (clique, pausa, Game Over e reinício) e D (janela e tela cheia), o `memoria.csv` e os logs `install.log`/`uninstall.log` do `.msi`.


## 10. Validação manual complementar pela dupla — 30/11/2026

Build testado: cópia limpa da branch `master`, clonada em 30/11/2026, no commit `2fde17b`. O teste foi executado pela pessoa da dupla que não conduziu a regressão automatizada de 28/11, usando o executável da cópia atualizada.

| Critério | Resultado manual |
|---|---|
| Inicialização e jogabilidade | aprovado: partida inicia e permanece jogável |
| Movimentação | aprovado: quatro direções funcionam |
| Scanner e identificação | aprovado: identifica, incrementa o contador e não contabiliza novamente o mesmo alvo |
| Combate | aprovado: arma correta neutraliza; arma errada aplica a penalidade; pontuação, munição e recarga funcionam |
| Defesa e integridade | aprovado: dano ocorre sem defesa; defesa bloqueia o dano |
| Objetivos, selos e contenção | aprovado: objetivos e selos são cumpridos e a fase termina naturalmente, sem atalho de QA |
| Progressão | aprovado: três fases aparecem e a partida progride até a Vitória |
| Pontuação entre fases | aprovado: pontuação permanece acumulada durante a progressão |
| Game Over e reinício | aprovado: Game Over aparece; ao reiniciar, pontos e contadores zeram, integridade retorna ao máximo e o personagem volta à Fase 1 |
| Áudio | aprovado por escuta: música de fundo e os seis efeitos sonoros funcionam nos eventos correspondentes |

Os resultados acima são relatos do teste manual realizado em 30/11/2026. Não substituem nem alteram os números do harness e dos roteiros automatizados descritos nas seções anteriores. Não foram registradas falhas durante essa rodada manual.

## Branch feat/evolucao-relatorio (29/11)

Regressão da branch que implementou o relatório de evolução (onze tarefas: bots da Fase 3, alerta compartilhado, pulso do scanner, encontros por sala, salas com portas, arte das paredes, rota pelo corpo, protocolos, desafio do dia, diário no menu e a calibração final). Build: `feat/evolucao-relatorio` em `a00ddcb` mais os documentos desta seção. Capturas em `.superpowers/sdd/2026-11-28-evolucao-relatorio/shots/T11/` (fora do git).

### Portões

| Portão | Resultado |
|---|---|
| `Debug\|x64` e `Release\|x64` (Rebuild) | 0 avisos de compilador; só o MSB8028 ambiental no Debug |
| Harness (`../Nanobo-testes/build_harness.sh`) | **744 passaram, 0 falharam**; 0 avisos em /W4 |
| Registro de textos (`conferir_textos.py`) | 0 literais sem linha, 0 linhas sem texto |
| Bots, 1000 partidas, sem protocolos | Fase 1 leitor **59 %** / chute 4 % (meta 55–75 % e ≤ 10 %); Fase 2 (77) 100 % / 10 %, (60) 100 % / 0 %; Fase 3 (70) 95 % / 6 %, (50) 87 % / 2 % |
| Bots, 1000 partidas, com os quatro protocolos | Fase 1 50 % / 1 %; Fase 2 (77) 100 % / 10 %, (60) 100 % / 0 %; Fase 3 (70) 91 % / 6 %, (50) 82 % / 2 % |
| Memória do Release (`medir_memoria.ps1` antes do jogo) | pico **90,62 MB** na carga, ~74 MB na Fase 1 (meta ≤ 100 MB) |
| Instalador (`gerar_instalador.ps1`) | Release sem avisos; `.vdproj` e `dist\Nanobo` conferem (60 arquivos, 16,63 MB); `Nanobo-1.0.0.msi` gerado (8,29 MB) |

### Roteiro de telas (Debug, `qa_jogo.ps1`)

| Critério | Resultado | Captura |
|---|---|---|
| Menu com seis botões em duas linhas, foco âmbar | ok: INICIAR, DESAFIO DO DIA, PROTOCOLOS / COMO JOGAR, RECORDES, DIARIO | `a01_menu` |
| Painel PROTOCOLOS | ok: quatro linhas desligadas, bônus +0% | `a02_protocolos` |
| Painel RECORDES (Top 10) | ok | `a03_recordes` |
| Painel DIARIO vazio e com anotações | ok: "nenhuma anotação ainda"; depois da partida, dois interlúdios e a Anotação 1 | `a04_diario`, `b01_diario_cheio` |
| Como jogar, página de armas pelo órgão | ok: `Sangue:`, `Vias aéreas:`, `Pulmão:` | `a13_comojogar_armas` |
| Fase 1 com a sala 0 travada | ok: aviso "a sala se fechou", objetivo e selos | `a06_fase1` |
| Resultados da Fase 1 e rota | ok: "a seguir: escolha a rota"; a rota mostra o corpo, os dois botões e o custo de cada um | `a08_resultados1`, `a09_rota`, `b02_rota_pulmao` |
| Rota VIAS AEREAS até a Vitória | ok: interlúdio do vírus, pausa, "Fase 2 concluída", pulmão com o interlúdio e a Anotação 1, "Fase 3 concluída" com "+1 da espera", Vitória com nome e Top 10 (posição 2) | `a10` a `a20` |
| Rota PULMAO | ok: pulmão em 2º ("Fase 2 concluída", "a seguir: vírus nas vias aéreas"), vias aéreas em 3º | `b03` a `b05` |
| Game Over (`G`) e reinício | ok: Game Over com o motivo; NOVA PARTIDA abre a abertura do hospital | `b06_gameover`, `b07_reinicio` |

O `nanobo_ranking.txt` foi copiado antes e restaurado depois; o `nanobo_diario.txt` criado pelo roteiro foi apagado (não existia antes).

### O que não foi verificado

- **Áudio de ouvido:** música e SFX não foram ouvidos nesta regressão.
- **Jogo de verdade por uma pessoa:** as fases foram concluídas com `F`; o pulso do scanner, a trava das salas, a rota e os protocolos foram exercitados pelo harness e pelos bots, não por quem joga. A Fase 1 está calibrada para o bot (59 %, 3–4 pontos acima do piso); o dono deve confirmar a dificuldade jogando.
- **Desafio do dia na tela:** coberto pelo harness (mesma semente, mesma disposição); não foi capturado.
- **Máquina limpa e instalação do `.msi`:** o instalador foi gerado e conferido, mas não instalado numa máquina sem Visual Studio.
- **Memória fora da Fase 1:** o Release não tem a tecla F, então a rota e as Fases 2 e 3 não entraram na medição.

## Fase viral no Nanobô 3.0 (#91) — 03/12/2026

Build: `master` em `c70d553`, `Debug|x64` com 0 avisos. No 3.0 a fase viral é o órgão **vias aéreas** do caso do Léo, escolhido na rota depois do sangue.

### Automático

- Suíte `python -I ../Nanobo-testes/testar.py`: **5567 passaram, 0 falharam**. Cobrem a fase viral, entre outros: estado lisogênico e eclipse, liberação dos vírions e vírus livre, infecção de célula saudável, neutralização e Ataque T, rota "vírus e fungos" com o custo da espera, "vírus por último começa 3 s mais curto", os três selos da fase viral e o zerar das infecções na fase nova (`harness_combate.c` e áreas `level`, `ia`, `items`, `puzzle` do `t3`).

### Roteiro no jogo (`qa_jogo.ps1`)

| Passo | Resultado | Evidência |
|---|---|---|
| Menu → JOGAR → Léo → sangue; `F9` conclui o sangue pela condição real | ok: resultados do órgão com nota A, selos 3/3, conversas do chefe antes da tela | `f2-resultados.png` |
| Resultados → rota | ok: VIAS AEREAS e PULMAO, com o custo de deixar cada um por último | `f2-rota-e-entrada.png` |
| Rota → vias aéreas | ok: conversa do hospital ("pegou um vírus respiratório"), objetivo "elimine os vírus e derrote o chefe", selos da fase viral, Neutralização no HUD; **pontos do sangue preservados (50)** e vitais 160 | `f2-rota-e-entrada.png` |
| Célula infectada lida; `L` encurta o lisogênico | ok: a célula fica com o anel de eclipse, rompe e solta o vírion; abre a anotação "Lisogênico e lítico" | `f2-ciclo-litico.png` |

### O que não foi verificado nesta rodada

- A fase não foi jogada até o chefe por uma pessoa; a multiplicação no limite (teto de vírus livres) e a ação durante o cooldown ficaram só no harness.
- A neutralização de um vírus livre por tiro não foi capturada na tela (coberta pelo harness).

Nenhuma falha encontrada. Evidências em `.hermes/evidencias-2026-12-03/` (fora do git).

## Regressão do Nanobô 3.0 (#37, #127 a #133, #248) — 03/12/2026, noite

Build: ramo `fix/pontas-soltas` em `722fa75`, mais os ajustes desta noite: o "Como jogar" (HW-03e e HW-04f) e o texto do scanner fora de alcance, que passou para `gameplay.c`. Debug e Release x64. As evidências estão em `.hermes/regressao-3.0-2026-12-03/`, fora do git. Os arquivos `nanobo_*` do dono foram copiados antes e restaurados no fim com hashes iguais; os que o roteiro criou foram apagados.

O que exige ouvir, julgar a dificuldade ou jogar até o chefe sem tecla de QA fica em "O que esta rodada não cobre", no fim.

### Portões

| Portão | Resultado |
|---|---|
| Rebuild `Release\|x64` e `Debug\|x64` | 0 avisos, 0 erros |
| `python -I ../Nanobo-testes/testar.py` | **5584 passaram, 0 falharam** |
| Registro de textos (`conferir_textos.py`) | 0 literais sem linha, 0 linhas sem texto |
| Memória do Release (`medir_memoria.ps1` antes do jogo) | pico de **81,12 MB** na carga e **72,3 MB** na fase (sangue do Léo); 77,4 MB com o jogo instalado, no menu |
| Instalador (`gerar_instalador.ps1`) | `.vdproj` e `dist\Nanobo` conferem (**213 arquivos**, 26,13 MB); `Nanobo-1.0.0.msi` com 14,68 MB |

### Roteiro de telas (`qa_jogo.ps1`, subagente; F9 conclui o órgão pela condição real)

| Área | Resultado |
|---|---|
| Menu, estados e reinício (#127) | ok. Os seis botões estão lá e `F11` vai e volta. FICHÁRIO, COMO JOGAR (5 páginas) e RECORDES (abas por caso) abrem e voltam ao menu. A opção de efeitos mudou de 80% para 60% e continuou assim depois de fechar e reabrir o jogo. O caso 4 começa bloqueado e abre depois das três vitórias. A pausa leva ao mapa, ao COMO JOGAR (volta à pausa), ao FICHÁRIO e ao VOLTAR AO MENU. `G` abre o TENTE NOVAMENTE?, `ENTER` recomeça o órgão e `ESC` leva ao Game Over, que volta à escolha de caso. |
| Progressão (#128) | ok nos quatro casos até a Vitória. Léo: sangue, rota, vias aéreas, pulmão e intestino, com os pontos preservados (0, 50, 100 e 150 no início de cada órgão, 200 no fim). Uma segunda partida do Léo pela rota PULMÃO foi direto às vias aéreas, como esperado. Malária, Chagas e TB chegaram à Vitória com 100 pontos. |
| Scanner e identificação (#129) | ok. A 1ª leitura mostra "Leitura incompleta" com a forma, e a 2ª mostra "Identificação concluída" com Gram e espécie. O fichário vazio mostra "???" e, depois da leitura, a espécie. Com o alvo longe aparece a ficha curta e, no clique, o aviso "longe demais: chegue perto para ler". |
| Combate (#130), até onde o roteiro chega | ok. A roda (`Tab`) mostra Ruptura e Dissolução com a linha do mecanismo. A arma errada num agente lido dá os avisos "essa arma não age aqui" e "a membrana externa barrou a Ruptura" e põe o HUD em "travado". O inventário (`I`) abre e fecha. |
| Pontuação e Top 10 (#131) | ok. Os resultados mostram nota e selos. A Vitória pede o nome, grava no Top 10 do caso e o RECORDES mostra a entrada; nome vazio vira "Jogador". O ranking global antigo não aparece, por decisão de 30/11 (não é importado). |
| Recursos (#132) | ok. Nenhum fechamento inesperado em nenhuma execução, Debug e Release. Nenhuma textura faltando, e as trocas de órgão não travaram. |

### Falhas e observações (#133, #139)

- **Bloqueador achado e corrigido: o instalador não abria o jogo.**
  - Sintoma: o `.msi` gerado no começo da noite instalava, mas o jogo fechava na carga com `couldn't load the case 2-4 sprites`.
  - Causa: a `instalador/lista-assets.txt` e o `.vdproj` eram de 01/12. Faltavam `plasmodio_gameta.png`, `macrofago_infectado.png`, as salas do segundo órgão da malária, do Chagas e da TB (`figado_*`, `entrada_*`, `linfonodo_*`) e outros 46 arquivos novos.
  - Correção: `python instalador/gerar_lista_vdproj.py` regenerou a lista (205 recursos; saiu só o `icone_reserva.png`, que o código não carrega mais) e o instalador foi gerado de novo.
  - Reteste: o instalador novo instala sem administrador e os 213 arquivos conferem com o `manifesto.txt`. As 73 salas do repositório estão instaladas. O jogo abre e fica rodando (77,4 MB), e a desinstalação apaga a pasta.
  - **Regra para o futuro:** todo asset novo pede rodar o `gerar_lista_vdproj.py` antes do instalador.
- **Texto corrigido no "Como jogar":** "a segunda em até 6 segundos" e "O CONTINUAR? recomeça" descreviam regras que saíram em 03/12. Agora as linhas são "Cada bactéria pede 2 doses da arma certa." e "Perdeu? Tente novamente: recomeça o órgão atual.", conferidas na tela.
- **Não são falhas:**
  - "ameaças eliminadas 0/0" nos resultados só aparece com o `F9`: `threats_total()` conta as salas percorridas, e o F9 pula todas.
  - Os diálogos do chefe por cima dos resultados também vêm do `F9`, que vence o chefe junto. O achado de design "ficha do chefe tapa O que anotei" segue aberto em `decisoes.md` §"Estado na entrega".
  - O fichário só grava ao sair da fase ou ao fechar o jogo normalmente.
- **Cosméticas, sem correção antes da entrega:**
  - um retângulo rosa translúcido atrás do Nanobô numa captura, com a anotação aberta logo depois de um tiro errado (não reproduzido);
  - o mapa da pausa pequeno no canto do painel, por causa da névoa das salas não visitadas;
  - foco e hover em dois botões do menu ao voltar do COMO JOGAR;
  - a última linha da página 1 do COMO JOGAR encostada na borda;
  - a dica "botão direito: escanear" parcialmente coberta pela roda.

### Requisitos obrigatórios no build entregue (#248)

| Requisito | Como foi verificado | Evidência |
|---|---|---|
| Menu inicial | menu com JOGAR, FICHÁRIO, COMO JOGAR, RECORDES, OPÇÕES e SAIR | `A1/menu.png` |
| Game Over | `G` → TENTE NOVAMENTE? → `ESC` → Game Over → escolha de caso | `A8/gameover.png` |
| Múltiplas fases | quatro casos e dez órgãos (Léo com quatro; malária, Chagas e TB com dois cada) até a Vitória | `B9/`, `B10/`, `C1/` a `C3/` |
| Teclado e mouse | WASD e setas, `Tab`, `I`, `ESC` e `F11` pelo teclado; mira, tiro e scanner pelo mouse | `C1/`, `D1/`, `D2/`, `E1/`, `E2/` |
| Animação por spritesheet | `nanobo_spritesheet.png` 384×192, quatro direções × oito quadros (`player_frame`) | código e capturas de fase |
| Música e efeitos sonoros | carregados sem erro (o jogo sai com código 1 se faltar um `.wav`) | **de ouvido: pendente, ver abaixo** |
| Hi-score persistente | Top 10 por caso gravado na Vitória e visto no RECORDES | `B10/top10.png`, `B10/recordes_leo.png` |
| Até 100 MB de RAM | Release: pico de 81,12 MB, 72,3 MB na fase | `mem.csv`, `mem/` |
| Instalador para Windows | `Nanobo-1.0.0.msi`: instala sem administrador, confere com o manifesto, abre o jogo e desinstala (ver `release.md`, "Atualização de 03/12") | `msi/` |

### O que esta rodada não cobre

- **Áudio de ouvido** e a **dificuldade sentida**: ficam com a dupla.
- **Hi-score depois de fechar e reabrir o jogo instalado** e a **máquina limpa:** o teste em outro PC não será feito (decisão do dono em 04/12, #162 a #164 excluídas). O instalador de 04/12, com o ícone, foi conferido nesta máquina (`release.md`, §"Atualização de 04/12").
- **Jogar um órgão até o chefe sem tecla de QA:** o F9 conclui pela condição real, mas não exercita a luta.
