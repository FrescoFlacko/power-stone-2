/* @unit 0c0e7500-0c0e79f4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_object.h"
typedef Vec3 Vector;
typedef struct {
    int owner;
    Vector position;
    int angle;
} StageItemSlot;
typedef ObjectHead StageOwner;
typedef struct {
    char pad[1052];
    StageOwner *owners[4];
} StageController;
typedef struct {
    signed char tag, player, slot;
    char pad3[17];
    signed char phase, subphase;
    char pad22[6];
    short timer;
    char pad30[10];
    Vector position;
    char pad52[4];
    int angle;
    char pad60[4];
    Vector scale;
    char pad76[88];
    void *attachment;
    signed char visible;
    char pad169;
    signed char active, weight;
    short pose_timer;
    char pad174[120];
    signed char pending;
    char pad295[3];
    short counter[3];
    char pad304[48];
    float strength;
    char pad356[696];
    unsigned char pose;
    signed char handler;
    char pad1054[2];
    short strength_count;
    char pad1058;
    signed char owner_dir, extra;
} StageItem;


extern StageItemSlot stage_item_attachment_slots[];
extern StageController stage_control;
extern void matrix_extract_translation_vec3(void *, Vector *);

typedef Ang3s Angles;

typedef struct {
    char pad00;
    signed char player;
    char pad02[0x26];
    Vec3 position;
    char pad34[0x74];
    signed char visible;
    char pada9[3];
    short flags;
    char padae[0x7c];
    Angles angles;
    char pad130[0x2ec];
    unsigned char kind;
} Item;

extern signed char item_definition_anims[];
extern signed char game_mode;
extern void item_enter_state(Item *, int, int);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void effects_spawn_configured_burst(Vec3 *, int, int, int);
extern int item_spawn_by_type(int, int, int, Vec3 *, int);
extern int item_spawn_random_thrown(Vec3 *, int, int);
extern int rand(void);
extern void effect_spawn_at_position(int, Vec3 *);

void stage_item_owner_attachment_tick(StageItem *item)
{
    StageItemSlot *table = stage_item_attachment_slots;
    StageController *controller = &stage_control;
    switch (item->subphase) {
    case 0: {
        item->counter[0] = item->counter[2] = 0;
        item->counter[1] = 0;
        item->attachment = controller->owners[table[item->slot].owner]->matrix;
        item->subphase++;
    }
    case 1:
        if (((StageItem *)controller->owners[table[item->slot].owner])->phase == 2) {
            item_enter_state((Item *)item, 1, item->player);
            item_apply_model_and_clear_masks(
                (Item *)item,
                item_definition_anims[(unsigned short)52 * (unsigned short)item->pose]);
            item->counter[0] = item->counter[2] = 0;
            item->counter[1] = 0;
            item->pose_timer = 15;
            item->visible = 0;
            break;
        }
        {
            item->visible = (((item->timer & 4) >> 1) >> 1);
            if (--item->timer <= 0) {
                item_enter_state((Item *)item, 2, item->player);
                matrix_extract_translation_vec3((char *)item + 100, &item->position);
                item->attachment = 0;
                item->visible = 1;
                item_apply_model_and_clear_masks(
                    (Item *)item,
                    item_definition_anims[(unsigned short)52 * (unsigned short)item->pose]);
                item->scale.x = item->scale.y = item->scale.z = 1.0f;
            }
        }
        break;
    }
}


void stage_item_hide_and_spawn_pickup(Item *item)
{
    effects_spawn_configured_burst(&item->position, 4, -1, 1);
    if (game_mode == 2) {
        if (rand() % 2 == 0) {
            if (item_spawn_random_thrown(&item->position, 0, 0) == 0)
                item_spawn_by_type(10, 0, 0, &item->position, -1);
        } else {
            item_spawn_by_type(10, 0, 0, &item->position, -1);
        }
    } else {
        item_spawn_by_type(10, 0, 0, &item->position, -1);
    }
    item_enter_state(item, 1, item->player);
    item_apply_model_and_clear_masks(item, item_definition_anims[item->kind * 52]);
    {
        Angles *angles = &item->angles;
        angles->z = 0;
        angles->x = 0;
    }
    item->angles.y = 0;
    item->flags = 15;
    item->visible = 0;
}

void stage_item_hide_with_effect(Item *item)
{
    effect_spawn_at_position(4, &item->position);
    item_enter_state(item, 1, item->player);
    item_apply_model_and_clear_masks(item, item_definition_anims[item->kind * 52]);
    {
        Angles *angles = &item->angles;
        angles->z = 0;
        angles->x = 0;
    }
    item->angles.y = 0;
    item->flags = 15;
    item->visible = 0;
}

void stage_item_hide_and_reset_model(Item *item)
{
    item_enter_state(item, 1, item->player);
    item_apply_model_and_clear_masks(item, item_definition_anims[item->kind * 52]);
    {
        Angles *angles = &item->angles;
        angles->z = 0;
        angles->x = 0;
    }
    item->angles.y = 0;
    item->flags = 15;
    item->visible = 0;
}

extern void item_animation_flags_clear(char *);
extern void item_hidden_placement_tick(char *, void *, int);
extern void item_dispatch_ground_motion(char *);
extern void item_attach_to_player_slot(char *);
extern void item_held_variant_dispatch(char *);
extern void item_recoil_arc_dispatch(char *);
extern void item_floor_anim_kind_dispatch(char *);
extern void item_floor_kind_dispatch(char *);
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define U8(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define W(p, o) (*(short *)((char *)(p) + (o)))
#define L(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
extern signed char stage_control_subphase;
extern StageOwner *stage_anchor_objects[];
extern const float stage_item_strength_cap;
void stage_item_attachment_dispatch(StageItem *item)
{
    StageItemSlot *table = stage_item_attachment_slots;
    switch (item->phase) {
    case 0:
        switch (item->subphase) {
        case 0:
            item->visible = 0;
            if (stage_control_subphase == 18) {
                item->subphase++;
            }
            return;
        case 1:
            ++item->subphase;
            return;
        case 2:
            item->visible = 1;
            item->pose = 195;
            item->extra = 0;
            item_enter_state((Item *)item, 0, item->player);
            item->timer = 2;
            item_apply_model_and_clear_masks(
                (Item *)item,
                item_definition_anims[(unsigned short)52 * (unsigned short)item->pose]);
            item_animation_flags_clear((char *)item);
            item->strength_count = (int)(item->strength = *(const float *)&stage_item_strength_cap);
            item->owner_dir = -1;
            item->position = table[item->slot].position;
            item->angle = table[item->slot].angle;
            item->attachment = stage_anchor_objects[table[item->slot].owner]->matrix;
            item->phase++;
            item->pending = 0;
            item->active = 1;
            item->weight = 4;
            break;
        }
    case 1:
        switch (item->handler) {
        case 0:
            stage_item_owner_attachment_tick(item);
            break;
        case 1:
            item_hidden_placement_tick((char *)item, &table[item->slot].position,
                                       table[item->slot].angle);
            break;
        case 2:
            item_dispatch_ground_motion((char *)item);
            break;
        case 4:
            item_attach_to_player_slot((char *)item);
            break;
        case 5:
            item_held_variant_dispatch((char *)item);
            break;
        case 6:
            item_recoil_arc_dispatch((char *)item);
            break;
        case 7:
            item_floor_anim_kind_dispatch((char *)item);
            break;
        case 8:
            item_floor_kind_dispatch((char *)item);
            break;
        case 9:
        case 10:
            stage_item_hide_and_spawn_pickup((Item *)item);
            return;
        case 3:
            stage_item_hide_with_effect((Item *)item);
            break;
        case 11:
            stage_item_hide_and_reset_model((Item *)item);
            break;
        }
        break;
    }
}
