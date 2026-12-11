#include <stdlib.h>
#include "gui.h"

/**
 * @brief Создает элемент графического интерфейса.
 * Спрайт элемента добавляется в текущее окно.
 * Список дочерних элементов пуст.
 * @param im Указатель на изображение элемента.
 * @param x Координата x элемента на экране.
 * @param y Координата y элемента на экране.
 * @param z Координата z элемента для определения порядка отрисовки.
 * @return Указатель на созданный элемент.
 */
gui_element_t *create_gui_element(image_t *im, int x, int y, int z)
{
    gui_element_t *elem = malloc(sizeof(gui_element_t));
    elem->sprite = add_sprite(im, x, y, z);
    elem->children = NULL;
    return elem;
}

/**
 * @brief Добавляет дочерний элемент в конец списка
 * дочерних элементов родителя. Дочерние элементы
 * выводятся в том порядке, в котором были добавлены.
 * @param elem Родительский элемент.
 * @param child Добавляемый дочерний элемент.
 */
void gui_add_child(gui_element_t *elem, gui_element_t *child)
{
    if (!elem || !child)
        return;
    gui_elements_list_t *item = malloc(sizeof(gui_elements_list_t));
    item->elem = child;
    item->next = NULL;
    if (!elem->children) {
        elem->children = item;
        return;
    }
    gui_elements_list_t *p = elem->children;
    while (p->next)
        p = p->next;
    p->next = item;
}
