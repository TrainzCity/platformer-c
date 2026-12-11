#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "animation.h"

typedef struct window_t window_t;

enum {
    /// Одиночное изображение
    SPRITE,
    /// Анимация
    ANIMATION
};

typedef struct sprite_t
{
    int type; // тип спрайта
    union {
	image_t *im; // указатель на изображение спрайта
	animation_t *anim; // указатель на анимацию
    };
    int x; // координата x спрайта
    int y; // координата y спрайта             
    int z; // координата z спрайта для определения порядка отрисовки
    window_t *window; // окно, которому принадлежит спрайт
    struct sprite_t *prev; // указатель на предыдущий спрайт в списке
    struct sprite_t *next; // указатель на следующий спрайт в списке
} sprite_t;

sprite_t *add_sprite(image_t *im, int x, int y, int z);
sprite_t *add_animation(animation_t *a, int x, int y, int z);
void set_tiles(int w, int h, char *file_name);
void get_tile_size(int *width, int *height);
void draw_tile(int tile, int x, int y);
void set_screen(int **screen, int cols, int rows);
void set_screen1(int **screen);
void set_screen2(int **screen);
void set_screen3(int **screen);
void set_scroll(int ofs_x, int ofs_y);
void draw_screen(void);
void move_sprite(sprite_t *s, int x, int y);
void remove_sprite(sprite_t *s);

#endif
