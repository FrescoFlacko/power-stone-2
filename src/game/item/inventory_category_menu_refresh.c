/* @unit 0c11990c-0c119ba4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[792];
    struct Menu {
        int mask;
        signed char mode;
        char pad5[3];
        short selected, previous, cursor, count;
    } menu;
};


extern int inventory_category_mask, item_list_count, item_list_cursor, item_list_prev_cursor,
    item_list_view_row;
extern int item_catalog_count_by_category(int);
extern void item_catalog_build_list_category(int), object_destroy_and_unlink(Obj *);
extern Obj *object_create_with_initializer(int, int, int);
extern void inventory_menu_row_children(Obj *), inventory_selection_marker_tick(Obj *),
    inventory_scroll_marker_tick(Obj *), inventory_visible_icons_tick(Obj *),
    item_list_marker_update(Obj *);
void inventory_menu_refresh_selection(Obj *e)
{
    struct Menu *menu;
    Obj *child;
    int *selected, *previous, *cursor, *count;
    int n, rows;
    menu = &e->menu;
    menu->mask = inventory_category_mask;
    n = item_catalog_count_by_category(menu->mask);
    count = &item_list_count;
    *count = n;
    if (!(menu->mask & 256) || n != 0)
        item_catalog_build_list_category(menu->mask);
    selected = &item_list_cursor;
    cursor = &item_list_view_row;
    if (*selected < 0) {
        *selected = 0;
        *cursor = 0;
    }
    previous = &item_list_prev_cursor;
    rows = *count;
    if (*selected >= rows) {
        int last;
        last = --rows;
        *selected = rows;
        if ((*cursor = last, *cursor) >= 5)
            *cursor = 4;
        *previous = *selected;
    }
    {
        int now;
        int old;
        do {
            now = *selected;
            if (now >= (old = *previous))
                break;
            if (now > old - 5)
                goto decrement_cursor;
            *cursor = 0;
            break;
        decrement_cursor:
            --*cursor;
        } while (0);
        now = *selected;
        old = *previous;
        if (now > old) {
            if (now >= old + 5)
                *cursor = 4;
            else
                ++*cursor;
        }
    }
    if (*selected == 0)
        *cursor = 0;
    if (*cursor < 0)
        *cursor = 0;
    if (*cursor > 4)
        *cursor = 4;
    *previous = *selected;
    if (*count) {
        menu->selected = *selected;
        menu->previous = *previous;
        menu->cursor = *cursor;
        menu->count = *count;
    } else {
        *selected = 0;
        *previous = 0;
        *cursor = 0;
        menu->selected = 0;
        menu->previous = *previous;
        menu->cursor = *cursor;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        if ((child = object_create_with_initializer(8, 0, 1)) != 0) {
            child->id = -1;
            child->head.callback = inventory_menu_row_children;
            child->owner = e;
        }
        if ((child = object_create_with_initializer(8, 1, 1)) != 0) {
            child->id = -1;
            child->head.callback = inventory_selection_marker_tick;
            child->owner = e;
        }
        if ((child = object_create_with_initializer(8, 1, 1)) != 0) {
            child->id = -1;
            child->head.callback = inventory_scroll_marker_tick;
            child->owner = e;
        }
        if ((child = object_create_with_initializer(8, 2, 10)) != 0) {
            child->id = -1;
            child->head.callback = inventory_visible_icons_tick;
            child->owner = e;
        }
        if (menu->mode == 3) {
            if ((child = object_create_with_initializer(8, 1, 10)) != 0) {
                child->id = -1;
                child->head.callback = item_list_marker_update;
                child->owner = e;
            }
        }
        e->position.x -= 400.0f;
        e->velocity.x = 25.0f;
    case 1:
        e->position.x += e->velocity.x;
        if (++e->timer >= 16) {
            e->phase++;
            e->timer = 0;
        }
        break;
    case 2:
        break;
    case 10:
        e->phase++;
        e->velocity.x = -25.0f;
    case 11:
        e->position.x += e->velocity.x;
        if (++e->timer >= 16)
            e->phase = 80;
        break;
    case 80:
        object_destroy_and_unlink(e);
        break;
    case 99:
        e->phase = 10;
        break;
    }
}
