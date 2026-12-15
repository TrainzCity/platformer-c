#include "generator.h"
#include "rooms.h"

// Номера дополнительных тайлов в images/atlas5.png.
enum {
    TILE_BRIDGE = TILE_LADDER_TOP_RIGHT + 1,
    TILE_FIRE_3,
    TILE_FIRE_4,
    TILE_LAVA_BRICK_1,
    TILE_LAVA_BRICK_2,
    TILE_LAVA,
    TILE_LAVA_BRICK_3,
};

/**
 * @brief Заполняет участок строки повтором из четырёх тайлов пламени.
 * Участок должен целиком помещаться в матрице.
 * @param map Указатель на матрицу тайлов.
 * @param x Начальный столбец участка.
 * @param y Строка участка.
 * @param width Ширина участка в тайлах.
 * @param phase Неотрицательный сдвиг узора от начала участка.
 */
static void fill_flames(int *map, int x, int y, int width, int phase)
{
    const int tiles[] = { TILE_FIRE_1, TILE_FIRE_2, TILE_FIRE_3, TILE_FIRE_4 };
    for (int col = 0; col < width; col++)
	map_set_tile(map, y, x + col, tiles[(col + phase) % 4]);
}

/**
 * @brief Заполняет участок строки повтором из пяти тайлов лавы и кладки.
 * Участок должен целиком помещаться в матрице.
 * @param map Указатель на матрицу тайлов.
 * @param x Начальный столбец участка.
 * @param y Строка участка.
 * @param width Ширина участка в тайлах.
 * @param phase Неотрицательный сдвиг узора относительно столбца карты.
 */
static void fill_lava(int *map, int x, int y, int width, int phase)
{
    const int tiles[] = {
        TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_2, TILE_LAVA_BRICK_1, TILE_LAVA, TILE_LAVA_BRICK_3,
    };
    for (int col = x; col < x + width; col++)
	map_set_tile(map, y, col, tiles[(col + phase) % 5]);
}

/**
 * @brief Размещает полосу шипов второго вида шириной семь тайлов.
 * Участок должен целиком помещаться в матрице.
 * @param map Указатель на матрицу тайлов.
 * @param x Начальный столбец участка.
 * @param y Строка участка.
 */
static void build_short_track(int *map, int x, int y)
{
    map_set_tile(map, y, x, TILE_TRACK_START_2);
    map_fill_tiles(map, x + 1, y, 5, 1, TILE_TRACK_2);
    map_set_tile(map, y, x, TILE_TRACK_END_2);
}

static int ceiling[] = { TILE_WALL, TILE_HALF_WALL };

/**
 * @brief Строит комнату 5-1 со ступенчатыми стенами, шипами и участками огня.
 * @param map Указатель на матрицу тайлов размером SCREEN_ROWS × SCREEN_COLS.
 */
void room_5_1(int *map)
{
    map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
    map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
    map_fill_tiles(map, 0, 4, 9, 1, TILE_WALL);
    map_fill_tiles(map, 19, 4, 2, 1, TILE_WALL);
    map_fill_tiles(map, 21, 4, 19, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 9, 4, 10, 1, TILE_HALF_WALL);
    build_wall_stairs(map, 3, 14, 6);
    build_wall_stairs(map, 19, 22, SCREEN_ROWS - 22);
    build_wall_stairs(map, 23, 9, 5);
    map_fill_tiles(map, 0, 5, 5, 4, TILE_WALL);
    map_fill_tiles(map, 5, 5, 2, 2, TILE_WALL);
    map_fill_tiles(map, 7, 5, 1, 1, TILE_WALL);
    map_fill_tiles(map, 5, 7, 1, 1, TILE_WALL);
    map_fill_tiles(map, 0, 9, 1, 13, TILE_WALL);
    map_fill_tiles(map, 1, 9, 2, 2, TILE_WALL);
    map_fill_tiles(map, 3, 9, 1, 1, TILE_WALL);
    map_fill_tiles(map, 15, 9, 3, 1, TILE_WALL);
    map_fill_tiles(map, 18, 9, 1, 8, TILE_WALL);
    map_fill_tiles(map, 19, 9, 1, 1, TILE_WALL);
    map_fill_tiles(map, 35, 9, 1, 1, TILE_WALL);
    map_fill_tiles(map, 36, 9, 3, 2, TILE_WALL);
    map_fill_tiles(map, 39, 9, 1, 11, TILE_WALL);
    map_fill_tiles(map, 14, 10, 2, 1, TILE_WALL);
    map_fill_tiles(map, 1, 11, 1, 1, TILE_WALL);
    map_fill_tiles(map, 13, 11, 2, 1, TILE_WALL);
    map_fill_tiles(map, 37, 11, 2, 1, TILE_WALL);
    map_fill_tiles(map, 12, 12, 2, 1, TILE_WALL);
    map_fill_tiles(map, 38, 12, 1, 1, TILE_WALL);
    map_fill_tiles(map, 10, 13, 3, 1, TILE_WALL);
    map_fill_tiles(map, 1, 14, 2, 2, TILE_WALL);
    map_fill_tiles(map, 5, 14, 1, 2, TILE_WALL);
    map_fill_tiles(map, 19, 14, 1, 1, TILE_WALL);
    map_fill_tiles(map, 6, 15, 1, 2, TILE_WALL);
    map_fill_tiles(map, 17, 15, 1, 2, TILE_WALL);
    map_fill_tiles(map, 7, 16, 1, 1, TILE_WALL);
    map_fill_tiles(map, 16, 16, 1, 1, TILE_WALL);
    map_fill_tiles(map, 7, 17, 12, 1, TILE_WALL);
    map_fill_tiles(map, 29, 18, 1, 6, TILE_WALL);
    map_fill_tiles(map, 26, 19, 1, 5, TILE_WALL);
    map_fill_tiles(map, 32, 19, 1, 5, TILE_WALL);
    map_fill_tiles(map, 35, 20, 5, SCREEN_ROWS - 20, TILE_WALL);
    map_fill_tiles(map, 0, 22, 19, SCREEN_ROWS - 22, TILE_WALL);
    map_fill_tiles(map, 21, 22, 3, 2, TILE_WALL);
    map_fill_tiles(map, 24, 23, 2, 1, TILE_WALL);
    map_fill_tiles(map, 33, 23, 2, 1, TILE_WALL);
    map_fill_tiles(map, 21, 24, 14, 1, TILE_WALL);
    map_fill_tiles(map, 20, 9, 3, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 25, 9, 3, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 20, 14, 9, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 8, 5, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 7, 6, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 6, 7, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 5, 8, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 19, 10, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 19, 15, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 35, 10, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 36, 11, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 27, 21, 2, 1, TILE_BRIDGE);
    map_fill_tiles(map, 30, 21, 2, 1, TILE_BRIDGE);
    build_short_track(map, 28, 9);
    build_track(map, 21, 20, 3);

    fill_flames(map, 16, 11, 2, 2);
    fill_flames(map, 15, 12, 1, 2);
    fill_flames(map, 14, 13, 1, 2);
    int flames[] = { TILE_FIRE_3, TILE_FIRE_4, TILE_FIRE_2, TILE_FIRE_1 };
    map_fill_chessorder(map, 6, 14, 8, 1, flames, 4);
    map_set_tile(map, 12, 16, TILE_LAVA_BRICK_1);
    map_set_tile(map, 12, 17, TILE_LAVA);
    map_set_tile(map, 13, 15, TILE_LAVA_BRICK_1);
    map_set_tile(map, 13, 16, TILE_LAVA);
    map_set_tile(map, 13, 17, TILE_LAVA_BRICK_3);
    int upper_lava[] = { TILE_LAVA_BRICK_1, TILE_LAVA, TILE_LAVA_BRICK_3, TILE_LAVA };
    map_fill_chessorder(map, 14, 14, 4, 1, upper_lava, 4);
    int lava[] = {
        TILE_LAVA_BRICK_1, TILE_LAVA, TILE_LAVA_BRICK_3, TILE_LAVA, TILE_LAVA_BRICK_2,
    };
    map_fill_chessorder(map, 7, 15, 10, 1, lava, 5);
    map_fill_chessorder(map, 8, 16, 8, 1, lava, 5);

    const int pits[] = { 24, 27, 30, 33 };
    for (int i = 0; i < 4; i++) {
        int x = pits[i];
        int y = i == 0 || i == 3 ? 21 : 22;
        fill_flames(map, x, y, 2, 2);
        map_set_tile(map, y + 1, x, TILE_LAVA_BRICK_1);
        map_set_tile(map, y + 1, x + 1, TILE_LAVA);
    }
}

/**
 * @brief Строит комнату 5-4 с платформой над углублением с лавой.
 * @param map Указатель на матрицу тайлов размером SCREEN_ROWS × SCREEN_COLS.
 */
void room_5_4(int *map)
{
    map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
    map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
    map_fill_tiles(map, 0, 4, SCREEN_COLS, 1, TILE_HALF_WALL);
    build_platform(map, 8, 9, 24);

    // Сначала заполняем лавой прямоугольник, затем формируем его края кладкой.
    fill_flames(map, 5, 12, 30, 0);
    const int lava_phase[] = { 4, 4, 0, 1, 2, 0, 4, 0, 2 };
    for (int row = 0; row < 9; row++)
        fill_lava(map, 5, 13 + row, 30, lava_phase[row]);

    map_fill_tiles(map, 0, 9, 5, 13, TILE_WALL);
    map_fill_tiles(map, 35, 9, 5, 13, TILE_WALL);
    map_fill_tiles(map, 18, 14, 6, 1, TILE_WALL);
    map_fill_tiles(map, 5, 15, 1, 1, TILE_WALL);
    map_fill_tiles(map, 20, 15, 1, 1, TILE_WALL);
    map_fill_tiles(map, 34, 15, 1, 1, TILE_WALL);
    map_fill_tiles(map, 5, 16, 2, 3, TILE_WALL);
    map_fill_tiles(map, 12, 16, 3, 1, TILE_WALL);
    map_fill_tiles(map, 25, 16, 2, 1, TILE_WALL);
    map_fill_tiles(map, 33, 16, 2, 3, TILE_WALL);
    map_fill_tiles(map, 7, 17, 1, 1, TILE_WALL);
    map_fill_tiles(map, 32, 17, 1, 1, TILE_WALL);
    map_fill_tiles(map, 7, 18, 3, 1, TILE_WALL);
    map_fill_tiles(map, 14, 18, 3, 1, TILE_WALL);
    map_fill_tiles(map, 23, 18, 2, 1, TILE_WALL);
    map_fill_tiles(map, 29, 18, 4, 1, TILE_WALL);
    map_fill_tiles(map, 5, 19, 8, 3, TILE_WALL);
    map_fill_tiles(map, 25, 19, 10, 3, TILE_WALL);
    map_fill_tiles(map, 13, 20, 3, 1, TILE_WALL);
    map_fill_tiles(map, 17, 20, 1, 1, TILE_WALL);
    map_fill_tiles(map, 22, 20, 1, 1, TILE_WALL);
    map_fill_tiles(map, 24, 20, 1, 1, TILE_WALL);
    map_fill_tiles(map, 13, 21, 7, 1, TILE_WALL);
    map_fill_tiles(map, 22, 21, 3, 1, TILE_WALL);
    map_fill_tiles(map, 0, 22, SCREEN_COLS, SCREEN_ROWS - 22, TILE_WALL);
    map_fill_tiles(map, 5, 9, 3, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 32, 9, 3, 1, TILE_HALF_WALL);
}

/**
 * @brief Строит комнату 5-6 с тремя ярусами шипов над лавой.
 * @param map Указатель на матрицу тайлов размером SCREEN_ROWS × SCREEN_COLS.
 */
void room_5_6(int *map)
{
    map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
    map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
    map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, ceiling, 2);
    build_stairs(map, 19, 0, 9);
    map_fill_tiles(map, 0, 5, 1, 19, TILE_WALL);
    map_fill_tiles(map, 1, 9, 1, 1, TILE_WALL);
    map_fill_tiles(map, 38, 9, 1, 1, TILE_WALL);
    map_fill_tiles(map, 39, 9, 1, 15, TILE_WALL);
    map_fill_tiles(map, 1, 14, 1, 1, TILE_WALL);
    map_fill_tiles(map, 38, 14, 1, 1, TILE_WALL);
    map_fill_tiles(map, 1, 19, 2, 5, TILE_WALL);
    map_fill_tiles(map, 37, 19, 2, 5, TILE_WALL);
    map_fill_tiles(map, 3, 22, 2, 1, TILE_WALL);
    map_fill_tiles(map, 35, 22, 2, 1, TILE_WALL);
    map_fill_tiles(map, 3, 23, 5, 1, TILE_WALL);
    map_fill_tiles(map, 32, 23, 5, 1, TILE_WALL);
    map_fill_tiles(map, 0, 24, SCREEN_COLS, 1, TILE_WALL);

    // Повторяем один рисунок шипов и перемычек на трёх ярусах.
    for (int y = 9; y <= 19; y += 5) {
        build_track(map, 3, y, 7);
        build_short_track(map, 12, y);
        map_fill_tiles(map, 19, y, 2, 1, TILE_BRIDGE);
        build_track(map, 21, y, 7);
        build_short_track(map, 30, y);
    }
    for (int y = 9; y <= 14; y += 5) {
        map_fill_tiles(map, 2, y, 1, 1, TILE_HALF_WALL);
        map_fill_tiles(map, 37, y, 1, 1, TILE_HALF_WALL);
        map_fill_tiles(map, 10, y + 2, 2, 2, TILE_BRIDGE);
        map_fill_tiles(map, 28, y + 2, 2, 2, TILE_BRIDGE);
    }

    fill_flames(map, 3, 20, 34, 0);
    fill_lava(map, 3, 21, 34, 2);
    fill_lava(map, 5, 22, 30, 4);
    fill_lava(map, 8, 23, 24, 2);
}

/**
 * @brief Строит комнату 5-7 с центральными лестницами и участками огня внизу.
 * @param map Указатель на матрицу тайлов размером SCREEN_ROWS × SCREEN_COLS.
 */
void room_5_7(int *map)
{
    map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
    map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
    map_fill_tiles(map, 6, 4, 3, 1, TILE_WALL);
    map_fill_tiles(map, 16, 4, 1, 1, TILE_WALL);
    map_fill_tiles(map, 23, 4, 1, 1, TILE_WALL);
    map_fill_tiles(map, 24, 4, 16, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 9, 4, 7, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 0, 4, 6, 1, TILE_HALF_WALL);
    build_stairs(map, 19, 0, 9);
    build_wall_stairs(map, 19, 18, SCREEN_ROWS - 18);
    map_fill_tiles(map, 0, 9, 3, SCREEN_ROWS - 9, TILE_WALL);
    map_fill_tiles(map, 3, 9, 2, 2, TILE_WALL);
    map_fill_tiles(map, 5, 9, 1, 1, TILE_WALL);
    map_fill_tiles(map, 37, 9, 3, SCREEN_ROWS - 9, TILE_WALL);
    map_fill_tiles(map, 3, 11, 1, 1, TILE_WALL);
    map_fill_tiles(map, 16, 13, 1, 1, TILE_WALL);
    map_fill_tiles(map, 17, 13, 2, 10, TILE_WALL);
    map_fill_tiles(map, 19, 13, 3, 1, TILE_WALL);
    map_fill_tiles(map, 26, 13, 2, 1, TILE_WALL);
    map_fill_tiles(map, 12, 17, 3, 6, TILE_WALL);
    map_fill_tiles(map, 6, 18, 3, 5, TILE_WALL);
    map_fill_tiles(map, 21, 18, 2, 6, TILE_WALL);
    map_fill_tiles(map, 23, 18, 5, 1, TILE_WALL);
    map_fill_tiles(map, 3, 22, 3, 1, TILE_WALL);
    map_fill_tiles(map, 3, 23, 16, SCREEN_ROWS - 23, TILE_WALL);
    map_fill_tiles(map, 21, 24, 16, 1, TILE_WALL);
    map_fill_tiles(map, 10, 9, 13, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 31, 9, 6, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 13, 13, 3, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 22, 13, 4, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 5, 10, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 4, 11, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 19, 14, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 9, 15, 3, 1, TILE_PLATFORM);

    fill_flames(map, 3, 19, 3, 2);
    fill_flames(map, 15, 19, 2, 3);
    map_fill_tiles(map, 3, 20, 1, 2, TILE_LAVA);
    map_fill_tiles(map, 4, 20, 1, 2, TILE_LAVA_BRICK_2);
    map_fill_tiles(map, 5, 20, 1, 2, TILE_LAVA_BRICK_3);
    map_fill_tiles(map, 15, 20, 1, 3, TILE_LAVA_BRICK_2);
    map_fill_tiles(map, 16, 20, 1, 3, TILE_LAVA_BRICK_3);
    fill_flames(map, 23, 22, 14, 3);
    int lava[] = {
        TILE_LAVA_BRICK_2, TILE_LAVA, TILE_LAVA_BRICK_2, TILE_LAVA_BRICK_3, TILE_LAVA_BRICK_1,
    };
    map_fill_chessorder(map, 23, 23, 14, 1, lava, 5);
}

/**
 * @brief Строит комнату 5-8 с боковыми пролётами и двумя участками лавы.
 * @param map Указатель на матрицу тайлов размером SCREEN_ROWS × SCREEN_COLS.
 */
void room_5_8(int *map)
{
    map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
    map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
    map_fill_tiles(map, 0, 4, 19, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 21, 4, 19, 1, TILE_HALF_WALL);
    build_wall_stairs(map, 7, 9, 5);
    build_stairs(map, 19, 0, 9);
    build_wall_stairs(map, 19, 19, SCREEN_ROWS - 19);
    build_wall_stairs(map, 31, 9, 5);
    map_fill_tiles(map, 0, 9, 1, 10, TILE_WALL);
    map_fill_tiles(map, 1, 9, 6, 1, TILE_WALL);
    map_fill_tiles(map, 33, 9, 6, 1, TILE_WALL);
    map_fill_tiles(map, 39, 9, 1, 10, TILE_WALL);
    map_fill_tiles(map, 1, 14, 1, 1, TILE_WALL);
    map_fill_tiles(map, 38, 14, 1, 1, TILE_WALL);
    map_fill_tiles(map, 0, 19, 19, 1, TILE_WALL);
    map_fill_tiles(map, 21, 19, 19, 1, TILE_WALL);
    map_fill_tiles(map, 0, 20, 1, 1, TILE_WALL);
    map_fill_tiles(map, 18, 20, 1, 1, TILE_WALL);
    map_fill_tiles(map, 21, 20, 1, 2, TILE_WALL);
    map_fill_tiles(map, 39, 20, 1, 1, TILE_WALL);
    map_fill_tiles(map, 0, 21, 2, 3, TILE_WALL);
    map_fill_tiles(map, 17, 21, 2, 3, TILE_WALL);
    map_fill_tiles(map, 38, 21, 2, 3, TILE_WALL);
    map_fill_tiles(map, 2, 22, 1, 2, TILE_WALL);
    map_fill_tiles(map, 16, 22, 1, 2, TILE_WALL);
    map_fill_tiles(map, 21, 22, 3, 2, TILE_WALL);
    map_fill_tiles(map, 37, 22, 1, 2, TILE_WALL);
    map_fill_tiles(map, 3, 23, 1, 1, TILE_WALL);
    map_fill_tiles(map, 15, 23, 1, 1, TILE_WALL);
    map_fill_tiles(map, 24, 23, 1, 1, TILE_WALL);
    map_fill_tiles(map, 36, 23, 1, 1, TILE_WALL);
    map_fill_tiles(map, 0, 24, 19, 1, TILE_WALL);
    map_fill_tiles(map, 21, 24, 19, 1, TILE_WALL);
    map_fill_tiles(map, 9, 9, 22, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 2, 14, 13, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 23, 14, 15, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 1, 10, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 1, 15, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 38, 10, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 38, 15, 1, 1, TILE_COL_RIGHT);

    int left_flames[] = { TILE_FIRE_2, TILE_FIRE_2, TILE_FIRE_4, TILE_FIRE_3 };
    int right_flames[] = { TILE_FIRE_3, TILE_FIRE_2, TILE_FIRE_2, TILE_FIRE_4 };
    map_fill_chessorder(map, 2, 21, 15, 1, left_flames, 4);
    map_fill_chessorder(map, 22, 21, 16, 1, right_flames, 4);
    int lava_top[] = {
        TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_3, TILE_LAVA_BRICK_2, TILE_LAVA, TILE_LAVA_BRICK_3,
    };
    int lava_bottom[] = {
        TILE_LAVA_BRICK_2, TILE_LAVA, TILE_LAVA_BRICK_3, TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_3,
    };
    map_fill_chessorder(map, 3, 22, 13, 1, lava_top, 5);
    map_fill_chessorder(map, 24, 22, 13, 1, lava_top, 5);
    map_fill_chessorder(map, 4, 23, 11, 1, lava_bottom, 5);
    map_fill_chessorder(map, 25, 23, 11, 1, lava_bottom, 5);
}
