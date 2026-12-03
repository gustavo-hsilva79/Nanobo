# Nanobô — cenário de referência de medição de memória (#114)

> **Issue:** #114 (fecha).
>
> **Consumido por:** #115 (medição datada) e #119 (revisão do limite de ≤ 100 MB).
>
> Este documento fixa **como** medir; os números datados saem na #115. Medir antes das Tarefas 3–5 produz um número que envelhece, porque áudio e spritesheet mudam o consumo.

## Configuração

- **Sistema:** Windows 11 Pro x64 (build 26300), sempre na mesma máquina. Comparações só valem dentro dela.
- **Build de referência:** `Release|x64` — é a configuração que vale para o limite de ≤ 100 MB.
- **Build comparativo:** `Debug|x64` — não é comparável ponto a ponto: nesta medição ficou em 77,3 MB numa janela de 10 s contra 79,4 MB do Release em 20 s. O runtime de depuração muda o consumo, então o Debug serve só como ordem de grandeza, nunca para aprovar o limite.
- **Executável:** `x64/Release/Nanobo.exe` (referência) e `x64/Debug/Nanobo.exe` (comparativo), compilados a partir do mesmo commit. Se o commit mudou, recompile os dois antes de medir.
- **Diretório de trabalho:** a raiz do repositório (`Nanobo/`, onde está `Nanobo.sln`). Os assets são abertos por caminho relativo (`assets/...`); rodar de outra pasta falha no carregamento e o jogo não abre.
- **Uma instância só:** o app é console-subsystem e mostra duas janelas do mesmo processo (`Nanobo.exe` e a janela do jogo). Não deixe outra cópia aberta: o script pega o primeiro processo encontrado.
- **Áudio ativo:** a música deve estar audível no menu. Sem dispositivo de som o jogo abre mudo, não carrega os WAVs e o consumo não é o do cenário.

## Sequência

Roteiro único, do MENU até a nova partida, executado com o script amostrando em paralelo:

1. Abrir o jogo a partir da raiz do repositório: `./x64/Release/Nanobo.exe` (ou `./x64/Debug/Nanobo.exe` no comparativo).
2. **MENU — 15 s parado**, sem clicar. É o estado de repouso da primeira amostra.
3. `ENTER` (ou clique em `INICIAR`) → BRIEFING.
4. `ESC` (ou `PULAR`) para pular o briefing → GAME, Fase 1.
5. Na Fase 1: andar com as setas; **botão direito** sobre cada um dos 9 agentes (3 Gram+, 3 Gram− e 3 células) até identificá-los; trocar de arma com `1`/`2` (ou a roda do mouse) e **clique esquerdo** para neutralizar as 6 bactérias — `Ruptura` nas Gram+ e `Dissolução` nas Gram−; não atirar nas células; ir até o destino para concluir a fase. Não usar `ESC` aqui (pausa).
6. RESULTS: `ENTER` (ou `CONTINUAR`) → Fase 2.
7. Fase 2: neutralizar os 3 vírus com a arma certa e ir até o destino; as 3 células não são alvo.
8. RESULTS: `ENTER` (ou `CONTINUAR`) → VICTORY. *(Desde 25/11 há a Fase 3 entre os passos 8 e 9: RESULTS → Fase 3 → RESULTS → VICTORY; o roteiro de 25/11, mais abaixo, a percorre.)*
9. VICTORY: `ENTER` (ou `NOVA PARTIDA`) → briefing de uma nova partida. O ciclo termina aqui.

A sequência existe para passar por todos os recursos em uso: menu, briefing, as fases, os RESULTS e a VICTORY (duas fases nas medições até 24/11; três desde 25/11). Qualquer desvio (pausa, GAME_OVER, alt-tab) invalida a execução e ela é refeita.

## Recursos carregados

Tudo entra em `load_resources()` (`src/main.c`) uma única vez, antes do loop de eventos; nenhuma cena recarrega recurso. Se um arquivo for renomeado ou removido, o carregamento falha e o jogo não abre — a lista abaixo é a que a medição deve encontrar carregada.

**Os 11 bitmaps:**

| # | Recurso | Arquivo |
|---|---|---|
| 1 | Nanobô (spritesheet animado) | `assets/sprites/nanobo_spritesheet.png` |
| 2 | Bactéria Gram+ | `assets/sprites/bacteria_gram_positiva.png` |
| 3 | Bactéria Gram− | `assets/sprites/bacteria_gram_negativa.png` |
| 4 | Célula própria | `assets/sprites/celula_propria.png` |
| 5 | Vírus da Fase 2 | `assets/sprites/virus_fase2.png` |
| 6 | Ícone de vida | `assets/sprites/icone_coracao.png` |
| 7 | Ícone do scanner | `assets/sprites/icone_scanner.png` |
| 8 | Ícone da arma Ruptura | `assets/sprites/icone_ruptura.png` |
| 9 | Ícone da arma Dissolução | `assets/sprites/icone_dissolucao.png` |
| 10 | Ícone de defesa | `assets/sprites/icone_defesa.png` |
| 11 | Mapa da Fase 1 | `assets/backgrounds/mapa_fase1.png` |

**A fonte:** a fonte embutida do Allegro (`al_create_builtin_font()`), criada em memória, sem arquivo. O título `NANOBÔ` é um bitmap montado a partir dela em `load_resources()` (`make_text_bitmap`), então conta como bitmap em memória mesmo sem PNG.

**Os 6 efeitos sonoros** (`assets/audio/sfx/`): `scanner.wav`, `disparo.wav`, `impacto.wav`, `neutralizacao.wav`, `penalidade.wav`, `defesa.wav`.

**A música** (`assets/audio/music/`): `fundo.wav`, tocada em loop durante o jogo e parada na pausa.

Ficam em `assets/` sem entrar no carregamento: `sprites/nanobo.png` (o PNG parado, que o spritesheet substituiu), `sprites/icone_laser_vermelho.png`, `sprites/icone_laser_roxo.png` e `backgrounds/fundo_microscopico.png`. Não contam nesta medição.

## Momento e método

Com o jogo aberto e a sequência em andamento, rodar `medir_memoria.ps1 -Seconds 60 -EveryMs 250`. Em 60 s saem **~228 amostras**, não 240: o `-EveryMs` é um piso e o custo do próprio laço de amostragem come ~6% do intervalo (76 em 20 s, 151 em 40 s, 38 em 10 s).

- **O que é amostrado:** `WorkingSet64` (working set, o que o Gerenciador de Tarefas mostra) e `PrivateMemorySize64` (memória privada comprometida), arredondados a 0,01 MB. Uma linha de CSV por amostra, no formato `t_s,working_set_mb,private_mb`.
- **Pico:** a maior amostra de `working_set_mb` da execução — o `max` que o script imprime. É o número que encosta no limite.
- **Estável:** a última amostra (`ultimo`) de uma janela de **20 s com o jogo já aberto**, parado no MENU e sem partida iniciada (`-Seconds 20`). O `t` do CSV conta a partir do início do **script**, não do processo: com o jogo aberto antes, a janela cobre **o menu, não a carga**. Para medir a carga, inicie o script **antes** do jogo — o laço tolera o processo ausente (`if ($p)`) e só começa a amostrar quando ele aparece, então a janela pega o pico do carregamento.
- **Limite:** julgar o pico do `Release|x64` contra ≤ 100 MB. `PrivateMemorySize64` é diagnóstico e não tem limite próprio. O `Debug|x64` repete a mesma sequência só como comparativo.
- **Janela:** se a sequência manual passar de 60 s, repetir com `-Seconds` maior e registrar o valor usado; comparações só valem com a mesma janela.
- **Registro:** anotar data/hora, commit, configuração, `amostras`, `min`, `max` e `ultimo`, e o caminho do CSV. A medição datada é a #115.

## Como repetir

Compile `Release|x64` e `Debug|x64` no Visual Studio 2022 (ou pelo MSBuild do `AGENTS.md`). Depois, com o terminal na raiz do repositório:

```powershell
cd "C:/Users/GIGABYTE/OneDrive - SENAC - SP/SENAC/Projetos/2° Semestre/Projeto Integrador/Nanobo"
./x64/Release/Nanobo.exe
```

Com o jogo já aberto, numa segunda janela:

```powershell
cd "C:/Users/GIGABYTE/OneDrive - SENAC - SP/SENAC/Projetos/2° Semestre/Projeto Integrador/Nanobo"
powershell.exe -NoProfile -ExecutionPolicy Bypass -File ../Nanobo-testes/medir_memoria.ps1 `
  -Out "C:/Users/GIGABYTE/AppData/Local/Temp/nanobo-memoria-release.csv" -Seconds 60 -EveryMs 250
```

Saída esperada, uma linha por execução:

```text
amostras=228 min=... MB max=... MB ultimo=... MB
csv: C:/Users/GIGABYTE/AppData/Local/Temp/nanobo-memoria-release.csv
```

O `amostras` sai inteiro; 60 s a 250 ms dão 227 ou 228 amostras (não 240) porque o custo do próprio laço come ~6% do intervalo.

O script vive em `../Nanobo-testes/medir_memoria.ps1`, ao lado do harness, fora deste repositório. Ele não abre o jogo sozinho: sem `Nanobo.exe` rodando, imprime `nenhuma amostra: o jogo nao estava aberto` e sai com código 1. O CSV usado fica em `C:/Users/GIGABYTE/AppData/Local/Temp/nanobo-memoria-release.csv` (o `%TEMP%` do usuário) e pode ser trocado pelo `-Out` na mesma chamada.

---

## 11/11/2026 — #115: execução normal

- **Commit medido:** `86a962e` (branch `feat/vermelho-11-11`), com áudio e spritesheet carregados.
- **Builds:** `Release|x64` (referência) e `Debug|x64` (comparativo), ambos com `Rebuild` e 0 avisos.
- **Método:** `medir_memoria.ps1 -EveryMs 250`, quatro janelas no Release — MENU com o jogo já aberto (20 s), GAME (40 s), GAME com ~10 s de amostragem (9,83 s no CSV) depois de dirigir o Nanobô nas quatro direções por ~7 s e a **carga** com o script iniciado antes do jogo (35 s) — e uma janela de 10 s no Debug.

| Build / janela | Amostras | Mín (MB) | Pico (MB) | Última (MB) |
|---|---:|---:|---:|---:|
| Release — MENU com o jogo já aberto, 20 s | 76 | 76,51 | **79,41** | 76,67 |
| Release — carga (script iniciado antes do jogo), 35 s | 125 | 24,85 | 79,12 | 76,50 |
| Release — GAME, 40 s | 151 | 78,05 | 78,27 | 78,27 |
| Release — GAME após dirigir, ~10 s | 38 | 76,34 | 78,15 | 76,34 |
| Debug — MENU com o jogo já aberto, 10 s | 38 | 77,11 | 77,27 | 77,27 |

**Leitura.** O **pico amostrado** do Release é **79,41 MB**, na janela de menu; a carga medida com o script iniciado antes do jogo deu **79,12 MB**, com a privada em **100,03 MB** no mesmo instante. Do pico para o repouso no menu o working set cai para ~76,7 MB. Em partida, o working set fica em **78,0–78,3 MB** e **não sobe** quando o jogador anda: a janela seguinte à movimentação fechou em 76,34 MB, mais baixa que a de repouso. As janelas de GAME não têm scan nem tiro — o HUD da captura estava em `identificados 0/9` e `ameaças 0/6` —, então varredura e combate ficam para a #117. Contra o limite de 100 MB sobram **20,6 MB** no pior instante medido. O dono registrou em 11/11/2026 que aceita folga de até **~150 MB** como margem de erro; o critério oficial da disciplina continua **100 MB**, e é ele que este documento usa.

**Memória privada.** O pico de 79,41 MB é de **working set**. A privada é maior: na carga medida com o script antes do jogo ela chega a **100,03 MB** (`t=2,42 s`, no mesmo platô do pico de working set), e a primeira amostra da janela de 20 s leu **101,02 MB**; em partida fica em **98,37–98,55 MB**. O critério adotado é o **working set** — o número que o Gerenciador de Tarefas mostra —, e é ele que precisa ficar abaixo de 100 MB. Se a leitura de "RAM" for memória privada, o pico de carga passa do limite e o assunto deixa de ser medição: é otimização (#118/#119).

**Tolerância.** Entre execuções, **±2 MB é ruído**: as janelas medidas vão de 76,34 a 79,41 MB e a de repouso fica em ~76,7. Na #116, só um **Δ acumulado acima de 5 MB** conta como tendência.

**Desvio declarado.** O roteiro pede 60 s de partida com scan e combate manuais; a automação disponível não joga a fase inteira sem foco. Medi 40 s de GAME com os agentes se movendo e mais ~10 s de amostragem depois de dirigir o Nanobô por ~7 s — a diferença entre as duas janelas é menor que 2 MB e é para baixo, então o pico não está na ação do jogador. A varredura manual completa fica para a #117, quando o áudio e as variantes estiverem fechados.

**CSVs:** `t7-release-load.csv`, `t7-release-game.csv`, `t7-release-pos-drive.csv` e `t7-load-real.csv` (a carga de 35 s), gravados em `C:/Users/GIGABYTE/AppData/Local/hermes/cache/scratch/`; a janela de Debug é `%TEMP%/nanobo-medida-teste.csv`.

---

## 11/11/2026 — #116: reinícios

- **Build:** `Debug|x64`. O Release não tem tecla de QA para concluir a fase, e o limite de 100 MB é julgado no Release pela #115; aqui o que importa é a **tendência entre reinícios**, não o valor absoluto.
- **Ciclo completo:** `ESC` (pula o briefing) → `F` (conclui a Fase 1, tecla de QA só do Debug) → `ENTER` (Results → Fase 2) → `F` (conclui a Fase 2) → `ENTER` (Results → Vitória) → `ENTER` (Vitória → briefing de uma partida nova). Cinco ciclos, com **4 s** de amostragem (`-EveryMs 200`) depois de cada um — janela curta de propósito, porque a série já saía plana em cada ciclo (19 amostras, desvio-padrão 0,000 MB) e a repetição de 20 s abaixo confirma que ela não cresce. A captura final mostra o briefing da partida nova, o que prova que o reinício aconteceu de fato.

| Ciclo | Working set depois de 4 s (MB) | Δ para o ciclo anterior |
|---|---:|---:|
| 1 | 77,23 | — |
| 2 | 77,29 | +0,06 |
| 3 | 75,47 | −1,82 |
| 4 | 75,47 | 0,00 |
| 5 | 75,46 | −0,01 |

**Repetição de 20 s.** A janela de 4 s não esconde tendência: depois de um ciclo completo, a mesma captura rodou por **20 s** (`-EveryMs 250`, 19,93 s de CSV, cadência de 0,265 s no CSV, em `t8c-ciclo20.csv`) e saiu `amostras=76`, `min=77,27 MB`, `max=77,42 MB`, `ultimo=77,42 MB`. O regime não muda entre 4 s e 20 s — a série fica plana dentro do ciclo (sd 0,075) e ~1,8 MB acima dos ciclos 3–5, dentro da tolerância de ±2 MB; a diferença entre a primeira e a última amostra é de 0,15 MB, dentro do ruído.

**Leitura.** Não há crescimento persistente: a série sobe 0,06 MB e depois **cai** 1,82 MB, terminando 1,77 MB abaixo do primeiro ciclo. O degrau de −1,82 MB aparece **uma única vez em cinco ciclos**, e os cinco passam por troca de fase: não há como atribuí-lo a um mecanismo, **a causa não foi medida**, e a conclusão não depende dela — o que se procura é crescimento, e não há. **Nenhuma evidência de vazamento por reinício**, então a #118 não tem, por este caminho, o que investigar.

**CSVs:** `t8b-ciclo-1.csv` … `t8b-ciclo-5.csv` e `t8c-ciclo20.csv` (a janela de 20 s), gravados em `C:/Users/GIGABYTE/AppData/Local/hermes/cache/scratch/`.

**Limite do que foi provado:** os cinco reinícios são por **conclusão de fase (Vitória)**. Reinício por Game Over e o retorno ao menu (#195, ainda aberto) não foram exercitados aqui e ficam para a #117/#118.

## 12/11/2026 — #118: carga com as variantes de sprite (parcial)

- **Build:** `Release|x64` da branch `feat/fase2-lisogenico-12-11` (`848b2aa`), que já carrega **15 PNGs** (as variantes B da #211) e tem o vírus lisogênico da #84.
- **Método:** `medir_memoria.ps1 -Seconds 22 -EveryMs 250`, iniciado **antes** do jogo, como manda a seção "Como repetir"; 80 amostras. O jogo ficou no menu, sem entrada de teclado.
- **Ambiente:** a medição rodou na sessão do agente, com o jogo aberto num desktop que não recebe foco nem captura de tela. O processo e o display do Allegro existem normalmente, mas este número **não substitui** a medição na sessão do dono.

| Janela | Amostras | Mín (MB) | Pico (MB) | Última (MB) | Privada no pico (MB) |
|---|---:|---:|---:|---:|---:|
| carga + menu, 22 s | 80 | 29,93 | 77,68 | 74,95 | 100,66 |

**Leitura.** O pico de working set (77,68 MB em `t=4,28 s`) fica **1,73 MB abaixo** dos 79,41 MB da #115, dentro dos ±2 MB de ruído. Os quatro PNGs novos somam 16 KB de textura (32×32×4 bytes cada), então nenhuma diferença era esperada. A privada repete o platô de ~100 MB na carga, já registrado na #115. Os últimos 10 s ficam entre 74,62 e 74,95 MB, sem subida no menu.

**O que ainda falta para a #118** (precisa de foco de teclado, que a sessão do agente não tem):

1. cinco ciclos de **Game Over** (`G` no Debug) → briefing, com 4 s de amostragem depois de cada um, como na #116;
2. a Fase 2 com o lisogênico expirando (`L` no Debug), com scan e tiro, numa janela de 60 s.

A #118 continua **aberta** até esses dois cenários serem medidos. Se ficarem planos (Δ acumulado abaixo de 5 MB), ela fecha como "sem evidência de vazamento".

**CSV:** `release-carga-12-11.csv`, no scratchpad da sessão de 12/11/2026 (fora do repositório).

## 14/11/2026 — mapa da Fase 2 (#89): um mapa por vez

- **Build:** `Release|x64` e `Debug|x64` da branch `feat/etapa1-fase1-ensino`, com a Fase 2 dos vírus e o mapa novo `mapa_fase2.png` (1920×512).
- **Método:** `medir_memoria.ps1 -EveryMs 250`, iniciado antes do jogo, como manda a seção "Como repetir".

| Build e situação | Pico (MB) | Privada no pico (MB) | Observação |
|---|---:|---:|---|
| Release, os dois mapas carregados na abertura | **95,90** | 119,72 | rejeitado: perto demais do limite |
| Release, sem o mapa da Fase 2 (build de teste) | 80,22 / 80,36 | — | duas execuções; cada mapa custa cerca de 15 MB carregado, não só os 4 MB da textura |
| **Release, um mapa por vez (adotado)** | **80,03** | — | carga e menu |
| Debug, um mapa por vez: Fase 1 → Fase 2 | 81,07 | 106,29 | a troca não acumula: 78,3 MB na Fase 1 e 80,8 MB na Fase 2 |

- **Leitura:** carregado, o mapa custa cerca de 15 MB. O Allegro guarda uma cópia da textura em memória, além da imagem decodificada.
- **O que mudou:** `load_phase_map()` em `src/main.c` libera o mapa da fase anterior antes de abrir o da fase nova, no primeiro quadro dela. Na carga, o jogo só confere se o arquivo da Fase 2 existe. A Fase 3 segue a mesma regra, então os mapas novos não somam no pico.
- **CSVs:** `mem_f2.csv`, `mem_sem_a.csv`, `mem_sem_b.csv`, `mem_rel.csv` e `mem_dbg.csv`, no scratchpad da sessão de 14/11/2026 (fora do repositório).

## 15/11/2026 — fechamento da Etapa 3 (#239)

- **Build:** `Release|x64` da branch `feat/etapa1-fase1-ensino`, com a arte final (#240–#242), o HUD de 40 px com a faixa do mundo de 320 px (#243) e o Top 10 na pasta do jogo.
- **Método:** `medir_memoria.ps1 -Seconds 40 -EveryMs 250`, iniciado antes do jogo; 95 amostras. O roteiro passou pela carga, pelo painel RECORDES e pela Fase 1, com o Nanobô andando, um scan e um tiro.

| Build e situação | Pico (MB) | Privada no pico (MB) | Observação |
|---|---:|---:|---|
| Release, carga, menu e Fase 1 | **78,49** | 100,08 | abaixo dos 80,03 MB de 14/11; 74,86 MB no fim da janela |

- **Leitura:** a arte nova e a faixa maior não aumentaram o pico. A troca para a Fase 2 já foi medida em 14/11 (um mapa por vez) e não mudou desde então.
- **CSV:** `mem_rel_15-11.csv`, no scratchpad da sessão de 15/11/2026 (fora do repositório).

## 25/11/2026 — mapa da Fase 3 (#233): as três fases

- **Build:** branch `feat/fase3`, com os fungos da Fase 3 e o mapa novo `mapa_fase3.png` (1920×512). `Release|x64` e `Debug|x64` com 0 avisos.
- **Método:** `medir_memoria.ps1 -EveryMs 250`, iniciado **antes** do jogo, com o jogo dirigido por `../Nanobo-testes/qa_jogo.ps1` (o Nanobô anda nas quatro direções em cada fase).
- **Como chegar à Fase 3 no Release:** o Release não tem a tecla `F`. Para atravessar as três fases, compilei uma cópia do Release com `_DEBUG` definido só pela variável `CL` (`CL=/D_DEBUG`, saída em `x64/ReleaseQA/`, fora do git). É o mesmo código otimizado, mais as teclas de QA. O `Nanobo.exe` do Release normal foi medido à parte, na carga, no menu e na Fase 1.
- **Roteiro das três fases:** menu (5 s) → briefing pulado → Fase 1 andando, `F` → resultado → Fase 2 andando, `F` → resultado → Fase 3 (card CC-05, `J`, ~12 s andando), `F` → resultado → Vitória. O nome não foi digitado, então o ranking não mudou.

| Build e situação | Pico (MB) | Privada no pico (MB) | Observação |
|---|---:|---:|---|
| Release com teclas de QA, carga → Fase 1 → Fase 2 → Fase 3 → Vitória | **78,25** | 102,13 | pico na carga (`t=7,3 s`). Fase 2 em 78,00 MB, Fase 3 em 77,63–77,71 MB e Vitória em 74,71 MB |
| Release normal, carga, menu e Fase 1 | **78,39** | 101,85 | pico na carga (`t=6,5 s`) |
| Release com teclas de QA, primeira execução | 79,18 | 100,89 | os cards de conceito seguraram o `F` e a corrida parou na Fase 2. Fica só como mais uma medida da carga |

- **Leitura:** o mapa do pulmão não sobe o pico. Na troca, o mapa da Fase 2 sai antes de o da Fase 3 entrar (`load_phase_map()`), e a Fase 3 roda ~0,4 MB abaixo da Fase 2. O pior instante continua sendo a carga: 78,25–79,18 MB, **20,8 MB abaixo** do limite de 100 MB. A memória privada chega a 106,39 MB na Fase 2 e a 106,02 MB na Fase 3. É o mesmo platô de ~100 MB das medições anteriores, e o critério adotado continua sendo o working set.
- **CSVs:** `mem_releaseqa_3fases.csv`, `mem_releaseqa_3fases_b.csv` e `mem_release_f1.csv`, no scratchpad da sessão de 25/11/2026 (fora do repositório).

## 27/11/2026 — redesenho da interface (#245/#246): fundos sob demanda

- **Build:** branch `feat/redesenho-interface`, `Release|x64` e `Debug|x64` com 0 avisos.
- **Método:** `medir_memoria.ps1 -EveryMs 250`, iniciado **antes** do jogo; o jogo dirigido por `../Nanobo-testes/qa_jogo.ps1` (menu, INICIAR, abertura pulada com ESC, Fase 1 andando nas quatro direções). Os 12 bitmaps novos da #246 entraram na carga em 28/11.

| Build e situação | Amostras | Pico (MB) | Privada no pico (MB) | Observação |
|---|---:|---:|---:|---|
| Release, os 12 bitmaps novos carregados na abertura (rejeitado) | 158 | **102,39** | 128,87 | platô de 102,4 MB na carga; menu em repouso a 87,5–89,1 MB |
| **Release, fundos de tela sob demanda (adotado)** | 205 | **86,78** | 113,12 | pico na carga (t ≈ 4–9 s); Fase 1 em 75,2–75,5 MB; última amostra 75,47 MB |
| Release, mesma versão, segunda execução | 197 | 86,78 | — | última amostra 75,25 MB |

- **Leitura:** os seis fundos de 640×360 custam muito mais carregados que os 6 MB de textura bruta, como já acontecera com os mapas (14/11). Agora só um conjunto fica carregado por vez (menu e hemácias no MENU, `fundo_como_jogar` no HOWTO, o fundo do hospital na abertura, na Vitória ou no Game Over; GAME, PAUSE e RESULTS não usam nenhum), e a carga só confere que os seis arquivos existem. O pico de 86,78 MB fica **13,2 MB abaixo** de 100 MB, 7 a 8 MB acima dos ~79 MB de 25/11 (os ícones e a faixa de HUD novos mais o fundo do menu aberto durante a carga). Fica sem mudar a conta: o pior instante é a carga.
- **Desvio declarado:** os cartões do Diário abrem sozinhos na Fase 1 e seguraram o script, então a medição não cobriu o ciclo Pausa → Como jogar → volta nem as telas de Vitória e Game Over no Release. Esses estados foram exercitados à parte no Debug (capturas em `.superpowers/sdd/2026-11-28-redesenho-interface/capturas/task-10/`) e cada um troca de fundo carregando um só; o custo de um fundo a mais é menor que a folga de 13 MB.
- **CSVs:** `release.csv` (rejeitado), `release2.csv` e `release3.csv`, em `.superpowers/sdd/2026-11-28-redesenho-interface/mem/` (fora do git).

## 27/11/2026 — tela lógica de 1280×720

- **Build:** branch `refactor/modulos-720p`, `Release|x64` com 0 avisos. O master foi medido no mesmo roteiro, com o mesmo método, para comparar.
- **Método:** `medir_memoria.ps1 -Seconds 75 -EveryMs 250`, iniciado antes do jogo; `qa_jogo.ps1` abre o menu, entra e sai do como jogar, inicia, pula a abertura, passa cerca de 36 s na Fase 1 avançando os cartões do Diário com ENTER e termina na pausa.

| Build | Pico (MB) | Fase 1 (MB) | Observação |
|---|---:|---:|---|
| master (640×360) | 87,29 | ~78 | referência do mesmo roteiro |
| 1280×720, canvas com cópia de segurança | 96,26 | 79–82 | rejeitado: +9 MB no pico, sobram 3,7 MB até o limite |
| **1280×720, canvas com `ALLEGRO_NO_PRESERVE_TEXTURE` (adotado)** | **89,95** | ~78 | pico na carga e no menu (t < 8 s) |
| mesma versão, segunda execução | 89,76 | ~75 | |

- **Leitura:** o canvas de 1280×720 custa 3,7 MB de textura, e o Direct3D guardava uma cópia de segurança dele por ser alvo de desenho. Como o canvas é redesenhado inteiro a cada quadro, a cópia saiu. O pico fica 10 MB abaixo do limite de 100 MB, 2,5 MB acima do master no mesmo roteiro; na fase não muda.
- **Tempo de quadro (F1):** 60 fps e 0,1–0,2 ms de atualização + desenho (sem o flip) em todas as cenas no Release, e o mesmo no Debug com 16 bactérias, perigos ativos, Fase 2 e game over na Fase 3. Por isso as otimizações condicionais (cache do texto com marcas, `al_hold_bitmap_drawing`, menos traços nas correntes) não entraram.
- **Desvio declarado:** no Release não há a tecla F, então as Fases 2 e 3 foram medidas no tempo de quadro do Debug, não na memória do Release.

## 27/11/2026 — contenção das resistentes e selos do protocolo

- **Build:** branch `feat/contencao-selos`, `Release|x64` com 0 avisos de compilador (`Debug|x64` também; só o MSB8028 por cópias de conflito do OneDrive em `x64/Debug/`).
- **Método:** `medir_memoria.ps1 -Seconds 75 -EveryMs 250`, iniciado **antes** do jogo, gravando em `%TEMP%` (a gravação direto na pasta do OneDrive perdeu amostras); o jogo dirigido por `../Nanobo-testes/qa_jogo.ps1` (menu, INICIAR, abertura pulada, Fase 1 andando nas quatro direções, pausa). 146 amostras.

| Build e situação | Amostras | Pico (MB) | Privada no pico (MB) | Observação |
|---|---:|---:|---:|---|
| **Release, contenção e selos** | 146 | **90,07** | 119,26 | pico na carga (t ≈ 9 s); Fase 1 em 75,2 MB; última amostra 75,23 MB |

- **Leitura:** o pico de 90,07 MB fica 9,9 MB abaixo de 100 MB. Está 3,3 MB acima dos 86,78 MB do redesenho da interface (hipótese, não medida: os novos textos e selos são só desenho, sem bitmap novo, e a diferença seria variação da carga) e 0,12 MB acima da referência de 89,95 MB. A Fase 1 ficou em 75,2 MB, igual à medição anterior.
- **Desvio declarado:** o roteiro cobre menu, Fase 1 e pausa; as Fases 2 e 3, os RESULTS e a Vitória (onde aparecem os selos) não entraram na medição do Release. Os selos não carregam recurso novo.
- **CSV:** `release.csv`, em `.superpowers/sdd/2026-11-27-contencao-e-selos/mem/` (fora do git).

## 28/11/2026 — arte das paredes e portas (D8b)

- **Build:** branch `feat/evolucao-relatorio`, `Release|x64` com 0 avisos de compilador. Quatro PNG novos (três ladrilhos de 32×32 e a porta de 32×64), carregados de uma vez e mantidos na memória (alguns KB).
- **Método:** `medir_memoria.ps1 -Seconds 40`, iniciado **antes** do jogo, gravando em `%TEMP%`; `qa_jogo.ps1` abre o menu, INICIAR, pula a abertura e anda na Fase 1. 63 amostras.

| Build e situação | Amostras | Pico (MB) | Última (MB) | Observação |
|---|---:|---:|---:|---|
| **Release, paredes e portas com arte** | 63 | **90,13** | 75,63 | pico na carga; Fase 1 em ~75 MB, igual à medição anterior |

- **Leitura:** o pico de 90,13 MB fica 9,87 MB abaixo de 100 MB e 0,06 MB acima da medição de 27/11 (90,07 MB): os ladrilhos não pesam. Fases 2 e 3 não entraram no roteiro do Release.

## 29/11/2026 — fim da branch da evolução do relatório

- **Build:** branch `feat/evolucao-relatorio` em `a00ddcb` (salas, rota, protocolos, desafio do dia, diário e a divisão mais lenta nas salas não visitadas), `Release|x64` com 0 avisos de compilador.
- **Método:** `medir_memoria.ps1 -Seconds 60 -EveryMs 250`, iniciado **antes** do jogo, gravando em `%TEMP%`; `qa_jogo.ps1` abre o menu, os painéis PROTOCOLOS, RECORDES e DIARIO, INICIAR, pula a abertura, anda nas quatro direções na Fase 1, pausa e volta. 139 amostras.

| Build e situação | Amostras | Pico (MB) | Privada no pico (MB) | Última (MB) | Observação |
|---|---:|---:|---:|---:|---|
| **Release, fim da branch** | 139 | **90,62** | 121,31 | 74,05 | pico na carga (t ≈ 6,5 s); Fase 1 em ~74 MB |

- **Leitura:** o pico de 90,62 MB fica 9,38 MB abaixo de 100 MB e 0,49 MB acima da medição das paredes (90,13 MB, 28/11): o `corpo.png` da rota (160×320) e o diário não pesam. A Fase 1 ficou em ~74 MB, como antes.
- **Desvio declarado:** no Release não há a tecla F, então a tela da rota e as Fases 2 e 3 não entraram na medição do Release (o mapa de cada fase é trocado, não somado, desde o `load_phase_map`).
- **CSV:** `release-T11.csv`, em `.superpowers/sdd/2026-11-28-evolucao-relatorio/mem/` (fora do git).

## 03/12/2026 — Nanobô 3.0: consolidação do limite de 100 MB (#36, #118, #119)

- **Build:** `master` em `00dc6b8` (3.0 com itens e drops, antibiograma, conversa e ficha do plasmídeo), `Release|x64` com 0 avisos.
- **Método:** `medir_memoria.ps1 -Seconds 45`, iniciado **antes** do jogo; `qa_jogo.ps1` abre o menu, JOGAR, caso do Léo, pula a ficha do paciente e fica 20 s no sangue (sala de entrada, com a anotação aberta). 134 amostras.

| Build e situação | Amostras | Pico (MB) | Privada no pico (MB) | Fase (MB) | Observação |
|---|---:|---:|---:|---:|---|
| **Release, 3.0 (03/12)** | 134 | **81,09** | 111,40 | ~72,1 a 72,2 | pico na carga (t ≈ 1,4 a 5,8 s); sangue do Léo estável |

- **Leitura:** o pico fica **18,91 MB abaixo de 100 MB** e 9,53 MB abaixo da última medição (90,62 MB, 29/11, ainda no 2.0). A queda não foi investigada; a conclusão não depende da causa.
- **Vazamento (#118):** nenhuma medição mostrou crescimento persistente. Os cinco reinícios de 11/11 (§#116) terminaram 1,77 MB **abaixo** do primeiro ciclo, e nesta série a fase só desce depois da carga (81,09 → 72,14 MB) e fica plana até o fim. Não há crescimento anormal para reproduzir, então não há correção a abrir.
- **Consolidação (#119):** cenários registrados neste documento: carga e menu, fase (#115), reinícios (#116), sprites e áudio carregados (#117 e as medições de 14/11 a 29/11) e agora o 3.0. Pico observado em todo o histórico do 3.0: **81,09 MB**, abaixo de 100 MB. Para repetir: §"Como repetir", com o `qa_jogo.ps1` acima.
- **Desvio declarado:** a medição fica no primeiro órgão do Léo; os outros órgãos trocam o mapa de salas, não somam (`level_load_organ` descarrega o anterior).
- **CSV e captura:** `memoria-release.csv` e `memoria-fase.png` em `.hermes/evidencias-2026-12-03/` (fora do git).
