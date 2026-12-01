# Nanobô — Decisões técnicas

**Registro consolidado em 30/11/2026.** Este documento reúne decisões técnicas já adotadas pela dupla. Não propõe uma arquitetura nova nem substitui as decisões de Game Design. Quando houver dúvida sobre uma regra ou decisão, consulte também [Decisões de Game Design](../game-design/decisoes.md), que registra o histórico e a justificativa das decisões.

## 1. Linguagem, ambiente e dependências

- A linguagem de programação do projeto é **C**.
- O ambiente de desenvolvimento adotado é **Visual Studio 2022**, com toolset **v143** nas configurações x64.
- O projeto usa **Allegro 5.2.11.3** e **AllegroDeps 1.16.0**, restaurados pelo NuGet conforme `packages.config`.
- As configurações de referência são **Debug | x64** e **Release | x64**. As configurações Win32 permanecem no arquivo do Visual Studio por compatibilidade histórica, mas não são o alvo de desenvolvimento atual.
- A compilação x64 usa o nível de avisos 4, SDLCheck, padrão C11 e opção `/utf-8`. A Release x64 também usa `/Brepro` para gerar binários reproduzíveis.

**Referências:** `Nanobo.vcxproj`, `packages.config` e [README](../../README.md).

## 2. Organização dos módulos

A organização atual separa o loop e a integração das regras de jogo, dos dados das entidades, da renderização e da interface:

| Local | Responsabilidade adotada |
|---|---|
| `src/main.c` | Inicialização e encerramento, janela e canvas, loop principal, eventos, entrada, áudio, recursos e composição da renderização. |
| `src/core/game.c` | Máquina de estados e transições entre cenas. |
| `src/entities/` | Estruturas e dados das entidades do jogo. |
| `src/gameplay/gameplay.c` | Regras e atualização do gameplay, incluindo movimento, scanner, combate e progressão. |
| `src/gameplay/ranking.c` | Leitura, validação e gravação do ranking persistente. |
| `src/render/world.c` | Desenho do mundo, mapa, agentes, projéteis, destino e mira. |
| `src/render/feel.c` | Efeitos visuais e temporais, como tremor, flash, partículas e hit-stop. |
| `src/ui/` | Componentes visuais, layout, HUD e telas. |
| `src/scenes/scenes.h` | Identificadores das cenas. |

### Decisões de arquitetura

- O desenho foi separado do loop principal nos módulos `src/render/` e `src/ui/`, para que mudanças na apresentação não exijam concentrar todo o trabalho em `main.c`.
- O ranking foi separado de `gameplay.c` em `src/gameplay/ranking.c`.
- **Não foi adotada uma estrutura central `GameState`.** A comunicação com o gameplay permanece por funções e interfaces específicas.
- **`gameplay.c` permanece como um único módulo** para as regras de gameplay. A divisão em vários módulos menores foi descartada antes da entrega por não resolver um problema concreto naquele momento.
- Não foram adotadas as pastas `app/`, `input/`, `resources/` e `persistence/` como novas camadas da arquitetura.

**Referência principal:** [Decisões de Game Design — “Resolução 1280×720 e módulos” e “Refatoração pós-entrega”](../game-design/decisoes.md).

## 3. Resolução, mundo e renderização

- A resolução lógica do canvas é **1280×720**.
- A área visível do mundo permanece em **640×320 unidades do mundo**. Mapa e sprites do mundo são desenhados em escala **2×**, por meio de `WORLD_SCALE`.
- O mundo tem **1920×512 unidades** e a câmera percorre esse espaço. A resolução maior não amplia a área de mundo visível: mostrar mais mundo foi descartado porque alteraria a dificuldade e exigiria rever os mapas.
- A interface usa coordenadas nativas do canvas **1280×720**. A fonte embutida do Allegro, de **8×8**, é desenhada em 2×.
- O canvas é ampliado para a janela **sem filtro**, preservando a aparência da pixel art. A janela pode ser reduzida proporcionalmente; o tamanho mínimo de referência continua em **640×360**.
- O canvas usa `ALLEGRO_NO_PRESERVE_TEXTURE`: como o conteúdo é redesenhado integralmente a cada quadro, a cópia de segurança da textura mantida pelo Direct3D foi considerada desnecessária e removida para reduzir o consumo de memória.

**Referência principal:** [Decisões de Game Design](../game-design/decisoes.md), seção “Resolução 1280×720 e módulos”; [QA de memória](qa-memoria.md).

## 4. Desempenho e memória

- O limite de memória da disciplina é avaliado pelo **pico de Working Set do build Release | x64**, com teto de **100 MB**. A memória privada é registrada como diagnóstico, mas não é a métrica usada nesse critério.
- A medição é feita com amostragem durante carga, menu e execução do jogo; resultados precisam ser associados ao build e ao roteiro usados.
- Em 27/11/2026, a medição registrada para a versão com canvas 1280×720 e `ALLEGRO_NO_PRESERVE_TEXTURE` foi de **89,95 MB de pico de Working Set**. Em uma medição posterior da mesma rodada de contenção, o pico registrado foi **90,07 MB**.
- O atalho **F1** mostra FPS e tempo de quadro em todos os builds. A inspeção interna dos agentes permanece restrita ao Debug.
- O loop limita o catch-up a **quatro atualizações por desenho**. Otimizações adicionais só devem ser feitas quando uma medição apontar custo relevante; não se otimiza por suposição.

**Referência:** [QA de memória](qa-memoria.md) e [Decisões de Game Design](../game-design/decisoes.md), seção “Resolução 1280×720 e módulos”.

## 5. Verificação de alterações estruturais

Para a refatoração pós-entrega, a dupla definiu que cada extração deve ser isolada em um commit `refactor(escopo): ...` e preservar o comportamento existente.

O gate definido para essa etapa é:

- build Debug e Release sem avisos;
- harness de regras com resultado **85/85**;
- comparação das **sete capturas de cena** previstas.

Esse gate foi definido especificamente para a refatoração pós-entrega; não deve ser interpretado como evidência de que qualquer alteração futura já passou por esses testes.

**Referência:** [Decisões de Game Design](../game-design/decisoes.md), seção “Refatoração pós-entrega”.

## 6. Como manter este registro

- Registrar somente decisões aprovadas pela dupla e que afetem implementação, arquitetura, manutenção, integração ou verificação.
- Incluir a justificativa quando ela explicar uma escolha técnica importante.
- Manter recomendações não adotadas e assuntos ainda sem decisão fora da lista de decisões vigentes.
- Quando uma decisão mudar, atualizar este documento e os documentos diretamente afetados, sem apagar o histórico necessário para entender a mudança.

Este arquivo é um resumo técnico de referência. Para o histórico completo, as exceções e as pendências, consulte os documentos citados em cada seção.
