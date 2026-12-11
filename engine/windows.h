#ifndef WINDOWS_H
#define WINDOWS_H

#include "graphics.h"

/** Создает верхнее окно и делает его текущим. Координаты заданы в пикселях экрана. */
window_t *new_window(int x, int y, int width, int height);

/**
 * Удаляет окно и освобождает его спрайты. Изображения и анимации остаются
 * у вызывающего кода. Если окно было текущим, текущим становится верхнее.
 * Указатели на удаленные спрайты больше нельзя использовать.
 */
void remove_window(window_t *window);

/** Выбирает окно для новых спрайтов. NULL выбирает полноэкранное окно. */
void set_current_window(window_t *window);
window_t *get_current_window(void);

/** Вставляет новый спрайт в текущее окно по его координате z. */
void add_sprite_to_window(sprite_t *sprite);

/** Рисует окна от нижнего к верхнему с отсечением по границам каждого окна. */
void draw_windows(void);

#endif
