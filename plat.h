// инициализация состояний: конвейера, исчезающей платформы, лазерных ворот, дверей
void init_plats();

// создать конвейер на карте tx, ty - координаты в тайлах левого тайла
void create_track(map_t *m, int tx, int ty, int length);

// создать исчезающую платформу tx, ty - координаты в тайлах левого тайла
void create_platform(map_t *m, int tx, int ty, int length);

// создать лазерные ворота, tx, ty - координаты в тайлах верхнего тайла
void create_laser_gate(map_t *m, int tx, int ty);

// создать двери, tx, ty - координаты в тайлах верхнего тайла (сделать общий макрос)
void create_blue_door(map_t *m, int tx, int ty);
void create_red_door(map_t *m, int tx, int ty);
void create_cyan_door(map_t *m, int tx, int ty);
