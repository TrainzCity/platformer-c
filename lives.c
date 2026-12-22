/**
 * @file   lives.c
 * @brief  Полоска жизней в строке статуса.
 *
 * Спрайт одной жизни (шляпа) дублируется: первые 5 жизней рисуются
 * под предметами, следующие 5 - под очками. Положение взято из
 * оригинальной игры (images/map.png), масштаб 4x.
 */

#include <stdio.h>
#include "engine/engine.h"
#include "lives.h"

/// Число жизней в одной группе
#define GROUP_SIZE 5
/// Шаг между шляпами по x 
#define LIFE_STEP 64
/// Координата y шляп 
#define LIFE_Y 92
/// Координата x первой шляпы под предметами 
#define ITEMS_LIFE_X 40
/// Координата x первой шляпы под очками 
#define SCORES_LIFE_X 872
/// Глубина спрайтов строки статуса
#define LIFE_Z 5

/// Изображение одной жизни (общее для всех спрайтов)
image_t *life_image = NULL;
/// Спрайты жизней: life_sprites[0..lives-1] показаны, остальные NULL
sprite_t *life_sprites[MAX_SHOWN_LIVES];
/// Текущее число жизней (от 0 до MAX_SHOWN_LIVES)
int lives = 0;

/**
 * @brief Координата x шляпы с номером i.
 *
 * Шляпы 0..4 идут под предметами, 5..9 - под очками.
 * @param i номер шляпы (с нуля)
 * @return координата x в пикселях экрана
 */
int life_x(int i)
{
    int base = i < GROUP_SIZE ? ITEMS_LIFE_X : SCORES_LIFE_X;
    return base + (i % GROUP_SIZE) * LIFE_STEP;
}

/**
 * @brief Создает начальный интерфейс жизней.
 *
 * Изображение загружается один раз. Сначала удаляются спрайты,
 * оставшиеся от прошлого вызова, затем создается START_LIVES шляп.
 */
void init_lives()
{
    if (!life_image)
        life_image = load_image("images/life.png");
    while (lives > 0)
        remove_life();
    for (int i = 0; i < START_LIVES; i++)
        add_life();
}

/**
 * @brief Добавляет одну жизнь: создает один новый спрайт шляпы.
 *
 * Максимум MAX_SHOWN_LIVES (10) жизней: при полном запасе
 * жизнь не добавляется. Остальные спрайты не трогаются.
 */
void add_life()
{
    if (lives >= MAX_SHOWN_LIVES)
        return;
    life_sprites[lives] = add_sprite(life_image, life_x(lives), LIFE_Y, LIFE_Z);
    lives++;
}

/**
 * @brief Удаляет одну жизнь: удаляет спрайт последней шляпы.
 *
 * Число жизней не опускается ниже нуля. Остальные спрайты не трогаются.
 */
void remove_life()
{
    if (lives <= 0)
        return;
    lives--;
    remove_sprite(life_sprites[lives]);
    life_sprites[lives] = NULL;
}

/**
 * @brief Возвращает текущее число жизней.
 */
int lives_count()
{
    return lives;
}
