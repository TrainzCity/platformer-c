/**
 * @file   animation.c
 * @author alex <alex@alex-home>
 * @date   Fri Dec 11 10:35:55 2026
 * 
 * @brief  Подсистема анимации
 * 
 */

#include <stdlib.h>
#include <string.h>
#include "image.h"
#include "animation.h"
#include "backend.h"

/** 
 * Выделить память под анимацию
 *
 * @param frame_count Количество кадров в анимации
 * @param speed Скорость анимации
 * @param looping Флаг зацикливания анимации (1 - зациклена, 0 - нет).
 *
 * @return Указатель на созданную анимацию или NULL в случае ошибки.
 */
animation_t* alloc_animation(int frame_count, int speed, int looping)
{
    animation_t *anim = malloc(sizeof(animation_t));
    if (!anim)
        return NULL;
    anim->frame_count = frame_count;
    anim->speed = speed < 1 ? 1 : speed;
    anim->looping = looping ? 1 : 0;
    anim->current_frame = 0;
    anim->tick = 0;
    anim->paused = 0;
    return anim;
}

/**
 * @brief Создает тайловую анимацию из массива тайлов.
 * @param frame массив изображений
 * @param width Ширина одного кадра в тайлах
 * @param height Высота одного кадра в тайлах
 * @param frame_count Количество кадров в анимации
 * @param speed Скорость анимации
 * @param looping Флаг зацикливания анимации (1 - зациклена, 0 - нет).
 * @return Указатель на созданную анимацию или NULL в случае ошибки.
 */
animation_t* create_animation(image_t **frames, int frame_count, int speed, int looping)
{
    if (!frames || frame_count <= 0)
        return NULL;
    animation_t *anim = alloc_animation(frame_count, speed, looping);
    if (!anim)
	return NULL;
    anim->type = ANIM_IMAGE;
    anim->frames = malloc(sizeof(image_t*) * frame_count);
    if (!anim->frames) {
        free(anim);
        return NULL;
    }
    memcpy(anim->frames, frames, sizeof(image_t*) * frame_count);
    return anim;
}

/**
 * @brief Создает тайловую анимацию из массива тайлов.
 * @param tiles массив тайлов
 * @param width Ширина одного кадра в тайлах
 * @param height Высота одного кадра в тайлах
 * @param frame_count Количество кадров в анимации
 * @param speed Скорость анимации
 * @param looping Флаг зацикливания анимации (1 - зациклена, 0 - нет).
 * @return Указатель на созданную анимацию или NULL в случае ошибки.
 */
animation_t* create_tile_animation(int *tiles, int width, int height, int frame_count, int speed, int looping) 
{
    if (!tiles || width <= 0 || height <= 0 || frame_count <= 0)
        return NULL;
    animation_t *anim = alloc_animation(frame_count, speed, looping);
    if (!anim)
        return NULL;
    int total = width * height * frame_count;
    anim->type = ANIM_TILE;
    anim->tiles = malloc(sizeof(int) * total);
    if (!anim->tiles) {
        free(anim);
        return NULL;
    }
    memcpy(anim->tiles, tiles, sizeof(int) * total);
    anim->width = width;
    anim->height = height;
    return anim;
}

/** 
 * Обновить анимацию (вызывается каждый видео кадр)
 *
 * @param anim анимация
 */
void update_animation(animation_t *anim)
{
    if (!anim || anim->paused)
        return;
    anim->tick++;
    if (anim->tick < anim->speed)
        return;
    anim->tick = 0;
    if (anim->current_frame + 1 < anim->frame_count)
        anim->current_frame++;
    else if (anim->looping)
        anim->current_frame = 0;
}

/** 
 * Приостановить анимацию
 *
 * @param anim анимация
 */
void pause_animation(animation_t *anim)
{
    if (!anim)
        return;
    anim->paused = 1;
}

/** 
 * Возобновить анимация
 *
 * @param anim анимация
 */
void resume_animation(animation_t *anim)
{
    if (!anim)
        return;
    anim->paused = 0;
}

/** 
 * Нарисовать анимацию. 
 * Для обычных анимаций координаты задаются в пикселях
 * Для тайловых анимаций координаты задаются в тайлвх
 *
 * @param anim анимация
 * @param x координата x
 * @param y координата y
 */
void draw_animation(animation_t *anim, int x, int y)
{
    if (!anim)
        return;
    if (!anim->frames[anim->current_frame])
      return;
    draw_image(anim->frames[anim->current_frame], x, y);
}

/** 
 * Освободить память анимации
 *
 * @param anim анимация
 */
void destroy_animation(animation_t *anim)
{
    if (!anim)
	return;
    if (anim->type == ANIM_IMAGE)
	free(anim->frames);
    else if (anim->type == ANIM_TILE)
	free(anim->tiles);
    free(anim);
}
