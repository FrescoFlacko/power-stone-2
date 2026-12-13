/* @unit 0c0c8030-0c0c83dc @fill 00 */
#include "ps2_math.h"
#include "ps2_actor.h"

#define B(a) (*(signed char *)(a))
#define U(a) (*(unsigned char *)(a))
#define W(a) (*(int *)(a))
#define H(a) (*(short *)(a))
#define F(a) (*(float *)(a))

extern int item_surface_contact_kind(int);

extern void item_advance_timed_launch(int);
extern void item_place_and_aim_launch(int);
extern int item_apply_model_and_clear_masks(int, int);
extern void actor_remap_variant_animation(int, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);

typedef Ang3 Angles;
typedef struct {
    char pad0[40];
    Vec3 position;
    Angles angles;
    char pad64[0x378c - 64];
    float distance;
    char pad3790[0x3938 - 0x3790];
} Player;
typedef struct {
    char pad0;
    signed char player;
    char pad2[19];
    signed char state, phase;
    char pad23[11];
    short timer;
    char pad36[4];
    Vec3 position;
    Angles angles;
    char pad64[12];
    Vec3 motion, acceleration;
    char pad100[64];
    void *parent;
    char pada8[130];
    short membership;
    short exclude[2];
    char pad130;
    signed char pending;
    char pad132[722];
    int collided;
    char pad408[20];
    unsigned char kind;
    signed char variant;
} Item;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
typedef struct {
    signed char select;
    char pad[51];
} ItemSelector;
extern ItemSelector item_definition_alt_anims[], item_definition_variant_anims[];
extern void item_enter_state(Item *, int, int);
void item_collision_place_ahead(int item_address)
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
    item_enter_state(item, 9, item->player);
}

void item_collision_spin_tick(int address)
{
    Item *item = (Item *)address;
    int result;
    switch (item->state) {
    case 0:
        item->parent = 0;
        item_place_and_aim_launch((int)item);
        item_apply_model_and_clear_masks((int)item, item_definition_alt_anims[item->kind].select);
        actor_remap_variant_animation((int)item, item_definition_variant_anims[item->kind].select);
        *(short *)((char *)item + 298) = ~(1 << item->player) & 15;
        item->timer = 180;
        ++item->state;
        break;
    case 1:
        if (item->collided || --item->timer == 0) {
            result = item_surface_contact_kind((int)item);
            switch (result) {
            case 2:
                item_enter_state(item, 3, item->player);
                break;
            default:
                item_enter_state(item, 9, item->player);
                goto finish_phase;
            }
            goto finish_phase;
        }
        if (item->pending) {
            item_enter_state(item, 11, item->player);
            goto finish_phase;
        }
        item->angles.z += 1820;
        item_advance_timed_launch((int)item);
        return;
    finish_phase:
        break;
    }
}

void item_collision_spin_dispatch(int a4)
{
    if ((*(signed char *)((a4 + 0x41D))) == 7) {
        item_collision_place_ahead(a4);
        return;
    }
    item_collision_spin_tick(a4);
    return;
}

void item_timeout_place_ahead(int item_address)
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
    item_enter_state(item, 9, item->player);
}

void item_collision_timeout_tick(int address)
{
    Item *item = (Item *)address;
    int mode;
    switch (item->phase) {
    case 0:
        item->parent = 0;
        item_place_and_aim_launch((int)item);
        item_apply_model_and_clear_masks((int)item, item_definition_alt_anims[item->kind].select);
        actor_remap_variant_animation((int)item, item_definition_variant_anims[item->kind].select);
        item->exclude[1] &= ~(1 << item->player);
        item->timer = 180;
        ++item->phase;
        break;
    case 1:
        if (item->collided || --item->timer == 0) {
            mode = item_surface_contact_kind((int)item);
            switch (mode) {
            case 2:
                item_enter_state(item, 3, item->player);
                return;
            default:
                item_enter_state(item, 9, item->player);
                return;
            }
        }
        item->angles.z += 1820;
        item_advance_timed_launch((int)item);
        return;
    }
}

void item_collision_timeout_dispatch(int address)
{
    if ((*(signed char *)((address + 0x41D))) == 7) {
        item_timeout_place_ahead(address);
        return;
    }
    item_collision_timeout_tick(address);
    return;
}
