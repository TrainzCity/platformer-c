/**
 * @file engine.c
 * @brief Главный модуль движка: матрица карт мира, глобальные объекты, главный цикл.
 */

#include <stdlib.h>
#include "engine.h"

/// матрица мира: world_rows * world_cols указателей на карты
map_t **maps;
/// число строк в матрице карт
int world_rows;
/// число столбцов в матрице карт
int world_cols;
/// ширина каждой карты в тайлах
int map_width;
/// высота каждой карты в тайлах
int map_height;
/// список глобальных объектов мира
object_list_t *objects;
/// объект игрока
object_t *player;
/// текущая карта
map_t *current_map;
/// мировые координаты левого верхнего угла текущей карты
int origin_x;
int origin_y;
/// пользовательская функция смены карты
void (*onchange_map)(map_t *, map_t *);

/**
 * Задать число строк и столбцов в матрице мира, все карты пустые (NULL)
 *
 * @param rows число строк
 * @param cols число столбцов
 */
void world_init(int rows, int cols)
{
    world_rows = rows;
    world_cols = cols;
    maps = calloc(rows * cols, sizeof(map_t *));
    objects = create_object_list();
}

/**
 * Задать размеры всех карт
 *
 * @param width ширина в тайлах
 * @param height высота в тайлах
 */
void set_map_size(int width, int height)
{
    map_width = width;
    map_height = height;
}

/**
 * Задать карту в матрице мира, карта не копируется
 *
 * @param map карта
 * @param row строка матрицы
 * @param col столбец матрицы
 */
void set_map(map_t *map, int row, int col)
{
    maps[row * world_cols + col] = map;
}

/**
 * Получить карту для глобального объекта
 *
 * @param obj объект
 * @return карта, в которой лежит левый верхний угол объекта, или NULL
 */
map_t *get_map(object_t *obj)
{
    int row = obj->pos.y / (map_height * tile_height);
    int col = obj->pos.x / (map_width * tile_width);

    if (obj->pos.x < 0 || obj->pos.y < 0 || row >= world_rows || col >= world_cols)
        return NULL;
    return maps[row * world_cols + col];
}

/**
 * Получить карту для локального объекта
 *
 * @param obj объект
 * @return карта, в списке которой лежит объект, или NULL
 */
map_t *get_map_local(object_t *obj)
{
    for (int i = 0; i < world_rows * world_cols; i++) {
        if (maps[i] == NULL)
            continue;
        for (object_t *o = maps[i]->objects->head; o != NULL; o = o->next)
            if (o == obj)
                return maps[i];
    }
    return NULL;
}

/**
 * Задать функцию, которая вызывается при смене карты
 *
 * @param func функция, параметры: бывшая карта и новая карта
 */
void set_onchange_map(void (*func)(map_t *, map_t *))
{
    onchange_map = func;
}

/**
 * Сделать текущей карту, в которой сейчас находится игрок, и установить ее экран
 *
 * @param map карта игрока
 */
void set_current_map(map_t *map)
{
    int w = map_width * tile_width;
    int h = map_height * tile_height;

    current_map = map;
    origin_x = player->pos.x / w * w;
    origin_y = player->pos.y / h * h;
    set_screen(map->tiles, map->width, map->height);
}

/**
 * Задать объект игрока, его карта становится текущей
 *
 * @param obj объект игрока
 */
void set_player_object(object_t *obj)
{
    player = obj;
    set_current_map(get_map(obj));
}

/**
 * Добавить объект в мир
 *
 * @param obj объект
 */
void add_object(object_t *obj)
{
    list_add_object(objects, obj);
}

/**
 * Пометить объект мира на удаление после обхода списка.
 *
 * @param obj объект
 */
void remove_object(object_t *obj)
{
    list_remove_object(objects, obj);
}

/**
 * Перейти на другую карту, если игрок целиком вышел за пределы текущей
 */
void check_change_map()
{
    image_t *im = player->state->animation->frames[0];
    int x = player->pos.x - origin_x;
    int y = player->pos.y - origin_y;
    map_t *old = current_map;
    map_t *map;

    if (x + image_width(im) > 0 && x < map_width * tile_width &&
        y + image_height(im) > 0 && y < map_height * tile_height)
        return;
    map = get_map(player);
    if (map == NULL)
        return;
    set_current_map(map);
    if (onchange_map != NULL)
        onchange_map(old, map);
}

/**
 * Обновить мир за один кадр: глобальные объекты, затем объекты текущей карты.
 */
void world_update()
{
    for (object_t *o = objects->head; o != NULL; o = o->next) {
        object_update(o);
        move_sprite(o->sprite, o->pos.x - origin_x, o->pos.y - origin_y);
    }
    list_remove_objects(objects);
    map_update(current_map);
    check_change_map();
}

/**
 * Главный цикл движка
 */
void engine_run()
{
    while (!is_quit()) {
        world_update();
        draw_screen();
        update_window();
    }
    destroy_window();
}
