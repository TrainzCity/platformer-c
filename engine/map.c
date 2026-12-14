/**
 * @file   map.c
 * @author alex <alex@alex-home>
 * @date   Fri Dec 11 07:46:41 2026
 * 
 * @brief  Карта(комната) мира
 * 
 */

#include <stdlib.h>
#include <string.h>
#include "engine.h"

/**
 * @brief Создает карту на основе матрицы тайлов. Размеры берутся из set_map_size.
 * @param tiles Матрица: одномерный массив, где все тайлы идут по строкам.
 * Тайлы копируются. Если NULL, карта заполняется пустотой (0).
 * @return Новая карта или NULL, если не хватило памяти.
 */
map_t *create_map(int *tiles)
{
    map_t *map = malloc(sizeof(map_t));
    if (map == NULL)
        return NULL;

    map->width = map_width;
    map->height = map_height;
    int count = map->width * map->height;
    map->tiles = malloc(count * sizeof(int));
    map->objects = create_object_list();
    memcpy(map->tiles, tiles, count * sizeof(int));
    return map;
}

/**
 * @brief Удаляет карту, все ее объекты вместе со спрайтами удаляются.
 * @param map Карта.
 */
void map_free(map_t *map)
{
    if (map == NULL)
        return;

    // list_free не удаляет спрайты, поэтому удаляем их сами
    object_t *obj = map->objects->head;
    while (obj != NULL) {
        if (obj->sprite != NULL)
            remove_sprite(obj->sprite);
        obj = obj->next;
    }
    list_free(map->objects);
    free(map->tiles);
    free(map);
}

/**
 * @brief Добавляет объект на карту. Координаты объекта - локальные.
 * @param map Карта.
 * @param obj Объект.
 */
void map_add_object(map_t *map, object_t *obj)
{
    if (map == NULL || obj == NULL)
        return;
    list_add_object(map->objects, obj);
}

/**
 * @brief Удаляет объект из карты вместе со спрайтом, память объекта освобождается.
 * @param map Карта.
 * @param obj Объект.
 */
void map_remove_object(map_t *map, object_t *obj)
{
    if (map == NULL || obj == NULL)
        return;

    // спрайт удаляем до list_remove_object, потому что он освобождает объект
    if (obj->sprite != NULL) {
        remove_sprite(obj->sprite);
        obj->sprite = NULL;
    }
    list_remove_object(map->objects, obj);
}

/**
 * @brief Обновляет состояние всех объектов карты за один кадр.
 * @param map Карта.
 */
void map_update(map_t *map)
{
    if (map == NULL)
        return;
    object_t *obj = map->objects->head;
    while (obj != NULL) {
        object_update(obj);
        obj = obj->next;
    }
}

/**
 * @brief Изменяет тайл на карте. Если клетки нет на карте, ничего не делает.
 * @param map Карта.
 * @param row Строка тайла.
 * @param col Столбец тайла.
 * @param tile Новый код тайла.
 */
void set_map_tile(map_t *map, int row, int col, int tile)
{
    if (map == NULL)
        return;
    if (row < 0 || row >= map->height || col < 0 || col >= map->width)
        return;
    map->tiles[row * map->width + col] = tile;
}

/**
 * @brief Возвращает тайл карты по локальным координатам.
 * @param map Карта.
 * @param lx Координата x в пикселях от левого края карты.
 * @param ly Координата y в пикселях от верхнего края карты.
 * @return Код тайла или 0 (пустота), если точка за пределами карты.
 */
int get_map_tile(map_t *map, int lx, int ly)
{
    if (map == NULL || lx < 0 || ly < 0)
        return 0;

    int col = lx / tile_width;
    int row = ly / tile_height;
    if (col >= map->width || row >= map->height)
        return 0;
    return map->tiles[row * map->width + col];
}

/**
 * @brief Возвращает тайл карты в конце вектора, начало которого - точка (x, y).
 * @param map Карта.
 * @param x Начало вектора, локальная координата x в пикселях.
 * @param y Начало вектора, локальная координата y в пикселях.
 * @param vx Компонента вектора по x.
 * @param vy Компонента вектора по y.
 * @return Код тайла или 0 (пустота), если точка за пределами карты.
 */
int get_map_vector_tile(map_t *map, int x, int y, int vx, int vy)
{
    return get_map_tile(map, x + vx, y + vy);
}
