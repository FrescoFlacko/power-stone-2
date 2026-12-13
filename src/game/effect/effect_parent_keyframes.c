/* @unit 0c12360c-0c12380c @fill 00 */
#include "ps2_effect_tables.h"
#include "ps2_math.h"
#include "ps2_render.h"
/* Owner-state envelope: follow the owner above its head and scale through keyframes, then fade out when the action ends. */
typedef ModelPart Model;
typedef struct Object Object;
struct Object {
    signed char active, id, kind;
    char pad3[13];
    Object *owner;
    signed char phase, sub;
    char pad16[6];
    short timer, key;
    char pad20[8];
    Vec3 position;
    int pitch, heading;
    char pad3c[0xc4 - 0x3c];
    Model *model;
    char padc8[0x3715 - 0xc8];
    signed char state;
    char pad3716[0x375a - 0x3716];
    signed char move;
};
extern EffectScaleKey effect_parent_keys_kind0[], effect_parent_keys_kind1[],
    effect_parent_keys_kind2[];
extern void object_destroy_and_unlink(Object *);

void effect_parent_keyframe_tick(Object *e)
{
    /* The heading step also remains the key address when no kind matches. */
    int key_address = 3640;
    Model *part;
    float distance;
    switch (e->sub) {
    case 0:
        if (e->timer > 180) {
            e->sub++;
            break;
        }
        if (e->owner->state != 26) {
            e->sub++;
            break;
        } else if (e->owner->move == 1) {
            goto follow;
        } else if (e->owner->move != 4) {
            e->sub++;
            break;
        }
    follow:
        if (e->owner->sub > 2) {
            e->sub++;
            break;
        }
        e->position = e->owner->position;
        e->position.y += 250.0f;
        e->heading += key_address;
        switch (e->kind) {
        case 0:
            key_address = (int)&effect_parent_keys_kind0[e->key];
            break;
        case 1:
            key_address = (int)&effect_parent_keys_kind1[e->key];
            break;
        case 2:
            key_address = (int)&effect_parent_keys_kind2[e->key];
            break;
        }
        if (e->timer >= ((EffectScaleKey *)key_address)->frame) {
            key_address += sizeof(EffectScaleKey);
            e->key++;
        }
        if (((EffectScaleKey *)key_address)->frame != 999) {
            part = e->model;
            distance = (float)((EffectScaleKey *)key_address)->frame - (float)e->timer;
            if (distance) {
                part->scale.x += (((EffectScaleKey *)key_address)->scale.x - part->scale.x) /
                                 (float)(((EffectScaleKey *)key_address)->frame - e->timer);
                part->scale.y += (((EffectScaleKey *)key_address)->scale.y - part->scale.y) /
                                 (float)(((EffectScaleKey *)key_address)->frame - e->timer);
                part->scale.z += (((EffectScaleKey *)key_address)->scale.z - part->scale.z) /
                                 (float)(((EffectScaleKey *)key_address)->frame - e->timer);
            } else {
                part->scale.x += ((EffectScaleKey *)key_address)->scale.x;
                part->scale.y += ((EffectScaleKey *)key_address)->scale.y;
                part->scale.z += ((EffectScaleKey *)key_address)->scale.z;
            }
        }
        e->timer++;
        break;
    case 1:
        e->heading += key_address;
        part = e->model;
        part->red -= 0.05f;
        part->green = part->blue = part->red;
        if (!(part->red > 0.0f))
            e->sub++;
        break;
    case 2:
        object_destroy_and_unlink(e);
        break;
    }
}
