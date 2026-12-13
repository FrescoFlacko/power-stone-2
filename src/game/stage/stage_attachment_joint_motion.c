/* @unit 0c0ec3fc-0c0ec6ac @fill 00 -extra=a=400 */
#include "ps2_stage.h"
extern const int stage_joint_pose_angles[20][3][3];

typedef struct Pose {
    float w, x, y, z;
} Pose;

typedef struct Joint {
    char pad00[0x14];
    Pose pose;
    char pad24[0x54];
    int angle_x, angle_y, angle_z;
    float scale, blend, fade;
} Joint;

typedef struct Object {
    char pad00;
    signed char index, variant;
    char pad03[0x0d];
    void *owner_link;
    signed char step;
    signed char phase, subphase, mode;
    char pad18[3];
    signed char attachment;
    short timer, direction, timer2, timer3;
    char pad24[0x10];
    int turn;
    char pad38[0x6c];
    char *mesh;
    signed char enabled;
    char pada9[0x1b];
    Joint *joint[9];
    char pade8[0x40];
    short attachment_flags;
    char pad12a[4];
    unsigned short flags;
    char pad130[0x2ec];
    int base_heading;
} Object;
extern int rand(void);
void angle_step_toward_target(int target, int *angle, int delay)
{
    if (target - *angle > 0x8000)
        target -= 0x10000;
    if (target - *angle < -0x8000)
        target += 0x10000;
    *angle += (target - *angle) / (delay + 1);
    *angle &= 0xffff;
}
void object_joint_pose_cycle_update(Object *o)
{
    int i;
    switch (o->subphase) {
    case 0:
        ++o->subphase;
        o->timer = 120;
        o->direction = 0;
    case 1:
        if (--o->timer <= 0) {
            o->timer = rand() % 60 + 60;
            o->direction = rand() % 20;
        }
        for (i = 0; i < 3; ++i) {
            angle_step_toward_target(stage_joint_pose_angles[o->direction][i][0],
                                     &o->joint[i]->angle_x, 60);
            angle_step_toward_target(stage_joint_pose_angles[o->direction][i][1],
                                     &o->joint[i]->angle_y, 60);
            angle_step_toward_target((o->variant != 0 ? -1 : 1) *
                                         stage_joint_pose_angles[o->direction][i][2],
                                     &o->joint[i]->angle_z, 60);
        }
        break;
    case 2:
        break;
    default:
        break;
    }
}

typedef struct {
    char pad00[0x1e];
    short heading;
} HeadingClock;
typedef struct {
    char pad00[0x15];
    signed char phase;
    char pad16[0x406];
    struct {
        char pad[100];
        char pose;
    } * attachment_meshes[34];
    void *owner_link;
} AttachmentScene;

extern StageControl stage_control;
#define stage_control (*(AttachmentScene *)&stage_control) /* this unit's view */
extern HeadingClock *stage_attachment_heading_clock[1];
extern const int stage_attachment_heading_targets[];
extern float math_cos_angle16(int);
extern void object_destroy_and_unlink(Object *);
extern void actor_select_stage_animation(Object *, int);

void stage_attachment_heading_ease(Object *o)
{
    int *initial = &o->base_heading;
    float fraction;
    switch (o->phase) {
    case 0:
        ++o->phase;
        *initial = o->joint[0]->angle_z;
        /* fall through */
    case 1:
        fraction = (-math_cos_angle16((int)((float)stage_attachment_heading_clock[0]->heading *
                                            65536.0f / 360.0f)) +
                    1.0f) /
                   (1.0f + 1.0f);
        if (0.0f > fraction)
            fraction = 0.0f;
        if (fraction > 1.0f)
            fraction = 1.0f;
        o->joint[0]->angle_z =
            (int)((float)stage_attachment_heading_targets[o->variant - 2] * fraction +
                  (float)*initial);
        break;
    }
}

void stage_attachment_pose_update(Object *o)
{
    AttachmentScene *scene = &stage_control;
    int variant;
    if (scene->phase >= 14) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->step) {
    case 0:
        ++o->step;
        o->enabled = 1;
        if (o->attachment >= 0)
            o->mesh = &scene->attachment_meshes[o->attachment]->pose;
        o->owner_link = scene->owner_link;
        o->attachment_flags = 64;
        actor_select_stage_animation(o, 5);
        /* fall through */
    case 1:
        variant = o->variant;
        if (!variant || variant == 1)
            object_joint_pose_cycle_update(o);
        else
            stage_attachment_heading_ease(o);
        break;
    }
}
