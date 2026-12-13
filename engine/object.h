#ifndef WORLD_H
#define WORLD_H

typedef struct object_t object_t;

#include "states.h"

 /**
  * @brief Структура физического объекта (узел двусвязного списка).
  */
struct object_t {
    vec3_t pos; // Позиция объекта в пространстве
    vec3_t v; // Вектор скорости (velocity)
    vec3_t a;  // Вектор ускорения (accel)
    state_t* state; // Текущее состояние объекта
    sprite_t* sprite; // Спрайт с анимацией текущего состояния
    struct object_t* next; // Указатель на следующий объект
    struct object_t* prev; // Указатель на предыдущий объект
};


object_t* create_object(vec3_t pos, vec3_t v, vec3_t a, int state_id);
void object_set_state(object_t *o, int state);
void object_update(object_t *o);
void set_velocity(object_t* o, vec3_t v);
void set_accel(object_t* o, vec3_t a);


#endif // !WORLD_H
