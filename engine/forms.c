#include <stddef.h>
#include <stdlib.h>
#include "forms.h"

/**
 * @brief Создает форму из массива прямоугольников
 * @param parts массив из параметров прямоугольников, идущих по 4 значения: x, y, w, h
 * x, y - координаты левого верхнего угла в изображении
 * w, h - длина и ширина прямоугольника
 * @param count Количество прямоугольников в массиве
 * @return Созданная форма. Если parts == NULL или count <= 0, возвращается пустая форма
 */
form_t create_form(int *parts, int count)
{
    form_t form = { NULL, 0 };
    if (parts == NULL || count <= 0)
        return form;
    form.parts = malloc(count * sizeof(rect_t));
    if (form.parts == NULL)
        return form;
    for (int i = 0; i < count; i++) {
        form.parts[i].x = parts[i * 4 + 0];
        form.parts[i].y = parts[i * 4 + 1];
        form.parts[i].w = parts[i * 4 + 2];
        form.parts[i].h = parts[i * 4 + 3];
    }
    form.count = count;
    return form;
}

/**
 * @brief Освобождает память, занятую формой
 * @param form Указатель на форму
 */
void form_free(form_t *form)
{
    if (form == NULL)
        return;
    free(form->parts);
    form->parts = NULL;
    form->count = 0;
}

/**
 * @brief Проверяет пересечение двух прямоугольников
 * @param ax, ay, aw, ah Параметры первого прямоугольника
 * @param bx, by, bw, bh Параметры второго прямоугольника
 * @return 1, если прямоугольники пересекаются, 0 если не пересекаются или хоть один прямоугольник не корректен
 */
int rects_intersects(int ax, int ay, int aw, int ah, int bx, int by, int bw, int bh)
{
    if (aw <= 0 || ah <= 0 || bw <= 0 || bh <= 0)
        return 0;
    return ax < bx + bw && ax + aw > bx && ay < by + bh && ay + ah > by;
}

/**
 * @brief Проверяет пересечение формы с прямоугольником
 * @param form Указатель на форму
 * @param ox, oy координаты левого верхнего угла объекта
 * @param x, y, w, h Параметры прямоугольника
 * @return 1, если форма пересекается с прямоугольником, 0 если не пересекаются или форма пустая или не корректная
 */
int form_intersects_rect(form_t *form, int ox, int oy, int x, int y, int w, int h)
{
    if (form == NULL || form->count == 0 || form->parts == NULL)
        return 0;
    for (int i = 0; i < form->count; i++) {
        rect_t r = form->parts[i];
        if (rects_intersects(r.x + ox, r.y + oy, r.w, r.h, x, y, w, h))
            return 1;
    }
    return 0;
}

/**
 * @brief Проверяет пересечение двух форм
 * @param form1, form2 Указатели на формы
 * @param ox1, oy1 Координаты левого верхнего угла первого объекта
 * @param ox2, oy2 Координаты левого верхнего угла второго объекта
 * @return 1, если формы пересекаются, 0 если не пересекаются или хотя бы одна форма пустая или не корректная
 */
int form_intersects_form(form_t *form1, form_t *form2, int ox1, int oy1, int ox2, int oy2)
{
    if (form1 == NULL || form2 == NULL || form1->count == 0 || form2->count == 0 || form1->parts == NULL || form2->parts == NULL)
        return 0;
    for (int i = 0; i < form1->count; i++) {
        rect_t r1 = form1->parts[i];
        for (int j = 0; j < form2->count; j++) {
            rect_t r2 = form2->parts[j];
            if (rects_intersects(r1.x + ox1, r1.y + oy1, r1.w, r1.h, r2.x + ox2, r2.y + oy2, r2.w, r2.h))
                return 1;
        }
    }
    return 0;
}