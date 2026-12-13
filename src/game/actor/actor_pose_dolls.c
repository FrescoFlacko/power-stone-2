/* @unit 0c131fac-0c132570 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    signed char visible;
    char pad1[5];
    short mask;
    char pad8[32];
    Vec3 origin;
    char pad52[52];
    Vec3 *follow;
    Vec3 position;
    Ang3 angle;
} Part;
typedef struct Obj Obj;
struct Obj {
    char pad0;
    signed char player;
    char pad2[2];
    void (*callback)(Obj *);
    char pad8[12];
    signed char state, phase;
    char pad22[6];
    short timer, ticks;
    char pad32[8];
    Ang3 position;
    Ang3 angle;
    Vec3 scale;
    char pad76[92];
    signed char visible, priority;
    char pad170[2];
    short mask;
    char pad174[22];
    Part *parts[6];
};
extern int player_effect_model_banks[];
extern Vec3 actor_pose_doll_part_positions[6];
extern Ang3 actor_pose_doll_part_rotations[6];
extern Vec3 actor_pose_doll_swing_peak_angles[];
#define actor_pose_doll_swing_peak_angles \
    ((float(*)[3])actor_pose_doll_swing_peak_angles) /* this unit's view */
extern Vec3 actor_pose_doll_swing_base_angles[];
#define actor_pose_doll_swing_base_angles \
    ((float(*)[3])actor_pose_doll_swing_base_angles) /* this unit's view */
extern Vec3 actor_pose_doll_scale;
extern void (*actor_pose_doll_tick_handlers[3])(Obj *);
extern signed char actor_pose_doll_part_parents[6];
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern float math_sin_angle16(int);
extern Obj *object_create_with_initializer(int, int, int);
void actor_pose_doll_wave_tick(Obj *p);
void actor_pose_doll_spawn(Obj *owner);

void actor_pose_doll_wave_tick(Obj *p)
{
    Part *child = p->parts[0];
    int i;
    switch (p->state) {
    case 0:
        child->position.x = 179.0f;
        child->position.y = 139.0f;
        child->position.z = -99.0f;
        child->angle.y = 0xdc73;
        for (i = 1; i < 6; i++) {
            p->parts[i]->position = actor_pose_doll_part_positions[i];
            p->parts[i]->angle = actor_pose_doll_part_rotations[i];
        }
        p->parts[5]->visible = 0;
        p->state++;
        break;
    case 1:
        child->position.x += -2.345454454421997f;
        child->position.y += -2.3636362552642822f;
        child->position.z += 2.018181800842285f;
        for (i = 1; i < 6; i++) {
            p->parts[i]->angle.x =
                (int)((actor_pose_doll_swing_peak_angles[i][0] -
                       actor_pose_doll_swing_base_angles[i][0]) *
                          math_sin_angle16(
                              (int)((float)(p->timer * 12) * 65536.0f / 360.0f + 0.5f) & 0xffff) *
                          65536.0f / 360.0f +
                      0.5f) &
                0xffff;
            p->parts[i]->angle.y =
                (int)((actor_pose_doll_swing_peak_angles[i][1] -
                       actor_pose_doll_swing_base_angles[i][1]) *
                          math_sin_angle16(
                              (int)((float)(p->timer * 12) * 65536.0f / 360.0f + 0.5f) & 0xffff) *
                          65536.0f / 360.0f +
                      0.5f) &
                0xffff;
            p->parts[i]->angle.z =
                (int)((actor_pose_doll_swing_peak_angles[i][2] -
                       actor_pose_doll_swing_base_angles[i][2]) *
                          math_sin_angle16(
                              (int)((float)(p->timer * 12) * 65536.0f / 360.0f + 0.5f) & 0xffff) *
                          65536.0f / 360.0f +
                      0.5f) &
                0xffff;
        }
        if (++p->timer >= 55) {
            p->state++;
            for (i = 1; i < 6; i++) {
                p->parts[i]->position = actor_pose_doll_part_positions[i];
                p->parts[i]->angle = actor_pose_doll_part_rotations[i];
            }
            p->parts[5]->visible = 1;
        }
        break;
    case 2:
        child->position.x += -0.5f;
        child->position.y += 0.0f;
        child->position.z += 0.3333333432674408f;
        if (++p->timer >= 61) {
            p->state++;
            child->angle.y = 0xe001;
            p->parts[5]->visible = 0;
        }
        break;
    case 3:
        child->position.x += -2.745762825012207f;
        child->position.y += 5.6271185874938965f;
        child->position.z += 3.728813648223877f;
        for (i = 1; i < 6; i++) {
            p->parts[i]->angle.x =
                (int)((actor_pose_doll_swing_peak_angles[i][0] -
                       actor_pose_doll_swing_base_angles[i][0]) *
                          math_sin_angle16(
                              (int)((float)(p->timer * 12) * 65536.0f / 360.0f + 0.5f) & 0xffff) *
                          65536.0f / 360.0f +
                      0.5f) &
                0xffff;
            p->parts[i]->angle.y =
                (int)((actor_pose_doll_swing_peak_angles[i][1] -
                       actor_pose_doll_swing_base_angles[i][1]) *
                          math_sin_angle16(
                              (int)((float)(p->timer * 12) * 65536.0f / 360.0f + 0.5f) & 0xffff) *
                          65536.0f / 360.0f +
                      0.5f) &
                0xffff;
            p->parts[i]->angle.z =
                (int)((actor_pose_doll_swing_peak_angles[i][2] -
                       actor_pose_doll_swing_base_angles[i][2]) *
                          math_sin_angle16(
                              (int)((float)(p->timer * 12) * 65536.0f / 360.0f + 0.5f) & 0xffff) *
                          65536.0f / 360.0f +
                      0.5f) &
                0xffff;
        }
        if (++p->timer >= 120)
            p->state++;
        break;
    default:
        object_destroy_and_unlink(p);
    }
}
void actor_pose_doll_spawn(Obj *owner)
{
    int t, i, n;
    Obj *e;
    for (t = 0; t < 3; ++t) {
        n = model_bank_get_part_count(14, player_effect_model_banks[owner->player]);
        if ((e = object_create_with_initializer(5, 0, n)) == 0)
            continue;
        model_bank_bind_object_parts(e, 14, player_effect_model_banks[owner->player]);
        e->visible = 1;
        e->player = owner->player;
        e->mask = 5;
        e->priority = 33;
        e->state = 0;
        e->phase = 0;
        e->timer = 0;
        e->ticks = 0;
        e->position = owner->position;
        e->angle = owner->angle;
        e->scale = actor_pose_doll_scale;
        t %= 3;
        e->callback = actor_pose_doll_tick_handlers[t];
        for (i = 0; i < 6; ++i) {
            e->parts[i]->visible = 1;
            e->parts[i]->mask = 7;
            if (!i)
                e->parts[i]->follow = 0;
            else
                e->parts[i]->follow = &e->parts[actor_pose_doll_part_parents[i]]->origin;
        }
    }
}
