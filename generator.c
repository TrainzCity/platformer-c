#include "generator.h"

/** 
 * Установить тайл карты
 *
 * @param map карта
 * @param row строка 
 * @param col столбец
 * @param tile тайл
 */
void map_set_tile(int *map, int row, int col, int tile)
{
    map[row * SCREEN_COLS + col] = tile;
}

/** 
 * @brief Заполняет область карты указанным тайлом
 * @param map Указатель на карту
 * @param x Координата X начала области
 * @param y Координата Y начала области
 * @param fill_width Ширина области
 * @param fill_height Высота области
 * @param tile Тайл для заполнения
 */
void map_fill_tiles(int *map, int x, int y, int fill_width, int fill_height, int tile) 
{
    for (int row = y; row < y + fill_height; row++)
        for (int col = x; col < x + fill_width; col++)
            if (row >= 0 && row < SCREEN_ROWS && col >= 0 && col < SCREEN_COLS)
		map_set_tile(map, row, col, tile);
}

/**
 * @brief Заполняет область карты тайлами в шахматном порядке
 * @param map Указатель на карту
 * @param x Координата X начала области
 * @param y Координата Y начала области
 * @param fill_width Ширина области
 * @param fill_height Высота области
 * @param tiles Массив тайлов для заполнения
 * @param tile_count Количество тайлов в массиве
 */
void map_fill_chessorder(int *map, int x, int y, int fill_width, int fill_height, int *tiles, int tile_count) 
{
    for (int row = y; row < y + fill_height; row++)
        for (int col = x; col < x + fill_width; col++)
            if (row >= 0 && row < SCREEN_ROWS && col >= 0 && col < SCREEN_COLS) {
                int index = ((row - y) + (col - x)) % tile_count;
		map_set_tile(map, row, col, tiles[index]);
	    }
}
/**
 * @brief Создает платформу на карте
 * @param map Указатель на карту
 * @param x Координата X начала платформы
 * @param y Координата Y начала платформы
 * @param length Длина платформы
 */
void build_platform(int *map, int x, int y, int length) 
{
    if (length <= 0)
        return;
    map_fill_tiles(map, x, y, length, 1, TILE_PLATFORM);
}
/**
 * @brief Создает веревку на карте
 * @param map Указатель на карту
 * @param x Координата X начала веревки
 * @param y Координата Y начала веревки
 * @param length Длина веревки
 */
void build_rope(int *map, int x, int y, int length) 
{
    if (length <= 0)
        return;
    map_set_tile(map, y, x, TILE_ROPE_START);
    if (length > 1) 
        map_fill_tiles(map, x, y + 1, 1, length - 1, TILE_ROPE);
}
/**
 * @brief Создает шипы на карте
 * @param map Указатель на карту
 * @param x Координата X начала шипов
 * @param y Координата Y начала шипов
 * @param length Длина шипов
 */
void build_track(int *map, int x, int y, int length) 
{
    if (length <= 0)
        return;
    map_set_tile(map, y, x, TILE_TRACK_START);
    if (length > 2) 
        map_fill_tiles(map, x + 1, y, length - 2, 1, TILE_TRACK);
    if (length >= 2)
	map_set_tile(map, y, x + length - 1, TILE_TRACK_END);
}
/**
 * @brief Создает дверь на карте
 * @param map Указатель на карту
 * @param x Координата X двери
 * @param y Координата Y двери
 * @param length Длина двери
 */
void build_door(int *map, int x, int y, int length) 
{
    if (length <= 0)
        return;
    map_fill_tiles(map, x, y, 1, length, TILE_BLUE_DOOR);
}

/**
 * @brief Создает лестницу на карте
 * @param map Указатель на карту
 * @param x Координата X двери
 * @param y Координата Y двери
 * @param length Высота лестницы
 */
void build_stairs(int *map, int x, int y, int length) 
{
    if (length <= 0)
        return;
    map_fill_tiles(map, x, y, 1, length, TILE_LADDER_LEFT);
    map_fill_tiles(map, x + 1, y, 1, length, TILE_LADDER_RIGHT);
}

/**
 * @brief Строит лестницу с верхней парой тайлов для стыка с кладкой.
 * @param map Указатель на матрицу тайлов.
 * @param x Столбец левой половины лестницы.
 * @param y Строка верхней ступени.
 * @param length Высота в тайлах. При length <= 0 карта не меняется.
 */
void build_wall_stairs(int *map, int x, int y, int length)
{
    if (length <= 0)
        return;
    build_stairs(map, x, y, length);
    map_fill_tiles(map, x, y, 1, 1, TILE_LADDER_TOP_LEFT);
    map_fill_tiles(map, x + 1, y, 1, 1, TILE_LADDER_TOP_RIGHT);
}
