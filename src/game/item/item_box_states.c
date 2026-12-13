/* @unit 0c0cf4b0-0c0cf944 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_item.h"
#include "ps2_render.h"
#include "ps2_camera.h"
/* Item box: burst its two configured item drops, drop to the floor, pop open with its three lid parts
   spinning off, blink and retire; the box dispatcher and spawner. */
typedef ModelPart Model;
typedef struct Camera {
    char pad0[0x2ec];
    union {
        int full;
        unsigned short half;
    } angle;
    char pad2f0[760 - 0x2f0];
} Camera;
typedef struct ItemWait {
    signed char flag;
    char pad1[3];
    short timeout;
} ItemWait;
typedef struct Item {
    signed char active, owner;
    char pad2[2];
    void (*update)(struct Item *);
    char pad8[0x16 - 8];
    signed char sub, phase, kind1, count1, kind2, count2;
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    char pad34[4];
    int heading;
    char pad3c[0x4c - 0x3c];
    Vec3 velocity;
    char pad58[4];
    float gravity;
    char pad60[0xa8 - 0x60];
    signed char hidden, layer;
    char padaa[2];
    short kind;
    char padae[0xc4 - 0xae];
    Model *models[5];
    char padd8[0x12c - 0xd8];
    short glow2, glow3;
    char pad130[0x41c - 0x130];
    unsigned char type;
    signed char step;
    char pad41e[2];
    short life;
    char pad422[0x428 - 0x422];
    ItemWait wait;
} Item;
extern ItemInfo item_definitions[];
extern Vec3 item_box_part_offsets[];
extern Vec3 item_box_open_model_drifts[];
extern int effect_model_bank;
extern CameraSlot camera_slots[];
#define camera_slots ((Camera *)camera_slots) /* this unit's view */
extern Item *item_toss_spawn_reward(int, int, Vec3 *, int);
extern int item_apply_model_and_clear_masks(Item *, int);
extern int item_surface_contact_kind(Item *);
extern void item_enter_state(Item *, int, int);
extern void audio_play_default_positioned_effect(int, Vec3 *);
extern int item_check_floor_drop(Item *);
extern void item_box_reveal_contents(Item *);
extern void object_destroy_and_unlink(Item *);
extern int model_bank_get_part_count(int, int);
extern Item *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Item *, int, int);
extern void item_apply_type_scale(Item *);
void item_box_dispatch(Item *p);

void item_box_burst_drops(Item *p)
{
    int i;
    for (i = 0; i < p->count1; i++)
        item_toss_spawn_reward(p->kind1, 0, &p->position, 0);
    for (i = 0; i < p->count2; i++)
        item_toss_spawn_reward(p->kind2, 0, &p->position, 0);
}

void item_box_fall_state(Item *p)
{
    switch (p->sub) {
    case 0:
        item_apply_model_and_clear_masks(p, item_definitions[p->type].anim);
        p->velocity.y = 0.0f;
        p->gravity = -2.0f;
        p->timer = 120;
        p->sub++;
    case 1:
        if (item_surface_contact_kind(p))
            p->velocity.y = 0.0f;
        p->position.y += p->velocity.y;
        p->velocity.y += p->gravity;
        if (--p->timer <= 0)
            item_enter_state(p, 9, 0);
        break;
    }
}

void item_box_open_state(Item *p)
{
    int status, i;
    switch (p->phase) {
    case 0:
        item_apply_model_and_clear_masks(p, item_definitions[p->type].anim);
        p->glow2 = 0;
        p->velocity.y = 0.0f;
        p->gravity = -2.0f;
        p->phase++;
    case 1:
        if ((status = item_surface_contact_kind(p)) != 0) {
            if (status == 2) {
                item_enter_state(p, 3, p->owner);
                return;
            }
            p->velocity.y = 0.0f;
            p->gravity = -2.0f;
        }
        p->position.y += p->velocity.y;
        p->velocity.y += p->gravity;
        switch (p->sub) {
        case 0:
            p->timer = 0;
            p->velocity.y = item_box_open_model_drifts[1].y;
            audio_play_default_positioned_effect(36, &p->position);
            p->sub++;
        case 1:
            p->models[4]->rotation.x += 728;
            if (p->timer < 20) {
                for (i = 0; i < 3; i++) {
                    p->models[i]->position.x += item_box_open_model_drifts[i].x;
                    p->models[i]->position.y += p->velocity.y;
                    p->models[i]->position.z += item_box_open_model_drifts[i].z;
                }
                p->velocity.y += -0.4f;
            }
            if (++p->timer > 25) {
                item_box_burst_drops(p);
                p->timer = 0;
                p->sub++;
            }
            break;
        case 2:
            p->hidden = p->timer % 2;
            if (++p->timer >= 10)
                item_enter_state(p, 11, 0);
            break;
        }
        break;
    }
}

void item_box_dispatch(Item *p)
{
    item_check_floor_drop(p);
    switch (p->step) {
    case 0:
        item_box_fall_state(p);
        break;
    case 9:
        item_box_open_state(p);
        break;
    case 10:
        item_box_reveal_contents(p);
        break;
    case 11:
        object_destroy_and_unlink(p);
        break;
    }
}

void *item_box_spawn(Vec3 *pos, int a, int b, int c, int d)
{
    int n, i;
    Item *p;
    n = model_bank_get_part_count(10, effect_model_bank);
    if (n < 0)
        return 0;
    {
        if ((p = object_create_with_initializer(9, 0, n)) != 0) {
            model_bank_bind_object_parts(p, 10, effect_model_bank);
            p->owner = -1;
            p->update = item_box_dispatch;
            p->kind = 15;
            p->layer = 64;
            p->hidden = 1;
            p->step = 0;
            p->type = 194;
            item_apply_type_scale(p);
            item_apply_model_and_clear_masks(p, item_definitions[p->type].anim);
            p->glow3 = 0;
            p->glow2 = 0;
            p->life = item_definitions[194].life;
            p->position = *pos;
            p->kind1 = a;
            p->count1 = b;
            p->kind2 = c;
            p->count2 = d;
            for (i = 0; i < n; i++)
                if (i != 4)
                    p->models[i]->position = item_box_part_offsets[i];
            p->heading = (camera_slots[0].angle.half + 0x8000) & 0xffff;
            {
                ItemWait *w = &p->wait;
                w->flag = 0;
                w->timeout = 300;
            }
            return p;
        }
    }
    return 0;
}
