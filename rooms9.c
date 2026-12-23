#include "engine/engine.h"
#include "rooms.h"
#include "generator.h"

map_t *room_9_10(int *map) 
{
    int tiles[] = { TILE_WALL, TILE_HALF_WALL };
    int fire_tiles[] = { TILE_FIRE_1, TILE_FIRE_2 };
    map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
    map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
    map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);
    build_stairs(map, 19, 0, 9);
    map_fill_tiles(map, 0, 9, 4, 5, TILE_WALL);    
    map_fill_tiles(map, 18, 9, 4, 5, TILE_WALL);  
    map_fill_tiles(map, 36, 9, 4, 5, TILE_WALL);  
    build_platform(map, 4, 9, 14);
    build_platform(map, 22, 9, 14);
    map_fill_chessorder(map, 4, 11, 14, 3, fire_tiles, 2);
    map_fill_chessorder(map, 22, 11, 14, 3, fire_tiles, 2); 
    map_fill_tiles(map, 0, 14, SCREEN_COLS, SCREEN_ROWS - 14, TILE_WALL);
    map_t *m = create_map(map);
    return m;
}





