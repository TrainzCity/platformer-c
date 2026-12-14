/// Идентификаторы состояний всех объектов.
enum {
    /// Состояния игрока
    PLAYER_STAND_RIGHT,		/**< стоит вправо */
    PLAYER_STAND_LEFT,		/**< стоит влево */
    PLAYER_WALK_RIGHT,		/**< идет вправо */
    PLAYER_WALK_LEFT,		/**< идет влево */
    PLAYER_JUMP_RIGHT,		/**< прыжок вправо */
    PLAYER_JUMP_LEFT,		/**< прыжок влево */
    PLAYER_LADDER,		/**< лезет по лестнице */
    PLAYER_ROPE,		/**< лезет по веревке */
    PLAYER_FIRE,		/**< попадал в огонь */
    PLAYER_ENEMY,		/**< касается врага и лазерных ворот */
    PLAYER_SPLAT,		/**< упал с большой высоты */
    /// Череп
    SKULL_LEFT,			/**< катится влево */
    SKULL_RIGHT,		/**< катится вправо */
    SKULL_STAND,		/**< стоит вертикально */
    /// Паук
    SPIDER_HORIZ,		/**< Паук движется по горизонтали */
    SPIDER_VERT,		/**< Паук движется по вертикали */
    /// Змейка
    SNAKE_LEFT,        /**< Змейка смотрит налево */
    SNAKE_RIGHT,        /**< Змейка смотрит налево */
    /// Предметы
    ITEM_BLUE_KEY,		/**< Синий ключ */
    ITEM_RED_KEY,		/**< Красный ключ */
    ITEM_CYAN_KEY,		/**< Голубой ключ */
    ITEM_TORCH,			/**< Факел */
    ITEM_SWORD,			/**< Меч */
    ITEM_AMULET,		/**< Амулет */
};

#define SKULL_SPEED 2 // Скорость черепа в состояниях
