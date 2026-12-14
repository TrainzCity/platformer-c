#include <stdio.h>
#include "engine/engine.h"
#include "mont.h"

static void add_item_state(int id, const char *name)
{
    image_t *frame[1];
    char path[64];

    snprintf(path, sizeof(path), "images/items/%s_0.png", name);
    frame[0] = load_image(path);
    if (frame[0])
        register_state(id, create_animation(frame, 1, 1, 1), NULL, NULL);
}

/** 
 * Зарегистрировать все состояния предметов
 */
void init_items()
{
    add_item_state(ITEM_BLUE_KEY, "blue_key");
    add_item_state(ITEM_RED_KEY, "red_key");
    add_item_state(ITEM_CYAN_KEY, "cyan_key");
    add_item_state(ITEM_TORCH, "torch");
    add_item_state(ITEM_SWORD, "sword");
    add_item_state(ITEM_AMULET, "amulet");
}
