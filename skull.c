#include <stdio.h>
#include "engine/engine.h"
#include "skull.h"

/**
 * @brief Внутренняя функция создания анимации черепа с выбором направления.
 * @param reverse 0 - по часовой (вправо), 1 - против часовой (влево).
 * @return Указатель на созданную анимацию или NULL при ошибке загрузки кадров.
 */
static animation_t *load_skull_animation(int reverse)
{
    image_t *frames[8];
    char path[64];

    for (int i = 0; i < 8; i++) {
        int idx = reverse ? (8 - i) % 8 : i;
        snprintf(path, sizeof(path), "images/skull/skull_%d.png", idx);
        frames[i] = load_image(path);
        if (!frames[i])
            return NULL;
    }

    return create_animation(frames, 8, 6, 1);
}

/**
 * @brief Создает анимацию черепа, вращающегося против часовой стрелки (влево).
 * @return Указатель на созданную анимацию или NULL при ошибке загрузки кадров.
 */
animation_t *skull_left(void)
{
    return load_skull_animation(1);
}

/**
 * @brief Создает анимацию черепа, вращающегося по часовой стрелке (вправо).
 * @return Указатель на созданную анимацию или NULL при ошибке загрузки кадров.
 */
animation_t *skull_right(void)
{
    return load_skull_animation(0);
}
