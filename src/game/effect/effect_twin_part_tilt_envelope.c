/* @unit 0c164a28-0c164d20 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ColorWords Color;
typedef struct {
    signed char flag;
    char pad1[5];
    short mask;
    char pad8[12];
    Color color;
    char pad36[76];
    float tilt;
    char pad116[16];
    Vec3 scale;
} Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3[17];
    signed char state;
    char pad21[7];
    short timer;
    char pad30[34];
    Vec3 scale;
    char pad76[0xa8 - 76];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[2];
    Color color;
    char pad192[4];
    Part *parts[8];
    char pad228[298 - 228];
    short h298;
};
extern signed char current_stage;
extern signed char stage_layout_switching;
extern int effect_model_bank;
extern Vec3 effect_tilt_unit_scale;
extern Vec3 effect_tilt_zero_vector;
extern Color effect_twin_tilt_color;
extern Color effect_twin_tilt_clear_color;
extern Vec3 effect_twin_tilt_scales[8];
extern int effect_twin_tilt_frames[13];
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void player_sfx_play(int, int);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void interp_float4_linear(Color *, Color *, Color *, int, int, int);
extern void object_destroy_and_unlink(Obj *);

void effect_twin_part_tilt_envelope_tick(Obj *o)
{
    if (!current_stage) {
        if (stage_layout_switching)
            o->state = 2;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->visible = 1;
        o->fade = 31;
        o->scale = effect_tilt_unit_scale;
        o->color = effect_twin_tilt_color;
        model_bank_bind_single_part(o->parts[0], 0, 51, effect_model_bank);
        model_bank_bind_single_part(o->parts[1], 1, 51, effect_model_bank);
        o->parts[0]->mask = 575;
        o->parts[1]->mask = 575;
        o->parts[0]->color = effect_twin_tilt_color;
        o->parts[1]->color = effect_twin_tilt_color;
        o->parts[0]->scale = effect_tilt_zero_vector;
        o->parts[1]->scale = effect_tilt_zero_vector;
        player_sfx_play(o->id, 95);
    case 1:
        if (o->timer == 3)
            o->h298 = 0;
        if (o->timer >= effect_twin_tilt_frames[1] && o->timer <= effect_twin_tilt_frames[2])
            interp_vec3_linear(&o->parts[0]->scale, &effect_twin_tilt_scales[1],
                               &effect_twin_tilt_scales[0], o->timer, effect_twin_tilt_frames[2],
                               effect_twin_tilt_frames[1]);
        if (o->timer >= effect_twin_tilt_frames[3] && o->timer <= effect_twin_tilt_frames[4]) {
            interp_vec3_linear(&o->parts[0]->scale, &effect_twin_tilt_scales[3],
                               &effect_twin_tilt_scales[2], o->timer, effect_twin_tilt_frames[4],
                               effect_twin_tilt_frames[3]);
            o->parts[0]->tilt = (0.7f - o->parts[0]->scale.y) * 550.0f;
        }
        if (o->timer >= effect_twin_tilt_frames[9] && o->timer <= effect_twin_tilt_frames[10])
            interp_float4_linear(&o->parts[0]->color, &effect_twin_tilt_clear_color,
                                 &effect_twin_tilt_color, o->timer, effect_twin_tilt_frames[10],
                                 effect_twin_tilt_frames[9]);
        if (o->timer >= effect_twin_tilt_frames[5] && o->timer <= effect_twin_tilt_frames[6])
            interp_vec3_linear(&o->parts[1]->scale, &effect_twin_tilt_scales[5],
                               &effect_twin_tilt_scales[4], o->timer, effect_twin_tilt_frames[6],
                               effect_twin_tilt_frames[5]);
        if (o->timer >= effect_twin_tilt_frames[7] && o->timer <= effect_twin_tilt_frames[8]) {
            interp_vec3_linear(&o->parts[1]->scale, &effect_twin_tilt_scales[7],
                               &effect_twin_tilt_scales[6], o->timer, effect_twin_tilt_frames[8],
                               effect_twin_tilt_frames[7]);
            o->parts[1]->tilt = (0.7f - o->parts[1]->scale.y) * 550.0f;
        }
        if (o->timer >= effect_twin_tilt_frames[11] && o->timer <= effect_twin_tilt_frames[12])
            interp_float4_linear(&o->parts[1]->color, &effect_twin_tilt_clear_color,
                                 &effect_twin_tilt_color, o->timer, effect_twin_tilt_frames[12],
                                 effect_twin_tilt_frames[11]);
        if (++o->timer > effect_twin_tilt_frames[0])
            o->state++;
        break;
    default:
        object_destroy_and_unlink(o);
    }
}
