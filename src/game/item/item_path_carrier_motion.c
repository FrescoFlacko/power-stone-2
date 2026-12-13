/* @unit 0c0d2124-0c0d2880 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    int frame;
    int flags;
    Vec3 pos;
} PathKey;
typedef struct {
    char pad[0x80];
    int angle;
} Part;
typedef struct {
    signed char mode, state;
    char pad2[10];
    short id;
    short timer;
} ItemLink;
typedef struct Item {
    char pad0;
    signed char slot;
    char pad2[2];
    void (*update)(struct Item *);
    char pad8[8];
    struct Item *child;
    signed char state, step, phase, first, second, path, key, flag;
    short timer, timer_a, timer_b, frame, id;
    char pad26[2];
    Vec3 pos;
    char pad34[4];
    int heading;
    char pad3c[4];
    Vec3 scale;
    Vec3 vel, acc;
    char pad64[0xa4 - 0x64];
    Vec3 *anchor;
    signed char busy, kind, shown, layer;
    short flags;
    char padae[0xc4 - 0xae];
    struct Item *owner;
    Part *parts[4];
    char padd8[0x41c - 0xd8];
    ItemLink link;
} Item;
typedef struct {
    int frames, target;
    float rate;
} ItemPose;
extern int rand(void);
extern void item_enter_state(Item *, int, int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern int math_atan2_angle16(float, float);
extern void object_destroy_and_unlink(Item *);
extern int round_is_active_stage_three(void);
extern Item *item_spawn_by_type(int, int, int, Vec3 *, int);
extern void item_spawn_owner_model_effect(Item *, int);
extern int model_bank_get_part_count(int, int);
extern Item *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Item *, int, int);
extern void collision_body_config_set(Item *, int, int, int, int, int, int, int);
extern int item_weighted_kinds[];
extern float item_weighted_kind_thresholds[];
extern ItemPose item_path_carrier_poses_a[], item_path_carrier_poses_b[];
extern PathKey *item_path_key_tables[];
extern PathKey item_path_carrier_keys[];
extern Vec3 item_path_carrier_origin;
extern signed char stage_area;
extern int common_model_bank;
#define POSES_A item_path_carrier_poses_a
#define POSES_B item_path_carrier_poses_b

int item_select_weighted_kind(void)
{
    float sample;
    float threshold;
    int i;
    int kind;

    threshold = ((float)(rand() % 1024) + 1.0f) / 1024.0f;
    for (i = 0; i < 5u; i++) {
        if (item_weighted_kind_thresholds[i] == 0.0f) {
            continue;
        }
        if (i > 0 && item_weighted_kind_thresholds[i] == item_weighted_kind_thresholds[i - 1]) {
            continue;
        }
        sample = item_weighted_kind_thresholds[i];
        kind = item_weighted_kinds[i];
        if (sample > threshold) {
            break;
        }
    }
    return kind;
}

void item_path_pose_set(Item *p, int mode);

void item_path_motion_tick(Item *p)
{
    ItemLink *link = &p->link;
    PathKey *table = item_path_key_tables[p->path];
    float inv, duration;
    int diff, angle;
    if (++p->frame >= table[p->key].frame) {
        if (p->key == 0) {
            p->pos = table[p->key].pos;
            p->acc.z = 0.0f;
            p->acc.y = 0.0f;
            p->acc.x = 0.0f;
            p->vel.z = 0.0f;
            p->vel.y = 0.0f;
            p->vel.x = 0.0f;
            link->timer = 60;
            item_path_pose_set(p, 0);
        }
        p->flag = table[p->key].flags & 4;
        p->key++;
        duration = (float)(table[p->key].frame - table[p->key - 1].frame);
        if (table[p->key].flags & 0x80) {
            p->busy = 0;
            p->step = 1;
            p->timer = 120;
            return;
        }
        if ((table[p->key].flags & 2) && p->child && link->id == p->child->id) {
            int state = p->child->link.state;
            if (state == 0 || state == 1) {
                p->child->pos = p->pos;
                item_enter_state(p->child, 2, 0);
                p->child = 0;
            }
        }
        if (table[p->key].flags & 1) {
            p->vel.x = (table[p->key].pos.x - p->pos.x) / duration;
            p->vel.y = (table[p->key].pos.y - p->pos.y) / duration;
            p->vel.z = (table[p->key].pos.z - p->pos.z) / duration;
            p->acc.x = 0.0f;
            p->acc.y = 0.0f;
            p->acc.z = 0.0f;
        } else {
            float d, v;
            inv = 1.0f / (duration * duration);
            d = table[p->key].pos.x - p->pos.x;
            v = p->vel.x;
            d -= duration * v;
            d *= inv;
            p->acc.x = d;
            d = table[p->key].pos.y - p->pos.y;
            v = p->vel.y;
            p->acc.y = (d - duration * v) * inv;
            d = table[p->key].pos.z - p->pos.z;
            v = p->vel.z;
            p->acc.z = (d - duration * v) * inv;
        }
    }
    vector3_add(&p->vel, &p->vel, &p->acc);
    vector3_add(&p->pos, &p->pos, &p->vel);
    angle = math_atan2_angle16(p->vel.x, p->vel.z);
    diff = (unsigned short)(angle - p->heading);
    if (diff > 0x8000)
        diff -= 0x10000;
    if (diff > 546)
        diff = 546;
    else if (diff < -546)
        diff = -546;
    p->heading += diff;
    --link->timer;
    if (link->timer <= 0) {
        if (p->phase) {
            item_path_pose_set(p, 0);
            link->timer = 150;
        } else {
            item_path_pose_set(p, 1);
            link->timer = 90;
        }
    }
}

void item_path_pose_set(Item *p, int mode)
{
    p->phase = mode;
    p->timer_a = 0;
    p->timer_b = 0;
    switch (mode) {
    case 1:
        p->first = 2;
        p->second = 3;
        break;
    case 0:
        p->first = 0;
        p->second = 0;
        break;
    }
}

void item_update_part_pose_angles(Item *p)
{
    Part *a, *b;
    ItemPose *first, *second;
    float delta;
    switch (p->phase) {
    case 0:
        a = p->parts[0];
        first = &POSES_A[p->first];
        delta = (float)(first->target - a->angle);
        delta *= first->rate;
        a->angle += (int)delta;
        p->parts[2]->angle = -a->angle;
        p->timer_a++;
        if (p->timer_a > first->frames) {
            p->timer_a = 0;
            p->first++;
            if (p->first >= 2)
                p->first = 0;
        }
        b = p->parts[1];
        second = &POSES_B[p->second];
        delta = (float)(second->target - b->angle);
        delta *= second->rate;
        b->angle += (int)delta;
        p->parts[3]->angle = -b->angle;
        p->timer_b++;
        if (p->timer_b > second->frames) {
            p->timer_b = 0;
            p->second++;
            if (p->second >= 3)
                p->second = 0;
        }
        break;
    case 1:
        a = p->parts[0];
        first = &POSES_A[p->first];
        delta = (float)(first->target - a->angle);
        delta *= first->rate;
        a->angle += (int)delta;
        p->parts[2]->angle = -a->angle;
        b = p->parts[1];
        second = &POSES_B[p->second];
        delta = (float)(second->target - b->angle);
        delta *= second->rate;
        b->angle += (int)delta;
        p->parts[3]->angle = -b->angle;
        break;
    }
}

void item_path_carrier_tick(Item *p)
{
    ItemLink *link = &p->link;
    Vec3 origin;
    int kind;
    origin = item_path_carrier_origin;
    if (stage_area != 0) {
        if (p->child != 0)
            item_enter_state(p->child, 11, 0);
        object_destroy_and_unlink(p);
        return;
    }
    switch (p->state) {
    case 0:
        p->state++;
        p->step = 0;
        p->phase = 0;
        p->busy = 1;
        p->timer = 120;
        p->timer_a = 0;
        p->shown = 1;
        p->layer = 2;
        p->key = 0;
        p->frame = 0;
        p->pos = item_path_carrier_keys[0].pos;
        p->flag = 0;
    case 1:
        switch (p->step) {
        case 0:
            p->busy = 0;
            if (!round_is_active_stage_three())
                return;
            p->step = 1;
            p->timer = 120;
        case 1:
            if (--p->timer > 0)
                break;
            item_path_pose_set(p, 1);
            p->busy = 1;
            p->step = 2;
            p->path = rand() % 4;
            p->key = 0;
            p->frame = 0;
            p->child = 0;
            kind = item_select_weighted_kind();
            if ((p->child = item_spawn_by_type(kind, 0, 3, &origin, -1)) != 0) {
                p->child->anchor = &p->owner->pos;
                link->id = p->child->id;
            }
            item_spawn_owner_model_effect(p, 0);
            p->flag = 0;
            break;
        case 2:
            item_path_motion_tick(p);
        }
        item_update_part_pose_angles(p);
    }
}

void *item_path_carrier_create(void)
{
    Item *p;
    if ((p = object_create_with_initializer(
             2, 0, model_bank_get_part_count(34, common_model_bank))) != 0) {
        model_bank_bind_object_parts(p, 34, common_model_bank);
        p->update = item_path_carrier_tick;
        p->slot = -1;
        p->flags = 15;
        p->kind = 33;
        p->scale.x = p->scale.y = p->scale.z = 1.0f;
        collision_body_config_set(p, 2, 12, 1, 256, 0, -1, 0);
        p->pos.x = 600.0f;
        p->pos.y = 300.0f;
        p->pos.z = -1200.0f;
        return p;
    }
    return 0;
}
