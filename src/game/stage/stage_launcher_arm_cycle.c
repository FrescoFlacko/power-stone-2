/* @unit 0c0e83a4-0c0e8614 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Stage turnstile: when the controller signals and the owner is in a spin state, step the three arms and release the prizes. */
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Object Object;
struct Object {
    signed char active, id, kind;
    char pad3[13];
    Object *target;
    signed char phase, sub;
    char pad16[5];
    signed char parent;
    short timer, arm;
    char pad20[0x64 - 0x20];
    Vec3 anchor_position;
    char pad70[0xa4 - 0x70];
    Vec3 *anchor;
    signed char visible;
    char pada9[27];
    Model *parts[3];
    char padd0[0x41d - 0xd0];
    signed char signal;
};
typedef struct {
    char pad0[0x41c];
    Object *objects[33];
} StageControl;
extern StageControl stage_control;
extern void object_destroy_and_unlink(Object *);
extern Object *stage_glow_owner_cued_spawn(Object *);
extern void matrix_extract_translation_vec3(float *, Vec3 *);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void stage_rising_launcher_spawn(Object *, int);

void stage_launcher_arm_tick(Object *o)
{
    Object *owner, *partner;
    Model *part;
    int i;
    int turn_step;
    Vec3 position;
    Object **objects = stage_control.objects;
    partner = objects[17 + o->kind];
    owner = objects[16];
    switch (o->phase) {
    case 0:
        o->phase++;
        o->visible = 1;
        o->anchor = &stage_control.objects[o->parent]->anchor_position;
    case 1:
        if (!owner || !partner) {
            object_destroy_and_unlink(o);
            return;
        }
        turn_step = 1638;
        switch (o->sub) {
        case 0:
            if (partner->signal != 10)
                return;
            if (owner->sub == 2)
                goto owner_spinning;
            if (owner->sub == 4)
                goto owner_spinning;
            if (owner->sub == 5)
                goto owner_spinning;
            if (owner->sub == 6)
                goto owner_spinning;
            if (owner->sub == 7)
                goto owner_spinning;
            if (owner->sub == 8)
                goto owner_spinning;
            break;
        owner_spinning:
            o->target = stage_glow_owner_cued_spawn(o);
            if (!o->target)
                return;
            o->sub++;
            o->timer = 0;
            o->arm = 0;
            goto cue_arm;
        case 1:
            o->timer++;
            if (o->timer >= 10) {
                o->timer = 0;
                o->arm++;
                if (o->arm > 2) {
                    i = 0;
                    while (i < 3) {
                        stage_rising_launcher_spawn(o->target, 3 * o->kind + i);
                        ++i;
                    }
                    o->timer = 0;
                    o->sub++;
                    return;
                }
            cue_arm:
                matrix_extract_translation_vec3(o->parts[o->arm]->transform, &position);
                audio_send_indexed_command_pair(76, &position);
                return;
            }
            if (o->kind)
                goto rotate_minus;
            goto rotate_plus;
        case 2:
            o->timer--;
            if (o->timer < 0) {
                o->sub++;
                o->timer = 90;
            }
            break;
        case 3:
            o->timer--;
            if (o->timer < 0) {
                o->sub++;
                o->timer = 0;
                o->arm = 0;
            }
            break;
        case 4:
            o->timer++;
            if (o->timer >= 10) {
                o->timer = 0;
                o->arm++;
                if (o->arm > 2) {
                    o->sub = 0;
                    {
                        unsigned int slot = 0;
                        unsigned int end_slot = sizeof(o->parts);
                        goto clear_test;
                    clear_next:
                        (*(Model **)((unsigned int)&o->parts[0] + slot))->rotation.z = 0;
                        slot += sizeof(Model *);
                    clear_test:
                        if (slot < end_slot)
                            goto clear_next;
                    }
                }
                return;
            }
            if (!o->kind)
                goto rotate_minus;
        rotate_plus:
            o->parts[o->arm]->rotation.z += turn_step;
            break;
        rotate_minus:
            o->parts[o->arm]->rotation.z -= turn_step;
            break;
        }
        break;
    case 2:
        object_destroy_and_unlink(o);
        break;
    }
}
