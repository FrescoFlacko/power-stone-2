/* @unit 0c0ec6ac-0c0ece48 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage.h"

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
typedef struct Model {
    char pad00[6];
    short flags;
    char pad08[0x10];
    float r, g, b;
} Model;
typedef struct Object {
    char pad00;
    signed char index, variant;
    char pad03[0x0d];
    struct Object *parent;
    signed char init;
    signed char phase, subphase, mode;
    char pad18[3];
    signed char slot;
    short timer, direction, timer2, timer3;
    char pad24[0x10];
    int turn;
    char pad38[0x64 - 0x38];
    float matrix[16];
    float *parent_matrix;
    signed char visible;
    char pada9[3];
    short drawflags;
    char padae[6];
    float tint_r, tint_g, tint_b;
    char padc0[4];
    Joint *joint[9];
    char pade8[0x0c];
    Model *model;
    char padf8[0x30];
    short h128;
    char pad12a[2];
    short h12c;
    unsigned short flags;
    char pad130;
    signed char hit, hit2;
    char pad133[0x41c - 0x133];
    struct {
        unsigned char counter;
        signed char state;
    } ext;
} Object;
extern StageControl stage_control;
extern const Vec3 effect_joint_pillar_position;
extern void vec3_transform_vector_with_matrix(Vec3 *, void *);
extern void *effect_spawn_rising_pillar(Vec3 *, int);
extern void object_destroy_and_unlink(Object *);

int effect_joint_forward_hit(Object *o)
{
    if (o->hit2) {
        ((Object *)stage_control.controllers[34])->hit2 = 1;
        o->hit = o->hit2 = 0;
        return 1;
    }
    return 0;
}

int effect_joint_queue_hit_flash(Object *o)
{
    unsigned char *counter = &o->ext.counter;
    if (o->hit2) {
        *counter = 5;
        o->hit2 = 0;
        return 1;
    }
    return 0;
}

void effect_joint_hit_flash_tick(Object *o)
{
    unsigned char *counter = &o->ext.counter;
    if (*counter) {
        (*counter)--;
        o->drawflags |= 512;
        o->tint_r = 1.0f;
        o->tint_g = 0.0f;
        o->tint_b = 0.0f;
    } else
        o->drawflags = 15;
}

void effect_joint_idle_pose_tick(Object *o)
{
    switch (o->subphase) {
    case 0:
        ++o->subphase;
        o->direction = 0;
        o->timer2 = 0;
        /* fall through */
    case 1:
        if (o->direction) {
            if (o->joint[0]->angle_z >= -1820)
                o->joint[0]->angle_z -= 64;
            else
                o->direction ^= 1;
        } else {
            if (o->joint[0]->angle_z <= 1820)
                o->joint[0]->angle_z += 64;
            else
                o->direction ^= 1;
        }
        if (o->timer2) {
            if (o->joint[6]->angle_z >= -8192) {
                o->joint[6]->angle_z -= 364;
                o->joint[7]->angle_z += 364;
            } else {
                o->timer2 ^= 1;
            }
        } else {
            if (o->joint[6]->angle_z <= 2730) {
                o->joint[6]->angle_z += 364;
                o->joint[7]->angle_z -= 364;
            } else {
                o->timer2 ^= 1;
            }
        }
        if (o->joint[8]->angle_x) {
            if (o->joint[8]->angle_x > 0)
                o->joint[8]->angle_x -= 182;
            else
                o->joint[8]->angle_x = 0;
        }
        break;
    }
}

void effect_joint_pillar_pose_tick(Object *o)
{
    Vec3 position;
    int done;
    switch (o->subphase) {
    case 0:
        ++o->subphase;
        o->mode = 0;
        o->timer2 = 20;
        /* fall through */
    case 1:
        switch (o->mode) {
        case 0:
            o->joint[0]->angle_z = (int)(0u - (unsigned)o->joint[0]->angle_z) / 20;
            if (--o->timer2 <= 0)
                ++o->mode;
            break;
        case 1:
            done = 0;
            o->turn -= 364;
            if (o->turn <= -7281) {
                o->turn = -7281;
                ++done;
            }
            if (done >= 1)
                ++o->mode;
            break;
        case 2:
            if (o->joint[6]->angle_z >= -10012) {
                o->joint[6]->angle_z -= 182;
                o->joint[7]->angle_z += 182;
            } else {
                ++o->mode;
            }
            break;
        case 3:
            done = 0;
            if (o->turn <= 0)
                o->turn += 364;
            else
                ++done;
            if (o->joint[8]->angle_x < 3640)
                o->joint[8]->angle_x += 364;
            else
                ++done;
            if (o->joint[6]->angle_z <= 2730) {
                o->joint[6]->angle_z += 364;
                o->joint[7]->angle_z -= 364;
            } else {
                ++done;
            }
            if (done >= 3) {
                ++o->mode;
                o->timer2 = 120;
                position = effect_joint_pillar_position;
                vec3_transform_vector_with_matrix(&position, (char *)o->joint[8] + 0x28);
                effect_spawn_rising_pillar(&position, 0);
            }
            break;
        case 4:
            if (--o->timer2 <= 0)
                ++o->mode;
            if (o->joint[8]->angle_x) {
                if (o->joint[8]->angle_x > 0)
                    o->joint[8]->angle_x -= 182;
                else
                    o->joint[8]->angle_x = 0;
            }
            break;
        default:
            ++o->subphase;
            break;
        }
        break;
    default:
        o->phase = 0;
        o->subphase = 0;
        break;
    }
}

void effect_joint_oscillation_update(Object *o)
{
    switch (o->subphase) {
    case 0:
        ++o->subphase;
        o->timer = 1;
        o->timer3 = 240;
        /* fall through */
    case 1: {
        const int step = 364;
        if (o->direction) {
            if (o->joint[0]->angle_z >= -5461)
                o->joint[0]->angle_z -= step;
            else
                o->direction ^= 1;
        } else {
            if (o->joint[0]->angle_z <= 5461)
                o->joint[0]->angle_z += step;
            else
                o->direction ^= 1;
        }
        if (o->timer2) {
            if (o->joint[6]->angle_z >= -8192) {
                o->joint[6]->angle_z -= 728;
                o->joint[7]->angle_z += 728;
            } else {
                o->timer2 ^= 1;
            }
        } else {
            if (o->joint[6]->angle_z <= 2730) {
                o->joint[6]->angle_z += 728;
                o->joint[7]->angle_z -= 728;
            } else {
                o->timer2 ^= 1;
            }
        }
        if (--o->timer3 <= 0)
            ++o->subphase;
        break;
    }
    default:
        o->phase = 0;
        o->subphase = 0;
        break;
    }
}

#define UP(m, f)       \
    if (1.0f > (m)->f) \
    (m)->f += 0.05f
#define DN(m, f)       \
    if ((m)->f > 0.0f) \
    (m)->f -= 0.05f

void effect_joint_parent_phase_tick(Object *o)
{
    if (stage_control.subphase >= 14) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->init) {
    case 0:
        o->init++;
        o->visible = 1;
        if (o->slot >= 0) {
            o->parent_matrix = ((Object *)stage_control.controllers[o->slot])->matrix;
            o->parent = stage_control.controllers[o->slot];
        }
        o->h128 = 64;
        o->h12c = -1;
        o->model->flags |= 0x200;
        o->model->r = 0.0f;
        o->model->g = 1.0f;
        o->model->b = 0.0f;
    case 1:
        switch (o->phase) {
        case 1:
            UP(o->model, r);
            DN(o->model, g);
            DN(o->model, b);
            effect_joint_pillar_pose_tick(o);
            break;
        case 2:
            UP(o->model, r);
            UP(o->model, g);
            DN(o->model, b);
            effect_joint_oscillation_update(o);
            break;
        case 0:
        default:
            effect_joint_idle_pose_tick(o);
            switch (o->parent->phase) {
            case 4:
            case 6:
            default:
                DN(o->model, r);
                UP(o->model, g);
                DN(o->model, b);
                break;
            case 7:
                UP(o->model, r);
                DN(o->model, g);
                DN(o->model, b);
                break;
            case 8:
                UP(o->model, r);
                DN(o->model, g);
                DN(o->model, b);
                break;
            case 9:
                UP(o->model, r);
                DN(o->model, g);
                DN(o->model, b);
                break;
            case 5:
                o->phase = 1;
                o->subphase = 0;
                break;
            case 99:
                o->phase = 2;
                o->subphase = 0;
                break;
            }
        }
        effect_joint_forward_hit(o);
        effect_joint_queue_hit_flash(o);
        effect_joint_hit_flash_tick(o);
    }
}
