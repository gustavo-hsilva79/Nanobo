# Nanobô 3.0: conteúdo extra até 03/12 (segundo órgão, inimigos novos, salas `_d`, fichário)

Data: 01/12/2026. Aprovado pelo dono no plano de 01/12, antes da apresentação de 03/12.

Base: `2026-11-29-nanobo3-design.md` (o desenho) e `2026-11-29-nanobo3-contrato.md` (o contrato). Este documento **acrescenta**; o que não aparece aqui continua como está.

## 1. Segundo órgão nos casos 2–4

### 1.1 Ordem dos órgãos
As fases novas entram **no fim** de `phases[]`. Os índices de hoje não mudam, então os testes existentes continuam válidos.

| Índice | Órgão | Caso | Posição na run |
|---|---|---|---|
| 4 | Malária: sangue (já existe) | Ana | 2º |
| 5 | Chagas: coração (já existe) | João | 2º |
| 6 | TB: pulmão (já existe) | Gabriel | 1º |
| **7** | **Malária: fígado** (novo) | Ana | 1º |
| **8** | **Chagas: porta de entrada** (novo) | João | 1º |
| **9** | **TB: linfonodo hilar** (novo) | Gabriel | 2º |

- `PHASE_COUNT` passa de 7 para 10.
- `CaseInfo` ganha o campo `int organ_second` (-1 quando o caso tem um órgão só). `organ_first` passa a 7, 8 e 6, e `organ_second` a 4, 5 e 9. O Léo continua com `organ_first` 0, `organ_count` 4 e a rota.
- Em `reset_match`, para os casos 2–4: `phase_order[0] = organ_first`, `phase_order[1] = organ_second` e `run_length = 2`. Não existe tela de rota nesses casos: RESULTS leva direto ao segundo órgão.
- A música do órgão é a do caso; os chefes usam a faixa de chefe.
- Pelo spec §5.1, os itens de órgãos já vencidos continuam com o jogador (`grant_completed_items`).

### 1.2 Armas e itens por órgão
O item de cada caso vem no órgão 1; o órgão 2 o herda.

| Fase | Ferramentas | Item (pedestal da sala 2) |
|---|---|---|
| 7 Fígado | Esquizonticida | **Cura radical** (era da fase 4) |
| 4 Sangue | Esquizonticida | `ITEM_NONE`: a Cura radical já veio do fígado |
| 8 Porta de entrada | Tripanocida | **Ataque T** (era da fase 5) |
| 5 Coração | Tripanocida | `ITEM_NONE`: o Ataque T já veio da entrada |
| 6 Pulmão | Ruptura, Dissolução, Reserva | Ziehl-Neelsen → Combinado (como hoje) |
| 9 Linfonodo | Ruptura, Dissolução, Reserva | `ITEM_NONE`: o Combinado já veio do pulmão |

Num órgão com `ITEM_NONE`, a sala 2 não tem pedestal `P`. Ela fica só com o posto `H` e um coletável (Pulso ou soro) no lugar do pedestal.

### 1.3 Biologia de cada órgão novo
- **Fígado (malária por P. vivax):**
  - os esporozoítos invadem os hepatócitos e viram esquizontes hepáticos ou **hipnozoítos** dormentes;
  - o esquizonte hepático libera milhares de merozoítos dentro de **merossomos**, vesículas que brotam do hepatócito para os sinusoides e chegam ao sangue;
  - a primaquina, a Cura radical, age nas formas hepáticas.
- **Porta de entrada (Chagas agudo):**
  - o tripomastigota entra pela pele lesada ou pela mucosa;
  - no local forma o **chagoma de inoculação**, um nódulo inflamatório. Na mucosa do olho aparece o sinal de Romaña;
  - os parasitas se multiplicam como amastigotas dentro de macrófagos e de outras células e saem para o sangue;
  - o benznidazol, o Tripanocida, age na fase aguda.
- **Linfonodo hilar (TB):**
  - o **complexo de Ghon** é o foco pulmonar mais o linfonodo hilar que o drena;
  - os bacilos chegam ao linfonodo dentro de macrófagos;
  - o linfonodo forma necrose **caseosa** e uma cápsula fibrosa;
  - o tratamento é o mesmo esquema combinado, com a mesma adesão.

### 1.4 Salas
Seguem o modelo de órgão (entrada, item/posto, combate, puzzle, combate, (6), chefe, `_d`) e o `oc/salas-guia.md`.

**Malária, fígado (fase 7):**
- as salas 1–3 de hoje de `malaria/` (lóbulos hepáticos) passam a ser as salas 1–3 do fígado;
- sala 4: puzzle `escondidas`, só se `puzzle.c` aceitar hepatócitos com hipnozoíto. Senão, vira combate;
- sala 5: combate. Sala 6: chefe Merossomo, com sinusoides em corrente.

**Malária, sangue (fase 4):**
- as salas 1–3 novas são vasos;
- as salas 4–7 são as de hoje (o puzzle `ciclo` fica).

**Chagas, porta de entrada (fase 8):**
- derme e tecido subcutâneo: fibras de colágeno onduladas, poros e vasos pequenos;
- sala 4: puzzle `interceptar` (tripomastigotas livres + células);
- sala 6: chefe Chagoma, com um anel de tecido inflamado.

**TB, linfonodo (fase 9):**
- seios linfáticos em corredores curvos, folículos redondos e o hilo;
- sala 4: puzzle `zn` (macrófagos com bacilos);
- sala 6: chefe Linfonodo caseoso, numa cápsula oval.

**Nomes dos arquivos.** Nenhum arquivo de hoje muda de nome, porque o código os referencia e as raias não podem quebrar uma à outra.
- **Os de hoje continuam sendo os mesmos órgãos.** `malaria/malaria_1..7.txt` é o sangue (fase 4), `chagas/chagas_1..7.txt` o coração (fase 5) e `tb/tb_1..7.txt` o pulmão (fase 6).
- **`malaria_1..3` mudam de conteúdo.** Deixam de ser lóbulos hepáticos e viram vasos, na mesma sala e no mesmo arquivo. O desenho dos lóbulos vai para o fígado.
- **Arquivos novos:**
  - `malaria/figado_1..6.txt` e `malaria/figado_d.txt`;
  - `chagas/entrada_1..6.txt` e `chagas/entrada_d.txt`;
  - `tb/linfonodo_1..6.txt` e `tb/linfonodo_d.txt`;
  - `malaria/malaria_d.txt`, `chagas/chagas_d.txt` e `tb/tb_d.txt` (o `_d` dos órgãos de hoje).
- **O pedestal da sala 2 das fases 4 e 5** só sai quando a raia do segundo órgão mudar o item para `ITEM_NONE`. É essa raia que troca o `P` pelo coletável nesses dois arquivos.

## 2. Chefes novos
Convenções do T7/T8:
- aviso (windup) de pelo menos 0,8 s antes de todo ataque;
- dano pela metade até a 1ª camada do scan;
- corpo sólido;
- lacaios contados nas ameaças e limpos na derrota;
- `boss_never_impossible` testado pelo `fire()`;
- conversa `chefe_<chave>_inicio/_fim` (textos no registro).

| Chefe (chave) | Vida | Regras |
|---|---|---|
| **Merossomo** (`merossomo`) | 10 | <ul><li>Brota a cada 7 s (aviso 0,8 s): solta 3 merozoítos livres (teto 6 vivos).</li><li>Só é vulnerável **3 s depois de cada brotamento**, com a membrana aberta.</li><li>Cura radical tira 1; Esquizonticida tira 0,5; o resto não age.</li><li>A corrente do sinusoide empurra para a saída.</li></ul> |
| **Chagoma de inoculação** (`chagoma`) | 9 | <ul><li>3 nódulos (subalvos, como os núcleos do sincício). Cada nódulo pede 1 camada de scan e depois o Ataque T, que custa -5 de vitais e expõe 2 amastigotas (Tripanocida).</li><li>O núcleo só fica vulnerável sem nódulos.</li><li>A cada 6 s libera 2 tripomastigotas (teto 4).</li><li>Inchaço: anel de -8 de integridade a cada 5 s (aviso 0,8 s).</li></ul> |
| **Linfonodo caseoso** (`linfonodo`) | cápsula 5 + núcleo 8 | <ul><li>A cápsula fibrosa só cai pelo Combinado **em ritmo**: dose a dose, com intervalo entre 1,5 s e 6 s.</li><li>Passar de 6 s sem dose regenera 1 de cápsula e emite `BARK_TB_STOPPED`.</li><li>O núcleo cai pelo Combinado.</li><li>A cada 8 s drena 2 bacilos pela linfa (teto 4).</li><li>Cuspe caseoso: -8 de integridade a cada 6 s (aviso 0,8 s).</li></ul> |

- `BossKind` ganha `BOSS_MEROSOME`, `BOSS_CHAGOMA` e `BOSS_CASEOUS_NODE` (antes de `BOSS_COUNT`).
- Sprites: `assets/sprites/chefes/merossomo.png` e `chagoma.png` (192×96, 2 quadros) e `linfonodo.png` (256×128, 2 quadros). O coordenador desenha.

## 3. Inimigos novos (um por caso)

| Inimigo | Onde | Contrato | Regra |
|---|---|---|---|
| **Gametócito** | Malária, sangue (fase 4) | `SPECIES_PLASMODIUM` + `STAGE_GAMETOCYTE`; `ROLE_GAMETOCYTE` | <ul><li>Forma sexual, arredondada no P. vivax.</li><li>Não ataca e foge do Nanobô para a borda mais perto.</li><li>Se ficar 2 s encostado na borda ("transmissão ao mosquito"), some com -10 vitais e -15 pontos (`BARK` + aviso).</li><li>Só a **Cura radical** o elimina (+10); as outras armas dão "essa arma não age aqui".</li></ul> |
| **Macrófago infectado** | Chagas, coração (fase 5) | `SPECIES_MACROPHAGE` com um `SPECIES_TRYPANOSOMA` escondido (`host_cell` = macrófago); `ROLE_INFECTED_MACROPHAGE` | <ul><li>Anda devagar (30 px/s) até a célula do músculo mais perto.</li><li>Se encostar, o tripanossomo passa para a célula como ninho (`STAGE_HIDDEN`, relógio de 10 s).</li><li>O scan (camada 1) revela "amastigotas no interior".</li><li>O Ataque T o elimina com -5 de vitais (+10).</li><li>Atirar num macrófago sem parasita é fogo amigo, como hoje.</li></ul> |
| **Bacilo MDR** | TB, pulmão e linfonodo | `SPECIES_MYCOBACTERIUM` + `bool mdr` no `Agent`; `ROLE_MDR` | <ul><li>Multirresistente: pede **6 doses** do Combinado com intervalo de 1,5 s.</li><li>Uma pausa acima de 6 s o deixa resistente (só a Reserva), com `BARK_TB_STOPPED`.</li><li>Tom mais escuro (o desenho tinge o sprite do bacilo).</li><li>Scan camada 2: "BAAR multirresistente".</li></ul> |

- `Stage` ganha `STAGE_GAMETOCYTE`. `ROLE_COUNT` vai de 11 para 14.
- Sprite novo do gametócito: `plasmodio_gameta.png`, 16×16 × 2 quadros.
- Sprite do macrófago infectado: `macrofago_infectado.png`, 32×32 × 2.
- Os dois sprites são do coordenador.

**Letras de encontro novas** (fixas; as salas usam estas letras):
- Fase 4, malária sangue:
  - **H** = gametócito + hemácia;
  - **I** = 2 gametócitos.
- Fase 5, Chagas coração:
  - **H** = macrófago infectado + 2 células do músculo;
  - **I** = macrófago infectado + tripomastigota.
- Fase 6, TB pulmão:
  - **H** = MDR + macrófago;
  - **I** = MDR + bacilo livre.
- Fase 7, fígado:
  - **A** = hepatócito com hipnozoíto + merozoíto;
  - **B** = esquizonte hepático (hepatócito infectado) + hepatócito;
  - **C** = 2 hipnozoítos;
  - **D** = merozoíto sozinho;
  - **E** = hepatócito com hipnozoíto (puzzle).
- Fase 8, porta de entrada:
  - **A** = tripomastigota + célula;
  - **B** = 2 tripomastigotas;
  - **C** = macrófago infectado + célula;
  - **D** = ninho + tripomastigota;
  - **E** = tripomastigota sozinho;
  - **F** = interceptar (como o G da fase 6).
- Fase 9, linfonodo:
  - **A** = macrófago com bacilo + bacilo livre;
  - **B** = 2 macrófagos;
  - **C** = MDR + macrófago;
  - **D** = 2 bacilos livres;
  - **E** = estação ZN (como o D da fase 6);
  - **F** = macrófago sozinho.

## 4. Fichário e ensino
- **Uma ficha nova para cada item que ainda não tem:**
  - esporozoíto/hipnozoíto, esquizonte hepático e merossomo, gametócito;
  - tripomastigota, amastigota e macrófago infectado, chagoma e sinal de Romaña;
  - bacilo de Koch, BAAR, MDR e adesão, complexo de Ghon;
  - os 10 chefes.
- **Cada ficha:** nome, o que é, onde vive no corpo, como o jogo trata, e o tratamento real em uma linha (sem dose).
- **Ficha do chefe** na tela de RESULTS depois de uma derrota: um painel de 3 linhas (o que era, por que a arma funcionou e o tratamento real), no lugar do diálogo. Os textos vão para o registro.
- **Os adereços (`assets/sprites/aderecos/`) passam a ser desenhados.** O tile `o` da grade de sala (ou, se não existir, uma regra de espalhar 2–4 adereços em tiles de chão longe das portas, com semente pela sala) desenha o adereço do órgão. É só decoração: não colide.

## 5. Corte de segurança
O segundo órgão (§1 e §2) entra numa raia própria. Se às **18h de 02/12** ele não estiver integrado, com t3 verde e testado jogando, fica fora. As §3 e §4 e as salas `_d` dos órgãos de hoje entram sem ele.
