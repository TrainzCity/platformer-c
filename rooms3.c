#include "engine/engine.h"
#include "generator.h"

/**
 * @brief Создает первую комнату третьего уровеня игры
 * @param map Указатель на карту
 * @param width Ширина карты
 * @param height Высота карты
 */
map_t *room_3_1(int *map)
{
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
	map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);
	map_fill_tiles(map, 0, 9, 19, 17, TILE_WALL);
	build_stairs(map, 19, 9, SCREEN_ROWS - 9);
	map_fill_tiles(map, 21, 9, SCREEN_COLS - 21, 17, TILE_WALL);
	map_fill_tiles(map, 10, 4, 1, 8, TILE_WALL);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает вторую комнату третьего уровеня игры
 * @param map Указатель на карту
 * @param width Ширина карты
 * @param height Высота карты
 */
map_t *room_3_2(int *map)
{
	int tiles_fire[] = { TILE_FIRE_1, TILE_FIRE_2 };
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
	map_fill_tiles(map, 0, 0, 18, 4, TILE_WALL);
	map_fill_tiles(map, 20, 0, 20, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, 18, 1, tiles, 2);
	map_fill_chessorder(map, 20, 4, 20, 1, tiles, 2);
	build_stairs(map, 18, 0, 9);

	map_fill_tiles(map, 17, 9, 3, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 0, 24, SCREEN_COLS, 1, TILE_WALL);
	map_fill_tiles(map, 0, 19, 2, 5, TILE_WALL);
	map_fill_tiles(map, 0, 9, 1, 10, TILE_WALL);
	map_fill_tiles(map, 4, 9, 1, 10, TILE_WALL);
	map_fill_tiles(map, 7, 9, 1, 10, TILE_WALL);
	map_fill_tiles(map, 10, 9, 1, 10, TILE_WALL);
	map_fill_tiles(map, 13, 9, 1, 10, TILE_WALL);
	map_fill_tiles(map, 1, 9, 3, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 2, 19, 3, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 7, 19, 13, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 14, 18, 4, 1, TILE_WALL);
	map_fill_tiles(map, 14, 15, 1, 3, TILE_WALL);
	map_fill_tiles(map, 17, 15, 1, 3, TILE_WALL);
	map_fill_tiles(map, 14, 14, 15, 1, TILE_WALL);
	map_fill_tiles(map, 38, 9, 2, 15, TILE_WALL);
	map_fill_tiles(map, 35, 9, 3, 3, TILE_WALL);
	map_fill_tiles(map, 33, 9, 2, 1, TILE_WALL);
	map_fill_tiles(map, 31, 9, 1, 1, TILE_WALL);
	map_fill_tiles(map, 35, 15, 3, 2, TILE_WALL);
	map_fill_tiles(map, 36, 17, 2, 1, TILE_WALL);
	map_fill_tiles(map, 37, 18, 1, 1, TILE_WALL);

	build_rope(map, 32, 9, 12);

	build_platform(map, 1, 10, 3);
	build_platform(map, 1, 11, 3);
	build_platform(map, 1, 12, 3);
	build_platform(map, 1, 13, 3);
	build_platform(map, 1, 15, 3);
	build_platform(map, 1, 16, 3);
	build_platform(map, 1, 17, 3);
	build_platform(map, 1, 18, 3);
	build_platform(map, 2, 20, 1);
	build_platform(map, 2, 21, 1);
	build_platform(map, 2, 22, 1);
	build_platform(map, 2, 23, 1);
	build_platform(map, 5, 9, 2);
	build_platform(map, 8, 9, 2);
	build_platform(map, 11, 9, 2);

	build_track(map, 20, 19, 10);

	map_fill_chessorder(map, 14, 13, 15, 1, tiles_fire, 2);
	map_fill_chessorder(map, 14, 12, 15, 1, tiles_fire, 2);
	map_fill_chessorder(map, 14, 11, 3, 1, tiles_fire, 2);
	map_fill_chessorder(map, 19, 11, 3, 1, tiles_fire, 2);
	map_fill_chessorder(map, 24, 11, 3, 1, tiles_fire, 2);
	map_fill_chessorder(map, 8, 16, 2, 3, tiles_fire, 2);
	map_fill_chessorder(map, 11, 16, 2, 3, tiles_fire, 2);
	map_fill_chessorder(map, 5, 23, 2, 1, tiles_fire, 2);

	build_door(map, 27, 15, 4);

	map_fill_tiles(map, 18, 15, 1, 1, TILE_COL_RIGHT);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает третью комнату третьего уровеня игры
 * @param map Указатель на карту
 * @param width Ширина карты
 * @param height Высота карты
 */
map_t *room_3_3(int *map)
{
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
	map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);
	map_fill_tiles(map, 0, 9, 19, 17, TILE_WALL);
	build_stairs(map, 19, 9, SCREEN_ROWS - 9);
	map_fill_tiles(map, 21, 9, SCREEN_COLS - 21, 17, TILE_WALL);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает четвертую комнату третьего уровеня игры
 * @param map Указатель на карту
 * @param width Ширина карты
 * @param height Высота карты
 */
map_t *room_3_4(int *map)
{
	int tiles_fire[] = { TILE_FIRE_1, TILE_FIRE_2 };
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
	map_fill_tiles(map, 0, 0, 19, 4, TILE_WALL);
	map_fill_tiles(map, 21, 0, 19, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, 19, 1, tiles, 2);
	map_fill_chessorder(map, 21, 4, 19, 1, tiles, 2);

	map_fill_tiles(map, 0, 9, 8, 16, TILE_WALL);
	map_fill_tiles(map, 8, 11, 1, 14, TILE_WALL);
	map_fill_tiles(map, 9, 13, 1, 12, TILE_WALL);
	map_fill_tiles(map, 10, 15, 1, 10, TILE_WALL);
	map_fill_tiles(map, 11, 17, 1, 8, TILE_WALL);
	map_fill_tiles(map, 12, 19, 1, 6, TILE_WALL);
	map_fill_tiles(map, 13, 21, 1, 4, TILE_WALL);
	map_fill_tiles(map, 14, 24, 5, 1, TILE_WALL);
	map_fill_tiles(map, 17, 21, 2, 3, TILE_WALL);
	map_fill_tiles(map, 21, 21, 2, 3, TILE_WALL);
	map_fill_tiles(map, 21, 24, 5, 1, TILE_WALL);
	map_fill_tiles(map, 30, 13, 1, 12, TILE_WALL);
	map_fill_tiles(map, 29, 15, 1, 10, TILE_WALL);
	map_fill_tiles(map, 28, 17, 1, 8, TILE_WALL);
	map_fill_tiles(map, 27, 19, 1, 6, TILE_WALL);
	map_fill_tiles(map, 26, 21, 1, 4, TILE_WALL);
	map_fill_tiles(map, 31, 11, 1, 7, TILE_WALL);
	map_fill_tiles(map, 32, 9, 3, 9, TILE_WALL);
	map_fill_tiles(map, 31, 23, 7, 2, TILE_WALL);
	map_fill_tiles(map, 37, 9, 1, 9, TILE_WALL);
	map_fill_tiles(map, 38, 9, 2, 16, TILE_WALL);

	map_fill_tiles(map, 13, 9, 1, 2, TILE_WALL);
	map_fill_tiles(map, 14, 9, 1, 4, TILE_WALL);
	map_fill_tiles(map, 15, 9, 2, 6, TILE_WALL);
	map_fill_tiles(map, 16, 15, 8, 2, TILE_WALL);
	map_fill_tiles(map, 19, 11, 2, 4, TILE_WALL);
	map_fill_tiles(map, 23, 9, 2, 6, TILE_WALL);
	map_fill_tiles(map, 25, 9, 1, 4, TILE_WALL);
	map_fill_tiles(map, 26, 9, 1, 2, TILE_WALL);

	build_stairs(map, 19, 0, 11);
	build_stairs(map, 35, 9, 14);
	build_stairs(map, 19, 21, 4);

	map_fill_chessorder(map, 17, 12, 2, 3, tiles_fire, 2);
	map_fill_chessorder(map, 21, 12, 2, 3, tiles_fire, 2);
	map_fill_chessorder(map, 14, 23, 3, 1, tiles_fire, 2);
	map_fill_chessorder(map, 23, 23, 3, 1, tiles_fire, 2);

	map_fill_tiles(map, 31, 18, 1, 1, TILE_COL_RIGHT);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает пятую комнату третьего уровеня игры
 * @param map Указатель на карту
 * @param width Ширина карты
 * @param height Высота карты
 */
map_t *room_3_5(int *map)
{
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
	map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);
	map_fill_tiles(map, 0, 9, 19, 17, TILE_WALL);
	build_stairs(map, 19, 9, SCREEN_ROWS - 9);
	map_fill_tiles(map, 21, 9, SCREEN_COLS - 21, 17, TILE_WALL);
	map_fill_tiles(map, 36, 4, 1, 8, TILE_WALL);
map_t *m = create_map(map); return m; }
