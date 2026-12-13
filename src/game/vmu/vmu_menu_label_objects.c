/* @unit 0c0ffcf8-0c1000c4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_vmu.h"
typedef ColorRgba Color;
typedef struct {
    char pad0[6];
    short flags;
    char pad8[12];
    Color color;
} Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char step, wait;
    char pad22[6];
    short timer, value;
    char pad32[2];
    short frame;
    char pad36[4];
    Vec3 position;
    char pad52[0xa8 - 52];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[2];
    float alpha;
    Vec3 scale;
    int count;
    Part *parts[8];
};
typedef struct {
    int model;
    short fade;
    short pad6;
    int *bank;
} LabelEntry;
typedef struct {
    char pad0[4];
    int mode;
    char pad8[0x74 - 8];
    int setting;
    int label;
    int focus;
} MenuState;

extern LabelEntry vmu_menu_label_table[];
extern Color vmu_menu_cursor_colors[2];
extern float vmu_menu_cursor_y_positions[];
extern float vmu_menu_cursor_y_positions_alt[];
extern int vmu_menu_caption_models[];
extern VmuMenuState vmu_menu_state;
#define vmu_menu_state (*(MenuState *)&vmu_menu_state) /* this unit's view */
extern signed char game_settings;
extern int menu_model_bank;
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void interp_float4_linear(Color *, Color *, Color *, int, int, int);
extern float math_cos_angle16(int);
extern void object_destroy_and_unlink(Obj *);
extern void vmu_menu_overlay_panel_tick(Obj *);
void vmu_menu_cursor_pulse_tick(Obj *o);
void vmu_menu_caption_tick(Obj *o);

void vmu_menu_label_spawn(int idx)
{
    Obj *o;
    int i;
    int count;

    count =
        model_bank_get_part_count(vmu_menu_label_table[idx].model, *vmu_menu_label_table[idx].bank);
    if ((o = object_create_with_initializer(5, 0, count)) != 0) {
        model_bank_bind_object_parts(o, vmu_menu_label_table[idx].model,
                                     *vmu_menu_label_table[idx].bank);
        o->visible = 1;
        o->fade = vmu_menu_label_table[idx].fade | 15;
        o->s169 = 128;
        o->alpha = o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->id = -1;
        o->callback = vmu_menu_overlay_panel_tick;
        o->variant = idx;
        if (idx == 1) {
            for (i = 0; i < o->count; i++)
                o->parts[i]->flags |= 0x200;
        }
    }
}

void vmu_menu_cursor_pulse_tick(Obj *o)
{
    float scale;

    switch (o->step) {
    case 0:
        o->step++;
        o->wait = 0;
        o->parts[0]->flags = 0x21f;
        o->parts[0]->color = vmu_menu_cursor_colors[1];
        o->frame = 0;
    }
    if (game_settings == 0)
        o->position.y = vmu_menu_cursor_y_positions[vmu_menu_state.setting];
    else
        o->position.y = vmu_menu_cursor_y_positions_alt[vmu_menu_state.setting];
    if (vmu_menu_state.mode == 0)
        scale = 1.0f;
    else
        scale = 0.5f;
    o->scale.x = o->scale.y = o->scale.z = scale;
    if (o->frame < 35)
        interp_float4_linear(&o->parts[0]->color, &vmu_menu_cursor_colors[0],
                             &vmu_menu_cursor_colors[1], o->frame, 35, 0);
    else
        interp_float4_linear(&o->parts[0]->color, &vmu_menu_cursor_colors[1],
                             &vmu_menu_cursor_colors[0], o->frame, 50, 35);
    if (++o->frame > 50)
        o->frame = 0;
}

void vmu_menu_cursor_spawn(void)
{
    Obj *o;

    if ((o = object_create_with_initializer(5, 0,
                                            model_bank_get_part_count(25, menu_model_bank))) != 0) {
        model_bank_bind_object_parts(o, 25, menu_model_bank);
        o->visible = 1;
        o->fade = 0x20f;
        o->s169 = 128;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->id = -1;
        o->callback = vmu_menu_cursor_pulse_tick;
    }
}

void vmu_menu_caption_tick(Obj *o)
{
    switch (o->step) {
    case 0:
        o->step++;
        o->wait = 0;
        o->timer = 0;
        o->value = 0;
    }
    if (o->timer != vmu_menu_state.label) {
        o->timer = vmu_menu_state.label;
        if (o->timer >= 0) {
            model_bank_bind_object_parts(o, vmu_menu_caption_models[o->timer], menu_model_bank);
            o->visible = 1;
        } else {
            o->visible = 0;
        }
    }
    if (o->timer == 5) {
        o->fade |= 0x400;
        o->alpha = math_cos_angle16(o->value << 10) * 0.5f + 0.5f;
        o->value++;
    } else {
        o->fade &= 0xfbff;
        o->value = 0;
    }
}

void vmu_menu_caption_spawn(void)
{
    Obj *o;

    if ((o = object_create_with_initializer(5, 0,
                                            model_bank_get_part_count(26, menu_model_bank))) != 0) {
        model_bank_bind_object_parts(o, 26, menu_model_bank);
        o->visible = 1;
        o->fade = 0x20f;
        o->s169 = 128;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->id = -1;
        o->callback = vmu_menu_caption_tick;
    }
}

void menu_label_hold_while_focused(Obj *o)
{
    switch (o->step) {
    case 0:
        o->step++;
        o->wait = 0;
    }
    switch (o->wait) {
    case 0:
        if (vmu_menu_state.focus != o->timer || vmu_menu_state.mode != 2)
            o->wait++;
        break;
    default:
        object_destroy_and_unlink(o);
    }
}
