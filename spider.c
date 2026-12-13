#include <stdio.h>
#include "engine/engine.h"
#include "spider.h"
#include "mont.h"

/** 
 * Создать анимацию паука
 *
 * @return анимация
 */
animation_t *spider_animation()
{
    image_t *frames[8];
    char path[64];

    for (int i = 0; i < 8; i++) {
        snprintf(path, sizeof(path), "images/spider/spider_%d.png", i);
        frames[i] = load_image(path);
        if (!frames[i])
            return NULL;
    }
    return create_animation(frames, 8, 6, 1);
}

/** 
 * Инициализация состояний паука
 */
void init_spider()
{
    animation_t *a = spider_animation();
    register_state(SPIDER_HORIZ, a, NULL, NULL);
    register_state(SPIDER_VERT, a, NULL, NULL);
}
