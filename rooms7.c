#include "engine/engine.h"
#include "generator.h"

/**
 * @brief Создает вторую комнату седьмого уровня игры
 * @param map Указатель на карту
 */
map_t *room_7_2(int *map)
{
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);

	map_fill_tiles(map, 0, 0, 19, 4, TILE_WALL);
	map_fill_tiles(map, 21, 0, 19, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, 19, 1, tiles, 2);
	map_fill_chessorder(map, 21, 4, 19, 1, tiles, 2);

	map_fill_tiles(map, 0, 5, 1, 19, TILE_WALL);
	map_fill_tiles(map, 39, 5, 1, 19, TILE_WALL);

	map_fill_tiles(map, 1, 5, 5, 4, TILE_WALL);
	map_fill_tiles(map, 34, 5, 5, 4, TILE_WALL);

	map_fill_tiles(map, 1, 9, 6, 1, TILE_WALL);
	map_fill_tiles(map, 9, 9, 21, 1, TILE_WALL);
	map_fill_tiles(map, 32, 9, 7, 1, TILE_WALL);

	map_fill_tiles(map, 1, 14, 17, 1, TILE_WALL);
	map_fill_tiles(map, 20, 14, 19, 1, TILE_WALL);

	map_fill_tiles(map, 1, 19, 6, 1, TILE_WALL);
	map_fill_tiles(map, 9, 19, 22, 1, TILE_WALL);
	map_fill_tiles(map, 33, 19, 6, 1, TILE_WALL);

	map_fill_tiles(map, 0, 24, 19, 1, TILE_WALL);
	map_fill_tiles(map, 21, 24, 19, 1, TILE_WALL);
	map_fill_tiles(map, 18, 23, 1, 1, TILE_WALL);
	map_fill_tiles(map, 21, 23, 1, 1, TILE_WALL);

	build_stairs(map, 19, 0, 9);
	build_stairs(map, 7, 9, 5);
	build_stairs(map, 30, 9, 5);
	build_stairs(map, 18, 14, 5);
	build_stairs(map, 7, 19, 5);
	build_stairs(map, 31, 19, 5);
	build_stairs(map, 19, 23, 2);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает третью комнату седьмого уровня игры
 * @param map Указатель на карту
 */
map_t *room_7_3(int *map)
{
	int tiles_fire[] = { TILE_FIRE_1, TILE_FIRE_2 };
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);

	map_fill_tiles(map, 0, 0, 19, 4, TILE_WALL);
	map_fill_tiles(map, 21, 0, 19, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, 19, 1, tiles, 2);
	map_fill_chessorder(map, 21, 4, 19, 1, tiles, 2);

	map_fill_tiles(map, 0, 5, 1, 19, TILE_WALL);
	map_fill_tiles(map, 39, 5, 1, 19, TILE_WALL);

	map_fill_tiles(map, 1, 9, 6, 1, TILE_WALL);
	map_fill_tiles(map, 9, 9, 21, 1, TILE_WALL);
	map_fill_tiles(map, 32, 9, 7, 1, TILE_WALL);

	map_fill_tiles(map, 1, 14, 12, 1, TILE_WALL);
	map_fill_tiles(map, 25, 14, 14, 1, TILE_WALL);

	map_fill_tiles(map, 1, 19, 18, 1, TILE_WALL);
	map_fill_tiles(map, 21, 19, 18, 1, TILE_WALL);

	map_fill_tiles(map, 0, 22, 19, 3, TILE_WALL);
	map_fill_tiles(map, 21, 22, 19, 3, TILE_WALL);
	map_fill_chessorder(map, 1, 20, 18, 2, tiles_fire, 2);
	map_fill_chessorder(map, 21, 20, 18, 2, tiles_fire, 2);

	map_fill_tiles(map, 18, 19, 1, 3, TILE_WALL);
    map_fill_tiles(map, 21, 19, 1, 3, TILE_WALL);
    map_fill_tiles(map, 17, 21, 1, 1, TILE_WALL);
    map_fill_tiles(map, 22, 21, 1, 1, TILE_WALL);
	map_fill_tiles(map, 1, 21, 1, 1, TILE_WALL);
    map_fill_tiles(map, 38, 21, 1, 1, TILE_WALL);

	build_stairs(map, 19, 0, 9);
	build_stairs(map, 7, 9, 5);
	build_stairs(map, 30, 9, 5);
	build_rope(map, 17, 11, 7);
	build_stairs(map, 19, 19, 6);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает четвертую комнату седьмого уровня игры
 * @param map Указатель на карту
 */
map_t *room_7_4(int *map)
{
	room_7_3(map);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает десятую комнату седьмого уровня игры
 * @param map Указатель на карту
 */
map_t *room_7_10(int *map)
{
	int tiles_fire[] = { TILE_FIRE_1, TILE_FIRE_2 };
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);

	map_fill_tiles(map, 0, 0, 19, 3, TILE_WALL);
	map_fill_tiles(map, 21, 0, 19, 3, TILE_WALL);

	map_fill_tiles(map, 0, 3, 18, 1, TILE_WALL);
	map_fill_tiles(map, 22, 3, 18, 1, TILE_WALL);
	map_fill_chessorder(map, 0, 4, 17, 1, tiles, 2);
	map_fill_chessorder(map, 23, 4, 17, 1, tiles, 2);

	map_fill_tiles(map, 0, 5, 16, 1, TILE_WALL);
	map_fill_tiles(map, 24, 5, 16, 1, TILE_WALL);
	map_fill_tiles(map, 0, 6, 2, 17, TILE_WALL);
	map_fill_tiles(map, 24, 6, 16, 2, TILE_WALL);
	map_fill_tiles(map, 23, 8, 17, 1, TILE_WALL);

	map_fill_tiles(map, 23, 9, 17, 8, TILE_WALL);
    map_fill_tiles(map, 22, 9, 1, 1, TILE_WALL);
    map_fill_tiles(map, 22, 14, 1, 1, TILE_WALL);
	map_fill_tiles(map, 21, 15, 19, 4, TILE_WALL);
	map_fill_tiles(map, 21, 19, 19, 6, TILE_WALL);

	map_fill_tiles(map, 2, 9, 8, 1, TILE_WALL);
	map_fill_tiles(map, 17, 9, 5, 1, TILE_WALL);
	map_fill_tiles(map, 13, 14, 9, 1, TILE_WALL);
	map_fill_tiles(map, 13, 19, 6, 1, TILE_WALL);
    map_fill_tiles(map, 17, 19, 2, 4, TILE_WALL);

	map_fill_tiles(map, 0, 23, 19, 2, TILE_WALL);
	map_fill_chessorder(map, 2, 21, 15, 2, tiles_fire, 2);

	build_stairs(map, 19, 0, 9);
	build_rope(map, 4, 10, 8);
	build_rope(map, 9, 10, 10);
	build_stairs(map, 19, 19, 6);
map_t *m = create_map(map); return m; }



/**
 * @brief Создает тринадцатую комнату седьмого уровня игры
 * @param map Указатель на карту
 */
map_t *room_7_13(int *map)
{
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);

	map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);

	map_fill_tiles(map, 24, 5, 16, 4, TILE_WALL);

	map_fill_tiles(map, 0, 9, SCREEN_COLS, SCREEN_ROWS - 9, TILE_WALL);
map_t *m = create_map(map); return m; }
