#include "engine/engine.h"
#include "generator.h"
#include "rooms.h"

/**
 * @brief Создает первую комнату восьмого этажа.
 * @param map Указатель на карту.
 */
map_t *room_8_1(int *map)
{
    room_8_9(map);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает вторую комнату восьмого этажа.
 * @param map Указатель на карту
 */
map_t *room_8_2(int *map)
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
map_t *m = create_map(map); return m; }

/**
 * @brief Создает третью комнату восьмого этажа.
 * @param map Указатель на карту.
 */
map_t *room_8_3(int *map)
{
    room_6_10(map);

    map_fill_tiles(map, 11, 19, 1, 4, TILE_EMPTY);
    map_fill_tiles(map, 27, 19, 1, 4, TILE_EMPTY);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает четвертую комнату восьмого этажа.
 * @param map Указатель на карту.
 */
map_t *room_8_4(int *map)
{
    room_7_10(map);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает шестую комнату восьмого этажа.
 * @param map Указатель на карту.
 */
map_t *room_8_6(int *map)
{
    room_5_4(map);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает седьмую комнату восьмого этажа.
 * @param map Указатель на карту.
 */
map_t *room_8_7(int *map)
{
    room_3_3(map);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает восьмую комнату восьмого этажа.
 * @param map Указатель на карту.
 */
map_t *room_8_8(int *map)
{
    room_4_2(map);
    map_fill_tiles(map, 26, 5, 1, 4, TILE_WALL);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает девятую комнату восьмого этажа.
 * @param map Указатель на карту.
 */
map_t *room_8_9(int *map)
{
    room_3_3(map);
    map_fill_tiles(map, 0, 5, 1, 4, TILE_WALL);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает десятую комнату восьмого этажа.
 * @param map Указатель на карту.
 */
map_t *room_8_10(int *map)
{
    room_4_3(map);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает одиннадцатую комнату восьмого этажа.
 * @param map Указатель на карту.
 */
map_t *room_8_11(int *map)
{
    room_8_3(map);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает двенадцатую комнату восьмого этажа.
 * @param map Указатель на карту.
 */
map_t *room_8_12(int *map)
{
    room_8_3(map);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает тринадцатую комнату восьмого этажа.
 * @param map Указатель на карту.
 */
map_t *room_8_13(int *map)
{
    room_8_3(map);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает четырнадцатую комнату восьмого этажа.
 * @param map Указатель на карту.
 */
map_t *room_8_14(int *map)
{
    int tiles[] = { TILE_HALF_WALL, TILE_WALL };

    room_8_2(map);

    map_fill_tiles(map, 19, 0, 2, 4, TILE_WALL);
    map_fill_chessorder(map, 19, 4, 2, 1, tiles, 2);
    map_fill_tiles(map, 19, 5, 2, 4, TILE_EMPTY);
map_t *m = create_map(map); return m; }

/**
 * @brief Создает пятнадцатую комнату восьмого этажа.
 * @param map Указатель на карту.
 */
map_t *room_8_15(int *map)
{
    room_3_5(map);
map_t *m = create_map(map); return m; }
