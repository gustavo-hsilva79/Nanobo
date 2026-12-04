# Nanobô — Escopo

> **Nanobô 3.0 (30/11/2026) — escopo vigente.** A entrega final é um jogo de **quatro casos**, cada um jogado do começo ao fim:
> - caso 1, Léo: quatro órgãos (sangue → coração, vias aéreas, pulmão e intestino);
> - caso 2, malária: uma dungeon;
> - caso 3, Chagas: uma dungeon;
> - caso 4, tuberculose: uma dungeon, o caso final, liberado depois de vencer os três primeiros.
>
> Cada órgão é uma dungeon de salas de texto de 40×20 tiles, com puzzle, item do órgão e chefe. Entram narrativa por conversas e fichário, Top 10 por caso, tente novamente, nota S/A/B/C, opções persistentes, build Release e instalador. O desenho completo está em [`2026-11-29-nanobo3-design.md`](../superpowers/specs/2026-11-29-nanobo3-design.md) e a visão resumida no [`gdd.md`](gdd.md) (§"Nanobô 3.0").
>
> O bloco abaixo é o escopo do **Nanobô 2.0** e continua valendo só onde não conflitar com o 3.0.

## Nanobô 3.0 — o que entra

- **Quatro casos**, com progresso em `nanobo_progresso.txt`; o caso 4 abre após os três primeiros.
- **Dungeons por órgão**: 5 salas + chefe no Léo, 6 + chefe nos casos 2–4, com desvio opcional.
- **Salas que travam** até a ameaça ser contida; puzzle por órgão; portas, válvulas e correntes.
- **Item do órgão** no pedestal, ferramentas infinitas e a tabela arma × espécie.
- **Chefes** próprios por órgão, com fases e regras que reutilizam o que o órgão ensinou.
- **Arcade**: tente novamente sem limite (desde 03/12; recomeça o órgão com os pontos e os vitais do início dele), pontuação com combo, bônus de sala e de chefe, nota do órgão.
- **Top 10 por caso**, Fichário (`nanobo_diario.txt` v2) e opções (`nanobo_opcoes.txt`).
- **Fonte de bitmap própria**, arte dos quatro casos e trilhas por caso.

Ficam **fora** do 3.0, como não objetivos da spec: save de partida, geração procedural de mapas, árvore de upgrades, mundo aberto, multiplayer e quiz. O Desafio do Dia, os Protocolos opcionais e o pulso de leitura do scanner saíram.

## Objetivo do escopo

Construir um jogo educacional 2D em C com Allegro 5 no qual o conteúdo biológico influencia decisões do jogador durante o gameplay.

## MVP

O MVP deve entregar uma partida completa e jogável centrada em **uma fase**, contendo o núcleo de:

- exploração;
- scanner;
- interpretação e identificação;
- combate e defesa;
- vida e dano;
- pontuação e consequências;
- condições de vitória e derrota.

> **Estado em 05/11/2026:** exploração, scanner, identificação, combate, defesa, vida, célula própria, pontuação, conclusão da fase e o fluxo de telas (Resultados → Vitória → reinício) estão em `master` desde 04/11; o MVP está fechado. A Fase 2 mínima entrou no mesmo build para fechar o fluxo entre fases.

A Fase 1 do MVP trabalha bactérias e células saudáveis, incluindo a diferenciação entre bactérias Gram-positivas e Gram-negativas.

## Entrega final

A entrega final deve expandir o jogo para **mais de uma fase** e incluir os requisitos técnicos e de apresentação previstos no planejamento.

A Fase 2 mínima (vírus) entrou no build em 04/11; a fase completa, com ciclos lítico/lisogênico e multiplicação limitada, é M5.

## Pós-MVP

A Fase 2 completa é tratada como objetivo pós-MVP e integra a entrega final. Uma terceira fase somente deve ser considerada caso exista tempo e estabilidade suficientes.

## Requisitos técnicos e de produto

- Menu inicial.
- Game Over.
- Múltiplas fases: Fase 1 e Fase 2 mínima no MVP; a completa é M5.
- Entrada por teclado e mouse.
- Spritesheet e animação.
- Música e efeitos sonoros.
- Hi-score persistente.
- Máximo de 100 MB de RAM.
- Instalador para Windows.

## Priorização

Quando houver pressão de prazo, preservar primeiro as mecânicas essenciais para aprendizagem e funcionamento do jogo: exploração, scanner, identificação/decisão, combate, vida, vitória/derrota e estabilidade.

Polimento visual, música, hi-score e conteúdo adicional entram depois da estabilidade do núcleo, respeitando os marcos de entrega.

## Fora do escopo por enquanto

Novos sistemas ou features que não contribuam diretamente para aprendizagem, gameplay principal ou requisitos da disciplina devem ser adiados até que o núcleo esteja estável.

## Controle de escopo

Antes de adicionar uma nova feature, verificar:

1. ela é necessária para o objetivo do jogo?
2. ela contribui diretamente para a aprendizagem?
3. ela atende a um requisito da disciplina?
4. qual é o impacto no cronograma, nas Issues e nos milestones?

Se a resposta for negativa para os três primeiros pontos, a feature deve permanecer fora do escopo atual.
