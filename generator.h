enum {
    TILE_EMPTY,
    TILE_WALL,
    TILE_HALF_WALL,
    TILE_PLATFORM,
    TILE_ROPE_START,
    TILE_ROPE,
    TILE_BLUE_DOOR,
    TILE_TRACK_START,
    TILE_TRACK,
    TILE_TRACK_END,
    TILE_TRACK_START_2,
    TILE_TRACK_2,
    TILE_TRACK_END_2,
    TILE_TRACK_START_3,
    TILE_TRACK_3,
    TILE_TRACK_END_3,
    TILE_TRACK_START_4,
    TILE_TRACK_4,
    TILE_TRACK_END_4,
    TILE_PLATFORM_2,
    TILE_PLATFORM_3,    
    TILE_LADDER_LEFT,
    TILE_LADDER_RIGHT,
    TILE_COL_LEFT,
    TILE_COL_RIGHT,
    TILE_FIRE_1,
    TILE_FIRE_2,
    TILE_LADDER_TOP_LEFT,   ///< Левая половина верхушки лестницы в кладке
    TILE_LADDER_TOP_RIGHT,  ///< Правая половина верхушки лестницы в кладке
    TILE_BRIDGE,
    TILE_FIRE_3,
    TILE_FIRE_4,
    TILE_LAVA_BRICK_1,
    TILE_LAVA_BRICK_2,
    TILE_LAVA,
    TILE_LAVA_BRICK_3,
};
#define SCREEN_ROWS 25
#define SCREEN_COLS 40 

void map_set_tile(int *map, int y, int x, int tile);
void map_fill_tiles(int *map, int x, int y, int fill_width, int fill_height, int tile);
void map_fill_chessorder(int *map,
                         int x, int y, int fill_width, int fill_height,
                         int *tiles, int tile_count);
void build_platform(int *map, int x, int y, int length);
void build_rope(int *map, int x, int y, int length);
void build_track(int *map, int x, int y, int length);
void build_door(int *map, int x, int y, int length);
void build_stairs(int *map, int x, int y, int length);
