/**
 * @file objects.c
 * @brief Функции объектов
 */

#include <stdio.h>
#include <stdlib.h>
#include "object.h"
#include "windows.h"

 // Указатель на первый элемент списка (голову) и счетчик объектов
object_t* head = NULL;

/**
 * Функция добавления нового игрового объекта в начало двусвязного списка.
 * Выделяет память под объект, задаёт физические параметры, назначает
 * начальное состояние и создаёт спрайт с его анимацией.
 *
 * @param pos начальные координаты объекта
 * @param v начальная скорость объекта
 * @param a начальное ускорение объекта
 * @param state_id идентификатор начального состояния объекта
 * @return указатель на созданный объект или NULL при ошибке выделения памяти
 */
object_t* create_object(vec3_t pos, vec3_t v, vec3_t a, int state_id) 
{
    object_t* new_obj = (object_t*)malloc(sizeof(object_t));
    if (new_obj == NULL) 
        return NULL;

    new_obj->pos = pos;
    new_obj->v = v;
    new_obj->a = a;

    // Начальное состояние и спрайт с его анимацией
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
 *
 * @param o указатель на игровой объект
 * @param state указатель на новое состояние
 */
void object_set_state(object_t *o, int state)
{
    if (!o)
        return;
    // Смена состояния сохраняет окно, которому принадлежит спрайт.
    window_t *selected_window = get_current_window();
    if (o->sprite) {
        set_current_window(o->sprite->window);
        remove_sprite(o->sprite);
    }
    o->sprite = NULL;
    o->state = get_state(state);
    if (o->state->animation)
        o->sprite = add_animation(o->state->animation, o->pos.x, o->pos.y, o->pos.z);
    set_current_window(selected_window);
    if (o->state->first)
        o->state->first(o);
}

/**
 * Функция обновления состояния игрового объекта за один кадр.
 * Пересчитывает скорость и координаты объекта, обновляет позицию спрайта, 
 * а также вызывает функцию update текущего состояния.
 *
 * @param o указатель на игровой объект
 */
void object_update(object_t *o)
{
    o->v = vec3_add(o->v, o->a);
    o->pos = vec3_add(o->pos, o->v);
    if (o->sprite)
        move_sprite(o->sprite, o->pos.x, o->pos.y);
    if (o->state && o->state->update)
        o->state->update(o);
}
