# Auditoria e estabilização do Nanobô 3.0 (01/12/2026)

Base: `feat/nanobo3` em `e641b76` mais as correções desta sessão (não commitadas). Prazos: apresentação 03/12, entrega 04/12.
Evidências em `docs/auditoria/evidencias/2026-12-01/`.

## 1. Parecer

**GO COM RISCOS.** A fundação 3.0 compila limpa, o harness cobre quase toda a matriz e os quatro casos abrem e fecham, mas há três pendências abertas.

1. O instalador está desatualizado em relação à arte de 01/12 e precisa ser regerado.
2. A cadeia de integração visual dos quatro casos não foi revisada por pessoa.
3. O balanço da sala `sangue_3` está sem decisão do dono.

## 2. Limitações declaradas

- **[OBSERVAÇÃO] Capturas.** Tirei capturas de cada caso com `qa_jogo.ps1`, mas a ferramenta de visão não devolveu leitura em texto. **Nenhuma afirmação visual (arte, layout, texto cortado) está provada nesta auditoria.** Só valem os fatos verificados em arquivo e em log.
- **[PENDÊNCIA] Jogo sem atalhos.** Não houve partida humana. As salas foram percorridas por entrada sintética de teclado e pelo bot do harness. Os atalhos de Debug usados foram `B` (chefe), `F` (concluir órgão) e `N` (conter a sala).
- **[PENDÊNCIA] Memória.** O limite de 100 MB não foi medido no 3.0. A última medição, de 29/11 (90,62 MB), é do build 2.x.
- **[PENDÊNCIA] Instalação limpa.** O MSI não foi instalado numa máquina limpa.

## 3. Scorecard (área / estado / risco)

| Área | Estado | Risco |
|---|---|---|
| Build Debug\|x64 | 0 avisos, 0 erros (rebuild do zero) | baixo |
| Build Release\|x64 | 0 avisos, 0 erros (rebuild do zero) | baixo |
| MSB8028 | resolvido pelo `IntDir` por projeto (ver §4) | baixo |
| Harness t3 (matriz 3.0) | 1242 passam, 4 falham (todas em `sangue_3`) | médio |
| Harness legado | 309 passam, 0 falham | baixo |
| Registro de textos | 0 sem linha, 0 sem texto | baixo |
| Salas trancadas por células | corrigido (18 → 0 falhas de alcance) | baixo |
| Persistência | verificada em pasta limpa (ver §6) | baixo |
| Instalador | MSI de 01/12 00:52, sem a arte posterior | **médio-alto** |
| Documentação | `AGENTS.md` e `gdd.md` em estado 2.x (ver §8) | médio (drift) |
| Memória do 3.0 | não medida | médio |
| Conteúdo extra de 01/12 | só arte; `PHASE_COUNT` continua 7 | decisão do corte das 18h de 02/12 |

## 4. MSB8028

- **[OBSERVAÇÃO] Causa.** O OneDrive deixa cópias com nome de host (`Nanobo-DESKTOP-FGNKQDA.*`) nos intermediários. Antes, eles ficavam em `Nanobo\x64\<Config>\`. O MSBuild interpreta a cópia como arquivo de outro projeto.
- **[OBSERVAÇÃO] Correção.** O `Nanobo.vcxproj` (já modificado, não commitado) define `IntDir = $(ProjectDir)build\$(ProjectName)\$(Platform)\$(Configuration)\`. Apaguei `build/` e `Nanobo/x64`, e Debug e Release recompilaram com 0 avisos (`build-Debug.log`, `build-Release.log`).
- **[RISCO] Reaparição.** `build/` também está sob o OneDrive. Se outra máquina compilar, as cópias com nome de host podem reaparecer. Mitigação barata: incluir `$(COMPUTERNAME)` no `IntDir`, ou apagar `build/` antes do rebuild de entrega.
- **[PENDÊNCIA]** O script `instalador/montar_distribuicao.ps1` apaga `Nanobo\x64\Release`, que deixou de ser o diretório de intermediários. Ele deve passar a apagar `build\`.

## 5. Matriz de regras 3.0

Fonte do número: execução de `bash ../Nanobo-testes/t3/build_tests.sh` (`t3.log`). O "744" histórico é descartado e o total vira informativo.

| Frente | Área do harness | Passam / falham | Cobre |
|---|---|---|---|
| Contrato, casos, constantes | `contrato` | 58 / 0 | 7 fases, `cases[]`, espécies, armas, cenas |
| Salas, motor de tiles, portas, trava, transição | `level` | 617 / 0 | parser, legenda, máscara, trava |
| Itens, Pulso, tabela de efeito | `items` | 111 / 0 | coleta, drop, `laser_effect` |
| Pontuação, combo, nota, continue | `score` | 56 / 0 | `CONTINUES_MAX` 3, metade dos pontos, piso 60 |
| Chefes (7) | `boss` | 165 / 0 | fases, aviso, dano pela metade, lacaios |
| Puzzles | `puzzle` | 34 / 0 | Gram, ZN, hifa, plasmídeo, ciclo, interceptar |
| Ranking por caso, progresso, opções, diário, transições | `progress` (+ legado) | 80 / 0 | `case_unlocked`, `progress_save`, `options_*`, `ranking_select_case`, `game_set_scene` |
| Falas e conversas | `barks` | 19 / 0 | fila, teto, conversa em combate |
| Alcance das salas, balanço, itens, divisão | `qa` | 105 / 4 | ver §7 |
| Regras 2.x ainda vivas | legado | 309 / 0 | combate, pontuação, diário, ranking |

**[PENDÊNCIA]** Não há teste de integração para a escolha da rota (`route_choice_pending`) nem para a ordem dos quatro casos em `reset_match`. Ficam como backlog.

## 6. Validação dos quatro casos (cópia temporária)

Cópia em `scratch/aud/play/` (exe Debug mais `assets/`, sem `nanobo_*.txt`). Todo estado foi criado do zero.

| Caso | Percurso executado (teclas sintéticas) | Fato verificado |
|---|---|---|
| Léo (órgãos 0 a 3) | menu → casos → briefing → sala 1, `N`, `B`, `F`, resultados, rota, vias, pulmão, intestino | `nanobo_diario.txt` com `abertura_leo`, `entrada_*` e `chefe_*_inicio`; `nanobo_progresso.txt` com `V leo` |
| Malária | idem, 1 órgão | `nanobo_ranking_malaria.txt`; `V malaria` |
| Chagas | idem | `nanobo_ranking_chagas.txt`; `V chagas` |
| TB (desbloqueado por 1 a 3) | idem | `nanobo_ranking_tb.txt`; `V tb` |

- **[OBSERVAÇÃO] Desbloqueio.** Ao final, `nanobo_progresso.txt` listava `V leo`, `V malaria`, `V chagas` e `V tb`, e havia um ranking por caso.
- **[OBSERVAÇÃO] Opções.** Foram alteradas música, efeitos e tela cheia, e o arquivo gravou `musica 60`, `efeitos 70`, `tela_cheia 1` (`nanobo_opcoes.txt`). Não confirmei visualmente a releitura após reiniciar.
- **[PENDÊNCIA] Percurso humano.** Uma sala representativa por caso, jogada por pessoa, com cards pedagógicos fechados à mão e continue real (3 usos, metade dos pontos, piso de 60). O `continue` só foi exercitado em teste de regra (`score`).

## 7. Achados priorizados

### Bloqueadores

**B1. Células, macrófagos e bolores trancavam salas (corrigido).**
- *Evidência:* a linha de base tinha 23 falhas em `qa_reach`, em 18 salas (`leo_sangue_3/5`, `leo_vias_3/5`, `leo_pulmao_3/5/d`, `leo_intestino_3/5`, `malaria_3` a `malaria_7`, `chagas_3/7`, `tb_5/7`).
- *Causa:* `collide_agents` torna célula, macrófago e bolor sólidos para o nanobô. Os deslocamentos dos modelos de encontro, desenhados para a faixa aberta do 2.x, caíam em parede, e `place_agent_at` empurrava o corpo para o corredor de 64 px. A causa é de classe, não só de sala.
- *Correção:* `place_room_agents` agora verifica alcance depois de cada agente parado (BFS de 4 px, PLAYER_RADIUS + raio do agente). A ordem é: posição original, âncora, 12 anéis de 16 pontos, e por último descarta célula ou macrófago. Nunca descarta ameaça, bolor ou hospedeiro de parasita. A muralha de macrófagos do granuloma gira em passos de 10° até a sala ficar alcançável (`room_stays_reachable`).
- *Resultado:* 18 falhas de `qa_reach` viraram 0. Pior custo medido: cerca de 4 ms ao entrar na sala.
- *Risco:* a posição de células muda nas salas afetadas, e a muralha do granuloma pode nascer girada até 50°.
- *Arquivos:* `gameplay.c`, `gameplay.h`, `boss.c`.

### Fluxo

**F1. Conversa durante a transição para sala travada (corrigido).** `conversation_ready` devolvia true em transição mesmo em combate. Agora devolve `!combat_active`. Arquivo: `gameplay.c`.

**F2. A garantia do chefe anunciava "peguei" (corrigido).** `grant_organ_item` chamava BARK_ITEM, e só a coleta no pedestal deveria anunciar. Arquivo: `items.c`.

### Em aberto: balanço de `sangue_3` (decisão do dono)

Quatro falhas restantes (`t3.log`).

- **Contagem.** O teste `qa_real_room` afirma 4 bactérias na sala `leo_sangue_3`. A sala gera 5: A = coco + bacilo, C = 2 cocos, D = bacilo sozinho. O comentário do próprio teste diz "5 bactérias".
  - *Opção A:* remover a âncora 3 da sala (`encontros: 1=A 2=C`). O subagente aplicou isso na cópia; **não apliquei no repositório**, por ser decisão de design.
  - *Opção B:* manter 5 e corrigir o teste.
- **Balanço.** O bot de QA limpa a sala em 1 a 2 das 5 seeds, e a seed 203 termina com 0% de integridade. O subagente diagnosticou que o bot fica preso na entrada da alcova de 64 px.
  - *Opção A:* alargar as alcovas ou reposicionar as bactérias.
  - *Opção B:* ajustar o bot.
  - Com 4 bactérias (opção A da contagem), as 5 seeds terminam acima de 61%, e só a seed 205 limpa a sala.

### Distribuição

**D1. MSI desatualizado em relação à arte (médio).** `dist/Nanobo-1.0.0.msi` e `instalador/Release/Nanobo-1.0.0.msi` são idênticos e foram gerados em 01/12 00:52. Os retratos `paciente2`, `paciente3` e `paciente4` foram redesenhados às 01:34, e o MSI leva a versão antiga. O exe do dist tem o mesmo SHA-256 do build anterior às correções de hoje. **Regerar com `instalador/gerar_instalador.ps1`, depois de decidir o balanço de `sangue_3`.**

**D2. Arte nova fora da lista (alto, condicional).** Três chefes, três tiles, 12 adereços, `macrofago_infectado.png` e `plasmodio_gameta.png` estão rastreados mas fora de `lista-assets.txt`, do vdproj e do MSI. Viram bloqueador quando o código passar a carregá-los. Rodar `gerar_lista_vdproj.py` e regerar o MSI. Risco adicional: `boss_files[BOSS_COUNT]` em `main.c:640` quebra a carga se `BOSS_COUNT` crescer sem os caminhos.

**D3. Demais (baixo).**
- Nenhum código carrega `aderecos/`: os 8 do Léo no MSI são peso morto.
- Só `phases[0..2].tileset` são checados na carga.
- O caminho do VS 18 Community está fixo nos dois `.ps1`.
- `release.md` diz 46 arquivos e o dist tem 161.

**Resultado do cruzamento.** 145 literais `assets/`, 0 ausentes do disco, da lista, do vdproj ou do manifesto. As 49 salas, 7 tilesets, 7 chefes, 6 músicas e 14 SFX existem. Os 228 arquivos de `assets/` estão rastreados. Detalhes em `distribuicao-assets.md`.

### Execução fora da raiz

Os testes rodaram a partir de cópia sem `x64/Debug` da raiz, e o jogo carregou todos os assets e gravou os `nanobo_*.txt` na pasta de trabalho. **[PENDÊNCIA]** Repetir com o Release instalado pelo MSI, em máquina limpa.

## 8. Drift documental (não bloqueia implementação)

Tabela completa de 38 linhas: `evidencias/2026-12-01/drift-documental.md`. Principais:

- **`AGENTS.md`** (local, fora do git): descreve o 2.x. Lista `dungeon.c` (não existe) e omite `boss_draw.c`. Diz `PHASE_COUNT` 3 (real: 7), 37 PNGs (`main.c` cita 69 PNG e 20 WAV), 4 `ClInclude` (real: 15). Trata como vivos o pulso do scanner, os protocolos e o Desafio do Dia, removidos em `9946cf9`. A tabela de transições de cena e as teclas de QA (9, não 6) estão erradas.
- **`gdd.md`**: cabeçalho 3.0 correto, corpo 2.x sem marcação por seção.
- **`README.md`**: `build_tests.sh level,items,score` com vírgula roda 0 áreas e sai com código 2. Falta a tecla `N`. "Desvio opcional" é prometido a todos os casos, mas só o Léo tem sala `_d`. A data de entrega está inconsistente.
- **Contrato 3.0 §0 e §1.1**: ainda citam `ROUTE_PHASES`, placeholders, `LEGACY_WORLD` e `dungeon.c`.
- **`fase2-virus.md`, `fase3-fungos.md`, `assets/README.md`**: sem banner de histórico.
- **Código:** comentário velho sobre `ROUTE_PHASES` em `entities.h:13-16`; `placeholder_agents[]` e `placeholder_encounters[]` mortos (`entities.c:297-310`).
- **Conteúdo extra de 01/12:** só arte, sem código (grep por `BOSS_MEROSOME`, `organ_second` e similares dá zero). É planejado, não drift.

## 9. Backlog de estabilização

**Antes de 02/12 (bloqueadores)**
1. Decidir `sangue_3` (contagem e balanço) e fechar as 4 falhas do t3.
2. Commitar as correções B1, F1 e F2 e o `IntDir`, depois de revisão. Estão no working tree, não commitadas.
3. Regerar o MSI com `gerar_instalador.ps1`. Ajustar o script para apagar `build\` e para ter fallback de `dumpbin`.
4. Percurso humano: uma sala por caso sem atalhos, um continue real, e a vitória do Léo.

**Antes de 03/12 (apresentação)**
5. Medir memória do Release do 3.0 (`medir_memoria.ps1`, limite 100 MB).
6. Instalar o MSI numa máquina limpa e abrir o jogo a partir do atalho.
7. Atualizar `README.md` e a data de entrega; marcar o corpo 2.x do `gdd.md` como histórico.
8. Atualizar o `AGENTS.md` local para o 3.0.

**Depois**
9. Testes de integração da rota e da ordem dos casos.
10. Decidir o corte do segundo órgão (18h de 02/12) e, se entrar, incluir os assets novos na lista do instalador.
11. Limpar os placeholders mortos e o comentário `ROUTE_PHASES`.
12. Registrar os textos do conteúdo extra em `textos-do-jogo.md`.

## 10. Reprodução

```bash
# builds (da raiz do repositório)
MSBuild.exe Nanobo.vcxproj -p:Configuration=Debug   -p:Platform=x64 -t:Rebuild -v:minimal -nologo
MSBuild.exe Nanobo.vcxproj -p:Configuration=Release -p:Platform=x64 -t:Rebuild -v:minimal -nologo
# matriz 3.0 e legado
bash ../Nanobo-testes/t3/build_tests.sh        # 1242 passam, 4 falham em 01/12
bash ../Nanobo-testes/build_harness.sh         # 309 passam, 0 falham
python -I ../Nanobo-testes/conferir_textos.py .
```
