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
> **M3 — PoC (07/10/2026):** o núcleo de investigação está implementado e jogável — movimentação por teclado, scanner com seleção do alvo válido mais próximo, leitura em duas camadas e identificação única por agente. O roteiro reproduzível e o resultado observado estão em [Registro da PoC](docs/planejamento/qa-poc.md).
>
> **M3.5 — core gameplay (concluído, 18/10/2026):** o combate está no código — ataque com laser, projétil, resistência e neutralização, defesa com cooldown, vida em corações, dano por contato e Game Over por vida zerada. O encontro tem **9 agentes** (3 Gram+, 3 Gram− e 3 células), num mundo de 1920×512 que rola com a câmera: a tela lógica é **640×360**, ampliada na janela por escala inteira. A célula própria anda mais devagar e atacar uma célula custa 1 de vida ao Nanobô. Menu, pausa e tela de Game Over também estão prontos. A pontuação e a conclusão da fase foram implementadas em 23–25/10 (#18/#26). Os roteiros estão em [Registro da PoC](docs/planejamento/qa-poc.md) e no [QA do MVP](docs/planejamento/qa-mvp.md).
>
> **M4 — MVP (26/10/2026):** o fluxo da partida está fechado — cada fase conclui em `RESULTS` sem tecla de teste, a tela de Resultados mostra pontos, ameaças neutralizadas, agentes identificados e o bônus, `RESULTS` leva à próxima fase quando ela existe e a `VICTORY` na última, e `VICTORY`/`GAME OVER` reiniciam com reset completo. A HUD ganhou objetivo, `restam x/6`, estado do raio e marca do destino; o menu ganhou a instrução mínima (objetivo, controles e a regra Gram/laser); a camada 2 do scanner deixou de entregar a classificação pronta; perder o foco pausa a partida. Evidências em [QA do MVP](docs/planejamento/qa-mvp.md).
>
> **Build de 04/11:** a camada 1 do scanner mostra a coloração (**roxo** ou **vermelho**) e o **nome do agente**; a camada 2 mostra o grupo, a estrutura e a frase de revisão; as armas se chamam **Ruptura** e **Dissolução**, com projétil neutro distinguido pela forma; as bactérias usam **sprite neutro** até a camada 1 e ganham **anel colorido permanente** depois. O **briefing de três cartões** abre toda partida — inclusive depois de Vitória e Game Over — e se pula com `ESC`. Os resultados ganharam o painel `o que a partida mostrou`. O pulso de 0,75 s continua ausente do build; a trava de 2 s e a perseguição (RF-06) entraram em 04/11 (`docs/game-design/decisoes.md`). Continua nos Resultados carrega a Fase 2 e preserva a pontuação; a última fase leva à Vitória, que mostra o total da run, o tempo total e o recorde. O recorde é a melhor pontuação da run, gravada em nanobo_hiscore.txt; a decisão de 05/11 é que só a Vitória grave, mas o build de 04/11 ainda grava no Game Over (#34/#82).

> **M5 parcial (11/11/2026):** oito issues fecharam numa branch só. O Nanobô acelera e freia (#179), o jogo tem **seis efeitos sonoros** e **música em loop de 16 s** (#31/#32), o sprite do jogador é o **spritesheet animado nas quatro direções** (#30) e as regras dos estados do vírus da Fase 2 estão em [fase2-virus.md](docs/game-design/fase2-virus.md) (#83). A memória foi medida em build Release: pico de **79,41 MB** de working set, 78,0–78,3 MB em partida e nenhum crescimento em cinco reinícios (#114–#116), em [qa-memoria.md](docs/planejamento/qa-memoria.md).

> **Evolução do relatório (28–29/11/2026, branch `feat/evolucao-relatorio`):** o jogo tem **três fases** (sangue, vias aéreas e pulmão; bactérias, vírus e fungos), e cada fase é um caminho de **três salas** com paredes, pilares e portas que se fecham quando o Nanobô entra numa sala com ameaça e só abrem quando ela é contida. Depois da Fase 1 o jogador **escolhe a rota** pelo corpo (vias aéreas ou pulmão primeiro), e a fase que espera fica mais difícil. O scan virou um **pulso de 0,5 s** parado, o tiro num invasor acorda os vizinhos da mesma espécie, e os agentes nascem em encontros sorteados por sala. O menu tem **seis botões**: INICIAR, DESAFIO DO DIA (mesma disposição para todos na mesma data), PROTOCOLOS (quatro regras mais duras, +25% de pontos cada), COMO JOGAR, RECORDES (Top 10) e DIARIO (as anotações já lidas, guardadas entre sessões). Pico de memória do Release: **90,62 MB** (meta ≤ 100 MB), em [qa-memoria.md](docs/planejamento/qa-memoria.md); a regressão da branch está em [qa-regressao-final.md](docs/planejamento/qa-regressao-final.md).

## Núcleo do jogo

- Exploração de um ambiente microscópico.
- Scanner com seleção do alvo sob o cursor, dentro do alcance, e leitura em pulsos/camadas.
- Identificação única dos agentes encontrados.
- Interpretação das informações do scanner para orientar a decisão do jogador.
- Combate implementado: arma por grupo (Ruptura/Dissolução), projétil, resistência, defesa e vida.
- Pontuação (+10 por ameaça) e bônus de identificação (+15 com 9/9); Top 10 com nome em `nanobo_ranking.txt`, gravado só na Vitória.
- Progressão por três fases, com a rota escolhida depois da Fase 1; cada fase tem três salas que travam até a infecção ser contida.
- Protocolos opcionais (+25% na pontuação final por protocolo), desafio do dia com semente pela data e diário das anotações lidas (`nanobo_diario.txt`).

### Conteúdo planejado

**Fase 1 — bactérias e células saudáveis**

A primeira fase trabalha a diferenciação entre bactérias e células saudáveis, incluindo a abordagem de Gram-positivas e Gram-negativas. A informação obtida no scanner deve ter função prática na escolha da ação do jogador.

**Vias aéreas — vírus**

Três vírus começam dentro de células do paciente (ciclo lisogênico); a célula infectada rompe e libera vírus livres que infectam outras. As armas são a Neutralização (anticorpos, só no vírus livre) e o Ataque T (lise da célula infectada, com custo nos vitais). Regras em [fase2-virus.md](docs/game-design/fase2-virus.md).

**Pulmão — fungos**

Leveduras que brotam e colônias de bolor com hifas que crescem como parede e soltam esporos. As armas são a Perfuração e a Ruptura (que não age em fungo). Regras em [fase3-fungos.md](docs/game-design/fase3-fungos.md).

**Salas e rota**

Cada fase tem três salas de 640 px. Entrar numa sala com ameaça fecha as portas dela; a sala abre quando não sobra ameaça (ou só resistentes, com a Reserva esgotada). Nas salas que o Nanobô ainda não visitou, as bactérias se dividem mais devagar. Depois da Fase 1, a tela da rota escolhe a próxima fase: a que fica por último espera e piora (o lisogênico dos vírus começa 3 s mais curto, ou o pulmão ganha um esporo a mais).

## Controles atuais

| Controle | Ação |
| --- | --- |
| setas ou `WASD` | mover o Nanobô |
| cursor | mirar; dentro da fase o cursor do sistema vira a mira desenhada |
| botão esquerdo | atirar na direção do cursor |
| botão direito sobre o agente | escanear: revela a próxima camada do alvo sob o cursor |
| `1` / `2` / `3` ou roda do mouse | trocar a arma da fase (o `3` é a Reserva, só onde há bactéria) |
| `X` | defesa: 2 s de imunidade e 3 s de recarga |
| `ESC` | pausar / retomar; no briefing, pular |
| `ENTER` | confirmar o botão em foco, avançar diálogo, nova partida |
| setas no menu | andar o foco pelos seis botões (INICIAR, DESAFIO DO DIA, PROTOCOLOS, COMO JOGAR, RECORDES, DIARIO) |
| `1` a `4` no painel PROTOCOLOS | ligar e desligar cada protocolo |
| clique | qualquer botão do menu, da rota (VIAS AEREAS / PULMAO) e das telas finais |
| `F11` | tela cheia |
| `F1` | medição de fps e tempo de quadro |

> `ESPAÇO` e `J` **não são mais** ataque e scanner desde #198: o mouse controla mira, ataque e scanner, e o teclado fica com movimento, defesa, troca de arma, pausa e navegação.

> `F`, `G`, `H`, `J`, `K` e `L` são teclas de QA e existem apenas no build Debug (concluir a fase, forçar Game Over, identificar tudo, uma camada a mais em todos, criar biofilme e nuvem, encurtar o lisogênico). O Release não permite saltar estados.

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

Animação por spritesheet, música e efeitos sonoros entraram em 11/11/2026 (#30–#32), e o uso de RAM medido no Release é de 90,62 MB de pico por working set (29/11, tela de 1280×720; #115). A entrega final deve cumprir o restante. O MVP foi centrado na Fase 1 para validar o núcleo jogável; a Fase 2 mínima entrou em 04/11 para fechar o fluxo entre fases, e a completa é M5.

## Tecnologias

| Tecnologia | Uso |
| --- | --- |
| **C** | Linguagem principal |
| **Allegro 5** | Biblioteca para desenvolvimento do jogo 2D |
| **Visual Studio** | Ambiente de desenvolvimento atual |
| **Git / GitHub** | Versionamento e colaboração |

## Como compilar e executar

Pré-requisitos: **Windows** e **Visual Studio 2022** com a carga de trabalho de desenvolvimento para desktop com C++.

1. Abra `Nanobo.sln` no Visual Studio.
2. Na primeira vez, deixe o Visual Studio **restaurar os pacotes NuGet** — `Allegro 5.2.11.3` e `AllegroDeps 1.16.0`, listados em `packages.config`. Se o build reclamar de `packages\Allegro*.targets` ausente, restaure os pacotes; não edite o projeto para contornar.
3. Escolha a configuração **Debug | x64** e compile com `Ctrl+Shift+B`. As configurações Win32 são legadas. O projeto compila em **C11** (`/std:c11`) com nível de aviso 4: código novo precisa compilar nos dois.
4. Execute a partir da **raiz do repositório** (a pasta onde está `Nanobo.sln`): o jogo carrega os recursos por caminho relativo, como `assets/sprites/nanobo_spritesheet.png`.

O executável fica em `x64\Debug\Nanobo.exe`, ou `x64\Release\Nanobo.exe` quando a configuração é Release.

## Estrutura do projeto

```text
Nanobo/
├── src/                    # Código-fonte
│   ├── core/               # Máquina de estados das cenas
│   ├── entities/           # Entidades do jogo
│   ├── gameplay/           # Regras (gameplay.c), Top 10 (ranking.c), salas (dungeon.c) e diário (diary.c)
│   ├── render/             # Desenho do mundo (world.c) e efeitos de impacto (feel.c)
│   ├── scenes/             # Enum das cenas
│   └── ui/                 # Kit de interface, HUD e telas (ui_kit.c, hud.c, screens.c)
│
├── assets/                 # Recursos utilizados pelo jogo
│   ├── sprites/
│   ├── backgrounds/
│   ├── audio/
│   │   ├── music/
│   │   └── sfx/
│   ├── fonts/
│   └── data/
│
├── docs/                   # Documentação do projeto
│   ├── game-design/
│   ├── planejamento/
│   └── arquivo/            # o que não é mais referência viva
│
├── Nanobo.sln              # Solução do Visual Studio
└── Nanobo.vcxproj          # Projeto do Visual Studio
```

> **Atenção:** entram na compilação os doze `<ClCompile>` de `Nanobo.vcxproj`: `src/main.c`, `src/core/game.c`, `src/entities/entities.c`, `src/gameplay/gameplay.c`, `src/gameplay/ranking.c`, `src/gameplay/dungeon.c`, `src/gameplay/diary.c`, `src/render/world.c`, `src/render/feel.c`, `src/ui/ui_kit.c`, `src/ui/hud.c` e `src/ui/screens.c`. O `src/scenes/scenes.h` também é compilado, porque `src/core/game.h` o inclui.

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
- [Estados do vírus da Fase 2](docs/game-design/fase2-virus.md)
- [Fungos da Fase 3](docs/game-design/fase3-fungos.md)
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
