#ifndef ANIMATION_H
#define ANIMATION_H

enum {
    /// анимация кадров
    ANIM_IMAGE,
    /// анимация тайлов
    ANIM_TILE
};

/// структура анимации
typedef struct {
    int type;			/**< тип анимации */
    union {                     /**< кадры или тайлы */
	image_t **frames;	/**< массив изображений */
	int *tiles;		/**< массив тайлов */
    };
    int width;			/**< ширина для тайлов */
    int height;			/**< высота для тайлов */
    int frame_count;		/**< число кадров анимации */
    int speed;			/**< скорость анимации */
    int looping;		/**< зацикливание анимации */
    int current_frame;		/**< номер текущего кадра */
    int tick;			/**< номер видео кадра */
    int paused;			/**< если 1 - то анимация приостановлена */
} animation_t;

animation_t* create_animation(image_t **frames, int frame_count, int speed, int looping);
animation_t* create_tile_animation(int *tiles, int width, int height, int frame_count, int speed, int looping) ;
void update_animation(animation_t *anim);
void pause_animation(animation_t *anim);
void resume_animation(animation_t *anim);
void draw_animation(animation_t *anim, int x, int y);
void destroy_animation(animation_t *anim);

#endif
