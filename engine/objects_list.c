/**
 * @file   objects_list.c
 * @author alex <alex@alex-home>
 * @date   Fri Dec 11 07:46:10 2026
 * 
 * @brief  Абстрактный тип - список игровых объектов
 * 
 */

#include <stdlib.h>
#include "engine.h"

/*
 * create_object_list - создать пустой список объектов.
 */
object_list_t *create_object_list()
{
    object_list_t *list = malloc(sizeof(object_list_t));

    if (list == NULL)
        return NULL;
    list->head = NULL;
    list->tail = NULL;
    return list;
}

/*
 * list_add_object - добавить объект в конец списка.
 */
void list_add_object(object_list_t *list, object_t *obj)
{
    if (list == NULL || obj == NULL)
        return;
    obj->next = NULL;
    obj->prev = list->tail;
    if (list->tail != NULL)
        list->tail->next = obj;
    else
        list->head = obj;
    list->tail = obj;
}

/*
 * list_remove_object - пометить объект на удаление (current_state = -1).
 * Объект остаётся в списке до вызова list_remove_objects, поэтому обход
 * списка можно продолжить по указателю next.
 */
void list_remove_object(object_list_t *list, object_t *obj)
{
    if (list == NULL || obj == NULL)
        return;
    obj->current_state = -1;
}

/*
 * unlink_object - исключить объект из списка, освободить объект и его спрайт
 * через delete_object и вернуть указатель на следующий объект.
 */
static object_t *unlink_object(object_list_t *list, object_t *obj)
{
    object_t *next = obj->next;

    if (obj->prev != NULL)
        obj->prev->next = next;
    else
        list->head = next;
    if (next != NULL)
        next->prev = obj->prev;
    else
        list->tail = obj->prev;
    delete_object(obj);
    return next;
}

/*
 * list_remove_objects - удалить объекты с current_state == -1.
 * Вызывается после завершения обхода списка.
 */
void list_remove_objects(object_list_t *list)
{
    if (list == NULL)
        return;
    object_t *cur = list->head;
    while (cur != NULL) {
        if (cur->current_state == -1)
            cur = unlink_object(list, cur);
        else
            cur = cur->next;
    }
}

/*
 * list_free - удалить все объекты со спрайтами и освободить сам список.
 */
void list_free(object_list_t *list)
{
    if (list == NULL)
        return;
    object_t *cur = list->head;
    while (cur != NULL)
        cur = unlink_object(list, cur);
    free(list);
}
