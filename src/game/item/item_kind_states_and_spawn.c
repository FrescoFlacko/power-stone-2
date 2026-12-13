/* @unit 0c0c83dc-0c0c9db8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_item.h"
#include "ps2_actor.h"
extern void item_enter_state();
extern int item_apply_model_and_clear_masks();
extern void actor_remap_variant_animation();
extern int item_surface_contact_kind();
extern int item_check_floor_drop();
extern void item_apply_type_scale();
extern ItemInfo item_definitions[];
extern GamePlayer player_table[];
extern unsigned int game_frame_counter;
extern signed char item_definition_alt_anims[], item_definition_variant_anims[];

#define CanonActor CanonActor_s1
#define CanonEffect CanonEffect_s1
#define ItemKind ItemKind_s1
#define Angles Angles_s1
#define Animation Animation_s1
#define Player Player_s1
#define ItemModel ItemModel_s1
#define Item Item_s1
#define ItemSelector ItemSelector_s1
#define AutoS_FUN_0c0c89f0_player AutoS_FUN_0c0c89f0_player_s1
#define player_table ((Player *)player_table)
typedef struct CanonActor {
    unsigned char _l3p0[0x1];
    signed char player; /* +0x01 */
    unsigned char _l3p1[0x14];
    signed char phase_16; /* +0x16 */
    unsigned char _l3p2[0x11];
    Vec3 position; /* +0x28 */
    unsigned char _l3p3[0x18];
    Vec3 velocity; /* +0x4C */
    Vec3 acceleration; /* +0x58 */
    unsigned char _l3p4[0x40];
    unsigned int attachment; /* +0xA4 */
} CanonActor;
typedef struct CanonEffect {
    unsigned char _l3p0[0x1];
    signed char player; /* +0x01 */
    unsigned char _l3p1[0x32];
    unsigned int rotation_x; /* +0x34 */
    unsigned char _l3p2[0x3CC];
    int collision; /* +0x404 */
} CanonEffect;

#define B_from_5(p, o) (*(signed char *)((char *)(p) + (o)))

#define B_from_6(p, o) (*(unsigned char *)((unsigned int)(p) + (o)))

#define S(p, o) (*(signed char *)((unsigned int)(p) + (o)))

#define W(p, o) (*(short *)((unsigned int)(p) + (o)))

#define U(p, o) (*(unsigned short *)((unsigned int)(p) + (o)))

#define L(p, o) (*(unsigned int *)((unsigned int)(p) + (o)))

#define F(p, o) (*(float *)((unsigned int)(p) + (o)))

#define PLAYER(p) ((unsigned int)player_table + S(p, 1) * 0x3938)

/* CanonItem_ItemKind (canonical item header); only selectors used here. */
typedef struct {
    char pad0[14];
    signed char face14, face15;
    char pad16[3];
    signed char anim;
    char tail[0x34 - 20];
} ItemKind;

#define B_from_8(p, o) (*(signed char *)((p) + (o)))


float math_cos_angle16(int);

float math_sin_angle16(int);

void item_place_and_aim_launch(int);


void item_advance_timed_launch(int);

int audio_play_default_positioned_effect(int, int);

int actor_find_tagged_opponent_b(int);

int effect_spawn_silent_puff(int, int, int, float);

extern int item_animation_type_two_complete(void *);

extern int item_owner_grip_lost(void *);

void player_sfx_play(int, int);

int effect_spawn_spinning_scale(int, int);

extern void item_held_swing_states(int);

extern void item_alternate_impact_dispatch(int);

int item_animation_type_one_complete(int);


typedef Ang3 Angles;
typedef ModelBlend Animation;
typedef struct {
    char pad0;
    signed char group;
    char pad2[21];
    signed char mark23;
    char pad24[16];
    Vec3 position;
    Angles angles;
    char pad64[0x118 - 64];
    Animation *animation;
    char pad11c[0x134 - 0x11c];
    signed char anim_step;
    char pad135[0x3715 - 0x135];
    signed char action;
    char pad3716[0x3731 - 0x3716];
    signed char alternate_impact;
    char pad3732[0x376c - 0x3732];
    void *held;
    char pad3770[0x378c - 0x3770];
    float distance;
    char pad3790[0x3818 - 0x3790];
    unsigned short motion;
    char pad381a[0x3938 - 0x381a];
} Player;
typedef struct ItemModel {
    signed char active;
} ItemModel;
typedef struct {
    char pad0;
    signed char player;
    char pad2[19];
    signed char state, phase;
    char pad23[5];
    short timer;
    char pad30[4];
    short index;
    char pad36[4];
    Vec3 position;
    Angles angles;
    char pad64[12];
    Vec3 motion, acceleration;
    char pad100[64];
    void *parent;
    char pada8[0xc4 - 0xa8];
    struct ItemModel *models[16];
    char pad104[0x125 - 0x104];
    unsigned char cancel;
    char pad126[0x12a - 0x126];
    short membership;
    short exclude[2];
    char pad130;
    signed char pending;
    char pad132[722];
    int collided;
    char pad408[20];
    unsigned char kind;
    signed char variant;
    char pad41e;
    signed char owner_variant;
} Item;
typedef struct {
    signed char select;
    char pad[51];
} ItemSelector;
void item_launch_place_ahead(int item_address)
{
    Item *item = (Item *)item_address;
    Player *player = &player_table[item->player];
    item->parent = 0;
    item->position = player->position;
    item->position.x += 170.0f * (math_sin_angle16(player->angles.y) * player->distance);
    item->position.z += 170.0f * (math_cos_angle16(player->angles.y) * player->distance);
    item->position.y = player->position.y;
    item->angles = player->angles;
    item->motion.x = item->motion.z = item->motion.y = item->acceleration.x = item->acceleration.z =
        item->acceleration.y = 0.0f;
    item_enter_state((int)item, 9, item->player);
}

void item_spin_launch_states(int address)
{
    Item *item = (Item *)address;
    int result;
    switch (item->state) {
    case 0:
        item->parent = 0;
        item_place_and_aim_launch((int)item);
        item_apply_model_and_clear_masks((int)item, 79);
        actor_remap_variant_animation((int)item, 174);
        item->membership = ~(1 << item->player) & 15;
        item->index = 180;
        item->state++;
        break;
    case 1:
        if (item->collided || --item->index == 0) {
            result = item_surface_contact_kind((int)item);
            if (result == 2) {
                item_enter_state((int)item, 3, item->player);
                return;
            }
            item->angles.z = 0;
            item->motion.y = 0.0f;
            item->acceleration.y = -2.0f;
            item->state++;
        } else {
            item->angles.z += 0x71c;
            item_advance_timed_launch((int)item);
            return;
        }
        break;
    case 2:
        if ((result = item_surface_contact_kind((int)item)) != 0) {
            if (result == 2) {
                item_enter_state((int)item, 3, item->player);
            } else {
                item_enter_state((int)item, 9, item->player);
            }
            return;
        } else {
            item->position.y += item->motion.y;
            item->motion.y += item->acceleration.y;
        }
        break;
    }
}

void item_spin_launch_dispatch(int a4)
{
    if (((Item *)a4)->variant == 7) {
        item_launch_place_ahead(a4);
        return;
    }
    item_spin_launch_states(a4);
}

void item_kind_launch_setup(int address)
{
    Item *item = (Item *)address;
    item->parent = 0;
    item_place_and_aim_launch((int)item);
    item_apply_model_and_clear_masks((int)item, item_definition_alt_anims[item->kind * 52]);
    actor_remap_variant_animation((int)item, item_definition_variant_anims[item->kind * 52]);
    item->phase++;
}

void item_kind_launch_tick(int address)
{
    Item *item = (Item *)address;
    int opponent, hit;
    if ((opponent = actor_find_tagged_opponent_b((int)item)) != 0) {
        item->player = opponent - 1;
        item_enter_state((int)item, 9, item->player);
        return;
    }
    if (item->collided) {
        hit = item_surface_contact_kind((int)item);
        if (hit == 2) {
            item_enter_state((int)item, 3, item->player);
            return;
        } else {
            effect_spawn_silent_puff(-1, (int)&item->position, 3, 0.5f);
            audio_play_default_positioned_effect(209, (int)&item->position);
            item_enter_state((int)item, 11, item->player);
            return;
        }
    } else {
        item->angles.x += 910;
        item_advance_timed_launch((int)item);
    }
}

void item_kind_launch_dispatch(int addr)
{
    switch (((Item *)addr)->phase) {
    case 0:
        item_kind_launch_setup(addr);
        break;
    case 1:
        item_kind_launch_tick(addr);
        break;
    }
}

void item_held_model_swap_states(void *p)
{
    Item *item = p;
    Player *player = &player_table[item->player];
    if (!item->owner_variant) {
        switch (item->state) {
        case 0:
            item->timer = 0;
            item->state++;
        case 1:
            if (!(player->animation->frame < 7.0f) && item->timer == 0) {
                item_apply_model_and_clear_masks((int)item, item_definitions[item->kind].sound);
                actor_remap_variant_animation((int)item, item_definitions[item->kind].remap);
                item_animation_type_two_complete(item);
                item->timer++;
            }
            if (player->mark23) {
                item_apply_model_and_clear_masks((int)item, 65);
                actor_remap_variant_animation((int)item, item_definitions[item->kind].remap_alt);
                item->models[0]->active = 0;
                item->models[1]->active = 1;
                item->timer = 0;
                item->state++;
            }
            break;
        case 2:
            if (player->motion == 824)
                item->membership = 0;
            if (!(player->animation->frame < 12.0f) && item->timer == 0) {
                item->models[0]->active = 1;
                item->models[1]->active = 0;
                item->timer++;
            }
            break;
        }
    } else {
        switch (item->state) {
        case 0:
            item->timer = 0;
            item->state++;
        case 1:
            if (!(player->animation->frame < 17.0f) && item->timer == 0) {
                item_apply_model_and_clear_masks((int)item, item_definitions[item->kind].sound);
                actor_remap_variant_animation((int)item, item_definitions[item->kind].remap);
                item_animation_type_two_complete(item);
                item->timer++;
            }
            if (!(player->animation->frame < 22.0f) || player->mark23) {
                item_apply_model_and_clear_masks((int)item, 65);
                actor_remap_variant_animation((int)item, item_definitions[item->kind].remap_alt);
                item->models[0]->active = 0;
                item->models[1]->active = 1;
                item->timer = 0;
                item->state++;
            }
            break;
        case 2:
            if (player->motion == 826)
                item->membership = 0;
            if (player->motion == 826 && !(player->animation->frame < 7.0f) && !item->timer) {
                item->models[0]->active = 1;
                item->models[1]->active = 0;
                item->timer++;
            }
            break;
        }
    }
    if (player->action != 8) {
        item_enter_state((int)item, 5, item->player);
        return;
    }
    if (item_owner_grip_lost(item))
        item_enter_state((int)item, 6, item->player);
    else
        player->held = item;
}

typedef struct AutoS_FUN_0c0c89f0_player {
    unsigned char _p0[23];
    signed char f_17;
    unsigned char _p1[284];
    signed char f_134;
    unsigned char _p2[13792];
    signed char f_3715;
    unsigned char _p3[86];
    unsigned int f_376c;
} AutoS_FUN_0c0c89f0_player;

void item_held_spin_effect_states(int address)
{
    Item *item = (Item *)address;
    AutoS_FUN_0c0c89f0_player *player = (AutoS_FUN_0c0c89f0_player *)&player_table[item->player];
    switch (item->phase) {
    case 0:
        item_animation_type_two_complete(item);
        effect_spawn_spinning_scale((int)item, 0);
        player_sfx_play(S(player, 1), 35);
        item->phase++;
        break;
    case 1:
        break;
    }
    if (player->f_3715 != 8) {
        item_enter_state((int)item, 5, item->player);
        return;
    }
    if (item_owner_grip_lost(item))
        item_enter_state((int)item, 6, item->player);
    else
        player->f_376c = (unsigned int)item;
}

extern ItemSelector item_definition_alt_variant_anims[];

void item_held_anim_step_states(void *p)
{
    Item *item = p;
    Player *player = &player_table[item->player];
    signed char step;
    if (!item->owner_variant) {
        switch (item->state) {
        case 0:
            step = player->anim_step;
            if (step && step != 1 && !item->phase) {
                item_apply_model_and_clear_masks((int)item, item_definitions[item->kind].sound);
                actor_remap_variant_animation((int)item, 130);
                item_animation_type_two_complete(item);
                item->phase++;
            }
            if (player->mark23 == 1)
                item->state++;
            break;
        case 1:
            step = player->anim_step;
            if (step && step != 1 && item->phase == 1) {
                item_apply_model_and_clear_masks((int)item, item_definitions[item->kind].sound);
                actor_remap_variant_animation((int)item, 162);
                item_animation_type_two_complete(item);
                item->phase++;
            }
            if (player->mark23 == 2)
                item->state++;
            break;
        case 2:
            step = player->anim_step;
            if (step && step != 1) {
                item_apply_model_and_clear_masks((int)item, item_definitions[item->kind].sound);
                actor_remap_variant_animation((int)item, 163);
                item_animation_type_two_complete(item);
                item->state++;
            }
            break;
        case 3:
            if (!player->anim_step)
                item->cancel = 0;
            break;
        }
    } else {
        switch (item->state) {
        case 0:
            step = player->anim_step;
            if (step && step != 1) {
                item_apply_model_and_clear_masks((int)item, item_definitions[item->kind].sound);
                actor_remap_variant_animation((int)item,
                                              item_definition_alt_variant_anims[item->kind].select);
                item_animation_type_two_complete(item);
                item->state++;
            }
            break;
        case 1:
            if (!player->anim_step)
                item->cancel = 0;
            break;
        }
    }
    if (player->action != 8) {
        item_enter_state((int)item, 5, item->player);
        return;
    }
    if (item_owner_grip_lost(item))
        item_enter_state((int)item, 6, item->player);
    else
        player->held = item;
}

void item_held_impact_dispatch(int p)
{
    Player *player = &player_table[((Item *)p)->player];
    if (player->alternate_impact == 0)
        item_held_swing_states(p);
    else
        item_alternate_impact_dispatch(p);
}

extern void (*const item_floor_kind_handlers[])(Item *);

void item_floor_anim_kind_dispatch(void *address)
{
    Item *item = address;
    if (item_check_floor_drop((int)item) != 0)
        return;
    item_animation_type_one_complete((int)item);
    item_floor_kind_handlers[item->kind](item);
}

void item_floor_kind_dispatch(void *address)
{
    Item *item = address;
    if (item_check_floor_drop((int)item) != 0)
        return;
    item_floor_kind_handlers[item->kind](item);
}

#undef CanonActor
#undef CanonEffect
#undef ItemKind
#undef Angles
#undef Animation
#undef Player
#undef ItemModel
#undef Item
#undef ItemSelector
#undef AutoS_FUN_0c0c89f0_player
#undef B_from_5
#undef B_from_6
#undef S
#undef W
#undef U
#undef L
#undef F
#undef PLAYER
#undef B_from_8
#undef player_table
#undef item_definition_alt_anims
#undef item_definition_variant_anims
#undef item_definitions

#define Part Part_s2
#define Item Item_s2
typedef ModelPart Part;
typedef struct Item Item;
struct Item {
    signed char active, owner, kind;
    char pad3[18];
    signed char state, b22, b23;
    char pad24[4];
    short timer, w30;
    char pad32[8];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, acceleration;
    char pad100[0xa8 - 100];
    signed char visible;
    char pada9[0xc4 - 0xa9];
    Part *parts[5];
    char padd8[0x12a - 0xd8];
    short w12a;
    char pad12c[0x131 - 0x12c];
    signed char hit;
    char pad132[0x41c - 0x132];
    unsigned char type;
    char pad41d[0x426 - 0x41d];
    short idle;
};
#define ATTR_LAND (item_definition_alt_anims)
#define ATTR_SOUND (item_definition_variant_anims)
extern signed char actor_find_tagged_opponent(Item *);

void item_land_begin(Item *e)
{
    item_apply_model_and_clear_masks(e, ATTR_LAND[e->type * 52]);
    actor_remap_variant_animation(e, ATTR_SOUND[e->type * 52]);
    e->w12a = 15;
    e->rotation.z = 0;
    e->idle = 0;
    e->scale.x = e->scale.y = e->scale.z = 1.0f;
    e->parts[1]->active = 1;
    e->velocity.y = 0.0f;
    e->acceleration.y = -2.0f;
    e->state++;
}

void item_ground_settle_tick(Item *e)
{
    int hit;
    if ((hit = item_surface_contact_kind(e)) != 0) {
        if (hit == 2) {
            item_enter_state(e, 3, e->owner);
            return;
        }
        e->velocity.y = 0.0f;
        e->acceleration.y = -2.0f;
    }
    e->position.y += e->velocity.y;
    e->velocity.y += e->acceleration.y;
    if (e->hit || ++e->idle > 1200) {
        if ((e->owner = actor_find_tagged_opponent(e)) != 0) {
            e->owner--;
            e->w30 = e->timer = 0;
            e->w12a = 0;
            e->state++;
            return;
        }
        item_enter_state(e, 11, e->owner);
        return;
    }
    if (e->idle > 1080)
        e->visible = game_frame_counter & 1;
    switch (e->b22) {
    case 0:
        e->parts[2]->active = 1;
        e->parts[2]->flags |= 16;
        e->parts[2]->scale.x = e->parts[2]->scale.z = 1.0f;
        e->parts[2]->scale.y = 0.0f;
        e->parts[3]->active = 1;
        e->b22++;
    case 1:
        e->parts[2]->scale.y += 0.05f;
        if (!(e->parts[2]->scale.y < 1.0f)) {
            e->parts[2]->scale.y = 1.0f;
            e->parts[4]->active = 1;
            e->b22++;
        }
        break;
    case 2:
        e->parts[4]->rotation.y += 1456;
        break;
    }
}

#undef Part
#undef Item
#undef ATTR_LAND
#undef ATTR_SOUND
#undef item_definition_alt_anims
#undef item_definition_variant_anims
#undef game_frame_counter

#define Item Item_s3
#define Player Player_s3
#define player_table ((Player *)player_table)
typedef struct Item {
    signed char active, owner, kind;
    char pad3[18];
    signed char state;
    char pad22[6];
    short timer, wobble;
    char pad32[8];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
} Item;
typedef struct Player {
    char pad0[20];
    signed char state;
    char pad21[14137 - 21];
    signed char subtype;
    char pad14138[14648 - 14138];
} Player;
extern float math_sin_angle16(int);
extern void effect_spawn_byte_indexed_tilt_shot(int, Vec3 *, Vec3 *);

void item_held_wobble_pulse(Item *p)
{
    Player *owner = &player_table[p->owner];
    if (owner->state == 1 && owner->subtype == 34) {
        if (++p->timer > 60) {
            p->timer = 10;
            p->wobble = 20;
            p->state++;
        }
        if (p->timer > 30 && p->timer <= 36) {
            p->scale.x =
                1.0f + 0.35f * math_sin_angle16((int)((float)p->wobble * 65536.0f / 360.0f));
            p->scale.z = p->scale.x;
            p->wobble += 36;
        }
        return;
    }
    item_enter_state(p, 11, p->owner);
}

void item_wobble_shrink_out(Item *p)
{
    if (!p->timer) {
        if (--p->wobble <= 0) {
            item_enter_state(p, 11, p->owner);
            return;
        }
        p->scale.z = (p->scale.x *= 0.7f);
    } else
        p->timer--;
}

void item_overhead_effect_spawn(Item *p)
{
    Vec3 position;
    position = p->position;
    position.y += 400.0f;
    effect_spawn_byte_indexed_tilt_shot(p->owner, &position, &p->position);
}

#undef Item
#undef Player
#undef player_table

typedef ModelPart Part;
typedef Ang3s Spin;
typedef struct Item Item;
struct Item {
    char pad0;
    signed char player;
    char pad2[2];
    void (*callback)(Item *);
    char pad8[13];
    signed char state, pad22[5];
    signed char owner;
    short timer, wait;
    char pad32[8];
    Vec3 position;
    int angle_x, angle_y, angle_z;
    Vec3 scale, velocity, acceleration;
    char pad100[64];
    void *frame;
    signed char visible;
    signed char priority;
    signed char grounded;
    signed char layer;
    short flags;
    char padae[22];
    Part *parts[6];
    char padc8[0x12a - 0xdc];
    Spin spin;
    char pad130;
    signed char hit;
    char pad132[0x41c - 0x132];
    unsigned char type;
    signed char mode;
    char pad41e[2];
    short frames;
    char pad422[2];
    signed char variant;
    char pad425;
    short idle;
};
extern int aux_model_bank, common_model_bank, effect_model_bank;
extern int model_bank_get_part_count(int, int);
extern Item *object_create_with_initializer(int, int, int);
extern void model_bank_bind_object_parts(Item *, int, int);
extern void model_bank_bind_single_part(Part *, int, int, int);
extern void item_animation_flags_clear(Item *);
extern void item_assign_slot(Item *, int);
extern void item_reset_parts_visibility(Item *);
extern void particle_effect_spawn_by_kind(Item *, Vec3 *, int);
extern void effect_owner_marker_spawn(Item *, int);
extern void effect_owner_part_frames_spawn(Item *);
extern void item_dispatch_ballistic_drop(Item *);
extern void item_poll_drop_update_gate(Item *);
extern void item_dispatch_ground_motion(Item *);
extern void item_finish_ground_contact(Item *);
extern void item_attach_to_player_slot(Item *);
extern void item_held_variant_dispatch(Item *);
extern void item_recoil_arc_dispatch(Item *);
extern void item_release_slot_and_free(Item *);
typedef struct {
    char pad0[236];
    Part *part;
    char pad240[112];
    float charge;
    char pad356[14648 - 356];
} PlayerSlot;
typedef struct {
    char pad0[61];
    signed char phase;
    char pad62;
    signed char paused;
    char pad64[40];
    unsigned char ticks;
} MatchState;
#define player_table ((PlayerSlot *)player_table)
extern MatchState game_state;
extern signed char stage_layout_switching;
extern int actor_tick_press_counter(PlayerSlot *, short *);
extern void matrix_extract_translation_vec3(void *, Vec3 *);
extern void vec3_transform_point_with_matrix(Vec3 *, void *);
extern void item_effect_slot_start(PlayerSlot *, int);
extern void item_idle_flap_puff_tick(Item *);
extern void player_sfx_play(int, int);

void item_special_kind_state_dispatch(Item *p)
{
    PlayerSlot *pl = &player_table[p->player];
    Vec3 origin, offset;
    int kind;

    switch (p->type) {
    case 55:
        if (item_check_floor_drop(p))
            return;
        switch (p->state) {
        case 0:
            item_land_begin((void *)p);
            break;
        case 1:
            item_ground_settle_tick((void *)p);
            break;
        case 2:
            item_held_wobble_pulse((void *)p);
            break;
        case 3:
            item_wobble_shrink_out((void *)p);
            break;
        }
        break;
    case 73:
        switch (p->state) {
        case 0:
            p->position.x = 17.0f;
            p->position.y = -17.0f;
            p->position.z = 0.0f;
            p->angle_x = 0;
            p->angle_y = 16384;
            p->angle_z = 0;
            p->frame = player_table[p->player].part->transform;
            p->timer = 180;
            {
                Spin *s = &p->spin;
                s->x = 0;
                s->y = 0;
                s->z = 0;
            }
            p->wait = 30;
            p->state++;
        case 1:
            if (!actor_tick_press_counter(pl, &p->wait) || pl->charge <= 0.0f) {
                matrix_extract_translation_vec3(p->frame, &origin);
                offset = p->position;
                vec3_transform_point_with_matrix(&offset, p->frame);
                origin.x += offset.x;
                origin.y += offset.y;
                origin.z += offset.z;
                p->position = origin;
                item_enter_state(p, 6, p->player);
                return;
            } else {
                if (game_state.phase == 2 && --p->timer <= 0) {
                    matrix_extract_translation_vec3(p->frame, &origin);
                    offset = p->position;
                    vec3_transform_point_with_matrix(&offset, p->frame);
                    origin.x += offset.x;
                    origin.y += offset.y;
                    origin.z += offset.z;
                    p->position = origin;
                    effect_spawn_silent_puff(-1, (int)&p->position, 17, 0.5f);
                    audio_play_default_positioned_effect(209, (int)&p->position);
                    item_enter_state(p, 11, p->player);
                }
            }
            break;
        }
        break;
    case 36:
        item_effect_slot_start(pl, p->type);
        item_enter_state(p, 11, p->player);
        break;
    case 53:
        if (item_check_floor_drop(p))
            return;
        switch (p->state) {
        case 0:
            item_apply_model_and_clear_masks(p, item_definitions[p->type].sound);
            actor_remap_variant_animation(p, item_definitions[p->type].remap);
            p->spin.x = 15;
            p->idle = 0;
            p->timer = 0;
            p->angle_z = 0;
            p->scale.x = p->scale.y = p->scale.z = 1.3f;
            p->grounded = 1;
            p->layer = item_definitions[p->type].layer;
            p->velocity.y = 0.0f;
            p->acceleration.y = -2.0f;
            p->state++;
        case 1:
            item_idle_flap_puff_tick(p);
            if ((kind = item_surface_contact_kind(p)) != 0) {
                if (kind == 2) {
                    item_enter_state(p, 3, p->player);
                    return;
                }
                p->velocity.y = 0.0f;
                p->acceleration.y = -2.0f;
            }
            p->position.y += p->velocity.y;
            p->velocity.y += p->acceleration.y;
            if (p->hit || ++p->idle > 1200)
                item_enter_state(p, 11, p->player);
            if (p->idle > 1080)
                p->visible = game_state.ticks & 1;
            break;
        }
        break;
    case 114:
        if (item_check_floor_drop(p))
            return;
        switch (p->state) {
        case 0:
            item_apply_model_and_clear_masks(p, item_definitions[p->type].sound);
            actor_remap_variant_animation(p, item_definitions[p->type].remap);
            p->spin.x = 15;
            p->idle = 0;
            p->angle_z = 0;
            p->scale.x = p->scale.y = p->scale.z = 1.3f;
            p->grounded = 1;
            p->layer = item_definitions[p->type].layer;
            p->velocity.y = 0.0f;
            p->acceleration.y = -2.0f;
            p->state++;
        case 1:
            if ((kind = item_surface_contact_kind(p)) != 0) {
                if (kind == 2) {
                    item_enter_state(p, 3, p->player);
                    return;
                }
                p->velocity.y = 0.0f;
                p->acceleration.y = -2.0f;
            }
            p->position.y += p->velocity.y;
            p->velocity.y += p->acceleration.y;
            if (p->hit || ++p->idle > 1200)
                item_enter_state(p, 11, p->player);
            if (p->idle > 1080)
                p->visible = game_state.ticks & 1;
            break;
        }
        break;
    case 77:
        if (!game_state.paused && stage_layout_switching) {
            item_enter_state(p, 11, p->player);
            return;
        }
        switch (p->state) {
        case 0:
            effect_owner_marker_spawn(p, 2);
            item_apply_model_and_clear_masks(p, item_definitions[p->type].anim);
            p->timer = 0;
            p->state++;
            break;
        case 1:
            switch (p->timer) {
            case 120:
            case 140:
            case 160:
                item_overhead_effect_spawn((void *)p);
                player_sfx_play(p->player, 114);
                break;
            default:
                break;
            }
            if (++p->timer >= 170) {
                p->wait = 60;
                p->state++;
            }
            break;
        case 2:
            if (--p->wait <= 0) {
                item_enter_state(p, 11, p->player);
                return;
            }
            p->visible = p->wait % 2;
            break;
        }
        if ((kind = item_surface_contact_kind(p)) != 0) {
            if (kind == 2) {
                item_enter_state(p, 3, p->player);
                return;
            }
            p->velocity.y = 0.0f;
            p->acceleration.y = -2.0f;
        }
        p->position.y += p->velocity.y;
        p->velocity.y += p->acceleration.y;
        break;
    }
}
#undef player_table

#define Model Model_s4
#define Item Item_s4
#define Player Player_s4
#define ItemClass ItemClass_s4
#define player_table ((Player *)player_table)

typedef struct {
    char pad[124];
    int pitch;
} Model;
typedef struct {
    char pad0;
    signed char player;
    char pad2[19];
    signed char state, substate;
    char pad23[5];
    short timer;
    char pad30[14];
    float height;
    char pad48[4];
    int pitch;
    char pad56[24];
    float speed_y;
    char pad84[8];
    float gravity_y;
    char pad96[72];
    unsigned char visible;
    char pad169[27];
    Model *model;
    char pad200[98];
    short counter;
    char pad300[752];
    unsigned char kind;
} Item;
typedef struct {
    char pad[14648];
} Player;
typedef struct {
    char pad[19];
    signed char resource;
    char pad20[32];
} ItemClass;
extern void effect_spawn_helper(Player *, int);
extern void effect_spawn_timed_blink_launcher(Item *);
extern void object_player_follower_spawn(Player *, int);
extern void player_sfx_play(int, int);
extern void item_spawn_random_smoke_burst(Item *, int, int);
extern void effect_orbit_sparkles_spawn(Item *);

void item_box_reveal_contents(Item *p)
{
    int result;

    if (item_check_floor_drop(p))
        return;
    switch (p->state) {
    case 0:
        switch (p->kind) {
        case 79:
            effect_spawn_helper(&player_table[p->player], 0);
            item_enter_state(p, 11, p->player);
            return;
        case 80:
            effect_spawn_helper(&player_table[p->player], 1);
            item_enter_state(p, 11, p->player);
            return;
        case 81:
            effect_spawn_helper(&player_table[p->player], 2);
            item_enter_state(p, 11, p->player);
            return;
        case 76:
            p->speed_y = 0.0f;
            p->gravity_y = -2.0f;
            item_apply_model_and_clear_masks(p, item_definition_alt_anims[p->kind * 52]);
            p->counter = 0;
            item_apply_type_scale(p);
            p->state++;
            break;
        case 75:
            effect_spawn_timed_blink_launcher(p);
            item_enter_state(p, 11, p->player);
            return;
        case 82:
            object_player_follower_spawn(&player_table[p->player], 0);
            item_enter_state(p, 11, p->player);
            return;
        case 121:
            object_player_follower_spawn(&player_table[p->player], 1);
            item_enter_state(p, 11, p->player);
            return;
        case 64:
        case 65:
            player_sfx_play(p->player, 73);
            item_spawn_random_smoke_burst(p, 5, 80);
            item_enter_state(p, 11, p->player);
            return;
        case 100:
        case 115:
            item_apply_model_and_clear_masks(p, item_definition_alt_anims[p->kind * 52]);
            p->counter = 0;
            p->speed_y = 20.0f;
            p->gravity_y = -2.0f;
            p->state = 3;
            p->substate = 0;
            return;
        case 7:
        case 45:
            item_apply_model_and_clear_masks(p, 62);
            p->counter = 0;
            p->speed_y = 20.0f;
            p->gravity_y = -2.0f;
            p->state = 3;
            p->substate = 0;
            return;
        }
        return;
    case 1:
        if ((result = item_surface_contact_kind(p)) != 0) {
            if (result == 2) {
                item_enter_state(p, 3, p->player);
                return;
            }
            p->timer = 60;
            p->state++;
            return;
        }
        p->height += p->speed_y;
        p->speed_y += p->gravity_y;
        return;
    case 2:
        if (--p->timer <= 0) {
            effect_orbit_sparkles_spawn(p);
            player_sfx_play(p->player, 86);
            item_enter_state(p, 11, p->player);
            return;
        }
        p->model->pitch += 3641;
        return;
    case 3:
        switch (p->substate) {
        case 0:
            p->pitch += 1638;
            if (p->speed_y < 0.0f && (result = item_surface_contact_kind(p)) != 0) {
                if (result == 2) {
                    item_enter_state(p, 3, p->player);
                    break;
                }
                p->timer = 30;
                p->substate++;
                return;
            }
            p->height += p->speed_y;
            p->speed_y += p->gravity_y;
            break;
        case 1:
            p->visible = game_frame_counter & 1;
            if (--p->timer <= 0) {
                item_enter_state(p, 11, p->player);
                return;
            }
            return;
        }
        break;
    }
}

#undef Model
#undef Item
#undef Player
#undef ItemClass
#undef player_table
#undef item_definition_alt_anims
#undef game_frame_counter


void item_mode_dispatch(Item *p)
{
    switch (p->mode) {
    case 0:
        item_dispatch_ballistic_drop(p);
        break;
    case 1:
        item_poll_drop_update_gate(p);
        break;
    case 2:
        item_dispatch_ground_motion(p);
        break;
    case 3:
        item_finish_ground_contact(p);
        break;
    case 4:
        item_attach_to_player_slot(p);
        break;
    case 5:
        item_held_variant_dispatch(p);
        break;
    case 6:
        item_recoil_arc_dispatch(p);
        break;
    case 7:
        item_floor_anim_kind_dispatch((void *)p);
        break;
    case 8:
        item_floor_kind_dispatch((void *)p);
        break;
    case 9:
        item_special_kind_state_dispatch(p);
        break;
    case 10:
        item_box_reveal_contents((void *)p);
        break;
    case 11:
        item_release_slot_and_free(p);
        break;
    }
}


Item *item_spawn_by_category(int type, int variant, int owner, Vec3 *position, int slot)
{
    Item *p;
    int count;
    signed char model;
    switch (item_definitions[type].b02) {
    case 0:
        model = item_definitions[type].model;
        count = model_bank_get_part_count(model, aux_model_bank);
        if (count < 0)
            return 0;
        if ((p = object_create_with_initializer(9, 0, count)) == 0)
            return 0;
        model_bank_bind_object_parts(p, model, aux_model_bank);
        p->callback = item_mode_dispatch;
        p->flags = 31;
        p->priority = 64;
        item_apply_type_scale(p);
        p->mode = 0;
        p->type = type;
        p->variant = variant;
        p->owner = owner;
        {
            int sel = item_definitions[p->type].anim;
            item_apply_model_and_clear_masks(p, sel);
        }
        p->frames = item_definitions[type].life;
        item_animation_flags_clear(p);
        p->position = *position;
        item_assign_slot(p, slot);
        item_reset_parts_visibility(p);
        switch (p->type) {
        case 11:
            particle_effect_spawn_by_kind(p, &p->position, 8);
            break;
        case 35:
            particle_effect_spawn_by_kind(p, &p->position, 9);
            break;
        case 73:
            effect_owner_marker_spawn(p, 1);
            break;
        }
        return p;
    case 1:
        model = item_definitions[type].model;
        count = model_bank_get_part_count(model, common_model_bank);
        if (count < 0)
            break;
        if ((p = object_create_with_initializer(9, 0, count)) == 0)
            return 0;
        model_bank_bind_object_parts(p, model, common_model_bank);
        p->callback = item_mode_dispatch;
        p->flags = 15;
        p->priority = 64;
        item_apply_type_scale(p);
        p->mode = 0;
        p->type = type;
        p->variant = variant;
        item_apply_model_and_clear_masks(p, item_definitions[p->type].sound);
        p->frames = item_definitions[type].life;
        item_animation_flags_clear(p);
        p->position = *position;
        item_assign_slot(p, slot);
        item_reset_parts_visibility(p);
        return p;
    case 2:
        model = item_definitions[type].model;
        count = model_bank_get_part_count(model, effect_model_bank);
        if (count < 0)
            return 0;
        if ((p = object_create_with_initializer(9, 0, count)) == 0)
            return 0;
        model_bank_bind_object_parts(p, model, effect_model_bank);
        p->callback = item_mode_dispatch;
        p->flags = 15;
        p->priority = 64;
        item_apply_type_scale(p);
        p->mode = 0;
        p->type = type;
        p->variant = variant;
        item_apply_model_and_clear_masks(p, item_definitions[p->type].sound);
        p->frames = item_definitions[type].life;
        item_animation_flags_clear(p);
        p->position = *position;
        item_assign_slot(p, slot);
        item_reset_parts_visibility(p);
        return p;
    case 3:
        model = item_definitions[type].model;
        count = model_bank_get_part_count(model, aux_model_bank);
        if (count < 0)
            return 0;
        count = model_bank_get_part_count(39, effect_model_bank);
        if (count < 0)
            break;
        if ((p = object_create_with_initializer(9, 0, 6)) == 0)
            return 0;
        model_bank_bind_object_parts(p, model, aux_model_bank);
        model_bank_bind_single_part(p->parts[3], 2, model, aux_model_bank);
        p->parts[3]->anchor = p->parts[0]->transform;
        p->parts[3]->flags = 41;
        model_bank_bind_single_part(p->parts[4], 2, model, aux_model_bank);
        p->parts[4]->anchor = p->parts[0]->transform;
        p->parts[4]->flags = 41;
        model_bank_bind_single_part(p->parts[5], 0, 39, effect_model_bank);
        p->parts[5]->anchor = p->parts[0]->transform;
        p->parts[5]->flags = 41;
        p->parts[5]->position.y = 7.0f;
        p->parts[5]->position.z = 93.172f;
        p->callback = item_mode_dispatch;
        p->flags = 31;
        p->priority = 64;
        item_apply_type_scale(p);
        p->mode = 0;
        p->type = type;
        p->variant = variant;
        p->owner = owner;
        item_apply_model_and_clear_masks(p, item_definitions[p->type].anim);
        p->frames = item_definitions[type].life;
        item_animation_flags_clear(p);
        p->position = *position;
        item_assign_slot(p, slot);
        item_reset_parts_visibility(p);
        return p;
    case 4:
        model = item_definitions[type].model;
        count = model_bank_get_part_count(model, aux_model_bank);
        if (count < 0)
            return 0;
        if ((p = object_create_with_initializer(9, 0, 1)) == 0)
            return 0;
        model_bank_bind_single_part(p->parts[0], 0, model, aux_model_bank);
        p->callback = item_mode_dispatch;
        p->flags = 31;
        p->priority = 64;
        item_apply_type_scale(p);
        p->mode = 0;
        p->type = type;
        p->variant = variant;
        p->owner = owner;
        item_apply_model_and_clear_masks(p, item_definitions[p->type].anim);
        p->frames = item_definitions[type].life;
        item_animation_flags_clear(p);
        p->position = *position;
        item_assign_slot(p, slot);
        item_reset_parts_visibility(p);
        if (type == 69) {
            effect_owner_part_frames_spawn(p);
            return p;
        } else {
            return p;
        }
    case 5:
        model = item_definitions[type].model;
        count = model_bank_get_part_count(model, aux_model_bank);
        if (count < 0)
            return 0;
        if ((p = object_create_with_initializer(9, 0, 2)) == 0)
            return 0;
        model_bank_bind_single_part(p->parts[0], 0, model, aux_model_bank);
        model_bank_bind_single_part(p->parts[1], 0, model, aux_model_bank);
        p->callback = item_mode_dispatch;
        p->flags = 31;
        p->priority = 64;
        item_apply_type_scale(p);
        p->mode = 0;
        p->type = type;
        p->variant = variant;
        p->owner = owner;
        item_apply_model_and_clear_masks(p, item_definitions[p->type].anim);
        p->frames = item_definitions[type].life;
        item_animation_flags_clear(p);
        p->position = *position;
        item_assign_slot(p, slot);
        item_reset_parts_visibility(p);
        return p;
    }
    return 0;
}
