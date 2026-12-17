#ifndef WORLD_H
#define WORLD_H

typedef struct object_t object_t;

#include "states.h"

 /**
  * @brief Структура физического объекта (узел двусвязного списка).
  */
struct object_t {
    int type; // Тип объекта
    vec3_t pos; // Позиция объекта в пространстве
    vec3_t v; // Вектор скорости (velocity)
    vec3_t a;  // Вектор ускорения (accel)
    int current_state; // id текущего состояния объекта
    state_t* state; // Текущее состояние объекта
    sprite_t* sprite; // Спрайт с анимацией текущего состояния
    struct object_t* next; // Указатель на следующий объект
    struct object_t* prev; // Указатель на предыдущий объект
};


object_t* create_object(int type, vec3_t pos, int state_id);
void set_velocity(object_t* o, vec3_t v);
void set_accel(object_t* o, vec3_t a);
void object_set_state(object_t *o, int state);
void object_update(object_t *o);
void delete_object(object_t *obj);


#endif // !WORLD_H
