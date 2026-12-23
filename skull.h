#ifndef SKULL_H
#define SKULL_H

// инициализация всех состояний черепов
void init_skulls();

// создать череп, tx, ty - координаты в тайлах верхнего левого тайла (сделать общий макрос)
// dir - направление, 1 - вправо, -1 - влево
void create_slow_skull(map_t *m, int tx, int ty, int dir);
void create_fast_skull(map_t *m, int tx, int ty, int dir);

// создать прыгающий череп, tx, ty - координаты в тайлах верхнего левого тайла (сделать общий макрос)
// dir - направление начального движения, 1 - вправо, -1 - влево
void create_slow_jump_skull(map_t *m, int tx, int ty, int dir);
void create_fast_jump_skull(map_t *m, int tx, int ty, int dir);

#endif
