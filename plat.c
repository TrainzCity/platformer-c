/**
 * @file   plat.c
 * @author alex <alex@alex-home>
 * @date   Fri Dec 11 08:26:39 2026
 * 
 * @brief  Модуль создания движущейся дорожки и исчезающей платформы
 * 
 */
#include <stdlib.h>
#include "engine/engine.h"
#include "generator.h"

/** 
 * Создать движущуюся дорожку
 *
 * @param length длина дорожки
 * @param x координата x в тайлах
 * @param y координата y в тайлах
 */
void create_track_anim(int length, int tx, int ty)
{
    int *track_tiles = malloc(4 * length * sizeof(int));
    for (int i = 0; i < length; i++)
        if (i == 0) {
            track_tiles[0 * length + i] = TILE_TRACK_START;
            track_tiles[1 * length + i] = TILE_TRACK_START_2;
            track_tiles[2 * length + i] = TILE_TRACK_START_3;
            track_tiles[3 * length + i] = TILE_TRACK_START_4;
        } else if (i == length - 1) {
            track_tiles[0 * length + i] = TILE_TRACK_END;
            track_tiles[1 * length + i] = TILE_TRACK_END_2;
            track_tiles[2 * length + i] = TILE_TRACK_END_3;
            track_tiles[3 * length + i] = TILE_TRACK_END_4;
        } else {
            track_tiles[0 * length + i] = TILE_TRACK;
            track_tiles[1 * length + i] = TILE_TRACK_2;
            track_tiles[2 * length + i] = TILE_TRACK_3;
            track_tiles[3 * length + i] = TILE_TRACK_4;
        }
    add_animation(create_tile_animation(track_tiles, length, 1, 4, 10, 1), tx, ty, 0);
}

/** 
 * Создать исчезающую платформу
 *
 * @param length длина платформы
 * @param x координата x в тайлах
 * @param y координата y в тайлах
 */
void create_platform_anim(int length, int tx, int ty)
{
    int *plat_tiles = malloc(7 * length * sizeof(int));
    for (int i = 0; i < length; i++) {
        plat_tiles[0 * length + i] = TILE_PLATFORM;
        plat_tiles[1 * length + i] = TILE_PLATFORM_2;
        plat_tiles[2 * length + i] = TILE_PLATFORM_3;
        plat_tiles[3 * length + i] = TILE_PLATFORM_2;
        plat_tiles[4 * length + i] = TILE_PLATFORM_3;
        plat_tiles[5 * length + i] = TILE_EMPTY;
        plat_tiles[6 * length + i] = TILE_EMPTY;
    }
    add_animation(create_tile_animation(plat_tiles, length, 1, 7, 10, 1), tx, ty, 0);
}

// создать конвейер на карте tx, ty - координаты в тайлах левого тайла
void create_track(map_t *m, int tx, int ty, int length)
{
}

// создать исчезающую платформу tx, ty - координаты в тайлах левого тайла
void create_platform(map_t *m, int tx, int ty, int length)
{
}

// создать лазерные ворота, tx, ty - координаты в тайлах верхнего тайла
void create_laser_gate(map_t *m, int tx, int ty)
{
}

// создать двери, tx, ty - координаты в тайлах верхнего тайла (сделать общий макрос)
void create_blue_door(map_t *m, int tx, int ty)
{
}

void create_red_door(map_t *m, int tx, int ty)
{
}

void create_cyan_door(map_t *m, int tx, int ty)
{
}
