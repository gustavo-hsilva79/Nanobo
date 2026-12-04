<div align="center">

# Nanobô

**Jogo educacional 2D desenvolvido em C com Allegro 5.**

Um nanorrobô explora o interior do corpo humano, identifica o agente de cada sala com o scanner e escolhe a arma certa para tratar a infecção de cada paciente.

</div>

## Sobre o projeto

Nanobô é um jogo educacional desenvolvido para o Projeto Integrador II. O jogador percorre os órgãos de um paciente, identifica os invasores com o scanner e decide como agir; o acerto e o erro têm consequência na partida.

O ciclo central do jogo é:

**Explorar → Escanear → Identificar → Decidir → Agir → Consequência**

> **Status:** versão **1.0.0 entregue em 04/12/2026**: o Nanobô 3.0 na `master`, com o instalador na [release v1.0.0](https://github.com/gustavo-hsilva79/Nanobo/releases/tag/v1.0.0). O relatório da entrega está em [`docs/entrega/relatorio-pi.md`](docs/entrega/relatorio-pi.md).
>
> **Nanobô 3.0 (30/11/2026):** a partida virou um **caso** (um paciente) do começo ao fim. São **quatro casos**: Léo (16 anos, quatro órgãos), malária, Chagas e tuberculose. Cada órgão é uma dungeon de **salas de texto** de 40×20 tiles — cinco salas mais o chefe no Léo, seis mais o chefe nos demais casos —, com portas que travam até a ameaça ser contida, um puzzle por órgão e um desvio opcional de recompensa. O menu leva a **CASOS**, e o progresso fica em `nanobo_progresso.txt`; o caso 4 só abre depois de vencer os três primeiros uma vez. Cada caso tem **Top 10 próprio** (`nanobo_ranking_<caso>.txt`) e o **tente novamente** sem limite. A pontuação ganhou **combo** (até ×4), bônus de sala e de chefe, e cada órgão recebe uma **nota S/A/B/C**. O antigo DIÁRIO virou **FICHÁRIO**, com abas de agentes, armas e conversas. A fonte de bitmap própria traz acentos e maiúsculas acentuadas.
>
> O histórico das versões anteriores (M3, M3.5, M4, M5 parcial e a branch `feat/evolucao-relatorio`) está nos documentos de planejamento; o estado corrente do produto é este README.

## Núcleo do jogo

- **Exploração** de uma dungeon microscópica: cada sala ocupa uma tela de 640×320 unidades do mundo (40×20 tiles de 16 px), desenhada em 2× no canvas de 1280×720.
- **Scanner instantâneo**, em duas camadas: a primeira mostra a forma (e o nome, nos agentes já conhecidos) e a segunda revela grupo, estrutura e a anotação. O alvo é o agente sob o cursor, dentro do alcance.
- **Identificação única** dos agentes: cada um só rende a anotação do fichário uma vez.
- **Combate** com arma por caso, escolhida pelas teclas ou pela **roda de armas** (`Tab`), projétil, defesa com recarga, vida em duas barras e invulnerabilidade curta depois do dano.
- **Regras de tratamento**: a bactéria pede duas doses da arma certa, e a arma errada trava o disparo por 2 s. A resistência aparece no bacilo **multirresistente** da tuberculose (seis doses do Tratamento combinado) e no **plasmídeo** do intestino.
- **Salas que travam**: uma sala de combate fecha as portas ao entrar e abre quando a ameaça é contida. Entrada, item, posto e recompensa nunca travam.
- **Itens e ferramentas**: a sala de combate contida pode soltar um item. Pode sair Reparo, Soro, Pulso magnético, Sonda (lê a 1ª camada de tudo na sala) ou Barreira de muco (3 s sem dano). O item vai para o **inventário** (`I`): `F` usa e `Q` troca. Há ainda o **item do órgão**, que fica com o jogador até o fim do caso.
- **Células do paciente** fogem do perigo, e o Nanobô as atravessa. Acertar uma célula custa vitais.
- **Chefes** com fases, barra própria e regras que reutilizam o que o jogador aprendeu no órgão.

## Os quatro casos

| Caso | Paciente | Órgãos | Duração-alvo |
| --- | --- | --- | --- |
| **1 — Léo** | Léo Martins Ferreira, 16 anos | sangue → coração, vias aéreas, pulmão, intestino | cerca de 25 min |
| **2 — malária** | Ana Beatriz Souza, 15 anos, comunidade ribeirinha do Amazonas | uma dungeon (fígado e sangue) | cerca de 7 min |
| **3 — Chagas** | João Pedro Almeida, 17 anos, interior do Pará | uma dungeon (sangue e músculo do coração) | cerca de 7 min |
| **4 — tuberculose** | Gabriel Rocha, 18 anos, São Paulo | uma dungeon; é o caso final | cerca de 8 min |

Os casos 1 a 3 ficam abertos desde o início. O caso 4 abre quando os três primeiros forem vencidos ao menos uma vez. A tecla `U` de QA (só no Debug) libera tudo sem gravar progresso.

### Armas e itens por órgão

| Órgão | Armas | Item do órgão |
| --- | --- | --- |
| Léo — sangue → coração | Ruptura e Dissolução | **Bisturi**: corta coágulo e fibrina e tira a armadura do chefe |
| Léo — vias aéreas | Neutralização (anticorpos) | **Ataque T**: lise da célula infectada |
| Léo — pulmão | Ruptura (não age em fungo — é a lição) | **Perfuração** (antifúngico) |
| Léo — intestino | Ruptura (mata o *C. difficile* e também a microbiota que acertar) | **Espectro estreito**: o tiro atravessa os aliados |
| Malária | Esquizonticida | **Cura radical**: age no hipnozoíto dormente |
| Chagas | Tripanocida | **Ataque T**: destrói a célula do músculo com ninho |
| Tuberculose | Ruptura e Dissolução (sem efeito no bacilo de Koch — a pegadinha) | **Coloração de Ziehl-Neelsen**, que libera o **Tratamento combinado** |

As armas são **regra do jogo, inspiradas em tratamentos reais**; a classificação biológica de cada uma está em [conteúdo biológico](docs/game-design/conteudo-biologico.md).

### Salas, rota e progressão

- Cada sala é um arquivo de texto em `assets/salas/<caso>/`, com cabeçalho e uma grade de 20 linhas por 40 colunas. A geometria, a colisão e as âncoras de encontro saem da grade.
- Os encontros são sorteados por sala a partir dos modelos do caso; uma sala que trava nunca exige uma arma que o jogador ainda não tem.
- **Puzzles** (um por órgão) usam o item recém-obtido: antibiograma (colher amostras, corar e ler o halo), células escondidas, corrida da hifa, ponte de plasmídeo, ciclo sincronizado, interceptação e coloração de Ziehl-Neelsen.
- No caso do Léo, depois do primeiro órgão o jogador escolhe a **rota** (vias aéreas ou pulmão); o órgão deixado por último fica mais difícil.
- A partida é **arcade**: ao zerar a integridade ou os vitais, aparece **TENTE NOVAMENTE? 9…0**. Não há limite de tentativas: tentar de novo recomeça o órgão atual com os pontos e os vitais do início dele. Recusar, ou chegar a zero, leva ao Game Over do caso. Os vitais do paciente vão até 160, com piso de 60 entre órgãos.

### Pontuação e recordes

- **+10 por ameaça** inicial neutralizada; filhas de divisão, brotos e esporos valem 0.
- **Bônus de vitais** no fim do órgão (vitais × 0,5), **bônus de sala** (conter dentro do tempo-alvo e sem dano) e **bônus de chefe**.
- **Combo** de decisões certas seguidas, até ×4; um erro zera.
- **Nota do órgão** (S/A/B/C), carimbada nos Resultados, calculada sobre pontos, tempo, vitais e erros.
- **Top 10 por caso** em `nanobo_ranking_<caso>.txt`; o nome é pedido na Vitória e só a Vitória grava. O `nanobo_ranking.txt` antigo fica no disco e não é importado.
- **Fichário** (`nanobo_diario.txt`) com as anotações e conversas já lidas, e **progresso** dos casos (`nanobo_progresso.txt`).
- **Opções** (`nanobo_opcoes.txt`): volume da música, volume dos efeitos, tela cheia, tremor de tela e velocidade do texto.

## Controles atuais

| Controle | Ação |
| --- | --- |
| setas ou `WASD` | mover o Nanobô |
| cursor | mirar; dentro da partida o cursor do sistema vira a mira desenhada |
| botão esquerdo | atirar na direção do cursor |
| botão direito sobre o agente | escanear: revela a próxima camada do alvo (instantâneo) |
| `1` / `2` / `3` | escolher a ferramenta da posição na fase |
| `4` | escolher o item do órgão, quando o caso já o carrega |
| `Tab` | abrir a roda de armas (mostra como cada arma age); `Tab` ou clique confirma, `ESC` cancela |
| `X` | defesa: 2 s de imunidade e 3 s de recarga |
| `F` | usar o item selecionado (o Pulso magnético destrói tiros inimigos e empurra os agentes) |
| `Q` | trocar o item selecionado |
| `I` | abrir o inventário (pausa a fase) |
| `E` | interagir de perto: estação de coloração, item no pedestal, kit e exame do G6PD, dispositivos |
| `1` a `4` na estação | escolher o reagente; o `3` segura o álcool |
| `ENTER` | confirmar o botão em foco |
| `ESPAÇO` | avançar a abertura, o diálogo e a anotação; no "como jogar", adiantar |
| `ESC` | pausar / retomar; no briefing, pular; fechar painéis |
| setas no menu | andar o foco pelos seis botões (JOGAR, FICHÁRIO, COMO JOGAR, RECORDES, OPÇÕES, SAIR) |
| setas no painel RECORDES | trocar o caso do Top 10 |
| clique | qualquer botão do menu, dos casos, da rota e das telas finais |
| `F11` | tela cheia |
| `F1` | medição de fps e tempo de quadro |

> O mouse controla mira, ataque e scanner; o teclado fica com movimento, defesa, ferramentas, pausa e navegação. `ESPAÇO` e `J` não são mais ataque e scanner.

> `F9`, `G`, `H`, `J`, `K`, `L`, `B`, `N` e `U` são teclas de QA e existem apenas no build Debug (concluir o órgão, forçar o TENTE NOVAMENTE?/Game Over, identificar tudo e concluir, uma camada a mais em todos, criar biofilme e nuvem, encurtar o lisogênico, pular para o chefe, conter a sala atual e liberar os casos). O Release não permite saltar estados.

## Requisitos da disciplina

Os requisitos finais registrados no planejamento do projeto são:

- Menu inicial.
- Game Over.
- Múltiplas fases.
- Entrada por teclado e mouse.
- Animação por spritesheet.
- Música e efeitos sonoros.
- Hi-score persistente.
- Uso máximo de 100 MB de RAM.
- Instalador para Windows.

Animação por spritesheet, música e efeitos sonoros entraram em 11/11/2026 (#30–#32). O limite de RAM é medido no Release: em 03/12/2026, o pico foi de **81,12 MB** na carga e o jogo ficou em cerca de **72 MB** na fase. O roteiro datado está em [Medição de memória](docs/planejamento/qa-memoria.md), e a tabela com a evidência de cada requisito está na [regressão final](docs/planejamento/qa-regressao-final.md). O instalador é montado por `instalador/montar_distribuicao.ps1` e empacotado pelo projeto `instalador/Nanobo.Instalador.vdproj`.

## Tecnologias

| Tecnologia | Uso |
| --- | --- |
| **C11** | Linguagem principal |
| **Allegro 5** | Biblioteca para desenvolvimento do jogo 2D |
| **Visual Studio 2022** | Ambiente de desenvolvimento (toolset v143) |
| **Git / GitHub** | Versionamento e colaboração |

## Instalação

O instalador é o `Nanobo-1.0.0.msi`, anexado à [release 1.0.0](https://github.com/gustavo-hsilva79/Nanobo/releases/tag/v1.0.0) e gerado em `dist\` por `instalador/gerar_instalador.ps1`.

- A instalação é **por usuário** e não pede administrador. A pasta padrão é `%LOCALAPPDATA%\Programs\Nanobo`.
- O instalador cria atalhos "Nanobô" no menu Iniciar e na Área de Trabalho, com o ícone do jogo. O mesmo ícone vai embutido no `Nanobo.exe` (`src/recursos.rc`) e aparece na janela e na barra de tarefas.
- O `.msi` segue o guia de instalador da disciplina (`tutorial_instalador_jogo_allegro.pdf`). A conferência item a item está em [Release e distribuição](docs/planejamento/release.md), §"Atualização de 04/12".
- Para desinstalar, use a entrada "Nanobô 1.0.0" em *Aplicativos instalados*. Os arquivos que o jogo grava (recordes, fichário, opções e progresso) ficam na pasta e preservam os dados numa reinstalação.
- Para gerar o instalador, é preciso a extensão **Microsoft Visual Studio Installer Projects 2022**. O passo a passo e a verificação estão em [Release e distribuição](docs/planejamento/release.md).

## Como compilar e executar

Pré-requisitos: **Windows** e **Visual Studio 2022** com a carga de trabalho de desenvolvimento para desktop com C++.

1. Abra `Nanobo.sln` no Visual Studio.
2. Na primeira vez, deixe o Visual Studio **restaurar os pacotes NuGet** — `Allegro 5.2.11.3` e `AllegroDeps 1.16.0`, listados em `packages.config`. Se o build reclamar de `packages\Allegro*.targets` ausente, restaure os pacotes; não edite o projeto para contornar.
3. Escolha a configuração **Debug | x64** (ou **Release | x64**) e compile com `Ctrl+Shift+B`. As configurações Win32 são legadas. O projeto compila em **C11** (`/std:c11`) com nível de aviso 4 e exige **zero avisos**.
4. Execute a partir da **raiz do repositório** (a pasta onde está `Nanobo.sln`): o jogo carrega os recursos por caminho relativo, como `assets/sprites/nanobo_spritesheet.png`.

O executável fica em `x64\Debug\Nanobo.exe`, ou `x64\Release\Nanobo.exe` na configuração Release.

Sem a IDE, a partir da raiz do repositório:

```powershell
& "C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe" `
    Nanobo.vcxproj -p:Configuration=Debug -p:Platform=x64 -t:Build -v:minimal -nologo
```

Em outra máquina, localize o MSBuild com `vswhere -latest -requires Microsoft.Component.MSBuild -find "MSBuild/**/Bin/MSBuild.exe"`. Feche o `Nanobo.exe` antes de recompilar: o executável aberto trava o link (`LNK1104`).

## Testes

Os testes **não ficam no repositório**: vivem na pasta irmã `../Nanobo-testes/`, compartilhada entre as árvores de trabalho.

O portão de tudo é um comando só, a partir da raiz do repositório. Ele compila os testes de módulo, o harness de regras e o registro de textos e roda as áreas em paralelo:

```bash
python -I ../Nanobo-testes/testar.py            # tudo; em 03/12/2026: 5584 passaram, 0 falharam
python -I ../Nanobo-testes/testar.py salas      # bot do 3.0 nas salas com dívida de âncora
python -I ../Nanobo-testes/testar.py bots 20    # leitor e chutador por órgão
```

Os comandos abaixo rodam as partes separadas:

- **Testes de módulo (`t3`)** — compilam os módulos puros (sem Allegro) e uma área por vez:

  ```bash
  NANOBO_SRC=$PWD bash ../Nanobo-testes/t3/build_tests.sh                     # todas as áreas
  NANOBO_SRC=$PWD bash ../Nanobo-testes/t3/build_tests.sh level,items,score    # áreas escolhidas
  ```

  Saída esperada: `N passaram, 0 falharam`.

- **Harness de regras** — compila `src/gameplay`, `src/entities` e `src/core` junto do `harness_combate.c` e roda as regras da partida:

  ```bash
  NANOBO_SRC=$PWD TMPDIR="$TEMP" bash ../Nanobo-testes/build_harness.sh
  ```

  Saída esperada: `N passaram, 0 falharam`. O `TMPDIR` aponta para uma pasta sem acentos porque o `cmd.exe` não lê o caminho do repositório.

- **Texto desenhado** — confere que toda string da interface está registrada em [textos do jogo](docs/game-design/textos-do-jogo.md):

  ```powershell
  python -I ../Nanobo-testes/conferir_textos.py .
  ```

  Saída esperada: `0 literais sem linha no registro, 0 linhas sem texto no codigo`.

## Estrutura do projeto

```text
Nanobo/
├── src/                    # Código-fonte (C11, 22 arquivos no .vcxproj)
│   ├── core/               # Máquina de estados das cenas e opções
│   ├── entities/           # Dados: agentes, fases, casos e chefes
│   ├── gameplay/           # Regras, salas (level.c), itens, pontuação, chefes,
│   │                       # puzzles, Top 10, diário/progresso
│   ├── render/             # Mundo, efeitos (feel.c), tiles e desenho dos chefes
│   ├── scenes/             # Enum das cenas
│   └── ui/                 # Kit de interface, HUD, telas, diálogos e fichário
│
├── assets/                 # Recursos utilizados pelo jogo
│   ├── salas/              # As salas de texto de cada caso
│   ├── sprites/            # Agentes, chefes, retratos, adereços, tiles e ícones
│   ├── backgrounds/        # Fundos das telas
│   ├── audio/              # Música (music/) e efeitos (sfx/)
│   ├── fonts/              # Fonte de bitmap do jogo
│   └── data/
│
├── instalador/             # Projeto do MSI e script de distribuição
├── docs/                   # Documentação do projeto
│   ├── game-design/
│   ├── planejamento/
│   └── arquivo/            # o que não é mais referência viva
│
├── Nanobo.sln              # Solução do Visual Studio
└── Nanobo.vcxproj          # Projeto do Visual Studio
```

> **Atenção:** entram na compilação apenas os `<ClCompile>` listados em `Nanobo.vcxproj`; a lista do projeto é a fonte de verdade. O `src/scenes/scenes.h` também é compilado, porque `src/core/game.h` o inclui.

## Planejamento acadêmico

| Marco | Data | Natureza |
| --- | --- | --- |
| One Sheet Paper | 09/09/2026 | Entrega acadêmica |
| Projeto de Software + Kanban | 23/09/2026 | Entrega acadêmica |
| PoC | 07/10/2026 | Entrega acadêmica |
| MVP | 04/11/2026 | Entrega acadêmica |
| Entrega final + apresentação | 02/12/2026 | Entrega acadêmica |

Cada etapa corresponde a 20% da avaliação conforme o planejamento acadêmico registrado para o projeto. Entre os marcos acadêmicos existem marcos internos, como o **M5 — Release Candidate**, que não compõem nota.

A lista completa dos marcos, com o objetivo e o critério de foco de cada um, está em [Milestones](docs/planejamento/milestones.md).

## Documentação

> Documentos marcados como *registro* foram escritos na data da entrega e não são atualizados; o estado corrente do produto está neste README.

- [One Sheet](docs/one-sheet.md) *(registro de 09/09/2026)*
- [GDD](docs/game-design/gdd.md)
- [Escopo](docs/game-design/escopo.md)
- [Decisões de Game Design](docs/game-design/decisoes.md)
- [Desenho do Nanobô 3.0](docs/superpowers/specs/2026-11-29-nanobo3-design.md)
- [Contrato do Nanobô 3.0](docs/superpowers/specs/2026-11-29-nanobo3-contrato.md)
- [Conteúdo biológico e objetivos de aprendizagem](docs/game-design/conteudo-biologico.md)
- [Glossário](docs/game-design/glossario.md)
- [Regras do scanner](docs/game-design/scanner.md)
- [Estados do vírus da Fase 2](docs/game-design/fase2-virus.md) *(histórico do 2.x)*
- [Fungos da Fase 3](docs/game-design/fase3-fungos.md) *(histórico do 2.x)*
- [Referências biológicas das Issues #2 e #177](docs/planejamento/referencias-biologicas-issues-2-177.md)
- [Kanban](docs/planejamento/kanban.md)
- [Milestones](docs/planejamento/milestones.md)
- [Plano de Execução](docs/planejamento/plano-de-execucao.md)
- [Plano de execução do backlog restante](docs/planejamento/plano-backlog-restante.md)
- [Projeto de Software](docs/planejamento/projeto-de-software.md) *(registro de 23/09/2026)*
- [Divisão de Issues da dupla](docs/planejamento/divisao-issues-dupla.md)
- [Guia: mover código do main.c para os módulos](docs/planejamento/guia-refatoracao-modulos.md)
- [Fluxo de estados](docs/planejamento/fluxo-estados.md)
- [Interação por mouse](docs/planejamento/interacao-mouse.md)
- [Registro da PoC](docs/planejamento/qa-poc.md)
- [QA do MVP](docs/planejamento/qa-mvp.md)
- [Medição de memória](docs/planejamento/qa-memoria.md)
- [Regressão final](docs/planejamento/qa-regressao-final.md)
- [Execução das correções da auditoria](docs/auditoria/execucao-correcoes-2026-10.md)
- [Validação da máquina de estados](docs/planejamento/qa-maquina-estados.md)
- [Validação do carregamento de recursos](docs/planejamento/qa-recursos.md)
- [Catálogo de recursos](assets/catalogo-recursos.md)
- [Documentos arquivados](docs/arquivo/README.md)

## Desenvolvimento

O desenvolvimento é incremental e orientado por riscos. A prioridade é validar o núcleo técnico e educacional antes de investir em conteúdo e polimento.

A referência operacional das tarefas é o Kanban do projeto. Os documentos de design registram decisões e regras; Issues representam trabalho executável.

## Equipe

- **Gustavo Herick Silva**
- **Eric Brito Sampaio de Melo**

## Projeto Integrador

Projeto acadêmico desenvolvido como parte do **Projeto Integrador II — 2026**.

## Licença

Consulte o arquivo [LICENSE.txt](LICENSE.txt) para informações sobre a licença do projeto.

---

README inspirado em boas práticas e referências de organização apresentadas no [Awesome README](https://github.com/matiassingers/awesome-readme).
