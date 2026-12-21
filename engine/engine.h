#ifndef ENGINE_H
#define ENGINE_H

#include "backend.h"
#include "image.h"
#include "animation.h"
#include "graphics.h"
#include "vec3.h"
#include "object.h"
#include "objects_list.h"
#include "collision.h"
#include "map.h"
#include "audio/synth.h"

void world_init(int rows, int cols);
void set_map_size(int width, int height);
void set_map(map_t *map, int row, int col);
map_t *get_map(object_t *obj);
map_t *get_map_local(object_t *obj);
void set_onchange_map(void (*func)(map_t *, map_t *));
void set_player_object(object_t *obj);
void add_object(object_t *obj);
void remove_object(object_t *obj);
void engine_run();

extern int map_width;
extern int map_height;

#endif // !ENGINE_H
