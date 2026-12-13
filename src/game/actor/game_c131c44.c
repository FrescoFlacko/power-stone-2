/* @unit 0c131c44-0c131fac @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Ang3 Angles;
typedef ModelPart Model;
typedef struct Object {
    char pad0[20];
    signed char state;
    char pad15[7];
    short timer;
    char pad1e[166];
    Model *models[6];
} Object;
extern Vec3 actor_pose_doll_part_positions[], actor_pose_doll_swing_peak_angles[],
    actor_pose_doll_swing_base_angles[];
extern Angles actor_pose_doll_part_rotations[];
extern float math_sin_angle16(int);
extern void object_destroy_and_unlink(Object *);
extern float _builtin_fabsf(float);
#define ANGLE(x) ((int)((x)*65536.0f / 360.0f + 0.5f) & 65535)
/* manual: move and rock the leading model, then blend the remaining articulated parts. */
void actor_pose_doll_hop_launch_tick(Object *p)
{
    Model *child = p->models[0];
    unsigned int i;
    switch (p->state) {
    case 0:
        child->position.x = 91.0f;
        child->position.y = 10.0f;
        child->position.z = 160.0f;
        child->rotation.y = 0x8fa6;
        for (i = 1; i < 6; i++) {
            p->models[i]->position = actor_pose_doll_part_positions[i];
            p->models[i]->rotation = actor_pose_doll_part_rotations[i];
        }
        p->state++;
        break;
    case 1:
        child->position.x += -1.1590908765792847f;
        child->position.y =
            _builtin_fabsf(math_sin_angle16(ANGLE((float)((p->timer * 16) % 360)))) * 20.0f;
        child->position.z += -1.295454502105713f;
        child->rotation.x =
            ANGLE(_builtin_fabsf(math_sin_angle16(ANGLE((float)((p->timer * 20) % 360)))) * 60.0f);
        if (++p->timer >= 44) {
            p->state++;
            child->rotation.x = 0;
            child->rotation.y = 0xa001;
            p->models[5]->active = 0;
        }
        break;
    case 2:
        child->position.x += -4.3947367668151855f;
        child->position.y += 7.263157844543457f;
        child->position.z += -2.75f;
        for (i = 1; i < 6; i++) {
            p->models[i]->rotation.x = ANGLE(
                (actor_pose_doll_swing_peak_angles[i].x - actor_pose_doll_swing_base_angles[i].x) *
                math_sin_angle16(ANGLE((float)(p->timer * 12))));
            p->models[i]->rotation.y = ANGLE(
                (actor_pose_doll_swing_peak_angles[i].y - actor_pose_doll_swing_base_angles[i].y) *
                math_sin_angle16(ANGLE((float)(p->timer * 12))));
            p->models[i]->rotation.z = ANGLE(
                (actor_pose_doll_swing_peak_angles[i].z - actor_pose_doll_swing_base_angles[i].z) *
                math_sin_angle16(ANGLE((float)(p->timer * 12))));
        }
        if (++p->timer >= 120)
            p->state++;
        break;
    default:
        object_destroy_and_unlink(p);
    }
}
