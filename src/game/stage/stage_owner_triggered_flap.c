/* @unit 0c0e72e4-0c0e7500 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_stage.h"
/* Owner-triggered stage flap: tilt open when the controller's mask selects it, hold, then close when told. */
typedef Vec3i Int3;
typedef struct {
    char data[12];
} Motion;
typedef ModelPart Model;
typedef struct Object Object;
struct Object {
    signed char active, id, kind;
    char pad3[17];
    signed char phase, sub, pad16, state, mask;
    char pad19[2];
    signed char parent;
    short timer;
    char pad1e[10];
    Vec3 position;
    Int3 rotation;
    char pad40[0x64 - 0x40];
    Int3 anchor_position;
    char pad70[0xa4 - 0x70];
    Int3 *anchor;
    signed char visible;
    char pada9[3];
    short flags;
    char padae[18];
    int count;
    Model *parts[1];
    char padc8[0x131 - 0xc8];
    signed char hit, done;
};
extern StageControl stage_control;
extern Motion stage_flap_collision_configs[];
extern void collision_body_config_copy(Object *, Motion *);
extern void actor_build_axis_flags(short *, Int3 *);
extern void object_destroy_and_unlink(Object *);
extern void audio_send_indexed_command_pair(int, Vec3 *);

void stage_owner_triggered_flap_tick(Object *o)
{
    int i;
    int off = 0;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->sub = off;
        o->visible = 1;
        if (o->parent >= 0)
            o->anchor = &((Object *)stage_control.controllers[o->parent])->anchor_position;
        o->position.z -= 150.0f;
        collision_body_config_copy(o, &stage_flap_collision_configs[0]);
        o->flags = 3;
        for (i = 0; i < o->count; i++) {
            actor_build_axis_flags(&o->parts[i]->flags, &o->parts[i]->rotation);
        }
    case 1:
        if (!stage_control.controllers[o->parent]) {
            object_destroy_and_unlink(o);
            return;
        }
        switch (o->sub) {
        case 0:
            if (((Object *)stage_control.controllers[o->parent])->state == 1) {
                if ((o->kind + 1) & ((Object *)stage_control.controllers[o->parent])->mask) {
                    o->sub++;
                    collision_body_config_copy(o, &stage_flap_collision_configs[1]);
                    audio_send_indexed_command_pair(75, &o->position);
                }
            }
            break;
        case 1:
            o->rotation.x -= 819;
            if (o->rotation.x <= -16384) {
                o->sub++;
                o->timer = 120;
                collision_body_config_copy(o, &stage_flap_collision_configs[2]);
                o->hit = (o->done = off);
            }
            break;
        case 2:
            o->timer--;
            if (o->timer <= 0 || o->done) {
                o->sub++;
                collision_body_config_copy(o, &stage_flap_collision_configs[3]);
            }
            break;
        case 3:
            if ((*(Object **)((char *)&stage_control.controllers[o->kind] + 0x84))->sub == 5) {
                o->sub++;
                collision_body_config_copy(o, &stage_flap_collision_configs[1]);
            }
            break;
        case 4:
            o->rotation.x += 409;
            if (o->rotation.x >= 0) {
                o->sub = off;
                collision_body_config_copy(o, &stage_flap_collision_configs[0]);
            }
            break;
        }
        break;
    }
}
