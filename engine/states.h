#ifndef STATES_H
#define STATES_H

/// Максимальное количество состояний, которое может хранить реестр
#define MAX_STATES 64

/// Тип указателя на функцию действия, выполняемого над игровым объектом.
typedef void (*action_f)(object_t *);

/// Структура информации состояния игрового объекта 
typedef struct {
    animation_t *animation;	/**< Указатель на анимацию состояния */
    action_f first;		/**< Функция, выполняемая при первом переходе в состояние */
    action_f update;		/**< Функция обновления состояния на каждом кадре */
} state_t;

void register_state(int id, animation_t *a, action_f f, action_f u);

state_t *get_state(int id);

#endif
