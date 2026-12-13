/* @unit 0c0c50ac-0c0c57e0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
#include "ps2_item.h"
typedef Vec3 Vector;
typedef Ang3 Rotation;
typedef struct {
    char pad0;
    signed char group;
    char pad2[20];
    signed char stance;
    signed char mark23;
    char pad24[10];
    short gate;
    char pad36[20];
    int angle;
    char pad60[0x131 - 60];
    signed char release;
    char pad132[2];
    signed char anim_step;
    char pad135[0x3715 - 0x135];
    signed char action;
    char pad3716[0x3721 - 0x3716];
    unsigned char anim;
    char pad3722[0x376c - 0x3722];
    ItemObject *held;
    char pad3770[0x3938 - 0x3770];
} Player;
typedef struct Actor {
    char pad0;
    signed char group;
    char pad2[14];
    void *parent;
    signed char phase, subphase;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vector position;
    Rotation rotation;
    char pad40[12];
    Vector velocity, acceleration;
    char pad64[68];
    signed char blink;
    char pad_a9[133];
    short flags;
    char pad130[748];
    unsigned char animation;
    char pad41d[3];
    short bounce;
    char pad422[3];
    signed char level;
    short counter;
} Actor;
typedef struct {
    signed char value;
    char rest[51];
} Attr;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern Attr item_definition_anims[];
int item_apply_model_and_clear_masks(void *, int);
void item_apply_type_scale(Actor *);
int rand(void);
float math_sin_angle16(int);
float math_cos_angle16(int);
void player_sfx_play(int, int);
int item_surface_contact_kind(Actor *);
void item_enter_state(void *, int, int);
void vector3_add_in_place(Vector *, Vector *);
int item_check_floor_drop(Actor *);
extern ItemInfo item_definitions[];
extern signed char item_definition_alt_anims[];
void actor_remap_variant_animation(void *, int);
int item_animation_type_two_complete(void *);
int item_owner_grip_lost(void *);
void item_recoil_arc_begin(Actor *e)
{
    Player *player = &player_table[e->group];
    e->subphase++;
    item_apply_model_and_clear_masks(e, item_definition_anims[e->animation].value);
    e->flags = -16;
    item_apply_type_scale(e);
    rand();
    e->velocity.x = -(math_sin_angle16(player->angle) * 5.0f);
    e->velocity.y = 10.0f;
    e->velocity.z = -(math_cos_angle16(player->angle) * 5.0f);
    e->acceleration.x = -e->velocity.x / 180.0f;
    e->acceleration.y = -2.0f;
    e->acceleration.z = -e->velocity.z / 180.0f;
    e->timer = 0;
    e->counter = 0;
    switch (e->animation) {
    case 34:
        e->parent = 0;
        break;
    case 13:
        player_sfx_play(e->group, 70);
        break;
    case 41:
        player_sfx_play(player->group, 98);
        break;
    case 69:
        e->rotation.x = e->rotation.y = e->rotation.z = 0;
        e->velocity.y = 20.0f;
        break;
    }
}

void item_recoil_arc_fall_tick(Actor *e)
{
    int hit;
    if (e->velocity.y < 0.0f && (hit = item_surface_contact_kind(e)) != 0) {
        if (e->bounce == 0) {
            e->subphase++;
            e->timer = 0;
            return;
        }
        if (++e->timer == 2) {
            if (e->level > 3) {
                e->subphase++;
                e->timer = 0;
                return;
            }
            item_enter_state(e, 2, e->group);
            return;
        }
        e->velocity.y *= -0.5f;
    }
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, &e->acceleration);
    if (e->animation != 69) {
        e->rotation.x += 182;
        e->rotation.y += 364;
        e->rotation.z += 546;
    }
}

void item_recoil_blink_expire(Actor *e)
{
    e->blink = e->timer % 2;
    if (++e->timer > 30)
        item_enter_state(e, 11, e->group);
}

void item_recoil_arc_dispatch(Actor *e)
{
    if (item_check_floor_drop(e))
        return;
    switch (e->subphase) {
    case 0:
        item_recoil_arc_begin(e);
        break;
    case 1:
        item_recoil_arc_fall_tick(e);
        break;
    case 2:
        item_recoil_blink_expire(e);
        break;
    }
}

void item_held_swing_states(ItemObject *p)
{
    Player *player = &player_table[p->head.player];
    int anim;
    switch (p->head.subphase) {
    case 0:
        if (!player->anim_step || player->anim_step == 1)
            break;
        item_apply_model_and_clear_masks(
            p, item_definition_alt_anims[p->item_kind * sizeof(ItemInfo)]);
        {
            ItemInfo *k = item_definitions;
            if (!p->variant)
                actor_remap_variant_animation(p, k[p->item_kind].remap);
            else
                actor_remap_variant_animation(p, k[p->item_kind].remap_alt);
        }
        item_animation_type_two_complete(p);
        switch (player->anim) {
        case 20:
        case 21:
            if (player->stance)
                p->head.subphase = 2;
            else
                p->head.subphase++;
            break;
        default:
            p->head.subphase++;
            break;
        }
        break;
    case 1:
        if (!player->anim_step)
            p->cancel = 0;
        break;
    case 2:
        if (player->release) {
            p->head.timer = 13;
            p->head.subphase++;
        }
        break;
    case 3:
        if (--p->head.timer > 0)
            break;
        switch (player->anim) {
        case 20:
            actor_remap_variant_animation(p, 168);
            break;
        default:
            actor_remap_variant_animation(p, 169);
            break;
        }
        p->head.subphase++;
        break;
    case 4:
        break;
    }
    if (player->action != 8) {
        item_enter_state(p, 5, p->head.player);
        return;
    }
    if (item_owner_grip_lost(p)) {
        item_enter_state(p, 6, p->head.player);
        return;
    }
    player->held = p;
}

void item_held_stance_pose_states(ItemObject *p)
{
    Player *player = &player_table[p->head.player];
    if ((p->item_kind == 43 || p->item_kind == 44) && player->stance) {
        switch (p->head.subphase) {
        case 0:
            if (!player->anim_step || player->anim_step == 1)
                break;
            item_apply_model_and_clear_masks(p, item_definitions[p->item_kind].sound);
            if (!p->variant)
                actor_remap_variant_animation(p, item_definitions[p->item_kind].remap);
            else
                actor_remap_variant_animation(p, item_definitions[p->item_kind].remap_alt);
            item_animation_type_two_complete(p);
            p->head.subphase++;
            break;
        case 1:
            if (!player->anim_step)
                p->cancel = 0;
            break;
        }
    } else {
        switch (p->head.subphase) {
        case 0:
            if (!player->anim_step || player->anim_step == 1)
                break;
            item_apply_model_and_clear_masks(p, item_definitions[p->item_kind].sound);
            if (!p->variant)
                actor_remap_variant_animation(p, item_definitions[p->item_kind].remap);
            else
                actor_remap_variant_animation(p, item_definitions[p->item_kind].remap_alt);
            item_animation_type_two_complete(p);
            p->head.subphase++;
            break;
        case 1:
            if (player->anim_step != 2) {
                p->cancel = 0;
                p->head.subphase++;
            }
            break;
        case 2:
            if (player->anim_step != 2)
                break;
            item_apply_model_and_clear_masks(p, item_definitions[p->item_kind].sound);
            if (!p->variant) {
                switch (p->item_kind) {
                case 22:
                    actor_remap_variant_animation(p, 44);
                    break;
                case 43:
                    actor_remap_variant_animation(p, 46);
                    break;
                case 44:
                    actor_remap_variant_animation(p, 47);
                    break;
                }
            } else
                actor_remap_variant_animation(p, item_definitions[p->item_kind].remap_alt);
            p->head.subphase++;
            break;
        case 3:
            if (!player->anim_step)
                p->cancel = 0;
            break;
        }
    }
    if (player->action != 8) {
        item_enter_state(p, 5, p->head.player);
        return;
    }
    if (item_owner_grip_lost(p)) {
        item_enter_state(p, 6, p->head.player);
        return;
    }
    player->held = p;
}

void item_held_carry_pose_states(ItemObject *p)
{
    Player *player = &player_table[p->head.player];
    switch (p->head.subphase) {
    case 0:
        if (!player->anim_step || player->anim_step == 1)
            break;
        item_apply_model_and_clear_masks(
            p, item_definition_alt_anims[p->item_kind * sizeof(ItemInfo)]);
        {
            ItemInfo *k = item_definitions;
            actor_remap_variant_animation(
                p, (!p->variant ? k[p->item_kind].remap : k[p->item_kind].remap_alt));
        }
        item_animation_type_two_complete(p);
        p->head.subphase++;
        break;
    case 1:
        if (!player->anim_step)
            p->cancel = 0;
        break;
    }
    player->held = p;
    if (player->action != 33)
        if (player->action != 8)
            item_enter_state(p, 5, p->head.player);
}
