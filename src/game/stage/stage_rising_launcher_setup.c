/* @unit 0c0e5fb0-0c0e60b0 @fill 00 @poolalign 4 -extra=a=400 */
#include "ps2_stage_props.h"
#include "ps2_math.h"
typedef Vec3 Vector;
typedef struct Actor {
    char pad0;
    signed char group, kind;
    char pad3;
    void (*callback)(struct Actor *);
    char pad8[8];
    struct Actor *owner;
    char pad14[16];
    short index;
    char pad26[2];
    Vector position;
    char pad34[12];
    float sx, sy, sz;
    char pad4c[88];
    Vector *anchor;
    signed char visible;
    unsigned char priority;
    char padaa[2];
    short flags;
    char padae[878];
    short model_index;
} Actor;
extern StageAnchorSlot stage_glow_anchor_slot;
#define anchor_slot (stage_glow_anchor_slot.value[0])
extern int common_model_bank;
extern Vector stage_rising_launcher_positions[];

int model_bank_get_part_count(int, int);
Actor *object_create_with_initializer(int, int, int);
int model_bank_bind_object_parts(Actor *, int, int);
void actor_select_stage_animation(Actor *, int);
void collision_body_config_set(Actor *, signed char, signed char, signed char, short, short, short,
                               short);
void stage_rising_launcher_tick(Actor *);
void *stage_rising_launcher_spawn(struct Actor *owner, int variant)
{
    Actor *e;
    int resource, bank;
    if (anchor_slot == 0)
        return 0;
    {
        bank = common_model_bank;
        resource = model_bank_get_part_count(6, bank);
        if ((e = object_create_with_initializer(1, 0, resource)) != 0) {
            model_bank_bind_object_parts(e, 6, common_model_bank);
            e->callback = stage_rising_launcher_tick;
            e->group = -1;
            e->flags = 15;
            e->priority = 33;
            e->kind = variant;
            actor_select_stage_animation(e, 9);
            e->sx = e->sy = e->sz = 1.0f;
            collision_body_config_set(e, 3, 9, 1, 256, 0, 0, 240);
            e->owner = owner;
            {
                short *model_index = &e->model_index;
                *model_index = owner->index;
            }
            e->anchor = (Vector *)anchor_slot->matrix;
            e->position = stage_rising_launcher_positions[variant];
            return e;
        }
    }
    return 0;
}
