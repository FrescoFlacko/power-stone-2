/* @unit 0c11978c-0c11990c @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    Rgba colour;
    char pad24[4];
    float transform[16];
    void *anchor;
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 origin;
} Model;
typedef struct {
    char pad0[8];
    short cursor;
    char pad0a[2];
    short row;
} Menu;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Rgba colour;
    int model_count;
    Model *models[16];
    char pad104[0x41c - 0x104];
    Menu menu;
};
#define item_ids (ids = item_list_ids)
extern int item_list_ids[];
#define item_flags (flags = item_status_flags)
extern int item_status_flags[];
extern int common_model_bank;
extern Vec3 item_list_marker_slide_from, item_list_marker_slide_to, item_list_marker_scale;
extern ColorRgba menu_highlight_color;
#define menu_highlight_color (*(Rgba *)&menu_highlight_color) /* this unit's view */
extern void ui_object_apply_perspective_scale(Obj *);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void object_destroy_and_unlink(Obj *);

/* Five list markers following the owner menu: visibility from the item flags at the scrolled position. */
void item_list_marker_update(Obj *e)
{
    Menu *menu = &e->owner->menu;
    int i, start, cursor;
    Vec3 *size, *from;
    Model *m;
    int *ids, *flags;
    if (e->owner->phase == 80) {
        e->phase = 99;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
    case 1:
        e->position = e->owner->position;
        ui_object_apply_perspective_scale(e);
        size = &item_list_marker_scale;
        i = 0;
        for (from = &item_list_marker_slide_from; i < 5; i++) {
            m = e->models[i];
            start = (cursor = menu->cursor) - menu->row;
            if (start < 0)
                start = 0;
            model_bank_bind_single_part(m, 12, 1, common_model_bank);
            start = (cursor = menu->cursor) - menu->row;
            if (start < 0) {
                start = 0;
            }
            if (item_flags[item_ids[start + i]] & 0x1000) {
                m->active = 1;
            } else {
                m->active = 0;
            }
            m->flags = 0x21f;
            m->scale = *size;
            m->colour = menu_highlight_color;
            m->origin = m->position;
            interp_vec3_linear(&m->position, &item_list_marker_slide_to, from, i, 4, 0);
        }
        if (0U) {
            e->index = 5;
            e->enabled = 1;
        }
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}
