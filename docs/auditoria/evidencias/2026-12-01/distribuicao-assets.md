# Auditoria de distribuição — Nanobô 3.0 (somente leitura)

Repo: `feat/nanobo3`, HEAD `e641b76` (2026-12-01 01:40 -03). Nada foi editado/compilado/executado; só leitura (grep, git ls-files/check-ignore/log, python). O MSI foi copiado para o scratch só para ler a tabela `File` via COM do Windows Installer.

## 1. Referências no código (src/**/*.c|h)

145 literais `"assets/..."` distintos (0 caminhos montados por `snprintf`: as salas, tiles, chefes, SFX e músicas são tabelas estáticas).

| Grupo | Qtd | Onde |
|---|---|---|
| sprites (raiz) | 49 | `src/main.c:485-616` (`al_load_bitmap`) |
| salas `salas/{leo,malaria,chagas,tb}` | 28+7+7+7 = 49 | `src/entities/entities.c:220-293` (`room_files`) |
| SFX | 14 | `main.c:685-698` (falha → `printf` + `return false` se `audio_ready`) |
| músicas | 6 | `main.c:209-211` (`music_files[0..5]`, todas checadas com `al_filename_exists` na carga) |
| chefes | 7 | `main.c:641-647` (carga fatal) |
| tiles | 7 | `entities.c:324-363` (`phases[].tileset`) |
| fundos | 6 | `main.c:137-142` (`screen_backgrounds_exist`, fatal) |
| retratos | 6 | `main.c:625-630` (fatal) |
| fonte | 1 | `main.c:468` (fatal) |

Não há nenhum literal/padrão para `assets/sprites/aderecos/` (`grep -rniE "aderec" src` → vazio).

## 2. Cruzamento (A código × B disco × C lista/vdproj × D dist)

Contagens: disco 228 (incl. `.gitkeep`/`.aseprite`/`.md`), `lista-assets.txt` 153, vdproj 161 (153 + exe + 7 DLLs), `dist/manifesto.txt` 161, `dist/Nanobo` 161, tabela `File` do MSI 161.

| Conjunto | Resultado |
|---|---|
| Referenciado e ausente no disco | **0** |
| Referenciado e ausente da lista / vdproj / manifesto / `dist/Nanobo` | **0 / 0 / 0 / 0** |
| Na lista e ausente do disco | **0** |
| MSI (File table, por nome) == lista + exe + 7 DLLs | idêntico (161 = 161) |
| Na lista e não referenciado pelo código | 8: `aderecos/leo_{sangue,vias,pulmao,intestino}_{1,2}.png` (13.456 B, peso morto) |
| Referenciado ≠ conteúdo do MSI | 3 retratos desatualizados (ver F1) |

No disco e não referenciado (passivo; 77 arquivos sem `.gitkeep`):
- 20 `aderecos/*.png` (8 do Leo na lista; 12 novos dos casos 2–4 / 2º órgão fora da lista).
- 3 chefes novos: `chefes/{chagoma,linfonodo,merossomo}.png`.
- 3 tiles novos: `tiles/{chagas_entrada,malaria_figado,tb_linfonodo}.png`.
- `macrofago_infectado.png`, `plasmodio_gameta.png` (commit 7395615, 01:38, ainda sem uso).
- Legado deliberadamente excluído pelo gerador: `bacteria_gram_*`, `celula_propria*`, `virus_fase2*`, `icone_laser_*`, `fundo_microscopico`, `parede_fase*`, `porta.png`, `nanobo.png`, `mapa_fase1-3.png`, `fundo.wav`, `cdiff_*`, `esporo_cdiff`, `microbiota_*`, `icone_{coracao,defesa,reparo,soro,ziehl}.png`.
- `.aseprite` (fontes de edição) e `.md`.

## 3. Os 7 órgãos (`phases[0..6]`)

| # | key | room_files (existem) | tileset | chefe (sprite existe) | música idx (arquivo) |
|---|---|---|---|---|---|
| 0 | leo_sangue | 7/7 (`sangue_1..6,d`) | `tiles/leo_sangue.png` ok | `vegetacao.png` ok | 1 `leo.wav` ok |
| 1 | leo_vias | 7/7 | `leo_vias.png` ok | `sincicio.png` ok | 1 ok |
| 2 | leo_pulmao | 7/7 | `leo_pulmao.png` ok | `aspergillus.png` ok | 1 ok |
| 3 | leo_intestino | 7/7 | `leo_intestino.png` ok | `pseudomembrana.png` ok | 1 ok |
| 4 | malaria | 7/7 | `malaria.png` ok | `esquizonte.png` ok | 2 `malaria.wav` ok |
| 5 | chagas | 7/7 | `chagas.png` ok | `ninho_amastigota.png` ok | 3 `chagas.wav` ok |
| 6 | tb | 7/7 | `tb.png` ok | `granuloma.png` ok | 4 `tb.wav` ok |

Músicas 0..5 (`menu, leo, malaria, chagas, tb, chefe`): todas existem, estão na lista e no MSI. Os 14 SFX também.

## 4. Instalador

- **Caminho:** WiX não é usado. É um projeto **Visual Studio Installer Projects** (`instalador/Nanobo.Instalador.vdproj`, 143 KB, arquivo-a-arquivo, `TargetPlatform` x64, `InstallAllUsers=FALSE`, `DefaultLocation=[LocalAppDataFolder]Programs\Nanobo`, atalhos com `WorkingFolder` = pasta do app), compilado por `devenv.com Nanobo.sln /Build "Release|x64" /Project instalador\Nanobo.Instalador.vdproj` em `gerar_instalador.ps1`.
- **Cadeia:** `gerar_instalador.ps1` chama `montar_distribuicao.ps1` e depois compara os `SourcePath` do vdproj com `dist\Nanobo`. Se houver diferença ele aborta (`Falha`). Então roda o devenv e copia `instalador\Release\Nanobo-1.0.0.msi` para `dist\`.
- **Payload:** `montar_distribuicao.ps1` apaga `Nanobo\x64\Release` (intermediários) e faz Rebuild Release x64 sem tolerar warnings. Resolve as DLLs por `dumpbin /dependents` e copia o runtime `VCRUNTIME140.dll` do redistribuível do VS. Valida `lista-assets.txt` contra o disco, **apaga `dist\` inteiro** e remonta `dist\Nanobo` do zero. Recusa `.pdb/.aseprite/.bak/.tmp/.log/.gitkeep` e arquivos de dado do jogador. Grava `dist\manifesto.txt` (SHA-256, tamanho, caminho).
- **Lista:** `gerar_lista_vdproj.py` gera `lista-assets.txt` = literais `assets/` do src + varredura completa de `salas, tiles, chefes, retratos, aderecos, fonts`, menos legado. Ele também reescreve o vdproj.
- **Dependência de máquina:** `SourcePath` do vdproj é relativo (`..\dist\Nanobo\...`) e não há caminho do repo hardcoded. Mas `$vs='C:\Program Files\Microsoft Visual Studio\18\Community'` é fixo nos dois `.ps1`. MSBuild e devenv têm fallback por vswhere; `dumpbin` e o `Redist` **não** têm. Também exige a extensão Installer Projects no VS.
- **Datas:**

| Arquivo | Tamanho | mtime |
|---|---|---|
| `dist/Nanobo-1.0.0.msi` | 15.240.704 B | 2026-12-01 00:52:45 |
| `instalador/Release/Nanobo-1.0.0.msi` | 15.240.704 B | 2026-12-01 00:52:45 (`cmp` = idêntico) |
| `dist/manifesto.txt` | 16.805 B | 00:52:32 |

  - Último commit em `src`: `cfe21e6` 00:52:12. O MSI é 33 s posterior, e o `Nanobo.exe` do dist (00:52:28) tem o mesmo SHA-256 do `x64/Release/Nanobo.exe` rebuildado hoje às 11:50 (build determinístico `/Brepro`). **O código no MSI está atual.**
  - Último commit em `assets` (`git log -1 --format=%ci -- assets src`): `e641b76` 01:40:05, **48 min depois do MSI**. Commits posteriores ao MSI: `ac8919f` (retratos 2–4), `7395615` (chefes/macrófago/gametócito), `6af44ef` (tiles), `e641b76` (aderecos).
  - **O MSI é "velho" só em relação a arte pós-00:52.** O 3.0 jogável está completo no MSI: as 49 salas, 7 tiles, 7 chefes, 6 retratos, 6 fundos, fonte, 14 SFX e 6 músicas, todos na lista.

## 5. .gitignore

`git check-ignore -v` nos 145 referenciados → **nenhum ignorado**. Nos 228 arquivos de `assets/` → nenhum ignorado, e todos rastreados (`git ls-files assets` cobre tudo). `dist/` (linha 400) e `instalador/Release` (`[Rr]elease/`) são ignorados, por desenho: MSI e manifesto não ficam no git. `*.log`/`*.tmp` não atingem assets. `git status` tem só `Nanobo.vcxproj` modificado (não commitado): adiciona `IntDir=build\...`.

## Achados

| ID | Sev. | Arquivo | Evidência | Achado |
|---|---|---|---|---|
| F0 | — | (todos) | cruzamento: `ref missing disk 0`, `ref not in lista/vdproj/manifesto 0` | Nenhum bloqueador: nada que o código carrega falta no disco, na lista, no vdproj, no manifesto ou no MSI; todos os órgãos carregam. |
| F1 | médio | `assets/sprites/retratos/paciente{2,3,4}.png` | sha256 disco ≠ manifesto/MSI (`3f1db31c` vs `ef8b0b61`, etc.); commit `ac8919f` 01:34 posterior ao MSI | Esses 3 arquivos **são carregados** (fatal) e o MSI leva a versão antiga: os retratos de Ana/João/Gabriel ainda são os genéricos. Rodar `gerar_instalador.ps1` de novo resolve. |
| F2 | alto (condicional) | `assets/sprites/chefes/{chagoma,linfonodo,merossomo}.png`, `tiles/{chagas_entrada,malaria_figado,tb_linfonodo}.png`, `aderecos/{chagas,chagas_entrada,malaria,malaria_figado,tb,tb_linfonodo}_{1,2}.png` | no disco e rastreados, mas 0 menções em `src/`, lista, vdproj e manifesto (18 arquivos + `macrofago_infectado`, `plasmodio_gameta`) | Quando o código passar a carregar esses assets, viram **bloqueador de instalador**. Hoje são passivos. Ao incluir: rodar `gerar_lista_vdproj.py` (PASTAS_EXTRAS já varre as pastas e traria os 18) e conferir que `gerar_instalador` não aborta por divergência vdproj×dist. Os 2 sprites soltos não estão em PASTAS_EXTRAS. |
| F3 | médio | `assets/sprites/aderecos/*` (20 PNGs) | `grep -rniE aderec src` vazio | Nenhum código carrega aderecos; os 8 do Leo (13,4 KB) vão no MSI sem uso. Ou falta a carga no código, ou é arte pendente. |
| F4 | baixo | `src/main.c:~665-673`, `src/render/tiles.c:47` | só `phases[0..2].tileset` são checados na carga (`for i<3`); os demais só fazem `printf("couldn't load tile atlas")` | Um atlas ausente dos órgãos 3..6 não sai com exit 1; o órgão abriria sem tiles. Hoje todos existem. As salas ausentes, ao contrário, derrubam (`couldn't load the rooms`, `return 1`). |
| F5 | baixo | `instalador/montar_distribuicao.ps1:13`, `gerar_instalador.ps1:16` | `$vs='C:\Program Files\...\18\Community'` | `dumpbin` e redist só funcionam nessa instalação do VS, sem vswhere. Falha limpa (`Falha`), mas o build não é portátil. |
| F6 | baixo | `Nanobo.vcxproj` (modificado, não commitado) × `montar_distribuicao.ps1` | diff: `IntDir=$(ProjectDir)build\...` | O script apaga `Nanobo\x64\Release`, que deixa de ser o diretório de intermediários; o apagamento passa a não limpar nada (risco de `MSB8028`/obj velho). |
| F7 | baixo | `docs/planejamento/release.md:109`, `AGENTS.md` | "46 arquivos de dist\Nanobo", "37 PNGs" | Docs defasadas: dist tem 161 arquivos, e o código carrega 145 literais. |
| F8 | baixo | `src/main.c` (sem `al_change_directory`) | grep vazio | Os assets são relativos ao diretório de trabalho. O atalho do MSI define `WorkingFolder`, então funciona; lançar o `.exe` de outro diretório quebra. |
| F9 | baixo | `nanobo_*.txt` | `DefaultLocation=[LocalAppDataFolder]Programs\Nanobo`, `InstallAllUsers=FALSE` | OK. Ranking/diário/opções ficam gravável por usuário e a montagem proíbe esses arquivos no payload. |
