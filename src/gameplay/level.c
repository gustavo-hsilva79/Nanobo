#include "level.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boss.h"
#include "gameplay.h"
#include "puzzle.h"

// salas de texto do 3.0 (spec §5): grade de 40x20 tiles de 16 px, uma tela por
// sala, colisao pela grade, portas e valvulas, trava e transicao de 0,35 s.
// so a sala atual roda; o estado das outras fica guardado aqui.

typedef struct
{
    bool visited;
    bool contained;
    bool locked;
    bool puzzle_solved;
    bool has_agents;
    int agent_count;
    int agent_initial;
    Agent saved[MAX_AGENTS];
} RoomState;

static RoomDef rooms[LEVEL_MAX_ROOMS];
static RoomState room_state[LEVEL_MAX_ROOMS];
static int room_count = 0;
static int current_room = -1;

// calma ao entrar na sala (02/12): conta no level_update, nao no match_time,
// para a partida nova (match_time volta a zero) nao herdar o relogio da antiga
static float room_calm_timer = 0.0f;

// transicao: a simulacao para e a camera desliza da sala de origem ate a de
// destino em ROOM_TRANSITION_TIME
static bool transition_active = false;
static float transition_time = 0.0f;
static int transition_from = -1;
static int transition_to = -1;

static void set_error(char* err, int err_len, const char* text)
{
    if (err != NULL && err_len > 0)
    {
        snprintf(err, (size_t)err_len, "%s", text);
    }
}

// tira os espacos das pontas, no lugar (o texto do arquivo e uma copia nossa)
static char* trim(char* text)
{
    char* end;

    while (*text == ' ' || *text == '\t')
    {
        text = text + 1;
    }

    end = text + strlen(text);

    while (end > text && (end[-1] == ' ' || end[-1] == '\t'))
    {
        end[-1] = '\0';
        end = end - 1;
    }

    return text;
}

// uma linha do texto: corta o \r do CRLF e devolve NULL no fim
static char* next_line(char** cursor)
{
    char* line;
    char* newline;
    size_t len;

    if (*cursor == NULL || **cursor == '\0')
    {
        return NULL;
    }

    line = *cursor;
    newline = strchr(line, '\n');

    if (newline != NULL)
    {
        *newline = '\0';
        *cursor = newline + 1;
    }
    else
    {
        *cursor = NULL;
    }

    len = strlen(line);

    if (len > 0 && line[len - 1] == '\r')
    {
        line[len - 1] = '\0';
    }

    return line;
}

// caractere que a legenda conhece; o level_tile_kind devolve chao para qualquer
// outro, entao o parser precisa da lista explicita para recusar
static bool legend_char(char c)
{
    if (c >= '0' && c <= '9')
    {
        return true;
    }

    switch (c)
    {
        case '#':
        case '.':
        case 'D':
        case 'A':
        case 'V':
        case 'C':
        case 'm':
        case 'v':
        case 'P':
        case 'H':
        case 'S':
        case 'G':
        case 'X':
        case 'c':
        case 'a':
        case 'B':
        case '@':
            return true;
        default:
            return false;
    }
}

static bool parse_type(const char* value, RoomType* type)
{
    if (strcmp(value, "entrada") == 0)
    {
        *type = ROOM_ENTRY;
    }
    else if (strcmp(value, "combate") == 0)
    {
        *type = ROOM_COMBAT;
    }
    else if (strcmp(value, "puzzle") == 0)
    {
        *type = ROOM_PUZZLE;
    }
    else if (strcmp(value, "item") == 0)
    {
        *type = ROOM_ITEM;
    }
    else if (strcmp(value, "posto") == 0)
    {
        *type = ROOM_REST;
    }
    else if (strcmp(value, "recompensa") == 0)
    {
        *type = ROOM_REWARD;
    }
    else if (strcmp(value, "chefe") == 0)
    {
        *type = ROOM_BOSS;
    }
    else
    {
        return false;
    }

    return true;
}

static bool parse_puzzle(const char* value, int* puzzle)
{
    if (strcmp(value, "gram") == 0)
    {
        *puzzle = PUZZLE_GRAM;
    }
    else if (strcmp(value, "zn") == 0)
    {
        *puzzle = PUZZLE_ZN;
    }
    else if (strcmp(value, "escondidas") == 0)
    {
        *puzzle = PUZZLE_HIDDEN;
    }
    else if (strcmp(value, "hifa") == 0)
    {
        *puzzle = PUZZLE_HYPHA;
    }
    else if (strcmp(value, "plasmideo") == 0)
    {
        *puzzle = PUZZLE_PLASMID;
    }
    else if (strcmp(value, "ciclo") == 0)
    {
        *puzzle = PUZZLE_CYCLE;
    }
    else if (strcmp(value, "interceptar") == 0)
    {
        *puzzle = PUZZLE_INTERCEPT;
    }
    else
    {
        return false;
    }

    return true;
}

// "1=A 2=B": ancora (digito da grade) -> modelo de encontro (A = 0)
static void parse_encounters(char* value, int encounter_of_anchor[10])
{
    char* p = value;

    while (*p != '\0')
    {
        int anchor;
        char* equals;

        while (*p == ' ' || *p == '\t')
        {
            p = p + 1;
        }

        if (*p == '\0')
        {
            break;
        }

        anchor = atoi(p);
        equals = strchr(p, '=');

        if (equals != NULL && anchor >= 0 && anchor <= 9
            && equals[1] >= 'A' && equals[1] <= 'Z')
        {
            encounter_of_anchor[anchor] = (int)(equals[1] - 'A');
        }

        while (*p != '\0' && *p != ' ' && *p != '\t')
        {
            p = p + 1;
        }
    }
}

bool level_parse_room(const char* text, RoomDef* out, char* err, int err_len)
{
    char* copy;
    char* cursor;
    char* line;
    bool in_grid = false;
    int rows = 0;
    int i;

    if (out == NULL || text == NULL)
    {
        set_error(err, err_len, "couldn't parse: sala vazia");
        return false;
    }

    memset(out, 0, sizeof(*out));

    for (i = 0; i < 10; i++)
    {
        out->encounter_of_anchor[i] = -1;
    }

    out->type = ROOM_COMBAT;
    out->puzzle = PUZZLE_NONE;

    copy = (char*)malloc(strlen(text) + 1);

    if (copy == NULL)
    {
        set_error(err, err_len, "couldn't parse: sem memoria");
        return false;
    }

    memcpy(copy, text, strlen(text) + 1);
    cursor = copy;

    while ((line = next_line(&cursor)) != NULL)
    {
        if (!in_grid)
        {
            char* comment = strchr(line, '#');
            char* colon;
            char* key;
            char* value;

            if (comment != NULL)
            {
                *comment = '\0';
            }

            line = trim(line);

            if (*line == '\0')
            {
                continue;
            }

            if (strcmp(line, "---") == 0)
            {
                in_grid = true;
                continue;
            }

            colon = strchr(line, ':');

            if (colon == NULL)
            {
                free(copy);
                set_error(err, err_len, "couldn't parse: linha do cabecalho sem ':'");
                return false;
            }

            *colon = '\0';
            key = trim(line);
            value = trim(colon + 1);

            if (strcmp(key, "sala") == 0)
            {
                snprintf(out->name, sizeof(out->name), "%s", value);
            }
            else if (strcmp(key, "grade") == 0)
            {
                int gx;
                int gy;

                if (sscanf_s(value, "%d%d", &gx, &gy) != 2
                    || gx < 0 || gx >= LEVEL_GRID_W || gy < 0 || gy >= LEVEL_GRID_H)
                {
                    free(copy);
                    set_error(err, err_len, "couldn't parse: grade fora do orgao");
                    return false;
                }

                out->gx = gx;
                out->gy = gy;
            }
            else if (strcmp(key, "tipo") == 0)
            {
                if (!parse_type(value, &out->type))
                {
                    free(copy);
                    set_error(err, err_len, "couldn't parse: tipo de sala desconhecido");
                    return false;
                }
            }
            else if (strcmp(key, "alvo") == 0)
            {
                char* end = NULL;
                double target = strtod(value, &end);

                while (end != NULL && (*end == ' ' || *end == '\t'))
                {
                    end = end + 1;
                }

                if (end == value || end == NULL || *end != '\0' || target < 0.0)
                {
                    free(copy);
                    set_error(err, err_len, "couldn't parse: alvo invalido");
                    return false;
                }

                out->target_time = (float)target;
            }
            else if (strcmp(key, "encontros") == 0)
            {
                parse_encounters(value, out->encounter_of_anchor);
            }
            else if (strcmp(key, "fluxo") == 0)
            {
                char direction = value[0];

                if ((direction != '>' && direction != '<' && direction != 'v' && direction != '^')
                    || value[1] != '\0')
                {
                    free(copy);
                    set_error(err, err_len, "couldn't parse: sentido do fluxo invalido");
                    return false;
                }

                out->flow_dx = 0.0f;
                out->flow_dy = 0.0f;

                if (direction == '>')
                {
                    out->flow_dx = 1.0f;
                }
                else if (direction == '<')
                {
                    out->flow_dx = -1.0f;
                }
                else if (direction == 'v')
                {
                    out->flow_dy = 1.0f;
                }
                else
                {
                    out->flow_dy = -1.0f;
                }
            }
            // a corrente saiu do jogo em 02/12: quem ainda manda "corrente:"
            // falha no parse em vez de ficar sem empurrar ninguem
            else if (strcmp(key, "corrente") == 0)
            {
                free(copy);
                set_error(err, err_len, "couldn't parse: corrente nao existe mais; use fluxo: <dir>");
                return false;
            }
            else if (strcmp(key, "puzzle") == 0)
            {
                if (!parse_puzzle(value, &out->puzzle))
                {
                    free(copy);
                    set_error(err, err_len, "couldn't parse: puzzle desconhecido");
                    return false;
                }
            }
            // "febre: sim" acelera o ritmo enquanto houver ameaca viva (02/12)
            else if (strcmp(key, "febre") == 0)
            {
                out->fever = strcmp(value, "sim") == 0 ? 1 : 0;
            }
            // "aviso: ..." vira um toast na entrada da sala; exemplo da sala
            // antes do chefe: "aviso: a valva com vegetação está adiante: ela não fecha direito"
            else if (strcmp(key, "aviso") == 0)
            {
                snprintf(out->notice, sizeof(out->notice), "%s", value);
            }
            else
            {
                free(copy);
                set_error(err, err_len, "couldn't parse: chave desconhecida no cabecalho");
                return false;
            }
        }
        else
        {
            int c;
            size_t len = strlen(line);

            if (len == 0)
            {
                free(copy);
                set_error(err, err_len, "couldn't parse: linha em branco na grade");
                return false;
            }

            if (rows >= ROOM_ROWS)
            {
                free(copy);
                set_error(err, err_len, "couldn't parse: a grade tem linhas demais");
                return false;
            }

            if (len != ROOM_COLS)
            {
                free(copy);
                set_error(err, err_len, "couldn't parse: a grade precisa de 40 colunas por linha");
                return false;
            }

            for (c = 0; c < ROOM_COLS; c++)
            {
                if (!legend_char(line[c]))
                {
                    free(copy);
                    set_error(err, err_len, "couldn't parse: caractere desconhecido na grade");
                    return false;
                }

                out->grid[rows][c] = line[c];
            }

            out->grid[rows][ROOM_COLS] = '\0';
            rows = rows + 1;
        }
    }

    free(copy);

    if (!in_grid)
    {
        set_error(err, err_len, "couldn't parse: faltou a linha --- antes da grade");
        return false;
    }

    if (rows != ROOM_ROWS)
    {
        set_error(err, err_len, "couldn't parse: a grade precisa de 20 linhas");
        return false;
    }

    return true;
}

TileKind level_tile_kind(char c)
{
    if (c >= '0' && c <= '9')
    {
        return TILE_ENCOUNTER;
    }

    switch (c)
    {
        case '#': return TILE_WALL;
        case 'D': return TILE_DOOR;
        case 'A': return TILE_VALVE;
        case 'V': return TILE_VALVE;
        case 'C': return TILE_CUTTABLE;
        case 'm': return TILE_MUCUS;
        case 'v': return TILE_VESSEL;
        case 'P': return TILE_PEDESTAL;
        case 'H': return TILE_REST;
        case 'S': return TILE_STATION;
        // 'G' e o posto de exame do G6PD no figado da malaria (02/12)
        case 'G': return TILE_EXAM;
        case 'X': return TILE_EXIT;
        case 'c': return TILE_CELL_ANCHOR;
        case 'a': return TILE_ALLY_ANCHOR;
        case 'B': return TILE_BOSS_ANCHOR;
        case '@': return TILE_START;
        default: return TILE_FLOOR;
    }
}

// 02/12: 'A' (atrioventricular) e 'S' (semilunar) substituem o 'V', que fica
// como alias da A para as salas dos outros orgaos. O 'S' so e valvula fora das
// salas de puzzle: la ele continua sendo a estacao de coloracao da legenda
static int room_index(int room);

static bool room_tile_is_valve(int room, int row, int col)
{
    char c;

    if (room_index(room) == -1 || row < 0 || row >= ROOM_ROWS
        || col < 0 || col >= ROOM_COLS)
    {
        return false;
    }

    c = rooms[room].grid[row][col];

    if (c == 'A' || c == 'V')
    {
        return true;
    }

    return c == 'S' && rooms[room].puzzle == PUZZLE_NONE;
}

int level_wall_mask(const RoomDef* r, int row, int col)
{
    int mask = 0;

    if (r == NULL || row < 0 || row >= ROOM_ROWS || col < 0 || col >= ROOM_COLS)
    {
        return 0;
    }

    if (row == 0 || r->grid[row - 1][col] == '#')
    {
        mask = mask | 1;
    }

    if (col == ROOM_COLS - 1 || r->grid[row][col + 1] == '#')
    {
        mask = mask | 2;
    }

    if (row == ROOM_ROWS - 1 || r->grid[row + 1][col] == '#')
    {
        mask = mask | 4;
    }

    if (col == 0 || r->grid[row][col - 1] == '#')
    {
        mask = mask | 8;
    }

    return mask;
}

static void clear_runtime(void)
{
    memset(room_state, 0, sizeof(room_state));
    current_room = -1;
    room_calm_timer = 0.0f;
    transition_active = false;
    transition_time = 0.0f;
    transition_from = -1;
    transition_to = -1;
}

void level_unload(void)
{
    room_count = 0;
    clear_runtime();
}

static int room_at_grid(int gx, int gy)
{
    int i;

    for (i = 0; i < room_count; i++)
    {
        if (rooms[i].gx == gx && rooms[i].gy == gy)
        {
            return i;
        }
    }

    return -1;
}

static int room_index(int room)
{
    if (room < 0 || room >= room_count)
    {
        return -1;
    }

    return room;
}

// fluxo da sala: o "fluxo:" do cabecalho, unitario; sem ele, a direcao da
// proxima sala na ordem do orgao (a mesma regra que a valvula ja usava)
void level_room_flow(int room, float* dx, float* dy)
{
    const RoomDef* def = level_room(room);
    float vx = def != NULL ? def->flow_dx : 0.0f;
    float vy = def != NULL ? def->flow_dy : 0.0f;
    float length;

    if (vx == 0.0f && vy == 0.0f && def != NULL)
    {
        const RoomDef* next = level_room(room + 1);

        if (next != NULL)
        {
            vx = (float)(next->gx - def->gx);
            vy = (float)(next->gy - def->gy);
        }
    }

    length = sqrtf(vx * vx + vy * vy);

    if (length < 0.001f)
    {
        *dx = 1.0f;
        *dy = 0.0f;
        return;
    }

    *dx = vx / length;
    *dy = vy / length;
}

int level_room_at(float wx, float wy)
{
    int gx;
    int gy;

    if (!isfinite(wx) || !isfinite(wy))
    {
        return -1;
    }

    gx = (int)floorf(wx / (float)ROOM_PX_W);
    gy = (int)floorf(wy / (float)ROOM_PX_H);

    if (gx < 0 || gx >= LEVEL_GRID_W || gy < 0 || gy >= LEVEL_GRID_H)
    {
        return -1;
    }

    return room_at_grid(gx, gy);
}

float level_room_origin_x(int room)
{
    if (room_index(room) == -1)
    {
        return 0.0f;
    }

    return (float)rooms[room].gx * (float)ROOM_PX_W;
}

float level_room_origin_y(int room)
{
    if (room_index(room) == -1)
    {
        return 0.0f;
    }

    return (float)rooms[room].gy * (float)ROOM_PX_H;
}

TileKind level_tile_at(float wx, float wy)
{
    int room = level_room_at(wx, wy);
    int row;
    int col;

    if (room == -1)
    {
        return TILE_WALL;
    }

    col = (int)floorf((wx - level_room_origin_x(room)) / (float)TILE);
    row = (int)floorf((wy - level_room_origin_y(room)) / (float)TILE);

    if (col < 0 || col >= ROOM_COLS || row < 0 || row >= ROOM_ROWS)
    {
        return TILE_WALL;
    }

    // o 'S' da estacao so vale nas salas de puzzle; nos outros orgaos e a
    // semilunar, entao o tile depende da sala (02/12)
    if (room_tile_is_valve(room, row, col))
    {
        return TILE_VALVE;
    }

    return level_tile_kind(rooms[room].grid[row][col]);
}

static bool room_has_exit(int room)
{
    int row;
    int col;

    if (room_index(room) == -1)
    {
        return false;
    }

    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            if (rooms[room].grid[row][col] == 'X')
            {
                return true;
            }
        }
    }

    return false;
}

static bool room_exit_open(int room)
{
    if (room_index(room) == -1 || !room_has_exit(room))
    {
        return false;
    }

    if (room_state[room].contained)
    {
        return true;
    }

    return rooms[room].type == ROOM_BOSS && boss_defeated();
}

// tile da sala que fecha a passagem; a porta e a valvula so contam fechadas
static bool tile_solid(int room, int row, int col)
{
    if (room_index(room) == -1 || row < 0 || row >= ROOM_ROWS || col < 0 || col >= ROOM_COLS)
    {
        return true;
    }

    // valvula fechada e solida; aberta, deixa passar nos dois sentidos (02/12)
    if (room_tile_is_valve(room, row, col))
    {
        return !level_valve_open(room, row, col);
    }

    switch (rooms[room].grid[row][col])
    {
        case '#':
            return true;
        case 'D':
            return !level_door_open(room, row, col);
        case 'C':
            return true;
        case 'X':
            return !room_exit_open(room);
        default:
            return false;
    }
}

static bool tile_is_valve_grace(int room, int row, int col);

bool point_in_solid(float x, float y)
{
    int room = level_room_at(x, y);
    int row;
    int col;

    if (room == -1)
    {
        return true;
    }

    col = (int)floorf((x - level_room_origin_x(room)) / (float)TILE);
    row = (int)floorf((y - level_room_origin_y(room)) / (float)TILE);

    // a valvula tolerada do nanobo deixa o centro dele passar (02/12)
    if (x == player.x && y == player.y && tile_is_valve_grace(room, row, col))
    {
        return false;
    }

    return tile_solid(room, row, col);
}

// ponto do retangulo mais perto do centro do circulo
static bool circle_hits_rect(float x, float y, float r, float x0, float y0, float x1, float y1)
{
    float nx = fminf(fmaxf(x, x0), x1);
    float ny = fminf(fmaxf(y, y0), y1);

    return (x - nx) * (x - nx) + (y - ny) * (y - ny) < r * r;
}

// a valvula que fecha em cima do nanobo nao pode prendê-lo (02/12): a carência
// cobre a coluna (ou a fileira) inteira de valvas, nao so o tile do centro, e
// o empurrao nao o joga na parede vizinha. a marca so nasce com o centro dentro
// de uma valva fechada, entao ela continua solida para quem chega de fora
static int valve_grace_room = -1;
static int valve_grace_row0 = -1;
static int valve_grace_row1 = -1;
static int valve_grace_col0 = -1;
static int valve_grace_col1 = -1;

static bool player_in_valve_grace(void)
{
    float ox;
    float oy;

    if (valve_grace_room == -1)
    {
        return false;
    }

    ox = level_room_origin_x(valve_grace_room);
    oy = level_room_origin_y(valve_grace_room);

    return circle_hits_rect(player.x, player.y, (float)PLAYER_RADIUS,
        ox + (float)valve_grace_col0 * (float)TILE,
        oy + (float)valve_grace_row0 * (float)TILE,
        ox + (float)(valve_grace_col1 + 1) * (float)TILE,
        oy + (float)(valve_grace_row1 + 1) * (float)TILE);
}

static bool tile_is_valve_grace(int room, int row, int col)
{
    return valve_grace_room == room && room_tile_is_valve(room, row, col)
        && row >= valve_grace_row0 && row <= valve_grace_row1
        && col >= valve_grace_col0 && col <= valve_grace_col1
        && player_in_valve_grace();
}

static bool valve_tile_closed(int room, int row, int col)
{
    return room_tile_is_valve(room, row, col) && !level_valve_open(room, row, col);
}

static void refresh_valve_grace(void)
{
    int room;
    int row;
    int col;
    float ox;
    float oy;

    if (valve_grace_room != -1)
    {
        if (player_in_valve_grace())
        {
            return;
        }

        valve_grace_room = -1;
        valve_grace_row0 = -1;
        valve_grace_row1 = -1;
        valve_grace_col0 = -1;
        valve_grace_col1 = -1;
    }

    room = level_room_at(player.x, player.y);

    if (room_index(room) == -1)
    {
        return;
    }

    ox = level_room_origin_x(room);
    oy = level_room_origin_y(room);
    col = (int)floorf((player.x - ox) / (float)TILE);
    row = (int)floorf((player.y - oy) / (float)TILE);

    if (row < 0 || row >= ROOM_ROWS || col < 0 || col >= ROOM_COLS
        || !valve_tile_closed(room, row, col))
    {
        return;
    }

    // a coluna (ou a fileira) continua de valvas fechadas inteira fica tolerada
    valve_grace_row0 = row;
    valve_grace_row1 = row;
    valve_grace_col0 = col;
    valve_grace_col1 = col;

    while (valve_grace_row0 > 0 && valve_tile_closed(room, valve_grace_row0 - 1, col))
    {
        valve_grace_row0 = valve_grace_row0 - 1;
    }

    while (valve_grace_row1 < ROOM_ROWS - 1 && valve_tile_closed(room, valve_grace_row1 + 1, col))
    {
        valve_grace_row1 = valve_grace_row1 + 1;
    }

    while (valve_grace_col0 > 0 && valve_tile_closed(room, row, valve_grace_col0 - 1))
    {
        valve_grace_col0 = valve_grace_col0 - 1;
    }

    while (valve_grace_col1 < ROOM_COLS - 1 && valve_tile_closed(room, row, valve_grace_col1 + 1))
    {
        valve_grace_col1 = valve_grace_col1 + 1;
    }

    valve_grace_room = room;

    // a valvula fechou na cara do nanobo: a primeira de cada tipo na partida
    // ganha a linha de consolidacao (02/12)
    valve_consolidation(rooms[room].grid[row][col] == 'S');
}

static bool circle_hits_solid_ex(float x, float y, float r, bool player_circle, bool valves_solid)
{
    int room = level_room_at(x, y);
    float ox;
    float oy;
    int row0;
    int row1;
    int col0;
    int col1;
    int row;
    int col;

    if (room == -1)
    {
        return true;
    }

    ox = level_room_origin_x(room);
    oy = level_room_origin_y(room);
    col0 = (int)floorf((x - r - ox) / (float)TILE);
    col1 = (int)floorf((x + r - ox) / (float)TILE);
    row0 = (int)floorf((y - r - oy) / (float)TILE);
    row1 = (int)floorf((y + r - oy) / (float)TILE);

    for (row = row0; row <= row1; row++)
    {
        for (col = col0; col <= col1; col++)
        {
            float tx;
            float ty;

            if (row < 0 || row >= ROOM_ROWS || col < 0 || col >= ROOM_COLS)
            {
                continue;
            }

            if (!tile_solid(room, row, col))
            {
                continue;
            }

            if (!valves_solid && room_tile_is_valve(room, row, col))
            {
                continue;
            }

            if (player_circle && tile_is_valve_grace(room, row, col))
            {
                continue;
            }

            tx = ox + (float)col * (float)TILE;
            ty = oy + (float)row * (float)TILE;

            if (circle_hits_rect(x, y, r, tx, ty, tx + (float)TILE, ty + (float)TILE))
            {
                return true;
            }
        }
    }

    return false;
}

bool circle_hits_solid(float x, float y, float r)
{
    // consulta de alcance (planejamento, testes, IA): a valvula e uma porta que
    // abre no ritmo, nao uma parede permanente; quem colide de verdade e o
    // point_in_solid/push_out_of_solids, que seguem vendo a valvula fechada
    return circle_hits_solid_ex(x, y, r, false, false);
}

// porta fechada encostada no circulo: o jato do chefe nao empurra o nanobo
// para dentro dela (02/12)
bool level_circle_hits_closed_door(float x, float y, float r)
{
    int room = level_room_at(x, y);
    float ox;
    float oy;
    int row0;
    int row1;
    int col0;
    int col1;
    int row;
    int col;

    if (room_index(room) == -1)
    {
        return false;
    }

    ox = level_room_origin_x(room);
    oy = level_room_origin_y(room);
    col0 = (int)floorf((x - r - ox) / (float)TILE);
    col1 = (int)floorf((x + r - ox) / (float)TILE);
    row0 = (int)floorf((y - r - oy) / (float)TILE);
    row1 = (int)floorf((y + r - oy) / (float)TILE);

    for (row = row0; row <= row1; row++)
    {
        for (col = col0; col <= col1; col++)
        {
            float tx;
            float ty;

            if (row < 0 || row >= ROOM_ROWS || col < 0 || col >= ROOM_COLS
                || rooms[room].grid[row][col] != 'D'
                || level_door_open(room, row, col))
            {
                continue;
            }

            tx = ox + (float)col * (float)TILE;
            ty = oy + (float)row * (float)TILE;

            if (circle_hits_rect(x, y, r, tx, ty, tx + (float)TILE, ty + (float)TILE))
            {
                return true;
            }
        }
    }

    return false;
}

// tira o circulo de dentro de um retangulo pelo caminho mais curto
static void push_out_of_rect(float* x, float* y, float r, float x0, float y0, float x1, float y1)
{
    float nx = fminf(fmaxf(*x, x0), x1);
    float ny = fminf(fmaxf(*y, y0), y1);
    float dx = *x - nx;
    float dy = *y - ny;
    float d2 = dx * dx + dy * dy;

    if (d2 >= r * r)
    {
        return;
    }

    if (d2 > 0.000001f)
    {
        float d = sqrtf(d2);

        *x = nx + dx / d * r;
        *y = ny + dy / d * r;
    }
    else
    {
        float left = *x - x0;
        float right = x1 - *x;
        float top = *y - y0;
        float bottom = y1 - *y;
        float best = fminf(fminf(left, right), fminf(top, bottom));

        if (best == left)
        {
            *x = x0 - r;
        }
        else if (best == right)
        {
            *x = x1 + r;
        }
        else if (best == top)
        {
            *y = y0 - r;
        }
        else
        {
            *y = y1 + r;
        }
    }
}

// centro do tile livre mais perto de (x, y) dentro da sala; prefere um onde o
// circulo cabe inteiro. o canto da sala e parede: prender o ponto la deixava o
// nanobo dentro da borda (QA de 01/12). para o nanobo, a valvula fechada conta
// como solida e o empate vai para o lado do fluxo, nunca para tras dele (02/12);
// os outros corpos mantem a regra antiga, que a luta ja estava calibrada nela
static bool nearest_free_tile(int room, float x, float y, float r, bool player_body,
    float* out_x, float* out_y)
{
    float ox;
    float oy;
    float flow_x;
    float flow_y;
    float best = 1.0e30f;
    float best_downstream = 0.0f;
    float closest = 1.0e30f;
    float fallback_x = 0.0f;
    float fallback_y = 0.0f;
    bool found = false;
    bool fallback = false;
    int row;
    int col;

    if (room_index(room) == -1)
    {
        return false;
    }

    ox = level_room_origin_x(room);
    oy = level_room_origin_y(room);
    level_room_flow(room, &flow_x, &flow_y);

    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            float cx = ox + (float)col * (float)TILE + (float)TILE / 2.0f;
            float cy = oy + (float)row * (float)TILE + (float)TILE / 2.0f;
            float dx = cx - x;
            float dy = cy - y;
            float d2 = dx * dx + dy * dy;

            if (tile_solid(room, row, col))
            {
                continue;
            }

            // chao livre mas estreito demais para o raio: fica de reserva
            if (!fallback || d2 < closest)
            {
                fallback = true;
                closest = d2;
                fallback_x = cx;
                fallback_y = cy;
            }

            if (player_body)
            {
                // a valvula fechada e solida aqui: o nanobo nunca volta para
                // dentro de uma; no empate, o ponto a jusante ganha (02/12)
                if (!circle_hits_solid_ex(cx, cy, r, false, true))
                {
                    float downstream = dx * flow_x + dy * flow_y;

                    if (!found || d2 < best - 0.01f
                        || (d2 <= best + 0.01f && downstream > best_downstream))
                    {
                        found = true;
                        best = d2;
                        best_downstream = downstream;
                        *out_x = cx;
                        *out_y = cy;
                    }
                }
            }
            else if (!circle_hits_solid(cx, cy, r) && (!found || d2 < best))
            {
                found = true;
                best = d2;
                *out_x = cx;
                *out_y = cy;
            }
        }
    }

    if (!found && fallback)
    {
        *out_x = fallback_x;
        *out_y = fallback_y;
        found = true;
    }

    return found;
}

void push_out_of_solids(float* x, float* y, float r)
{
    int pass;
    bool player_circle;

    if (!isfinite(*x) || !isfinite(*y))
    {
        *x = level_room_origin_x(current_room) + (float)ROOM_PX_W / 2.0f;
        *y = level_room_origin_y(current_room) + (float)ROOM_PX_H / 2.0f;
    }

    // quem passa as coordenadas do nanobo tem a valvula tolerada do 02/12
    player_circle = *x == player.x && *y == player.y && r == (float)PLAYER_RADIUS;

    if (player_circle)
    {
        refresh_valve_grace();
    }

    // centro dentro de parede: o empurrao por tile andaria de lado ao longo da
    // fileira de paredes; o tile livre mais perto resolve de uma vez (QA de 01/12)
    if (point_in_solid(*x, *y))
    {
        float nx = *x;
        float ny = *y;

        if (nearest_free_tile(level_room_at(*x, *y), *x, *y, r, player_circle, &nx, &ny)
            || nearest_free_tile(current_room, *x, *y, r, player_circle, &nx, &ny))
        {
            *x = nx;
            *y = ny;
        }

        return;
    }

    for (pass = 0; pass < 3; pass++)
    {
        int room = level_room_at(*x, *y);
        float ox;
        float oy;
        int row0;
        int row1;
        int col0;
        int col1;
        int row;
        int col;

        // centro fora de qualquer sala: volta para o chao livre mais perto da
        // sala atual (o mundo nao tem chao fora da grade e o canto e parede)
        if (room == -1)
        {
            float nx = *x;
            float ny = *y;

            if (!nearest_free_tile(current_room, *x, *y, r, player_circle, &nx, &ny))
            {
                return;
            }

            *x = nx;
            *y = ny;
            continue;
        }

        if (!circle_hits_solid_ex(*x, *y, r, player_circle, true))
        {
            return;
        }

        ox = level_room_origin_x(room);
        oy = level_room_origin_y(room);
        col0 = (int)floorf((*x - r - ox) / (float)TILE);
        col1 = (int)floorf((*x + r - ox) / (float)TILE);
        row0 = (int)floorf((*y - r - oy) / (float)TILE);
        row1 = (int)floorf((*y + r - oy) / (float)TILE);

        for (row = row0; row <= row1; row++)
        {
            for (col = col0; col <= col1; col++)
            {
                float tx;
                float ty;

                if (row < 0 || row >= ROOM_ROWS || col < 0 || col >= ROOM_COLS)
                {
                    continue;
                }

                if (!tile_solid(room, row, col))
                {
                    continue;
                }

                if (player_circle && tile_is_valve_grace(room, row, col))
                {
                    continue;
                }

                tx = ox + (float)col * (float)TILE;
                ty = oy + (float)row * (float)TILE;
                push_out_of_rect(x, y, r, tx, ty, tx + (float)TILE, ty + (float)TILE);
            }
        }
    }

    // tres voltas nao bastaram (canto fundo ou parede dupla): o centro do tile
    // livre mais perto e o unico lugar garantido fora dos solidos
    if (circle_hits_solid_ex(*x, *y, r, player_circle, true) || level_room_at(*x, *y) == -1)
    {
        float nx = *x;
        float ny = *y;
        int room = level_room_at(*x, *y);

        if (room_index(room) == -1)
        {
            room = current_room;
        }

        if (nearest_free_tile(room, *x, *y, r, player_circle, &nx, &ny))
        {
            *x = nx;
            *y = ny;
        }
    }
}

// rede de seguranca do nanobo: com o centro em parede ou fora da sala atual
// (e fora do vao de uma porta), ele vai para o chao livre mais perto
void level_keep_player_in_room(void)
{
    int room = level_room_at(player.x, player.y);
    float x = player.x;
    float y = player.y;

    if (room != -1 && !point_in_solid(x, y)
        && (room == current_room || level_tile_at(x, y) == TILE_DOOR))
    {
        return;
    }

    if (!nearest_free_tile(current_room, x, y, (float)PLAYER_RADIUS, true, &x, &y))
    {
        return;
    }

    player.x = x;
    player.y = y;
    player.vx = 0.0f;
    player.vy = 0.0f;
}

bool level_door_open(int room, int row, int col)
{
    int gx;
    int gy;
    int dr = 0;
    int dc = 0;
    int neighbour;

    if (room_index(room) == -1 || row < 0 || row >= ROOM_ROWS || col < 0 || col >= ROOM_COLS)
    {
        return false;
    }

    if (rooms[room].grid[row][col] != 'D' || room_state[room].locked)
    {
        return false;
    }

    if (row == 0)
    {
        dr = -1;
    }
    else if (row == ROOM_ROWS - 1)
    {
        dr = 1;
    }

    if (col == 0)
    {
        dc = -1;
    }
    else if (col == ROOM_COLS - 1)
    {
        dc = 1;
    }

    // porta no meio da sala nao liga nada: so abre se a sala nao esta travada
    if (dr == 0 && dc == 0)
    {
        return true;
    }

    gx = rooms[room].gx + dc;
    gy = rooms[room].gy + dr;
    neighbour = room_at_grid(gx, gy);

    if (neighbour == -1)
    {
        return false;
    }

    return !room_state[neighbour].locked;
}

bool level_valve_open(int room, int row, int col)
{
    bool semilunar;
    float phase;

    if (room_index(room) == -1 || row < 0 || row >= ROOM_ROWS || col < 0 || col >= ROOM_COLS)
    {
        return false;
    }

    if (!room_tile_is_valve(room, row, col))
    {
        return false;
    }

    // o 'V' antigo abre como a A: as salas dos outros orgaos seguem funcionando
    semilunar = rooms[room].grid[row][col] == 'S';
    phase = cardiac_phase();

    if (semilunar)
    {
        // semilunar: da expulsao da sistole ao fim dela, fora do instante
        // isovolumetrico (02/12)
        return phase >= CARDIAC_ISOVOLUMETRIC && phase < CARDIAC_SYSTOLE_END;
    }

    // atrioventricular: a diastole inteira, depois do instante isovolumetrico
    return phase >= CARDIAC_SYSTOLE_END + CARDIAC_ISOVOLUMETRIC;
}

bool level_room_has_valve(int room)
{
    int row;
    int col;

    if (room_index(room) == -1)
    {
        return false;
    }

    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            if (room_tile_is_valve(room, row, col))
            {
                return true;
            }
        }
    }

    return false;
}

void level_cut(int room, int row, int col)
{
    if (room_index(room) == -1 || row < 0 || row >= ROOM_ROWS || col < 0 || col >= ROOM_COLS)
    {
        return;
    }

    if (rooms[room].grid[row][col] == 'C')
    {
        rooms[room].grid[row][col] = '.';
    }
}

bool level_room_locked(int room)
{
    if (room_index(room) == -1)
    {
        return false;
    }

    return room_state[room].locked;
}

bool level_room_contained(int room)
{
    if (room_index(room) == -1)
    {
        return false;
    }

    return room_state[room].contained;
}

// puzzle da sala ja resolvido: a instrucao do desafio para de aparecer (02/12)
bool level_room_solved(int room)
{
    if (room_index(room) == -1)
    {
        return false;
    }

    return room_state[room].puzzle_solved;
}

// calma ao entrar na sala (02/12)
bool level_room_calm(void)
{
    return room_calm_timer > 0.0f;
}

// QA: a calma da entrada termina agora, para o teste que mede o alerta
void level_clear_room_calm(void)
{
    room_calm_timer = 0.0f;
}


bool level_room_visited(int room)
{
    if (room_index(room) == -1)
    {
        return false;
    }

    return room_state[room].visited;
}

static bool room_only_resistant(int room);
static void isolate_resistants(int room);
static void contain_room(int room);

void level_set_puzzle_solved(int room)
{
    if (room_index(room) == -1)
    {
        return;
    }

    room_state[room].puzzle_solved = true;

    if (room == current_room && room_state[room].locked)
    {
        bool isolated = room_only_resistant(room);

        if (isolated)
        {
            isolate_resistants(room);
        }

        contain_room(room);

        if (isolated)
        {
            show_feedback("a equipe isolou as resistentes: <x:-15 vitais cada>");
        }
    }
}

// QA e chefe: a sala cai contida e as portas abrem, sem esperar o relogio
void level_contain_room(int room)
{
    if (room_index(room) == -1)
    {
        return;
    }

    room_state[room].contained = true;
    room_state[room].locked = false;
    room_state[room].puzzle_solved = true;
}

// ameaca que conta para a trava: a escondida com relogio conta, a dormente sem
// relogio nao (spec §5.1); celula e aliado nunca contam. Devolve se a sala esta
// limpa e, por referencia, se so sobraram resistentes sem Reserva.
static bool room_clear_state(int room, bool* only_resistant_out)
{
    int found = 0;
    bool only_resistant = true;
    int i;

    *only_resistant_out = false;

    if (room_index(room) == -1)
    {
        return true;
    }

    for (i = 0; i < agents_total(); i++)
    {
        if (!agents[i].active || agents[i].species == SPECIES_CELL || agents[i].ally
            || agents[i].stage == STAGE_DORMANT)
        {
            continue;
        }

        found = found + 1;

        if (!species_is_bacterium(agents[i].species) || !agents[i].resistant)
        {
            only_resistant = false;
        }
    }

    for (i = 0; i < MAX_ENEMY_SHOTS; i++)
    {
        if (enemy_shots[i].active
            && (enemy_shots[i].kind == SHOT_VIRION || enemy_shots[i].kind == SHOT_SPORE)
            && level_room_at(enemy_shots[i].x, enemy_shots[i].y) == room)
        {
            found = found + 1;
            only_resistant = false;
        }
    }

    if (found == 0)
    {
        return true;
    }

    // so resistentes e a Reserva acabou: a equipe isola, como no D1
    *only_resistant_out = only_resistant && reserve_charges_left() == 0;
    return *only_resistant_out;
}

static bool room_clear(int room)
{
    bool only_resistant;

    return room_clear_state(room, &only_resistant);
}

static bool room_only_resistant(int room)
{
    bool only_resistant;

    room_clear_state(room, &only_resistant);
    return only_resistant;
}

// a equipe isola as resistentes da sala: cada uma sai de cena e custa vitais
static void isolate_resistants(int room)
{
    int i;

    (void)room;

    for (i = 0; i < agents_total(); i++)
    {
        if (!agents[i].active || agents[i].species == SPECIES_CELL || agents[i].ally
            || agents[i].stage == STAGE_DORMANT)
        {
            continue;
        }

        agents[i].active = false;
        progress.resistants_isolated = progress.resistants_isolated + 1;
        patient_vitals = fmaxf(patient_vitals - RESISTANT_ISOLATION_VITALS, 0.0f);
    }

}

// a sala cai contida e as portas abrem; a saida X so abre na sala que tem uma
static void contain_room(int room)
{
    bool was_locked = room_state[room].locked;

    room_state[room].locked = false;
    room_state[room].contained = true;

    if (was_locked)
    {
        gameplay_sfx(SFX_EVENT_DOOR);
    }

    // so a sala que estava travada avisa: entrada, item e posto nascem
    // contidos e nao mostram "sala contida" (QA de 01/12)
    if (was_locked && room_has_exit(room))
    {
        show_feedback("sala contida: a passagem abriu");
    }
    else if (was_locked)
    {
        show_feedback("sala contida: siga para a próxima");
    }
}

// guarda os agentes da sala que o nanobo esta deixando
static void save_room_agents(void)
{
    int count;
    int i;

    if (room_index(current_room) == -1)
    {
        return;
    }

    count = agents_total();

    if (count > MAX_AGENTS)
    {
        count = MAX_AGENTS;
    }

    for (i = 0; i < count; i++)
    {
        room_state[current_room].saved[i] = agents[i];
    }

    room_state[current_room].agent_count = count;
    room_state[current_room].agent_initial = agents_initial();
    room_state[current_room].has_agents = true;
}

// tira os tiros e perigos da sala anterior: so a sala atual roda
static void clear_transients(void)
{
    int i;

    for (i = 0; i < MAX_PROJECTILES; i++)
    {
        projectiles[i].active = false;
    }

    for (i = 0; i < MAX_ENEMY_SHOTS; i++)
    {
        enemy_shots[i].active = false;
    }

    for (i = 0; i < MAX_HAZARDS; i++)
    {
        hazards[i].active = false;
    }
}

// instrucao de uma linha de cada puzzle, mostrada ao entrar na sala (02/12):
// o que fazer e com qual tecla ou arma; a sala de puzzle nao fica so no aviso
// generico de "resolva o desafio"
static const char* puzzle_instruction(int puzzle)
{
    switch ((PuzzleKind)puzzle)
    {
        case PUZZLE_GRAM:
            return "na estação: [E]; 1, 2, segure o 3 no álcool e o 4 conclui";
        case PUZZLE_ZN:
            return "na estação: [E]; 1, 2, segure o 3 e o 4 revela o BAAR";
        case PUZZLE_HIDDEN:
            return "use o <wT:Ataque T> nas células infectadas desta sala";
        case PUZZLE_PLASMID:
            return "corte o pilus com o <wR:Bisturi> antes da passagem";
        case PUZZLE_CYCLE:
            return "trate as hemácias com o <wS:Esquizonticida> antes do ciclo";
        case PUZZLE_HYPHA:
            return "destrua a colônia com a <wF:Perfuração> antes da hifa";
        case PUZZLE_INTERCEPT:
            return "intercepte os tripomastigotas antes das células marcadas";
        default:
            return "resolva o desafio da sala para seguir";
    }
}

// a instrucao da sala de puzzle, para o aviso "desafio:" reconhecer so ela (QA de 02/12)
const char* level_puzzle_instruction(int room)
{
    if (room_index(room) == -1 || rooms[room].type != ROOM_PUZZLE)
    {
        return NULL;
    }

    return puzzle_instruction(rooms[room].puzzle);
}

static void enter_room(int room)
{
    if (room_index(room) == -1)
    {
        return;
    }

    current_room = room;
    room_state[room].visited = true;

    // calma ao entrar (02/12): os inimigos da sala esperam 2 s
    room_calm_timer = ROOM_CALM_TIME;
    clear_transients();

    if (room_state[room].has_agents)
    {
        room_agents_restore(room_state[room].saved, room_state[room].agent_count,
            room_state[room].agent_initial);
    }
    else if (room_state[room].contained)
    {
        room_agents_restore(NULL, 0, 0);
    }
    else
    {
        place_room_agents(room);
        room_state[room].agent_count = agents_total();
        room_state[room].agent_initial = agents_initial();
        room_state[room].has_agents = true;
    }

    // puzzle da sala (Task 9): a sala ainda nao resolvida comeca o desafio ao
    // entrar, ja com os agentes dela no lugar; a resolvida nao reabre
    puzzle_reset();

    if (room_state[room].contained)
    {
        return;
    }

    if (rooms[room].puzzle != PUZZLE_NONE && !room_state[room].puzzle_solved)
    {
        puzzle_start(room, (PuzzleKind)rooms[room].puzzle);
    }

    if (rooms[room].type == ROOM_COMBAT)
    {
        if (room_clear(room))
        {
            bool isolated = room_only_resistant(room);

            if (isolated)
            {
                isolate_resistants(room);
            }

            contain_room(room);

            if (isolated)
            {
                show_feedback("a equipe isolou as resistentes: <x:-15 vitais cada>");
            }
        }
        else
        {
            // a fala BARK_ROOM_LOCKED e quem avisa; o toast duplicava a mesma
            // mensagem do gameplay na entrada da sala (Task 7)
            room_state[room].locked = true;
            gameplay_sfx(SFX_EVENT_DOOR);
        }

        return;
    }

    if (rooms[room].type == ROOM_PUZZLE)
    {
        if (room_state[room].puzzle_solved)
        {
            contain_room(room);
        }
        else
        {
            room_state[room].locked = true;
            gameplay_sfx(SFX_EVENT_DOOR);
            show_feedback(puzzle_instruction(rooms[room].puzzle));
        }

        return;
    }

    if (rooms[room].type == ROOM_BOSS)
    {
        // idem: a fala da sala travada cobre o chefe, sem repetir o toast
        room_state[room].locked = true;
        gameplay_sfx(SFX_EVENT_DOOR);
        return;
    }

    // entrada, item, posto e recompensa nunca travam nem contam como contidas
}

static bool install_rooms(const RoomDef* parsed, int n)
{
    int i;

    if (n < 0 || n > LEVEL_MAX_ROOMS)
    {
        return false;
    }

    level_unload();
    room_count = n;

    for (i = 0; i < n; i++)
    {
        rooms[i] = parsed[i];
    }

    clear_runtime();
    return true;
}

static char* read_file(const char* path)
{
    FILE* file = NULL;
    long size;
    size_t got;
    char* text;

    if (fopen_s(&file, path, "rb") != 0 || file == NULL)
    {
        return NULL;
    }

    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return NULL;
    }

    size = ftell(file);

    if (size < 0)
    {
        fclose(file);
        return NULL;
    }

    rewind(file);
    text = (char*)malloc((size_t)size + 1);

    if (text == NULL)
    {
        fclose(file);
        return NULL;
    }

    got = fread(text, 1, (size_t)size, file);
    text[got] = '\0';
    fclose(file);

    return text;
}

// sala da lista de parse pelo par gx,gy; -1 quando nao existe
static int find_room_in_list(const RoomDef* list, int n, int gx, int gy)
{
    int i;

    for (i = 0; i < n; i++)
    {
        if (list[i].gx == gx && list[i].gy == gy)
        {
            return i;
        }
    }

    return -1;
}

// valida o conjunto antes de instalar: grades repetidas e cada D de borda com
// a sala vizinha existente e o D espelhado na borda dela (contrato §1.2)
static bool validate_room_set(const RoomDef* list, int n, char* err, int err_len)
{
    int i;
    int j;

    for (i = 0; i < n; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (list[i].gx == list[j].gx && list[i].gy == list[j].gy)
            {
                snprintf(err, (size_t)err_len, "couldn't parse: sala %s repete a grade %d %d",
                    list[i].name, list[i].gx, list[i].gy);
                return false;
            }
        }
    }

    for (i = 0; i < n; i++)
    {
        int row;
        int col;

        for (row = 0; row < ROOM_ROWS; row++)
        {
            for (col = 0; col < ROOM_COLS; col++)
            {
                bool top;
                bool bottom;
                bool left;
                bool right;
                int ngx;
                int ngy;
                int mr;
                int mc;
                int neighbour;

                if (list[i].grid[row][col] != 'D')
                {
                    continue;
                }

                top = row == 0;
                bottom = row == ROOM_ROWS - 1;
                left = col == 0;
                right = col == ROOM_COLS - 1;

                if (!top && !bottom && !left && !right)
                {
                    snprintf(err, (size_t)err_len, "couldn't parse: sala %s tem porta D fora da borda",
                        list[i].name);
                    return false;
                }

                if ((top || bottom) && (left || right))
                {
                    snprintf(err, (size_t)err_len, "couldn't parse: sala %s tem porta D no canto",
                        list[i].name);
                    return false;
                }

                ngx = list[i].gx;
                ngy = list[i].gy;
                mr = row;
                mc = col;

                if (top)
                {
                    ngy = ngy - 1;
                    mr = ROOM_ROWS - 1;
                }
                else if (bottom)
                {
                    ngy = ngy + 1;
                    mr = 0;
                }
                else if (left)
                {
                    ngx = ngx - 1;
                    mc = ROOM_COLS - 1;
                }
                else
                {
                    ngx = ngx + 1;
                    mc = 0;
                }

                neighbour = find_room_in_list(list, n, ngx, ngy);

                if (neighbour == -1)
                {
                    snprintf(err, (size_t)err_len,
                        "couldn't parse: sala %s tem porta D sem sala vizinha", list[i].name);
                    return false;
                }

                if (list[neighbour].grid[mr][mc] != 'D')
                {
                    snprintf(err, (size_t)err_len,
                        "couldn't parse: sala %s tem porta D sem par na sala %s",
                        list[i].name, list[neighbour].name);
                    return false;
                }
            }
        }
    }

    return true;
}

bool level_load_organ(int organ)
{
    RoomDef parsed[LEVEL_MAX_ROOMS];
    char err[128];
    int n;
    int i;

    level_unload();

    if (organ < 0 || organ >= PHASE_COUNT)
    {
        return false;
    }

    n = phases[organ].room_count;

    if (phases[organ].room_files == NULL || n <= 0)
    {
        printf("organ %d has no rooms\n", organ);
        return false;
    }

    if (n > LEVEL_MAX_ROOMS)
    {
        printf("organ %d has too many rooms\n", organ);
        return false;
    }

    for (i = 0; i < n; i++)
    {
        char* text = read_file(phases[organ].room_files[i]);

        if (text == NULL)
        {
            printf("couldn't open room %s\n", phases[organ].room_files[i]);
            level_unload();
            return false;
        }

        if (!level_parse_room(text, &parsed[i], err, (int)sizeof(err)))
        {
            printf("couldn't parse room %s: %s\n", phases[organ].room_files[i], err);
            free(text);
            level_unload();
            return false;
        }

        free(text);
    }

    if (!validate_room_set(parsed, n, err, (int)sizeof(err)))
    {
        printf("couldn't load organ %d: %s\n", organ, err);
        level_unload();
        return false;
    }

    return install_rooms(parsed, n);
}

bool level_load_rooms_from_text(const char* const* texts, int n)
{
    RoomDef parsed[LEVEL_MAX_ROOMS];
    char err[128];
    int i;

    if (texts == NULL || n <= 0 || n > LEVEL_MAX_ROOMS)
    {
        return false;
    }

    for (i = 0; i < n; i++)
    {
        if (!level_parse_room(texts[i], &parsed[i], err, (int)sizeof(err)))
        {
            printf("couldn't parse room %d: %s\n", i, err);
            level_unload();
            return false;
        }
    }

    if (!validate_room_set(parsed, n, err, (int)sizeof(err)))
    {
        printf("couldn't load rooms: %s\n", err);
        level_unload();
        return false;
    }

    return install_rooms(parsed, n);
}

void level_set_current_room(int room)
{
    if (room_index(room) == -1)
    {
        return;
    }

    if (room == current_room)
    {
        return;
    }

    if (room_index(current_room) != -1)
    {
        save_room_agents();
    }

    // o gancho de teste troca a sala sem transicao; se o nanobo ficou na sala
    // antiga, ele vai para o @ (ou o centro) da nova, para a simulacao nao
    // confundir a troca com uma porta cruzada
    if (level_room_at(player.x, player.y) != room)
    {
        int row;
        int col;
        bool found = false;

        for (row = 0; row < ROOM_ROWS && !found; row++)
        {
            for (col = 0; col < ROOM_COLS && !found; col++)
            {
                if (rooms[room].grid[row][col] == '@')
                {
                    player.x = level_room_origin_x(room)
                        + (float)col * (float)TILE + (float)TILE / 2.0f;
                    player.y = level_room_origin_y(room)
                        + (float)row * (float)TILE + (float)TILE / 2.0f;
                    found = true;
                }
            }
        }

        if (!found)
        {
            player.x = level_room_origin_x(room) + (float)ROOM_PX_W / 2.0f;
            player.y = level_room_origin_y(room) + (float)ROOM_PX_H / 2.0f;
        }

        player.vx = 0.0f;
        player.vy = 0.0f;
        push_out_of_solids(&player.x, &player.y, (float)PLAYER_RADIUS);
    }

    transition_active = false;
    transition_time = 0.0f;
    enter_room(room);
}

int level_room_count(void)
{
    return room_count;
}

const RoomDef* level_room(int i)
{
    if (room_index(i) == -1)
    {
        return NULL;
    }

    return &rooms[i];
}

int level_current_room(void)
{
    return current_room;
}

static void position_player_at_door(int from, int to)
{
    float ox = level_room_origin_x(to);
    float oy = level_room_origin_y(to);
    float margin = (float)TILE + (float)PLAYER_RADIUS + 1.0f;
    bool boss_room = rooms[to].type == ROOM_BOSS;
    float depth = boss_room ? BOSS_ENTRY_DEPTH : margin;

    if (rooms[to].gx > rooms[from].gx)
    {
        player.x = ox + depth;
        player.y = fminf(fmaxf(player.y, oy + margin), oy + (float)ROOM_PX_H - margin);
    }
    else if (rooms[to].gx < rooms[from].gx)
    {
        player.x = ox + (float)ROOM_PX_W - depth;
        player.y = fminf(fmaxf(player.y, oy + margin), oy + (float)ROOM_PX_H - margin);
    }
    else if (rooms[to].gy > rooms[from].gy)
    {
        player.x = fminf(fmaxf(player.x, ox + margin), ox + (float)ROOM_PX_W - margin);
        player.y = oy + depth;
    }
    else
    {
        player.x = fminf(fmaxf(player.x, ox + margin), ox + (float)ROOM_PX_W - margin);
        player.y = oy + (float)ROOM_PX_H - depth;
    }

    // na sala do chefe o nanobo nunca nasce sob a faixa de cima (barra de vida
    // e cartao de entrada) nem colado na porta (Task 7, QA de 01/12)
    if (boss_room && player.y < oy + (float)BOSS_ENTRY_TOP)
    {
        player.y = oy + (float)BOSS_ENTRY_TOP;
    }

    player.vx = 0.0f;
    player.vy = 0.0f;
    push_out_of_solids(&player.x, &player.y, (float)PLAYER_RADIUS);
}

static void finish_transition(void)
{
    int from = transition_from;
    int to = transition_to;

    if (room_index(from) == -1 || room_index(to) == -1)
    {
        transition_active = false;
        return;
    }

    save_room_agents();
    position_player_at_door(from, to);
    transition_active = false;
    transition_time = 0.0f;
    enter_room(to);

    // o aviso da sala (02/12): a sala antes do chefe aponta a valva com vegetacao
    if (rooms[to].notice[0] != '\0')
    {
        show_feedback(rooms[to].notice);
    }

    // a sala do chefe acorda ao entrar: afasta o nanobo do corpo e da a folga
    boss_entry_grace();
}

void level_update(float dt)
{
    int here;
    int to;

    if (transition_active)
    {
        transition_time = transition_time + dt;

        if (transition_time >= ROOM_TRANSITION_TIME)
        {
            transition_time = ROOM_TRANSITION_TIME;
            finish_transition();
        }

        // a camera tambem desliza quando a Task 5 chama level_update sozinho
        // durante uma conversa; o update_camera do gameplay repete o valor
        {
            float p = fminf(transition_time / ROOM_TRANSITION_TIME, 1.0f);

            camera.x = level_room_origin_x(transition_from)
                + (level_room_origin_x(transition_to) - level_room_origin_x(transition_from)) * p;
            camera.y = level_room_origin_y(transition_from)
                + (level_room_origin_y(transition_to) - level_room_origin_y(transition_from)) * p;
        }

        return;
    }

    // a calma da entrada corre com a simulacao e so depois da transicao (02/12)
    if (room_calm_timer > 0.0f)
    {
        room_calm_timer = room_calm_timer - dt;

        if (room_calm_timer < 0.0f)
        {
            room_calm_timer = 0.0f;
        }
    }

    if (room_index(current_room) == -1)
    {
        return;
    }

    // sala de combate travada sem ameaca: contida, as portas abrem e ela nunca
    // mais trava. puzzle espera level_set_puzzle_solved; chefe, level_contain_room
    if (room_state[current_room].locked && rooms[current_room].type == ROOM_COMBAT
        && room_clear(current_room))
    {
        bool isolated = room_only_resistant(current_room);

        if (isolated)
        {
            isolate_resistants(current_room);
        }

        contain_room(current_room);

        if (isolated)
        {
            show_feedback("a equipe isolou as resistentes: <x:-15 vitais cada>");
        }
    }

    // cruzou a borda por uma porta aberta: a tela desliza para a sala vizinha
    here = level_room_at(player.x, player.y);

    if (here != -1 && here != current_room)
    {
        to = here;
        transition_active = true;
        transition_time = 0.0f;
        transition_from = current_room;
        transition_to = to;
        gameplay_sfx(SFX_EVENT_TRANSITION);
    }
}

bool level_transition_active(void)
{
    return transition_active;
}

float level_transition_progress(void)
{
    if (!transition_active)
    {
        return 0.0f;
    }

    return fminf(transition_time / ROOM_TRANSITION_TIME, 1.0f);
}

int level_transition_from(void)
{
    return transition_from;
}

int level_transition_to(void)
{
    return transition_to;
}

// a saida do orgao abre quando a sala do chefe cai; sem chefe (Task 7), a
// sala que tem o X abre quando esta contida
bool level_exit_open(void)
{
    return room_exit_open(current_room);
}

bool level_player_on_exit(void)
{
    int room = current_room;
    int row;
    int col;
    float ox;
    float oy;

    if (room_index(room) == -1 || !level_exit_open())
    {
        return false;
    }

    ox = level_room_origin_x(room);
    oy = level_room_origin_y(room);

    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            float tx;
            float ty;

            if (rooms[room].grid[row][col] != 'X')
            {
                continue;
            }

            tx = ox + (float)col * (float)TILE;
            ty = oy + (float)row * (float)TILE;

            // a parede ao lado do X pode empurrar o nanobo um tile para fora do
            // tile da saida: chegar a um tile dela conta como chegada (QA de 01/12)
            if (circle_hits_rect(player.x, player.y,
                (float)(PLAYER_RADIUS + TILE), tx, ty,
                tx + (float)TILE, ty + (float)TILE))
            {
                return true;
            }
        }
    }

    return false;
}
