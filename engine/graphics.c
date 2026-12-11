/**
 * @file   graphics.c
 * @author alex <alex@alex-home>
 * @date   Fri Dec 11 10:35:00 2026
 * 
 * @brief  Графическая подсистема: тайловая сетка и скроллинг
 * 
 */

#include <stdio.h>
#include <stdlib.h>
#include "graphics.h"
#include "backend.h"
#include "windows.h"

static image_t *atlas = NULL;
static int tile_width = 0;
static int tile_height = 0;
static int tiles_in_row = 0;

/*
 * Экраны расположены сеткой 2x2: screens[0] - screen, screens[1] - screen1,
 * screens[2] - screen2, screens[3] - screen3. Размер у всех одинаковый.
 */
static int **screens[4] = {NULL, NULL, NULL, NULL};
static int screen_cols = 0;
static int screen_rows = 0;
static int scroll_x = 0;
static int scroll_y = 0;

static int is_power_of_two(int n)
{
    return (n > 0) && ((n & (n - 1)) == 0);
}

/**
 * @brief Устанавливает размеры тайлов и загружает атлас.
 * @param w Ширина тайла.
 * @param h Высота тайла.
 * @param file_name Путь к файлу атласа.
 */
void set_tiles(int w, int h, char *file_name)
{
    if (!is_power_of_two(w) || !is_power_of_two(h)) {
        printf("Ошибка: ширина и высота тайлов должны быть степенями двойки\n");
        return;
    }
    tile_width = w;
    tile_height = h;
    if (atlas)
	free_image(atlas);
    atlas = load_image(file_name);
    if (!atlas) {
        printf("Ошибка: не удалось загрузить атлас\n");
        return;
    }
    tiles_in_row = image_width(atlas) / tile_width;
}

/**
 * @brief Устанавливает первый (левый верхний) экран и размер всех экранов.
 * @param screen Двумерный массив тайлов экрана.
 * @param cols Количество столбцов в экране.
 * @param rows Количество строк в экране.
 */
void set_screen(int **screen, int cols, int rows)
{
    screens[0] = screen;
    screen_cols = cols;
    screen_rows = rows;
}

/**
 * @brief Устанавливает экран справа от первого. Размер берется из set_screen.
 */
void set_screen1(int **screen)
{
    screens[1] = screen;
}

/**
 * @brief Устанавливает экран под первым. Размер берется из set_screen.
 */
void set_screen2(int **screen)
{
    screens[2] = screen;
}

/**
 * @brief Устанавливает экран по диагонали от первого. Размер берется из set_screen.
 */
void set_screen3(int **screen)
{
    screens[3] = screen;
}

/**
 * @brief Задает смещение окна относительно левого верхнего угла первого экрана.
 * Смещение влияет только на сетку тайлов, спрайты не сдвигаются.
 * @param ofs_x Смещение по горизонтали в пикселях.
 * @param ofs_y Смещение по вертикали в пикселях.
 */
void set_scroll(int ofs_x, int ofs_y)
{
    scroll_x = ofs_x;
    scroll_y = ofs_y;
}

void get_tile_size(int *width, int *height)
{
    *width = tile_width;
    *height = tile_height;
}

/** Рисует тайл из атласа в экранных пиксельных координатах. */
void draw_tile(int tile, int x, int y)
{
    if (!atlas || tiles_in_row <= 0)
        return;
    int part_x = (tile % tiles_in_row) * tile_width;
    int part_y = (tile / tiles_in_row) * tile_height;
    draw_part_image(atlas, part_x, part_y, tile_width, tile_height, x, y);
}

/*
 * Рисует экран, левый верхний угол которого находится в окне в точке (x, y).
 * Из диапазона столбцов и строк экрана берутся только те, что пересекают окно:
 * первый видимый тайл - тот, в котором лежит левая (верхняя) граница окна,
 * последний - тот, в котором лежит правая (нижняя) граница.
 */
static void draw_map(int **map, int x, int y)
{
    int map_w = screen_cols * tile_width;
    int map_h = screen_rows * tile_height;
    if (!map || x >= window_width || y >= window_height || x + map_w <= 0 || y + map_h <= 0)
        return;
    int first_col = x < 0 ? -x / tile_width : 0;
    int first_row = y < 0 ? -y / tile_height : 0;
    int last_col = (window_width - x - 1) / tile_width;
    int last_row = (window_height - y - 1) / tile_height;
    if (last_col >= screen_cols)
        last_col = screen_cols - 1;
    if (last_row >= screen_rows)
        last_row = screen_rows - 1;
    for (int row = first_row; row <= last_row; row++)
        for (int col = first_col; col <= last_col; col++)
            draw_tile(map[row][col], x + col * tile_width, y + row * tile_height);
}

/**
 * @brief Отрисовывает заданные экраны со смещением scroll. Тайлы вне окна не рисуются.
 */
void draw_background()
{
    if (!atlas)
        return;
    int screen_w = screen_cols * tile_width;
    int screen_h = screen_rows * tile_height;
    for (int i = 0; i < 4; i++)
        draw_map(screens[i], (i % 2) * screen_w - scroll_x, (i / 2) * screen_h - scroll_y);
}

/**
 * @brief Создает и добавляет спрайт в текущее окно.
 * @param im Указатель на изображение спрайта.
 * @param x Координата x спрайта.
 * @param y Координата y спрайта.
 * @param z Координата z спрайта для определения порядка отрисовки.
 * @return Указатель на добавленный спрайт.
 */
sprite_t *add_sprite(image_t *im, int x, int y, int z)
{
    sprite_t *s = malloc(sizeof(sprite_t));
    if (!s)
        return NULL;
    s->type = SPRITE;
    s->im = im;
    s->x = x;
    s->y = y;
    s->z = z;
    add_sprite_to_window(s);
    return s;
}

/**
 * @brief Создает и добавляет анимированный спрайт в текущее окно.
 * @param a Указатель на анимацию.
 * @param x Координата x спрайта.
 * @param y Координата y спрайта.
 * @param z Координата z спрайта для определения порядка отрисовки.
 * @return Указатель на добавленный спрайт.
 */
sprite_t *add_animation(animation_t *a, int x, int y, int z)
{
    sprite_t *s = malloc(sizeof(sprite_t));
    if (!s)
        return NULL;
    s->type = ANIMATION;
    s->anim = a;
    s->x = x;
    s->y = y;
    s->z = z;
    add_sprite_to_window(s);
    return s;
}

/**
 * @brief Перемещает спрайт на новые координаты.
 * @param s Указатель на спрайт.
 * @param x Новая координата x спрайта.
 * @param y Новая координата y спрайта.
 */
void move_sprite(sprite_t *s, int x, int y)
{
    if (!s)
        return;
    s->x = x;
    s->y = y;
}

/**
 * @brief Отрисовывает кадр: сначала фон, затем окна со спрайтами.
 */
void draw_screen(void)
{
    clear_window();
    draw_background();
    draw_windows();
}
