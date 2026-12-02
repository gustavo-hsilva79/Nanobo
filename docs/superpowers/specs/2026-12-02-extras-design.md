# Extras do Nanobô: roda de armas, inventário, tecla E, teste de G6PD e correções do mapa 1 (design, 02/12)

## Por que
O dono quer uma roda de armas, um inventário e uma tecla de interação com dispositivos biológicos para enriquecer os puzzles. O amigo dele testou o jogo e:
- não conseguiu resolver o puzzle do mapa 1;
- "tentou pegar o item";
- ficou preso em alguns lugares;
- achou alguns inimigos rápidos demais.

As fontes são:
- a pesquisa `../Nanobo-testes/reports/Extras do Nanobô roda e inventário.md`;
- a revisão de código `.superpowers/sdd/2026-11-29-nanobo3/oc/rev-mapa1.md`;
- as respostas do dono de Q1 a Q24 (sessão de 02/12, noite).

Os termos seguem o `GLOSSARY.md`: Arma, Item, Inventário, Roda de armas, Dispositivo e Tecla de interação.

## Decisões do dono
- **Q1** Desenhar e construir hoje. O teste jogando fica para a manhã de 03/12.
- **Q2–Q6, Q11: Roda de armas.**
  - Complementa as teclas 1–4, que continuam funcionando.
  - Abre segurando **Tab**; um toque em Tab volta à arma anterior. Há a opção de segurar ou alternar.
  - Com a roda aberta, o mundo anda a **30%**. A pausa total é uma opção, e com ela o scanner não avança.
  - Entram **só as Armas** do órgão: as das teclas 1–3 e a arma do órgão na tecla 4. Cada uma tem **ângulo fixo por tecla** (1 em cima, 2 à direita, 3 embaixo, 4 à esquerda). Slot vazio é fatia ausente, nunca cinza.
  - Cada fatia mostra ícone, nome e tecla. O centro mostra **o mecanismo** da arma, nunca o alvo ("funciona em Gram+" é proibido).
  - A linha do mecanismo some depois de alguns acertos e volta se o jogador errar repetidamente com aquela arma.
  - A roda nunca destaca a arma certa e nunca ordena por "mais provável".
- **Q5, Q12, Q15: Inventário próprio para Itens.**
  - É uma tela aberta com **I**, que **pausa** o jogo e tem **8 espaços**: ícone, nome e uma linha do que cada item faz.
  - Nela se escolhe o **item selecionado**. Com o inventário aberto o scanner não avança.
- **Q16** Todos os itens, o **Pulso** inclusive, valem **só no órgão** em que foram obtidos.
- **Q13, Q19, Q21: Teclas dos itens.**
  - **F** usa o item selecionado; o Pulso é o item padrão. A tecla de teste "termina a fase" vai para **F9**.
  - **Q** troca para o próximo item. Na primeira partida aparece o aviso "o Pulso agora fica no F".
  - Itens de sala são **pegos com E**.
  - Um item que um Dispositivo pede é usado **sozinho** quando o jogador aperta E nele.
- **Q8: Tecla E.** Age no Dispositivo em que o Nanobô está ou que está logo à frente dele, para onde ele olha.
  - Um aviso "[E] …" por vez, sempre o do mais próximo.
  - **Toque** para ação instantânea; **segurar de 0,5 a 1 s**, com barra, para ação irreversível.
  - Coletas e placas de pressão continuam por contato.
- **Q9** O verbo do jogo vem primeiro (ler, disparar a arma certa). O E fica para o que é físico.
- **Q10** Um tipo novo de dispositivo por sala, apresentado pela primeira vez sem inimigos, e com a chave sempre visível.
- **Q17, Q20: O dispositivo de hoje é o teste de G6PD no fígado da malária.**
  - O pedestal da sala de item passa a dar o **kit de teste de G6PD**, um item que se pega com E.
  - Na mesma sala há um **posto de exame**, um Dispositivo novo. E nele, com o kit, usa o kit e abre o card "G6PD normal: a primaquina é segura para a Ana".
  - Só então a **Cura radical** (tecla 4) é liberada. Antes disso, a tecla 4 diz "faça o teste de G6PD antes da primaquina".
  - Se o jogador pular a sala, ao entrar no chefe ele recebe a arma, com o texto de que a equipe fez o teste.
  - O resultado é sempre normal.
- **Q22: Velocidades.**
  - Primeiro órgão do caso: inimigos a **80%** da velocidade.
  - Investida do bacilo: **130 px/s**, com aviso de **0,75 s** no primeiro órgão (0,6 s nos outros).
  - Biofilme: o Nanobô anda a **70%**.
  - Tripomastigota: zigue-zague com amplitude **12 px** e período **1,2 s**.
  - Êmbolo do chefe: nunca arma com menos de 0,6 s de aviso; nesse caso pula a batida.
- **Q23** Regra geral contra células que fecham bolsões: as âncoras de encontro entram no teste de alcance da sala, e uma célula que fecha o caminho é movida.
- **Q24** A faixa do jato do chefe vai para o **lado da arena**, empurra em direção à valva, nunca prende o Nanobô contra uma porta trancada e acende no começo da sístole.

## Correções do mapa 1 que vêm da revisão (sem decisão em aberto)
- **Estação de Gram:**
  - aceita E com o Nanobô **ao lado** do tile, além de em cima dele;
  - mostra o aviso "[E] estação";
  - apertar E longe dela dá um retorno;
  - no mapa, aparece como estação, não como valva.
- **Puzzle:**
  - a instrução fica na tela até a sala ser resolvida;
  - um toque curto no 3 mantém o passo 2 e diz "segure o 3 por meio segundo".
- **Entrada na sala:** 2 s de calma, sem alerta de inimigo.
- **Arma do órgão:** ao ser pega, abre a conversa `item_<chave>` e o aviso "[4] <nome>".
- **Valvas:** a carência cobre a **coluna inteira** da valva, e o reposicionamento nunca joga o Nanobô contra o fluxo.
- **COMO JOGAR:** inclui E, F, Q, I e Tab. Todos os textos novos são registrados em `textos-do-jogo.md`.

## Fora do escopo agora
- Os outros 22 dispositivos do relatório.
- O teste de G6PD com resultado deficiente.
- Os repair drops: `pickups[]` não é desenhado e `items_room_cleared` não é chamado. Fica registrado como dívida.
