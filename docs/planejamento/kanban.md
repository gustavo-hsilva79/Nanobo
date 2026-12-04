# Nanobô — Kanban

> Fluxo: **Backlog → To Do → In Dev → In Review → Done**. WIP recomendado: **2 tarefas simultâneas**.
>
> Este documento é a visão de planejamento. O **GitHub Project** é a fonte operacional do status de cada Issue e os **Milestones** do repositório são a fonte das datas. As listas abaixo reproduzem o agrupamento por milestone; em caso de divergência, vale o GitHub.

> **Status das listas:** conferido no GitHub em **03/11/2026** (o bloco do M4 foi reconferido depois da auditoria de escopo; os demais blocos seguem a leitura de 18/10). A fonte operacional continua sendo o GitHub Project; este arquivo é a leitura escrita daquele dia e deve ser reconferido antes de ser citado como atual.
>
> **Snapshot de 04/11/2026:** as issues **#103, #104, #106, #174, #199 e #202** estão implementadas no código da branch `feat/ux-m4-scanner-briefing` e aguardam revisão/fechamento. A contagem do GitHub não foi reconferida nesta data; as listas abaixo continuam sendo o retrato de 03/11, com essas seis anotadas. (histórico; ver o fechamento abaixo)
>
> **Fechamento de 04/11/2026:** as 13 issues abertas do M4 fecharam com a Fase 2 mínima, os ícones neutros e o recorde; #58, #107 e #129 fecharam depois do QA manual do dono. #71 e #175 fecharam em 05/11 (a #175 como duplicata da #71).
>
> **Auditoria de 05/11/2026:** 5 entregues fecharam (#33, #35, #71, #90 e #175) e 7 dívidas decididas entraram (#206–#212: D2.2, D2.1, bônus de run perfeito, pulso de 0,75 s, RF-07, variação de sprites e registro de textos). O M5 fica com **85 abertas e 228 SP brutos** (195 SP sem as oito agrupadoras); #185, #195 e #197 ganharam responsável. O retrato completo está no relatório de auditoria de 05/11/2026, em `Nanobo-auditoria/` (fora do repositório).
>
> **Entrega de 11/11/2026:** oito issues no vermelho fecharam na branch `feat/vermelho-11-11` (12 commits, revisão final aprovada, merge fast-forward na `master` em `5c93b18`): #179 (aceleração e frenagem), #31 (seis efeitos sonoros), #32 (música em loop), #30 (spritesheet animado), #83 (estados do vírus da Fase 2), #114/#115/#116 (medição de memória — pico de 79,41 MB no Release). As regras da Fase 2 estão em `docs/game-design/fase2-virus.md` e a medição em `docs/planejamento/qa-memoria.md`.

## Nanobô 2.0 — cronograma, corte e equipe (13/11/2026)

> **Vigente, com as datas de 20/11 em diante substituídas pelo replanejamento de 25/11** (logo abaixo do cronograma). Decisões do dono em 13/11, depois da auditoria (`docs/auditoria/auditoria-2026-11-13.md`). A visão do jogo está no [`gdd.md`](../game-design/gdd.md) (§"Nanobô 2.0"). As issues do trabalho novo são criadas no M5 quando cada etapa começa; ao terminar, fecham no GitHub e no Todoist, sem comentário.

**Equipe**
- **Gustavo:** todo o design 2.0, mais hi-score Top 10 (#77–#82, #197), build Release (#42, #154–#158) e instalador (#43, #159–#164), que eram do Eric.
- **Eric:** QA e regressão, documentação final, registro de textos (#212) e volta ao menu (#195).
- A divisão de story points em `divisao-issues-dupla.md` precisa ser recalculada.

**Cronograma**

| Datas | Entrega |
|---|---|
| 14/11 | docs sincronizados e enviados; issues da Etapa 1; Todoist remarcado; **Etapa 1 concluída**; revisão do dono: dificuldade pela IA dos invasores e amostra de arte refeita |
| 15–18/11 | **Etapa 1b:** duas barras, IA das bactérias pela forma, projéteis e defesa, biofilme, endotoxina e correnteza na Fase 1; escala biológica dos sprites com colisão por espécie; bots recalibrados |
| 14/11 | nova amostra de arte (Nanobô 48×48, coco, silhueta, célula do paciente 64×64) **aprovada** (#225), antes do prazo de 19/11 |
| 15–19/11 | **Etapa 1:** Fase 1 nova com a arte atual (forma, tratamento de 2 doses e resistência, Reserva, divisão, vitais, tutorial no mundo, mapa escurecido e game feel); **amostra de arte** em 18/11 |
| 20–21/11 | instalador de fumaça (Release empacotado numa pasta limpa); regras da Fase 2 |
| 20–23/11 | **Etapa 2:** Fase 2 nas vias aéreas (eclipse, eclosão de vírus livres, infecção, Neutralização, Lise). **Implementada em 14/11** (#85–#89), com os bots da Fase 2; falta a validação de ponta a ponta (#91) |
| 23–25/11 | **Fase 3** no pulmão (levedura, bolor, Perfuração, carga de esporos pelo estado do paciente) |
| 24–28/11 | **Etapa 3** (#239): arte (personagens, tiros, impactos e mapa 3; o mapa 2 entrou em 14/11), interface nova no `main.c`, narrativa, textos e Top 10 com entrada de nome. **Adiantada em 15/11:** Nanobô de 48 px (#240), agentes finais (#241), tiros, impactos e ícones (#242) e Top 10 com nome (#77–#81, #197), narrativa (#244) e QA no jogo, com a validação do Top 10 (#82, #34). A interface nova (#243) entrou com a fonte embutida mantida: HUD de 40 px e ficha do scanner só com alvo. O registro de textos foi conferido por script (#212). **Etapa 3 concluída em 15/11:** capturas aprovadas pelo dono e pico de memória do Release em 78,49 MB |
| 29/11–01/12 | **Etapa 4:** calibração com bots, QA automatizado, memória (#117/#118) e instalador final em máquina limpa |

### Replanejamento de 25/11/2026

> **Vigente.** Substitui as linhas de 20/11 em diante da tabela acima. O Todoist foi remarcado com estas datas em 24–25/11.

**Situação em 24/11:** o último commit é de 16/11. Estavam atrasados o build Release e o instalador (#42, #154–#164, previstos para 20–21/11), o teste externo (#38, #134–#138, previsto para 17–23/11), a Fase 3 (#226–#233, prevista para 23–25/11 e ainda sem código) e a validação da Fase 2 (#91). Fecharam em 24/11 a #213 (todas as filhas já estavam fechadas) e a #211 (as variantes de sprite já estão no build desde a #241, conferido no código).

**Decisões do dono (24–25/11)**
- A Fase 3 entra completa e antes do instalador. A noite de 27/11 é ponto de checagem, não corte: se a fase não fechar, ela continua em 28/11 e o instalador inteiro passa para 29/11.
- O teste externo é em 25/11, com um colega da turma e o build atual (Fases 1 e 2).
- O instalador é um `.msi` com assistente, gerado pela extensão **Visual Studio Installer Projects** (`.vdproj` na solução, compilado com `devenv.exe /build`, não pelo MSBuild). Ele instala por usuário em `%LOCALAPPDATA%\Programs\Nanobo`, para o `nanobo_ranking.txt` continuar gravável na pasta do jogo.
- A memória (#117–#119) e a regressão (#128, #130–#132) rodam em 30/11, sobre o build instalado.
- O Gustavo assume #195, #91 e a regressão (#128, #130–#133). O Eric fica com a correção de bugs (#139–#143) e a documentação (#147–#153).

| Datas | Entrega |
|---|---|
| 25/11 | protocolo e build do teste (#134, #135); teste com um colega da turma (#38, #136, #137); configuração da Fase 3 e fluxo Fase 2 → Fase 3 (#227) |
| 26/11 | feedback do teste (#138); validação da Fase 2 (#91); Perfuração (#230); levedura (#228); instalar a extensão Installer Projects e confirmar que ela existe para o Visual Studio da máquina (senão, WiX) |
| 27/11 | bolor (#229), carga de esporos (#231), cards de fungo (#232) e mapa do pulmão (#233); à noite, checagem da Fase 3 (#226) |
| 28/11 | build Release e instalador (#154–#161) |
| 29/11 | **M5:** teste em ambiente limpo (#162–#164), #42, menu e reinício (#127) |
| 30/11 | memória (#36, #117–#119), regressão (#128, #130–#133), docs técnicas (#144–#146), #185, #195 e preparação da apresentação (#165, #166, #169) |
| 01/12 | ensaios (#167, #168, #170) |
| 02/12 | **M6:** entrega e apresentação |

**Atualização de 26/11:** o instalador (#154–#161) e a Fase 3 (#226–#233) fecharam em 26/11, e o Diário do Nanobô entrou com os textos aprovados. O redesenho das interfaces (#245) e a arte nova da interface (#246: vida, mira e fundos) ocupam 28/11 (design, inventário e arte) e 29/11 (implementação), com 30/11 de folga. Decisões em `docs/game-design/decisoes.md` §"Interface (26/11/2026)". O teste em ambiente limpo (#162–#164) e a #42 seguem abertos.

**Atualização de 27/11:** a #245 (redesenho das interfaces) e a #246 (arte nova da interface) estão implementadas na branch `feat/redesenho-interface`, ainda não mesclada. Os fundos de tela passaram a abrir sob demanda (`perf(ui)`), porque carregados todos na abertura o pico de memória chegou a 102,39 MB; com um conjunto por vez o pico é 86,78 MB (`docs/planejamento/qa-memoria.md`).

**Riscos aceitos:** o instalador fica com um dia e meio e cai no dia do M5 se a Fase 3 atrasar; o 30/11 concentra 17 tarefas e é o único dia para corrigir o que a regressão e a memória encontrarem; o teste externo não cobre a Fase 3 e, feito com um colega da turma, vale menos como "sem explicação prévia" (#136).

**Ordem de corte**, do que nunca sai para o que sai primeiro (decisão do dono: nada cede; isto é só a rede de segurança):

1. Requisitos obrigatórios da Aula 1: Top 10 salvo, instalador, até 100 MB, menu e game over, várias fases, spritesheet animado, áudio.
2. Ensino da Fase 1.
3. Fase 2 nova, depois Fase 3.
4. Arte nova: o Nanobô e os agentes primeiro; ilustrações de narrativa por último.
5. Interface nova: HUD e menu primeiro.

**Ritmo:** resumo diário ao dono (o que mudou, capturas, harness e build, próximo passo, decisões pendentes). Merge direto na `master`, sem PR.

## Entregas acadêmicas (Plano de Ensino)

| Instrumento | Aplicação | Composição da nota | Milestone |
|---|---|---|---|
| One Sheet Paper | Aula 5 — 09/09/2026 | 20% | M1 |
| Projeto de Software + Kanban | Aula 7 — 23/09/2026 | 20% | M2 |
| Prova de Conceito | Aula 9 — 07/10/2026 | 20% | M3 |
| Core gameplay loop + MVP | Aula 13 — 04/11/2026 | 20% | M4 |
| Entrega final + apresentação | Aula 17 — 02/12/2026 | 20% | M6 |

> **Atenção:** a tabela de avaliação do Plano de Ensino lista *"Core gameplay loop"* e *"MVP"* como instrumentos distintos, ambos aplicados na **Aula 13**, enquanto o cronograma de aulas descreve a Aula 10 como proposta do MVP e a Aula 13 como sua entrega. O M4 assume as duas leituras; confirmar com o professor se são duas entregas ou uma.

## Milestones

A tabela de marcos — data, tipo e objetivo de cada um — fica em **[milestones.md](milestones.md)**, que é a referência escrita única. A fonte operacional continua sendo o **GitHub Milestones** do repositório: `milestones.md` reproduz o que está lá, e aqui não se repete a lista para as duas versões não divergirem.

> **M3.5 e M5 são metas internas**, não datas de entrega do professor.
>
> **M3.5 existe para separar o que a PoC realmente provou** — Game Loop, Delta Time, estados, entrada, movimentação, scanner e identificação única, registrados em `docs/planejamento/qa-poc.md` — **do que ficou para depois**: agentes, colisões, combate, vida e condições reais de fim de fase. Sem esse marco, o escopo da PoC pareceria ter incluído o combate, o que não aconteceu.

## Ordem de desenvolvimento

1. Base técnica: Game Loop, Delta Time e carregamento de recursos. *(feito — M2)*
2. Estados/cenas e entrada de teclado/mouse. *(feito — M2)*
3. Movimentação do Nanobô. *(feito — M3)*
4. Scanner, seleção do alvo, pulsos/camadas e identificação única. *(feito — M3)*
5. Entidades, geração de agentes e colisões. *(feito — M3.5)*
6. Combate, vida, dano, defesa e consequências. *(feito — M3.5)*
7. Exibição das informações, interpretação e decisão. *(M3.5 → M4)*
8. Fluxo completo da Fase 1, pontuação, progressão, vitória e derrota. *(M4)*
9. HUD, menu, pausa, Game Over e integração das telas. *(M4)*
10. Segunda fase, áudio, hi-score, polimento, testes, memória e release. *(M5 → M6)*

## Organização das Issues

> **Responsáveis:** `[G]` = Gustavo, `[E]` = Eric. A distribuição completa, com Story Points e a justificativa do equilíbrio, está em `docs/planejamento/divisao-issues-dupla.md`.

### M1 — Conceito e Escopo do Jogo
- #1 Escopo do MVP *(fechada)*
- #2 Conteúdo biológico dos agentes *(fechada)*

### M2 — Planejamento e Base Técnica
- #4 Build Debug/Release *(fechada)*
- #5 Estrutura de pastas *(fechada)*
- #6 Game Loop e Delta Time *(fechada)*
- #45 Consolidar arquivos de Kanban *(fechada)*
- #23 Entrada de mouse *(fechada)*
- #3 Regras do scanner e decisão *(fechada)*
- #59–#61 Seleção do alvo, camadas e identificação única *(fechadas)*
- #92–#102 Máquina de estados, transições e validação *(fechadas)*
- #108–#113 Catálogo, carregamento, liberação e validação dos recursos *(fechadas)*
- #177 Objetivos de aprendizagem e critérios educacionais *(fechada)*

### M3 — Prova de Conceito Técnica
- #8, #9, #27, #28, #120–#123, #126, #181 *(fechadas)*
- #124 e #125 *(fechadas como não planejadas; passaram para o M3.5)*

> O M3 está encerrado; nenhuma issue do marco segue aberta no GitHub em 18/10/2026.

### M3.5 — Construção do Core Gameplay

**Fechadas:** #7 `[E]`, #10, #11, #13, #14, #16, #17, #22, #24, #25, #49, #62, #63, #64 `[G]`.

**Nenhuma issue aberta em 18/10/2026.**

> Ataque, projétil, laser, cooldown, resistência e célula própria foram verificados e as issues fechadas; o M3.5 está encerrado.
>
> Neste marco o Eric ficou com 3 SP (#7) e o Gustavo, com 32 SP. Para não acumular trabalho no M4, o Eric adianta no M3.5 as telas que não dependem do core gameplay: #7, #50, #51 e #53.

### M4 — MVP Jogável

> **Retrato de 03/11/2026**, conferido no GitHub. O marco entrega o loop de gameplay e o ensino integrado da Fase 1.

**Abertas (14):**

- #58 Revisar e integrar o ensino da Fase 1 (M4) `[G]` *(pai)*
  - #103 Briefing pulável: três cards de Gram e decisão `[E]` *(no código em 04/11, aguardando revisão)*
  - #104 Scanner em dois pulsos: coloração, nome e estrutura `[E]` *(no código em 04/11, aguardando revisão)*
  - #106 Integrar fluxo Menu → Briefing → Fase 1 `[E]` *(no código em 04/11, aguardando revisão)*
  - #107 QA manual do fluxo educativo da Fase 1 `[G]`
  - #129 QA cruzado: scanner, identificação e controles `[E]`
  - #199 HUD e sinais visuais didáticos do scanner e das armas `[E]` *(no código em 04/11, aguardando revisão)*
  - #201 Refatorar menu inicial: controles, equipamentos e objetivo `[G]`
- #57 Resultados e evidência de aprendizagem da Fase 1 `[E]` *(pai)*
  - #174 Resumo educativo personalizado por contadores em memória `[E]` *(no código em 04/11, aguardando revisão; RF-07 completo pendente)*
  - #176 QA dos resultados, resumo educativo e preservação do score `[G]`
  - #202 Refatorar tela de resultados: desempenho, bônus e resumo biológico `[G]` *(no código em 04/11, aguardando revisão)*
- #20 Integrar fluxo das telas e progressão das fases `[E]`
- #76 Validar fluxo completo entre telas e fases `[E]`

**Fechadas (29):** #18, #19, #26, #29, #48, #50–#53, #65–#70, #72–#75, #105, #171–#173, #178, #191, #194, #196, #198, #200.

> A HUD, a pontuação, a camada 2 do scanner e o feedback foram mesclados no PR #193. O **ensino integrado** (`#58` e filhas) substitui o tutorial antigo da Fase 1: briefing de três cards, scanner em dois pulsos, módulos A/B, controles por cursor, contadores em memória e resumo por objetivo.
>
> **Atualização de 03/11/2026, após o merge do PR #203:** os controles por cursor, os módulos A/B com letra no HUD, a mira própria e os contadores em memória **estão em `master`** (#198, #105 e #200 fechadas). Continuam faltando em código: a cena de `BRIEFING` (#103/#106), o pulso 2 nomeando o grupo (#104, D2), a identificação como condição de conclusão (D2.1) e a cor dos módulos fora de roxo/rosa (D2 em `decisoes.md`).
>
> **04/11/2026:** briefing, pulso 2 com o grupo e armas Ruptura/Dissolução com projétil neutro entraram no código da branch `feat/ux-m4-scanner-briefing`; D2.1, a trava (RF-06) e o resumo por objetivo completo (RF-07) continuam fora.
>
> Diário de Campo, zonas guiadas e registro de eventos **não estão no M4**: voltam ao backlog depois do build e do QA manual aprovados.

### Fora dos marcos
- #186 Resolução 640x360, escala inteira e câmera de mundo maior `[G]` *(fechada em 22/10; está no M5)*

## Situação na entrega (04/12/2026)

**Excluídas do GitHub por decisão do dono:**
- teste com pessoa externa: #38 e #136 a #138;
- teste do instalador em outro PC: #162 a #164;
- apresentação (já feita em 03/12): #165 a #170.

**Fechadas na entrega:**
- #153: a documentação final foi validada por Claude, a pedido do dono, contra o build entregue;
- #247: tag `v1.0.0` e GitHub Release com o `.msi`;
- #250: o `.zip` da entrega foi montado (relatório em PDF, instalador, capa e screenshots); o envio ao professor fica com o dono.

Com isso, nenhuma issue dos milestones M5 e M6 continua aberta. As listas de 03/12 abaixo ficam como retrato.

## Consistência entre documentação e backlog (03/12/2026, #152)

O status vem do GitHub. Em 03/12, à noite, estavam abertas:
- **M5:** #37, #38, #39, #41, #127 a #133, #136 a #143 e #151 a #153;
- **M6:** #162 a #170 e #247 a #250.

As listas de milestone abaixo são retratos antigos (05/11 e 28/11) e não valem como status.

**Nomes e regras alinhados nesta data (docs e jogo):**
- O CONTINUAR? virou TENTE NOVAMENTE? em `fluxo-estados.md`, `gdd.md`, `escopo.md`, `decisoes.md` e no "Como jogar" (HW-04f).
- A Reserva e o prazo de 6 s da 2ª dose saíram:
  - nos resumos do 3.0 em `gdd.md` e `decisoes.md`;
  - no `glossario.md`;
  - numa nota no `ensino-e-aprendizagem.md`;
  - no "Como jogar" (HW-03e).
- O ID UI2-14, que estava duplicado no `textos-do-jogo.md`, virou UI2-14 e UI2-15.

**Divergências registradas, sem mudar a fonte:**

| Onde | O que diverge do build | Encaminhamento |
|---|---|---|
| #130 (escopo da issue) | cita a Reserva e o CONTINUAR? com pontuação reduzida; os dois saíram em 03/12 | a regressão do 3.0 testa o tente novamente sem penalidade |
| #131 (escopo da issue) | cita −5 por resistência; a resistência por dose incompleta saiu (`RESISTANCE_PENALTY` removida) | a regressão confere a pontuação do build |
| #128 | cita continues | idem #130 |
| `ensino-e-aprendizagem.md`, OA4 | a regra descrita (Reserva, 6 s) não existe mais; a resistência ficou no MDR e no plasmídeo | pendência da dupla (`decisoes.md` §"Estado na entrega") |
| decisões sem issue | medir o chute por órgão; rede de segurança da sala travada; confirmar `INVULNERABILITY_FIRST_ORGAN` e `DIVISION_FIRST_ORGAN`; achados médios da design review de 03/12 | listadas em `decisoes.md` §"Estado na entrega"; abrir issues é decisão da dupla |
| docs do 2.0 e do MVP | falam em Fase 1/2/3, Diário e Desafio do Dia | marcados como visão anterior no topo de cada doc; o 3.0 fala em caso, órgão e Fichário |

### M5 — Polimento, Estabilização e Release Candidate

> **Retrato de 05/11/2026:** 85 abertas. A lista abaixo é a de 18/10 com as correções desta data; as issues novas estão em #206–#212.

- #30 Spritesheet e animação `[G]` *(fechada em 11/11)*
- #31 Efeitos sonoros `[G]` *(fechada em 11/11)*
- #32 Música `[G]` *(fechada em 11/11)*
- #33 Suporte a múltiplas fases `[G]` *(fechada em 05/11)*
- #34 Hi-score persistente `[G]` *(agrupadora)*
- #35 Liberação de recursos `[G]` *(fechada em 05/11)*
- #36 Validação de memória < 100 MB `[G]`
- #37 Testes de regressão `[E]`
- #38 Teste com pessoa externa `[G]` *(excluída em 04/12)*
- #39 Correção de bugs críticos `[E]`
- #40 Documentação técnica final `[E]`
- #41 Revisão do One Sheet/GDD `[E]`
- #42 Build Release `[E]`
- #55 Segunda fase jogável `[G]` *(agrupadora)*
- #65 Identificação única na Fase 1 `[G]` *(fechada; está no M4)*
- #77–#82 Formato, leitura, gravação e validação do hi-score `[E]`
- #83–#91 Estados, multiplicação e integração da Fase 2 — `[G]` #83–#90 · `[E]` #91 *(#83 e #90 fechadas — 11/11 e 05/11)*
- #114–#119 Medição de memória `[G]` *(#114–#116 fechadas em 11/11, #117 em 28/11; #118–#119 abertas)*
- #127–#143 QA, regressão, teste externo e correção de bugs — `[G]` #127 e #134–#138 (#127 e #134 fechadas em 28/11) · `[E]` #128–#133 e #139–#143
- #144–#158 Documentação final e build Release — `[G]` #144–#146 · `[E]` #147–#158
- #159–#161 Instalador `[E]` (fechadas; #162–#170 foram para o M6 em 28/11)
- #185 Sinalizar risco de contato `[G]`
- #195 Voltar ao menu `[E]`
- #197 Exibir Top 10 `[E]`
- #206–#212 Dívidas decididas (D2.2, D2.1, bônus, pulso, RF-07, variantes, textos) — `[G]` #206–#209 e #211 · `[E]` #210 e #212

### M6 — Entrega Final e Apresentação

> **Atualização de 28/11/2026:** as #43, #44, #46 e #47 foram fechadas em 16/11 como duplicatas das tarefas do M5. As filhas delas (#162–#164, máquina limpa, e #165–#170, apresentação) acontecem entre 29/11 e 01/12 e foram movidas para o M6. Entraram quatro issues de entrega, que faltavam.

- #162–#164 Instalador em máquina limpa `[G]` (o instalador passou ao Gustavo no Nanobô 2.0) *(excluídas em 04/12)*
- #165–#170 Roteiro, demonstração, ensaios e contingência da apresentação `[G]` *(excluídas em 04/12)*
- #247 Congelar o build final e publicar a release 1.0.0 `[G]` *(fechada em 04/12)*
- #248 Comprovar os requisitos obrigatórios no build final `[G]`
- #249 Atualizar o README para a versão entregue `[G]`
- #250 Enviar o pacote da entrega final `[G]` *(fechada em 04/12)*

## Regras de escopo

- O **MVP permanece centrado em uma fase**.
- A Fase 1 é o núcleo do MVP e trabalha bactérias e células saudáveis, incluindo Gram-positivas e Gram-negativas.
- A segunda fase é objetivo pós-MVP e integra a entrega final; seu conteúdo previsto envolve vírus, ciclos lítico/lisogênico e multiplicação limitada.
- Uma terceira fase só entra se houver tempo e estabilidade suficientes.
- Hi-score, música, refinamentos visuais e outras melhorias entram depois da estabilidade do núcleo.
- A PoC do M3 cobre o núcleo de investigação. Combate, vida, dano, agentes e colisões pertencem ao M3.5.
- #177 é requisito de planejamento educacional e permanece associado ao M2.
- #178 integra a validação do núcleo educacional do MVP.
- O ensino integrado do M4 é o da Spec [`docs/game-design/ensino-e-aprendizagem.md`](../game-design/ensino-e-aprendizagem.md): briefing, scanner em dois pulsos, módulos A/B, controles por cursor e resumo por objetivo. O tutorial antigo da Fase 1 não volta.
- #179 é melhoria de game feel e não deve deslocar os riscos críticos do núcleo sem decisão explícita da dupla.
- Se o cronograma apertar, simplificar primeiro conteúdo pós-MVP e polimento antes de comprometer scanner, identificação, combate, vida, vitória/derrota e estabilidade.

## Dependências críticas

- Scanner depende da posição do Nanobô e da base de agentes.
- Identificação/decisão depende do scanner e da definição de conteúdo biológico.
- Combate e consequências dependem de entidades, colisões e regras de gameplay.
- Fluxo completo da fase depende do núcleo de gameplay estar estável.
- Menus e estados finais dependem da máquina de estados.
- Segunda fase depende da estabilidade do MVP.
- Release e instalador dependem de build Release e testes de regressão.

## Critério geral de Done

Uma Issue só deve ir para **Done** quando:

1. o critério de aceite da própria Issue estiver comprovado;
2. o teste for reproduzível;
3. o código/documentação estiver versionado;
4. a alteração não quebrar funcionalidades já validadas.

## Histórico

- **07/10/2026** — Kanban reconciliado com os Milestones reais do GitHub. O M3 foi reduzido ao núcleo de investigação; o restante foi movido para o novo **M3.5**. A Issue #12 (vírus) saiu do M3: já estava fechada e o vírus é escopo de Fase 2, conforme `docs/game-design/gdd.md`. T21 foi arquivada porque descrevia uma regra de trabalho do assistente, não uma tarefa do produto.
- **18/10/2026** — Kanban reconferido com o GitHub: M3 encerrado, #65 e #181 fechadas, M3.5 encerrado sem issues abertas. Fechadas após verificação no código: #14, #16, #49, #50, #51, #53, #62–#64, #68, #69 e #73.
- **26/10/2026** — Auditoria completa e execução do caminho crítico do MVP. #18, #26, #66, #67, #178 e #191 fecharam; o fluxo Resultados → Vitória → reinício, a HUD com objetivo e o texto da camada 2 do scanner foram implementados na branch `feat/mvp-fluxo-e-hud` e aguardam revisão. Propostas registradas em `docs/auditoria/execucao-correcoes-2026-10.md`: #58/#103–#107 e #179 para o M5, #184 para *not planned*, consolidação das 80 Issues do M5.
- **03/11/2026** — Auditoria de escopo da Spec de ensino. #58 virou o épico “Ensino integrado da Fase 1” e voltou ao M4 com #103–#107, #129 e #150; a #57 voltou ao M4 com #174 e #176; nasceram #198 (controles por cursor), #199 (HUD e sinais) e #200 (progresso em memória); #179 segue no M5. O M4 fica com 16 abertas e 26 fechadas.
- **03/11/2026 (noite)** — PR #203 mesclado em `master` (`56d47c0`): controles por cursor, módulos A/B, mira e contadores entram no jogo. M4 reconferido no GitHub: **14 abertas e 29 fechadas**; #105, #198 e #200 fecharam. #150 foi apagada e saiu da lista de abertas. Três decisões registradas em `decisoes.md`: o pulso 2 nomeia o grupo (D2), a identificação passa a ser condição de conclusão (D2.1) e o briefing fica no M4.
- **03/11/2026 (noite, depois da auditoria)** — decisões de dificuldade, coloração e armas registradas em `decisoes.md`: camada 1 com coloração e nome, armas Ruptura/Dissolução com cor neutra, disco cinza até a camada 1 e anel depois, variação de sprites, espécies revistas. #104 e #199 foram reescritas com os novos títulos acima; os documentos vivos foram varridos na mesma data.
- **04/11/2026** — snapshot do build de 04/11: briefing em toda partida, scanner com coloração/grupo/origem da leitura, armas Ruptura/Dissolução no menu, no HUD e no feedback, e o painel `o que a partida mostrou` nos resultados. #103, #104, #106, #174, #199 e #202 estão no código e aguardam revisão/fechamento; o QA da rodada está em `qa-mvp.md` §10.
