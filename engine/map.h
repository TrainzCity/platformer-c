#ifndef MAP_H
#define MAP_H

/// Структура карты
typedef struct {
    /// ширина карты в тайлах
    int width;
    /// высота карты в тайлах
    int height;
    /// тайлы карты, одномерный массив по строкам
    int *tiles;
    /// локальные объекты карты
    object_list_t *objects;
} map_t;

// создать карту на основе матрицы тайлов
// матрица - одномерный массив, где все тайлы идут по строкам
map_t *create_map(int *tiles);

// удалить карту, все объекты удаляются
void map_free(map_t *map);

// добавить объект на карту
void map_add_object(map_t *map, object_t *obj);

// пометить объект карты на удаление
void map_remove_object(map_t *map, object_t *obj);

// обновить состояние объектов карты и удалить помеченные после обхода
void map_update(map_t *map);

// изменить тайл на карте
void set_map_tile(map_t *map, int row, int col, int tile);

// получить тайл карты по локальным координатам (в пикселях)
int get_map_tile(map_t *map, int lx, int ly);

// получить тайл карты по вектору от точки (x, y) в локальных координатах
int get_map_vector_tile(map_t *map, int x, int y, int vx, int vy);

#endif // !MAP_H
