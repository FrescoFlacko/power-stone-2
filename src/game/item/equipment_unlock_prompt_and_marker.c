/* @unit 0c112d0c-0c11309e @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    char pad[108];
    Vec3 position;
    char pad120[24];
    Vec3 origin;
} Model;
typedef struct Effect Effect;
struct Effect {
    signed char active, id, variant, pad3;
    void (*callback)(Effect *);
    char pad8[12];
    signed char state;
    char pad21[147];
    signed char visible, kind;
    short pad170, flags;
    char pad174[22];
    Model *model;
};
extern Effect *object_create_with_initializer(int, int, int);
extern void equipment_popup_fade_tick(Effect *), ui_object_apply_perspective_scale(Effect *),
    model_bank_bind_single_part(Model *, int, int, int), object_destroy_and_unlink(Effect *),
    vector3_add(Vec3 *, Vec3 *, Vec3 *);
void equipment_offset_marker_tick(Effect *);
extern int common_model_bank;
extern Vec3 equipment_offset_marker_offset[];
Effect *equipment_popup_spawn_variant(int variant)
{
    Effect *e;
    if ((e = object_create_with_initializer(8, 1, 1)) != 0) {
        e->id = -1;
        e->callback = equipment_popup_fade_tick;
        e->variant = variant;
        return e;
    }
    return 0;
}
void equipment_offset_marker_tick(Effect *e)
{
    Model *m;
    Vec3 *offset;
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 26 words */
    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1;
        e->flags = 31;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->model, 7, 3, common_model_bank);
        m = e->model;
        m->origin = m->position;
    case 1:
        m = e->model;
        offset = equipment_offset_marker_offset;
        vector3_add(&m->position, &m->origin, e->variant == 1 ? offset + 1 : offset);
        break;
    case 80:
        object_destroy_and_unlink(e);
        break;
    case 99:
        e->state = 80;
        break;
    }
}
Effect *equipment_offset_marker_spawn(void)
{
    Effect *e;
    if ((e = object_create_with_initializer(8, 1, 1)) != 0) {
        e->id = -1;
        e->callback = equipment_offset_marker_tick;
        return e;
    }
    return 0;
}

/* The yes/no unlock prompt: +28 the cursor choice (0 yes), +30 its close timer, +196.. its part models. */
typedef struct Prompt Prompt;
struct Prompt {
    signed char active, id, variant, pad3;
    void (*callback)(Prompt *);
    char pad8[12];
    signed char state;
    char pad21[7];
    short choice, timer;
    char pad32[8];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[92];
    signed char visible, kind;
    short pad170, flags;
    char pad174[22];
    Model *part[7];
};

extern Effect *menu_widget_slots[]; /* [35]: the offset marker following the prompt cursor */
extern signed char game_settings;
extern int equipment_slot_items[4]; /* equipped item per slot, 0: empty */
extern int item_status_flags[]; /* per-item flag words */
extern int equipment_slot_options[4][8]; /* item number per slot kind and equipped index */
extern int menu_cursor_step_v_clamp_bank1(int, int), menu_input_confirm_pressed(void),
    menu_input_cancel_pressed(void);
void prompt_apply_perspective_scale(Prompt *p)
{
    float s;
    s = p->position.z + 10.0f;
    s = 640.0f / s;
    p->position.x = p->position.x / s;
    p->position.y = p->position.y / s;
    p->position.z = -p->position.z - 10.0f;
    p->scale.x = 1.0f / s;
    p->scale.y = 1.0f / s;
    p->scale.z = 1.0f / s;
}
void equipment_unlock_prompt_tick(Prompt *p)
{
    switch (p->state) {
    case 0:
        p->state++;
        p->visible = 1;
        p->flags = 31;
        p->kind = 33;
        prompt_apply_perspective_scale(p);
        model_bank_bind_single_part(p->part[0], 16, 4, common_model_bank);
        if (game_settings == 1)
            model_bank_bind_single_part(p->part[3], 10, 3, common_model_bank);
        else
            model_bank_bind_single_part(p->part[3], 9, 3, common_model_bank);
        model_bank_bind_single_part(p->part[5], 6, 3, common_model_bank);
        menu_widget_slots[35] = equipment_offset_marker_spawn();
        menu_widget_slots[35]->variant = p->choice;
    case 1:
        p->choice = menu_cursor_step_v_clamp_bank1(p->choice, 1);
        menu_widget_slots[35]->variant = p->choice;
        if (menu_input_confirm_pressed())
            goto spawn;
        if (!menu_input_cancel_pressed())
            return;
        p->choice = 1;
        menu_widget_slots[35]->variant = p->choice;
    spawn:
        equipment_popup_spawn_variant(p->choice);
        p->state++;
        p->timer = 0;
        break;
    case 2:
        if (++p->timer > 10) {
            menu_widget_slots[35]->state = 99;
            menu_widget_slots[35] = 0;
            if (p->choice == 0) {
                if (equipment_slot_items[0])
                    *(equipment_slot_options[0][equipment_slot_items[0] - 1] - 1 +
                      item_status_flags) |= 64;
                if (equipment_slot_items[1])
                    *(equipment_slot_options[2][equipment_slot_items[1] - 1] - 1 +
                      item_status_flags) |= 128;
                if (equipment_slot_items[2])
                    *(equipment_slot_options[1][equipment_slot_items[2] - 1] - 1 +
                      item_status_flags) |= 256;
                if (equipment_slot_items[3])
                    *(equipment_slot_options[3][equipment_slot_items[3] - 1] - 1 +
                      item_status_flags) |= 512;
            }
            p->state = 99;
        }
        break;
    case 10:
        object_destroy_and_unlink((Effect *)p);
        break;
    case 99:
        p->state = 10;
        break;
    }
}
