/**
 * @file   main.c
 * @author alex <alex@alex-home>
 * @date   Fri Dec 11 07:40:22 2026
 * 
 * @brief  Главная программа игры
 * 
 */

#include <stdio.h>
#include "engine/engine.h"
#include "mont.h"
#include "rooms.h"
#include "skull.h"
#include "generator.h"
#include "plat.h"
#include "player.h"
#include "spider.h"
#include "snake.h"
#include "items.h"

#define TILE_SIZE 32 
#define MAX_FLOOR 10
#define MAX_ROOM 20
/// Объект игрока
object_t* player_obj;
/// Череп
object_t* skull_obj;
/// Текущий этаж
int cur_floor = 0;
/// Текущая комната
int cur_room = 0;
int* screen[SCREEN_ROWS];          // массив указателей на строки карты
typedef void (*map_func)(int**);
/// Указатели на функции генерирующие комнату по номерам
map_func all_rooms[MAX_FLOOR][MAX_ROOM] = {
    {room_1_1},
    {room_2_1, room_2_2, room_2_3},
    {room_3_1, room_3_2, room_3_3, room_3_4, room_3_5},
    { room_4_1, room_4_2, room_4_3, room_4_4, room_4_5 },
    { [0] = room_5_1, [3] = room_5_4, [5] = room_5_6, [6] = room_5_7, [7] = room_5_8 },
    { [0] = room_6_1, [2] = room_6_3, [7] = room_6_8, [9] = room_6_10 },
    { [1] = room_7_2, [2] = room_7_3, [3] = room_7_4, [9] = room_7_10, [12] = room_7_13 },
    { [1] = room_8_2},
    { [9] = room_9_10},
    { [8] = room_10_9, [9] = room_10_10, [16] = room_10_17 },
};

/**
 * @brief Проверяет имеется ли в указанном расположении 
 * героя внутри спрайта стена
 * @param map указатель на массив карты
 * @param cols количество колонок
 * @param rows количество столбцов
 * @param x координата спрайта
 * @param y координата спрайта
 * @param w ширина спрайта
 * @param h высота спрайта
 * @return int 1 если в указанном месте стена, 0 если свободно
 */
int is_tile_under_sprite(int **map, int cols, int rows, int x, int y, int w, int h, int tile) 
{
    int left   = x / TILE_SIZE;
    int right  = (x + w - 1) / TILE_SIZE;
    int top    = y / TILE_SIZE;
    int bottom = (y + h - 1) / TILE_SIZE;
    for (int r = top; r <= bottom; r++) {
        for (int c = left; c <= right; c++) {
            if (r < 0 || r >= rows || c < 0 || c >= cols)
                return 1;
            if (map[r][c] == tile)
                return 1; 
        }
    }
    return 0;
}

// Функции, которые выполняются один раз при переходе в состояние
void skull_left_first(object_t *obj)
{
    set_velocity(obj, vec3_create(-SKULL_SPEED, 0, 0));
}

void skull_right_first(object_t *obj)
{
    set_velocity(obj, vec3_create(SKULL_SPEED, 0, 0));
}

void skull_stand_first(object_t *obj)
{
    set_velocity(obj, vec3_create(0, 0, 0));
}

/** 
 * Установить экран на текущий этаж
 */
void set_cur_screen()
{
    char buf[30];
    printf("set screen %d %d\n", cur_floor, cur_room);
    if (cur_floor < 0)
	cur_floor = 0;
    if (cur_floor >= MAX_FLOOR)
	cur_floor = MAX_FLOOR - 1;
    if (cur_room < 0)
	cur_room = 0;
    if (cur_room >= MAX_ROOM)
	cur_room = MAX_ROOM - 1;
    map_func f = all_rooms[cur_floor][cur_room];
    if (f) {
	f(screen);
	sprintf(buf, "images/atlas%d.png", cur_floor + 1);
	set_tiles(TILE_SIZE, TILE_SIZE, buf);
	set_screen(screen, SCREEN_COLS, SCREEN_ROWS);
    }
}

/** 
 * Обработка нажатия клавиши
 *
 * @param key клавиша
 */
void key_pressed(char key)
{
    if (key == 'a') {
	object_set_state(skull_obj, SKULL_LEFT);
	object_set_state(player_obj, PLAYER_WALK_LEFT);
    } else if (key == 'd') {
	object_set_state(skull_obj, SKULL_RIGHT);
	object_set_state(player_obj, PLAYER_WALK_RIGHT);
    } else if (key == 'w') {
	object_set_state(skull_obj, SKULL_STAND);
	set_velocity(skull_obj, vec3_create(0, -SKULL_SPEED, 0));
	object_set_state(player_obj, PLAYER_LADDER);
    } else if (key == 's') {
	object_set_state(skull_obj, SKULL_STAND);
	set_velocity(skull_obj, vec3_create(0, SKULL_SPEED, 0));
	object_set_state(player_obj, PLAYER_ROPE);
    } else if (key == 'i') {
	cur_floor--;
	set_cur_screen();
    } else if (key == 'k') {
	cur_floor++;
	set_cur_screen();
    } else if (key == 'j') {
	cur_room--;
	set_cur_screen();
    } else if (key == 'l') {     
	cur_room++;
	set_cur_screen();
    } else if (key == ' ') {
	if (skull_obj->v.x > 0)
	    object_set_state(player_obj, PLAYER_JUMP_RIGHT);
	else
	    object_set_state(player_obj, PLAYER_JUMP_LEFT);
    } else if (key == 'f')
	object_set_state(player_obj, PLAYER_FIRE);
    else if (key == 'e')
	object_set_state(player_obj, PLAYER_ENEMY);
    else if (key == 'p')
	object_set_state(player_obj, PLAYER_SPLAT);
}

/** 
 * Отпускание клавиши
 *
 * @param key символ
 */
void key_released(char key)
{
    object_set_state(skull_obj, SKULL_STAND);
    set_velocity(skull_obj, vec3_create(0, 0, 0));
}

#define ADD_OBJECT(state, x, y)\
    add_object(create_object(vec3_create((x), (y), 1),	\
			    vec3_create(0, 0, 0),\
			     vec3_create(0, 0, 0), (state)));    

int main(int argc, char *argv[]) 
{
    create_window(1280, 800);
    set_tiles(TILE_SIZE, TILE_SIZE, "images/atlas1.png");

    int map[SCREEN_ROWS][SCREEN_COLS]; // двумерный массив для карты
    for (int row = 0; row < SCREEN_ROWS; row++) {
        screen[row] = map[row];
    }
    room_1_1(screen);
    set_screen(screen, SCREEN_COLS, SCREEN_ROWS);

    animation_t* skull_left_anim = skull_left();
    animation_t* skull_right_anim = skull_right();
    sprite_t* skull_left_sprite = add_animation(skull_left_anim, 280, 584, 1);
    sprite_t* skull_right_sprite = add_animation(skull_right_anim, 360, 584, 1);

    // регистрация состояний: id, анимация, функция при входе, функция каждый кадр
    image_t* stand_frames[1] = { load_image("images/skull/skull_0.png") };
    animation_t* state_left_anim = skull_left();
    animation_t* state_right_anim = skull_right();
    animation_t* state_stand_anim = create_animation(stand_frames, 1, 6, 1);

    register_state(SKULL_LEFT, state_left_anim, skull_left_first, NULL);
    register_state(SKULL_RIGHT, state_right_anim, skull_right_first, NULL);
    register_state(SKULL_STAND, state_stand_anim, skull_stand_first, NULL);
    if (!player_register_states())
	printf("No player images\n");
    init_spider();
    init_snake();
    init_items();
    // объект с начальным состоянием (позиция, скорость, ускорение, id состояния)
    skull_obj = create_object(vec3_create(640, 480, 1), vec3_create(0, 0, 0), vec3_create(0, 0, 0),
			      SKULL_STAND);
    player_obj = create_object(vec3_create(140, 140, 1), vec3_create(0, 0, 0), vec3_create(0, 0, 0),
			       PLAYER_STAND_RIGHT);
    ADD_OBJECT(SNAKE_LEFT, 760, 520);
    ADD_OBJECT(ITEM_BLUE_KEY, 100, 200);
    ADD_OBJECT(ITEM_RED_KEY, 200, 200);
    ADD_OBJECT(ITEM_CYAN_KEY, 300, 200);
    ADD_OBJECT(ITEM_SWORD, 400, 200);
    ADD_OBJECT(ITEM_TORCH, 500, 200);
    ADD_OBJECT(ITEM_AMULET, 600, 200);
    
    world_init(2, 2);
    set_map_size(SCREEN_COLS, SCREEN_ROWS);
    /*set_map(screen, 0, 0);
    set_map(screen, 0, 1);
    set_map(screen, 1, 0);
    set_map(screen, 1, 1);*/
    add_object(skull_obj);
    add_object(create_object(vec3_create(840, 140, 1), vec3_create(0, SKULL_SPEED, 0), vec3_create(0, 0, 0), SPIDER_HORIZ));
    set_key_down(key_pressed);
    set_key_up(key_released);
    create_track(9, 29, SCREEN_ROWS - 5);
    create_platform(9, 3, SCREEN_ROWS - 5);
    //set_player_obj(skull_obj);
    engine_run();
    destroy_animation(state_left_anim);
    destroy_animation(state_right_anim);
    destroy_animation(state_stand_anim);
    remove_sprite(skull_left_sprite);
    destroy_animation(skull_left_anim);
    remove_sprite(skull_right_sprite);
    destroy_animation(skull_right_anim);
    return 0;
}

