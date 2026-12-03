#ifndef NANOBO_GAMEPLAY_H
#define NANOBO_GAMEPLAY_H

#include <stdbool.h>

// as regras falam das especies e direcoes do jogo
#include "../entities/entities.h"

// o projeto compila com /std:c11; sem isso o arquivo nao compila de proposito
_Static_assert(__STDC_VERSION__ >= 201112L, "compilar com /std:c11 (ver Nanobo.vcxproj)");

// regras centrais de gameplay ficam declaradas aqui
// (alvo do scanner, camadas, vida, dano, cooldown, pontuacao e fim de fase)

// alcance do scanner em pixels
#define SCAN_RANGE 130

// tolerancia do scan por clique: distancia do cursor ao centro do agente (#198)
#define CURSOR_SCAN_TOLERANCE 24.0f

// faixa do mundo: o pedaco do mundo que a camera mostra, em pixels do mundo;
// nao depende da resolucao da tela, que mora em src/ui/layout.h (27/11).
// multipla de 32, o lado de um tile; a altura cresceu de 256 para 320 com o
// HUD de duas linhas (#243)
#define VIEW_W 640
#define VIEW_H 320

_Static_assert(VIEW_W % 32 == 0, "largura da faixa precisa ser multipla de 32");
_Static_assert(VIEW_H % 32 == 0, "altura da faixa precisa ser multipla de 32");
_Static_assert(WORLD_W % VIEW_W == 0, "mundo precisa ter um numero inteiro de faixas");
// a camera para em [0, WORLD_H - VIEW_H]: basta a faixa caber no mundo (#243)
_Static_assert(WORLD_H >= VIEW_H, "a faixa visivel precisa caber no mundo");
_Static_assert(WORLD_W % 32 == 0 && WORLD_H % 32 == 0, "mundo precisa fechar no tile de 32");

// camadas que o scanner revela antes de identificar o agente
#define MAX_LAYERS 2

// defesa (#17): janela ativa, recarga e forca do empurrao em quem encosta
#define DEFENSE_DURATION 2.0
#define DEFENSE_COOLDOWN 3.0
#define DEFENSE_PUSH_TIME 0.5
#define DEFENSE_PUSH_MULTIPLIER 2.0f

// intervalo entre disparos (#64)
#define ATTACK_COOLDOWN 1.0

// antibiotico errado: nao muda a bacteria, mas trava o disparo por 2 s,
// o custo de chutar a arma; a perseguicao da RF-06 saiu no 2.0 (#215)
#define FIRE_LOCK_TIME 2.0

// alcance do E (03/12): alem do tile do alvo e do tile a frente, vale o alvo a
// ate 1,5 tile (24 px) do centro do Nanobo, olhando para qualquer lado
#define INTERACT_REACH 24.0f

// tratamento em duas doses: depois da 1a, o prazo para a 2a; se ele zera,
// a bacteria fica resistente ao antibiotico que recebeu (#215)
#define INCOMPLETE_TIME 6.0

// pontos perdidos por resistencia criada; a pontuacao nao fica negativa (#215)
#define RESISTANCE_PENALTY 5

// antibiotico de reserva: cargas por fase, que voltam no inicio de cada uma (#216)
#define RESERVE_CHARGES 2

// divisao binaria: cada bacteria viva se divide a cada 12 s, com 3 s de sorteio
// para mais ou para menos, ate o teto de bacterias vivas na fase (#217);
// os 12 s vem da calibracao com os bots, sem drenagem por tempo (#238)
#define DIVISION_TIME 12.0f
#define DIVISION_JITTER 3.0f
#define BACTERIA_CAP 16

// cursor a menos disso do nanobo cai na direcao do facing (#198)
#define AIM_DEAD_ZONE 8.0f

// pontos por ameaca neutralizada, concedidos uma vez por agente (#66)
#define SCORE_PER_THREAT 10

// bonus de identificacao completa ao concluir a fase (#67)
#define IDENTIFICATION_BONUS 15

// quanto tempo a mensagem educacional fica na tela, em segundos (#178)
#define FEEDBACK_TIME 2.5

// tempo de invulnerabilidade depois de levar dano (#11)
#define INVULNERABILITY_TIME 1.0

// IA dos invasores (#235): alerta e perda do alerta, aviso antes do ataque,
// perseguicao e investida do bacilo, deriva e colonizacao do coco
#define ALERT_RANGE 200.0f

// levar tiro acorda tambem os invasores da mesma especie a ate esta distancia
#define SHARED_ALERT_RANGE 160.0f

// calma no comeco de cada fase: ninguem entra em alerta antes disso, para o
// jogador ver o mapa e aprender o scan (#235)
#define AI_GRACE_TIME 5.0f
#define LOSE_RANGE 320.0f
#define LOSE_TIME 3.0f
#define WINDUP_TIME 0.6f
#define WINDUP_FIRST_ORGAN 0.75f // aviso da investida no primeiro orgao do caso (02/12)
#define BACILLUS_CHASE_SPEED 84.0f // 70 x 1,2 (02/12)
#define BACILLUS_LUNGE_SPEED 130.0f // 150 x 0,8, mais o fator do primeiro orgao (02/12)
#define BACILLUS_LUNGE_TIME 0.4f
#define BACILLUS_LUNGE_INTERVAL 2.5f
#define BACILLUS_RECOVERY 0.8f       // recuperacao do bacilo depois da investida (02/12)
#define BACILLUS_RECOVERY_SPEED 0.35f // fracao da perseguicao durante a recuperacao
#define COCCUS_DRIFT_SPEED 20.0f

// ataques assinatura (02/12): todo ataque novo avisa por TELEGRAPH_TIME antes
// de qualquer dano, sempre visivel (lane, ring ou cone em world.c)
#define TELEGRAPH_TIME 0.6f          // aviso minimo de qualquer ataque
#define TOXIN_FAN_COUNT 3            // toxinas do leque do coco
#define TOXIN_FAN_SPREAD 18.0f       // abertura do leque, graus para cada lado
#define VIRUS_CLUMP_RADIUS 60.0f     // raio do aglomerado de virus livres
#define VIRUS_CLUMP_TIME 1.5f        // tempo juntos antes do pulso
#define VIRUS_CLUMP_PULSE 0.8f       // aviso do pulso do aglomerado
#define VIRUS_CLUMP_COOLDOWN 6.0f    // espera do aglomerado depois do pulso
#define VIRUS_CLUMP_COUNT 4          // virions soltos em cruz
#define VIRUS_CLUMP_SPEED 70.0f      // velocidade dos virions do pulso
#define YEAST_SPIT_RANGE 200.0f      // alcance do broto da levedura
#define YEAST_SPIT_TIME 5.0f         // intervalo do broto da levedura
#define YEAST_SPIT_SPEED 70.0f       // velocidade do broto
#define YEAST_SPIT_DAMAGE 6.0f       // dano do broto
#define YEAST_SWELL 1.2f             // escala do sprite no aviso do broto
#define MEROZOITE_HIDE_RANGE 80.0f   // celula saudavel perto o bastante para o merozoito
#define MEROZOITE_AIM_RANGE 40.0f    // cursor ou alvo do scanner em cima do merozoito
#define MEROZOITE_HIDE_TIME 2.0f     // tempo escondido, sem poder ser alvo
#define MEROZOITE_HIDE_COOLDOWN 5.0f // espera entre dois esconderijos
#define TRYPANOSOMA_SPEED 36         // fuga do tripomastigota (30 x 1,2)
#define TRYPANOSOMA_ZIG_AMPLITUDE 12.0f // amplitude da senoide do tripomastigota (02/12)
#define TRYPANOSOMA_ZIG_PERIOD 1.2f  // periodo da senoide do tripomastigota (02/12)
#define MYCOBACTERIUM_SHOOT_RANGE 260.0f // alcance do tiro teleguiado de Koch
#define MYCOBACTERIUM_SHOOT_TIME 6.0f    // intervalo do tiro teleguiado
#define HOMING_SHOT_SPEED 60.0f          // velocidade do tiro teleguiado
#define HOMING_SHOT_TURN 90.0f           // giro do tiro teleguiado, graus por segundo
#define HOMING_SHOT_LIFE 4.0f            // vida do tiro teleguiado
#define HOMING_SHOT_DAMAGE 6.0f          // dano do tiro teleguiado

// toxina do coco (#236): alcance, intervalo, voo e dano; some sozinha depois
// de ENEMY_SHOT_LIFE; a defesa ativa destroi o que toca o escudo. desde 02/12
// sai em leque de TOXIN_FAN_COUNT, aberto TOXIN_FAN_SPREAD para cada lado
#define TOXIN_RANGE 180.0f
#define TOXIN_INTERVAL 3.0f
#define TOXIN_SPEED 90.0f
#define TOXIN_DAMAGE 8.0f

// antecipacao da toxina: fracao do deslocamento do nanobo durante o voo que o
// coco mira na frente; 0 mira onde ele esta, 1 onde ele estara (auditoria de 27/11)
#define TOXIN_LEAD 0.5f
#define ENEMY_SHOT_LIFE 4.0f
#define SHIELD_RADIUS 22.0f

// perigos (#237): o biofilme nasce de uma colonia com mais de BIOFILM_TIME,
// deixa o nanobo lento e pede uma dose a mais; dura BIOFILM_LINGER depois da
// colonia. A nuvem de endotoxina dura ENDOTOXIN_TIME e fere ENDOTOXIN_DPS por segundo
#define BIOFILM_TIME 6.0f
#define BIOFILM_RADIUS 72.0f
#define BIOFILM_SLOW 0.7f // o nanobo anda a 70% no biofilme (02/12)
#define BIOFILM_LINGER 10.0f
#define ENDOTOXIN_RADIUS 36.0f
#define ENDOTOXIN_TIME 2.5f
#define ENDOTOXIN_DPS 6.0f
#define COLONIZE_DAMAGE 5.0f
#define COLONIZE_REACH 2.0f

// Fase 2, os virus (#85-#89, revisao de 14/11): o lisogenico espera dentro da
// celula; o eclipse avisa que ela vai romper; a celula rompe numa rajada radial
// de virus que voam BURST_FLIGHT e caem livres no muco. O virus livre nao tem
// motor: deriva devagar e infecta a celula livre que toca. Os tres virus da fase
// comecam com tempos escalonados, LYSOGENIC_STAGGER a mais cada um
#define ECLIPSE_TIME 2.0f
#define LYSOGENIC_STAGGER 4.0f
#define VIRUS_DRIFT_SPEED 25
#define BURST_COUNT 6
#define BURST_SPEED 110.0f
#define BURST_FLIGHT 1.0f
#define VIRION_DAMAGE 6.0f
#define VIRUS_CAP 12

// a Lise tira a celula infectada antes de ela romper: custa poucos vitais (#88)
#define LYSE_VITALS 5.0f

// cenario da Fase 2 (#89): cada celula livre nasce a este tanto de uma celula
// infectada, como no epitelio; a vizinha e a proxima infectada quando a outra rompe
#define NEIGHBOR_GAP 140.0f

// raio de colisao em escala biologica: virus < bacteria < celula do paciente (#235)
#define VIRUS_RADIUS 7
#define BACTERIA_RADIUS 14
#define CELL_RADIUS 28

// fungos da Fase 3: a levedura tem capsula de 3 doses e vaga devagar; a colonia
// de bolor e fixa, nao anda e ninguem a empurra
#define YEAST_RADIUS 18
#define MOLD_RADIUS 20
#define YEAST_RESISTANCE 3
#define MOLD_RESISTANCE 1
#define YEAST_SPEED 15

// levedura: em alerta avanca no nanobo; brota a cada 20 +- 3 s ate 12 vivas
#define YEAST_ALERT_SPEED 42.0f // 35 x 1,2 (02/12)
#define YEAST_BUD_TIME 20.0f
#define YEAST_BUD_JITTER 3.0f
#define YEAST_CAP 12
#define MOLD_SPEED 0

// bolor (#229, D5, D6): a hifa cresce 1 segmento a cada 5 +- 1 s ate 5, rumo a
// celula do paciente mais perto; o segmento k fica a MOLD_RADIUS + HYPHA_GAP +
// HYPHA_STEP * (k - 1) da base, machuca o nanobo e a defesa nao protege dela
#define HYPHA_MAX 5
#define HYPHA_TIME 5.0f
#define HYPHA_JITTER 1.0f
#define HYPHA_RADIUS 7
#define HYPHA_GAP 8.0f
#define HYPHA_STEP 16.0f
#define HYPHA_DAMAGE 10.0f

// esporos: com a hifa cheia e em alerta, 3 em leque a cada 5 s, saindo da ponta;
// voam 1,5 s, pousam e germinam em colonia em 6 s, ate 4 colonias vivas
#define SPORE_INTERVAL 5.0f
#define SPORE_COUNT 3
#define SPORE_SPREAD 20.0f
#define SPORE_SPEED 80.0f
#define SPORE_DAMAGE 8.0f
#define SPORE_FLIGHT 1.5f
#define SPORE_RADIUS 4
#define GERMINATE_TIME 6.0f
#define MOLD_CAP 4

// arquetipos dos casos 2 a 4 (Task 11, spec §8.3-8.5): o esquizonte da malaria
// estoura no ciclo de 8 s; o ninho de amastigotas estoura em 10 s em tres
// tripomastigotas; o bacilo de Koch anda devagar e pede quatro doses espacadas
#define PLASMODIUM_CYCLE_TIME 8.0f
#define TRYPANOSOMA_NEST_TIME 10.0f
#define TRYPANOSOMA_BURST_COUNT 3
#define PLASMODIUM_DRIFT_SPEED 25
#define MYCOBACTERIUM_SPEED 25
#define MYCOBACTERIUM_DOSES 4
#define TB_DOSE_INTERVAL 1.5f   // intervalo minimo entre as doses do combinado
#define TB_DOSE_DEADLINE 6.0f   // sem dose nesse prazo, o bacilo fica resistente

// inimigos novos (spec 01/12 §3): o gametócito foge para a borda da sala e
// escapa em 2 s encostado nela; o macrófago infectado leva a amastigota ate a
// célula do músculo; o MDR pede seis doses do combinado
#define GAMETOCYTE_SPEED 54 // 45 x 1,2 (02/12)
#define GAMETOCYTE_EDGE_TIME 2.0f
#define GAMETOCYTE_EDGE_GAP 2.0f
#define GAMETOCYTE_ESCAPE_VITALS 10.0f
#define GAMETOCYTE_ESCAPE_POINTS 15
#define INFECTED_MACROPHAGE_SPEED 30
#define MDR_DOSES 6

// hipnozoitos dormentes ainda vivos no orgao (a recaida do chefe, Task 8)
int hypnozoites_left(void);

// duas barras (#234): a integridade do nanobo (player.health) cai com o que
// o fere; os vitais do paciente caem quando uma celula dele e perdida ou ferida.
// nao ha drenagem por tempo: a pressao vem dos invasores (revisao de 14/11)
#define CONTACT_FIRST_ORGAN 0.75f    // dano de contato no primeiro orgao do caso (02/12)
#define ENEMY_SPEED_FIRST_ORGAN 0.8f // velocidade dos inimigos no primeiro orgao do caso (02/12)
#define CONTACT_LATER_ORGAN 1.2f     // dano de contato nos outros orgaos (02/12)
#define INVULNERABILITY_FIRST_ORGAN 1.5f // respiro depois do dano no primeiro orgao (02/12)
#define DIVISION_FIRST_ORGAN 1.25f   // tempo de divisao no primeiro orgao (02/12)
#define CONTACT_DAMAGE 10.0f
#define PATIENT_VITALS_MAX 100.0f
#define CELL_SHOT_VITALS 15.0f
#define CELL_LOSS_VITALS 20.0f
// resistente isolada pela equipe ao conter a sala sem Reserva: vitais por bacteria
#define RESISTANT_ISOLATION_VITALS 15.0f
#define CELL_HEALTH 100.0f
#define VITALS_MIN_BETWEEN 60.0f
#define VITALS_BONUS_RATE 0.5f

// tempo da partida em segundos, so conta dentro do estado GAME
extern double match_time;

// tempo somado da run, atravessa as fases (#M4)
extern double run_time;

// progresso da partida para o resumo educativo (#200): so memoria, sem arquivo
typedef struct
{
    int scans_gram_positive; // agentes Gram+ identificados pelo scanner
    int scans_gram_negative; // agentes Gram- identificados pelo scanner
    int correct_decisions;   // disparos com o modulo certo no alvo
    int wrong_decisions;     // disparos com o modulo errado no alvo
    int cell_attacks;        // disparos que acertaram uma celula propria
    int treatments_completed; // bacterias eliminadas com as duas doses certas (#223)
    int resistances;          // bacterias que ficaram resistentes (#223)
    int reserve_on_resistant; // cargas de Reserva gastas numa resistente (#223)
    int reserve_on_common;    // cargas de Reserva gastas numa bacteria comum (#223)
    int shape_guesses;        // antibiotico errado depois de ler so a forma (#223)
    int viruses_neutralized;  // virus livres presos pelos anticorpos (#88)
    int cells_lysed;          // celulas infectadas tiradas pela Lise antes de romper (#88)
    int cells_burst;          // celulas que romperam no ciclo litico (#86)
    int yeasts_eliminated;    // leveduras eliminadas na Fase 3 (#232)
    int molds_eliminated;     // colonias eliminadas, germinadas incluidas (#232)
    int antibiotic_on_fungus; // tiros de antibiotico que acertaram fungo (#232)
    int resistants_isolated;  // resistentes isoladas pela equipe sem Reserva (D1)
    int cells_lost;           // celulas perdidas, rompimentos incluidos (selos)
    int antibody_on_cell;     // neutralizacoes que acertaram uma celula (selos)
    int spore_bursts;         // leques de esporos soltos pelas colonias (selos)
    int new_infections;       // virus livres que entraram numa celula saudavel (selos)
    int gametocytes_escaped;  // gametocitos que transmitiram ao mosquito (02/12)
    int mdr_treated;          // bacilos MDR eliminados com o combinado (02/12)
    int mdr_resistant;        // bacilos MDR que ficaram resistentes (02/12)
} MatchProgress;

extern MatchProgress progress;

// totais acumulados da run, para as telas de Vitoria e Game Over (#M4)
typedef struct
{
    int threats;     // ameacas das fases ja jogadas
    int neutralized; // ameacas neutralizadas na run
    int agents;      // agentes das fases ja jogadas
    int identified;  // agentes identificados na run
    int reserve_spent; // cargas de Reserva gastas na run, para a Fase 3 (#216)
} RunProgress;

extern RunProgress run_progress;

// pontos da partida atual: a neutralizacao de uma ameaca soma (#66)
extern int score;

// vitais do paciente, de 0 a PATIENT_VITALS_MAX; atravessam as fases (#234)
extern float patient_vitals;

// entrada na sala do chefe (02/12): o nanobo nasce pelo menos o raio do chefe
// mais 80 px longe do corpo e ganha 1,5 s sem dano de contato
#define BOSS_ENTRY_GAP 80.0f
#define BOSS_CONTACT_GRACE 1.5f
void boss_entry_grace(void);

// celula do paciente perdida: some, e os vitais caem CELL_LOSS_VITALS (#234)
void lose_patient_cell(int index);

// teclas seguradas agora, o main escreve isso na entrada e o update le pra mover
extern bool key_up;
extern bool key_down;
extern bool key_left;
extern bool key_right;

// onde nasce a bacteria do tutorial, em relacao ao nanobo: dentro da camera
// do primeiro quadro, um pouco alem do alcance do scan, para ensinar a chegar perto (#219)
#define TUTORIAL_OFFSET_X 140.0f
#define TUTORIAL_OFFSET_Y -40.0f

// dica do tutorial no mundo: o agente onde ela aparece, -1 quando escondida (#219)
int tutorial_hint_target(void);

// 3.0: os agentes da sala atual, colocados pelas ancoras do arquivo da sala
void place_room_agents(int room);

// a sala atual continua alcancavel pelo nanobo com mais count agentes parados
// de raio radius nesses pontos (a muralha do granuloma pergunta antes de nascer)
bool room_stays_reachable(const float* xs, const float* ys, int count, float radius);

// volta os agentes guardados de uma sala ja visitada (level.c chama ao entrar);
// a lista pode ser NULL com count 0, para uma sala contida e vazia. initial e
// quantos agentes a sala tinha quando nasceu (filhas e brotos ficam de fora)
void room_agents_restore(const Agent* saved, int count, int initial);

// mensagem educacional vinda de fora do gameplay.c (as salas)
void show_feedback(const char* text);

// raio de colisao do agente pela especie (#235)
float agent_radius(int index);

// grupos de especie: bacteria e Gram+ ou Gram-; fungo e levedura, bolor ou esporo
bool species_is_bacterium(Species species);
bool species_is_fungus(Species species);

// velocidade do nanobo agora: BIOFILM_SLOW dentro do biofilme, 1 fora (#237)
float player_slow_factor(void);

#ifdef _DEBUG
// tecla de QA K: um biofilme e uma nuvem de endotoxina perto do nanobo (#237)
void qa_spawn_hazards(void);

// teclas de QA F e H: elimina toda ameaca e poe o nanobo na saida do orgao, para a
// conclusao real disparar (#70); com identify, le os agentes antes (#67)
void debug_complete_phase(bool identify);

// tecla de QA J: uma camada a mais de scan em todo agente vivo (#214)
void debug_add_layer(void);

// tecla de QA L: lisogenico de todo virus encurtado para 1 s (#84)
void debug_short_lysogenic(void);

// tecla de QA B: pula para a sala do chefe do orgao atual (Task 7)
void debug_jump_to_boss(void);

// tecla de QA N: contem a sala atual (elimina as ameacas e abre as portas),
// para o testador andar sala por sala (QA de 01/12)
void debug_contain_room(void);
#endif

// textos das camadas do scanner pelo indice do agente (#214)
// camada 1 = forma; camada 2 = coloracao, estrutura e nome
const char* layer_one_text(int index);
const char* layer_two_text(int index);
const char* layer_two_reason(int index);
int pick_target(float x, float y);
void use_scanner();

// scan sob o cursor: alvo com tolerancia do clique e alcance do nanobo (#198)
int pick_target_at(float x, float y);
void scan_at(float x, float y);

// defesa: ativa, estado pro anel do HUD e empurrao de quem encosta (#17)
void activate_defense();
int defense_state();

// ataque: um projetil por aperto, respeitando o cooldown (#63, #64)
void shoot();
void shoot_toward(float x, float y);

// ferramentas: a roda alterna entre as da fase; 1, 2 e 3 escolhem direto (#198, #216)
// na Fase 2 as teclas 1 e 2 sao a Neutralizacao e a Lise (#88); a tecla 4 e o
// item do orgao, e a pausa so anuncia as teclas que existem (02/12)
void toggle_module();
void select_tool(int slot);
int phase_tool_keys(void);
bool organ_item_key_available(void);

// fichario (02/12): a chave da arma e se o caso ja a entregou (a aba Armas
// esconde o nome das que ainda nao apareceram)
const char* laser_codex_id(Laser laser);
bool laser_obtained(Laser laser);

// roda de armas (02/12): as fatias sao as armas do orgao atual nas teclas 1 a
// 4, com angulo fixo (1 em cima, 2 a direita, 3 embaixo, 4 a esquerda). A
// tecla 1 a 3 pega as armas da fase e a 4 a arma do orgao; slot ausente e
// fatia ausente, nunca cinza. Puro: sem Allegro e sem desenho.
#define WHEEL_SLOTS 4
#define WHEEL_PHASE_KEYS 3
#define WHEEL_NONE 0
#define WHEEL_HINT_HITS 3
#define WHEEL_HINT_MISSES 2
int wheel_slot_for_vector(float dx, float dy, float deadzone_px);
int wheel_build_slots(const Laser* tools, int tool_count, bool organ_present,
    Laser out[WHEEL_SLOTS]);
int wheel_slots_now(Laser out[WHEEL_SLOTS]);
int wheel_next_slot(const Laser slots[WHEEL_SLOTS], int current, int step);
const char* wheel_mechanism_text(Laser laser);
// nome longo e curto da arma (o curto so difere no Combinado)
const char* laser_name(Laser laser);
const char* laser_short_name(Laser laser);
void wheel_hint_record(Laser laser, bool correct);
bool wheel_hint_visible(Laser laser);
void wheel_observe(Laser current);
Laser wheel_quick_swap(Laser current);
void wheel_memory_reset(void);
float wheel_time_scale(bool open, bool pause_mode);

// fase com virus: as ferramentas sao os anticorpos e a Lise (#88)
bool phase_has_viruses(void);

// fase com fungos: levedura e bolor (Fase 3)
bool phase_has_fungi(void);

// selos do protocolo: tres metas secundarias por fase, so exibidas, sem pontos
#define SEAL_COUNT 3
bool seal_achieved(int k);

// Reserva: so existe em fase com bacteria; cargas que restam nesta fase (#216)
bool reserve_available(void);
int reserve_charges_left(void);

// cargas da Reserva postas direto: o items.c enche no orgao e soma no coletavel
void reserve_set(int charges);

// continue (Task 6): recomeca o orgao atual da primeira sala, sem sobra de
// agente, tiro, chefe, coletavel ou puzzle; os pontos e os vitais ficam
void restart_organ(void);

// continue (Task 6): a tela CONTINUAR chama isto; gasta um continue e recomeca
// o orgao atual (a nota e o combo do orgao voltam a zero)
void continue_organ(void);

// contato: index do agente que o nanobo esta encostando, -1 quando nenhum
int touching_agent();

// virus da Fase 2: estado lisogenico e tempo que falta para o litico (#84)
bool virus_is_lysogenic(int index);
float virus_lysogenic_left(int index);

// parasita escondido no hospedeiro (virus lisogenico/eclipse, esquizonte,
// ninho ou bacilo no macrofago): nao anda, nao encosta e nao leva tiro
// separado; quem o alcanca e a arma que age no hospedeiro (#85, #88, Task 11)
bool virus_inside(int index);

// parasita escondido dentro da celula (virus, esquizonte ou ninho); -1 quando
// ela esta saudavel (#85, Task 11)
int cell_virus(int cell);

// acerto valido no agente: devolve true quando esse acerto o neutralizou (#49)
bool hit_agent(int index);

// mensagem educacional da ultima decisao; NULL quando nao ha nada a mostrar (#178)
const char* feedback_text();

// sai da fase: o aviso da vez e o que esperava a vez saem da tela (QA de 01/12)
void feedback_clear(void);

// total de ameacas da fase, mesmo depois de neutralizadas (#19); conta as filhas
// da divisao e os virus que caem da rajada (#217, #86), so nas salas que travam
int threats_total();

// a sala atual entra na conta de ameacas? entrada, item, posto e recompensa
// nao contam (QA de 01/12)
bool room_counts_threats(void);

// abates do orgao, somados em todas as salas; o HUD mostra a sala atual
int threats_neutralized(void);

// HUD (02/12): abates e total da sala atual, incluindo as filhas da divisao e
// os lacaios do chefe que nascem nela
int room_threats_neutralized(void);
int room_threats_total(void);

// meta do bonus de identificacao: os agentes iniciais, menos a celula infectada
// que saiu de cena sem leitura e o virus dela (fase2-virus.md, 13/11)
int identification_goal(void);

// contador do HUD, dos resultados e do game over: so as ameacas do orgao, sem
// as celulas, os aliados e os dormentes (QA de 01/12)
int identified_threats(void);
int identification_threat_goal(void);

// true quando o bonus de identificacao foi pago na conclusao (#67)
bool identification_bonus_awarded();

// pontos que os vitais renderam na conclusao da fase, 0 antes dela (#218)
int vitals_bonus_awarded(void);

// true quando o disparo esta liberado agora (#19)
bool attack_ready();

// trava do disparo depois de arma errada (RF-06); o HUD usa os dois
bool fire_locked();
float fire_lock_left();

// fracao restante da recarga do ataque, 0 quando pronto (barra do HUD)
float attack_cooldown_left();

// fase: ameacas ainda ativas e se a condicao de conclusao ja foi cumprida (#26)
int threats_left();
bool phase_completed();

// barras em segmentos: ceil(valor / maximo * 10), de 0 a 10; maximo <= 0 da 0
#define LIFE_SEGMENTS 10
int life_segments(float value, float max);

// pulso do coracao: 1 s com os vitais cheios, encurta ate 0,4 s em 0
#define HEART_PERIOD_FULL 1.0f
#define HEART_PERIOD_EMPTY 0.4f
float heart_period(float vitals);

// ciclo cardiaco (02/12): fase de 0 a 1, sistole no primeiro terco e diastole
// no resto; os dois instantes isovolumetricos fecham as duas valvas
#define CARDIAC_SYSTOLE_END (1.0f / 3.0f)
#define CARDIAC_ISOVOLUMETRIC 0.04f
#define CARDIAC_TACHY 1.25f
#define CARDIAC_SLOW 0.15f
float cardiac_phase(void);
bool cardiac_systole(void);
bool cardiac_blood_organ(void);      // o orgao do sangue do Leo (so la o ciclo pesa)
float cardiac_beat_period(void);     // periodo do ciclo com a febre aplicada

// primeira vez que uma valva fecha na cara do nanobo, no maximo uma de cada
// tipo por partida: a linha de consolidacao do ciclo (02/12)
void valve_consolidation(bool semilunar);

// quadro da mira: pronta, recarregando ou travada (defesa, arma errada, Reserva vazia)
typedef enum
{
    AIM_READY = 0,
    AIM_RELOAD = 1,
    AIM_LOCKED = 2
} AimFrame;

AimFrame aim_frame(void);

// aviso de objetivo: aparece no inicio da fase e quando a meta vira
#define OBJECTIVE_NOTICE_TIME 4.0f
#define OBJECTIVE_REPEAT_GAP 1.0f

typedef enum
{
    GOAL_PHASE = 0,
    GOAL_DESTINATION = 1
} ObjectiveGoal;

// meta de agora: sem ameacas, seguir para a proxima sala (ou para a saida)
ObjectiveGoal objective_goal(void);

// so sobram bacterias resistentes e a Reserva acabou: a equipe as isola na sala
bool resistant_isolation_pending(void);

// segundos que faltam do aviso na tela, 0 sem aviso; e a meta que ele mostra
float objective_notice_left(void);
ObjectiveGoal objective_notice_goal(void);

// evento de audio da ultima acao: o main toca o som, o gameplay fica sem Allegro (#31)
typedef enum
{
    SFX_EVENT_NONE = 0,
    SFX_EVENT_SCAN,
    SFX_EVENT_SHOT,
    SFX_EVENT_HIT,
    SFX_EVENT_NEUTRALIZED,
    SFX_EVENT_WRONG,
    SFX_EVENT_DAMAGE,
    SFX_EVENT_DEFENSE,
    SFX_EVENT_PHASE_DONE,
    // 3.0 (Task 15): quem emite sao as outras tasks
    SFX_EVENT_DOOR,
    SFX_EVENT_TRANSITION,
    SFX_EVENT_ITEM,
    SFX_EVENT_WARNING,
    SFX_EVENT_BOSS_DOWN,
    SFX_EVENT_COMBO,
    SFX_EVENT_STAMP,
    SFX_EVENT_BARK,
    // coracao (02/12): bulhas do ciclo e o sopro da regurgitacao
    SFX_EVENT_S1,
    SFX_EVENT_S2,
    SFX_EVENT_MURMUR
} SfxEvent;

// identificador do ultimo evento e o tipo dele: o main compara o id (#31)
unsigned int sfx_event_id(void);
SfxEvent sfx_event_kind(void);

// 3.0: a sala e os tiles pedem um evento sem tocar em Allegro (porta, transicao)
void gameplay_sfx(SfxEvent kind);
// canal das bulhas e do sopro, separado da vaga unica dos eventos (02/12)
unsigned int heart_sfx_id(void);
SfxEvent heart_sfx_kind(void);

// cards de conceito: explicam um conteudo na primeira vez que ele acontece (#222)
typedef enum
{
    CARD_NONE = -1,
    CARD_INTERLUDE_2 = 0,
    CARD_INTERLUDE_3 = 1,
    CARD_GRAM = 2,
    CARD_RESISTANCE = 3,
    CARD_FLAGELLUM = 4,
    CARD_BIOFILM = 5,
    CARD_ENDOTOXIN = 6,
    CARD_VIRUS = 7,
    CARD_CYCLE = 8,
    CARD_WEAKENED = 9,
    CARD_FUNGUS = 10,
    // interludios da rota trocada (D8c): no fim para os numeros do diario nao mudarem
    CARD_INTERLUDE_2_LATE = 11,
    CARD_INTERLUDE_3_EARLY = 12,
    CARD_COUNT
} ConceptCard;

// caixa de dialogo do diario: paginas, texto que aparece aos poucos e trava do toque
#define DIALOG_CHARS_PER_SECOND 40.0f
#define DIALOG_DEBOUNCE 0.2f
#define DIALOG_MAX_PAGES 4

typedef struct
{
    int pages;
    int page;
    float shown;
    float page_age;
    int page_chars[4];
    bool open;
} DialogState;

void dialog_open(DialogState* d, int pages, const int page_chars[4]);
void dialog_tick(DialogState* d, float dt);
bool dialog_page_complete(const DialogState* d);
bool dialog_last_page(const DialogState* d);
void dialog_press(DialogState* d);

// card esperando a vez; com card na tela a partida fica parada (#222).
// a anotacao so abre fora de combate (02/12): em sala travada ela espera a
// luta acabar e, nesse meio tempo, nao congela o mundo
ConceptCard pending_card(void);
void dismiss_card(void);

// QA de 02/12: poe um card na fila para os testes de t3 (area fxqa5)
void qa_queue_card(ConceptCard card);

// diario (D8f): toda anotacao ou interludio lido fica desbloqueado e vale entre
// partidas; o arquivo e nanobo_diario.txt, na pasta do jogo (diary.c)
void diary_set_path(const char* path);

// le o arquivo; ausente, vazio ou de outro formato vale diario vazio, e a linha
// invalida e ignorada. Sem o arquivo principal, vale a copia .bak
void diary_load(void);

// grava num arquivo temporario e troca pelo antigo, como o ranking
bool diary_save(void);

// card fora da faixa (inclusive CARD_NONE) e ignorado
// id fixo do conceito da anotacao (1..9; 0 nos interludios), o mesmo do import v1
int card_concept_number(ConceptCard card);
void diary_unlock(ConceptCard card);
bool diary_unlocked(ConceptCard card);
int diary_unlocked_count(void);

// numero da anotacao na ordem em que abriu nesta partida (1, 2, ...); 0 no interludio
// e na anotacao que ainda nao abriu; so e dado quando o card vira o da vez (pending_card)
int card_note_number(ConceptCard card);

// onde o ultimo evento aconteceu no mundo: o main desenha a resposta ali (#221)
void sfx_event_position(float* x, float* y);

// segundos que faltam da invulnerabilidade, para o nanobo piscar (#221)
float invulnerability_left(void);

// partida: o tamanho do mundo vem das constantes, nao do main
void reset_match();
void update_match(double dt);

// fases: a run comeca na Fase 1 e os Resultados avancam para a proxima (#M4)
int phase_count(void);
int current_phase(void);
int agents_total(void);

// pontos do ultimo abate: 10, ou 0 para filha, broto, esporo e colonia germinada
int last_kill_points(void);

// agentes com que a fase nasceu: as filhas da divisao ficam de fora (#217)
int agents_initial(void);

// reserva uma vaga de agente fora da composicao da fase: a primeira morta com
// indice >= agents_initial() ou o fim do array; -1 se MAX_AGENTS esta cheio.
// quando estende o array, agents_count ja sobe; quem chama preenche a vaga
int spawn_agent_slot(void);

// esporo pousado no ponto (preso dentro do mundo), com GERMINATE_TIME cheio:
// soma 1 ameaca na fase e na run; devolve a vaga, ou -1 sem vaga (#229)
int spawn_ground_spore(float x, float y);

// esporos extras da Fase 3 pelo estado do paciente (#231, D4): 1 se vitais < 80,
// +1 se < 60, +1 por carga da Reserva gasta; teto SPORE_LOAD_MAX. os vitais sao
// os do fim da fase anterior a de fungos, antes do piso de 60 (D8c)
#define SPORE_LOAD_MAX 4
#define SPORE_CLEARANCE 48.0f
int spore_load(float vitals, int reserve_spent);

// quantos esporos no chao a Fase 3 atual abriu (0 fora dela)
int spore_load_current(void);

// dos esporos da abertura, quantos vieram da espera da rota (D8c) e nao da
// defesa fraca do paciente; o relatorio mostra as duas partes separadas
int spore_wait_current(void);

// microbiota inicial do intestino (spec §8.2.5, Task 10): 6 menos as cargas de
// Reserva gastas no caso e um a cada 3 tiros errados, com piso de 2
#define MICROBIOTA_START_MAX 6
#define MICROBIOTA_START_MIN 2
int microbiota_start(int reserve_spent, int wrong_shots);

// centro do segmento k (1 a hypha_len) da hifa do bolor (#229)
void hypha_segment(int index, int k, float* x, float* y);
bool phase_has_bacteria();
bool has_next_phase(void);
void start_next_phase(void);

// rota pelo corpo (D8c): depois da Fase 1 o jogador escolhe qual fase vem em 2o
// (indice 1 = virus nas vias aereas, 2 = fungos no pulmao); a outra fica em 3o
// e paga a espera: virus com o lisogenico mais curto, fungos com 1 esporo a mais
#define ROUTE_WAIT_LYSOGENIC 3.0f
#define ROUTE_WAIT_LYSOGENIC_FLOOR 1.0f
#define ROUTE_WAIT_SPORES 1

// true na Fase 1 enquanto a rota nao foi escolhida
bool route_choice_pending(void);

// fase de cada botao da rota: k = 0 vias aereas (1), k = 1 pulmao (2)
int route_option(int k);

// fixa a ordem: a fase escolhida em 2o e a outra em 3o; so vale com a rota pendente.
// sem escolha (harness), a ordem de hoje fica, sem custo de espera
void choose_route(int phase);

// posicao da fase (indice 0 a 2) na ordem jogada: 1, 2 ou 3
int phase_position(int phase);

// Top 10 (#34, #77-#82): nome de ate 10 caracteres, empate deixa o registro
// mais antigo em cima e so a vitoria grava. O arquivo e texto: a 1a linha e
// "NANOBO-RANKING 1" e cada uma das seguintes e "pontos nome"
#define RANKING_SIZE 10
#define RANKING_NAME_CHARS 10
#define RANKING_NAME_BYTES (RANKING_NAME_CHARS * 2 + 1)

typedef struct
{
    int score;
    char name[RANKING_NAME_BYTES]; // UTF-8, ate RANKING_NAME_CHARS caracteres
} RankingEntry;

// onde fica o arquivo: o main passa a pasta de dados do usuario (#77)
void ranking_set_path(const char* path);

// le o ranking (#78); arquivo ausente, vazio ou de outro formato vale ranking
// vazio, e a linha invalida e ignorada. Sem o arquivo, vale a copia .bak de
// uma gravacao interrompida. Sem nenhum dos dois, o recorde antigo
// (nanobo_hiscore.txt) entra como o primeiro registro
void load_hi_score(void);

int ranking_count(void);
const RankingEntry* ranking_entry(int position);

// a pontuacao entra no Top 10? cheio, so entra quem passa o ultimo (#79)
bool ranking_qualifies(int score);

// insere e devolve a posicao (0 a 9), ou -1 quando nao entra (#79); o nome
// vazio vira "Jogador"
int ranking_insert(int score, const char* name);

// grava o ranking num arquivo temporario e troca pelo antigo, que passa por
// uma copia .bak durante a troca (#80); false quando nao deu para gravar: o
// arquivo antigo (ou o .bak) fica no disco, e a entrada nova continua so na memoria
bool ranking_save(void);

// maior pontuacao do ranking; 0 sem registro
int hi_score(void);

// ultimo alvo lido pelo scanner, -1 antes da primeira leitura
int last_scan_target();

// ranking por caso (3.0): troca o arquivo para nanobo_ranking_<leo|malaria|chagas|tb>.txt
// e recarrega (Task 4)
void ranking_select_case(CaseId c);

// fichario e progresso (3.0, diary.c; Task 4). nanobo_diario.txt v2:
// "NANOBO-DIARIO 2", linhas "S <tier> <nome>" e "C <id>"; le o v1 (o numero
// do card vira "C anotacao_<n>"). nanobo_progresso.txt: "NANOBO-PROGRESSO 1",
// linhas "V <caso>"
void codex_note(const char* agent_name, int tier);   // tier 1..4
int codex_tier(const char* agent_name);
void codex_hear(const char* conversation_id);
bool codex_heard(const char* conversation_id);
bool case_unlocked(CaseId c);                         // TB so com 1..3 vencidos
void case_mark_won(CaseId c);
bool progress_save(void);
void progress_load(void);
void qa_unlock_all(void);                              // Debug: libera sem gravar

// fichario (Task 4): conversas ouvidas na ordem (aba Conversas) e se ha algo
// para gravar; caso vencido ao menos uma vez (cartao de CASOS)
int codex_heard_count(void);
const char* codex_heard_id(int i);
bool codex_empty(void);
bool case_won(CaseId c);

// caso da partida (Task 4): zera a run, troca o Top 10 para o do caso e entra no
// primeiro orgao; o Leo joga 4 orgaos (rota entre o 2o e o 3o, intestino por
// ultimo) e os outros casos 1. reset_match repete o ultimo caso escolhido
void start_case(CaseId c);
CaseId current_case(void);

// texturas da sala e leitura da coloracao pela estacao (Task 9, puzzle.c)
void puzzle_apply_gram(bool overdone);   // camada 2 em toda bacteria da sala
void puzzle_apply_zn(void);              // revela os BAAR, inclusive dentro de macrofago
void puzzle_cycle_burst(int cell);       // a hemacia estoura e solta merozoitos (ciclo)

// foto dos contadores no comeco do puzzle e volta no recomeco da sala (Task 9)
void puzzle_counters_checkpoint(void);
void puzzle_counters_restore(void);

// falas de uma linha (barks): o gameplay emite sem Allegro, a ui consome (3.0)
typedef enum { BARK_NONE, BARK_WRONG_WEAPON, BARK_LOW_VITALS, BARK_ENDOTOXIN, BARK_ROOM_LOCKED,
               BARK_ROOM_CLEARED, BARK_RESISTANT, BARK_BIOFILM, BARK_NO_EFFECT, BARK_ITEM,
               BARK_BOSS_PHASE, BARK_ALLY_HIT, BARK_HYPNOZOITE_LEFT, BARK_CHRONIC, BARK_TB_STOPPED,
               BARK_COMBO, BARK_CARD, BARK_COUNT } BarkId;
// a conversa espera a saida do combate: toca fora da sala travada ou na transicao
bool conversation_ready(bool combat_active, bool in_transition);
void bark_emit(BarkId id);
BarkId bark_take(void);     // fila de 4; a ui consome
void bark_reset_organ(void); // no inicio de cada orgao: zera a fila e o teto de repeticao
void conversation_request(const char* id);   // pedida pelo jogo; a ui toca na proxima transicao
const char* conversation_take(void);

// dica do Pulso (raia ui1, 02/12): true uma vez por partida quando ha carga e
// perigo perto; quem desenha consome a dica (a chamada seguinte ja da false)
bool pulse_hint_due(void);

#endif
