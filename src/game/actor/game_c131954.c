/* @unit 0c131954-0c131c44 @fill 00 */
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
/* manual: hold the first model, swing it, then blend all six model angles before cleanup. */
void actor_pose_doll_nod_launch_tick(Object *e)
{
    Model *p = e->models[0];
    unsigned int i;
    switch (e->state) {
    case 0:
        ++e->state;
        p->position.x = -35.0f;
        p->position.y = 10.0f;
        p->position.z = 57.0f;
        p->rotation.y = 12743;
        for (i = 1; i < 6; ++i) {
            e->models[i]->position = actor_pose_doll_part_positions[i];
            e->models[i]->rotation = actor_pose_doll_part_rotations[i];
        }
        break;
    case 1:
        p->rotation.x =
            ANGLE(_builtin_fabsf(math_sin_angle16(ANGLE((float)((e->timer * 20) % 360)))) * 60.0f);
        if (++e->timer >= 41) {
            ++e->state;
            p->rotation.x = 0;
            e->models[5]->active = 0;
        }
        break;
    case 2:
        p->position.x += 5.0f;
        p->position.y += 5.696202754974365f;
        p->position.z += 0.49367088079452515f;
        for (i = 1; i < 6; ++i) {
            e->models[i]->rotation.x = ANGLE(
                (actor_pose_doll_swing_peak_angles[i].x - actor_pose_doll_swing_base_angles[i].x) *
                math_sin_angle16(ANGLE((float)(e->timer * 12))));
            e->models[i]->rotation.y = ANGLE(
                (actor_pose_doll_swing_peak_angles[i].y - actor_pose_doll_swing_base_angles[i].y) *
                math_sin_angle16(ANGLE((float)(e->timer * 12))));
            e->models[i]->rotation.z = ANGLE(
                (actor_pose_doll_swing_peak_angles[i].z - actor_pose_doll_swing_base_angles[i].z) *
                math_sin_angle16(ANGLE((float)(e->timer * 12))));
        }
        if (++e->timer >= 120)
            ++e->state;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
