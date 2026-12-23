#include "engine/engine.h"
#include "generator.h"

/**
 * @brief Создает комнату 6.1 шестого уровня игры
 * @param map Указатель на карту
 */
map_t *room_6_1(int *map)
{
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_WALL);
	map_fill_tiles(map, 16, 5, 8, 4, TILE_EMPTY);
	map_fill_chessorder(map, 16, 4, 8, 1, tiles, 2);
	build_stairs(map, 19, 9, SCREEN_ROWS - 9);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает комнату 6.3 шестого уровня игры
 * @param map Указатель на карту
 */
map_t *room_6_3(int *map)
{
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	int ground[] = { TILE_WALL, TILE_EMPTY };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
	map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);
	map_fill_tiles(map, 0, 4, 1, 21, TILE_WALL);
	map_fill_tiles(map, 39, 9, 1, 16, TILE_WALL);

	map_fill_tiles(map, 0, 20, SCREEN_COLS, 5, TILE_WALL);
	map_fill_tiles(map, 0, 18, 3, 2, TILE_WALL);
	map_fill_tiles(map, 17, 18, 6, 2, TILE_WALL);
	map_fill_chessorder(map, 3, 19, 14, 1, ground, 2);
	map_fill_chessorder(map, 23, 18, 17, 1, ground, 2);
	map_fill_tiles(map, 23, 19, 17, 1, TILE_WALL);
	build_stairs(map, 19, 19, SCREEN_ROWS - 19);

	map_fill_tiles(map, 1, 9, 9, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 19, 9, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 35, 9, 4, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 29, 10, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 4, 11, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 23, 11, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 10, 12, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 30, 12, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 14, 13, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 8, 14, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 25, 14, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 35, 15, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 3, 16, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 30, 16, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 10, 17, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 30, 17, 1, 1, TILE_HALF_WALL);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает комнату 6.8 шестого уровня игры
 * @param map Указатель на карту
 */
map_t *room_6_8(int *map)
{
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	int ground[] = { TILE_WALL, TILE_EMPTY };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
	map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);
	map_fill_tiles(map, 0, 4, 1, 21, TILE_WALL);
	map_fill_tiles(map, 39, 4, 1, 21, TILE_WALL);
	build_stairs(map, 19, 0, 9);

	map_fill_tiles(map, 0, 20, SCREEN_COLS, 5, TILE_WALL);
	map_fill_tiles(map, 0, 18, 3, 2, TILE_WALL);
	map_fill_tiles(map, 17, 18, 6, 2, TILE_WALL);
	map_fill_chessorder(map, 3, 19, 14, 1, ground, 2);
	map_fill_chessorder(map, 23, 18, 17, 1, ground, 2);
	map_fill_tiles(map, 23, 19, 17, 1, TILE_WALL);
	build_stairs(map, 19, 19, SCREEN_ROWS - 19);

	map_fill_tiles(map, 1, 9, 9, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 19, 9, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 35, 9, 4, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 29, 10, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 4, 11, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 23, 11, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 10, 12, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 30, 12, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 14, 13, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 8, 14, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 25, 14, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 35, 15, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 3, 16, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 30, 16, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 10, 17, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 30, 17, 1, 1, TILE_HALF_WALL);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает комнату 6.10 шестого уровня игры
 * @param map Указатель на карту
 */
map_t *room_6_10(int *map)
{
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
	map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);
	build_stairs(map, 19, 0, 9);

	map_fill_tiles(map, 0, 9, SCREEN_COLS, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 0, 9, 3, 1, TILE_WALL);
	map_fill_tiles(map, 0, 10, 2, 1, TILE_WALL);
	map_fill_tiles(map, 0, 11, 1, 14, TILE_WALL);
	map_fill_tiles(map, 36, 9, 4, 1, TILE_WALL);
	map_fill_tiles(map, 37, 10, 3, 1, TILE_WALL);
	map_fill_tiles(map, 38, 11, 2, 1, TILE_WALL);
	map_fill_tiles(map, 39, 12, 1, 13, TILE_WALL);
	map_fill_tiles(map, 0, 20, 3, 1, TILE_WALL);
	map_fill_tiles(map, 37, 20, 3, 1, TILE_WALL);
	map_fill_tiles(map, 0, 21, 5, 2, TILE_WALL);
	map_fill_tiles(map, 35, 21, 5, 2, TILE_WALL);
	map_fill_tiles(map, 0, 23, SCREEN_COLS, 2, TILE_WALL);

	map_fill_tiles(map, 12, 15, 16, 1, TILE_HALF_WALL);
	build_stairs(map, 12, 9, 6);
	build_stairs(map, 26, 9, 6);
	build_track(map, 15, 14, 4);
	build_track(map, 21, 14, 4);
	map_fill_tiles(map, 15, 15, 1, 1, TILE_TRACK_START_2);
	map_fill_tiles(map, 16, 15, 2, 1, TILE_TRACK_2);
	map_fill_tiles(map, 18, 15, 1, 1, TILE_TRACK_END_2);
	map_fill_tiles(map, 21, 15, 1, 1, TILE_TRACK_START_2);
	map_fill_tiles(map, 22, 15, 2, 1, TILE_TRACK_2);
	map_fill_tiles(map, 24, 15, 1, 1, TILE_TRACK_END_2);
	build_stairs(map, 19, 15, 3);

	map_fill_tiles(map, 7, 18, 25, 1, TILE_HALF_WALL);
	build_platform(map, 2, 17, 4);
	build_platform(map, 33, 17, 5);
	map_fill_tiles(map, 2, 18, 4, 1, TILE_PLATFORM_2);
	map_fill_tiles(map, 33, 18, 5, 1, TILE_PLATFORM_2);
	map_fill_tiles(map, 11, 19, 1, 4, TILE_WALL);
	map_fill_tiles(map, 27, 19, 1, 4, TILE_WALL);
	build_stairs(map, 19, 23, 2);
map_t *m = create_map(map); return m; }
