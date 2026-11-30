# Catálogo de recursos do Nanobô

Inventário dos recursos necessários à execução atual, para orientar o carregador central da #54. Os recursos já presentes estão listados abaixo; pastas vazias e recursos ainda não escolhidos permanecem indicados como pendências.

## Recursos presentes e usados

| Recurso | Uso atual | Local |
|---|---|---|
| Sprite do Nanobô (48×48, 4 direções × 8 quadros) | Personagem do jogador | `assets/sprites/nanobo_spritesheet.png` (384×192, 4 linhas × 8 quadros de 48×48, #240), o bitmap que `load_resources()` abre e `draw_game()` recorta; `nanobo.png` fica como histórico |
| Coco neutro, 2 variantes (32×32) | Bactéria de forma coco, Gram+ ou Gram−; o Gram vem do tingimento depois da 2ª camada | `assets/sprites/coco_a.png` (cacho) e `coco_b.png` (cadeia) (15/11, #241) |
| Bacilo neutro, 2 variantes (32×32) | Bactéria de forma bacilo, Gram+ ou Gram− | `assets/sprites/bacilo_a.png` (bastão com flagelo) e `bacilo_b.png` (par de bastões) (15/11, #241) |
| Silhueta (32×32) | Bactéria sem leitura: disco de holograma com "?" | `assets/sprites/silhueta.png` (15/11, #241) |
| Célula do paciente, 2 variantes (64×64) | Agente `SPECIES_CELL` | `assets/sprites/celula_paciente_a.png` e `celula_paciente_b.png` (15/11, #241) |
| Toxina (8×8) | Projétil do coco | `assets/sprites/toxina.png` (15/11, #241) |
| Levedura A (40×40) | Agente `SPECIES_YEAST` de variante 0 depois da 1ª leitura: célula oval creme e âmbar com a cápsula translúcida (*Cryptococcus*); antes da leitura, a silhueta | `assets/sprites/levedura_a.png` (25/11, Fase 3) |
| Levedura B (40×40) | Agente `SPECIES_YEAST` de variante 1: a mesma célula com um broto em cima à direita | `assets/sprites/levedura_b.png` (25/11, Fase 3) |
| Base do bolor (48×48) | Agente `SPECIES_MOLD` depois da 1ª leitura: tapete de micélio verde-acinzentado com três cabeças de conídios e filamentos em volta (*Aspergillus*) | `assets/sprites/bolor.png` (25/11, Fase 3) |
| Segmento de hifa (16×16) | Cada segmento da hifa do bolor, centrado em `hypha_segment()` e girado na direção dela: septo escuro na base (esquerda) e cantos afinados na ponta; espelhado na vertical quando a hifa aponta para a esquerda, para o brilho ficar em cima | `assets/sprites/hifa.png` (25/11, Fase 3) |
| Esporo (8×8) | Conídio áspero do bolor: o esporo em voo (`SHOT_SPORE`) e o pousado (`SPECIES_SPORE`, depois da 1ª leitura) | `assets/sprites/esporo.png` (25/11, Fase 3) |
| Ícone da Perfuração (16×16) | Ferramenta ativa no HUD da Fase 3: o anel do antifúngico atravessado na membrana, no traço branco dos outros ícones | `assets/sprites/icone_perfuracao.png` (25/11, Fase 3) |
| Tiros das ferramentas (24×72) | Uma linha por ferramenta, na ordem do `Laser` (Ruptura: cunha; Dissolução: gota; Reserva: losango; Neutralização: anticorpo em Y; Lise: anel com espículas; Perfuração: anel liso, de lado e de frente) × 2 quadros de 12×12; o desenho aponta para a direita e o jogo gira o tiro na direção do voo | `assets/sprites/tiros.png` (15/11, #242; 6ª linha em 25/11, Fase 3) |
| Impactos (96×72) | Três linhas (dose certa: anel claro com faíscas; sem efeito: anel cinza que se parte; eliminado: clarão e anel dourado com fragmentos) × 4 quadros de 24×24, em 0,24 s | `assets/sprites/impactos.png` (15/11, #242) |
| Ícones da Reserva, da Neutralização e da Lise (16×16) | Ferramenta ativa no HUD, no traço branco dos ícones da Ruptura e da Dissolução | `assets/sprites/icone_reserva.png`, `icone_neutralizacao.png` e `icone_lise.png` (15/11, #242) |
| Ícone de coração (16×16) | HUD de vida (no disco, sem carga desde o redesenho de 26-27/11: o HUD usa `coracao_pulso.png`) | `assets/sprites/icone_coracao.png`; idem |
| Paredes e portas das salas (D8b) | Ladrilho de 32×32 por órgão (vaso, cartilagem do brônquio, septo alveolar com capilar), repetido em paredes e pilares; `porta.png` 32×64 com dois quadros de 32×32 (0 fechada, membrana; 1 aberta, só o contorno a 35 % de opacidade), repetidos na altura da porta | `assets/sprites/parede_fase1.png`, `parede_fase2.png`, `parede_fase3.png` e `porta.png` (28/11, gerados por `../Nanobo-testes/gerar_paredes.lua`) |
| Corpo do Léo (160×320, D8c) | Silhueta de frente na prancha de anatomia do hospital (azul-claro, contorno INK, luz no alto à esquerda, pontilhado), com os órgãos das três fases: vasos e coração (sangue), traqueia e brônquios (vias aéreas) e os dois pulmões. A cena ROTA desenha em escala 2 e põe por cima os marcadores dos órgãos (`ROUTE_MARK_*` em `src/ui/layout.h`, nos pontos do cabeçalho do script) | `assets/sprites/corpo.png` (28/11, gerado por `../Nanobo-testes/gerar_corpo.lua`; carga) |
| Ícone de scanner (16×16) | Ficha do scanner (sai da ficha no redesenho #245; passa para a página do scanner no "como jogar") | `assets/sprites/icone_scanner.png`; idem |
| Ícone da arma Ruptura (16×16) | Indicador da arma na HUD: parede de tijolos, cor neutra e forma própria (04/11) | `assets/sprites/icone_ruptura.png` |
| Ícone da arma Dissolução (16×16) | Indicador da arma na HUD: anéis concêntricos, cor neutra e forma própria (04/11) | `assets/sprites/icone_dissolucao.png` |
| Vírus, 2 variantes (16×16) | Agente `SPECIES_VIRUS`, o vírus dentro da célula infectada e o vírus da rajada: capsídeo laranja com espículas | `assets/sprites/virus_a.png` (icosaédrico) e `virus_b.png` (redondo) (15/11, #241) |
| Ícone de defesa (16×16) | HUD, barra de integridade (no disco, sem carga desde o redesenho de 26-27/11, que usa `icone_nanobo.png`) | `assets/sprites/icone_defesa.png`; idem |
| Fonte de bitmap do Nanobô (640×27, 191 glifos, 30/11) | Todo o texto da interface: HUD, scanner, menu, pausa, diálogos e telas de fim; glifos de 32 a 126 e de 160 a 255, 12 linhas de altura, largura proporcional, tinta branca sobre fundo transparente e grade magenta (formato de `al_grab_font_from_bitmap`), desenhada em 2× | `assets/fonts/nanobo_fonte.png`, gerada por `../Nanobo-testes/gerar_fonte.py` (Python, sem `.aseprite`); carregada em `load_resources()` |
| Fonte embutida do Allegro | Só a leitura do F1 e o bitmap do título `NANOBÔ` | `al_create_builtin_font()` em `src/main.c` (`debug_font`) |
| Mapa do mundo da Fase 1 (1920×512) | Fundo do mundo, desenhado atrás de destino, agentes e Nanobô | `assets/backgrounds/mapa_fase1.png`; idem |
| Mapa do mundo da Fase 2 (1920×512) | Fundo da Fase 2: interior do brônquio | `assets/backgrounds/mapa_fase2.png`; idem (14/11, #89) |
| Mapa do mundo da Fase 3 (1920×512) | Fundo da Fase 3: alvéolos do pulmão (sacos em concha separados por septos rosa-claros, cada um com um capilar vermelho-escuro) e o bronquíolo terminal aberto no destino, com a arteríola ao lado; cada ponto de nascimento cai no meio de um alvéolo. Desenhado com `MAP_TINT`, como a Fase 1 | `assets/backgrounds/mapa_fase3.png` e `mapa_fase3.aseprite` (camadas `fundo`, `septos`, `capilares`, `pneumocitos`, `vasos`, `particulas`, `marcos`), gerados por `../Nanobo-testes/gerar_mapa_fase3.lua` (25/11, #233) |

`load_resources()` abre trinta e um bitmaps (os seis dos fungos e da Perfuração entraram em 25/11 e os seis pequenos da arte nova da interface — `icone_nanobo`, `coracao_pulso`, `barra_bateria`, `barra_ecg`, `segmento` e `mira` — em 28/11); os seis fundos de tela de 640×360 (`fundo_menu`, `hemacias_deriva`, `fundo_como_jogar` e as três telas do hospital) não entram na carga: a carga só confere que existem, e `sync_screen_backgrounds()` abre o conjunto da cena atual e libera o anterior, como o mapa da fase (medido em 28/11: carregados todos de uma vez, o pico foi 102,39 MB), mais o mapa da fase atual por `load_phase_map()`, a fonte e, quando o áudio está instalado, os seis efeitos de `assets/audio/sfx/*.wav` e a música `assets/audio/music/fundo.wav`. `free_resources()` libera os bitmaps na ordem inversa, depois os seis efeitos e a música — os samples saem antes de `al_uninstall_audio()` — e por fim a fonte. O título do menu (`NANOBÔ`) é um bitmap montado em tempo de carregamento a partir da fonte (`make_text_bitmap`), também liberado ali. Desde 15/11 (#242), o projétil vem da folha `tiros.png`: cor neutra, e cada ferramenta se distingue pela **forma**, que mostra o mecanismo. Os tiros e os ícones são gerados por `../Nanobo-testes/gerar_tiros_icones.lua` (Aseprite), e os fungos da Fase 3 por `../Nanobo-testes/gerar_fungos.lua` (Aseprite, no padrão do `gerar_agentes.lua`). O mapa da Fase 3 vem de `../Nanobo-testes/gerar_mapa_fase3.lua` (Aseprite, no padrão do `gerar_mapa_fase2.lua`); como os outros mapas, só fica carregado na fase dele, e a carga só confere que o arquivo existe. Os ícones `icone_laser_roxo.png` e `icone_laser_vermelho.png` saíram do `load_resources()` e continuam no disco como histórico.

**Agentes finais (15/11, #241):**
- os sprites da tabela acima são gerados por `../Nanobo-testes/gerar_agentes.lua` (Aseprite), no estilo da amostra aprovada (#225): contorno escuro de 1 px, luz no alto à esquerda, especular e luz de retorno;
- já nascem no tamanho da escala biológica, então o jogo não estica nenhum, e as bactérias já vêm em cinza neutro, sem a cópia cinza feita na carga (`make_grey_copy` saiu);
- os sprites antigos (`bacteria_gram_*`, `celula_propria*`, `virus_fase2*`) ficam no disco como histórico, fora do `load_resources()`.

## Arte final criada

Os oito sprites de agente (as quatro espécies, cada uma com as variantes A e B), o coração, os quatro ícones de interface e o mapa do mundo são carregados pelo jogo. O bitmap do jogador é `assets/sprites/nanobo_spritesheet.png` (384×192, quatro direções × 8 quadros de 48 px, #240), desenhado por região; `nanobo.png` fica como histórico. A arte antiga de fundo (`fundo_microscopico.png`) ficou como referência. Os recursos anteriores a 04/11 têm a fonte `.aseprite` editável ao lado do `.png`; os três novos (ícones neutros e vírus) foram gerados por script e ainda não têm `.aseprite` (pendência de arte). O `.png` é o arquivo que o jogo carrega.

Todos os sprites usam a mesma paleta, o mesmo tamanho de pixel e a mesma direção de luz (cima-esquerda), para manter a coesão visual.

### Agentes da Fase 1 — 32×32, PNG com transparência (histórico até 14/11)

> Fora do jogo desde 15/11 (#241): os agentes finais estão na tabela do início.

| Arquivo | Agente | Cor | Forma | Pista visual do envelope |
|---|---|---|---|---|
| `assets/sprites/bacteria_gram_positiva.png` | Bactéria Gram-positiva | roxo | cacho de cocos esféricos | parede espessa e clara (2 px), sem membrana externa |
| `assets/sprites/bacteria_gram_negativa.png` | Bactéria Gram-negativa | vermelho | bacilo (bastonete) | membrana externa fina, separada do corpo |
| `assets/sprites/celula_propria.png` | Célula saudável própria | verde | célula maior e arredondada | núcleo delimitado com nucléolo e mitocôndrias |
| `assets/sprites/bacteria_gram_positiva_b.png` | Bactéria Gram-positiva, variante B | roxo | cadeia de cocos (estreptococo) | mesma paleta e contorno da variante A |
| `assets/sprites/bacteria_gram_negativa_b.png` | Bactéria Gram-negativa, variante B | vermelho | dois bastonetes curtos (diplobacilo) | mesma paleta e contorno da variante A |
| `assets/sprites/celula_propria_b.png` | Célula saudável própria, variante B | verde | célula redonda | núcleo em cima à direita e organela embaixo à esquerda |
| `assets/sprites/virus_fase2_b.png` | Vírus da Fase 2, variante B | laranja | capsídeo com seis espículas terminadas em botão | mesma paleta da variante A |

Cada espécie tem **duas variantes** desde 12/11/2026 (#211, `SPRITE_VARIANTS`): o agente sorteia a sua no nascimento (`reset_agent`), o número é o mesmo em todo grupo (senão a variante vira pista), o tamanho é 32×32 e a hitbox continua `AGENT_RADIUS`. A variante da bactéria só aparece **depois** da camada 1 — antes dela todas são o mesmo disco cinza. O vírus aparece com a variante desde o início, porque o estado dele é lido no mundo (#84).

As cores da **coloração** são **roxo para Gram+** e **vermelho para Gram−**; a célula própria é verde. Desde 03/11 (noite) o HUD **não** usa roxo/vermelho para a arma: as armas Ruptura e Dissolução têm cor neutra, e ícone e projétil se distinguem pela forma. O coração continua carmim. Desde 04/11 os ícones neutros (parede/anéis) são os que o HUD desenha.

A forma e o tamanho também separam os agentes: as bactérias são pequenas e simples (sem organelas), enquanto a célula própria é maior e tem núcleo delimitado — a diferença procarioto/eucarioto.

### Nanobô animado — spritesheet

| Arquivo | Conteúdo |
|---|---|
| `assets/sprites/nanobo_spritesheet.png` | Folha de **384×192** (15/11, #240): 4 linhas (costas, frente, esquerda, direita) × 8 quadros de 48×48. Os quadros 1 a 4 são o parado: o corpo sobe e desce 1 px e o anel magnético pulsa. Os quadros 5 a 8 são o andar: o anel brilha mais, as faíscas ficam para trás e, de lado, o corpo inclina 1 px para a frente |
| `assets/sprites/nanobo_spritesheet.aseprite` | Fonte da folha, gerada por `../Nanobo-testes/gerar_spritesheet_48.lua` (Aseprite) a partir da amostra aprovada (#225). A direita é o espelho da esquerda; a folha antiga de 32 px (`gerar_spritesheet.py`) fica no histórico do git |

| Etiqueta | Quadros | Duração | Movimento |
|---|---|---|---|
| `idle` | 1–4 | 220 ms cada | flutuação suave, pluma curta |
| `andar` | 5–8 | 110 ms cada | oscilação rápida, pluma longa e clara |

Cada quadro é um recorte de 32×32 na tira, na ordem dos quadros. Em Allegro, o recorte sai de `al_create_sub_bitmap(tira, quadro * 32, 0, 32, 32)`.

### Mapa da Fase 1

| Arquivo | Conteúdo |
|---|---|
| `assets/backgrounds/mapa_fase1.png` | Mapa do mundo inteiro, **1920×512** (60×16 tiles de 32 px), opaco |
| `assets/backgrounds/mapa_fase1.aseprite` | Fonte editável, cinco camadas: `fundo`, `tecido`, `corredores`, `bordas`, `marcos` |

O mapa cobre exatamente `WORLD_W`×`WORLD_H` e desenha a estrutura que o gameplay já usa, sem tocar nas regras: dois corredores horizontais de largura variável, a veia central, o atalho da esquerda, a clareira de nascimento em `(960, 256)` com a doca tracejada e o poro do destino em `(1856, 448)`, com a única luz quente do cenário. O tecido é **decoração**: não existe colisão, o Nanobô anda por cima de tudo.

| Arquivo | Conteúdo |
|---|---|
| `assets/backgrounds/mapa_fase2.png` | Mapa da Fase 2, o interior de um brônquio, **1920×512**, opaco (14/11, #89) |
| `assets/backgrounds/mapa_fase2.aseprite` | Fonte editável: a camada `melhorado com IA (dono)` é a versão do PNG; o grupo oculto `gerado por script (14/11)` guarda as seis camadas da primeira versão (`fundo`, `epitelio`, `cilios`, `muco`, `particulas`, `marcos`) |

**Origem:**
- a primeira versão foi gerada por `../Nanobo-testes/gerar_mapa_fase2.lua` (Aseprite), com ruído fixo;
- no mesmo dia, o dono a melhorou com IA de imagem, usando a versão gerada como referência e o prompt deste projeto;
- o PNG atual é essa versão melhorada.
- **Paredes:** em cima e embaixo, epitélio com células colunares de núcleo roxo e caliciformes claras, sem cílio. Os cílios das colunares se inclinam para a direita, rumo à garganta. Na submucosa há placas de cartilagem e capilares.
- **Luz do brônquio:** escura e arroxeada. Ao fundo aparece a parede oposta do tubo, um calçamento de células com tufos de cílios, apagado pela distância.
- **Muco:** duas correntes com fios de fluxo e bolhas. A correnteza do jogo foi ajustada às que a IA desenhou: y de 80 a 130 e de 345 a 395.
- **Saída:** a abertura de um brônquio menor, no destino `(1856, 448)`.
- **Cores e desenho no jogo:** as cores ficam fora do verde das células e do laranja dos vírus. O jogo desenha o mapa com um recuo mais leve que o da Fase 1 (`MAP_TINT_AIRWAY`), porque o PNG já nasce escuro.
- **Memória:** o jogo mantém só o mapa da fase atual. Carregado, cada mapa custa cerca de 15 MB, e os dois juntos levavam o pico a 95,9 MB. Com a troca, o pico do Release fica em 80,03 MB (`qa-memoria.md`, 14/11).
- **Melhoria:** o dono pode melhorar o mapa com IA de imagem, mantendo o tamanho e as faixas de muco.

O mapa foi desenhado pelo MCP do Aseprite em cinco scripts (um por camada), para poder ser regerado ou ajustado por script.

### Fundo do cenário (arte antiga)

| Arquivo | Conteúdo |
|---|---|
| `assets/backgrounds/fundo_microscopico.png` | Ambiente microscópico, **640×480** — arte antiga, fora do tamanho da tela atual (640×360) e fora do mundo 1920×512; fica no repositório como referência |
| `assets/backgrounds/fundo_microscopico.aseprite` | Fonte editável |

O fundo é escuro e de baixo contraste de propósito: os sprites precisam continuar legíveis por cima dele.

### Ícones de interface — 16×16, PNG com transparência

| Arquivo | Uso sugerido |
|---|---|
| `assets/sprites/icone_laser_roxo.png` | Histórico: laser da Gram+ (#16), substituído pelo ícone neutro da Ruptura |
| `assets/sprites/icone_laser_vermelho.png` | Histórico: laser da Gram− (#16), substituído pelo ícone neutro da Dissolução |
| `assets/sprites/icone_scanner.png` | Lupa, para indicar a ação de escanear |
| `assets/sprites/icone_coracao.png` | Vida, para o HUD |

> O coração é carmim, um vermelho mais frio que o da Gram−, para não competir com o laser vermelho no HUD.

## Nanobô 2.0 — arte prevista (13/11/2026)

> **Revisão de 14/11:**
> - a amostra de 14/11 foi recusada;
> - a amostra 2, **aprovada em 14/11** (#225), traz o Nanobô 48×48 com o detalhe da referência do dono e propulsão magnética, o coco e a silhueta refeitos e a célula do paciente 64×64. Os arquivos ficam em `../Nanobo-testes/arte-amostra/amostra2_*` e ainda não entram no jogo: a arte final é da Etapa 3;
> - os tamanhos da tabela abaixo seguem a escala biológica decidida em 14/11: vírus 16, bactéria 32, levedura 40, colônia de bolor 48, Nanobô 48, célula do paciente 64, toxina e esporo 8×8;
> - o Nanobô passa a ter spritesheet de 384×192 (4 direções × 8 quadros de 48 px);
> - entram os sprites de toxina e esporo (8×8, 2 quadros) e as manchas de biofilme e de nuvem de endotoxina (desenhadas por código, translúcidas).

> Pixel art à mão, desenhada por Claude no Aseprite. **Antes do resto, uma amostra vai para aprovação do dono até 18/11:** o Nanobô de frente, um coco e a silhueta neutra, sobre o mapa escurecido. As cores dos agentes ficam fora do vermelho do cenário, com contorno escuro (`#121a24`) e luz vinda de cima à esquerda. Os arquivos novos entram aqui com o tamanho real quando forem criados. O mapa da Fase 1 não muda: ele é desenhado escurecido por código.

| Asset | Tamanho | Quadros | Observação |
|---|---|---|---|
| Nanobô (spritesheet) | 384×192 | 4 direções × 8 | **feito em 15/11 (#240)**; `player_frame()` mantém o contrato, com quadro de 48 px (`PLAYER_FRAME`) |
| Coco neutro (2 variantes) | 32×32 | 4 de pulso | o Gram vem do tingimento depois da 2ª camada; substitui `bacteria_gram_*` e `*_b` |
| Bacilo neutro (2 variantes) | 32×32 | 4 de pulso | idem |
| Silhueta neutra | 32×32 | 1 | substitui o disco cinza desenhado por primitiva |
| Célula do paciente (núcleo visível) | 32×32 | 2 | substitui `celula_propria*` |
| Vírus | 32×32 | 2 | substitui `virus_fase2*` |
| Célula infectada | 32×32 | 2 | Fase 2 |
| Levedura (*Cryptococcus*) | 40×40 | 2 arquivos (a; b com broto) | **feito em 25/11** (Fase 3) |
| Bolor (*Aspergillus*): base e segmento de hifa | 48×48 + 16×16 | 1 + 1 | **feito em 25/11** (Fase 3); hifa de até 5 segmentos |
| Tiros (Ruptura, Dissolução, Reserva, Neutralização, Lise, Perfuração) | 12×12 | 2 | cor neutra; a forma mostra o mecanismo |
| Impacto por resultado (dose certa, sem efeito, eliminado) | 24×24 | 4 | compartilhados e tingidos por código |
| Ícones de ferramenta (Reserva, Neutralização, Lise, Perfuração) + vitais | 16×16 | 1 | se juntam a `icone_ruptura` e `icone_dissolucao` |
| Moldura de painel (9-slice) | 24×24 | 1 | interface |
| Ilustrações de narrativa | 160×90 | 1 cada | abertura (4), interlúdios (2), final (1) |
| Mapa da Fase 2 — vias aéreas (brônquio: cílios e muco) | 1920×512 | — | `assets/backgrounds/` |

> **Fase 2 no build desde 14/11 (#85–#89).** O mapa do brônquio (`mapa_fase2.png`) entrou no mesmo dia. Até a arte da Etapa 3:
> - a célula infectada é o sprite da célula com o vírus de 14 px piscando dentro, sobre um disco escuro. No eclipse, a célula pulsa vermelha com três cópias;
> - o vírus da rajada é o sprite do vírus reduzido a 12 px;
> - os ícones da Neutralização (o Y do anticorpo) e da Lise (a célula com o poro) são desenhados por código, como a cápsula da Reserva.
| Mapa da Fase 3 — pulmão (alvéolos e capilares) | 1920×512 | — | **feito em 25/11 (#233)**: `assets/backgrounds/mapa_fase3.png` |

### Interface — vida, mira e fundos (#246, 26/11/2026)

Gerados por `../Nanobo-testes/gerar_interface.lua` (Aseprite 1.3.18, modo batch; o cabeçalho do script documenta cada arquivo), aprovados pelo dono em 26/11. **Em uso desde o redesenho da #245** (28/11, branch `feat/redesenho-interface`, ainda não mesclada; spec `docs/superpowers/specs/2026-11-28-redesenho-interface-design.md`). Os seis ícones e molduras pequenos abrem na carga; os seis fundos de 640×360 abrem por cena e só um conjunto fica na memória por vez (`sync_screen_backgrounds()` em `src/main.c`).

| Arquivo | Tamanho | Em uso |
|---|---|---|
| `assets/sprites/icone_nanobo.png` | 16×16 | HUD, integridade do Nanobô (carga) |
| `assets/sprites/coracao_pulso.png` | 48×16 (3 quadros) | HUD, vitais do Léo (pulsa mais rápido com vitais baixos; carga) |
| `assets/sprites/barra_bateria.png` | 64×8 | HUD, moldura da barra de integridade (10 vagas de 5×4 em x = 2 + 6i, y = 2; tampa em x 63; carga) |
| `assets/sprites/barra_ecg.png` | 64×8 | HUD, moldura da barra de vitais, com traço de ECG ao fundo (mesma geometria, sem tampa; carga) |
| `assets/sprites/segmento.png` | 5×4 | HUD, segmento branco das duas barras, tingido pela faixa (carga) |
| `assets/sprites/mira.png` | 48×16 (3 quadros) | mira no jogo: pronto, recarga, travado; branca, tingida pela arma (carga) |
| `assets/backgrounds/fundo_menu.png` | 640×360 | menu e painel RECORDES: vaso sanguíneo (sob demanda, cena MENU) |
| `assets/backgrounds/hemacias_deriva.png` | 640×360, transparente | menu: camada que desliza e emenda na horizontal (sob demanda, junto do fundo do menu) |
| `assets/backgrounds/fundo_como_jogar.png` | 640×360 | tela "como jogar", do menu e da Pausa (sob demanda, cena HOWTO) |
| `assets/backgrounds/hospital_abertura.png` | 640×360 | abertura de três cartas (sob demanda, cena BRIEFING) |
| `assets/backgrounds/hospital_vitoria.png` | 640×360 | tela de Vitória (sob demanda, cena VICTORY) |
| `assets/backgrounds/hospital_gameover.png` | 640×360 | tela de Game Over (sob demanda, cena GAME_OVER) |

## Recursos previstos

| Tipo | Recursos necessários | Local definido | Estado |
|---|---|---|---|
| Sprites e animações | Arte final dos agentes, **sprite neutro das bactérias** e spritesheet animado do Nanobô | `assets/sprites/` | Agentes carregados; spritesheet animado carregado e desenhado (#30); o disco cinza até a camada 1 é desenhado por primitiva, sem asset novo |
| Cenários | Mapa do mundo da Fase 1, 1920×512 | `assets/backgrounds/` | Criado e carregado (`ca4845a`) |
| Ícones de interface | Armas (Ruptura/Dissolução), scanner, vida e defesa | `assets/sprites/` | Scanner, vida, defesa e as duas armas prontos; o HUD desenha `icone_ruptura.png` e `icone_dissolucao.png` |
| Fontes | Tipografia final da interface | `assets/fonts/` | Fonte de bitmap própria desde 30/11 (`nanobo_fonte.png`, com acentos e maiúsculas acentuadas). A Pixelify Sans foi testada e descartada em 15/11 (glifos irregulares em 12 a 16 px) |
| Música | Trilhas do 3.0 | `assets/audio/music/` | Presente (30/11, Task 15): `menu`, `leo`, `malaria`, `chagas`, `tb` e `chefe`, WAV PCM 22 050 Hz mono 16 bits, 45 a 51 s em loop (1,98 a 2,26 MB cada), índice = `Phase.music`; geradas por `../Nanobo-testes/sintetizar_musica.py` (chiptune, semente fixa); `load_resources()` confere que existem e o `main.c` mantém só a faixa atual na memória. `fundo.wav` (16 s, 705 644 B) continua no disco sem uso |
| Efeitos sonoros | Feedback de ações e eventos | `assets/audio/sfx/` | Presente: 6 WAVs PCM 22 050 Hz mono 16 bits (4 a 11,5 KB) — `scanner`, `disparo`, `impacto`, `neutralizacao`, `penalidade` e `defesa` — gerados por `../Nanobo-testes/gerar_audio.py` e carregados por `load_resources()` (#31); 30/11: mais 8 de até 0,6 s (`porta`, `transicao`, `item`, `aviso`, `chefe_morte`, `combo`, `carimbo`, `bip`), gerados por `sintetizar_musica.py`, ligados a `SFX_EVENT_DOOR`... `SFX_EVENT_BARK` |
| Arte dos casos 2-4 | Tiles, chefes, espécies e retratos da malária, de Chagas e da tuberculose | `assets/sprites/` | Presente (30/11, Task 13): atlas `tiles/malaria.png`, `tiles/chagas.png`, `tiles/tb.png` (256×256, mesmo layout do contrato §1.10); chefes `chefes/esquizonte.png`, `chefes/ninho_amastigota.png` (192×96) e `chefes/granuloma.png` (256×128); espécies `plasmodio_a/b` (16×16), `hemacia_infectada`, `tripanossomo_a/b`, `ninho_amastigota`, `micobacteria_a/b`, `macrofago_a/b` (32×32); retratos `retratos/paciente2..4.png` (64×64). Gerados por `../Nanobo-testes/gerar_tiles_casos.lua`, `gerar_casos_sprites.lua` e `gerar_retratos_casos.lua` |
| Dados auxiliares | Configuração ou dados externos, caso necessários | `assets/data/` | [PENDÊNCIA] Nenhum arquivo necessário identificado até o momento |

## Observações para o carregador

- Carregar apenas recursos que tenham sido adicionados e sejam usados pelo jogo.
- Centralizar carregamento e liberação conforme #109 e #112.
- Não tratar diretórios `.gitkeep` como arquivos de recurso.
- Os arquivos `.aseprite` são fontes de edição, **não** recursos de execução: o carregador deve ler os `.png`.
- Atualizar este catálogo quando novos arquivos forem escolhidos ou adicionados.

## Verificação

O roteiro reproduzível do carregamento e da liberação está em `docs/planejamento/qa-recursos.md`.

## Arte do caso Léo (Nanobô 3.0, Tarefa 12, 30/11)

Ainda não carregada pelo código: as tarefas de interface e de fase leem estes arquivos pelos nomes do contrato (§1.10). Todos saem de scripts Lua do Aseprite em `../Nanobo-testes/` (`gerar_util_leo.lua` é a base comum), no estilo de #225: contorno escuro de 1 px, luz no alto à esquerda, especular.

| Recurso | Tamanho | Local | Script |
|---|---|---|---|
| Atlas de tiles de 4 órgãos: sangue/coração (vermelho-escuro, paredes quentes), vias aéreas (rosa e verde-azulado), pulmão (rosa-arroxeado), intestino (bege e verde). Linha 0: 16 paredes pela máscara N=1 E=2 S=4 O=8 (bit apagado = lado exposto, cantos arredondados, o fora do canto é transparente: o piso deve ser desenhado antes). Linha 1: 8 pisos. Linha 2: porta fechada/aberta, válvula fechada/aberta, cortável, muco, vaso, pedestal, descanso, laboratório, saída fechada/aberta. Linha 3: setas de corrente (direita 0-1, esquerda 2-3, baixo 4-5, cima 6-7) | 256×256, ladrilhos de 16×16 | `assets/sprites/tiles/leo_sangue.png`, `leo_vias.png`, `leo_pulmao.png`, `leo_intestino.png` | `gerar_tiles_leo.lua` |
| Chefes do Léo, 2 quadros lado a lado: vegetação da endocardite (massa de *S. aureus* numa válvula, casca de fibrina e plaquetas), sincício (célula gigante com 4 núcleos), colônia de *Aspergillus* (esteira, cabeças de conídios, hifas radiais, 4 amarras com nó laranja), pseudomembrana do *C. difficile* (placa amarelo-esbranquiçada com bacilos) | 192×96 | `assets/sprites/chefes/vegetacao.png`, `sincicio.png`, `aspergillus.png`, `pseudomembrana.png` | `gerar_chefes_leo.lua` |
| Espécies do intestino: microbiota aliada (verde-azulada), *C. difficile* (bacilo oliva com esporo subterminal) e o esporo em dormência | 32×32 | `assets/sprites/microbiota_a.png`, `microbiota_b.png`, `cdiff_a.png`, `cdiff_b.png`, `esporo_cdiff.png` | `gerar_chefes_leo.lua` |
| Retratos: Dra. Helena Prado (médica), Nanobô (de frente, mesmas cores da prancha) e Léo (camisola de hospital) | 64×64 | `assets/sprites/retratos/medica.png`, `nanobo.png`, `leo.png` | `gerar_retratos.lua` |
| Dez ícones de arma e item no traço branco de 1 px: bisturi, pulso, espectro, esquizonticida, cura radical, tripanocida, combinado, Ziehl, reparo, soro | 16×16 | `assets/sprites/icone_bisturi.png`, `icone_pulso.png`, `icone_espectro.png`, `icone_esquizonticida.png`, `icone_cura_radical.png`, `icone_tripanocida.png`, `icone_combinado.png`, `icone_ziehl.png`, `icone_reparo.png`, `icone_soro.png` | `gerar_icones3.lua` |
| Adereços grandes, 2 por órgão: valva cardíaca e hemácias (sangue), tufo de cílios e glândula de muco (vias), cacho de alvéolos e capilar ramificado (pulmão), vilosidade e criptas (intestino) | 48×96 a 96×96 | `assets/sprites/aderecos/leo_sangue_1.png`, `leo_sangue_2.png`, `leo_vias_1.png`, `leo_vias_2.png`, `leo_pulmao_1.png`, `leo_pulmao_2.png`, `leo_intestino_1.png`, `leo_intestino_2.png` | `gerar_aderecos_leo.lua` |

Os tiles dos casos de malária, Chagas e tuberculose, os outros chefes, as demais espécies, os retratos dos outros pacientes e os ícones restantes são da Tarefa 13.
