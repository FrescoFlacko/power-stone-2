/* @unit 0c0c4ce4-0c0c50ac @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_item.h"
#include "ps2_actor.h"
typedef Ang3s Angles;
typedef struct {
    signed char active;
    char pad1[0x8b];
    float height;
} PlayerModel;
typedef struct {
    unsigned char active;
    char pad1[0x77];
    unsigned int rotation_y, rotation_z;
} ItemModel;
typedef struct Item {
    signed char active, player;
    char pad02[0x13];
    signed char state;
    char pad16[6];
    short timer, frame;
    char pad20[8];
    Vec3 position;
    char pad34[0x18];
    Vec3 velocity;
    char pad58[0xc];
    float matrix[16];
    char padA4[0x10];
    Vec3 color;
    int model_count;
    ItemModel *models[16];
    char pad104[0x26];
    Angles angles;
    char pad130[0x2ec];
    unsigned char kind;
} Item;
typedef struct {
    char pad0;
    signed char group;
    char pad02[0x26];
    Vec3 position;
    char pad34[0xe4];
    PlayerModel *model;
    char pad11c[0x35f9];
    signed char action;
    char pad3716[0x56];
    Item *held_item;
    char pad3770[0xa8];
    unsigned short anim;
    char pad381a[0x20];
    short span_a, span_b;
    char pad383e[0xfa];
} Player;
typedef ItemAttr Attr;

#define SPAN_A ((int)&((Player *)0)->span_a)
#define SPAN_B ((int)&((Player *)0)->span_b)

extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern Attr item_definition_anims[];
extern unsigned int game_frame_counter;
extern int item_apply_model_and_clear_masks(Item *, int);
extern void item_apply_type_scale(Item *);
extern void item_update_owner_attachment(Item *);
extern void item_player_scaled_actor_spawn(void *, int);
extern void matrix_load_scalar_bank(void *);
extern void matrix_transform_point_xyz(Vec3 *, Vec3 *);
extern void smoke_puff_spawn_rgb_single(Vec3 *, float, float, float, float);
extern void player_sfx_play(int, int);
extern float math_cos_angle16(int);
extern int rand(void);
extern int item_check_floor_drop(Item *);
extern int item_animation_type_one_complete(Item *);
extern int item_not_held_by_owner(Item *);
extern void item_enter_state(Item *, int, int);

void item_held_variant_enter(Item *p)
{
    Player *owner = &player_table[p->player];
    Angles *ang;
    item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
    item_apply_type_scale(p);
    ang = &p->angles;
    ang->z = ang->y = ang->x = 0;
    item_update_owner_attachment(p);
    switch (p->kind) {
    case 72:
        item_player_scaled_actor_spawn(p, 1);
        break;
    case 41:
        p->timer = 0;
        if (owner->span_a > owner->span_b)
            p->frame = owner->span_a;
        else
            p->frame = owner->span_b;
        break;
    }
    ++p->state;
}

void item_held_variant_tick(Item *p)
{
    Player *players = player_table;
    Player *owner = &players[p->player];
    unsigned int period;
    int amount, step;
    Vec3 local;
    while (0U) {
        item_update_owner_attachment(p);
        players = (Player *)p;
    }
    switch (p->kind) {
    case 25:
    case 26:
    case 27:
        if (owner->anim == 783 && owner->model->height > 26.0f) {
            p->models[0]->active = 0;
            p->models[1]->active = 1;
        } else {
            p->models[0]->active = 1;
            p->models[1]->active = 0;
        }
        break;
    case 67:
    case 37:
    case 63:
        item_update_owner_attachment(p);
        break;
    case 72:
        period = 18;
        if (owner->action) {
            period = 3;
            p->models[1]->rotation_y += 3641;
            p->models[2]->rotation_y += 3641;
        }
        if (0U)
            p->timer = period;
        if (game_frame_counter % period)
            break;
        while (0U) {
            (void)p->player;
        }
        if ((rand() % 10) % 7 == 0)
            break;
        if (0U)
            item_player_scaled_actor_spawn(p, period);
        matrix_load_scalar_bank(p->matrix);
        local.x = -21.0f;
        local.y = -56.0f;
        local.z = -105.0f;
        matrix_transform_point_xyz(&local, &p->velocity);
        smoke_puff_spawn_rgb_single(&p->velocity, 1.0f, 1.0f, 1.0f, 0.7f);
        break;
    case 41:
        if (owner->span_a > owner->span_b)
            amount = owner->span_a;
        else
            amount = owner->span_b;
        if (!amount && p->frame)
            player_sfx_play(owner->group, 98);
        p->frame = amount;
        if (amount > 600)
            step = 1310;
        else if (amount > 360)
            step = 819;
        else if (amount > 120)
            step = 655;
        else if (amount > 60)
            step = 546;
        else
            step = 0;
        if (step) {
            p->timer += step;
            p->color.y = p->color.z =
                0.3f + (math_cos_angle16(p->timer) < 0.0f ? -math_cos_angle16(p->timer)
                                                          : math_cos_angle16(p->timer)) *
                           0.7f;
        } else {
            p->color.z = 1.0f;
            p->color.y = 1.0f;
            p->color.x = 1.0f;
        }
        break;
    case 76:
        p->models[0]->rotation_z += 364;
        break;
    case 71:
        p->position = players[p->player].position;
        break;
    }
}

void item_held_variant_dispatch(Item *p)
{
    Player *owner = &player_table[p->player];
    if (!item_check_floor_drop(p)) {
        if (item_animation_type_one_complete(p))
            goto release;
        if (item_not_held_by_owner(p)) {
        release:
            item_enter_state(p, 6, p->player);
        } else {
            switch (p->state) {
            case 0:
                item_held_variant_enter(p);
                break;
            case 1:
                item_held_variant_tick(p);
                break;
            }
            owner->held_item = p;
        }
    }
}
