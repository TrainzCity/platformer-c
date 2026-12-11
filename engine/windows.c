/**
 * @file windows.c
 * @brief Управление окнами и отрисовка их спрайтов.
 */

#include <stdlib.h>
#include "windows.h"
#include "backend.h"

struct window_t {
    int x;
    int y;
    int width;
    int height;
    sprite_t *first_sprite;
    window_t *prev;
    window_t *next;
};

static window_t screen_window;
static window_t *top_window = &screen_window;
static window_t *current_window = &screen_window;

/**
 * @brief Создает окно поверх существующих окон и делает его текущим.
 * @param x Горизонтальная координата левого верхнего угла на экране в пикселях.
 * @param y Вертикальная координата левого верхнего угла на экране в пикселях.
 * @param width Ширина окна в пикселях.
 * @param height Высота окна в пикселях.
 * @return Указатель на новое окно или NULL при неверном размере или нехватке памяти.
 */
window_t *new_window(int x, int y, int width, int height)
{
    if (width <= 0 || height <= 0)
        return NULL;
    window_t *window = malloc(sizeof(*window));
    if (!window)
        return NULL;
    *window = (window_t){
        .x = x, .y = y, .width = width, .height = height,
        .prev = top_window
    };
    top_window->next = window;
    top_window = window;
    current_window = window;
    return window;
}

/**
 * @brief Удаляет окно и освобождает принадлежащие ему спрайты.
 *
 * При удалении текущего окна выбирает верхнее из оставшихся.
 * Указатели на окно и его спрайты становятся недействительными.
 * Изображения и анимации остаются у вызывающего кода.
 *
 * @param window Окно для удаления. NULL и полноэкранное окно игнорируются.
 */
void remove_window(window_t *window)
{
    if (!window || window == &screen_window)
        return;
    while (window->first_sprite)
        remove_sprite(window->first_sprite);

    window->prev->next = window->next;
    if (window->next)
        window->next->prev = window->prev;
    else
        top_window = window->prev;

    if (current_window == window)
        current_window = top_window;
    free(window);
}

/**
 * @brief Выбирает окно для добавления новых спрайтов.
 * @param window Существующее окно или NULL для выбора полноэкранного окна.
 */
void set_current_window(window_t *window)
{
    current_window = window ? window : &screen_window;
}

/**
 * @brief Возвращает окно, в которое добавляются новые спрайты.
 * @return Указатель на текущее окно.
 */
window_t *get_current_window(void)
{
    return current_window;
}

/**
 * @brief Добавляет спрайт в список текущего окна по возрастанию z.
 *
 * При одинаковом z сохраняет порядок добавления.
 *
 * @param sprite Указатель на новый спрайт, еще не добавленный в окно.
 */
void add_sprite_to_window(sprite_t *sprite)
{
    sprite_t *before = NULL;
    sprite_t *after = current_window->first_sprite;
    while (after && after->z <= sprite->z) {
        before = after;
        after = after->next;
    }
    sprite->window = current_window;
    sprite->prev = before;
    sprite->next = after;
    if (before)
        before->next = sprite;
    else
        current_window->first_sprite = sprite;
    if (after)
        after->prev = sprite;
}

/**
 * @brief Удаляет спрайт из его окна и освобождает память спрайта.
 *
 * Изображение или анимация остаются у вызывающего кода.
 *
 * @param sprite Указатель на спрайт, добавленный в окно, или NULL.
 */
void remove_sprite(sprite_t *sprite)
{
    if (!sprite)
        return;
    if (sprite->prev)
        sprite->prev->next = sprite->next;
    else
        sprite->window->first_sprite = sprite->next;
    if (sprite->next)
        sprite->next->prev = sprite->prev;
    free(sprite);
}

/**
 * @brief Рисует текущий кадр тайловой анимации в окне спрайта.
 * @param sprite Спрайт с тайловой анимацией и координатами в тайлах окна.
 */
static void draw_tile_animation(const sprite_t *sprite)
{
    const animation_t *anim = sprite->anim;
    int tile_width, tile_height;
    get_tile_size(&tile_width, &tile_height);
    int x = sprite->window->x + sprite->x * tile_width;
    int y = sprite->window->y + sprite->y * tile_height;
    const int *tiles = anim->tiles + anim->current_frame * anim->width * anim->height;

    for (int row = 0; row < anim->height; row++)
        for (int col = 0; col < anim->width; col++)
            draw_tile(*tiles++, x + col * tile_width, y + row * tile_height);
}

/**
 * @brief Рисует спрайт с учетом положения его окна и обновляет анимацию.
 * @param sprite Спрайт, принадлежащий отрисовываемому окну.
 */
static void draw_sprite(const sprite_t *sprite)
{
    int x = sprite->window->x + sprite->x;
    int y = sprite->window->y + sprite->y;
    if (sprite->type == SPRITE) {
        if (sprite->im)
            draw_image(sprite->im, x, y);
        return;
    }

    animation_t *anim = sprite->anim;
    if (!anim)
        return;
    if (anim->type == ANIM_IMAGE)
        draw_animation(anim, x, y);
    else if (anim->type == ANIM_TILE)
        draw_tile_animation(sprite);
    update_animation(anim);
}

/**
 * @brief Рисует спрайты во всех окнах от нижнего окна к верхнему.
 *
 * Ограничивает отрисовку спрайтов границами их окна и снимает отсечение
 * после отрисовки всех окон.
 */
void draw_windows(void)
{
    screen_window.width = window_width;
    screen_window.height = window_height;
    for (window_t *window = &screen_window; window; window = window->next) {
        if (!window->first_sprite)
            continue;
        set_clip_rect(window->x, window->y, window->width, window->height);
        for (sprite_t *sprite = window->first_sprite; sprite; sprite = sprite->next)
            draw_sprite(sprite);
    }
    reset_clip_rect();
}
