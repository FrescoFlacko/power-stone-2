/* @unit 0c0cb448-0c0cb6a4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Spawn an actor-linked hit object of a mode: it copies the actor's position, rotation, velocity and scale and
   selects the mode's impact entry (mode 0 a team-masked throw, 2-5 timed by the actor's animation, 6 a
   separate callback). */
typedef struct Hit Hit;
struct Hit {
    signed char active, owner, mode;
    char pad3;
    void (*callback)(Hit *);
    char pad8[0x1c - 8];
    short timer, delay;
    char pad20[8];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale, velocity;
    char pad58[0xa8 - 0x58];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[0x12a - 0xae];
    unsigned short mask[1];
    char pad12c[0x41c - 0x12c];
    signed char action, live;
    char pad41e[4];
    signed char hit;
};
typedef struct Actor {
    signed char active, player;
    char pad2[0x15 - 2];
    signed char phase;
    char pad16[0x28 - 0x16];
    Vec3 position;
    Ang3 rotation;
    char pad40[0x4c - 0x40];
    Vec3 velocity;
    char pad58[0x3721 - 0x58];
    signed char action;
    char pad3722[0x373f - 0x3722];
    signed char thrower, team_bit;
    char pad3741[0x378c - 0x3741];
    float size;
    char pad3790[0x3818 - 0x3790];
    short anim_frame;
} Actor;
typedef struct {
    signed char model_ids[20];
} HitModelTablePrefix;
extern HitModelTablePrefix item_definition_entry192[1];
extern Hit *object_create_with_initializer(int, int, int);
extern void item_apply_type_scale(Hit *);
extern int item_apply_model_and_clear_masks(Hit *, int);
extern void actor_select_common_animation(Hit *, unsigned char);
extern void actor_remap_variant_animation(Hit *, int);
extern void hit_tick_actor_linked(Hit *);
extern void actor_hit_follow_grab_tick(Hit *);

void actor_linked_hit_spawn(Actor *p, int mode)
{
    Hit *e;
    if (!(e = object_create_with_initializer(9, 0, 0)))
        return;
    e->callback = hit_tick_actor_linked;
    e->flags = 15;
    e->kind = 64;
    e->owner = p->player;
    e->action = p->action;
    item_apply_type_scale(e);
    e->enabled = 0;
    e->live = 1;
    e->hit = 0;
    e->position = p->position;
    e->velocity = p->velocity;
    e->rotation = p->rotation;
    e->mode = mode;
    switch (e->mode) {
    case 0:
        e->timer = p->player;
        e->scale.x = e->scale.y = e->scale.z = p->size;
        e->owner = p->thrower;
        item_apply_model_and_clear_masks(e, item_definition_entry192[0].model_ids[19]);
        actor_select_common_animation(e, 3);
        e->mask[0] = ~((1 << e->owner) | (1 << e->timer));
        if (p->team_bit != 255)
            e->mask[0] &= ~(1 << p->team_bit);
        break;
    case 1:
        e->scale.x = e->scale.y = e->scale.z = p->size;
        item_apply_model_and_clear_masks(e, 31);
        if (p->phase == 0)
            actor_select_common_animation(e, 4);
        else
            actor_select_common_animation(e, 5);
        break;
    case 2:
        e->scale.x = e->scale.y = e->scale.z = p->size;
        item_apply_model_and_clear_masks(e, 31);
        actor_select_common_animation(e, 6);
        e->timer = p->anim_frame;
        e->delay = 15;
        break;
    case 3:
        e->scale.x = e->scale.y = e->scale.z = p->size;
        item_apply_model_and_clear_masks(e, 31);
        actor_select_common_animation(e, 7);
        e->timer = p->anim_frame;
        break;
    case 4:
        e->scale.x = e->scale.y = e->scale.z = p->size;
        item_apply_model_and_clear_masks(e, 31);
        actor_select_common_animation(e, 9);
        e->timer = p->anim_frame;
        e->delay = 0;
        break;
    case 5:
        e->scale.x = e->scale.y = e->scale.z = p->size;
        item_apply_model_and_clear_masks(e, 31);
        actor_select_common_animation(e, 11);
        e->timer = p->anim_frame;
        e->delay = 0;
        break;
    case 6:
        e->callback = actor_hit_follow_grab_tick;
        e->scale.x = e->scale.y = e->scale.z = p->size;
        item_apply_model_and_clear_masks(e, 80);
        actor_remap_variant_animation(e, 142);
        break;
    }
}
