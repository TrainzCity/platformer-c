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
 * list_remove_object - удалить объект из списка и освободить его память.
 */
void list_remove_object(object_list_t *list, object_t *obj)
{
    if (list == NULL || obj == NULL)
        return;
    if (obj->prev != NULL)
        obj->prev->next = obj->next;
    else
        list->head = obj->next;
    if (obj->next != NULL)
        obj->next->prev = obj->prev;
    else
        list->tail = obj->prev;
    free(obj);
}

/*
 * list_free - освободить память всех объектов списка и самого списка.
 */
void list_free(object_list_t *list)
{
    object_t *cur;
    object_t *next;

    if (list == NULL)
        return;
    cur = list->head;
    while (cur != NULL) {
        next = cur->next;
        free(cur);
        cur = next;
    }
    free(list);
}
