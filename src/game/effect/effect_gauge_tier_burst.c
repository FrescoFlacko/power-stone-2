/* @unit 0c16079c-0c1609f8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef ColorWords Color;
typedef struct {
    signed char flag;
    char pad1[5];
    short mask;
    char pad8[12];
    Color color;
    char pad36[72];
    Vec3 dir;
    char pad120[8];
    int angle;
    Vec3 scale;
} Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3[13];
    Obj *owner;
    signed char state;
    char pad21[7];
    short timer;
    char pad30[2];
    short link;
    short h34;
    short h36;
    char pad38[2];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[0xa8 - 76];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[0xc4 - 174];
    Part *parts[8];
};
extern GamePlayer player_table[];
extern int effect_model_bank;
extern Vec3 effect_gauge_tier_burst_scales[4];
extern Color effect_gauge_tier_burst_clear_color;
extern Color effect_gauge_tier_burst_white_color;
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void interp_float4_linear(Color *, Color *, Color *, int, int, int);
extern int math_atan2_angle16(float, float);
extern void object_destroy_and_unlink(Obj *);

void effect_gauge_tier_burst_tick(Obj *o)
{
    Vec3 dir;
    int g;
    o->position = o->owner->position;
    if (o->owner->h36 != o->link)
        o->state = 3;
    switch (o->state) {
    case 0:
        o->state++;
        dir = o->parts[0]->dir;
        if (player_table[o->id].gauge_a > player_table[o->id].gauge_b)
            g = player_table[o->id].gauge_a;
        else
            g = player_table[o->id].gauge_b;
        if (g > 600) {
            o->variant = 4;
            model_bank_bind_single_part(o->parts[0], 11, 52, effect_model_bank);
        } else if (g > 360) {
            o->variant = 3;
            model_bank_bind_single_part(o->parts[0], 10, 52, effect_model_bank);
        } else if (g > 120) {
            o->variant = 2;
            model_bank_bind_single_part(o->parts[0], 10, 52, effect_model_bank);
        } else if (g > 60) {
            o->variant = 1;
            model_bank_bind_single_part(o->parts[0], 9, 52, effect_model_bank);
        } else {
            o->variant = 0;
            model_bank_bind_single_part(o->parts[0], 9, 52, effect_model_bank);
        }
        o->parts[0]->dir = dir;
        o->visible = 1;
        o->fade = 63;
        o->s169 = 33;
        o->scale = effect_gauge_tier_burst_scales[0];
        o->parts[0]->flag = 1;
        o->parts[0]->mask = 543;
        o->parts[0]->scale = effect_gauge_tier_burst_scales[2];
        o->parts[0]->color = effect_gauge_tier_burst_clear_color;
        o->parts[0]->angle =
            (math_atan2_angle16(o->parts[0]->dir.y, o->parts[0]->dir.x) - 0x4000) & 0xffff;
        break;
    case 1:
        if (o->timer <= 20)
            interp_vec3_linear(&o->scale, &effect_gauge_tier_burst_scales[1],
                               &effect_gauge_tier_burst_scales[0], o->timer, 20, 0);
        if (o->timer <= 20)
            interp_vec3_linear(&o->parts[0]->scale, &effect_gauge_tier_burst_scales[3],
                               &effect_gauge_tier_burst_scales[2], o->timer, 20, 0);
        if (o->timer <= 4)
            interp_float4_linear(&o->parts[0]->color, &effect_gauge_tier_burst_white_color,
                                 &effect_gauge_tier_burst_clear_color, o->timer, 4, 0);
        if (++o->timer > 20)
            o->state++;
        break;
    default:
        object_destroy_and_unlink(o);
    }
}
