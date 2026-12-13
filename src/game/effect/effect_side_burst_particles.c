/* @unit 0c13303c-0c133748 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Part;
typedef struct Obj Obj;
struct Obj {
    signed char tag, player, kind, variant;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase, state, mode;
    char pad24[4];
    short frame, timer, counter, delay;
    char pad36[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale, velocity, acceleration;
    char pad100[68];
    signed char visible, priority;
    char pad170[2];
    short flags;
    char pad174[22];
    Part *parts[16];
    char pad260[38];
    short hit[3];
};
extern int player_effect_model_banks[];
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Part *, int, int, int);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
extern void actor_select_player_animation(Obj *, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int collision_body_rising(Obj *);
extern void object_destroy_and_unlink(Obj *);
extern void effect_center_burst_tick(Obj *);
extern void player_sfx_play(int, int);
void effect_spawn_side_particle(Obj *, signed char);
void effect_side_burst_tick(Obj *);

void effect_center_burst_frame_advance4(Obj *o)
{
    if ((--o->counter) < 0) {
        o->counter = 4;
        if ((++o->delay) > 7)
            o->delay = 0;
        model_bank_bind_part_origin(o->parts[0], o->delay, 1, player_effect_model_banks[o->player]);
    }
}

void effect_center_burst_frame_advance3(Obj *o)
{
    if ((--o->counter) < 0) {
        o->counter = 3;
        if ((++o->delay) > 7)
            o->delay = 0;
        model_bank_bind_part_origin(o->parts[0], o->delay, 1, player_effect_model_banks[o->player]);
    }
}

void effect_center_burst_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->subphase = 0;
        e->frame = 60;
        e->acceleration.y = -1.0f;
        e->velocity.y = 0.0f;
    case 1:
        effect_center_burst_frame_advance4(e);
        switch (e->subphase) {
        case 0:
            if (collision_body_rising(e)) {
                ++e->subphase;
                e->velocity.y = 0.0f;
                e->acceleration.y = 0.0f;
                effect_spawn_side_particle(e, 0);
                effect_spawn_side_particle(e, 1);
                e->hit[2] = 0;
                player_sfx_play(e->player, 74);
            } else
                e->acceleration.y = -1.0f;
            break;
        case 1:
            break;
        }
        e->scale.x += 0.1f;
        if (e->scale.x > 2.0f)
            e->scale.x = 2.0f;
        e->scale.y = e->scale.z = e->scale.x;
        e->parts[0]->scale = e->scale;
        e->velocity.y += e->acceleration.y;
        e->position.y += e->velocity.y;
        if ((--e->frame) == 0) {
            ++e->phase;
            e->subphase = 0;
        }
        return;
    case 2:
        effect_center_burst_frame_advance3(e);
        switch (e->subphase) {
        case 0:
            ++e->subphase;
            e->hit[0] = e->hit[1] = 0;
            e->parts[0]->flags = 575;
            e->parts[0]->red = 1.0f;
            e->parts[0]->green = 1.0f;
            e->parts[0]->blue = 1.0f;
            e->frame = 0;
        case 1:
            if ((++e->frame) == 5)
                ++e->phase;
            e->scale.x -= 0.2f;
            if (e->scale.x < 0.0f)
                e->scale.x = 0.0f;
            e->scale.y = e->scale.z = e->scale.x;
            e->parts[0]->scale = e->scale;
            return;
        default:
            ++e->phase;
            e->subphase = 0;
            return;
        }
    default:
        object_destroy_and_unlink(e);
    }
}

void effect_side_burst_spawn(Obj *owner)
{
    Obj *p;
    if (!(p = object_create_with_initializer(1, 0, 1)))
        return;
    p->player = owner->player;
    p->callback = effect_center_burst_tick;
    p->position = owner->position;
    p->rotation = owner->rotation;
    p->scale.x = (p->scale.y = (p->scale.z = 0.1f));
    p->owner = owner;
    p->visible = 1;
    p->flags = 31;
    p->priority = 33;
    model_bank_bind_part_origin(p->parts[0], 0, 1, player_effect_model_banks[p->player]);
    p->parts[0]->active = 1;
    p->parts[0]->flags = 63;
    p->parts[0]->scale = p->scale;
    collision_body_config_set(p, 1, 51, 0, 256, ~(1 << p->player), 0, 240);
    actor_select_player_animation(p, 97);
}

void effect_burst_frame_advance(Obj *o)
{
    if ((--o->counter) < 0) {
        o->counter = 3;
        if ((++o->delay) > 7)
            o->delay = 0;
        model_bank_bind_part_origin(o->parts[0], o->delay, 1, player_effect_model_banks[o->player]);
    }
}

void effect_side_burst_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->subphase = 0;
        e->frame = 60;
        e->acceleration.y = -1.0f;
        e->velocity.y = 20.0f;
        e->velocity.x = math_sin_angle16(e->rotation.y + (e->kind ? 0x4000 : -0x4000)) * 5.0f;
        e->velocity.z = math_cos_angle16(e->rotation.y + (e->kind ? 0x4000 : -0x4000)) * 5.0f;
    case 1:
        effect_burst_frame_advance(e);
        switch (e->subphase) {
        case 0:
            if (collision_body_rising(e)) {
                ++e->subphase;
                e->velocity.x = 0.0f;
                e->velocity.z = 0.0f;
                e->velocity.y = 0.0f;
                e->acceleration.y = 0.0f;
                e->hit[2] = 0;
            } else
                e->acceleration.y = -1.0f;
            break;
        case 1:
            break;
        }
        e->scale.x += 0.1f;
        if (e->scale.x > 2.0f)
            e->scale.x = 2.0f;
        e->scale.y = e->scale.z = e->scale.x;
        e->parts[0]->scale = e->scale;
        e->velocity.y += e->acceleration.y;
        e->position.y += e->velocity.y;
        e->position.x += e->velocity.x;
        e->position.z += e->velocity.z;
        if ((--e->frame) == 0) {
            ++e->phase;
            e->subphase = 0;
        }
        return;
    case 2:
        effect_burst_frame_advance(e);
        switch (e->subphase) {
        case 0:
            ++e->subphase;
            e->hit[0] = e->hit[1] = 0;
            e->parts[0]->flags = 575;
            e->parts[0]->red = 1.0f;
            e->parts[0]->green = 1.0f;
            e->parts[0]->blue = 1.0f;
            e->frame = 0;
        case 1:
            if ((++e->frame) == 5)
                ++e->phase;
            e->scale.x -= 0.2f;
            if (e->scale.x < 0.0f)
                e->scale.x = 0.0f;
            e->scale.y = e->scale.z = e->scale.x;
            e->parts[0]->scale = e->scale;
            return;
        default:
            ++e->phase;
            e->subphase = 0;
            return;
        }
    default:
        object_destroy_and_unlink(e);
    }
}

void effect_spawn_side_particle(Obj *owner, signed char variant)
{
    Obj *e;
    if ((e = object_create_with_initializer(1, 0, 1)) != 0) {
        e->player = owner->player;
        e->callback = effect_side_burst_tick;
        e->position = owner->position;
        e->rotation = owner->rotation;
        e->scale.x = e->scale.y = e->scale.z = 0.1f;
        e->owner = owner;
        e->kind = variant;
        e->visible = 1;
        e->flags = 31;
        e->priority = 33;
        model_bank_bind_part_origin(e->parts[0], 0, 1, player_effect_model_banks[e->player]);
        e->parts[0]->active = 1;
        e->parts[0]->flags = 63;
        e->parts[0]->scale = e->scale;
        collision_body_config_set(e, 1, 51, 0, 256, ~(1 << e->player), 0, 240);
        actor_select_player_animation(e, 98);
    }
}
