#include "engine/engine.h"
#include "generator.h"

/**
 * @brief Создает девятую комнату десятого уровня игры
 *        (синяя комната: три этажа, две лестницы, канат, две двери, огонь внизу)
 * @param map Указатель на карту
 */
map_t *room_10_9(int *map)
{
	int tiles_fire[] = { TILE_FIRE_1, TILE_FIRE_2 };
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
	map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);

	map_fill_tiles(map, 0, 9, 6, 1, TILE_WALL);
	map_fill_tiles(map, 6, 9, 31, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 35, 9, 1, 1, TILE_WALL);
	map_fill_tiles(map, 37, 9, 3, 1, TILE_WALL);

	map_fill_tiles(map, 0, 10, 5, 1, TILE_WALL);
	map_fill_tiles(map, 0, 11, 4, 3, TILE_WALL);

	map_fill_tiles(map, 0, 14, 8, 1, TILE_WALL);
	map_fill_tiles(map, 8, 14, 29, 1, TILE_HALF_WALL);

	map_fill_tiles(map, 0, 15, 6, 1, TILE_WALL);
	map_fill_tiles(map, 0, 16, 5, 3, TILE_WALL);
	map_fill_tiles(map, 37, 14, 3, 6, TILE_WALL);

	map_fill_tiles(map, 0, 19, 10, 1, TILE_WALL);
	map_fill_tiles(map, 10, 19, 5, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 34, 19, 3, 1, TILE_HALF_WALL);
	build_platform(map, 15, 19, 19);

	map_fill_tiles(map, 0, 20, 9, 1, TILE_WALL);
	map_fill_tiles(map, 0, 21, 7, 1, TILE_WALL);
	map_fill_tiles(map, 0, 22, 6, 1, TILE_WALL);
	map_fill_tiles(map, 0, 23, 5, 1, TILE_WALL);
	map_fill_tiles(map, 0, 24, SCREEN_COLS, 1, TILE_WALL);
	map_fill_chessorder(map, 9, 20, 31, 1, tiles_fire, 2);
	map_fill_chessorder(map, 7, 21, 33, 1, tiles_fire, 2);
	map_fill_chessorder(map, 6, 22, 34, 1, tiles_fire, 2);
	map_fill_chessorder(map, 5, 23, 35, 1, tiles_fire, 2);

	build_stairs(map, 28, 9, 5);
	build_stairs(map, 10, 14, 5);
	build_rope(map, 15, 14, 5);

	build_door(map, 35, 5, 4);
	build_door(map, 35, 10, 4);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает десятую комнату десятого уровня игры
 *        (синяя комната: перевернутая пирамида, уступы по бокам, огонь внизу)
 * @param map Указатель на карту
 */
map_t *room_10_10(int *map)
{
	int tiles_fire[] = { TILE_FIRE_1, TILE_FIRE_2 };
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
	map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);

	map_fill_tiles(map, 9, 4, 22, 1, TILE_WALL);
	map_fill_tiles(map, 10, 5, 20, 1, TILE_WALL);
	map_fill_tiles(map, 11, 6, 18, 1, TILE_WALL);
	map_fill_tiles(map, 12, 7, 16, 1, TILE_WALL);
	map_fill_tiles(map, 13, 8, 14, 1, TILE_WALL);
	map_fill_tiles(map, 14, 9, 12, 1, TILE_WALL);
	map_fill_tiles(map, 15, 10, 10, 1, TILE_WALL);
	map_fill_tiles(map, 16, 11, 8, 1, TILE_WALL);
	map_fill_tiles(map, 17, 12, 6, 1, TILE_WALL);
	map_fill_tiles(map, 18, 13, 4, 1, TILE_WALL);
	map_fill_tiles(map, 19, 14, 2, 1, TILE_WALL);

	map_fill_tiles(map, 0, 9, 4, 1, TILE_WALL);
	map_fill_tiles(map, 36, 9, 4, 1, TILE_WALL);
	map_fill_tiles(map, 0, 14, 8, 1, TILE_WALL);
	map_fill_tiles(map, 32, 14, 8, 1, TILE_WALL);
	map_fill_tiles(map, 0, 19, 9, 1, TILE_WALL);
	map_fill_tiles(map, 31, 19, 9, 1, TILE_WALL);

	map_fill_chessorder(map, 0, 20, 9, 1, tiles_fire, 2);
	map_fill_chessorder(map, 0, 21, 10, 1, tiles_fire, 2);
	map_fill_chessorder(map, 0, 22, 11, 1, tiles_fire, 2);
	map_fill_chessorder(map, 0, 23, 12, 1, tiles_fire, 2);
	map_fill_chessorder(map, 0, 24, 13, 1, tiles_fire, 2);

	map_fill_chessorder(map, 31, 20, 9, 1, tiles_fire, 2);
	map_fill_chessorder(map, 30, 21, 10, 1, tiles_fire, 2);
	map_fill_chessorder(map, 29, 22, 11, 1, tiles_fire, 2);
	map_fill_chessorder(map, 28, 23, 12, 1, tiles_fire, 2);
	map_fill_chessorder(map, 27, 24, 13, 1, tiles_fire, 2);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает семнадцатую комнату десятого уровня игры
 *        (зеленая комната: лестница сверху, коридор, мост над огненной ямой)
 * @param map Указатель на карту
 */
map_t *room_10_17(int *map)
{
	int tiles_fire[] = { TILE_FIRE_1, TILE_FIRE_2 };
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_WALL);
	map_fill_chessorder(map, 0, 4, 24, 1, tiles, 2);

	map_fill_tiles(map, 0, 5, 24, 4, TILE_EMPTY);

	map_fill_tiles(map, 5, 9, 3, 1, TILE_HALF_WALL);
	build_platform(map, 8, 9, 16);

	map_fill_tiles(map, 5, 10, 19, 2, TILE_EMPTY);
	map_fill_chessorder(map, 5, 12, 19, 2, tiles_fire, 2);
	map_fill_chessorder(map, 5, 14, 13, 1, tiles_fire, 2);
	map_fill_chessorder(map, 6, 15, 14, 1, tiles_fire, 2);
	map_fill_chessorder(map, 7, 16, 14, 1, tiles_fire, 2);
	map_fill_chessorder(map, 8, 17, 4, 1, tiles_fire, 2);
	map_fill_chessorder(map, 15, 17, 6, 1, tiles_fire, 2);
	map_fill_chessorder(map, 10, 18, 10, 1, tiles_fire, 2);
	map_fill_chessorder(map, 13, 19, 1, 2, tiles_fire, 2);
	map_fill_chessorder(map, 17, 19, 2, 1, tiles_fire, 2);
	map_fill_chessorder(map, 14, 20, 1, 1, tiles_fire, 2);

	build_stairs(map, 19, 0, 9);
map_t *m = create_map(map); return m; }
