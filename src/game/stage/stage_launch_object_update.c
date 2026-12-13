/* @unit 0c0d9ebc-0c0da3bc @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef Ang3s HingeAngles;
typedef struct {
    signed char active;
    char pad1[0x77];
    unsigned int roll, swing;
} LaunchPart;
typedef struct LaunchObject {
    char pad0[2];
    signed char variant;
    char pad3[0x11];
    signed char phase, oscillation;
    char pad16[6];
    short timer, angle;
    char pad20[8];
    Vec3 position, rotation;
    char pad40[12];
    Vec3 velocity;
    char pad58[0x50];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float opacity;
    char padb4[0x14];
    LaunchPart *parts[7];
    char pade4[0x46];
    HingeAngles hinge;
    char pad130[2];
    signed char transition;
} LaunchObject;

extern signed char stage_area;
extern signed char stage_launch_object_variant_picks[];
extern Vec3 stage_launch_object_positions[], stage_launch_object_rotations[],
    stage_launch_object_velocities[];
extern void object_destroy_and_unlink(LaunchObject *);
extern float math_sin_angle16(int);
extern int round_mode_is_mode1_sub6(void);
extern void audio_send_indexed_command_pair(int, int);
extern int rand(void);
extern int stage_slot_is_unclaimed(int);
extern int stage_slot_try_claim(int);
extern void round_request_push(LaunchObject *, Vec3);
extern void stage_spawn_thrown_debris(LaunchObject *, int);
extern int round_is_active_stage_three(void);
extern int round_is_stage_three_battle_sub(void);

void stage_launch_object_update(LaunchObject *obj)
{
    if (stage_area != 2) {
        object_destroy_and_unlink(obj);
        return;
    }
    switch (obj->oscillation) {
    case 0:
        obj->angle = 0;
        obj->oscillation++;
        break;
    case 1:
        obj->angle += 364;
        obj->parts[0]->swing = (int)(math_sin_angle16(obj->angle) * 3932160.0f / 360.0f);
        break;
    }
    switch (obj->phase) {
    case 0:
        obj->enabled = 0;
        {
            HingeAngles *h = &obj->hinge;
            h->x = 0;
            h->y = 0;
            h->z = 0;
        }
        obj->timer = 300;
        obj->phase++;
        break;
    case 1:
        if (!round_mode_is_mode1_sub6() && --obj->timer == 0) {
            audio_send_indexed_command_pair(68, 0);
            obj->enabled = 1;
            obj->flags = 1039;
            obj->kind = 33;
            obj->opacity = 0.0f;
            obj->parts[2]->roll = 0;
            obj->parts[5]->active = 1;
            obj->parts[6]->active = 1;
            obj->variant = stage_launch_object_variant_picks[rand() % 8];
            obj->position = stage_launch_object_positions[obj->variant];
            obj->rotation = stage_launch_object_rotations[obj->variant];
            obj->velocity = stage_launch_object_velocities[obj->variant];
            if (stage_slot_is_unclaimed(obj->variant))
                stage_slot_try_claim(obj->variant);
            {
                HingeAngles *h = &obj->hinge;
                h->x = 0;
                h->y = 0;
                h->z = 0;
            }
            obj->timer = 50;
            obj->phase++;
        }
        break;
    case 2:
        round_request_push(obj, obj->position);
        obj->position.x += obj->velocity.x;
        obj->position.y += obj->velocity.y;
        obj->position.z += obj->velocity.z;
        obj->opacity += 0.02f;
        if (--obj->timer == 0) {
            {
                HingeAngles *h = &obj->hinge;
                h->z = h->y = h->x = -1;
            }
            obj->transition = 0;
            obj->timer = 180;
            obj->phase++;
        }
        break;
    case 3:
        round_request_push(obj, obj->position);
        obj->position.x += obj->velocity.x;
        obj->position.y += obj->velocity.y;
        obj->position.z += obj->velocity.z;
        if (obj->transition) {
            obj->transition = 0;
            {
                HingeAngles *h = &obj->hinge;
                h->x = 0;
                h->y = 0;
                h->z = 0;
            }
            obj->timer = 10;
            obj->phase++;
        }
        if (--obj->timer == 0) {
            {
                HingeAngles *h = &obj->hinge;
                h->x = 0;
                h->y = 0;
                h->z = 0;
            }
            obj->timer = 50;
            obj->phase = 9;
        }
        break;
    case 4:
        obj->parts[2]->roll += (int)(+1 * 65536.0f / 360.0f);
        if (--obj->timer == 0) {
            obj->timer = 20;
            obj->phase++;
        }
        break;
    case 5:
        if (--obj->timer == 0) {
            obj->parts[5]->active = 0;
            obj->parts[6]->active = 0;
            stage_spawn_thrown_debris(obj, 0);
            obj->timer = 10;
            obj->phase++;
        }
        break;
    case 6:
        obj->parts[2]->roll += (int)(-18.0f * 65536.0f / 360.0f);
        if (--obj->timer == 0) {
            obj->timer = 10;
            obj->phase++;
        }
        break;
    case 7:
        obj->parts[2]->roll += (int)(-1.0f * 65536.0f / 360.0f);
        if (--obj->timer == 0) {
            obj->timer = 60;
            obj->phase++;
        }
        break;
    case 8:
        obj->parts[2]->roll += (int)(+3.0f * 65536.0f / 360.0f);
        obj->position.x += obj->velocity.x;
        obj->position.y += obj->velocity.y;
        obj->position.z += obj->velocity.z;
        if (--obj->timer == 0) {
            obj->timer = 50;
            obj->phase++;
        }
        break;
    case 9:
        obj->position.x += obj->velocity.x;
        obj->position.y += obj->velocity.y;
        obj->position.z += obj->velocity.z;
        obj->opacity -= 0.02f;
        if (--obj->timer == 0) {
            audio_send_indexed_command_pair(69, 0);
            obj->enabled = 0;
            obj->position.y -= 500.0f;
            {
                HingeAngles *h = &obj->hinge;
                h->x = 0;
                h->y = 0;
                h->z = 0;
            }
            obj->timer = 480 + rand() % 5 * 60;
            obj->phase++;
        }
        break;
    default:
        if (round_is_active_stage_three() && !round_is_stage_three_battle_sub())
            obj->phase = 1;
        break;
    }
}
