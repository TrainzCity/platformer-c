#include "generator.h"

/**
 * @brief Создает вторую комнату девятого уровня игры
 * @param map Указатель на карту
 */
void room_8_2(int *map)
{
    int tiles[] = { TILE_WALL, TILE_HALF_WALL };

    map_fill_tiles(map, 0, 0,
                   SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);

    map_fill_tiles(map, 0, 0,
                   SCREEN_COLS, 4, TILE_WALL);

    map_fill_chessorder(map, 0, 4,
                        SCREEN_COLS, 1, tiles, 2);

    build_stairs(map, 19, 0, 9);

    map_fill_tiles(map, 0, 9, 15, 1, TILE_WALL);
    map_fill_tiles(map, 25, 9, 15, 1, TILE_WALL);

    map_fill_tiles(map, 0, 10, 15, 4, TILE_WALL);
    map_fill_tiles(map, 25, 10, 15, 4, TILE_WALL);

    build_stairs(map, 16, 9, 5);
    build_stairs(map, 22, 9, 5);

    map_fill_tiles(map, 0, 14,
                   SCREEN_COLS, SCREEN_ROWS - 14,
                   TILE_WALL);

     map_fill_tiles(map, 15, 9,
                 1, 1, TILE_HALF_WALL);

    map_fill_tiles(map, 24, 9,
                 1, 1, TILE_HALF_WALL);
    
    map_fill_tiles(map, 18, 9,
                 4, 1, TILE_HALF_WALL);

    build_stairs(map, 19, 14, SCREEN_ROWS - 14);
}
