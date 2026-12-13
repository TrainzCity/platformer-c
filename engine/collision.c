#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "collision.h"

/**
 * @brief Создаёт фигуру и копирует в неё переданные прямоугольники
 *
 * @param f Указатель на фигуру, в которую будут записаны данные
 * @param parts Массив прямоугольников для создания фигуры
 * @param count Количество прямоугольников в массиве
 * @return true, если фигура успешно создана, иначе false
 */
bool figure_create(figure_t *f, const rect_t parts[], int count)
{
    if (f == NULL || count < 0)
        return false;

    if (count > 0 && parts == NULL)
        return false;

    f->parts = NULL;
    f->count = 0;

    if (count == 0)
        return true;

    f->parts = malloc(count * sizeof(rect_t));

    if (f->parts == NULL)
        return false;

    for (int i = 0; i < count; i++) {
        f->parts[i] = parts[i];
    }

    f->count = count;

    return true;
}
/**
 * @brief Освобождает память, выделенную для прямоугольников фигуры
 *
 * @param f Указатель на фигуру, память которой нужно освободить
 */
void figure_free(figure_t *f)
{
    if (f == NULL)
        return;

    free(f->parts);

    f->parts = NULL;
    f->count = 0;
}
/**
 * @brief Проверяет правильность размеров прямоугольника
 *
 * @param r Указатель на проверяемый прямоугольник
 * @return true, если прямоугольник корректный, иначе false
 */
bool rect_valid(const rect_t *r)
{
    if (r == NULL)
        return false;

    return r->w > 0 && r -> h > 0;
}

/**
 * @brief Проверяет, пересекается ли прямоугольник хотя бы с одним прямоугольником массива
 *
 * @param r Указатель на проверяемый прямоугольник
 * @param set Массив прямоугольников, с которыми проверяется пересечение
 * @param count Количество прямоугольников в массиве
 * @return true, если найдено пересечение, иначе false
 */
bool rect_intorset(const rect_t *r, const rect_t *set, int count)
{
    if (!rect_valid(r)|| set == NULL || count <= 0)
        return false;

    for (int i = 0; i < count; i++)
    {
        if (r->x < set[i].x + set[i].w &&
            r->x + r->w > set[i].x &&
            r->y < set[i].y + set[i].h &&
            r->y + r->h > set[i].y)
            return true;
    }

    return false;
}
/**
 * @brief Проверяет правильность фигуры и всех её прямоугольников
 *
 * @param f Указатель на проверяемую фигуру
 * @return true, если фигура корректная, иначе false
 */
bool figure_valid(const figure_t *f)
{
    if (f == NULL || f->count < 0)
        return false;

    if (f->count > 0 && f->parts == NULL)
        return false;

    for (int i = 0; i < f->count; i++)
    {
        if (!rect_valid(&f->parts[i]))
            return false;
    }

    return true;
}
/**
 * @brief Проверяет, пересекаются ли две фигуры
 *
 * @param a Указатель на первую фигуру
 * @param b Указатель на вторую фигуру
 * @return true, если фигуры пересекаются, иначе false
 */
bool figures_intersect(const figure_t *a, const figure_t *b)
{
    if (!figure_valid(a) || !figure_valid(b))
        return false;

    for (int i = 0; i < a->count; i++)
    {
        if (rect_intorset(&a->parts[i], b->parts, b->count))
            return true;
    }

    return false;
}
