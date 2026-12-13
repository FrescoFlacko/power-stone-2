/* @unit 0c0d558c-0c0d5838 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Tilting stage platform: wait for its trigger, tip the deck, rock it on a damped sine and level it again. */
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Object {
    signed char active, id, kind;
    char pad3[17];
    signed char phase, sub, armed;
    char pad17[5];
    short timer;
    char pad1e[10];
    Vec3 position;
    Int3 rotation;
    char pad40[0xa8 - 0x40];
    signed char visible;
    char pada9[3];
    short flags;
    char padae[18];
    int count;
    Model *parts[2];
    char padcc[0x12c - 0xcc];
    short mask;
    char pad12e[3];
    signed char hit, triggered;
} Object;
extern Vec3 stage_tilting_platform_positions[];
extern void effect_spawn_quad_part_children(Object *, int);
extern void actor_build_axis_flags(short *, Int3 *);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void round_request_push(Object *, Vec3);
extern float math_cos_angle16(int);

void stage_tilting_platform_reset_trigger(Object *o)
{
    o->armed = o->hit = o->triggered = 0;
    o->mask = -241;
}

int stage_tilting_platform_is_triggered(Object *o)
{
    return o->triggered ? 1 : 0;
}

void stage_tilting_platform_tick(Object *o)
{
    int i, offset;
    Model *part;
    short timer;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->visible = 1;
        o->parts[1]->rotation.z = 7099;
        o->position = stage_tilting_platform_positions[o->kind];
        stage_tilting_platform_reset_trigger(o);
        effect_spawn_quad_part_children(o, 0);
        actor_build_axis_flags(&o->flags, &o->rotation);
        for (i = 0; i < o->count; i++) {
            if (i != 1) {
                actor_build_axis_flags(&o->parts[i]->flags, &o->parts[i]->rotation);
            } else
                o->parts[i]->flags = 9;
        }
    case 1:
        break;
    default:
        return;
    }
    switch (o->sub) {
    case 0:
        if (stage_tilting_platform_is_triggered(o)) {
            o->sub = 1;
            o->timer = 10;
            o->mask = 0;
            audio_send_indexed_command_pair(78, &o->position);
        } else
            round_request_push(o, o->position);
        break;
    case 1:
        o->parts[1]->rotation.z += -2075;
        if (--o->timer <= 0) {
            o->sub = 2;
            o->timer = 180;
        }
        break;
    case 2: {
        float period;
        o->parts[1]->rotation.z = -6826;
        period = 180.0f;
        o->parts[1]->rotation.z -=
            (int)(((float)(timer = o->timer) / period) *
                  math_cos_angle16((int)((float)(timer << 16) / period * 8.0f)) * 6826.0f);
        if (--o->timer <= 0) {
            o->sub = 3;
            o->timer = 120;
        }
        break;
    }
    case 3:
        if (o->parts[1]->rotation.z < 7099)
            o->parts[1]->rotation.z += 182;
        if (o->timer == 60)
            effect_spawn_quad_part_children(o, o->timer - 3);
        if (--o->timer <= 0) {
            o->parts[1]->rotation.z = 7099;
            o->sub = 0;
            o->timer = 120;
            stage_tilting_platform_reset_trigger(o);
        }
        break;
    }
}
