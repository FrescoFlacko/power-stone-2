/* @unit 0c15f6ec-0c15fa88 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ColorWords Color;
typedef struct {
    signed char flag;
    char pad1[5];
    short mask;
    char pad8[12];
    Color color;
    char pad36[84];
    int rx, ry, rz;
    Vec3 scale;
} Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char state;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    Vec3 rotation;
    Vec3 scale;
    char pad76[92];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[22];
    Part *parts[8];
};
extern int effect_model_bank;
extern int effect_tilted_burst_timings[2];
extern Color effect_tilted_burst_colors[2];
extern Vec3 effect_tilted_burst_scales[4];
extern Obj *object_create_with_initializer(int, int, int);
extern int rand(void);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void interp_float4_linear(Color *, Color *, Color *, int, int, int);
extern void object_destroy_and_unlink(Obj *);

void effect_tilted_burst_tick(Obj *o)
{
    switch (o->state) {
    case 0:
        ++o->state;
        switch (o->variant) {
        case 0:
            model_bank_bind_single_part(o->parts[0], 0, 80, effect_model_bank);
            break;
        case 1:
            model_bank_bind_single_part(o->parts[0], 1, 80, effect_model_bank);
            break;
        case 2:
            model_bank_bind_single_part(o->parts[0], 2, 80, effect_model_bank);
            break;
        case 3:
            model_bank_bind_single_part(o->parts[0], 3, 80, effect_model_bank);
            break;
        }
        o->visible = 1;
        o->parts[0]->flag = 1;
        o->parts[0]->mask = 543;
        o->parts[0]->rx =
            (int)(((float)(rand() % 8) * 10.0f / 8.0f + -5.0f) * 65536.0f / 360.0f + 0.5f) & 0xffff;
        o->parts[0]->ry =
            ((int)(((float)(rand() % 8) * 10.0f / 8.0f + -5.0f) * 65536.0f / 360.0f + 0.5f) &
             0xffff) +
            0x8000;
        o->parts[0]->rz =
            (int)(((float)(rand() % 8) * 180.0f / 8.0f + -90.0f) * 65536.0f / 360.0f + 0.5f) &
            0xffff;
        o->parts[0]->color = effect_tilted_burst_colors[0];
    case 1:
        if (o->timer <= effect_tilted_burst_timings[0]) {
            interp_vec3_linear(&o->parts[0]->scale, &effect_tilted_burst_scales[1],
                               &effect_tilted_burst_scales[0], o->timer,
                               effect_tilted_burst_timings[0], 0);
            interp_vec3_linear(&o->parts[1]->scale, &effect_tilted_burst_scales[3],
                               &effect_tilted_burst_scales[2], o->timer,
                               effect_tilted_burst_timings[0], 0);
        }
        if (o->timer >= effect_tilted_burst_timings[1] &&
            o->timer <= effect_tilted_burst_timings[0]) {
            interp_float4_linear(&o->parts[0]->color, &effect_tilted_burst_colors[1],
                                 &effect_tilted_burst_colors[0], o->timer,
                                 effect_tilted_burst_timings[0], effect_tilted_burst_timings[1]);
            interp_float4_linear(&o->parts[1]->color, &effect_tilted_burst_colors[1],
                                 &effect_tilted_burst_colors[0], o->timer,
                                 effect_tilted_burst_timings[0], effect_tilted_burst_timings[1]);
        }
        if (++o->timer > effect_tilted_burst_timings[0])
            o->state = 3;
        break;
    default:
        object_destroy_and_unlink(o);
    }
}

void effect_spawn_tilted_burst(signed char id, Vec3 *position, Vec3 *rotation, int variant)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 2)) != 0) {
        o->id = id;
        o->callback = effect_tilted_burst_tick;
        o->variant = variant;
        o->position = *position;
        o->rotation = *rotation;
        o->fade = 15;
        o->s169 = 33;
    }
}

void effect_spawn_scaled_tilted_burst(signed char id, Vec3 *position, Vec3 *rotation, int variant,
                                      float scale)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 2)) != 0) {
        o->id = id;
        o->callback = effect_tilted_burst_tick;
        o->variant = variant;
        o->position = *position;
        o->rotation = *rotation;
        o->scale.x = o->scale.y = o->scale.z = scale;
        o->fade = 31;
        o->s169 = 33;
    }
}
