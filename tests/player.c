#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../engine/engine.h"
#include "../generator.h"
#include "../mont.h"
#include "../player.h"

enum { COLS = 16, ROWS = 16 };
static int tiles[ROWS][COLS];
static map_t room = { .width = COLS, .height = ROWS, .tiles = &tiles[0][0] };
static image_t frame = { .width = 64, .height = 80 };
static state_t states[MAX_STATES];

image_t *load_image(char *path)
{
    (void)path;
    return &frame;
}

animation_t *create_animation(image_t **frames, int count, int speed, int looping)
{
    static image_t *first_frame;
    static animation_t animation = { .frames = &first_frame };
    (void)count;
    (void)speed;
    (void)looping;
    first_frame = frames[0];
    return &animation;
}

void register_state(int id, animation_t *animation, action_f first, action_f update)
{
    states[id] = (state_t){animation, first, update};
}

void object_set_state(object_t *obj, int state)
{
    assert(states[state].animation);
    obj->current_state = state;
    obj->state = &states[state];
    if (obj->state->first)
        obj->state->first(obj);
}

map_t *get_map(object_t *point)
{
    return point->pos.x >= 0 && point->pos.x < COLS * TILE_SIZE &&
           point->pos.y >= 0 && point->pos.y < ROWS * TILE_SIZE ? &room : NULL;
}

int get_map_tile(map_t *map, int x, int y)
{
    assert(map == &room && x >= 0 && x < COLS * TILE_SIZE &&
           y >= 0 && y < ROWS * TILE_SIZE);
    return tiles[y / TILE_SIZE][x / TILE_SIZE];
}

static object_t spawn(int state)
{
    memset(tiles, 0, sizeof(tiles));
    object_t obj = { .pos = {2 * TILE_SIZE, 6 * TILE_SIZE - frame.height, 1} };
    object_set_state(&obj, state);
    return obj;
}

// Тот же порядок одного кадра, что в object_update.
static void tick(object_t *obj)
{
    obj->v.y += obj->a.y;
    obj->pos.x += obj->v.x;
    obj->pos.y += obj->v.y;
    if (obj->state->update)
        obj->state->update(obj);
}

static void finish_jump(object_t *obj, int expected)
{
    for (int i = 0; i < 100; i++) {
        if (obj->current_state != PLAYER_JUMP_LEFT && obj->current_state != PLAYER_JUMP_RIGHT)
            break;
        tick(obj);
    }
    assert(obj->current_state == expected);
}

static void empty_below(void)
{
    object_t obj = spawn(PLAYER_STAND_LEFT);
    player_start_jump(&obj);
    int y = obj.pos.y;
    tick(&obj);
    assert(obj.current_state == PLAYER_JUMP_LEFT && obj.pos.y > y);
    int speed = obj.v.y;
    player_start_jump(&obj);
    tick(&obj);
    assert(obj.v.y > speed);
}

static void solid_below(void)
{
    object_t obj = spawn(PLAYER_STAND_RIGHT);
    tiles[6][2] = TILE_PLATFORM;
    int y = obj.pos.y;
    tick(&obj);
    assert(obj.current_state == PLAYER_STAND_RIGHT && obj.pos.y == y);
    player_start_jump(&obj);
    tick(&obj);
    assert(obj.current_state == PLAYER_JUMP_RIGHT && obj.pos.y < y);
    finish_jump(&obj, PLAYER_STAND_RIGHT);
    assert(obj.pos.y == y && obj.v.y == 0 && obj.a.y == 0);
}

static void step_off(void)
{
    object_t obj = spawn(PLAYER_WALK_LEFT);
    tiles[6][3] = TILE_PLATFORM;
    tiles[8][1] = TILE_WALL;
    obj.v.x = -4;
    do {
        tick(&obj);
    } while (obj.current_state == PLAYER_WALK_LEFT && obj.pos.x > 0);
    assert(obj.current_state == PLAYER_JUMP_LEFT && obj.v.y == 0);
    finish_jump(&obj, PLAYER_STAND_LEFT);
    assert(obj.pos.y + frame.height == 8 * TILE_SIZE && obj.v.x == 0);
}

static void fatal_fall(void)
{
    object_t obj = spawn(PLAYER_WALK_RIGHT);
    tiles[6][2] = TILE_PLATFORM;
    for (int col = 0; col < COLS; col++)
        tiles[9][col] = TILE_WALL;
    obj.v.x = 4;
    player_start_jump(&obj);
    finish_jump(&obj, PLAYER_SPLAT);
    // От точки старта до земли три тайла, от вершины прыжка — больше четырёх.
    assert(obj.pos.y + frame.height == 9 * TILE_SIZE && obj.v.y == 0);
}

static void jump_into(int tile, int expected)
{
    object_t obj = spawn(PLAYER_WALK_RIGHT);
    tiles[6][2] = TILE_PLATFORM;
    tiles[4][5] = tile;
    obj.v.x = 4;
    player_start_jump(&obj);
    tick(&obj);
    assert(obj.current_state == PLAYER_JUMP_RIGHT);
    finish_jump(&obj, expected);
    assert(obj.v.x == 0 && obj.a.y == 0);
    if (expected == PLAYER_COLUMN)
        assert(obj.v.y > 0);
    else
        assert(obj.v.y == 0);
}

int main(void)
{
    assert(player_register_states());
    assert(states[PLAYER_JUMP_LEFT].update == player_jump);
    assert(states[PLAYER_JUMP_RIGHT].update == player_jump);
    empty_below();
    solid_below();
    step_off();
    fatal_fall();
    jump_into(TILE_FIRE_3, PLAYER_FIRE);
    jump_into(TILE_ROPE, PLAYER_ROPE);
    jump_into(TILE_COL_LEFT, PLAYER_COLUMN);
    puts("player: 7 сценариев пройдены");
    return 0;
}
