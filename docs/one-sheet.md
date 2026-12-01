# Nanobô — One Sheet

> Documento de visão rápida do projeto, atualizado em 30/11/2026 para refletir o escopo vigente do Nanobô 2.0 e o estado do build. Regras detalhadas permanecem no GDD e nos documentos de Game Design.

## High Concept

Jogo educacional 2D desenvolvido em C com Allegro 5. O jogador controla o Nanobô, um nanorrobô em um ambiente microscópico inspirado no corpo humano, e precisa explorar, analisar organismos com o scanner, interpretar informações biológicas e escolher ações cujas consequências afetam o Nanobô, o paciente e a progressão.

## Mantra

**Explorar → Escanear → Identificar → Decidir → Agir → Consequência**

## Objetivo educacional

Promover a interpretação de informações biológicas por meio das mecânicas do jogo. O jogador não apenas memoriza nomes ou responde a um quiz: observa características dos organismos, relaciona essas informações às regras de tratamento e aprende também pelas consequências das próprias decisões.

## Diretrizes centrais da experiência

- **Aprendizagem pela ação:** o conteúdo biológico deve ter função nas decisões do gameplay.
- **Escolhas com consequências:** decisões corretas e incorretas afetam combate, integridade, vitais e pontuação.
- **Leitura antes da ação:** o scanner fornece pistas; não escolhe a arma pelo jogador.
- **Coerência visual e mecânica:** formas, cores, animações e efeitos ajudam a distinguir os agentes e comunicar seus comportamentos.

> Estas diretrizes sintetizam princípios documentados no GDD; não substituem uma lista formal de pilares aprovada separadamente.

## Público-alvo

O GDD relaciona o conteúdo aos temas de Ciências/Biologia do Ensino Médio. Uma faixa etária ou definição mais específica de público-alvo não está formalizada nos documentos vigentes e permanece pendente de confirmação pela dupla.

## Núcleo de gameplay

Exploração do ambiente → leitura do alvo com scanner em duas camadas → interpretação da forma e das características biológicas → escolha da arma/ação → consequência no agente, no Nanobô, nos vitais do paciente e na pontuação.

O Nanobô é o único defensor. O scanner informa características e não recomenda automaticamente a ação.

## Fases da entrega atual

| Fase | Ambiente e conteúdo | Mecânica/objetivo |
|---|---|---|
| **1 — Bactérias** | Corrente sanguínea; bactérias Gram-positivas e Gram-negativas e células saudáveis do paciente | Interpretar a coloração e a estrutura bacteriana, escolher a ação adequada, preservar as células e chegar ao destino |
| **2 — Vírus** | Vias aéreas; vírus respiratórios, células infectadas e células livres | Acompanhar os estados lisogênico/lítico, reconhecer a infecção e decidir entre neutralizar o vírus livre ou eliminar a célula infectada antes da ruptura |
| **3 — Fungos** | Pulmão; leveduras, colônias de bolor, hifas e esporos | Diferenciar fungos de bactérias, compreender parede de quitina e membrana com ergosterol e usar a ação antifúngica adequada |

As três fases estão presentes no build atual. A Fase 1 foi o núcleo inicial do MVP; as Fases 2 e 3 foram incorporadas posteriormente à entrega.

## Scanner

- Seleciona um alvo válido dentro do alcance.
- Opera em duas camadas: a primeira apresenta a forma do agente; a segunda revela coloração, estrutura ou outras características pertinentes à espécie.
- Mantém a identificação única para não contabilizar o mesmo agente repetidamente.
- Oferece informação para a decisão do jogador, sem indicar automaticamente qual arma usar.

## Funcionalidades do build atual

- Menu, fluxo de partida, Resultados, Vitória e Game Over.
- Três fases jogáveis e progressão entre elas, preservando a pontuação.
- Combate, defesa, scanner, identificação, integridade do Nanobô e vitais do paciente.
- Pontuação e ranking persistente Top 10.
- Música e efeitos sonoros.
- Sprites e animações.
- Build Release x64 e distribuição para Windows.
- Pico de Working Set registrado abaixo do limite de 100 MB no QA de regressão de 28/11/2026 (90,01 MB).

## Narrativa e itens ainda não concluídos

A direção narrativa vigente apresenta o paciente Léo e organiza a progressão em três etapas: infecção bacteriana, vírus respiratório e fungos oportunistas quando a defesa está enfraquecida. No build atual há abertura narrativa, interlúdios e telas de resultado/vitória/derrota; o Diário do Nanobô com Anotações paginadas é uma evolução planejada, ainda pendente de implementação e aprovação dos novos textos.

O público-alvo em faixa etária específica também permanece pendente de definição. Não se apresentam essas pendências como funcionalidades concluídas.

## Equipe

- Gustavo Herick Silva
- Eric Brito Sampaio de Melo

## Documentos de referência

- [GDD](game-design/gdd.md)
- [Escopo](game-design/escopo.md)
- [Decisões de Game Design](game-design/decisoes.md)
- [Fase 2 — vírus](game-design/fase2-virus.md)
- [Fase 3 — fungos](game-design/fase3-fungos.md)
- [README e estado do build](../README.md)
