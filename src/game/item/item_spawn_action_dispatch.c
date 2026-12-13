/* @unit 0c0cc064-0c0cc8b0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
typedef Ang3s Angles;
typedef struct Item Item;
typedef struct {
    char pad0[6];
    unsigned char kind;
} Target;
typedef struct {
    char pad0[108];
    float x, y, z;
    int spin;
} Part;
typedef struct {
    unsigned char kind;
    signed char count, delay;
    char pad3;
    short timer;
} ItemExtra;
struct Item {
    signed char active, player, variant;
    char pad3[13];
    void *owner;
    signed char phase, state, substate, step;
    char pad24[3];
    signed char action;
    short timer;
    char pad30[10];
    Vec3 position;
    int pitch, yaw, roll;
    Vec3 scale, velocity, acceleration, model_position;
    char pad112[52];
    void *anchor;
    signed char visible, mode;
    short pad170;
    short flags;
    char pad174[18];
    int model_count;
    Part *models[16];
    char pad260[38];
    Angles angles;
    char pad304[2];
    signed char touched;
    char pad307[45];
    float lift;
    char pad356[692];
    Target *target;
    unsigned char kind;
    char pad1053[5];
    signed char hits;
    char pad1059;
    signed char particle_count;
    char pad1061[3];
    ItemExtra extra;
};
extern int item_enter_state(Item *, int, int);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void effects_spawn_configured_burst(void *, int, int, int);
extern int item_spawn_random_thrown(Vec3 *, int, int), rand(void);
extern void effect_spawn_at_position(int, Vec3 *);

typedef struct {
    char reserved[18];
    signed char model;
    char tail[33];
} ItemKind;
extern ItemKind item_definitions[];
extern Vec3 item_rising_release_model_drifts[];
extern int object_pool_free_count;
extern GameState game_state;
extern void item_dispatch_ground_motion(Item *);
extern void actor_add_score_meter(int, int);
extern void audio_play_default_positioned_effect(int, Vec3 *);
extern void effect_spawn_raised_owner_marker(Item *);
extern int item_spawn_by_type(int, int, int, Vec3 *, int);
extern void stage_slot_transfer_actor(Item *, int);
extern Item *item_toss_spawn_reward(int, int, Vec3 *, int);
extern int item_surface_contact_kind(Item *);

void item_emit_spawn_particles(Item *p)
{
    int i;
    for (i = 0; i < p->particle_count; ++i)
        item_toss_spawn_reward(2, 0, &p->position, 0);
}

void item_update_spawn_action(Item *actor)
{
    register float zero = 0.0f;
    int (*set_state)(Item *, int, int) = item_enter_state;
    ItemKind *kinds = item_definitions;
    int (*apply_model)(Item *, int) = item_apply_model_and_clear_masks;
    register Item *p = actor;
    switch (p->action) {
    case 0:
        p->visible = 1;
        p->velocity.x = p->velocity.z = p->velocity.y = p->acceleration.x = p->acceleration.z =
            p->acceleration.y = zero;
        if (p->variant == 0)
            apply_model(p, kinds[(unsigned short)p->kind].model);
        else
            apply_model(p, 69);
        goto activate;
    case 1:
        p->yaw += 1092;
        switch (p->substate) {
        case 0:
            p->velocity.y = 17.0f;
            ++p->substate;
            /* fall through */
        case 1:
            p->position.y += p->velocity.y;
            if (!(p->position.y < 1000.0f))
                ++p->substate;
            break;
        case 2:
            goto reset;
        }
        break;
    case 2:
        switch (p->substate) {
        case 0:
            p->velocity.y = 3.0f;
            ++p->substate;
            /* fall through */
        case 1:
            if (!(0.0f > (p->position.y += p->velocity.y)))
                ++p->substate;
            break;
        case 2:
        reset:
            p->velocity.x = p->velocity.z = p->velocity.y = p->acceleration.x = p->acceleration.z =
                p->acceleration.y = zero;
            apply_model(p, p->variant == 0 ? kinds[(unsigned short)p->kind].model : 69);
        activate:
            set_state(p, 2, p->player);
            break;
        }
        break;
    case 3:
        set_state(p, 1, p->player);
        break;
    case 7:
        switch (p->substate) {
        case 0:
            apply_model(p, kinds[(unsigned short)p->kind].model);
            p->velocity.y = zero;
            p->acceleration.y = -2.0f;
            p->timer = 120;
            ++p->substate;
            /* fall through */
        case 1:
            if (item_surface_contact_kind(p))
                p->velocity.y = zero;
            p->position.y += p->velocity.y;
            p->velocity.y += p->acceleration.y;
            if (--p->timer <= 0)
                set_state(p, 9, 0);
            break;
        }
        break;
    }
}

/* The phase dispatcher passes the item, but this hook does not consume it. */
void item_spawn_phase_idle_noop()
{
}

void item_ground_spawn_trigger_tick(Item *e)
{
    ItemExtra *x = &e->extra;
    int kind;
    item_dispatch_ground_motion(e);
    if (!game_state.stage && game_state.position_set == 1)
        e->yaw += 0x444;
    switch (e->substate) {
    case 0:
        item_apply_model_and_clear_masks(
            e, e->variant == 0 ? item_definitions[(unsigned short)e->kind].model : 69);
        ++e->substate;
    case 1:
        if (!e->variant) {
            if (!e->hits && !e->touched)
                return;
            if (e->hits & 1)
                kind = 0;
            else if (e->hits & 2)
                kind = 1;
            else if (e->hits & 4)
                kind = 2;
            else
                kind = 3;
            actor_add_score_meter(kind, 1);
            item_enter_state(e, 9, 0);
            return;
        }
        if (--x->timer <= 0) {
            e->timer = 0;
            ++e->substate;
            return;
        }
        if (e->hits) {
            item_enter_state(e, 9, 0);
            return;
        }
        if (x->delay) {
            if (--x->delay <= 0)
                e->touched = 0;
        }
        if (!e->touched || x->delay)
            return;
        if (e->target) {
            if (e->target->kind == 7 || x->count >= 5) {
                if (!(e->lift > 0.0f)) {
                    item_enter_state(e, 11, 0);
                    return;
                }
            }
        }
        ++x->count;
        x->delay = 10;
        break;
    case 2:
        e->visible = e->timer % 2;
        if (++e->timer >= 10)
            item_enter_state(e, 11, 0);
        break;
    }
}

void item_rising_spawn_release_tick(Item *e)
{
    ItemExtra *x = &e->extra;
    float gravity = -2.0f;
    int hit, i, child;
    switch (e->step) {
    case 0:
        item_apply_model_and_clear_masks(
            e, e->variant == 0 ? item_definitions[(unsigned short)e->kind].model : 69);
        e->angles.y = 0;
        e->velocity.y = 0.0f;
        e->acceleration.y = gravity;
        ++e->step;
    case 1:
        if ((hit = item_surface_contact_kind(e)) != 0) {
            if (hit == 2) {
                item_enter_state(e, 3, e->player);
                return;
            }
            e->velocity.y = 0.0f;
            e->acceleration.y = gravity;
        }
        e->position.y += e->velocity.y;
        e->velocity.y += e->acceleration.y;
        if (!e->variant) {
            switch (e->substate) {
            case 0:
                e->timer = 0;
                e->velocity.y = item_rising_release_model_drifts[1].y;
                audio_play_default_positioned_effect(36, &e->position);
                if (x->kind == 193) {
                    audio_play_default_positioned_effect(17, &e->position);
                    effect_spawn_raised_owner_marker(e);
                    e->owner = 0;
                }
                ++e->substate;
            case 1:
                e->models[4]->spin += 728;
                if (e->timer < 20) {
                    for (i = 0; i < 3; ++i) {
                        e->models[i]->x += item_rising_release_model_drifts[i].x;
                        e->models[i]->y += e->velocity.y;
                        e->models[i]->z += item_rising_release_model_drifts[i].z;
                    }
                    e->velocity.y += -0.4f;
                }
                if (++e->timer > 25) {
                    e->timer = 20;
                    ++e->substate;
                }
                break;
            case 2:
                if (object_pool_free_count > 5) {
                    if (e->action != 7) {
                        if (child =
                                item_spawn_by_type(x->kind, e->particle_count, 0, &e->position, -1),
                            child != 0) {
                            e->owner = (void *)child;
                            stage_slot_transfer_actor(e, child);
                            x->kind = 0;
                        } else {
                            x->kind = 0;
                        }
                    } else
                        item_emit_spawn_particles(e);
                    e->timer = 0;
                    ++e->substate;
                } else if (--e->timer <= 0) {
                    e->timer = 0;
                    ++e->substate;
                }
                break;
            case 3:
                e->visible = e->timer % 2;
                if (++e->timer >= 10)
                    item_enter_state(e, 11, 0);
                break;
            }
        } else {
            switch (e->substate) {
            case 0:
                e->timer = 0;
                audio_play_default_positioned_effect(36, &e->position);
                ++e->substate;
            case 1:
                e->models[1]->y += 1.3f;
                if (++e->timer > 30) {
                    e->timer = 20;
                    ++e->substate;
                }
                break;
            case 2:
                if (object_pool_free_count > 5) {
                    child = item_spawn_by_type(x->kind, e->particle_count, 0, &e->position, -1);
                    if (child) {
                        e->owner = (void *)child;
                        stage_slot_transfer_actor(e, child);
                    }
                    x->kind = 0;
                    e->timer = 0;
                    ++e->substate;
                } else if (--e->timer <= 0) {
                    e->timer = 0;
                    ++e->substate;
                }
                break;
            case 3:
                e->visible = e->timer % 2;
                if (++e->timer >= 10)
                    item_enter_state(e, 11, 0);
                break;
            }
        }
        break;
    }
}


extern int item_check_floor_drop(Item *);
extern void item_finish_ground_contact(Item *);
extern void item_attach_to_player_slot(Item *);
extern void item_held_variant_dispatch(Item *);
extern void item_recoil_arc_dispatch(Item *);
extern void item_floor_kind_dispatch(Item *);
extern void item_box_reveal_contents(Item *);
extern void stage_slot_enqueue_pending_value(int);
extern void item_release_slot_and_free(Item *);

void item_dispatch_spawn_phase(Item *e)
{
    ItemExtra *extra = &e->extra;
floor_check:
    item_check_floor_drop(e);
    switch (e->pad1053[0]) {
    case 0:
        item_update_spawn_action(e);
        break;
    case 1:
        item_spawn_phase_idle_noop(e);
        break;
    case 2:
        item_ground_spawn_trigger_tick(e);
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
    case 8:
        item_floor_kind_dispatch(e);
        break;
    case 9:
        item_rising_spawn_release_tick(e);
        break;
    case 10:
        item_box_reveal_contents(e);
        break;
    case 11:
        if (extra->kind == 193)
            stage_slot_enqueue_pending_value(e->particle_count);
        item_release_slot_and_free(e);
        break;
    }
}
