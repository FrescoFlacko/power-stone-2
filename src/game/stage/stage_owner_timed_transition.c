/* @unit 0c0e8790-0c0e8d48 @fill 00 -extra=a=400 */
#include "ps2_item.h"
#include "ps2_math.h"
typedef Vec3 Vector;

typedef struct Actor {
    char pad0;
    signed char group, kind;
    char pad3[13];
    struct Actor *parent;
    signed char phase, subphase;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vector position;
    int ax, ay, az;
    float scale_x, scale_y, scale_z;
    char pad4c[24];
    Vector anchor_position;
    char pad70[52];
    Vector *anchor;
    signed char visible, priority, enabled;
    char padab;
    short flash;
    char padae[120];
    signed char spin;
    char pad127[3];
    short rotation[3]; /* x, y, z */
    char pad130[48];
    float height;
    char pad164[696];
    unsigned char animation;
    signed char mode;
    char pad41e[2];
    short height_int;
    char pad422;
    signed char slot;
    unsigned char sound;
} Actor;

typedef struct {
    int owner;
    Vector position;
    int angle;
} Entry;

typedef struct {
    signed char value;
    char rest[51];
} Attr;

extern Entry stage_turnstile_item_placements[];
extern Actor *stage_anchor_objects[];
extern Attr item_definition_anims[];

extern ItemLifeColumn item_definition_values[];

void object_destroy_and_unlink(Actor *);
int item_apply_model_and_clear_masks(Actor *, int);
void item_enter_state(Actor *, int, int);
void matrix_extract_translation_vec3(Vector *, Vector *);
void effects_spawn_configured_burst(Vector *, int, int, int);
int item_spawn_random_thrown(Vector *, int, int);
void effect_spawn_at_position(int, Vector *);
void item_animation_flags_clear(Actor *);
void item_dispatch_ground_motion(Actor *);
void item_attach_to_player_slot(Actor *);
void item_held_variant_dispatch(Actor *);
void item_recoil_arc_dispatch(Actor *);
void item_floor_anim_kind_dispatch(Actor *);
void item_floor_kind_dispatch(Actor *);

void stage_turnstile_reset_tick(Actor *e)
{
    Entry *table = stage_turnstile_item_placements;
    Actor *owner = stage_anchor_objects[table[e->kind].owner];

    switch (e->subphase) {
    case 0:
        e->rotation[0] = e->rotation[2] = 0;
        e->rotation[1] = 0;
        e->visible = 0;
        e->subphase++;
        /* Fall through. */
    case 1:
        if (!owner) {
            object_destroy_and_unlink(e);
            return;
        }
        if (!owner->subphase) {
            item_enter_state(e, 1, e->group);
            return;
        }
        if (owner->subphase == 1) {
            e->position = table[e->kind].position;
            e->timer = 0;
            break;
        }
        if (e->timer <= 0) {
            item_enter_state(e, 2, e->group);
            matrix_extract_translation_vec3(&e->anchor_position, &e->position);
            e->anchor = 0;
            e->visible = 1;
            item_apply_model_and_clear_masks(e, item_definition_anims[e->animation].value);
            e->enabled = 1;
            break;
        }
        e->visible = (e->timer & 4) >> 2;
        --e->timer;
        break;
    }
}

void stage_owner_timed_transition_tick(Actor *e)
{
    Entry *table = stage_turnstile_item_placements;
    Actor *parent = stage_anchor_objects[table[e->kind].owner];
    switch (e->subphase) {
    case 0:
        e->timer = 300;
        e->visible = 0;
        e->position = table[e->kind].position;
        e->ay = table[e->kind].angle;
        if (!parent) {
            object_destroy_and_unlink(e);
            return;
        }
        e->anchor = &parent->anchor_position;
        e->subphase++;
        e->az = 0;
        e->ax = 0;
        item_apply_model_and_clear_masks(e, item_definition_anims[e->animation].value);
        e->rotation[0] = e->rotation[2] = 0;
        e->rotation[1] = 0;
    case 1:
        if (!parent) {
            object_destroy_and_unlink(e);
            return;
        }
        if (!parent->subphase)
            e->timer = 120;
        if (--e->timer <= 0 && parent->subphase) {
            item_enter_state(e, 0, e->group);
            e->rotation[0] = e->rotation[2] = 0;
            e->rotation[1] = 0;
            e->timer = 60;
        }
        break;
    }
}

void stage_turnstile_pickup_burst(Actor *e)
{
    effects_spawn_configured_burst(&e->position, 12, -1, 1);
    item_enter_state(e, 1, e->group);
    item_apply_model_and_clear_masks(e, item_definition_anims[e->animation].value);
    e->rotation[0] = e->rotation[2] = 0;
    e->rotation[1] = 0;
    e->flash = 15;
    e->enabled = 0;
    e->visible = 0;
    item_spawn_random_thrown(&e->position, 0, 0);
}

void stage_turnstile_pickup_effect(Actor *e)
{
    effect_spawn_at_position(3, &e->position);
    item_enter_state(e, 1, e->group);
    item_apply_model_and_clear_masks(e, item_definition_anims[e->animation].value);
    e->rotation[0] = e->rotation[2] = 0;
    e->rotation[1] = 0;
    e->flash = 15;
    e->enabled = 0;
    e->visible = 0;
}

void stage_turnstile_pickup(Actor *e)
{
    item_enter_state(e, 1, e->group);
    item_apply_model_and_clear_masks(e, item_definition_anims[e->animation].value);
    e->rotation[0] = e->rotation[2] = 0;
    e->rotation[1] = 0;
    e->flash = 15;
    e->enabled = 0;
    e->visible = 0;
}

void stage_turnstile_item_tick(Actor *e)
{
    switch (e->phase) {
    case 0:
        switch (e->subphase) {
        case 0:
            e->visible = 0;
            e->subphase++;
            break;
        case 1:
            e->animation = 195;
            e->sound = 11;
            if (!stage_anchor_objects[stage_turnstile_item_placements[e->kind].owner]->subphase)
                item_enter_state(e, 1, e->group);
            else
                item_enter_state(e, 0, e->group);
            item_apply_model_and_clear_masks(e, item_definition_anims[e->animation].value);
            item_animation_flags_clear(e);
            e->height_int = e->height = item_definition_values[e->animation].life;
            e->slot = -1;
            e->position = stage_turnstile_item_placements[e->kind].position;
            e->ay = stage_turnstile_item_placements[e->kind].angle;
            e->anchor = &stage_anchor_objects[stage_turnstile_item_placements[e->kind].owner]
                             ->anchor_position;
            e->timer = 2;
            e->scale_x = e->scale_y = e->scale_z = 1.0f;
            e->ax = e->az = 0;
            e->phase++;
            e->spin = 0;
            break;
        }
        break;
    case 1:
        break;
    default:
        return;
    }
    switch (e->mode) {
    case 0:
        stage_turnstile_reset_tick(e);
        break;
    case 1:
        stage_owner_timed_transition_tick(e);
        break;
    case 2:
        item_dispatch_ground_motion(e);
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
        stage_turnstile_pickup_burst(e);
        break;
    case 3:
        stage_turnstile_pickup_effect(e);
        break;
    case 11:
        stage_turnstile_pickup(e);
        break;
    }
}
