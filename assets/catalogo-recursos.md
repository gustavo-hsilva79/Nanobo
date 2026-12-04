# Catálogo de recursos do Nanobô

Inventário dos recursos que o build atual do **Nanobô 3.0** carrega, mais a arte que fica no disco sem entrar no carregamento. O caminho é sempre relativo à raiz do repositório (o jogo abre os arquivos dali).

Regras gerais:

- O que o jogo desenha ou toca é **PNG** ou **WAV**; os `.aseprite` e os `.lua` são fontes de edição e nunca são carregados.
- `.gitkeep` não é recurso.
- **Um conjunto por vez:** só o fundo da cena atual, o atlas do órgão atual e a faixa de música atual ficam na memória. A carga confere que os outros existem e os abre sob demanda.
- A lista de arquivos que vai para o instalador é gerada por `instalador/gerar_lista_vdproj.py` e fica em `instalador/lista-assets.txt`.

## Carga fixa (`load_resources()` em `src/main.c`)

### Fonte

| Recurso | Uso | Arquivo |
| --- | --- | --- |
| Fonte de bitmap própria (640×27, glifos 32–126 e 160–255, 12 linhas) | Todo o texto da interface, HUD, scanner, menus, diálogos e telas de fim; desenhada em 2× | `assets/fonts/nanobo_fonte.png` |
| Fonte embutida do Allegro | Leitura do `F1` e montagem do bitmap do título `NANOBÔ` | `al_create_builtin_font()` (sem arquivo) |

### Jogador e interface

| Recurso | Uso | Arquivo |
| --- | --- | --- |
| Nanobô animado (384×192, 4 direções × 8 quadros de 48×48) | Jogador e Nanobô do menu | `assets/sprites/nanobo_spritesheet.png` |
| Ícone do Nanobô (16×16) | HUD, barra de integridade | `assets/sprites/icone_nanobo.png` |
| Ícone do jogo (32×32, o `icone_nanobo` ampliado 2× sem filtro, 04/12) | Barra de título da janela e barra de tarefas (`al_set_display_icon`); se faltar, a janela usa o ícone padrão | `assets/icone.png` |
| Ícone do executável (`.ico` com 16, 32, 48 e 256 px, 04/12) | Embutido no `Nanobo.exe` por `src/recursos.rc`; os atalhos e a entrada em Aplicativos do instalador usam a cópia na raiz da instalação | `src/icone.ico` |
| Ícones do mapa (112×24) | Minimapa (linha 1, 8×8) e mapa da pausa (linha 0, 16×16): entrada, desafio, descanso, item, chefe, recompensa (coluna 5, estrela dourada, 03/12) e porta (coluna 6, sem uso no código); gerado por `../Nanobo-testes/gerar_icones_mapa.lua` (02/12; 03/12) | `assets/sprites/icones_mapa.png` |
| Dispositivos e itens de sala (48×16) | Kit de teste de G6PD (item, quadro 0) e posto de exame desligado/resultado normal (dispositivo, quadros 1 e 2), no fígado da malária; gerado por `../Nanobo-testes/gerar_dispositivos.lua` (02/12) | `assets/sprites/dispositivos.png` |
| Coração pulsante (48×16, 3 quadros) | HUD, vitais do paciente | `assets/sprites/coracao_pulso.png` |
| Barra de bateria (64×8) | Moldura da barra de integridade | `assets/sprites/barra_bateria.png` |
| Barra de ECG (64×8) | Moldura da barra de vitais | `assets/sprites/barra_ecg.png` |
| Segmento de barra (5×4) | Segmento branco das duas barras | `assets/sprites/segmento.png` |
| Mira (48×16, 3 quadros) | Mira no jogo: pronta, recarga e travada | `assets/sprites/mira.png` |
| Corpo do paciente (160×320) | Prancha de anatomia da cena de rota e do corpo do Léo | `assets/sprites/corpo.png` |

### Agentes

| Recurso | Uso | Arquivo |
| --- | --- | --- |
| Célula do paciente, 2 variantes (64×64) | Células saudáveis e hospedeiras | `assets/sprites/celula_paciente_a.png`, `celula_paciente_b.png` |
| Vírus, 2 variantes (16×16) | VSR e vírus livre das vias aéreas | `assets/sprites/virus_a.png`, `virus_b.png` |
| Coco neutro, 2 variantes (32×32) | Bactérias de forma coco; o Gram vem do tingimento | `assets/sprites/coco_a.png`, `coco_b.png` |
| Bacilo neutro, 2 variantes (32×32) | Bactérias de forma bacilo; idem | `assets/sprites/bacilo_a.png`, `bacilo_b.png` |
| Silhueta (32×32) | Agente sem leitura | `assets/sprites/silhueta.png` |
| Toxina (8×8) | Projétil do coco | `assets/sprites/toxina.png` |
| Levedura, 2 variantes (40×40) | Fungos de brotamento | `assets/sprites/levedura_a.png`, `levedura_b.png` |
| Bolor (48×48) | Colônia de *Aspergillus* | `assets/sprites/bolor.png` |
| Hifa (16×16) | Segmento de hifa girado na direção do crescimento | `assets/sprites/hifa.png` |
| Esporo (8×8) | Esporo em voo e esporo pousado | `assets/sprites/esporo.png` |
| Plasmódio, 2 variantes (16×16) | *P. vivax* da malária | `assets/sprites/plasmodio_a.png`, `plasmodio_b.png` |
| Hemácia infectada (32×32) | Célula hospedeira do esquizonte | `assets/sprites/hemacia_infectada.png` |
| Tripomastigota, 2 variantes (32×32) | *T. cruzi* do Chagas | `assets/sprites/tripanossomo_a.png`, `tripanossomo_b.png` |
| Ninho de amastigotas (32×32) | Célula do músculo com o ninho | `assets/sprites/ninho_amastigota.png` |
| Micobactéria, 2 variantes (32×32) | Bacilo de Koch da tuberculose | `assets/sprites/micobacteria_a.png`, `micobacteria_b.png` |
| Macrófago, 2 variantes (32×32) | Aliado e hospedeiro da tuberculose | `assets/sprites/macrofago_a.png`, `macrofago_b.png` |

### Ferramentas, tiros e impactos

| Recurso | Uso | Arquivo |
| --- | --- | --- |
| Ícone do scanner (16×16) | Página do scanner no "como jogar" e HUD | `assets/sprites/icone_scanner.png` |
| Ícones Ruptura e Dissolução (16×16) | Ferramenta ativa no HUD | `assets/sprites/icone_ruptura.png`, `icone_dissolucao.png` |
| Ícones Reserva, Neutralização, Lise e Perfuração (16×16) | Ferramenta ativa no HUD; o da Reserva fica no disco sem uso desde 03/12 (a arma saiu) | `assets/sprites/icone_reserva.png`, `icone_neutralizacao.png`, `icone_lise.png`, `icone_perfuracao.png` |
| Ícones Bisturi, Espectro, Esquizonticida, Cura radical, Tripanocida, Combinado e Pulso (16×16) | Ferramentas e itens do 3.0 no HUD | `assets/sprites/icone_bisturi.png`, `icone_espectro.png`, `icone_esquizonticida.png`, `icone_cura_radical.png`, `icone_tripanocida.png`, `icone_combinado.png`, `icone_pulso.png` |
| Ícones Reparo, Soro, Sonda e Barreira de muco (16×16) | Coletáveis no chão (com o do Pulso) e, a Sonda e a Barreira, no inventário e no HUD; Sonda e Barreira gerados em 03/12 por `../Nanobo-testes/gerar_icones3.lua`, Reparo e Soro do mesmo script, carregados desde 03/12 | `assets/sprites/icone_reparo.png`, `icone_soro.png`, `icone_sonda.png`, `icone_barreira.png` |
| Tiros (24×72) | Uma linha por ferramenta (Ruptura, Dissolução, Reserva, Neutralização, Lise, Perfuração) × 2 quadros de 12×12 | `assets/sprites/tiros.png` |
| Impactos (96×72) | Três resultados (dose certa, sem efeito, eliminado) × 4 quadros de 24×24 | `assets/sprites/impactos.png` |

### Chefes e retratos

| Recurso | Uso | Arquivo |
| --- | --- | --- |
| Vegetação da endocardite (192×96) | Chefe do sangue do Léo | `assets/sprites/chefes/vegetacao.png` |
| Sincício (192×96) | Chefe das vias aéreas | `assets/sprites/chefes/sincicio.png` |
| Colônia de *Aspergillus* (192×96) | Chefe do pulmão | `assets/sprites/chefes/aspergillus.png` |
| Pseudomembrana do *C. difficile* (192×96) | Chefe do intestino | `assets/sprites/chefes/pseudomembrana.png` |
| Esquizonte (192×96) | Chefe da malária | `assets/sprites/chefes/esquizonte.png` |
| Ninho de amastigotas (192×96) | Chefe do Chagas | `assets/sprites/chefes/ninho_amastigota.png` |
| Granuloma (256×128) | Chefe da tuberculose | `assets/sprites/chefes/granuloma.png` |
| Retratos (64×64) | Conversas e fichário | `assets/sprites/retratos/medica.png`, `nanobo.png`, `leo.png`, `paciente2.png`, `paciente3.png`, `paciente4.png` |

## Carga sob demanda

### Fundos de tela (`sync_screen_backgrounds()`)

Na carga o jogo só confere que os seis existem; abre o conjunto da cena atual e libera o anterior.

| Recurso | Uso | Arquivo |
| --- | --- | --- |
| Fundo do menu (640×360) | Menu e painel de recordes | `assets/backgrounds/fundo_menu.png` |
| Hemácias à deriva (640×360, transparente) | Camada que desliza no menu | `assets/backgrounds/hemacias_deriva.png` |
| Fundo do "como jogar" (640×360) | Tela de instruções | `assets/backgrounds/fundo_como_jogar.png` |
| Abertura do hospital (640×360) | Briefing, Resultados e Casos | `assets/backgrounds/hospital_abertura.png` |
| Vitória (640×360) | Tela de Vitória | `assets/backgrounds/hospital_vitoria.png` |
| Game Over (640×360) | Game Over e CONTINUAR? | `assets/backgrounds/hospital_gameover.png` |

### Atlas de tiles (`tiles_load()`)

Só o atlas do órgão atual fica aberto. Cada atlas é 256×256, com ladrilhos de 16×16: paredes, pisos, porta, válvula, cortável, muco, vaso, pedestal, posto, laboratório, saída e setas de corrente.

| Órgão | Arquivo |
| --- | --- |
| Léo — sangue/coração | `assets/sprites/tiles/leo_sangue.png` |
| Léo — vias aéreas | `assets/sprites/tiles/leo_vias.png` |
| Léo — pulmão | `assets/sprites/tiles/leo_pulmao.png` |
| Léo — intestino | `assets/sprites/tiles/leo_intestino.png` |
| Malária | `assets/sprites/tiles/malaria.png` |
| Chagas | `assets/sprites/tiles/chagas.png` |
| Tuberculose | `assets/sprites/tiles/tb.png` |

### Salas

Uma sala de texto UTF-8 por arquivo, em `assets/salas/<caso>/`. O órgão carrega todas as suas salas ao começar (`level_load_organ`): 7 arquivos para cada órgão do Léo (`sangue`, `vias`, `pulmao` e `intestino` de `_1` a `_6` mais o desvio `_d`) e 7 para cada caso 2–4 (`malaria_1..7`, `chagas_1..7`, `tb_1..7`).

## Áudio

| Recurso | Uso | Arquivo |
| --- | --- | --- |
| Música do menu, do Léo, da malária, do Chagas, da TB e dos chefes | Trilha em loop; só a faixa atual fica aberta | `assets/audio/music/menu.wav`, `leo.wav`, `malaria.wav`, `chagas.wav`, `tb.wav`, `chefe.wav` |
| Efeitos curtos (17) | Scanner, disparo, impacto, neutralização, penalidade, defesa, porta, transição, item, aviso, morte do chefe, combo, carimbo, bip da fala e as três do ciclo cardíaco do Léo | `assets/audio/sfx/scanner.wav`, `disparo.wav`, `impacto.wav`, `neutralizacao.wav`, `penalidade.wav`, `defesa.wav`, `porta.wav`, `transicao.wav`, `item.wav`, `aviso.wav`, `chefe_morte.wav`, `combo.wav`, `carimbo.wav`, `bip.wav`, `bulha1.wav`, `bulha2.wav`, `sopro.wav` |
| Ciclo cardíaco do Léo (3) | Bulha 1 (fechamento das AV), bulha 2 (fechamento das semilunares) e o sopro da regurgitação | `assets/audio/sfx/bulha1.wav`, `bulha2.wav`, `sopro.wav` |

Sem placa de som o jogo abre mudo e não carrega os WAVs; com áudio instalado, um arquivo ausente fecha o jogo na carga.

## Arte no disco fora do carregamento

| Recurso | Motivo |
| --- | --- |
| `assets/sprites/aderecos/leo_*.png` | Adereços grandes do Léo (valva, hemácias, cílios, alvéolos, vilosidades). Arte do 3.0 que ainda não é desenhada pelo código; entra no instalador, mas não no `load_resources()` |
| `assets/sprites/bacteria_gram_*.png`, `celula_propria*.png`, `virus_fase2*.png` | Sprites do 2.x, substituídos pelos agentes finais (#241) |
| `assets/sprites/icone_coracao.png`, `icone_defesa.png` | Ícones do HUD antigo; o HUD do 3.0 usa `coracao_pulso.png` e `icone_nanobo.png` |
| `assets/sprites/icone_laser_roxo.png`, `icone_laser_vermelho.png` | Histórico do laser por Gram |
| `assets/sprites/nanobo.png` | PNG parado do Nanobô, substituído pelo spritesheet |
| `assets/sprites/parede_fase1.png`, `parede_fase2.png`, `parede_fase3.png`, `porta.png` | Paredes e portas do sistema de salas do 2.x; o 3.0 desenha pelos atlas de tiles |
| `assets/backgrounds/mapa_fase1.png`, `mapa_fase2.png`, `mapa_fase3.png` | Mapas pintados do 2.x; o 3.0 usa as salas de tiles |
| `assets/backgrounds/fundo_microscopico.png` | Fundo histórico do PoC |
| `assets/audio/music/fundo.wav` | Loop antigo do 2.x, sem uso |
| `*.aseprite` e `*.lua` | Fontes de edição; o jogo lê o `.png` |

## Geração da arte

Os scripts ficam fora do repositório, em `../Nanobo-testes/`:

- agentes: `gerar_agentes.lua` (Aseprite);
- spritesheet do Nanobô: `gerar_spritesheet_48.lua`;
- tiros e ícones: `gerar_tiros_icones.lua`;
- fungos: `gerar_fungos.lua`;
- interface: `gerar_interface.lua`;
- tiles do Léo: `gerar_tiles_leo.lua`;
- chefes e espécies do Léo: `gerar_chefes_leo.lua`;
- adereços do Léo: `gerar_aderecos_leo.lua`;
- retratos (os 6 de diálogo, desde 03/12): `gerar_retratos_v2.lua`; os antigos `gerar_retratos.lua` e `gerar_retratos_casos.lua` ficam como histórico;
- tiles, espécies e chefes dos casos 2–4: `gerar_tiles_casos.lua` e `gerar_casos_sprites.lua`;
- fonte de bitmap: `gerar_fonte.py`;
- música e efeitos: `sintetizar_musica.py`; efeitos antigos: `gerar_audio.py`.

## Observações

- Carregar apenas o que o jogo usa de fato; `instalador/lista-assets.txt` é gerado a partir dos literais `assets/...` do `src/` mais as pastas novas do 3.0.
- O catálogo deve ser atualizado quando um recurso entrar ou sair do carregamento.
- O roteiro reproduzível de carga e liberação está em [qa-recursos.md](docs/planejamento/qa-recursos.md).
