#include "engine/engine.h"
#include "generator.h"
#include "skull.h"

/**
 * @brief Создает первый уровень игры
 * @param map Указатель на карту
 */
map_t *room_1_1(int *map) 
{
    int tiles[] = {TILE_WALL, TILE_HALF_WALL};
    map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
    map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
    map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);
    map_fill_tiles(map, 0, SCREEN_ROWS - 10, 1, 10, TILE_WALL);
    map_fill_tiles(map, SCREEN_COLS - 1, SCREEN_ROWS - 10, 1, 10, TILE_WALL);
    map_fill_tiles(map, 1,  SCREEN_ROWS - 2, 18, 2, TILE_WALL);
    map_fill_tiles(map, 5,  SCREEN_ROWS - 3, 14, 1, TILE_WALL);
    map_fill_tiles(map, 12, SCREEN_ROWS - 5, 7,  2, TILE_WALL);
    map_fill_tiles(map, 14, SCREEN_ROWS - 7, 5,  2, TILE_WALL);
    map_fill_tiles(map, 22, SCREEN_ROWS - 2, 17, 2, TILE_WALL);
    map_fill_tiles(map, 22, SCREEN_ROWS - 3, 13, 1, TILE_WALL);
    map_fill_tiles(map, 22, SCREEN_ROWS - 5, 7,  2, TILE_WALL);
    map_fill_tiles(map, 22, SCREEN_ROWS - 7, 5,  2, TILE_WALL);
    map_fill_tiles(map, 19, SCREEN_ROWS - 7, 1, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 21, SCREEN_ROWS - 7, 1, 1, TILE_HALF_WALL);
    build_rope(map, 20, SCREEN_ROWS - 7, 7);
    build_platform(map, 3, SCREEN_ROWS - 5, 9);
    build_track(map, 29, SCREEN_ROWS - 5, 8);
    build_door(map, 1, 0, SCREEN_ROWS - 2);
    build_door(map, SCREEN_COLS - 2, 0, SCREEN_ROWS - 2);
    map_t *m = create_map(map);
    return m;
}

/**
 * @brief Создает первую комнату второго уровеня игры
 * @param map Указатель на карту
 */
map_t * room_2_1(int *map)
{
    int tiles[] = { TILE_HALF_WALL, TILE_WALL };
    map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_WALL);
    map_fill_tiles(map, 17, 5, SCREEN_COLS - 17, 4, TILE_EMPTY);
    map_fill_chessorder(map, 17, 4, SCREEN_COLS - 17, 1, tiles, 2);
    build_stairs(map, 19, 9, SCREEN_ROWS - 9);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает вторую комнату второго уровеня игры
 * @param map Указатель на карту
 */
map_t * room_2_2(int *map)
{
    int fire[] = { TILE_FIRE_4, TILE_FIRE_1, TILE_FIRE_2, TILE_FIRE_3 };
    int lava[] = { TILE_LAVA_BRICK_3, TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_2,
                   TILE_LAVA_BRICK_1, TILE_LAVA };
    map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);

    for (int y = 0; y < 5; y++) {
        map_fill_tiles(map, 0, y, 20 - y, 1, TILE_WALL);
        map_fill_tiles(map, 21 + y, y, SCREEN_COLS - 21 - y, 1, TILE_WALL);
    }
    map_fill_tiles(map, 12, 5, 4, 1, TILE_WALL);
    map_fill_tiles(map, 25, 5, 4, 1, TILE_WALL);
    map_fill_tiles(map, 19, 1, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 16, 4, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 22, 2, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 24, 4, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 0, 4, 4, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 5, 4, 7, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 29, 4, 7, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 37, 4, 3, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 20, 0, 1, 6, TILE_ROPE);
    build_door(map, 4, 5, 4);
    build_door(map, 36, 5, 4);

    map_fill_tiles(map, 0, 9, 16, 1, TILE_WALL);
    map_fill_tiles(map, 0, 10, 15, 4, TILE_WALL);
    map_fill_tiles(map, 0, 14, 14, 1, TILE_WALL);
    map_fill_tiles(map, 0, 15, 13, 1, TILE_WALL);
    map_fill_tiles(map, 2, 11, 8, 4, TILE_EMPTY);
    map_fill_tiles(map, 2, 11, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 0, 16, 5, 1, TILE_WALL);
    map_fill_tiles(map, 10, 16, 2, 1, TILE_WALL);
    map_fill_tiles(map, 0, 17, 6, 1, TILE_WALL);
    map_fill_tiles(map, 0, 18, 7, 5, TILE_WALL);
    map_fill_tiles(map, 0, 23, 12, 1, TILE_WALL);

    map_fill_tiles(map, 18, 9, 4, 1, TILE_WALL);
    map_fill_tiles(map, 24, 9, SCREEN_COLS - 24, 1, TILE_WALL);
    map_fill_tiles(map, 26, 10, 2, 1, TILE_WALL);
    map_fill_tiles(map, 27, 11, 1, 6, TILE_WALL);
    map_fill_tiles(map, 28, 10, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 26, 11, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 37, 10, 3, 2, TILE_WALL);
    map_fill_tiles(map, 33, 12, 7, 9, TILE_WALL);

    map_fill_tiles(map, 13, 20, SCREEN_COLS - 13, 1, TILE_WALL);
    map_fill_tiles(map, 12, 21, 2, 1, TILE_WALL);
    map_fill_tiles(map, 11, 22, 2, 1, TILE_WALL);
    map_fill_tiles(map, 28, 21, 12, 1, TILE_WALL);
    map_fill_tiles(map, 29, 22, 11, 1, TILE_WALL);
    map_fill_tiles(map, 30, 23, 10, 1, TILE_WALL);
    map_fill_tiles(map, 0, 24, SCREEN_COLS, 1, TILE_WALL);
    map_fill_chessorder(map, 15, 22, 11, 1, fire, 4);
    map_fill_chessorder(map, 13, 23, 2, 1, fire, 4);
    map_fill_tiles(map, 15, 23, 1, 1, TILE_LAVA);
    map_fill_chessorder(map, 16, 23, 10, 1, lava, 5);
    map_fill_chessorder(map, 26, 23, 2, 1, fire + 1, 2);

    build_stairs(map, 7, 15, 8);
    build_stairs(map, 19, 9, 8);
    build_stairs(map, 30, 9, 11);
    build_track(map, 16, 17, 8);
    map_t *m = create_map(map);
    create_slow_skull(m, 20, 10, 1);
    return m;
}

/**
 * @brief Создает третью комнату второго уровеня игры
 * @param map Указатель на карту
 */
map_t * room_2_3(int *map)
{
    int tiles[] = { TILE_WALL, TILE_HALF_WALL };
    map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
    map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
    map_fill_chessorder(map, 0, 4, 29, 1, tiles, 2);
    map_fill_tiles(map, 29, 4, SCREEN_COLS - 29, 1, TILE_WALL);
    map_fill_tiles(map, 29, 5, SCREEN_COLS - 29, 1, TILE_WALL);
    map_fill_tiles(map, 30, 6, SCREEN_COLS - 30, 1, TILE_WALL);
    map_fill_tiles(map, 31, 7, SCREEN_COLS - 31, 1, TILE_WALL);
    map_fill_tiles(map, 32, 8, SCREEN_COLS - 32, 1, TILE_WALL);
    map_fill_tiles(map, 33, 9, SCREEN_COLS - 33, 1, TILE_WALL);
    map_fill_tiles(map, 34, 10, SCREEN_COLS - 34, 2, TILE_WALL);
    map_fill_tiles(map, 33, 12, SCREEN_COLS - 33, 1, TILE_WALL);
    map_fill_tiles(map, 32, 13, SCREEN_COLS - 32, 1, TILE_WALL);
    map_fill_tiles(map, 0, 9, 10, 1, TILE_WALL);
    map_fill_tiles(map, 10, 9, 16, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 0, 10, 9, 1, TILE_WALL);
    map_fill_tiles(map, 0, 11, 8, 1, TILE_WALL);
    map_fill_tiles(map, 0, 12, 7, 6, TILE_WALL);
    map_fill_tiles(map, 0, 18, 8, 1, TILE_WALL);
    map_fill_tiles(map, 0, 19, 9, 1, TILE_WALL);
    map_fill_tiles(map, 0, 20, SCREEN_COLS, 5, TILE_WALL);
    map_fill_tiles(map, 11, 14, 19, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 30, 14, 10, 1, TILE_WALL);
    map_fill_tiles(map, 31, 15, SCREEN_COLS - 31, 1, TILE_WALL);
    map_fill_tiles(map, 32, 16, SCREEN_COLS - 32, 1, TILE_WALL);
    map_fill_tiles(map, 33, 17, SCREEN_COLS - 33, 1, TILE_WALL);
    map_fill_tiles(map, 34, 18, SCREEN_COLS - 34, 2, TILE_WALL);

    map_fill_tiles(map, 9, 10, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 7, 12, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 30, 7, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 31, 8, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 32, 9, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 30, 15, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 31, 16, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 32, 17, 1, 1, TILE_COL_LEFT);

    build_stairs(map, 20, 9, 5);
    build_stairs(map, 12, 14, 6);
    build_stairs(map, 19, 20, 5);
map_t *m = create_map(map); return m; }
