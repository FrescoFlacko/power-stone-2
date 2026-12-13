/* @unit 0c103fdc-0c1041f0 @fill 00 */
#include "ps2_math.h"
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char phase, subphase;
    char pad22[18];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[0xa8 - 76];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    unsigned short flags;
    char pad174[2];
    float alpha;
};
typedef struct {
    char pad0[3];
    signed char busy, menu;
} MenuState;
extern int common_model_bank;
extern const int menu_selection_panel_models[];
#define PANEL_RES menu_selection_panel_models
extern const int menu_selection_cursor_models[];
#define CURSOR_RES menu_selection_cursor_models
extern MenuState scene_state_mode4;
extern int menu_selection_choice;
#define MENU_STATE scene_state_mode4
#define MENU_CHOICE menu_selection_choice
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void menu_selection_cursor_tick(Obj *);
void menu_spawn_selection_cursor(int k);

void menu_spawn_selection_panel(int k)
{
    Obj *o;
    int count = model_bank_get_part_count(PANEL_RES[k], common_model_bank);
    if ((o = object_create_with_initializer(5, 0, count)) != 0) {
        model_bank_bind_object_parts(o, PANEL_RES[k], common_model_bank);
        o->visible = 1;
        o->flags = 31;
        o->s169 = 128;
        o->id = k;
        o->callback = menu_selection_cursor_tick;
        o->position.z = 10.0f;
        o->scale.z = 1.0f;
    }
}

void menu_tick_selection_cursor(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
    }
    switch (e->subphase) {
    case 0:
        e->visible = 1;
        e->flags |= 0x400;
        e->alpha = 0.0f;
        e->subphase++;
    case 1:
        e->alpha += 0.1f;
        if (e->alpha > 1.0f) {
            e->flags &= 0xfbff;
            e->subphase++;
        }
        break;
    case 2:
        if (MENU_STATE.busy == 0 && MENU_STATE.menu == 0) {
            e->flags |= 0x400;
            e->alpha = 1.0f;
            e->subphase++;
        } else {
            if (e->variant == MENU_CHOICE)
                break;
            e->flags |= 0x400;
            e->alpha = 1.0f;
            menu_spawn_selection_cursor(MENU_CHOICE);
            e->subphase++;
        }
        break;
    default:
        e->alpha -= 0.1f;
        if (e->alpha < 0.0f)
            object_destroy_and_unlink(e);
        break;
    }
}

void menu_spawn_selection_cursor(int k)
{
    Obj *o;
    int count = model_bank_get_part_count(CURSOR_RES[k], common_model_bank);
    if ((o = object_create_with_initializer(5, 0, count)) != 0) {
        model_bank_bind_object_parts(o, CURSOR_RES[k], common_model_bank);
        o->visible = 1;
        o->flags = 15;
        o->s169 = 128;
        o->callback = menu_tick_selection_cursor;
        o->id = -1;
        o->variant = k;
        o->position.x = 136.0f;
        o->position.y = 50.0f;
        o->position.z = -5.0f;
    }
}
