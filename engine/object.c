/**
 * @file objects.c
 * @brief Функции объектов
 */

#include <stdio.h>
#include <stdlib.h>
#include "engine.h"

/**
 * Создаёт игровой объект. Задаёт физические параметры, назначает
 * начальное состояние и создаёт спрайт с его анимацией.
 *
 * @param type тип объекта
 * @param pos начальное положение объекта
 * @param state_id идентификатор начального состояния объекта
 * @return указатель на созданный объект или NULL при ошибке выделения памяти
 */
object_t* create_object(int type, vec3_t pos, int state_id)
{
    object_t* new_obj = (object_t*)malloc(sizeof(object_t));
    if (new_obj == NULL) 
        return NULL;

    new_obj->type = type;
    new_obj->pos = pos;
    new_obj->v = vec3_create(0, 0, 0);
    new_obj->a = vec3_create(0, 0, 0);

    // Начальное состояние и спрайт с его анимацией
    new_obj->current_state = state_id;
    new_obj->state = get_state(state_id);
    new_obj->sprite = NULL;
    if (new_obj->state != NULL && new_obj->state->animation != NULL) 
        new_obj->sprite = add_animation(new_obj->state->animation, pos.x, pos.y, pos.z);

    new_obj->next = NULL;
    new_obj->prev = NULL;
    return new_obj;
}

/**
 * Функция установки новой скорости игрового объекта.
 *
 * @param o указатель на игровой объект
 * @param v новый вектор скорости
 */
void set_velocity(object_t* o, vec3_t v) 
{
    if (o != NULL) 
        o->v = v;
}

/**
 * Функция установки нового ускорения игрового объекта.
 *
 * @param o указатель на игровой объект
 * @param a новый вектор ускорения
 */
void set_accel(object_t* o, vec3_t a) 
{
    if (o != NULL)
        o->a = a;
}

/**
 * Функция установки нового состояния игрового объекта.
 * Удаляет текущий спрайт объекта, назначает новое состояние,
 * создаёт спрайт с анимацией нового состояния и вызывает функцию first.
 * Помеченный на удаление объект сохраняет метку.
 *
 * @param o указатель на игровой объект
 * @param state идентификатор нового состояния
 */
void object_set_state(object_t *o, int state)
{
    if (!o || o->current_state == -1)
        return;
    state_t *next = get_state(state);
    if (next == NULL)
        return;
    if (o->sprite)
        remove_sprite(o->sprite);
    o->sprite = NULL;
    o->current_state = state;
    o->state = next;
    if (o->state->animation)
        o->sprite = add_animation(o->state->animation, o->pos.x, o->pos.y, o->pos.z);
    if (o->state->first)
        o->state->first(o);
}

/**
 * Функция обновления состояния игрового объекта за один кадр.
 * Объект с меткой удаления пропускается.
 * Пересчитывает скорость и координаты объекта, обновляет позицию спрайта, 
 * а также вызывает функцию update текущего состояния.
 *
 * @param o указатель на игровой объект
 */
void object_update(object_t *o)
{
    if (o->current_state == -1)
        return;
    o->v = vec3_add(o->v, o->a);
    o->pos = vec3_add(o->pos, o->v);
    if (o->sprite)
        move_sprite(o->sprite, o->pos.x, o->pos.y);
    if (o->state && o->state->update)
        o->state->update(o);
}

/**
 * Удаляет объект и освобождает память
 *
 * @param obj указатель на игровой объект
 */

void delete_object(object_t *obj)
{
    if (!obj)
        return;
    remove_sprite(obj->sprite);
    free(obj);
}
