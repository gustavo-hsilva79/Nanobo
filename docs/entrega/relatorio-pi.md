# Nanobô — Relatório do Projeto Integrador

**Grupo:** Nanobô

**Integrantes:**

- Gustavo Herick Silva
- Eric Brito Sampaio de Melo

**Repositório (público):** <https://github.com/gustavo-hsilva79/Nanobo>

**Versão entregue:** 1.0.0, instalador `Nanobo-1.0.0.msi`, também anexado à [release v1.0.0](https://github.com/gustavo-hsilva79/Nanobo/releases/tag/v1.0.0).

## 1. Descrição do jogo

Nanobô é um jogo educacional 2D feito em C com a biblioteca Allegro 5. O jogador controla o Nanobô, um nanorrobô médico menor que uma célula. A equipe do hospital o envia ao corpo de pacientes com infecções.

Uma partida é um **caso**, jogado do começo ao fim. São quatro:

| Caso | Paciente | Conteúdo |
|---|---|---|
| 1 — Léo | Léo Martins Ferreira, 16 anos | bactérias no sangue e no coração, vírus nas vias aéreas, fungos no pulmão e *C. difficile* no intestino |
| 2 — Malária | Ana Beatriz Souza, 15 anos, comunidade ribeirinha do Amazonas | *Plasmodium vivax* no fígado e no sangue |
| 3 — Chagas | João Pedro Almeida, 17 anos, interior do Pará | *Trypanosoma cruzi* no sangue e no músculo do coração |
| 4 — Tuberculose | Gabriel Rocha, 18 anos, São Paulo | bacilo de Koch, inclusive multirresistente; abre depois dos outros três |

Cada órgão é uma dungeon de salas. As salas de combate fecham as portas até a infecção ser contida. Cada órgão tem um puzzle (antibiograma, células escondidas, ciclo sincronizado, coloração de Ziehl-Neelsen…), um item próprio e um chefe que retoma o que o jogador aprendeu ali.

O ciclo central é **explorar → escanear → identificar → decidir → agir → ver a consequência**. O scanner mostra a forma e a estrutura do agente, mas nunca diz qual arma usar. Cada arma age numa estrutura do invasor, e a escolha certa depende dessa leitura. A arma errada não funciona e trava o disparo. Um tiro numa célula do paciente custa sinais vitais.

Requisitos da disciplina atendidos no build entregue:

- menu inicial e Game Over;
- vários casos e órgãos;
- teclado e mouse;
- animação por spritesheet;
- música e efeitos sonoros;
- Top 10 persistente por caso;
- até 100 MB de RAM (pico medido de 81 MB no Release);
- instalador para Windows.

## 2. Como jogar

### Instalação

1. Execute o `Nanobo-1.0.0.msi`. A instalação é por usuário e não pede administrador.
2. Abra o jogo pelo atalho "Nanobô" da Área de Trabalho ou do menu Iniciar.
3. Para remover, use *Configurações → Aplicativos → Nanobô*.

### Objetivo

Escolha um paciente em **JOGAR** e trate a infecção de cada órgão:

- conter as salas de combate;
- resolver o puzzle;
- vencer o chefe.

Você perde se a **integridade** do Nanobô (barra de cima) ou os **vitais** do paciente (barra de baixo) chegarem a zero. Nesse caso, o jogo oferece **TENTE NOVAMENTE?**, que recomeça o órgão atual.

### Controles

| Controle | Ação |
|---|---|
| `WASD` ou setas | mover o Nanobô |
| mouse | mirar |
| botão esquerdo | atirar |
| botão direito sobre um agente | escanear: cada clique revela uma camada (forma; depois grupo, estrutura e espécie) |
| `1`, `2`, `3` e `4` | escolher a arma ou o item do órgão |
| `Tab` | roda de armas, que mostra como cada arma age |
| `X` | defesa (2 s de imunidade) |
| `F` / `Q` | usar / trocar o item selecionado |
| `I` | inventário |
| `E` | interagir de perto (estação de coloração, pedestal, exames) |
| `ESC` | pausa, com mapa do órgão, "Como jogar" e Fichário |
| `F11` | tela cheia |

### Dicas

- **Leia antes de atirar.** A forma (coco ou bacilo) não define o grupo; a coloração de Gram, sim. A Ruptura age na parede grossa das Gram+; a Dissolução age na membrana externa das Gram−.
- Antibiótico não age em vírus nem em fungo: cada tipo de agente pede a sua ferramenta.
- Proteja as células do paciente: elas fogem do perigo, e acertá-las custa vitais.
- O **Fichário** guarda tudo o que o Nanobô já leu: agentes, armas e conversas.

## 3. Impacto no aprendizado e o problema proposto

### O problema

O projeto partiu de um desafio da disciplina: criar um jogo sobre um **tema de ensino médio** em que o aprendizado viesse **das mecânicas, e não de um quiz**. A ideia é que "um jogo é uma série de escolhas interessantes".

Microbiologia e imunologia costumam ser estudadas por memorização de nomes e classificações, como "Gram+ fica roxa" e "vírus não é célula". O aluno decora a regra sem entender por que ela importa.

### Como o jogo resolve

O Nanobô transforma cada conceito numa **decisão com consequência**:

| Conteúdo | Como aparece no jogo |
|---|---|
| Procarionte × eucarionte | O scanner mostra o DNA solto no nucleoide da bactéria e o núcleo da célula do paciente e do fungo. Atirar na célula do paciente custa vitais. |
| Morfologia e coloração de Gram | A 1ª camada do scanner dá só a forma; a 2ª dá a coloração e a estrutura. Os órgãos misturam formas e grupos, então quem escolhe a arma pela forma erra. |
| O antibiótico age numa estrutura | A Ruptura (inspirada na penicilina) age na parede de peptidoglicano; a Dissolução (inspirada na polimixina) age na membrana externa. A arma errada não funciona e trava o disparo por 2 s. |
| Vírus é acelular | O antibiótico atravessa o vírus sem efeito. A Neutralização (anticorpos) prende o vírus livre, e o Ataque T destrói a célula infectada. |
| Fungos | A parede de quitina resiste ao antibiótico. A Perfuração (antifúngico) age no ergosterol da membrana. Leveduras brotam e bolores crescem em hifas e soltam esporos. |
| Protozoários (malária e Chagas) | O ciclo do *Plasmodium* entre fígado e sangue, o hipnozoíto dormente e a Cura radical. O teste de G6PD antes da primaquina. O ninho do *T. cruzi* no músculo do coração. |
| Resistência e uso racional | O bacilo multirresistente da tuberculose pede o Tratamento combinado depois da coloração de Ziehl-Neelsen. O plasmídeo passa a resistência entre bactérias do intestino. O antibiograma ensina a escolher o antibiótico pelo halo. |

Três escolhas de design sustentam o aprendizado:

- **O scanner informa, mas não decide.** O aluno precisa ligar a estrutura lida à ferramenta certa. Esse é o raciocínio que se quer ensinar.
- **O erro tem um porquê biológico.** Cada falha mostra a razão na tela, como "a forma não define o grupo: veja a coloração". O Fichário guarda a anotação para revisão.
- **Os chefes e puzzles retomam o conteúdo.** Para vencer, é preciso aplicar o que foi lido no órgão: corar e ler o antibiograma, esperar a diástole na valva, testar o G6PD antes da Cura radical.

A pontuação também recompensa ler antes de agir:

- combo de decisões certas;
- bônus de sala sem dano;
- selos como "tudo lido antes do tiro" e "nenhuma célula perdida".

### Limites

As armas são regras de jogo **inspiradas** em tratamentos reais, e não protocolos médicos. A fundamentação e as fontes de cada conteúdo estão em `docs/game-design/conteudo-biologico.md`, no repositório.

O impacto descrito aqui é o que o jogo foi projetado para provocar. Não houve um teste formal com alunos para medir o ganho de aprendizagem.

## 4. Imagens

O pacote traz a capa (`capa.png`) e quatro screenshots em `screenshots/`, todos em 2560×1440 (16:9): escolha do caso, leitura do scanner, roda de armas e chefe do coração. Eles aparecem nas páginas seguintes.
