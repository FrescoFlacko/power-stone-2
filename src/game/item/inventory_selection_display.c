/* @unit 0c1193c8-0c11978c */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ColorWords Color;
typedef struct {
    signed char visible;
    char pad1[5];
    short mask;
    char pad8[12];
    Color color;
    char pad36[72];
    Vec3 position;
    char pad120[12];
    Vec3 scale;
    Vec3 base;
} Part;
typedef struct {
    char pad0[8];
    short cursor;
    char pad10[2];
    short first;
    short count;
} Menu;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3[13];
    Obj *owner;
    signed char state;
    char pad21[19];
    Vec3 position;
    char pad52[116];
    signed char visible;
    unsigned char priority;
    char pad170[2];
    short mask;
    char pad174[22];
    Part *parts[5];
    char pad216[0x41c - 216];
    Menu menu;
};
extern int common_model_bank;
extern int item_list_ids[];
extern Vec3 inventory_selection_marker_path[2];
extern Vec3 inventory_scroll_marker_slide[2];
extern Color inventory_icon_normal_color;
extern Vec3 inventory_icon_slide_from;
extern Vec3 inventory_icon_slide_to;
extern Vec3 inventory_icon_scale;
extern ColorRgba menu_highlight_color;
#define menu_highlight_color (*(Color *)&menu_highlight_color) /* this unit's view */
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void ui_object_apply_perspective_scale(Obj *);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void ui_model_init_tile_uv_reset(Part *, int, int, int);
extern void object_destroy_and_unlink(Obj *);

void inventory_selection_marker_tick(Obj *o)
{
    Obj *parent = o->owner;
    Menu *menu = &parent->menu;
    Part *m;
    if (parent->state == 80)
        o->state = 99;
    switch (o->state) {
    case 0:
        o->state++;
        o->visible = 1;
        o->mask = 31;
        o->priority = 33;
        model_bank_bind_single_part(o->parts[0], 8, 13, common_model_bank);
        m = o->parts[0];
        m->base = m->position;
    case 1:
        o->position = o->owner->position;
        ui_object_apply_perspective_scale(o);
        m = o->parts[0];
        interp_vec3_linear(&m->position, &inventory_selection_marker_path[1],
                           &inventory_selection_marker_path[0], menu->cursor, menu->count, 0);
        if (o->owner->variant == 1 && menu->count == 0) {
            m = o->parts[0];
            interp_vec3_linear(&m->position, &inventory_selection_marker_path[1],
                               &inventory_selection_marker_path[0], 0, 2, 0);
        }
        vector3_add(&m->position, &m->position, &m->base);
        break;
    case 99:
        object_destroy_and_unlink(o);
        break;
    }
}

void inventory_scroll_marker_tick(Obj *o)
{
    Obj *parent = o->owner;
    Menu *menu = &parent->menu;
    Part *m;
    if (parent->state == 80)
        o->state = 99;
    if (menu->count == 0)
        o->visible = 0;
    else
        o->visible = 1;
    switch (o->state) {
    case 0:
        ++o->state;
        o->visible = 1;
        o->mask = 31;
        o->priority = 33;
        model_bank_bind_single_part(o->parts[0], 6, 13, common_model_bank);
        m = o->parts[0];
        m->base = m->position;
    case 1:
        o->position = o->owner->position;
        ui_object_apply_perspective_scale(o);
        m = o->parts[0];
        interp_vec3_linear(&m->position, &inventory_scroll_marker_slide[1],
                           &inventory_scroll_marker_slide[0], menu->first, 4, 0);
        vector3_add(&m->position, &m->position, &m->base);
        break;
    case 99:
        object_destroy_and_unlink(o);
        break;
    }
}

void inventory_visible_icons_tick(Obj *o)
{
    Obj *parent = o->owner;
    Menu *menu = &parent->menu;
    Part *m;
    int i, start;
    Vec3 *scale;
    Color *normal;
    Vec3 *from;
    Obj *self;
    Obj *del;
    Obj *own;
    if (parent->state == 80)
        o->state = 99;
    switch (o->state) {
    case 0:
        o->state++;
        o->visible = 1;
        o->mask = 31;
        o->priority = 33;
    case 1:
        own = o->owner;
        o->position = own->position;
        self = o;
        ui_object_apply_perspective_scale(self);
        i = 0;
        scale = &inventory_icon_scale;
        normal = &inventory_icon_normal_color;
        from = &inventory_icon_slide_from;
        do {
            m = o->parts[i];
            start = menu->cursor - menu->first;
            if (start < 0)
                start = 0;
            if (menu->cursor - menu->first + i < menu->count) {
                ui_model_init_tile_uv_reset(m, item_list_ids[i + start], 0, common_model_bank);
                m->mask = 543;
                m->scale = *scale;
                if (i == menu->first)
                    m->color = menu_highlight_color;
                else
                    m->color = *normal;
                m->base = m->position;
                interp_vec3_linear(&m->position, &inventory_icon_slide_to, from, i, 4, 0);
            } else
                m->visible = 0;
        } while (++i < 5);
        if (0U) {
            m->base = *from;
            m->color = *normal;
            m->scale = *scale;
            m->color = menu_highlight_color;
        }
        break;
    case 99:
        del = o;
        object_destroy_and_unlink(del);
        break;
    }
}
