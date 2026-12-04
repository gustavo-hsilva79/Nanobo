# Nanobô — One Sheet

> Visão rápida do Nanobô 3.0, atualizada em 02/12/2026. O GDD e a especificação do 3.0 são as fontes para regras detalhadas.

## High Concept

Jogo educacional 2D desenvolvido em C com Allegro 5. O jogador controla o Nanobô, um nanorrobô médico que explora o corpo de pacientes, investiga agentes infecciosos com um scanner e escolhe ferramentas de tratamento. Cada decisão tem consequências para os invasores, o Nanobô e os sinais vitais do paciente.

## Mantra

**Explorar → Escanear → Identificar → Decidir → Agir → Consequência**

## Objetivo educacional

Ensinar conteúdos de Ciências e Biologia por meio das decisões do gameplay. O jogador precisa interpretar características biológicas, relacioná-las às ferramentas disponíveis e observar as consequências de suas escolhas. O jogo não se limita a apresentar nomes ou cobrar respostas em um quiz separado.

## Diretrizes centrais da experiência

- **Aprendizagem pela ação:** o conteúdo biológico participa das mecânicas e dos desafios.
- **Escolhas com consequências:** acertos, erros, resistência e dano influenciam a partida.
- **Leitura antes da ação:** o scanner apresenta informações; não escolhe a ferramenta pelo jogador.
- **Coerência entre tema e mecânica:** salas, inimigos, chefes, itens e recursos visuais representam os conteúdos de cada caso.

> Estas diretrizes sintetizam o GDD; não substituem uma lista formal de pilares aprovada separadamente.

## Público-alvo

O conteúdo é relacionado a temas de Ciências e Biologia do Ensino Médio. A faixa etária específica e a definição formal do público-alvo ainda dependem de confirmação da dupla.

## Estrutura da experiência

Uma partida corresponde a um caso completo, do início ao fim. O jogador escolhe um paciente, percorre os órgãos e salas daquele caso, enfrenta desafios e chefes e tenta concluir o tratamento com boa pontuação. Não há save de partida; o progresso de desbloqueio dos casos é persistido.

| Caso | Paciente e conteúdo | Estrutura |
|---|---|---|
| **1 — Léo** | Léo, 16 anos; infecção bacteriana e desafios posteriores envolvendo vírus e fungos | Sangue, coração, vias aéreas, pulmão e intestino; o jogador escolhe a rota entre vias aéreas e pulmão |
| **2 — Malária** | Paciente de 15 anos; *Plasmodium vivax* | Dungeon ligada ao fígado e ao sangue |
| **3 — Chagas** | Paciente de 17 anos; doença de Chagas | Dungeon ligada ao sangue e ao músculo cardíaco |
| **4 — Tuberculose** | Paciente de 18 anos; tuberculose | Caso final, desbloqueado após vencer os três primeiros |

Os casos 1, 2 e 3 ficam disponíveis desde o início. O caso 4 é desbloqueado depois que os outros três forem vencidos ao menos uma vez.

## Núcleo de gameplay

- **Exploração:** cada órgão é organizado como uma dungeon de salas conectadas, com caminhos, portas, itens e desafios.
- **Scanner:** leitura instantânea em duas camadas, que revela forma e características do agente. A identificação é registrada no Fichário.
- **Decisão e combate:** o jogador escolhe entre armas e ferramentas específicas de cada órgão; a escolha correta depende da informação biológica.
- **Salas e puzzles:** salas de combate podem travar as portas até a ameaça ser contida; cada órgão apresenta um puzzle e um item próprio.
- **Chefes:** sete chefes possuem fases e ataques sinalizados, retomando conhecimentos e ferramentas apresentados no órgão.
- **Consequências:** erros podem causar dano, resistência ou perda de pontos; os vitais do paciente também influenciam a conclusão.

O Nanobô é o único defensor. O scanner informa, mas não recomenda automaticamente a ferramenta.

## Pontuação e progressão

A pontuação combina pontos por ameaça neutralizada, bônus de vitais, bônus de sala, bônus de chefe e combo de decisões corretas (até ×4). Cada órgão recebe uma nota de S a C. Ao zerar a integridade ou os vitais, o jogo oferece o **tente novamente**, sem limite: ele recomeça o órgão atual com os pontos e os vitais do início dele. Os vitais têm piso de 60 entre órgãos.

Cada caso possui seu próprio Top 10. O progresso de desbloqueio, as opções e o conteúdo descoberto no Fichário são persistidos em arquivos locais.

## Interface e recursos

- Menu com seleção de casos, Fichário, Como Jogar, Recordes, Opções e Sair.
- HUD com integridade, vitais, pontuação, tempo, ferramentas, combo e minimapa.
- Pausa com mapa ampliado e acesso a opções de navegação.
- Conversas entre o Nanobô e a médica por rádio, além de fichas e anotações biológicas no Fichário.
- Música e efeitos sonoros próprios para os casos e eventos.
- Controles por teclado e mouse: teclado para movimentação e ações; mouse para mirar, atacar e escanear.

## Estado do projeto

A versão 1.0.0 (Nanobô 3.0) foi entregue em 04/12/2026, com o instalador na release `v1.0.0` do GitHub. A regressão do 3.0 percorreu os quatro casos até a Vitória sem falha bloqueadora (`docs/planejamento/qa-regressao-final.md`). O instalador foi conferido nesta máquina contra o guia da disciplina. Por decisão da dupla em 04/12, não houve teste em outro PC nem com pessoa externa.

## Equipe

- Gustavo Herick Silva
- Eric Brito Sampaio de Melo

## Documentos de referência

- [GDD](game-design/gdd.md)
- [Escopo](game-design/escopo.md)
- [Decisões de Game Design](game-design/decisoes.md)
- [Especificação do Nanobô 3.0](superpowers/specs/2026-11-29-nanobo3-design.md)
- [README e estado do build](../README.md)
