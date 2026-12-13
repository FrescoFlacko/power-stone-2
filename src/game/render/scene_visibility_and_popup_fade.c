/* @unit 0c11296c-0c112d0c @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Part;
typedef ModelPart Element;
typedef struct {
    int reserved;
    int panel_count[2];
    int badge_count[2];
    int mark_count[2];
    int icon_count[2];
    Element panels[2][30];
    Element badges[2][5];
    Element marks[2][5];
    Element icons[2][5];
} Scene;
typedef struct {
    char pad0[172];
    short flags;
    char pad174[2];
    float alpha;
    char pad180[12];
    int part_count;
    Part *parts[16];
    char pad260[832];
    Scene scene;
} SceneObject;
void scene_object_set_visible(SceneObject *p, int on);

void scene_object_set_visible(SceneObject *p, int on)
{
    Scene *s = &p->scene;
    int i, j;
    if (on)
        p->alpha = 1.0f;
    else
        p->alpha = 0.0f;
    p->flags |= 0x400;
    for (i = 0; i < p->part_count; i++) {
        p->parts[i]->active = on;
        p->parts[i]->flags |= 0x400;
        if (on)
            p->parts[i]->alpha = 1.0f;
        else
            p->parts[i]->alpha = 0.0f;
    }
    for (j = 0; j < 2; j++) {
        for (i = 0; i < s->panel_count[j]; i++) {
            s->panels[j][i].active = on;
            s->panels[j][i].flags |= 0x400;
            if (on)
                s->panels[j][i].alpha = 1.0f;
            else
                s->panels[j][i].alpha = 0.0f;
        }
        for (i = 0; i < s->badge_count[j]; i++) {
            s->badges[j][i].active = on;
            s->badges[j][i].flags |= 0x400;
            if (on)
                s->badges[j][i].alpha = 1.0f;
            else
                s->badges[j][i].alpha = 0.0f;
        }
        for (i = 0; i < s->mark_count[j]; i++) {
            s->marks[j][i].active = on;
            s->marks[j][i].flags |= 0x400;
            if (on)
                s->marks[j][i].alpha = 1.0f;
            else
                s->marks[j][i].alpha = 0.0f;
        }
        for (i = 0; i < s->icon_count[j]; i++) {
            s->icons[j][i].active = on;
            s->icons[j][i].flags |= 0x400;
            if (on)
                s->icons[j][i].alpha = 1.0f;
            else
                s->icons[j][i].alpha = 0.0f;
        }
    }
}
typedef ModelPart Model;
typedef struct Effect Effect;
struct Effect {
    signed char active, id, variant, pad3;
    void (*callback)(Effect *);
    char pad8[12];
    signed char state;
    char pad21[7];
    short timer;
    char pad30[138];
    signed char visible, kind;
    short pad170, flags;
    char pad174[2];
    ColorArgb colour;
    char pad192[4];
    Model *model;
};
extern void ui_object_apply_perspective_scale(Effect *),
    model_bank_bind_single_part(Model *, int, int, int), object_destroy_and_unlink(Effect *),
    vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void interp_float4_linear(ColorArgb *, ColorArgb *, ColorArgb *, int, int, int);
extern int common_model_bank;
extern ColorArgb equipment_popup_flash_colors[];
extern Vec3 equipment_popup_fade_offsets[];
extern Vec3 zero_vector;
void equipment_popup_fade_tick(Effect *e)
{
    Vec3 *offset;
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 20 words */
    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1;
        e->flags = 0x61f;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->model, 5, 3, common_model_bank);
        offset = equipment_popup_fade_offsets;
        vector3_add(&e->model->position, &zero_vector, e->variant == 1 ? offset + 1 : offset);
    case 1:
        if (e->timer <= 2) {
            interp_float4_linear(&e->colour, &equipment_popup_flash_colors[1],
                                 &equipment_popup_flash_colors[0], e->timer, 2, 0);
            e->timer++;
        } else {
            e->state++;
            e->timer = 0;
            break;
        }
        break;
    case 2:
        if (e->timer <= 8) {
            interp_float4_linear(&e->colour, &equipment_popup_flash_colors[0],
                                 &equipment_popup_flash_colors[1], e->timer, 8, 0);
            e->timer++;
        } else
            e->state = 99;
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}
