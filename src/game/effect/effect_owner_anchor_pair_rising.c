/* @unit 0c13b818-0c13c7c0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    float alpha, red, green, blue;
    char pad24[4];
    float transform[16];
    float *anchor;
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    Ang3 spin;
} Model;
typedef struct {
    int count, frame;
} AnimCounter;
typedef struct {
    int angle;
} Wobble;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, subphase, step;
    char pad17[5];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[792];
    union {
        struct {
            Vec3 target;
            float distance;
        } state;
        Wobble wobble;
        AnimCounter anim;
    } u;
};
extern GamePlayer player_table[];
extern Vec3 effect_owner_anchor_pair_positions[2], effect_rising_particle_scales[2],
    effect_owner_burst_part_scales[2], effect_owner_spin_aura_offsets[];
extern int effect_owner_spin_aura_durations[];
extern Obj *object_create_with_initializer(int, int, int);
extern int effect_model_bank, player_effect_model_banks[];
extern int rand(void);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
extern void actor_select_player_animation(Obj *, int);
extern void effect_spawn_rising_homing_orb(Obj *, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
void effect_owner_spin_aura_tick(Obj *), effect_pink_flash_tick(Obj *),
    effect_spawn_owner_pink_flash(Obj *), effect_owner_anchor_pair_tick(Obj *);
void effect_rising_particle_tick(Obj *), effect_spawn_owner_rising_particle(Obj *),
    effect_owner_burst_parts_tick(Obj *), effect_spawn_owner_burst(Obj *);
void effect_spawn_owner_spin_aura(Obj *owner, signed char variant)
{
    Obj *e;
    if ((e = object_create_with_initializer(
             1, 0, model_bank_get_part_count(0, player_effect_model_banks[owner->id]))) != 0) {
        e->id = owner->id;
        e->head.callback = effect_owner_spin_aura_tick;
        e->position = owner->position;
        e->variant = variant;
        e->rotation = owner->rotation;
        vector3_add_in_place(&e->position, &effect_owner_spin_aura_offsets[e->variant]);
        e->scale.x = e->scale.y = e->scale.z = 0.0f;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        model_bank_bind_part_origin(e->models[0], 0, 0, player_effect_model_banks[e->id]);
        e->models[0]->active = 1;
        e->models[0]->flags = 15;
        e->owner = owner;
        collision_body_config_set(e, 1, 52, 2, 256, ~(1 << e->id), 0, 0);
        actor_select_player_animation(e, 101);
    }
}
void effect_owner_spin_aura_tick(Obj *e)
{
    GamePlayer *player = &player_table[e->id];
    int i;
    Wobble *w = &e->u.wobble;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->step = 0;
        e->timer = e->frame = 90;
        e->delay = 0;
        e->velocity.y = 0.0f;
        e->origin.y = e->position.y;
    case 1:
        e->position.x = e->owner->position.x;
        e->position.z = e->owner->position.z;
        e->position.y = e->owner->position.y - e->velocity.y;
        switch (e->subphase) {
        case 0:
            if (e->frame > 1)
                e->frame--;
            e->rotation.y += (int)(e->frame * 65536.0f / 360.0f);
            switch (e->step) {
            case 0:
                if (e->scale.z < .5f) {
                    e->scale.x = e->scale.y = e->scale.z += .025f;
                } else {
                    e->step++;
                    e->scale.x = e->scale.y = e->scale.z = 1.5f;
                    for (i = 0; i < 6; i++)
                        effect_spawn_owner_pink_flash(e);
                    e->timer = 10;
                }
                break;
            case 1:
                if (e->timer <= 5) {
                    if (e->velocity.y < 150.0f)
                        e->velocity.y += 5.0f;
                }
                if (--e->timer <= 0) {
                    e->subphase++;
                    e->step = 0;
                    e->frame = 1;
                    e->delay = 0;
                    e->timer = effect_owner_spin_aura_durations[e->delay];
                } else {
                    e->scale.x = e->scale.y = e->scale.z = 1.5f + math_sin_angle16(w->angle) * .1f;
                    w->angle += 0x2000;
                    w->angle &= 0xffff;
                }
                break;
            }
            if (((GamePlayer *)e->owner)->action != 26)
                e->subphase = 2;
            break;
        case 1:
            e->rotation.y += (int)(e->frame * 65536.0f / 360.0f);
            if (((GamePlayer *)e->owner)->action != 26)
                e->subphase = 2;
            else if (player->subphase > 2)
                e->subphase++;
            else if (e->delay < 3) {
                if (--e->timer <= 0) {
                    for (i = 0; i < 3; i++)
                        effect_spawn_rising_homing_orb(e, i);
                    e->delay++;
                    e->timer = effect_owner_spin_aura_durations[e->delay];
                }
            }
            if (e->velocity.y < 150.0f)
                e->velocity.y += 5.0f;
            if (e->index % 40 == 0)
                effect_spawn_owner_rising_particle(e);
            if (e->index % 30 == 0)
                effect_spawn_owner_burst(e);
            e->index = e->index + 1;
            break;
        default:
            if (e->frame < 90)
                e->frame += 4;
            e->rotation.y += (int)(e->frame * 65536.0f / 360.0f);
            if (e->scale.z > 0.0f) {
                e->scale.z -= .1f;
                e->scale.x = e->scale.y = e->scale.z;
            } else {
                e->phase = 99;
                e->enabled = 0;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void effect_cycle_model_frames(Obj *e)
{
    int i;
    AnimCounter *a = &e->u.anim;
    if (--a->count <= 0) {
        a->count = 3;
        if (++a->frame > 15)
            a->frame = 0;
        for (i = 0; i < e->model_count; i++)
            model_bank_bind_part_origin(e->models[i], a->frame, 7, effect_model_bank);
    }
}
void effect_pink_flash_tick(Obj *e)
{
    int i;
    Vec3 spin;
    Model *m;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 60;
        for (i = 0; i < e->model_count; i++) {
            m = e->models[i];
            m->position.x = math_sin_angle16(i * 8192) * 150.0f;
            m->position.z = math_cos_angle16(i * 8192) * 150.0f;
            m->velocity.x = math_sin_angle16(i * 8192) * 20.0f;
            m->velocity.z = math_cos_angle16(i * 8192) * 20.0f;
            m->velocity.y = 2.0f;
            m->spin.x = (short)(m->velocity.x / 10.0f);
            m->spin.z = (short)(m->velocity.z / 10.0f);
        }
        e->frame = 10;
    case 1:
        switch (e->subphase) {
        case 0:
            if (--e->frame <= 0) {
                e->subphase++;
                for (i = 0; i < e->model_count; i++) {
                    m = e->models[i];
                    m->velocity.x = math_sin_angle16(i * 8192) * 1.0f;
                    m->velocity.z = math_cos_angle16(i * 8192) * 1.0f;
                    m->spin.x = (short)(m->velocity.x / 10.0f);
                    m->spin.z = (short)(m->velocity.z / 10.0f);
                }
            }
        }
        e->alpha -= .02f;
        if (!(e->alpha > 0.0f)) {
            e->alpha = 0.0f;
            e->phase = 99;
        }
        for (i = 0; i < e->model_count; i++) {
            m = e->models[i];
            vector3_add_in_place(&m->position, &m->velocity);
            spin.x = m->spin.x;
            spin.y = m->spin.y;
            spin.z = m->spin.z;
            vector3_add_in_place(&m->velocity, &spin);
            m->scale.z += .1f;
            m->scale.x = m->scale.y = m->scale.z;
        }
        effect_cycle_model_frames(e);
        if (--e->timer <= 0)
            e->phase = 99;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void effect_spawn_owner_pink_flash(Obj *owner)
{
    Obj *e;
    int count = 8, i, offset;
    if ((e = object_create_with_initializer(5, 1, count)) != 0) {
        e->id = owner->id;
        e->position = owner->position;
        e->head.callback = effect_pink_flash_tick;
        e->owner = owner;
        e->scale.x = e->scale.y = e->scale.z = 3.0f;
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        e->flags |= 1024;
        e->alpha = .5f;
        e->flags |= 512;
        e->red = 1.0f;
        e->green = 0.0f;
        e->blue = .5f;
        for (i = 0; i < count; i++) {
            model_bank_bind_part_origin(e->models[i], 0, 7, effect_model_bank);
            e->models[i]->active = 1;
            e->models[i]->flags = 49;
        }
    }
}
void effect_owner_anchor_pair_tick(Obj *e)
{
    GamePlayer *player = &player_table[e->id];
    switch (e->phase) {
    case 0:
        switch (e->subphase) {
        case 0:
            e->subphase++;
            e->step = 0;
            e->timer = 2;
        }
        if (--e->timer <= 0) {
            e->phase++;
            e->subphase = 0;
            e->enabled = 1;
            e->timer = 180;
        }
        break;
    case 1:
        switch (e->subphase) {
        case 0:
            e->scale.z += .10000000149011612f;
            e->scale.x = e->scale.y = e->scale.z;
            if (!(e->scale.z < 1.0f)) {
                e->scale.z = 1.0f;
                e->scale.y = 1.0f;
                e->scale.x = 1.0f;
                e->subphase++;
            }
            e->models[0]->scale = e->models[1]->scale = e->scale;
            break;
        case 1:
            if (player->subphase >= 3)
                e->subphase++;
            break;
        default:
            e->scale.z -= .10000000149011612f;
            e->scale.x = e->scale.y = e->scale.z;
            if (!(e->scale.z > 0.0f)) {
                e->scale.x = e->scale.y = e->scale.z = 0.0f;
                e->phase++;
            }
            e->models[0]->scale = e->models[1]->scale = e->scale;
            break;
        }
        break;
    default:
        goto kill;
    }
    if (player->action != 26)
        e->phase = 99;
    goto end;
kill:
    object_destroy_and_unlink(e);
    return;
end:;
}
void effect_spawn_owner_anchor_pair(Obj *owner)
{
    Obj *e;
    int count = 2, i;
    if ((e = object_create_with_initializer(5, 0, count)) == 0)
        return;
    e->id = owner->id;
    e->head.callback = effect_owner_anchor_pair_tick;
    e->owner = owner;
    e->scale.x = e->scale.y = e->scale.z = 0.0f;
    e->enabled = 0;
    e->flags = 15;
    e->kind = 33;
    for (i = 0; i < count; i++) {
        model_bank_bind_part_origin(e->models[i], i, 3, player_effect_model_banks[e->id]);
        e->models[i]->active = 1;
        e->models[i]->flags = 31;
    }
    e->models[0]->anchor = ((Model *)player_table[e->id].models[8])->transform;
    e->models[1]->anchor = ((Model *)player_table[e->id].models[12])->transform;
    e->models[0]->rotation.x = 16384;
    e->models[1]->rotation.x = 16384;
    e->models[0]->rotation.z = 16384;
    e->models[1]->rotation.z = 16384;
    e->models[0]->position = effect_owner_anchor_pair_positions[0];
    e->models[1]->position = effect_owner_anchor_pair_positions[1];
    e->models[0]->scale = e->models[1]->scale = e->scale;
}
void effect_rising_particle_tick(Obj *e)
{
    Obj *owner;
    Vec3 *begin, *end;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 120;
    case 1:
        owner = e->owner;
        if (owner->subphase > 1 || owner->phase > 1) {
            object_destroy_and_unlink(e);
            return;
        }
        if (--e->timer <= 0)
            e->phase++;
        e->scale.x +=
            (effect_rising_particle_scales[1].x - effect_rising_particle_scales[0].x) / 120.0f;
        e->scale.y +=
            (effect_rising_particle_scales[1].y - effect_rising_particle_scales[0].y) / 120.0f;
        e->scale.z +=
            (effect_rising_particle_scales[1].z - effect_rising_particle_scales[0].z) / 120.0f;
        e->rotation.y += 409;
        e->position.y += 1.0f;
        if (e->timer >= 60) {
            e->blue += .01666666753590107f;
            if (!(e->blue < 1.0f))
                e->blue = 1.0f;
        } else {
            e->blue -= .01666666753590107f;
            if (!(e->blue > 0.0f))
                e->blue = 0.0f;
        }
        e->red = e->green = e->blue;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void effect_spawn_owner_rising_particle(Obj *owner)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->id = owner->id;
        e->position = owner->position;
        e->head.callback = effect_rising_particle_tick;
        e->variant = -1;
        e->position.x += 1.0f * ((float)(rand() % 241) - 120.0f);
        e->position.z += 1.0f * ((float)(rand() % 241) - 120.0f);
        e->position.y += 120.0f;
        e->scale = effect_rising_particle_scales[0];
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->flags |= 512;
        e->red = e->green = e->blue = 0.0f;
        model_bank_bind_part_origin(e->models[0], 0, 11, player_effect_model_banks[e->id]);
        e->models[0]->active = 1;
        e->models[0]->flags = 15;
        e->owner = owner;
    }
}
void effect_owner_burst_parts_tick(Obj *e)
{
    Obj *owner;
    Vec3 *target;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 30;
    case 1:
        owner = e->owner;
        if (owner->subphase > 1 || owner->phase > 1) {
            object_destroy_and_unlink(e);
            return;
        }
        switch (e->subphase) {
        case 0:
            if (--e->timer <= 0) {
                e->subphase++;
                e->timer = 30;
                e->models[0]->active = 0;
                e->models[1]->active = e->models[2]->active = 1;
            }
            e->position.y += 1.0f;
            break;
        case 1:

            e->models[1]->scale.x += (effect_owner_burst_part_scales[0].x - 1.0f) / 30.0f;
            e->models[1]->scale.y += (effect_owner_burst_part_scales[0].y - 1.0f) / 30.0f;
            e->models[1]->scale.z += (effect_owner_burst_part_scales[0].z - 1.0f) / 30.0f;
            e->models[2]->scale.x += (effect_owner_burst_part_scales[1].x - 1.0f) / 30.0f;
            e->models[2]->scale.y += (effect_owner_burst_part_scales[1].y - 1.0f) / 30.0f;
            e->models[2]->scale.z += (effect_owner_burst_part_scales[1].z - 1.0f) / 30.0f;
            if (--e->timer <= 0)
                e->phase++;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void effect_spawn_owner_burst(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(13, player_effect_model_banks[owner->id]))) != 0) {
        o->id = owner->id;
        o->position = owner->position;
        o->head.callback = effect_owner_burst_parts_tick;
        o->variant = -1;
        o->position.x += ((float)(rand() % 201) + -100.0f) * 1.0f;
        o->position.z += ((float)(rand() % 201) + -100.0f) * 1.0f;
        o->position.y += 64.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->enabled = 1;
        o->flags = 15;
        o->kind = 33;
        model_bank_bind_part_origin(o->models[0], 0, 13, player_effect_model_banks[o->id]);
        o->models[0]->active = 1;
        o->models[0]->flags = 15;
        model_bank_bind_part_origin(o->models[1], 1, 13, player_effect_model_banks[o->id]);
        o->models[1]->active = 0;
        o->models[1]->flags = 31;
        o->models[1]->scale.x = o->models[1]->scale.y = o->models[1]->scale.z = 1.0f;
        model_bank_bind_part_origin(o->models[2], 2, 13, player_effect_model_banks[o->id]);
        o->models[2]->active = 0;
        o->models[2]->flags = 31;
        o->models[2]->scale.x = o->models[2]->scale.y = o->models[2]->scale.z = 1.0f;
        o->owner = owner;
    }
}
