#include <stdbool.h>

/**
 *@brief Структура прямоугольника.
 *
 *@param x координата левого верхнего угла по оси X
 * @param y координата левого верхнего угла по оси Y
 * @param w ширина прямоугольника
 * @param h высота прямоугольника
 */
typedef struct {
    int x;
    int y;
    int w;
    int h;
} rect_t;
/**
 * @brief Структура фигуры, состоящей из нескольких прямоугольников
 *
 * @param parts Динамический массив прямоугольников
 * @param count Количество прямоугольников в фигуре
 */
typedef struct {
    rect_t *parts;
    int count;
} figure_t;
/**
 * @brief Создаёт фигуру и копирует в неё переданные прямоугольники
 *
 * @param f Указатель на фигуру, в которую будут записаны данные
 * @param parts Массив прямоугольников для создания фигуры
 * @param count Количество прямоугольников в массиве
 * @return true, если фигура успешно создана, иначе false
 */
bool figure_create(figure_t *f, const rect_t parts[], int count);
/**
 * @brief Освобождает память, выделенную для прямоугольников фигуры
 *
 * @param f Указатель на фигуру, память которой нужно освободить
 */
void figure_free(figure_t *f);
/**
 * @brief Проверяет правильность размеров прямоугольника
 *
 * @param r Указатель на проверяемый прямоугольник
 * @return true, если прямоугольник корректный, иначе false
 */
bool rect_valid(const rect_t *r);
/**
 * @brief Проверяет, пересекается ли прямоугольник хотя бы с одним прямоугольником массива
 *
 * @param r Указатель на проверяемый прямоугольник
 * @param set Массив прямоугольников, с которыми проверяется пересечение
 * @param count Количество прямоугольников в массиве
 * @return true, если найдено пересечение, иначе false
 */
bool rect_intorset(const rect_t *r, const rect_t *set, int count);
/**
 * @brief Проверяет правильность фигуры и всех её прямоугольников
 *
 * @param f Указатель на проверяемую фигуру
 * @return true, если фигура корректная, иначе false
 */
bool figure_valid(const figure_t *f);
/**
 * @brief Проверяет, пересекаются ли две фигуры
 *
 * @param a Указатель на первую фигуру
 * @param b Указатель на вторую фигуру
 * @return true, если фигуры пересекаются, иначе false
 */
bool figures_intersect(const figure_t *a, const figure_t *b);
