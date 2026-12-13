/* @unit 0c0e3ccc-0c0e46fc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_item.h"
typedef ModelBlend Part;
typedef struct Item Item;
struct Item {
    signed char active, owner, kind, variant;
    char pad4[16];
    signed char phase, state;
    char pad22[5];
    signed char slot;
    short timer;
    char pad30[10];
    Vec3 position;
    Ang3 rotation;
    char pad64[36];
    char transform[0xa4 - 100];
    char *link;
    signed char visible;
    char pada9[3];
    short flags;
    char padae[6];
    Vec3 color;
    char padc0[0xc4 - 0xc0];
    Part *parts[3];
    char padd0[0x12a - 0xd0];
    short w12a, w12c, w12e;
    signed char flash;
    char pad131;
    signed char hit_flag;
    char pad133[0x160 - 0x133];
    float recoil;
    char pad164[0x41c - 0x164];
    unsigned char type;
    signed char subtype;
    char pad41e[2];
    short delay;
};
typedef struct {
    char pad0[8];
    float recoil_a, recoil_b;
} Recoil;
extern float item_default_recoil;
#define item_default_recoil (*(Recoil *)&item_default_recoil) /* this unit's view */
extern ItemLifeColumn item_definition_values[];
extern ItemInfo item_definitions[];
typedef struct {
    char pad[100];
    int x;
} SlotObj;
extern SlotObj *stage_anchor_objects[];
extern char item_debris_definitions[];
extern void item_enter_state(void *, signed char, signed char);
extern int item_apply_model_and_clear_masks(void *, int);
extern void matrix_extract_translation_vec3(void *, Vec3 *);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void item_animation_flags_clear(Item *);
extern void object_destroy_and_unlink(Item *);
extern int rand(void);
extern void effect_puff_sequence_spawn_raised(Vec3 *);
extern void audio_play_positioned_effect(int, Vec3 *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void effect_spawn_stage_contact_trail(int, int, Vec3 *, Vec3 *);
extern void effect_particle_burst_spawn(int, Vec3 *);
extern void smoke_puff_spawn_rgb_scaled_accel(Vec3 *, float, float, float, float, float);

typedef struct HeldItem {
    signed char active, player, kind, variant;
    char pad4[17];
    signed char state;
    char pad22[18];
    Vec3 position;
    int pitch, yaw, roll;
    char pad64[238];
    unsigned short player_flags[1];
    char pad304[748];
    signed char held_kind;
} HeldItem;
typedef struct Player {
    char pad0[20];
    signed char state;
    char pad21[31];
    int pitch, yaw, roll;
    char pad64[14037];
    signed char action;
    char pad14102[11];
    signed char held_kind;
    char pad14114[23];
    signed char subtype;
    char pad14138[50];
    void *held_item;
    char pad14192[456];
} Player;
extern Player player_table[];

typedef ModelPart EffectPart;
typedef struct EffectObject {
    signed char tag, player, kind, variant;
    char pad4[17];
    signed char subphase;
    char pad22[8];
    short timer;
    char pad32[8];
    Vec3 position;
    int rotation_x, rotation_y, rotation_z;
    char pad64[36];
    char transform[96];
    EffectPart *part[3];
} EffectObject;
typedef struct {
    int kind, count;
    float size, speed, vertical_speed;
    char pad14[24];
    Vec3 offset[2];
} DebrisDefinition;

void item_owner_hold_link_tick(HeldItem *p);
void item_owner_hold_motion_tick(HeldItem *p);

void item_hit_flash_tick(Item *e)
{
    Recoil *r;
    if (e->hit_flag) {
        e->flash = 10;
        e->hit_flag = 0;
    }
    if (e->flash) {
        e->color.y = e->color.z = 0.3f;
        e->flash--;
    } else {
        e->color.x = e->color.y = e->color.z = 1.0f;
    }
    if (!(e->recoil > 0.0f)) {
        r = &item_default_recoil;
        if (e->variant == 2) {
            e->recoil = r->recoil_a;
            e->delay = 0;
            item_enter_state(e, 1, e->owner);
        } else {
            e->recoil = r->recoil_b;
            e->delay = item_definition_values[e->type].life;
            item_enter_state(e, 10, e->owner);
            e->parts[1]->frame = 1.0f;
        }
        e->parts[2]->frame = 1.0f;
    }
}

void item_hit_recover_tick(Item *e)
{
    switch (e->state) {
    case 0:
        if (--e->timer <= 0)
            e->state++;
        break;
    case 1:
        if (e->variant == 3)
            item_enter_state(e, 2, e->owner);
        else
            item_enter_state(e, 1, e->owner);
        break;
    }
}

void item_hit_spin_recovery_tick(Item *e)
{
    Vec3 v;
    switch (e->state) {
    case 0:
        item_apply_model_and_clear_masks(e, 21);
        if (e->variant == 3) {
            e->state = 4;
            e->visible = 0;
            break;
        }
        if (e->delay > 0)
            e->state = 1;
        else
            e->state = 2;
        matrix_extract_translation_vec3(e->transform, &v);
        audio_send_indexed_command_pair(71, &e->position);
        audio_send_indexed_command_pair(72, &v);
        break;
    case 1:
        if (e->rotation.x < 910 && e->rotation.x > -910) {
            e->rotation.x = 0;
            item_enter_state(e, 2, e->owner);
        } else {
            e->rotation.x = (unsigned short)(e->rotation.x + 546);
        }
        return;
    case 2:
        if (e->rotation.x < 0x838e && e->rotation.x > 31857) {
            e->rotation.x = 0x8000;
            e->state++;
            e->timer = 300;
            return;
        }
        e->rotation.x = (unsigned short)(e->rotation.x + 546);
        break;
    case 3:
        if (--e->timer <= 0) {
            e->delay = item_definitions[e->type].life;
            e->state = 0;
        }
        break;
    case 4:
        e->timer = 480;
        e->state++;
    case 5:
        if (--e->timer <= 0) {
            e->timer = 120;
            e->state++;
        }
        break;
    case 6:
        e->visible = (e->timer & 4) >> 2;
        if (--e->timer <= 0) {
            e->visible = 1;
            e->delay = item_definitions[e->type].life;
            item_enter_state(e, 2, e->owner);
        }
        break;
    }
}

void item_hit_variant_recovery_tick(Item *e)
{
    switch (e->state) {
    case 0:
        item_enter_state(e, 2, e->owner);
        item_apply_model_and_clear_masks(e, e->variant == 2 ? 22 : 26);
        if (e->variant == 2)
            audio_send_indexed_command_pair(71, &e->position);
        e->state++;
        break;
    case 1:
        if (e->variant == 2 && e->delay <= 0)
            item_enter_state(e, 1, e->owner);
        break;
    }
}

void item_owner_hold_link_tick(HeldItem *p)
{
    Player *owner = &player_table[p->player];
    if (((owner->held_kind == p->held_kind) && (owner->action == 18)) == 0)
        item_enter_state(p, 2, p->player);
    else
        owner->held_item = p;
}

void item_owner_hold_motion_tick(HeldItem *p)
{
    Player *owner = &player_table[p->player];
    if (owner->held_kind != p->held_kind || owner->action != 18) {
        item_enter_state(p, 2, p->player);
        return;
    }
    {
        switch (p->state) {
        case 0:
            if (p->variant == 2)
                audio_send_indexed_command_pair(71, &p->position);
            item_enter_state(p, 5, p->player);
            item_apply_model_and_clear_masks(p, p->variant == 2 ? 22 : 26);
            /* SHC uses SHAD for this signed owner shift. */
            p->player_flags[0] &= ~(1 << p->player);
            p->state++;
            break;
        case 1:
            p->yaw = owner->yaw;
            break;
        }
        owner->held_item = p;
    }
}

void item_debris_burst_and_scale_tick(EffectObject *e)
{
    Player *player = &player_table[e->player];
    DebrisDefinition *table = (DebrisDefinition *)(item_debris_definitions + (e->variant - 2) * 68);
    EffectPart *child;
    Vec3 *offset;
    Vec3 center, velocity, pos;
    float sine, cosine;
    int i;
    e->rotation_y = player->yaw;
    switch (e->subphase) {
    case 0:
        matrix_extract_translation_vec3(e->transform, &center);
        sine = math_cos_angle16(e->rotation_y);
        cosine = math_sin_angle16(e->rotation_y);
        i = 0;
        for (; i < table->count; i++) {
            offset = &table->offset[i];
            pos.x = center.x + sine * offset->x + cosine * offset->z;
            pos.z = center.z - offset->x * cosine + sine * offset->z;
            pos.y = center.y + offset->y;
            velocity.z = sine * table->speed;
            velocity.x = cosine * table->speed;
            velocity.y = table->vertical_speed;
            effect_spawn_stage_contact_trail(e->player, table->kind, &pos, &velocity);
            offset = &table->offset[i];
            pos.x = center.x + sine * offset->x + cosine * offset->z;
            pos.z = center.z - offset->x * cosine + sine * offset->z;
            pos.y = center.y + offset->y;
            if (table->kind == 0) {
                effect_particle_burst_spawn(0, &pos);
                e->part[2]->flags |= 16;
                e->part[2]->scale.z = 0.5f;
            } else {
                smoke_puff_spawn_rgb_scaled_accel(&pos, 0.1f, 0.1f, 0.1f, table->size, 4.0f);
                e->part[0]->flags |= 16;
                e->part[1]->flags |= 16;
                e->part[2]->flags |= 16;
                e->part[1]->scale.z = e->part[2]->scale.z = 0.5f;
                e->part[0]->scale.z = 0.8f;
                e->timer = 10;
                matrix_extract_translation_vec3(e->transform, &pos);
                audio_send_indexed_command_pair(69, &pos);
            }
        }
        e->subphase++;
        break;
    case 1:
        if (table->kind == 0) {
            e->part[2]->scale.z += 0.1f;
            if (1.0f > e->part[2]->scale.z)
                break;
            e->part[2]->flags &= 0xffef;
            e->part[2]->scale.z = 1.0f;
        } else {
            if (e->timer != 0) {
                e->timer--;
                if (e->timer) {
                    child = e->part[0];
                    child->scale.z = -child->scale.z + 2.0f;
                } else
                    e->part[0]->scale.z = 1.0f;
            }
            e->part[2]->scale.z += 0.02f;
            e->part[1]->scale.z = e->part[2]->scale.z;
            if (e->part[2]->scale.z >= 1.0f) {
                e->part[1]->scale.z = e->part[2]->scale.z = 1.0f;
                e->part[0]->flags &= 0xffef;
                e->part[1]->flags &= 0xffef;
                e->part[2]->flags &= 0xffef;
                item_enter_state(e, 5, e->player);
            }
            break;
        }
        item_enter_state(e, 5, e->player);
        break;
    }
    player->held_item = e;
}

void item_expiry_smoke_countdown_tick(Item *e)
{
    Vec3 position;
    switch (e->state) {
    case 0:
        e->w12a = 0;
        e->w12c = 0;
        e->w12e = 0;
        if (e->variant == 2) {
            audio_send_indexed_command_pair(71, &e->position);
            e->timer = 20;
        } else
            e->timer = 60;
        e->state++;
        /* fall through */
    case 1:
        if (!(e->timer & 7)) {
            matrix_extract_translation_vec3(e->transform, &position);
            position.x += (float)(rand() % 32 - 16) * 4.0f;
            position.z += (float)(rand() % 32 - 16) * 4.0f;
            position.y += (float)(rand() % 32 - 16) * 1.0f - 100.0f;
            effect_puff_sequence_spawn_raised(&position);
        }
        if (e->timer == 10)
            e->visible = 0;
        if (e->variant != 2) {
            if (e->timer == 10 || e->timer == 20 || e->timer == 50 || e->timer == 60) {
                matrix_extract_translation_vec3(e->transform, &position);
                audio_play_positioned_effect(208, &position);
            }
        }
        if (--e->timer <= 0)
            item_enter_state(e, 1, e->owner);
        break;
    }
}

void item_special_state_dispatch(Item *e)
{
    Recoil *r;
    switch (e->phase) {
    case 0:
        e->visible = 1;
        e->link = (char *)&stage_anchor_objects[e->slot]->x;
        e->flags |= 0x200;
        e->color.x = e->color.y = e->color.z = 1.0f;
        e->variant = e->kind;
        e->type = 196;
        item_enter_state(e, 0, e->owner);
        item_apply_model_and_clear_masks(e, e->variant == 2 ? 21 : 26);
        item_animation_flags_clear(e);
        e->delay = item_definition_values[e->type].life;
        r = &item_default_recoil;
        e->recoil = e->variant == 2 ? r->recoil_a : r->recoil_b;
        if (e->variant == 2)
            e->rotation.x = 0x8000;
        e->timer = 480;
        e->phase++;
        /* fall through */
    case 1:
        if (!stage_anchor_objects[e->slot]) {
            object_destroy_and_unlink(e);
            break;
        }
        item_hit_flash_tick(e);
        switch (e->subtype) {
        case 0:
            item_hit_recover_tick(e);
            break;
        case 1:
            item_hit_spin_recovery_tick(e);
            break;
        case 2:
            item_hit_variant_recovery_tick(e);
            break;
        case 4:
            item_owner_hold_link_tick((HeldItem *)e);
            break;
        case 5:
            item_owner_hold_motion_tick((HeldItem *)e);
            break;
        case 7:
            item_debris_burst_and_scale_tick((EffectObject *)e);
            break;
        case 3:
        case 6:
        case 9:
        case 10:
            item_expiry_smoke_countdown_tick(e);
            break;
        case 11:
            if (e->variant == 2)
                audio_send_indexed_command_pair(71, &e->position);
            object_destroy_and_unlink(e);
            break;
        }
        break;
    }
}
