// textos das conversas e das falas (contrato do 3.0, 29/11): so dados, sem
// desenho. textos da Task 14, na voz da Dra. Helena, do Nanobo e do paciente;
// o paciente so fala na abertura do caso e na alta (spec §9.2).
#include "dialogue.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

// abertura dos casos: o paciente conta o que sente e a medica explica
static const DialogueLine abertura_leo_lines[] =
{
    { SPEAKER_PATIENT, "Doutora, eu estou com febre alta desde ontem e não melhora." },
    { SPEAKER_DOCTOR, "Léo, 16 anos. O sangue dele está com uma infecção bacteriana." },
    { SPEAKER_DOCTOR, "Nanobô, você começa pelo sangue do Léo. Pronto?" },
    { SPEAKER_NANOBO, "Sistema ligado! Vou anotar tudo o que aprender, até os erros." }
};

static const DialogueLine abertura_malaria_lines[] =
{
    { SPEAKER_PATIENT, "Doutora, a febre volta em dias alternados e eu sinto frio." },
    { SPEAKER_DOCTOR, "Ana Beatriz, 15 anos, de uma comunidade ribeirinha do Amazonas." },
    { SPEAKER_DOCTOR, "A malária vem da picada da fêmea do Anopheles, não do contato." },
    { SPEAKER_NANOBO, "No fígado podem dormir hipnozoítos do P. vivax. Vou procurar!" }
};

static const DialogueLine abertura_chagas_lines[] =
{
    { SPEAKER_PATIENT, "Doutora, eu tenho febre desde a semana passada e não melhora." },
    { SPEAKER_DOCTOR, "João Pedro, 17 anos, do interior do Pará. Ele tomou açaí da feira." },
    { SPEAKER_DOCTOR, "O barbeiro transmite o parasita pelas fezes, não pela picada." },
    { SPEAKER_NANOBO, "Anotado: procurar tripomastigotas no sangue e ninhos no coração." }
};

static const DialogueLine abertura_tb_lines[] =
{
    { SPEAKER_PATIENT, "Doutora, eu tosso há semanas e perdi peso. Meu pai teve TB." },
    { SPEAKER_DOCTOR, "Gabriel, 18 anos, de São Paulo. O contato foi dentro de casa." },
    { SPEAKER_DOCTOR, "A TB passa por aerossóis; o tratamento dura 6 meses ou mais." },
    { SPEAKER_NANOBO, "O Gram falha aqui: preciso da coloração de Ziehl-Neelsen." }
};

// entrada de cada orgao: ate 4 falas
static const DialogueLine entrada_leo_sangue_lines[] =
{
    { SPEAKER_DOCTOR, "As bactérias estão no sangue do Léo." },
    { SPEAKER_DOCTOR, "Leia a forma e o Gram antes de escolher a arma." },
    { SPEAKER_DOCTOR, "A sala se fecha quando há ameaça: contenha a infecção para abrir." },
    { SPEAKER_NANOBO, "Vou anotar cada espécie que encontrar. Primeiro, o sangue!" }
};

static const DialogueLine entrada_leo_vias_lines[] =
{
    { SPEAKER_DOCTOR, "O Léo pegou o VSR. Ele infecta as células que forram os brônquios." },
    { SPEAKER_DOCTOR, "Vírus livre: Neutralização. Célula infectada: Ataque T, após ler." },
    { SPEAKER_NANOBO, "Antibiótico não age em vírus. Anotei isso no meu fichário!" }
};

static const DialogueLine entrada_leo_pulmao_lines[] =
{
    { SPEAKER_DOCTOR, "Os esporos do Aspergillus chegaram ao pulmão do Léo." },
    { SPEAKER_DOCTOR, "Muita gente inala esporos sem adoecer; a defesa do Léo está fraca." },
    { SPEAKER_NANOBO, "Fungo tem núcleo e quitina: antibiótico de bactéria não tem alvo." }
};

static const DialogueLine entrada_leo_intestino_lines[] =
{
    { SPEAKER_DOCTOR, "O antibiótico mexeu com a microbiota do intestino do Léo." },
    { SPEAKER_DOCTOR, "A microbiota é aliada e compete por espaço com o C. difficile." },
    { SPEAKER_NANOBO, "Sem aliados, o esporo germina. Vou proteger a microbiota!" }
};

static const DialogueLine entrada_malaria_lines[] =
{
    { SPEAKER_DOCTOR, "Fígado e sangue. Os hipnozoítos dormem no fígado." },
    { SPEAKER_DOCTOR, "No sangue, os esquizontes estouram as hemácias em ciclo." },
    { SPEAKER_NANOBO, "A febre vem em ondas porque os estouros são sincronizados." }
};

static const DialogueLine entrada_chagas_lines[] =
{
    { SPEAKER_DOCTOR, "No sangue, os tripomastigotas nadam e não se dividem." },
    { SPEAKER_DOCTOR, "No músculo do coração, os ninhos de amastigotas se multiplicam." },
    { SPEAKER_NANOBO, "O Tripanocida age no sangue; o Ataque T, no ninho." }
};

static const DialogueLine entrada_tb_lines[] =
{
    { SPEAKER_DOCTOR, "A micobactéria tem parede cerosa: o Gram fica inconclusivo." },
    { SPEAKER_DOCTOR, "Na sala 2 há uma coloração de Ziehl-Neelsen. Procure a estação." },
    { SPEAKER_NANOBO, "BAAR: álcool-ácido-resistente. Anotei o nome e a cor." }
};

// segundo orgao dos casos 2 a 4 (02/12): a biologia de cada um no spec §1.3
static const DialogueLine entrada_malaria_figado_lines[] =
{
    { SPEAKER_DOCTOR, "Este é o fígado da Ana: os esporozoítos invadiram hepatócitos." },
    { SPEAKER_DOCTOR, "O esquizonte hepático solta merozoítos em vesículas, os merossomos." },
    { SPEAKER_NANOBO, "A Cura radical age nas formas do fígado. Vou anotar!" }
};

static const DialogueLine entrada_chagas_entrada_lines[] =
{
    { SPEAKER_DOCTOR, "Estamos na pele, na porta de entrada do T. cruzi." },
    { SPEAKER_DOCTOR, "No local se forma o chagoma; na pálpebra, o sinal de Romaña." },
    { SPEAKER_NANOBO, "O benznidazol, o Tripanocida, vale mais na fase aguda." }
};

static const DialogueLine entrada_tb_linfonodo_lines[] =
{
    { SPEAKER_DOCTOR, "O bacilo chegou ao linfonodo hilar dentro de macrófagos." },
    { SPEAKER_DOCTOR, "O complexo de Ghon é o foco do pulmão mais este linfonodo." },
    { SPEAKER_NANOBO, "A necrose caseosa e a cápsula fibrosa pedem o mesmo esquema." }
};

// item de cada orgao: ate 3 falas, e toda arma e regra do jogo inspirada em algo
static const DialogueLine item_leo_sangue_lines[] =
{
    { SPEAKER_NANOBO, "Achei um bisturi! Regra do jogo: corta fibrina e hifas." },
    { SPEAKER_DOCTOR, "Inspirado na cirurgia: às vezes a válvula precisa de reparo." },
    { SPEAKER_DOCTOR, "Não é antibiótico: use o bisturi na armadura da vegetação." }
};

static const DialogueLine item_leo_vias_lines[] =
{
    { SPEAKER_NANOBO, "Ataque T liberado! Regra do jogo: destrói a célula infectada." },
    { SPEAKER_DOCTOR, "Inspirado no linfócito T, que elimina células infectadas." },
    { SPEAKER_DOCTOR, "Custa vitais do Léo: leia a célula antes de usar." }
};

static const DialogueLine item_leo_pulmao_lines[] =
{
    { SPEAKER_NANOBO, "Perfuração liberada! Regra do jogo: fura a membrana do fungo." },
    { SPEAKER_DOCTOR, "Inspirada na anfotericina B: ela abre poros no fungo." },
    { SPEAKER_DOCTOR, "O remédio real também pode fazer mal ao paciente." }
};

static const DialogueLine item_leo_intestino_lines[] =
{
    { SPEAKER_NANOBO, "Espectro estreito! Regra do jogo: poupa a microbiota aliada." },
    { SPEAKER_DOCTOR, "Inspirado nos antibióticos de espectro estreito." },
    { SPEAKER_DOCTOR, "Na vida real, o espectro é do remédio, não uma regra fixa." }
};

static const DialogueLine item_malaria_figado_lines[] =
{
    { SPEAKER_NANOBO, "Cura radical! Regra do jogo: atinge o hipnozoíto no fígado." },
    { SPEAKER_DOCTOR, "Inspirada no tratamento da fase hepática da malária." },
    { SPEAKER_DOCTOR, "Sem ela, o hipnozoíto dorme e a doença pode voltar." }
};

// resultado do exame de G6PD no figado da malaria (02/12)
static const DialogueLine g6pd_malaria_lines[] =
{
    { SPEAKER_DOCTOR, "G6PD normal: a primaquina é segura para a Ana." }
};

// ponte de plasmideo no intestino do Leo (03/12): a primeira entrada na sala
// explica a conjugacao antes do pilus contar
static const DialogueLine sala_plasmideo_lines[] =
{
    { SPEAKER_DOCTOR, "A bactéria de onde saem as linhas carrega um plasmídeo." },
    { SPEAKER_DOCTOR, "É um anel de DNA extra, com um gene que resiste ao antibiótico." },
    { SPEAKER_NANOBO, "E o pilus é a ponte que copia esse DNA para as vizinhas!" },
    { SPEAKER_DOCTOR, "Em 15 s elas resistem: corte o pilus ou elimine a doadora." },
    { SPEAKER_NANOBO, "O Bisturi está na roda, no Tab. Anotei o plasmídeo no fichário." }
};

static const DialogueLine item_chagas_entrada_lines[] =
{
    { SPEAKER_NANOBO, "Regra do jogo: o Ataque T destrói a célula com amastigotas." },
    { SPEAKER_DOCTOR, "Custa vitais: o ninho fica no músculo do coração." }
};

static const DialogueLine item_tb_linfonodo_lines[] =
{
    { SPEAKER_NANOBO, "A coloração de Ziehl-Neelsen! Ela libera o Tratamento combinado." },
    { SPEAKER_DOCTOR, "Calor e carbolfucsina: as BAAR ficam vermelhas, o resto azul." },
    { SPEAKER_DOCTOR, "Na parede cerosa, use a coloração de Ziehl-Neelsen." }
};

// chefe de cada orgao: ate 3 falas no inicio e 3 no fim
static const DialogueLine chefe_leo_sangue_inicio_lines[] =
{
    { SPEAKER_DOCTOR, "Vegetação: plaquetas e fibrina em volta de S. aureus." },
    { SPEAKER_DOCTOR, "Corte a armadura com o Bisturi e trate o núcleo em biofilme." },
    { SPEAKER_NANOBO, "Ela solta cocos e êmbolos fogem pela corrente. Intercepte!" }
};

static const DialogueLine chefe_leo_sangue_fim_lines[] =
{
    { SPEAKER_NANOBO, "Válvula livre! Anotei: a vegetação nasce do endotélio ferido." },
    { SPEAKER_DOCTOR, "Bom trabalho. O corpo tentou reparar a válvula e criou abrigo." },
    { SPEAKER_DOCTOR, "O sangue está tratado. O próximo órgão espera." }
};

static const DialogueLine chefe_leo_vias_inicio_lines[] =
{
    { SPEAKER_DOCTOR, "Sincício: o VSR fundiu as células numa só, com vários núcleos." },
    { SPEAKER_DOCTOR, "Os núcleos são o ponto fraco. Use o Ataque T neles." },
    { SPEAKER_NANOBO, "E neutralize os vírus livres antes que infectem as vizinhas!" }
};

static const DialogueLine chefe_leo_vias_fim_lines[] =
{
    { SPEAKER_NANOBO, "O sincício caiu! Anotei: a proteína do VSR funde as células." },
    { SPEAKER_DOCTOR, "O brônquio está limpo. O Léo ainda está com a defesa baixa." },
    { SPEAKER_DOCTOR, "Cuidado: os esporos aproveitam a defesa fraca." }
};

static const DialogueLine chefe_leo_pulmao_inicio_lines[] =
{
    { SPEAKER_DOCTOR, "A colônia invasiva do Aspergillus: as hifas correm para o vaso." },
    { SPEAKER_DOCTOR, "Corte as amarras com o Bisturi e fure o núcleo com a Perfuração." },
    { SPEAKER_NANOBO, "Leques de esporos vêm aí! Não deixe a hifa alcançar o vaso." }
};

static const DialogueLine chefe_leo_pulmao_fim_lines[] =
{
    { SPEAKER_NANOBO, "Colônia contida! Anotei: o risco vem da defesa fraca." },
    { SPEAKER_DOCTOR, "O pulmão está limpo. Mas o antibiótico mexeu no intestino." },
    { SPEAKER_DOCTOR, "A microbiota do Léo caiu. O C. difficile vai aproveitar." }
};

static const DialogueLine chefe_leo_intestino_inicio_lines[] =
{
    { SPEAKER_DOCTOR, "Pseudomembrana: fibrina, células mortas e leucócitos." },
    { SPEAKER_DOCTOR, "As toxinas ferem o epitélio. Esporos acordam sem aliados." },
    { SPEAKER_NANOBO, "O Espectro estreito acerta o C. difficile e poupa a microbiota!" }
};

static const DialogueLine chefe_leo_intestino_fim_lines[] =
{
    { SPEAKER_NANOBO, "Desfeita! Anotei: o C. difficile já vivia no intestino." },
    { SPEAKER_DOCTOR, "Comensal: cresce demais quando o antibiótico derruba a microbiota." },
    { SPEAKER_DOCTOR, "A microbiota volta aos poucos. O Léo está estável." }
};

static const DialogueLine chefe_malaria_inicio_lines[] =
{
    { SPEAKER_DOCTOR, "O esquizonte estoura as hemácias em ondas sincronizadas." },
    { SPEAKER_DOCTOR, "Proteja as hemácias e ataque o esquizonte com o Esquizonticida." },
    { SPEAKER_NANOBO, "Se sobrou hipnozoíto no fígado, ele volta como recaída!" }
};

static const DialogueLine chefe_malaria_fim_lines[] =
{
    { SPEAKER_NANOBO, "Ciclo parado! A febre vinha do estouro sincronizado." },
    { SPEAKER_DOCTOR, "Boa. Verifique o fígado: nenhum hipnozoíto pode ficar." },
    { SPEAKER_NANOBO, "Cura radical feita. Sem recaída desta vez!" }
};

static const DialogueLine chefe_chagas_inicio_lines[] =
{
    { SPEAKER_DOCTOR, "O ninho de amastigotas pulsa no ritmo do coração." },
    { SPEAKER_DOCTOR, "O Tripanocida age no sangue; o Ataque T, no ninho." },
    { SPEAKER_NANOBO, "No jogo, a luta longa vira fase crônica e o remédio vale menos." }
};

static const DialogueLine chefe_chagas_fim_lines[] =
{
    { SPEAKER_NANOBO, "Ninho eliminado! O tripomastigota do sangue não se divide." },
    { SPEAKER_DOCTOR, "O coração do João Pedro aguentou. O tratamento segue." },
    { SPEAKER_DOCTOR, "E o açaí só depois do branqueamento. Anote isso." }
};

static const DialogueLine chefe_tb_inicio_lines[] =
{
    { SPEAKER_DOCTOR, "O granuloma: uma muralha de macrófagos em volta do bacilo." },
    { SPEAKER_DOCTOR, "É defesa do corpo, não inimigo. Descubra quem carrega bacilo." },
    { SPEAKER_NANOBO, "Não atirar nos macrófagos saudáveis! Anotei." }
};

static const DialogueLine chefe_tb_fim_lines[] =
{
    { SPEAKER_NANOBO, "O núcleo caiu! Anotei: o granuloma é defesa, não inimigo." },
    { SPEAKER_DOCTOR, "O tratamento combinado venceu, mas não pode parar." },
    { SPEAKER_DOCTOR, "Seis meses no mínimo. Parar no meio seleciona resistentes." }
};

// segundo orgao dos casos 2 a 4 (spec de conteudo de 01/12, §2)
static const DialogueLine chefe_malaria_figado_inicio_lines[] =
{
    { SPEAKER_DOCTOR, "O merossomo leva merozoítos do hepatócito ao sinusoide." },
    { SPEAKER_DOCTOR, "Ele brota a cada 7 s: só com a membrana aberta as armas agem." },
    { SPEAKER_NANOBO, "Cura radical na membrana aberta; o Esquizonticida vale metade." }
};

static const DialogueLine chefe_malaria_figado_fim_lines[] =
{
    { SPEAKER_NANOBO, "O merossomo caiu! Os merozoítos pararam de ir ao sangue." },
    { SPEAKER_DOCTOR, "Boa: o fígado era o reservatório. Nenhum hipnozoíto pode ficar." },
    { SPEAKER_DOCTOR, "A Cura radical age justamente nas formas hepáticas." }
};

static const DialogueLine chefe_chagas_entrada_inicio_lines[] =
{
    { SPEAKER_DOCTOR, "O chagoma é o nódulo onde o parasita entrou pela pele." },
    { SPEAKER_DOCTOR, "Cada nódulo pede leitura e Ataque T; o núcleo, o Tripanocida." },
    { SPEAKER_NANOBO, "E o anel inflamado fere a cada 5 s. Vou ficar longe!" }
};

static const DialogueLine chefe_chagas_entrada_fim_lines[] =
{
    { SPEAKER_NANOBO, "Chagoma contido! As amastigotas do nódulo caíram." },
    { SPEAKER_DOCTOR, "Na pálpebra, esse inchaço é o sinal de Romaña." },
    { SPEAKER_DOCTOR, "O benznidazol é melhor na fase aguda. Tratar agora é a chave." }
};

static const DialogueLine chefe_tb_linfonodo_inicio_lines[] =
{
    { SPEAKER_DOCTOR, "O linfonodo drena o foco do pulmão: é o complexo de Ghon." },
    { SPEAKER_DOCTOR, "A cápsula fibrosa só cai com o Combinado, dose a dose." },
    { SPEAKER_NANOBO, "Sem pausa longa, senão a cápsula regenera. Anotei!" }
};

static const DialogueLine chefe_tb_linfonodo_fim_lines[] =
{
    { SPEAKER_NANOBO, "Linfonodo contido! O complexo de Ghon ficou sem o dreno." },
    { SPEAKER_DOCTOR, "Necrose caseosa é o que a cápsula guardava por dentro." },
    { SPEAKER_DOCTOR, "O mesmo esquema combinado, com adesão até o fim." }
};

// cena no hospital entre os orgaos: 2 a 3 falas nos resultados
static const DialogueLine hospital_leo_sangue_lines[] =
{
    { SPEAKER_DOCTOR, "A infecção no sangue cedeu. Léo está estável." },
    { SPEAKER_NANOBO, "Anotei: a válvula foi atacada e o corpo tentou reparar." },
    { SPEAKER_DOCTOR, "Agora, vias aéreas ou pulmão? Você escolhe." }
};

static const DialogueLine hospital_leo_vias_lines[] =
{
    { SPEAKER_DOCTOR, "VSR contido. Léo respira melhor, mas a defesa segue baixa." },
    { SPEAKER_NANOBO, "O próximo órgão espera. Vou continuar anotando." }
};

static const DialogueLine hospital_leo_pulmao_lines[] =
{
    { SPEAKER_DOCTOR, "O pulmão respondeu. A defesa do Léo continua fraca." },
    { SPEAKER_NANOBO, "O antibiótico do sangue mexeu na microbiota do intestino." },
    { SPEAKER_DOCTOR, "A microbiota caiu. O C. difficile pode aproveitar." }
};

static const DialogueLine hospital_leo_intestino_lines[] =
{
    { SPEAKER_DOCTOR, "A pseudomembrana saiu e a microbiota começa a voltar." },
    { SPEAKER_NANOBO, "Levei sustos, mas anotei tudo. O Léo está melhor!" }
};

static const DialogueLine hospital_malaria_lines[] =
{
    { SPEAKER_DOCTOR, "A febre cedeu com o Esquizonticida. A Ana está estável." },
    { SPEAKER_NANOBO, "Fígado sem hipnozoíto e sangue sem esquizonte. Anotado!" }
};

static const DialogueLine hospital_chagas_lines[] =
{
    { SPEAKER_DOCTOR, "O coração está estável; o ninho caiu com o Ataque T." },
    { SPEAKER_NANOBO, "Ninho eliminado e sangue limpo. Ele pode ir para casa." }
};

static const DialogueLine hospital_tb_lines[] =
{
    { SPEAKER_DOCTOR, "O Gabriel respondeu ao Tratamento combinado." },
    { SPEAKER_DOCTOR, "Mas ele não pode parar: são seis meses, no mínimo." },
    { SPEAKER_NANOBO, "O granuloma era defesa. Anotei isso com cuidado." }
};

// as nove anotacoes antigas, na voz do Nanobo e sem citar o paciente
static const DialogueLine anotacao_1_lines[] =
{
    { SPEAKER_NANOBO, "Li uma bactéria até o fim. A forma não basta:" },
    { SPEAKER_NANOBO, "existe coco Gram+ e coco Gram-. Quem mostra o grupo" },
    { SPEAKER_NANOBO, "é a coloração de Gram, um corante de laboratório." },
    { SPEAKER_NANOBO, "Parede grossa segura o roxo; parede fina perde e fica rosa." }
};

static const DialogueLine anotacao_2_lines[] =
{
    { SPEAKER_NANOBO, "Anotado: uma bactéria pode resistir ao antibiótico." },
    { SPEAKER_NANOBO, "Na vida real, o tratamento mal feito seleciona as resistentes." }
};

static const DialogueLine anotacao_3_lines[] =
{
    { SPEAKER_NANOBO, "Aquele bacilo veio atrás de mim. Ele tem flagelo:" },
    { SPEAKER_NANOBO, "um chicote que gira e o faz nadar." },
    { SPEAKER_NANOBO, "No jogo, o coco não nada: gruda no tecido." },
    { SPEAKER_NANOBO, "Na natureza há exceções; aqui, todo bacilo nada." }
};

static const DialogueLine anotacao_4_lines[] =
{
    { SPEAKER_NANOBO, "Fiquei preso numa gosma: o biofilme." },
    { SPEAKER_NANOBO, "Bactérias grudadas fazem uma camada pegajosa." },
    { SPEAKER_NANOBO, "Dentro dela o antibiótico entra devagar e age menos." },
    { SPEAKER_NANOBO, "Regra do jogo: no biofilme a bactéria pede uma dose a mais." }
};

static const DialogueLine anotacao_5_lines[] =
{
    { SPEAKER_NANOBO, "Ai! Aquela nuvem veio de uma Gram- eliminada." },
    { SPEAKER_NANOBO, "A membrana externa dela guarda uma toxina." },
    { SPEAKER_NANOBO, "Ela causa inflamação e febre no corpo." },
    { SPEAKER_NANOBO, "Inflamação é defesa do corpo, não inimiga. Melhor sair da nuvem!" }
};

static const DialogueLine anotacao_6_lines[] =
{
    { SPEAKER_NANOBO, "Um vírus. Ele não é célula: sem parede nem ribossomos próprios." },
    { SPEAKER_NANOBO, "Só se multiplica dentro de uma célula, usando os ribossomos dela." },
    { SPEAKER_NANOBO, "Antibiótico não age nele: não trata gripe nem resfriado." },
    { SPEAKER_NANOBO, "A Neutralização leva anticorpos que prendem o vírus livre." }
};

static const DialogueLine anotacao_7_lines[] =
{
    { SPEAKER_NANOBO, "Alguns vírus ficam latentes, como o da catapora nos nervos." },
    { SPEAKER_NANOBO, "O VSR se multiplica dentro da célula antes de rompê-la." },
    { SPEAKER_NANOBO, "É isso que o tempo no jogo representa: a multiplicação." },
    { SPEAKER_NANOBO, "O Ataque T destrói a célula infectada antes que ela se rompa." }
};

static const DialogueLine anotacao_8_lines[] =
{
    { SPEAKER_NANOBO, "Estes esporos são de Aspergillus, um bolor comum no ar." },
    { SPEAKER_NANOBO, "A maioria das pessoas respira esporos e não adoece." },
    { SPEAKER_NANOBO, "O risco vem da defesa fraca, não de respirar mais esporos." },
    { SPEAKER_NANOBO, "Regra do jogo: defesa fraca aparece como mais esporos no chão." }
};

static const DialogueLine anotacao_9_lines[] =
{
    { SPEAKER_NANOBO, "Um fungo. Ele tem núcleo, como as células do corpo." },
    { SPEAKER_NANOBO, "A parede dele é de quitina: antibiótico de bactéria não tem alvo." },
    { SPEAKER_NANOBO, "A membrana tem ergosterol; a nossa tem colesterol." },
    { SPEAKER_NANOBO, "A Perfuração se inspira na anfotericina B e abre poros." }
};

// fim de caso: o paciente fala na alta; no game over, so a medica e o Nanobo
static const DialogueLine alta_leo_lines[] =
{
    { SPEAKER_PATIENT, "Doutora, eu vou para casa? A febre passou!" },
    { SPEAKER_DOCTOR, "Ainda não: o antibiótico continua no hospital por semanas." },
    { SPEAKER_NANOBO, "Levo o fichário cheio de anotações. Obrigado, Léo!" }
};

static const DialogueLine alta_malaria_lines[] =
{
    { SPEAKER_PATIENT, "Vou tomar o remédio até o fim, doutora. A malária pode voltar?" },
    { SPEAKER_DOCTOR, "Pode, se o hipnozoíto ficar. Por isso a Cura radical é importante." },
    { SPEAKER_DOCTOR, "Em casa, use mosquiteiro e repelente. O mosquito é o Anopheles." },
    { SPEAKER_NANOBO, "E o meu fichário ganhou uma página nova sobre o P. vivax!" }
};

static const DialogueLine alta_chagas_lines[] =
{
    { SPEAKER_PATIENT, "Doutora, vou tomar o benznidazol até o fim?" },
    { SPEAKER_DOCTOR, "Sim, até o fim. O tratamento é melhor na fase aguda." },
    { SPEAKER_DOCTOR, "Açaí só depois do branqueamento. O barbeiro transmite pelas fezes." },
    { SPEAKER_NANOBO, "O coração do João Pedro aguentou. Anotado!" }
};

static const DialogueLine alta_tb_lines[] =
{
    { SPEAKER_PATIENT, "Seis meses de remédio? Vou até o fim." },
    { SPEAKER_DOCTOR, "No SUS o tratamento é gratuito. Não pare quando melhorar." },
    { SPEAKER_DOCTOR, "A BCG é dada ao nascer." },
    { SPEAKER_NANOBO, "O granuloma era defesa do corpo. Esta eu não vou esquecer!" }
};

static const DialogueLine gameover_leo_lines[] =
{
    { SPEAKER_DOCTOR, "O Léo caiu demais: a equipe retirou o Nanobô." },
    { SPEAKER_NANOBO, "Anotei os meus erros. Vamos tentar de novo?" }
};

static const DialogueLine gameover_malaria_lines[] =
{
    { SPEAKER_DOCTOR, "A Ana está grave. A equipe retirou o Nanobô do corpo." },
    { SPEAKER_NANOBO, "A malária venceu esta rodada. Anotei os erros." }
};

static const DialogueLine gameover_chagas_lines[] =
{
    { SPEAKER_DOCTOR, "O João Pedro piorou: retiramos o Nanobô." },
    { SPEAKER_NANOBO, "Não consegui. Vou anotar o que errei e voltar." }
};

static const DialogueLine gameover_tb_lines[] =
{
    { SPEAKER_DOCTOR, "O Gabriel precisou de cuidados intensivos. Retiramos o Nanobô." },
    { SPEAKER_NANOBO, "A TB resistiu. Anotei cada erro para a próxima." }
};

static const Conversation conversations[] =
{
#define CONVERSATION_ROW(name) \
    { #name, (int)(sizeof(name##_lines) / sizeof(name##_lines[0])), name##_lines },
    CONVERSATION_ROW(abertura_leo)
    CONVERSATION_ROW(abertura_malaria)
    CONVERSATION_ROW(abertura_chagas)
    CONVERSATION_ROW(abertura_tb)
    CONVERSATION_ROW(entrada_leo_sangue)
    CONVERSATION_ROW(entrada_leo_vias)
    CONVERSATION_ROW(entrada_leo_pulmao)
    CONVERSATION_ROW(entrada_leo_intestino)
    CONVERSATION_ROW(entrada_malaria)
    CONVERSATION_ROW(entrada_chagas)
    CONVERSATION_ROW(entrada_tb)
    CONVERSATION_ROW(entrada_malaria_figado)
    CONVERSATION_ROW(entrada_chagas_entrada)
    CONVERSATION_ROW(entrada_tb_linfonodo)
    CONVERSATION_ROW(item_leo_sangue)
    CONVERSATION_ROW(item_leo_vias)
    CONVERSATION_ROW(item_leo_pulmao)
    CONVERSATION_ROW(item_leo_intestino)
    CONVERSATION_ROW(item_malaria_figado)
    CONVERSATION_ROW(item_chagas_entrada)
    CONVERSATION_ROW(item_tb_linfonodo)
    CONVERSATION_ROW(g6pd_malaria)
    CONVERSATION_ROW(sala_plasmideo)
    CONVERSATION_ROW(chefe_leo_sangue_inicio)
    CONVERSATION_ROW(chefe_leo_sangue_fim)
    CONVERSATION_ROW(chefe_leo_vias_inicio)
    CONVERSATION_ROW(chefe_leo_vias_fim)
    CONVERSATION_ROW(chefe_leo_pulmao_inicio)
    CONVERSATION_ROW(chefe_leo_pulmao_fim)
    CONVERSATION_ROW(chefe_leo_intestino_inicio)
    CONVERSATION_ROW(chefe_leo_intestino_fim)
    CONVERSATION_ROW(chefe_malaria_inicio)
    CONVERSATION_ROW(chefe_malaria_fim)
    CONVERSATION_ROW(chefe_chagas_inicio)
    CONVERSATION_ROW(chefe_chagas_fim)
    CONVERSATION_ROW(chefe_tb_inicio)
    CONVERSATION_ROW(chefe_tb_fim)
    CONVERSATION_ROW(chefe_malaria_figado_inicio)
    CONVERSATION_ROW(chefe_malaria_figado_fim)
    CONVERSATION_ROW(chefe_chagas_entrada_inicio)
    CONVERSATION_ROW(chefe_chagas_entrada_fim)
    CONVERSATION_ROW(chefe_tb_linfonodo_inicio)
    CONVERSATION_ROW(chefe_tb_linfonodo_fim)
    CONVERSATION_ROW(hospital_leo_sangue)
    CONVERSATION_ROW(hospital_leo_vias)
    CONVERSATION_ROW(hospital_leo_pulmao)
    CONVERSATION_ROW(hospital_leo_intestino)
    CONVERSATION_ROW(hospital_malaria)
    CONVERSATION_ROW(hospital_chagas)
    CONVERSATION_ROW(hospital_tb)
    CONVERSATION_ROW(anotacao_1)
    CONVERSATION_ROW(anotacao_2)
    CONVERSATION_ROW(anotacao_3)
    CONVERSATION_ROW(anotacao_4)
    CONVERSATION_ROW(anotacao_5)
    CONVERSATION_ROW(anotacao_6)
    CONVERSATION_ROW(anotacao_7)
    CONVERSATION_ROW(anotacao_8)
    CONVERSATION_ROW(anotacao_9)
    CONVERSATION_ROW(alta_leo)
    CONVERSATION_ROW(alta_malaria)
    CONVERSATION_ROW(alta_chagas)
    CONVERSATION_ROW(alta_tb)
    CONVERSATION_ROW(gameover_leo)
    CONVERSATION_ROW(gameover_malaria)
    CONVERSATION_ROW(gameover_chagas)
    CONVERSATION_ROW(gameover_tb)
#undef CONVERSATION_ROW
};

// duas variantes por fala; BARK_NONE fica sem texto
#define BARK_VARIANTS 2
static const char* const bark_texts[BARK_COUNT][BARK_VARIANTS] =
{
    [BARK_WRONG_WEAPON] = { "arma errada: leia o alvo antes de atirar",
                            "essa arma não age aqui: confira a leitura" },
    [BARK_LOW_VITALS] = { "vitais baixos: evite ferir células",
                          "a barra do coração está no fim: cuidado" },
    [BARK_ENDOTOXIN] = { "nuvem de endotoxina: saia dela!",
                         "a toxina da Gram- está no ar: saia da nuvem" },
    [BARK_ROOM_LOCKED] = { "a sala se fechou: contenha a infecção",
                           "portas travadas: elimine as ameaças" },
    [BARK_ROOM_CLEARED] = { "sala contida: a passagem abriu",
                            "limpo! As portas abriram" },
    [BARK_BIOFILM] = { "biofilme: a bactéria pede uma dose a mais",
                       "a gosma protege: mais uma dose" },
    [BARK_NO_EFFECT] = { "sem efeito: esse alvo não é bactéria",
                         "não funcionou: confira o que é o alvo" },
    [BARK_ITEM] = { "item do órgão: peguei!",
                    "achei o item deste órgão" },
    [BARK_BOSS_PHASE] = { "o chefe mudou de fase!",
                          "atenção: nova fase do chefe" },
    [BARK_ALLY_HIT] = { "feri um aliado: -15 vitais",
                        "a microbiota é aliada: não atirar nela" },
    [BARK_HYPNOZOITE_LEFT] = { "sobrou hipnozoíto: a malária pode voltar",
                               "deixei um hipnozoíto dormindo no fígado" },
    [BARK_CHRONIC] = { "fase crônica: o remédio vale menos",
                       "no jogo, a fase virou crônica" },
    [BARK_TB_STOPPED] = { "parei o tratamento: o bacilo se recupera!",
                          "dose atrasada: a TB ganhou tempo" },
    [BARK_COMBO] = { "combo: leitura certa!",
                     "sequência certa: combo subindo" },
    [BARK_CARD] = { "anotação nova: leio quando a sala acalmar",
                    "guardei uma anotação para depois da luta" }
};

// nome curto do caso e do orgao para o titulo do fichario
static const char* case_title(const char* key)
{
    if (key == NULL)
    {
        return "";
    }

    if (strcmp(key, "leo") == 0)
    {
        return "Léo";
    }

    if (strcmp(key, "malaria") == 0)
    {
        return "Malária";
    }

    if (strcmp(key, "chagas") == 0)
    {
        return "Chagas";
    }

    if (strcmp(key, "tb") == 0)
    {
        return "TB";
    }

    return key;
}

static const char* organ_title(const char* key)
{
    if (key == NULL)
    {
        return "";
    }

    if (strcmp(key, "leo_sangue") == 0)
    {
        return "sangue";
    }

    if (strcmp(key, "leo_vias") == 0)
    {
        return "vias aéreas";
    }

    if (strcmp(key, "leo_pulmao") == 0)
    {
        return "pulmão";
    }

    if (strcmp(key, "leo_intestino") == 0)
    {
        return "intestino";
    }

    if (strcmp(key, "malaria") == 0)
    {
        return "sangue";
    }

    if (strcmp(key, "malaria_figado") == 0)
    {
        return "fígado";
    }

    if (strcmp(key, "chagas") == 0)
    {
        return "coração";
    }

    if (strcmp(key, "chagas_entrada") == 0)
    {
        return "porta de entrada";
    }

    if (strcmp(key, "tb") == 0)
    {
        return "pulmão";
    }

    if (strcmp(key, "tb_linfonodo") == 0)
    {
        return "linfonodo";
    }

    return key;
}

// nome do chefe que o jogador ve no titulo da conversa, pela chave do orgao
static const char* boss_title(const char* key)
{
    if (key == NULL)
    {
        return NULL;
    }

    if (strcmp(key, "leo_sangue") == 0)
    {
        return "Endocardite";
    }

    if (strcmp(key, "leo_vias") == 0)
    {
        return "Sincício";
    }

    if (strcmp(key, "leo_pulmao") == 0)
    {
        return "Aspergillus";
    }

    if (strcmp(key, "leo_intestino") == 0)
    {
        return "Pseudomembrana";
    }

    if (strcmp(key, "malaria") == 0)
    {
        return "Esquizonte";
    }

    if (strcmp(key, "malaria_figado") == 0)
    {
        return "Merossomo";
    }

    if (strcmp(key, "chagas") == 0)
    {
        return "Ninho";
    }

    if (strcmp(key, "chagas_entrada") == 0)
    {
        return "Chagoma";
    }

    if (strcmp(key, "tb") == 0)
    {
        return "Granuloma";
    }

    if (strcmp(key, "tb_linfonodo") == 0)
    {
        return "Linfonodo";
    }

    return NULL;
}

// tema de cada anotacao: o mesmo cabecalho que o card e o diario mostram
static const char* note_title(const char* number)
{
    if (number == NULL)
    {
        return NULL;
    }

    if (strcmp(number, "1") == 0)
    {
        return "Coloração de Gram";
    }

    if (strcmp(number, "2") == 0)
    {
        return "Resistência";
    }

    if (strcmp(number, "3") == 0)
    {
        return "Flagelo";
    }

    if (strcmp(number, "4") == 0)
    {
        return "Biofilme";
    }

    if (strcmp(number, "5") == 0)
    {
        return "Endotoxina";
    }

    if (strcmp(number, "6") == 0)
    {
        return "Vírus não é célula";
    }

    if (strcmp(number, "7") == 0)
    {
        return "Lisogênico e lítico";
    }

    if (strcmp(number, "8") == 0)
    {
        return "Organismo enfraquecido";
    }

    if (strcmp(number, "9") == 0)
    {
        return "Fungo";
    }

    return NULL;
}

// a aba Conversas mostra o titulo, nunca o id cru (02/12): com o nome do
// chefe e o tema da anotacao, nenhuma conversa cai no "Conversa"
const char* conversation_title(const char* id)
{
    static char title[96];

    if (id == NULL || id[0] == '\0')
    {
        return "Conversa";
    }

    if (strncmp(id, "abertura_", 9) == 0)
    {
        snprintf(title, sizeof(title), "Abertura · %s", case_title(id + 9));
    }
    else if (strncmp(id, "entrada_", 8) == 0)
    {
        snprintf(title, sizeof(title), "Entrada · %s", organ_title(id + 8));
    }
    else if (strncmp(id, "item_", 5) == 0)
    {
        snprintf(title, sizeof(title), "Item · %s", organ_title(id + 5));
    }
    else if (strncmp(id, "g6pd_", 5) == 0)
    {
        return "Exame · G6PD";
    }
    else if (strcmp(id, "sala_plasmideo") == 0)
    {
        return "Sala · plasmídeo";
    }
    else if (strncmp(id, "hospital_", 9) == 0)
    {
        const char* key = id + 9;
        bool whole_case = strcmp(key, "malaria") == 0 || strcmp(key, "chagas") == 0
            || strcmp(key, "tb") == 0;

        snprintf(title, sizeof(title), "Hospital · %s",
            whole_case ? case_title(key) : organ_title(key));
    }
    else if (strncmp(id, "chefe_", 6) == 0)
    {
        char organ[40];
        const char* start = id + 6;
        const char* end = strstr(start, "_inicio");
        const char* when = "início";
        const char* boss;

        if (end == NULL)
        {
            end = strstr(start, "_fim");
            when = "fim";
        }

        if (end == NULL)
        {
            snprintf(organ, sizeof(organ), "%s", start);
        }
        else
        {
            size_t n = (size_t)(end - start);

            if (n >= sizeof(organ))
            {
                n = sizeof(organ) - 1;
            }

            memcpy(organ, start, n);
            organ[n] = '\0';
        }

        boss = boss_title(organ);

        if (boss == NULL)
        {
            boss = organ_title(organ);
        }

        snprintf(title, sizeof(title), "Chefe · %s (%s)", boss, when);
    }
    else if (strncmp(id, "anotacao_", 9) == 0)
    {
        const char* theme = note_title(id + 9);

        if (theme == NULL)
        {
            snprintf(title, sizeof(title), "Anotação %s", id + 9);
        }
        else
        {
            snprintf(title, sizeof(title), "Anotação %s · %s", id + 9, theme);
        }
    }
    else if (strncmp(id, "alta_", 5) == 0)
    {
        snprintf(title, sizeof(title), "Alta · %s", case_title(id + 5));
    }
    else if (strncmp(id, "gameover_", 9) == 0)
    {
        snprintf(title, sizeof(title), "Game over · %s", case_title(id + 9));
    }
    else
    {
        snprintf(title, sizeof(title), "Conversa");
    }

    return title;
}

int conversation_line_count(const char* id)
{
    const Conversation* conversation = conversation_find(id);

    return conversation == NULL ? 0 : conversation->count;
}

const char* conversation_line_text(const char* id, int i, int* speaker)
{
    const Conversation* conversation = conversation_find(id);

    if (conversation == NULL || i < 0 || i >= conversation->count)
    {
        return NULL;
    }

    if (speaker != NULL)
    {
        *speaker = (int)conversation->lines[i].speaker;
    }

    return conversation->lines[i].text;
}

const Conversation* conversation_find(const char* id)
{
    int i;

    if (id == NULL)
    {
        return NULL;
    }

    for (i = 0; i < (int)(sizeof(conversations) / sizeof(conversations[0])); i++)
    {
        if (strcmp(conversations[i].id, id) == 0)
        {
            return &conversations[i];
        }
    }

    return NULL;
}

const char* bark_text(BarkId id, int variant)
{
    int variants;

    if (id <= BARK_NONE || id >= BARK_COUNT || variant < 0)
    {
        return NULL;
    }

    variants = (int)(sizeof(bark_texts[id]) / sizeof(bark_texts[id][0]));

    if (variant >= variants)
    {
        return NULL;
    }

    return bark_texts[id][variant];
}
