/* @unit 0c161da4-0c162348 @fill 00 -extra=a=400 */
#include "ps2_stage_camera.h"
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_render.h"
#include "ps2_actor.h"
#include "ps2_camera.h"
typedef ObjectPosition Model;
typedef ModelPart Part;
typedef struct Owner Owner;
struct Owner {
    char pad0;
    signed char id;
    char pad2[166];
    signed char visible;
    char pad169[3];
    unsigned short flags;
    char pad174[2];
    float alpha;
    char pad180[0x3714 - 180];
    signed char present, action;
    char pad3716[0x378c - 0x3716];
    float reach;
    char pad3790[0x38ac - 0x3790];
    unsigned char move;
    char pad38ad;
    short serial;
};
typedef struct {
    char pad0;
    signed char id, kind;
    char pad3[13];
    Owner *owner;
    signed char state;
    char pad21[7];
    short timer, frame;
    char pad32[4];
    short serial;
    char pad38[2];
    Vec3 position;
    char pad52[4];
    int spin;
    char pad60[108];
    signed char visible;
    char pad169[3];
    short flags;
    char pad174[6];
    float sx, sy, sz;
    char pad192[4];
    Part *parts[3];
} Obj;
extern CameraSlot camera_slots[];
extern PlayerAimTarget player_aim_targets[];
extern GamePlayer player_table[];
extern int effect_model_bank;
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void vector3_normalize_in_place(Vec3 *);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void object_destroy_and_unlink(Obj *);

void effect_owner_reach_trail_tick(Obj *o)
{
    Owner *owner;
    Part *child;
    Vec3 delta, point;
    int i, bone;
    switch (o->kind) {
    case 0:
        switch (o->state) {
        case 0:
            owner = o->owner;
            o->visible = owner->visible;
            if (owner->flags & 1024) {
                o->flags |= 512;
                o->sx = o->sy = o->sz = owner->alpha;
            } else {
                o->flags &= 0xfdff;
                o->sx = o->sy = o->sz = 1.0f;
            }
            if (--o->timer <= 0) {
                o->timer = 4;
                o->frame ^= 1;
            }
            for (i = 0; i < 3; ++i) {
                child = o->parts[i];
                model_bank_bind_single_part(child, o->frame, 69, effect_model_bank);
                switch (i) {
                case 0:
                    bone = 4;
                    break;
                case 1:
                    bone = 2;
                    break;
                case 2:
                    bone = 13;
                    break;
                }
                delta = player_aim_targets[owner->id].position;
                matrix_extract_origin_thunk(&((Model *)player_table[o->id].models[bone])->position,
                                            &point);
                delta.x -= point.x;
                delta.y -= point.y;
                delta.z -= point.z;
                vector3_normalize_in_place(&delta);
                child->position.x = point.x + delta.x * owner->reach * 100.0f;
                child->position.y = point.y + delta.y * owner->reach * 100.0f;
                child->position.z = point.z + delta.z * owner->reach * 100.0f;
            }
            if (owner->present && owner->move == 62 && owner->serial == o->serial)
                break;
            o->state++;
            break;
        case 1:
            object_destroy_and_unlink(o);
            break;
        }
        break;
    case 1:
        switch (o->state) {
        case 0:
            owner = o->owner;
            delta = camera_slots[owner->id].look[1];
            matrix_extract_origin_thunk(&((Model *)player_table[o->id].models[4])->position,
                                        &point);
            delta.x -= point.x;
            delta.y -= point.y;
            delta.z -= point.z;
            vector3_normalize_in_place(&delta);
            o->position.x = point.x + delta.x * owner->reach * 100.0f;
            o->position.z = point.z + delta.z * owner->reach * 100.0f;
            o->position.y = point.y + delta.y * owner->reach * 100.0f;
            if (--o->timer <= 0) {
                o->timer = 5;
                o->frame ^= 1;
            }
            child = o->parts[0];
            model_bank_bind_single_part(child, o->frame, 16, effect_model_bank);
            if (!(owner->present && owner->action == 17))
                o->state++;
            break;
        case 1:
            object_destroy_and_unlink(o);
            break;
        }
        break;
    case 2:
        switch (o->state) {
        case 0:
            owner = o->owner;
            delta = camera_slots[owner->id].look[1];
            matrix_extract_origin_thunk(&((Model *)player_table[o->id].models[4])->position,
                                        &o->position);
            o->position.y += 60.0f * owner->reach;
            o->spin += 3276;
            if (!(owner->present && owner->action == 17))
                o->state++;
            break;
        case 1:
            object_destroy_and_unlink(o);
            break;
        }
        break;
    }
}

typedef struct GModel {
    unsigned char active;
    char pad1[5];
    short flags;
    char pad8[12];
    float alpha, red, green, blue;
    char pad24[68];
    unsigned int phase;
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
} GModel;
typedef struct {
    GModel *models[3];
} ModelList;
typedef struct GObj GObj;
struct GObj {
    unsigned char active, player, kind;
    char pad3;
    void (*callback)(GObj *);
    char pad8[8];
    GObj *parent;
    char pad14[20];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    unsigned char enabled, layer;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    ModelList ml;
};
extern int model_bank_get_part_count(int, int);
extern GObj *object_create_with_initializer(int, int, int);

GObj *effect_owner_reach_trail_spawn(GObj *parent, int kind)
{
    int i, count;
    GObj *o;
    GModel *m;
    switch (kind) {
    case 0:
        if (!(o = object_create_with_initializer(5, 0, 3)))
            return 0;
        o->player = parent->player;
        o->callback = (void (*)(GObj *))effect_owner_reach_trail_tick;
        o->kind = kind;
        o->enabled = 1;
        o->flags = 15;
        o->layer = 33;
        o->parent = parent;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->position.x = o->position.y = o->position.z = 0.0f;
        o->rotation.z = o->rotation.y = o->rotation.x = 0;
        for (i = 0; i < 3; i++) {
            m = o->ml.models[i];
            model_bank_bind_single_part((Part *)m, 0, 69, effect_model_bank);
            m->active = 1;
            m->flags = 63;
            m->scale.x = m->scale.y = m->scale.z = 2.0f;
            m->phase = 0;
        }
        return o;
    case 1:
        count = model_bank_get_part_count(16, effect_model_bank);
        if (count < 0)
            break;
        if (!(o = object_create_with_initializer(5, 0, count)))
            return 0;
        o->player = parent->player;
        o->callback = (void (*)(GObj *))effect_owner_reach_trail_tick;
        o->kind = kind;
        o->enabled = 1;
        o->flags = 63;
        o->layer = 33;
        o->parent = parent;
        o->scale.x = o->scale.y = o->scale.z = 2.4f;
        o->position.x = o->position.y = o->position.z = 0.0f;
        o->rotation.z = o->rotation.y = o->rotation.x = 0;
        m = o->ml.models[0];
        model_bank_bind_single_part((Part *)m, 0, 16, effect_model_bank);
        m->active = 1;
        m->flags = 15;
        m->scale.x = m->scale.y = m->scale.z = 1.0f;
        return o;
    case 2:
        count = model_bank_get_part_count(15, effect_model_bank);
        if (count < 0)
            break;
        if (!(o = object_create_with_initializer(5, 0, count)))
            return 0;
        o->player = parent->player;
        o->callback = (void (*)(GObj *))effect_owner_reach_trail_tick;
        o->kind = kind;
        o->enabled = 1;
        o->flags = 15;
        o->layer = 33;
        o->parent = parent;
        o->scale.x = o->scale.y = o->scale.z = 1.2f;
        o->position.x = o->position.y = o->position.z = 0.0f;
        o->rotation.z = o->rotation.y = o->rotation.x = 0;
        m = o->ml.models[0];
        model_bank_bind_single_part((Part *)m, 0, 15, effect_model_bank);
        m->active = 1;
        m->flags = 15;
        m->scale.x = m->scale.y = m->scale.z = 1.0f;
        return o;
    }
    return 0;
}
