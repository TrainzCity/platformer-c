#include <stdio.h>
#include "player.h"
#include "generator.h"
#include "engine/engine.h"
#include "mont.h"

/// Максимальное число кадров в анимации игрока
#define MAX_FRAMES 16

enum {
    JUMP_SPEED = 11,
    MAX_FALL_SPEED = TILE_SIZE / 2,
    SAFE_FALL_HEIGHT = 4 * TILE_SIZE,
    COLUMN_SPEED = 2
};

// Высота верхней точки текущего прыжка единственного игрока.
static int apex_y;

static int facing_left(const object_t *obj)
{
    return obj->current_state == PLAYER_STAND_LEFT ||
           obj->current_state == PLAYER_WALK_LEFT ||
           obj->current_state == PLAYER_JUMP_LEFT;
}

static void begin_airborne(object_t *obj)
{
    apex_y = obj->pos.y;
    obj->a.y = 1;
}

static void enter_airborne(object_t *obj)
{
    object_set_state(obj, facing_left(obj) ? PLAYER_JUMP_LEFT : PLAYER_JUMP_RIGHT);
}

static int tile_at(int col, int row)
{
    if (col < 0 || row < 0)
        return TILE_EMPTY;
    int x = col * TILE_SIZE;
    int y = row * TILE_SIZE;
    object_t point = { .pos = {x, y, 0} };
    map_t *map = get_map(&point);
    if (!map)
        return TILE_EMPTY;
    return get_map_tile(map, x % (map->width * TILE_SIZE),
                        y % (map->height * TILE_SIZE));
}

static int contact_state(int tile)
{
    switch (tile) {
    case TILE_FIRE_1: case TILE_FIRE_2: case TILE_FIRE_3: case TILE_FIRE_4:
    case TILE_LAVA:
        return PLAYER_FIRE;
    case TILE_ROPE: case TILE_ROPE_START:
        return PLAYER_ROPE;
    case TILE_COL_LEFT: case TILE_COL_RIGHT:
        return PLAYER_COLUMN;
    default:
        return -1;
    }
}

// Деление вниз также для объектов, частично вышедших за границу мира.
static int tile_index(int pixel)
{
    return pixel / TILE_SIZE - (pixel % TILE_SIZE < 0);
}

static int has_floor(const object_t *obj)
{
    image_t *frame = obj->state->animation->frames[0];
    int row = tile_index(obj->pos.y + frame->height);
    int last = tile_index(obj->pos.x + frame->width - 1);
    for (int col = tile_index(obj->pos.x); col <= last; col++) {
        int tile = tile_at(col, row);
        if (tile != TILE_EMPTY && contact_state(tile) == -1)
            return 1;
    }
    return 0;
}

static void check_footing(object_t *obj)
{
    if (!has_floor(obj))
        enter_airborne(obj);
}

void player_start_jump(object_t *obj)
{
    switch (obj->current_state) {
    case PLAYER_STAND_LEFT: case PLAYER_STAND_RIGHT:
    case PLAYER_WALK_LEFT: case PLAYER_WALK_RIGHT:
        if (has_floor(obj))
            obj->v.y = -JUMP_SPEED;
        enter_airborne(obj);
        break;
    }
}

static void stop_in_state(object_t *obj, int state)
{
    obj->v.x = 0;
    obj->v.y = state == PLAYER_COLUMN ? COLUMN_SPEED : 0;
    obj->a.y = 0;
    object_set_state(obj, state);
}

// Проверяем все тайлы от головы до ступней, включая границу опоры.
static int body_contact(const object_t *obj)
{
    image_t *frame = obj->state->animation->frames[0];
    int bottom = tile_index(obj->pos.y + frame->height);
    int right = tile_index(obj->pos.x + frame->width - 1);
    int contact = -1;
    for (int row = tile_index(obj->pos.y); row <= bottom; row++) {
        for (int col = tile_index(obj->pos.x); col <= right; col++) {
            int state = contact_state(tile_at(col, row));
            if (state == PLAYER_FIRE)
                return state;
            if (state != -1)
                contact = state;
        }
    }
    return contact;
}

void player_jump(object_t *obj)
{
    if (obj->pos.y < apex_y)
        apex_y = obj->pos.y;
    int contact = body_contact(obj);
    if (contact != -1) {
        stop_in_state(obj, contact);
        return;
    }

    // Движок уже переместил объект. Ставим ноги точно на пересечённую грань.
    int feet = obj->pos.y + obj->state->animation->frames[0]->height;
    int penetration = feet % TILE_SIZE;
    if (obj->v.y >= 0 && penetration <= obj->v.y && has_floor(obj)) {
        obj->pos.y -= penetration;
        int state = facing_left(obj) ? PLAYER_STAND_LEFT : PLAYER_STAND_RIGHT;
        if (obj->pos.y - apex_y > SAFE_FALL_HEIGHT)
            state = PLAYER_SPLAT;
        stop_in_state(obj, state);
    } else if (obj->v.y >= MAX_FALL_SPEED) {
        obj->a.y = 0;
    }
}

static void slide_column(object_t *obj)
{
    image_t *frame = obj->state->animation->frames[0];
    int feet = obj->pos.y + frame->height;
    int contact = body_contact(obj);
    if (contact == PLAYER_FIRE || contact == PLAYER_ROPE) {
        stop_in_state(obj, contact);
    } else if (has_floor(obj)) {
        obj->pos.y -= feet % TILE_SIZE;
        stop_in_state(obj, PLAYER_STAND_LEFT);
    } else if (contact != PLAYER_COLUMN) {
        object_set_state(obj, PLAYER_JUMP_LEFT);
    }
}

/**
 * Функция загрузки кадров и регистрации
 * состояния игрока
 *
 * @param id идентификатор состояния
 * @param name имя файлов кадров
 * @param count число кадров
 * @param speed скорость смены кадров
 * @return 1 при успехе, 0 при ошибке
 */
static int add_player_state(int id, const char *name, int count, int speed,
                            action_f first, action_f update)
{
    image_t *frames[MAX_FRAMES];
    char path[64];

    for (int i = 0; i < count; i++) {
        snprintf(path, sizeof(path), "images/player/%s_%d.png", name, i);
        frames[i] = load_image(path);
        if (!frames[i])
            return 0;
    }
    animation_t *anim = create_animation(frames, count, speed, 1);
    if (!anim)
        return 0;
    register_state(id, anim, first, update);
    return 1;
}

/**
 * Функция регистрации всех состояний игрока
 *
 * @return 1, если зарегистрированы все, иначе 0
 */
int player_register_states(void)
{
    return add_player_state(PLAYER_STAND_RIGHT, "hero_stand_right", 1, 6, NULL, check_footing)
        && add_player_state(PLAYER_STAND_LEFT,  "hero_stand_left",  1, 6, NULL, check_footing)
        && add_player_state(PLAYER_WALK_RIGHT,  "hero_walk_right",  4, 6, NULL, check_footing)
        && add_player_state(PLAYER_WALK_LEFT,   "hero_walk_left",   4, 6, NULL, check_footing)
        && add_player_state(PLAYER_JUMP_RIGHT,  "hero_jump_right",  1, 6, begin_airborne, player_jump)
        && add_player_state(PLAYER_JUMP_LEFT,   "hero_jump_left",   1, 6, begin_airborne, player_jump)
        && add_player_state(PLAYER_LADDER,      "hero_climb",       2, 8, NULL, NULL)
        && add_player_state(PLAYER_ROPE,        "hero_rope",        2, 8, NULL, NULL)
        && add_player_state(PLAYER_COLUMN,      "hero_climb",       2, 8, NULL, slide_column)
        && add_player_state(PLAYER_FIRE,        "hero_fire",        2, 8, NULL, NULL)
        && add_player_state(PLAYER_ENEMY,       "hero_enemy",       2, 8, NULL, NULL)
        && add_player_state(PLAYER_SPLAT,       "hero_splat",       2, 8, NULL, NULL);
}
