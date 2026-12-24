#ifndef PLAYER_H
#define PLAYER_H

typedef struct object_t object_t;

int player_register_states(void);
void player_start_jump(object_t *obj);
void player_jump(object_t *obj);

#endif
