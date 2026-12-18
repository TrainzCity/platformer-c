#ifndef OBJECTS_H
#define OBJECTS_H

/// Список объектов
typedef struct {
    /// Начало списка
    object_t *head;
    /// Конец списка
    object_t *tail;
} object_list_t;

object_list_t *create_object_list();
void list_add_object(object_list_t *list, object_t *obj);
void list_remove_object(object_list_t *list, object_t *obj);
void list_remove_objects(object_list_t *list);
void list_free(object_list_t *list);

#endif
