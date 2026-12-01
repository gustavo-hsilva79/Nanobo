<div align="center">

# Nanobô

**Jogo educacional 2D desenvolvido em C com Allegro 5.**

Um nanorrobô explora um ambiente microscópico inspirado no interior do corpo humano, analisa organismos por meio de um scanner e utiliza as informações obtidas para tomar decisões.

</div>

## Sobre o projeto

Nanobô é um projeto de jogo educacional desenvolvido para o Projeto Integrador II. A proposta combina exploração, investigação e tomada de decisão com conteúdos do Ensino Médio, fazendo com que o aprendizado participe do gameplay.

O ciclo central do jogo é:

**Explorar → Escanear → Identificar → Decidir → Agir → Consequência**

O jogador deve interpretar as informações obtidas pelo scanner para decidir como agir, em vez de responder apenas a um quiz separado.

> **Status:** em desenvolvimento.
>
> **Estado do build atual (30/11/2026):** três fases jogáveis (bactérias, vírus e fungos), scanner em duas camadas, combate e contenção, telas de briefing/resultados/vitória/Game Over, ranking Top 10 persistente, música e seis efeitos sonoros. A regressão manual registrada em 30/11 aprovou a progressão até a Vitória, o reinício, o combate básico, a defesa e o áudio; consulte [QA da regressão final](docs/planejamento/qa-regressao-final.md). Pendências de release, como teste em máquina limpa, permanecem listadas nos documentos de QA.
>
> **M3 — PoC (07/10/2026):** o núcleo de investigação está implementado e jogável — movimentação por teclado, scanner com seleção do alvo válido mais próximo, leitura em duas camadas e identificação única por agente. O roteiro reproduzível e o resultado observado estão em [Registro da PoC](docs/planejamento/qa-poc.md).
>
> **M3.5 — core gameplay (concluído, 18/10/2026):** o combate está no código — ataque com laser, projétil, resistência e neutralização, defesa com cooldown, vida em corações, dano por contato e Game Over por vida zerada. O encontro tem **9 agentes** (3 Gram+, 3 Gram− e 3 células), num mundo de 1920×512 que rola com a câmera: a tela lógica é **640×360**, ampliada na janela por escala inteira. A célula própria anda mais devagar e atacar uma célula custa 1 de vida ao Nanobô. Menu, pausa e tela de Game Over também estão prontos. A pontuação e a conclusão da fase foram implementadas em 23–25/10 (#18/#26). Os roteiros estão em [Registro da PoC](docs/planejamento/qa-poc.md) e no [QA do MVP](docs/planejamento/qa-mvp.md).
>
> **M4 — MVP (26/10/2026):** o fluxo da partida está fechado — cada fase conclui em `RESULTS` sem tecla de teste, a tela de Resultados mostra pontos, ameaças neutralizadas, agentes identificados e o bônus, `RESULTS` leva à próxima fase quando ela existe e a `VICTORY` na última, e `VICTORY`/`GAME OVER` reiniciam com reset completo. A HUD ganhou objetivo, `restam x/6`, estado do raio e marca do destino; o menu ganhou a instrução mínima (objetivo, controles e a regra Gram/laser); a camada 2 do scanner deixou de entregar a classificação pronta; perder o foco pausa a partida. Evidências em [QA do MVP](docs/planejamento/qa-mvp.md).
>
> **Build de 04/11:** a camada 1 do scanner mostra a coloração (**roxo** ou **vermelho**) e o **nome do agente**; a camada 2 mostra o grupo, a estrutura e a frase de revisão; as armas se chamam **Ruptura** e **Dissolução**, com projétil neutro distinguido pela forma; as bactérias usam **sprite neutro** até a camada 1 e ganham **anel colorido permanente** depois. O **briefing de três cartões** abre toda partida — inclusive depois de Vitória e Game Over — e se pula com `ESC`. Os resultados ganharam o painel `o que a partida mostrou`. O pulso de 0,75 s continua ausente do build; a trava de 2 s e a perseguição (RF-06) entraram em 04/11 (`docs/game-design/decisoes.md`). Continua nos Resultados carrega a Fase 2 e preserva a pontuação; a última fase leva à Vitória, que mostra o total da run, o tempo total e o recorde. O recorde é a melhor pontuação da run, gravada em nanobo_hiscore.txt; a decisão de 05/11 é que só a Vitória grave, mas o build de 04/11 ainda grava no Game Over (#34/#82).

> **M5 parcial (11/11/2026):** oito issues fecharam numa branch só. O Nanobô acelera e freia (#179), o jogo tem **seis efeitos sonoros** e **música em loop de 16 s** (#31/#32), o sprite do jogador é o **spritesheet animado nas quatro direções** (#30) e as regras dos estados do vírus da Fase 2 estão em [fase2-virus.md](docs/game-design/fase2-virus.md) (#83). A memória foi medida em build Release: pico de **79,41 MB** de working set, 78,0–78,3 MB em partida e nenhum crescimento em cinco reinícios (#114–#116), em [qa-memoria.md](docs/planejamento/qa-memoria.md).

## Núcleo do jogo

- Exploração de um mundo microscópico com câmera que percorre um cenário de 1920×512 unidades.
- Scanner acionado sobre o alvo sob o cursor, dentro do alcance; revela duas camadas e registra cada identificação uma única vez.
- Combate com ferramentas específicas para cada fase, projéteis, resistência, defesa, integridade do Nanobô e vitais do paciente.
- **Fase 1 — bactérias:** diferenciação entre bactérias Gram-positivas, Gram-negativas e células do paciente; tratamento em doses, resistência e divisão bacteriana.
- **Fase 2 — vírus:** ciclo lisogênico/eclipsado, ruptura da célula hospedeira, vírus livres, infecção e lise.
- **Fase 3 — fungos:** leveduras, colônias de bolor, esporos e perigos associados ao crescimento fúngico.
- Pontuação por ameaças elegíveis neutralizadas, bônus de identificação completa por fase e ranking persistente **Top 10** em `nanobo_ranking.txt`. O arquivo antigo `nanobo_hiscore.txt` é reconhecido para migração.
- Progressão pelas três fases até a Vitória; derrota por integridade zerada e reinício com estado da partida restaurado.

### Fases implementadas

**Fase 1 — bactérias e células saudáveis**

O jogador identifica bactérias Gram-positivas e Gram-negativas e diferencia esses agentes das células do paciente. A leitura do scanner orienta a escolha entre Ruptura, Dissolução e a ferramenta de Reserva, quando disponível.

**Fase 2 — vírus**

Os vírus começam no estado lisogênico dentro de células hospedeiras, podem avançar para o eclipse e romper a célula. Os vírus livres podem infectar outras células; o jogador utiliza Neutralização e Lise conforme o alvo.

**Fase 3 — fungos**

A fase apresenta leveduras, colônias de bolor e esporos. O jogador usa as ferramentas disponíveis para combater os fungos e proteger as células do paciente. As regras detalhadas estão em [Fase 3 — fungos](docs/game-design/fase3-fungos.md).

## Controles atuais

| Controle | Ação |
| --- | --- |
| setas ou `WASD` | mover o Nanobô |
| cursor | mirar; dentro da fase o cursor do sistema vira a mira desenhada |
| botão esquerdo | atirar na direção do cursor |
| botão direito sobre o agente | escanear: revela a próxima camada do alvo sob o cursor |
| `1` / `2` (e `3` na Fase 1) ou roda do mouse | selecionar/alternar entre as ferramentas disponíveis na fase atual |
| `X` | defesa: 2 s de imunidade e 3 s de recarga |
| `ESC` | pausar / retomar; no briefing, pular |
| `ENTER` | iniciar partida, confirmar, nova partida |
| clique em `INICIAR` | iniciar partida no menu |
| `F11` | tela cheia |

> `ESPAÇO` e `J` **não são mais** ataque e scanner desde #198: o mouse controla mira, ataque e scanner, e o teclado fica com movimento, defesa, troca de arma, pausa e navegação.

> `F`, `G` e `H` são teclas de QA e existem apenas no build Debug (concluir a fase com/sem bônus e forçar Game Over). O Release não permite saltar estados.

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

Animação por spritesheet, música e efeitos sonoros foram implementados (#30–#32). A medição da regressão final de 28/11 registrou pico de **90,01 MB de Working Set** no Release, abaixo do limite de 100 MB; consulte [QA da regressão final](docs/planejamento/qa-regressao-final.md) e [QA de memória](docs/planejamento/qa-memoria.md). O MVP foi inicialmente centrado na Fase 1; o build atual já contém as três fases.

## Tecnologias

| Tecnologia | Uso |
| --- | --- |
| **C** | Linguagem principal |
| **Allegro 5** | Biblioteca para desenvolvimento do jogo 2D |
| **Visual Studio** | Ambiente de desenvolvimento atual |
| **Git / GitHub** | Versionamento e colaboração |

## Como compilar e executar

Pré-requisitos: **Windows** e **Visual Studio** com a carga de trabalho *Desenvolvimento para desktop com C++* e o toolset MSVC **v143** (usado nas configurações x64 do projeto). O ambiente usado na validação mais recente foi Visual Studio 18 Community.

1. Abra `Nanobo.sln` no Visual Studio.
2. Na primeira vez, deixe o Visual Studio **restaurar os pacotes NuGet** — `Allegro 5.2.11.3` e `AllegroDeps 1.16.0`, listados em `packages.config`. Se o build reclamar de `packages\Allegro*.targets` ausente, restaure os pacotes; não edite o projeto para contornar.
3. Escolha **Debug | x64** ou **Release | x64** e compile com `Ctrl+Shift+B`. As configurações Win32 são legadas. A linguagem do projeto é **C**; o compilador está configurado com `/std:c11`, nível de aviso 4 e SDLCheck. Código novo deve compilar sem avisos em Debug e Release.
4. Execute a partir da **raiz do repositório** (a pasta onde está `Nanobo.sln`): o jogo carrega os recursos por caminho relativo, como `assets/sprites/nanobo_spritesheet.png`.

O executável fica em `x64\Debug\Nanobo.exe`, ou `x64\Release\Nanobo.exe` quando a configuração é Release.

## Estrutura do projeto

```text
Nanobo/
├── src/
│   ├── main.c
│   ├── core/       # game.c, game.h — máquina de estados
│   ├── entities/   # entities.c, entities.h — estruturas e dados das entidades
│   ├── gameplay/   # gameplay.c, gameplay.h, ranking.c — regras e ranking persistente
│   ├── render/     # world.c, feel.c, render.h — mundo e efeitos visuais
│   ├── scenes/     # scenes.h — identificadores das cenas
│   └── ui/         # ui_kit.c, hud.c, screens.c, ui.h, layout.h
├── assets/
│   ├── sprites/
│   ├── backgrounds/
│   └── audio/      # música e efeitos sonoros
├── docs/
│   ├── game-design/
│   ├── planejamento/
│   ├── auditoria/
│   └── arquivo/
├── instalador/     # projeto .vdproj e scripts PowerShell de distribuição
├── Nanobo.sln
├── Nanobo.vcxproj
└── packages.config
```

> **Arquivos compilados:** o `Nanobo.vcxproj` inclui 10 unidades `.c`: `src/main.c`, `src/core/game.c`, `src/entities/entities.c`, `src/gameplay/gameplay.c`, `src/gameplay/ranking.c`, `src/render/world.c`, `src/render/feel.c`, `src/ui/ui_kit.c`, `src/ui/hud.c` e `src/ui/screens.c`. Os arquivos `.h` são incluídos por essas unidades; não são unidades de compilação independentes.

## Planejamento acadêmico

| Marco | Data | Natureza |
| --- | --- | --- |
| One Sheet Paper | 09/09/2026 | Entrega acadêmica |
| Projeto de Software + Kanban | 23/09/2026 | Entrega acadêmica |
| PoC | 07/10/2026 | Entrega acadêmica |
| MVP | 04/11/2026 | Entrega acadêmica |
| Entrega final + apresentação | 02/12/2026 | Entrega acadêmica |

Cada etapa corresponde a 20% da avaliação conforme o planejamento acadêmico registrado para o projeto. Entre os marcos acadêmicos existem dois marcos internos, **M3.5 — Construção do Core Gameplay** (21/10) e **M5 — Release Candidate** (29/11), que não compõem nota.

A lista completa dos marcos, com o objetivo e o critério de foco de cada um, está em [Milestones](docs/planejamento/milestones.md).

## Documentação

> Documentos marcados como *registro* foram escritos na data da entrega e não são atualizados; o estado corrente do produto está neste README.

- [One Sheet](docs/one-sheet.md) *(registro de 09/09/2026)*
- [GDD](docs/game-design/gdd.md)
- [Escopo](docs/game-design/escopo.md)
- [Decisões de Game Design](docs/game-design/decisoes.md)
- [Decisões técnicas](docs/planejamento/decisoes-tecnicas.md)
- [Release e distribuição](docs/planejamento/release.md)
- [QA da regressão final](docs/planejamento/qa-regressao-final.md)
- [Estados do vírus da Fase 2](docs/game-design/fase2-virus.md)
- [Conteúdo biológico e objetivos de aprendizagem](docs/game-design/conteudo-biologico.md)
- [Glossário](docs/game-design/glossario.md)
- [Regras do scanner](docs/game-design/scanner.md)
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
