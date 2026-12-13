/* @unit 0c0da628-0c0da95c @fill 00 -extra=a=400 */
#include "ps2_item.h"
#include "ps2_math.h"
/* Descending actor: spawn one child, then run its two-phase action tick. */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define UB(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define S(p, o) (*(short *)((char *)(p) + (o)))
#define L(p, o) (*(unsigned int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
typedef Vec3 EffectVector;

extern int model_bank_get_part_count(int, int);
extern char *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(char *, int, int);
extern void item_enter_state(void *, int, int);
extern int item_apply_model_and_clear_masks(void *, int);
extern void item_dispatch_ballistic_drop(void *);
extern void item_poll_drop_update_gate(void *);
extern void item_dispatch_ground_motion(void *);
extern void item_finish_ground_contact(void *);
extern void item_attach_to_player_slot(void *);
extern void item_held_variant_dispatch(void *);
extern void item_recoil_arc_dispatch(void *);
extern void item_floor_anim_kind_dispatch(void *);
extern void item_floor_kind_dispatch(void *);
extern void stage_spawn_round_marker(void *, int);
extern void item_release_slot_and_free(void *);
extern void object_destroy_and_unlink(void *);

typedef struct {
    char padding[128];
    int spin;
} DescendingPart;
typedef struct {
    char pad0;
    signed char player, side;
    char pad3;
    void (*callback)(char *);
    char pad8[12];
    signed char phase, subphase;
    char pad22[6];
    short timer;
    char pad30[10];
    EffectVector position;
    int rot_x, rot_y, rot_z;
    EffectVector scale;
    EffectVector velocity, acceleration;
    char pad100[68];
    signed char visible;
    signed char priority;
    char pad170[2];
    short mask;
    char pad174[22];
    DescendingPart *part;
    char pad200[94];
    signed char animation_reset;
    char pad295[3];
    short contacts[3];
    char pad304[48];
    float height;
    char pad356[696];
    unsigned char animation;
    signed char action;
    char pad1054[2];
    short animation_total;
    signed char animation_step, animation_direction, animation_mode;
} DescendingObject;

extern ItemLifeColumn item_definition_values[];
typedef struct {
    signed char channel;
    char pad1[51];
} AnimationRecord;
extern AnimationRecord item_definition_anims[];
extern EffectVector stage_descending_item_positions[];
extern int stage_descending_item_headings[];
extern int common_model_bank;
void stage_descending_item_tick(char *);
static void descending_item_resume(DescendingObject *);

void stage_spawn_descending_item(DescendingObject *parent)
{
    DescendingObject *created;
    int model = model_bank_get_part_count(131, common_model_bank);

    if ((created = (DescendingObject *)object_create_with_initializer(9, 0, model)) != 0) {
        created->callback = stage_descending_item_tick;
        created->player = -1;
        created->side = parent->side % 2;
        created->rot_x = (created->rot_z = (created->rot_y = 0));
        created->scale.x = (created->scale.z = (created->scale.y = 1.0f));
        model_bank_bind_object_parts((char *)created, 131, common_model_bank);
        created->mask = 31;
        created->priority = 33;
    }
}

void stage_descending_item_tick(char *object)
{
    DescendingObject *e = (DescendingObject *)object;
    switch (e->phase) {
    case 0:
        switch (e->subphase) {
        case 0:
            e->animation = 206;
            e->animation_mode = 0;
            e->animation_total =
                (short)(e->height = (float)item_definition_values[e->animation].life);
            e->animation_step = 0;
            e->animation_direction = -1;
            e->animation_reset = 0;
            item_enter_state(e, 2, e->player);
            item_apply_model_and_clear_masks(e, item_definition_anims[e->animation].channel);
            e->contacts[2] = e->contacts[1] = e->contacts[0] = 0;
            e->position = stage_descending_item_positions[e->side];
            e->rot_y = (int)((float)stage_descending_item_headings[e->side] * 65536.0f / 360.0f);
            e->velocity.y = 16.25f;
            e->acceleration.y = -0.5f;
            e->timer = 1;
            ++e->subphase;
            /* fall through */
        case 1:
            e->position.y += e->velocity.y;
            e->velocity.y += e->acceleration.y;
            e->part->spin += 3276;
            if (e->position.y < 0.0f) {
                e->position.y = 0.0f;
                e->part->spin = 0;
                e->contacts[2] = -1;
                e->visible = 1;
                ++e->phase;
                e->subphase = 0;
                return;
            }
        }
        break;
    case 1:
        switch ((unsigned int)e->action) {
        case 0:
            item_dispatch_ballistic_drop(e);
            break;
        case 1:
            item_poll_drop_update_gate(e);
            break;
        case 2:
            item_dispatch_ground_motion(e);
            break;
        case 3:
            item_finish_ground_contact(e);
            break;
        case 4:
            item_attach_to_player_slot(e);
            break;
        case 5:
            item_held_variant_dispatch(e);
            break;
        case 6:
            item_recoil_arc_dispatch(e);
            break;
        case 7:
            item_floor_anim_kind_dispatch(e);
            break;
        case 8:
            item_floor_kind_dispatch(e);
            break;
        case 9:
        case 10:
            descending_item_resume(e);
            return;
        case 11:
            stage_spawn_round_marker(e, e->side + 2);
            item_release_slot_and_free(e);
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
    }
}


static void descending_item_resume(DescendingObject *item)
{
    item_enter_state(item, 11, item->player);
}
