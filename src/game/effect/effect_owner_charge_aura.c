/* @unit 0c124f0c-0c1254e8 @fill 00 -extra=a=400 */
#include "ps2_stage_camera.h"
#include "ps2_math.h"
#include "ps2_render.h"
/* Owner aura effects: a pulsing orb held toward the owner's aim while the charge animation runs, three
   swelling rings, their staged fade-outs, and the spawner that picks callback, scale and model per kind. */
typedef ModelPart Model;
typedef struct Owner {
    signed char active, player;
    char pad2[0x28 - 2];
    Vec3 position;
    Vec3 turn;
    char pad40[0x3715 - 0x40];
    signed char action;
    char pad3716[0x378c - 0x3716];
    float reach;
    char pad3790[0x3818 - 0x3790];
    unsigned short anim;
} Owner;
typedef struct Aura {
    signed char active, player;
    char pad2[2];
    void (*update)(struct Aura *);
    char pad8[0x10 - 8];
    Owner *owner;
    signed char phase;
    char pad15[0x1c - 0x15];
    short timer, frame;
    char pad20[0x28 - 0x20];
    Vec3 position;
    Vec3 turn;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char hidden, layer;
    char padaa[2];
    short flags;
    char padae[0xb4 - 0xae];
    Vec3 fade;
    char padc0[4];
    Model *models[1];
} Aura;
extern PlayerAimTarget player_aim_targets[];
typedef struct {
    int handle[4];
} PlayerResourceTable;
extern PlayerResourceTable player_effect_model_banks;
extern void vector3_normalize_in_place(Vec3 *);
extern float math_sin_angle16(int);
extern void object_destroy_and_unlink(Aura *);
extern Aura *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
void effect_aura_ring_fast_tick(Aura *a);
void effect_aura_ring_medium_tick(Aura *a);
void effect_aura_ring_wide_tick(Aura *a);

void effect_aura_orb_charge_tick(Aura *a)
{
    Owner *owner = a->owner;
    Model *model;
    Vec3 offset;
    int angle;
    if (owner->action != 26 || owner->anim != 0x43d) {
        if (a->phase < 3)
            a->phase = 3;
    }
    a->frame++;
    switch (a->phase) {
    case 0:
        offset = player_aim_targets[owner->player].position;
        offset.x -= owner->position.x;
        offset.y -= owner->position.y;
        offset.z -= owner->position.z;
        vector3_normalize_in_place(&offset);
        {
            float stretch = 150.0f;
            a->position.x = (offset.x * owner->reach) * stretch + owner->position.x;
            a->position.z = (offset.z * owner->reach) * stretch + owner->position.z;
            a->position.y = (offset.y * owner->reach) * stretch + owner->position.y;
        }
        model = a->models[0];
        angle = (int)((float)(a->frame * 40) * 65536.0f / 360.0f);
        model->scale.x = 1.3f + 0.4f * math_sin_angle16(angle);
        model->scale.y = model->scale.z = model->scale.x;
        break;
    case 3:
        a->flags |= 0x200;
        a->fade.x = a->fade.y = a->fade.z = 1.0f;
        a->timer = 8;
        a->phase++;
    case 4:
        a->fade.x *= 0.8f;
        a->fade.y = a->fade.z = a->fade.x;
        if (--a->timer <= 0)
            object_destroy_and_unlink(a);
        break;
    }
}

void effect_aura_ring_fast_tick(Aura *a)
{
    a->scale.y = a->scale.z = (a->scale.x += 0.0352941193f);
    switch (a->phase) {
    case 0:
        if (a->scale.x > 1.1f) {
            a->flags |= 0x200;
            a->fade.x = a->fade.y = a->fade.z = 1.0f;
            a->timer = 8;
            a->phase++;
        }
        break;
    case 1:
        a->fade.x *= 0.8f;
        a->fade.y = a->fade.z = a->fade.x;
        if (--a->timer <= 0)
            object_destroy_and_unlink(a);
        break;
    }
}

void effect_aura_ring_medium_tick(Aura *a)
{
    a->scale.y = a->scale.z = (a->scale.x += 0.0240000002f);
    switch (a->phase) {
    case 0:
        if (a->scale.x > 1.10000002f) {
            a->flags |= 0x200;
            a->fade.x = a->fade.y = a->fade.z = 1.0f;
            a->timer = 8;
            a->phase++;
        }
        break;
    case 1:
        a->fade.x *= 0.8f;
        a->fade.y = a->fade.z = a->fade.x;
        if (--a->timer <= 0)
            object_destroy_and_unlink(a);
        break;
    }
}

void effect_aura_ring_wide_tick(Aura *a)
{
    a->scale.y = a->scale.z = (a->scale.x += 0.0233333334f);
    switch (a->phase) {
    case 0:
        if (a->scale.x > 1.2f) {
            a->flags |= 0x200;
            a->fade.x = a->fade.y = a->fade.z = 1.0f;
            a->timer = 8;
            a->phase++;
        }
        break;
    case 1:
        a->fade.x *= 0.8f;
        a->fade.y = a->fade.z = a->fade.x;
        if (--a->timer <= 0)
            object_destroy_and_unlink(a);
        break;
    }
}

void effect_owner_charge_aura_spawn(Owner *owner, signed char kind)
{
    Aura *a;
    Model *model;
    switch (kind) {
    case 0:
        if ((a = object_create_with_initializer(5, 0, 1)) == 0)
            break;
        a->player = owner->player;
        a->hidden = 1;
        a->flags = 15;
        a->layer = 33;
        a->update = effect_aura_orb_charge_tick;
        a->owner = owner;
        a->turn = owner->turn;
        a->position = owner->position;
        a->scale.x = a->scale.y = a->scale.z = 1.0f;
        a->timer = 0;
        model = a->models[0];
        model_bank_bind_single_part(model, 0, 10, player_effect_model_banks.handle[owner->player]);
        model->active = 1;
        model->flags = 49;
        model->scale.x = model->scale.y = model->scale.z = 1.5f;
        break;
    case 1:
        if ((a = object_create_with_initializer(5, 0, 1)) == 0)
            break;
        a->player = owner->player;
        a->hidden = 1;
        a->flags = 31;
        a->layer = 33;
        a->update = effect_aura_ring_fast_tick;
        a->owner = owner;
        a->turn = owner->turn;
        a->position = owner->position;
        a->scale.x = a->scale.y = a->scale.z = 0.7f;
        a->timer = 0;
        model = a->models[0];
        model_bank_bind_single_part(model, 1, 10, player_effect_model_banks.handle[owner->player]);
        model->active = 1;
        model->flags = 15;
        model->scale.x = model->scale.y = model->scale.z = 1.0f;
        break;
    case 2:
        if ((a = object_create_with_initializer(5, 0, 1)) == 0)
            break;
        a->player = owner->player;
        a->hidden = 1;
        a->flags = 31;
        a->layer = 33;
        a->update = effect_aura_ring_medium_tick;
        a->owner = owner;
        a->turn = owner->turn;
        a->position = owner->position;
        a->scale.x = a->scale.y = a->scale.z = 0.7f;
        a->timer = 0;
        model = a->models[0];
        model_bank_bind_single_part(model, 2, 10, player_effect_model_banks.handle[owner->player]);
        model->active = 1;
        model->flags = 15;
        model->scale.x = model->scale.y = model->scale.z = 1.0f;
        break;
    case 3:
        if ((a = object_create_with_initializer(5, 0, 1)) == 0)
            break;
        a->player = owner->player;
        a->hidden = 1;
        a->flags = 31;
        a->layer = 33;
        a->update = effect_aura_ring_wide_tick;
        a->owner = owner;
        a->turn = owner->turn;
        a->position = owner->position;
        a->scale.x = a->scale.y = a->scale.z = 0.6f;
        a->timer = 0;
        model = a->models[0];
        model_bank_bind_single_part(model, 3, 10, player_effect_model_banks.handle[owner->player]);
        model->active = 1;
        model->flags = 15;
        break;
    }
}
