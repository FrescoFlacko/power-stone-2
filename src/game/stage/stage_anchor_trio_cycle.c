/* @unit 0c0eb630-0c0ebe94 @fill 00 -extra=a=400 */
#include "ps2_object.h"
#include "ps2_stage.h"
struct Joint;
typedef struct CanonActor {
    unsigned char _l3p0[0x2];
    signed char kind; /* +0x02 */
    signed char slot; /* +0x03 */
    unsigned char _l3p1[0xC];
    struct CanonActor *owner;
    signed char phase_14; /* +0x14 */
    unsigned char _l3p2[0x6];
    signed char index_1b; /* +0x1B */
    unsigned char _l3p3[0xC];
    Vec3 position; /* +0x28 */
    unsigned char _l3p4[0x74];
    signed char visible; /* +0xA8 */
    unsigned char _l3p5[0x3];
    short flags; /* +0xAC */
    char pad_ae[0x1e];
    struct Joint *joint;
    char pad_d0[0x34c];
    unsigned char kind_41c; /* +0x41C */
    signed char mode_41d; /* +0x41D */
} CanonActor;
typedef ObjectHead CanonEffect;
typedef struct CanonMenu_Panel {
    unsigned char _l3p0[0x4];
    void (*tick)(CanonEffect *);
    unsigned char _l3p1[0x8];
    void *link;
    unsigned char _l3p2[0x14];
    Vec3 at40; /* +0x28 */
    unsigned char _l3p3[0x70];
    void *anchor;
    unsigned char flag; /* +0xA8 */
    unsigned char unk_a9; /* +0xA9 */
    unsigned char _l3p4[0x2];
    unsigned short flags; /* +0xAC */
    unsigned char _l3p5[0x6];
    float x; /* +0xB4 */
    float y; /* +0xB8 */
    float z; /* +0xBC */
} CanonMenu_Panel;
typedef struct Actor {
    char pad0;
    signed char group, kind;
    char pad3[18];
    signed char subphase, flag22, flag23;
    char pad18[1029];
    signed char state;
} Actor;
typedef struct Pose {
    float w, x, y, z;
} Pose;
typedef struct Joint {
    char pad00[6];
    unsigned short joint_flags;
    char pad08[12];
    Pose pose;
    char pad24[0x54];
    int angle[3];
    float scale, blend, fade;
} Joint;
typedef struct Object {
    char pad00;
    signed char index, variant;
    char pad03[0x12];
    signed char phase, subphase, mode;
    char pad18[4];
    short timer, direction, timer2, timer3;
    char pad24[0x10];
    int turn;
    char pad38[0x2c];
    Vec3 anchor;
    char pad70[0x54];
    Joint *joint[9];
    char pade8[0x46];
    unsigned short flags[1];
    char pad130[0x2ed];
    signed char state;
} Object;
typedef unsigned char u8;
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(void *, int, int);
extern void collision_body_config_set(void *, int, int, int, int, int, int, int);
extern void audio_send_indexed_command_pair(int, void *);
extern void item_animation_flags_clear(void *);
extern void *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(void *);
extern int rand(void);
Actor *stage_anchor_trio_assign_states();
int stage_anchor_trio_any_ready();
void stage_anchor_reset_ready_state();
void stage_anchor_wait_partners_state();
void stage_anchor_ready_pose_state();
void stage_anchor_fade_spawn_state();
void stage_anchor_trio_tick();
void stage_anchor_rise_effect_tick(CanonEffect *);
void stage_anchor_rise_effect_spawn(Object *);
extern StageControl stage_control;
extern Actor *stage_anchor_objects[];
extern signed char stage_control_subphase;
extern int common_model_bank;
extern const Vec3 stage_anchor_trio_positions[];
extern const Pose stage_anchor_trio_poses[];
Actor *stage_anchor_trio_assign_states(source, e, active)
Actor *source;
Actor *e;
int active;
{
    Actor *a;
    Actor *b;
    Actor *result;
    int sa;
    int sb;

    switch (e->kind) {
    case 0:
        a = stage_control.controllers[20];
        b = stage_control.controllers[21];
        break;
    case 1:
        a = stage_control.controllers[19];
        b = stage_control.controllers[21];
        break;
    case 2:
        a = stage_control.controllers[19];
        b = stage_control.controllers[20];
        break;
    }
    if (!active) {
        e->state = 2;
        sa = 2;
        sb = 2;
        result = a;
    } else {
        e->state = 5;
        e->group = source->group;
        e->subphase = e->flag22 = 0;
        e->flag23 = 1;
        if (rand() % 2) {
            sa = 5;
            sb = 1;
            result = a;
        } else {
            sa = 1;
            sb = 5;
            result = b;
        }
    }
    a->state = sa;
    b->state = sb;
    a->group = (b->group = source->group);
    a->subphase = a->flag22 = a->flag23 = b->subphase = b->flag22 = b->flag23 = 0;
    return result;
}
int stage_anchor_trio_any_ready()
{
    if (stage_anchor_objects[19]->state == 2 || stage_anchor_objects[20]->state == 2 ||
        stage_anchor_objects[21]->state == 2)
        return 1;
    return 0;
}
void stage_anchor_reset_ready_state(e) Actor *e;
{
    e->state = 2;
    e->subphase = 0;
    e->flag22 = 0;
}
void stage_anchor_wait_partners_state(Object *o)
{
    Actor *first, *second;
    switch (o->variant) {
    case 0:
        first = stage_control.controllers[20];
        second = stage_control.controllers[21];
        break;
    case 1:
        first = stage_control.controllers[19];
        second = stage_control.controllers[21];
        break;
    case 2:
        first = stage_control.controllers[19];
        second = stage_control.controllers[20];
        break;
    }
    switch (o->phase) {
    case 0:
        collision_body_config_set(o, 2, 20, 1, 1024, 0, 0, 95);
        ++o->phase;
        o->subphase = 0;
        /* fall through */
    case 1:
        switch (o->subphase) {
        case 0:
            ++o->subphase;
            o->timer2 = 20;
            /* fall through */
        case 1:
            o->joint[2]->pose.x += (stage_anchor_trio_poses[2].x - o->joint[2]->pose.x) / 10.0f;
            o->joint[2]->pose.y += (stage_anchor_trio_poses[2].y - o->joint[2]->pose.y) / 10.0f;
            o->joint[2]->pose.z += (stage_anchor_trio_poses[2].z - o->joint[2]->pose.z) / 10.0f;
            if (--o->timer2 <= 0) {
                ++o->subphase;
                o->timer2 = 60;
                o->joint[2]->pose = stage_anchor_trio_poses[2];
            }
            break;
        default:
            if (first->state == 2 && second->state == 2) {
                o->state = 2;
                o->phase = 0;
                o->subphase = 0;
            }
            break;
        }
        break;
    default:
        o->state = 2;
        o->phase = 0;
        o->subphase = 0;
        break;
    }
}
void stage_anchor_ready_pose_state(Object *o)
{
    switch (o->phase) {
    case 0:
        ++o->phase;
        o->subphase = 0;
        collision_body_config_set(o, 2, 5, 1, 1024, 0, 0, 95);
        o->timer2 = 20;
        /* fall through */
    case 1:
        if (--o->timer2 <= 0) {
            ++o->phase;
            o->timer2 = 120;
        }
        o->joint[2]->pose.x += (stage_anchor_trio_poses[0].x - o->joint[2]->pose.x) / 10.0f;
        o->joint[2]->pose.y += (stage_anchor_trio_poses[0].y - o->joint[2]->pose.y) / 10.0f;
        o->joint[2]->pose.z += (stage_anchor_trio_poses[0].z - o->joint[2]->pose.z) / 10.0f;
        break;
    case 2:
        break;
    default:
        o->state = 5;
        o->phase = 0;
        o->subphase = 0;
        break;
    }
}
void stage_anchor_fade_spawn_state(Object *o)
{
    switch (o->phase) {
    case 0:
        collision_body_config_set(o, 2, 20, 1, 1024, 0, 0, 95);
        o->flags[0] &= ~(1 << o->index);
        ++o->phase;
        o->subphase = 0;
        /* fall through */
    case 1:
        switch (o->subphase) {
        case 0:
            ++o->subphase;
            o->timer2 = 10;
            /* fall through */
        case 1:
            o->joint[2]->pose.x += (stage_anchor_trio_poses[1].x - o->joint[2]->pose.x) / 10.0f;
            o->joint[2]->pose.y += (stage_anchor_trio_poses[1].y - o->joint[2]->pose.y) / 10.0f;
            o->joint[2]->pose.z += (stage_anchor_trio_poses[1].z - o->joint[2]->pose.z) / 10.0f;
            if (--o->timer2 <= 0) {
                ++o->subphase;
                o->joint[2]->pose = stage_anchor_trio_poses[1];
                if (o->mode == 1)
                    audio_send_indexed_command_pair(79, (char *)o + 0x28);
                o->timer3 = 0;
            }
            break;
        case 2:
            o->joint[2]->fade -= 0.2f;
            if (!(o->joint[2]->fade > 0.0f)) {
                o->joint[2]->fade = 0.0f;
                ++o->subphase;
                o->timer2 = 30;
            }
            o->joint[2]->scale = o->joint[2]->fade;
            if (--o->timer3 <= 0) {
                o->timer3 = 5;
                stage_anchor_rise_effect_spawn(o);
            }
            break;
        case 3:
            if (--o->timer2 <= 0) {
                ++o->subphase;
                o->joint[2]->blend = 0.0f;
                o->joint[2]->scale = o->joint[2]->fade = 1.0f;
            }
            if (--o->timer3 <= 0) {
                o->timer3 = 5;
                stage_anchor_rise_effect_spawn(o);
            }
            break;
        case 4:
            o->joint[2]->blend += 0.2f;
            if (!(1.0f > o->joint[2]->blend)) {
                o->joint[2]->blend = 1.0f;
                ++o->subphase;
                o->timer2 = 10;
            }
            break;
        case 5:
            o->joint[2]->pose.x += (stage_anchor_trio_poses[0].x - o->joint[2]->pose.x) / 10.0f;
            o->joint[2]->pose.y += (stage_anchor_trio_poses[0].y - o->joint[2]->pose.y) / 10.0f;
            o->joint[2]->pose.z += (stage_anchor_trio_poses[0].z - o->joint[2]->pose.z) / 10.0f;
            if (--o->timer2 <= 0) {
                ++o->subphase;
                o->timer2 = 60;
                o->joint[2]->pose = stage_anchor_trio_poses[0];
            }
            break;
        default:
            ++o->phase;
            break;
        }
        break;
    default:
        o->state = 2;
        o->phase = 0;
        o->subphase = 0;
        break;
    }
}

void stage_anchor_trio_tick(CanonActor *p)
{
    int mode;
    switch (p->phase_14) {
    case 0:
        p->visible = 1;
        p->flags = 1;
        if (p->index_1b >= 0)
            p->owner = (CanonActor *)stage_anchor_objects[p->index_1b];
        p->position = stage_anchor_trio_positions[p->kind];
        p->slot = p->kind;
        p->kind_41c = 202;
        p->mode_41d = 2;
        item_animation_flags_clear(p);
        p->joint->joint_flags |= 528;
        p->joint->pose = stage_anchor_trio_poses[0];
        p->phase_14++;
        /* fall through */
    case 1:
        mode = stage_control_subphase;
        if (mode >= 13 && mode <= 14)
            goto destroy;
        if (p->kind == 2) {
            p->position = p->owner->position;
            p->position.y += 200.0f;
        }
        switch (p->mode_41d) {
        case 0:
            stage_anchor_reset_ready_state((Actor *)p);
            break;
        case 1:
            stage_anchor_wait_partners_state((Object *)p);
            break;
        case 2:
            stage_anchor_ready_pose_state((Object *)p);
            break;
        case 3:
        case 5:
            stage_anchor_fade_spawn_state((Object *)p);
            break;
        case 7:
            break;
        destroy:
            object_destroy_and_unlink(p);
            break;
        case 4:
        case 6:
        case 9:
        case 10:
        case 11:
            object_destroy_and_unlink(p);
            break;
        }
        break;
    }
}

void stage_anchor_rise_effect_tick(CanonEffect *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        /* fall through */
    case 1:
        e->position.y += 10.0f;
        if (!(e->position.y < 90.0f))
            e->phase++;
        e->color.x = e->color.y = e->color.z;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void stage_anchor_rise_effect_spawn(Object *parent)
{
    CanonMenu_Panel *effect;
    Object *saved;
    saved = parent;
    (void)&saved;
    if ((effect = object_create_with_initializer(
             5, 0, model_bank_get_part_count(243, common_model_bank))) != 0) {
        model_bank_bind_object_parts(effect, 243, common_model_bank);
        effect->flag = 1;
        effect->flags = 15;
        effect->unk_a9 = 33;
        effect->link = saved;
        effect->anchor = (void *)&saved->anchor;
        effect->tick = stage_anchor_rise_effect_tick;
        effect->at40.y = -165.0f;
        effect->x = effect->y = effect->z = 0.0f;
    }
}
