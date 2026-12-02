# Coração do Léo: o ciclo cardíaco como regra (design, 02/12)

## Por que
No playtest de 02/12 o dono achou a válvula de mão única medíocre. A pesquisa (`../Nanobo-testes/reports/Mecânicas do coração do Nanobô.md`) mostrou que, no coração de verdade, a valva de entrada (AV) e a de saída (semilunar) abrem em fases opostas e nunca juntas. Isso é mais jogável e mais fiel que um portão que pisca.

**O que o jogador deve sentir:** que domina uma bomba que empurra e depois enche.

**O que deve aprender:**
- as valvas abrem por pressão;
- a sístole é curta (~1/3 do ciclo) e a diástole é longa (~2/3);
- a vegetação estraga esse sistema.

## Abordagens
1. **Pacote do relatório (escolhido pelo dono em 02/12).** Um único relógio do ciclo cardíaco comanda quatro mecânicas:
   - valvas em antifase;
   - correnteza pulsátil;
   - tum-tá e ECG;
   - o chefe no ciclo, com regurgitação.
2. Só valvas em antifase. Sai mais barato, mas fica raso: o ciclo não pesaria no combate nem no chefe.
3. Redesenhar o órgão em átrio, ventrículo e aorta. Seria mais fiel, mas não cabe hoje e arrisca travar caminhos.

## Decisões do dono
- Entra junto da rodada 2 e sai no push de hoje, depois do meu teste jogando.
- As salas existentes são reaproveitadas: cada `V` vira `A` ou `S`, e a geometria só é ajustada onde precisar.

## Regras
- **Relógio.** `cardiac_phase()` vai de 0 a 1 com período `heart_period(patient_vitals)`.
  - [0, 1/3) é a **sístole**.
  - [1/3, 1) é a **diástole**.
  - Há dois instantes isovolumétricos de 0,04 do ciclo cada, com as duas valvas fechadas: em [0, 0,04) e em [1/3, 1/3 + 0,04).
- **Valvas.** Dois tiles substituem o `V`:
  - `A` (atrioventricular) abre na diástole, fora do instante isovolumétrico;
  - `S` (semilunar) abre na sístole, fora do instante isovolumétrico.
  - Valva fechada é sólida, e valva aberta deixa passar nos dois sentidos.
  - A `S` aberta **lança** o Nanobô no sentido da corrente da sala (impulso de 260 px/s por 0,25 s, uma vez por abertura) quando ele está sobre ela. Assim, com 150 bpm, ele não precisa caber numa janela de 130 ms.
  - Quem estiver em cima de uma valva quando ela fecha nunca fica preso.
- **Corrente pulsátil.** A força da faixa `~` vale `base × pulso(fase)`. O pulso é 1,6 na sístole e 0,4 na diástole, com rampas de 0,05.
  - O teto do jogador (40% da velocidade, da raia `travas`) continua valendo.
  - Os agentes e os tiros levados pela corrente seguem o mesmo pulso.
- **Tum-tá.**
  - S1 ("tum") toca quando a `A` fecha, no começo da sístole.
  - S2 ("tá") toca quando a `S` fecha, no fim da sístole.
  - São dois sons novos, `assets/audio/sfx/bulha1.wav` e `bulha2.wav`, sintetizados por mim e curtos. Só tocam nos órgãos do sangue do Léo.
  - O ECG do HUD desenha P, QRS e T em fase com o mundo: o QRS no começo da sístole e o T no fim dela.
  - O ícone do coração pulsa no QRS.
- **Chefe (vegetação).** Os gatilhos passam a seguir o ciclo:
  - **diástole:** a vegetação fica exposta e leva dano;
  - **sístole:** a cúspide cobre a vegetação, ela não leva dano e os êmbolos saem pela corrente;
  - os cocos continuam no próprio relógio.
  - **Regurgitação:** enquanto o chefe vive, a valva da sala solta, no fechamento, um jato reverso de 0,3 s (uma faixa de corrente invertida). Junto toca o sopro: um chiado discreto entre as bulhas.
  - Destruir a vegetação limpa o fechamento: o jato e o sopro somem e o ritmo desacelera, que é o alívio do fim.
- **Progressão nas salas de sangue do Léo.**
  1. A primeira sala com valva usa só `A`: a calma.
  2. Depois vem uma `S` com corrente forte.
  3. A sala `_d` ou a 5 roda com o ritmo acelerado: +25% de frequência enquanto houver ameaça viva na sala, como representação da febre.
  4. A última, antes do chefe, tem a valva com vegetação.
  - As salas que não fazem sentido mudar ficam como estão.
- **Textos.** Na primeira vez que a valva fecha na cara do Nanobô, uma linha curta de consolidação aparece no scanner ou no toast, por exemplo:
  - "valva mitral: abre quando o ventrículo relaxa; espere a diástole";
  - "valva aórtica: abre quando o ventrículo contrai; entre na sístole".
  - Os textos são registrados.

## Fora do escopo agora
Rota da circulação dupla, sala de condução, bônus no batimento, plaquetas e neutrófilos. A ordem sugerida para depois é 6 → 8 → 4.

## O que fica com quem constrói
A arte das valvas `A` e `S`: hoje usa os quadros atuais da valva, tingidos (A avermelhada, S azulada). A arte definitiva vem depois, feita por mim.
