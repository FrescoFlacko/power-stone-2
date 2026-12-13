/* @unit 0c13f14c-0c13f398 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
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
    signed char phase, subphase;
    char pad16[6];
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
    char pad260[38];
    short fade_frame;
};


typedef struct {
    char pad0;
    signed char id;
    char pad2[21];
    signed char cancel;
    char pad24[188];
    Model *anchor;
    char pad216[14101 - 216];
    signed char action;
} Owner;

extern Obj *object_create_with_initializer(int, int, int);
extern int player_effect_model_banks[];
extern void model_bank_bind_part_origin(Model *, int, int, int), object_destroy_and_unlink(Obj *),
    actor_select_player_animation(Obj *, int);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short),
    vec3_transform_vector_with_matrix(Vec3 *, float *);
void effect_anchor_beam_tick(Obj *);
void effect_anchor_beam_spawn(Owner *owner, int mask_owner)
{
    Obj *e;
    if ((e = object_create_with_initializer(1, 0, 1)) != 0) {
        e->enabled = 1;
        e->flags = 543;
        e->kind = 33;
        e->red = e->green = e->blue = 1.0f;
        e->id = owner->id;
        e->head.callback = effect_anchor_beam_tick;
        e->owner = (Obj *)owner;
        e->frame = owner->action;
        model_bank_bind_part_origin(e->models[0], 0, 4, player_effect_model_banks[e->id]);
        e->models[0]->active = 1;
        e->models[0]->flags = 33;
        e->owner = (Obj *)owner;
        e->scale.x = e->scale.y = e->scale.z = 0.0f;
        collision_body_config_set(e, 1, 49, 2, 256, mask_owner == 0 ? 0 : ~(1 << e->id), 0, 0);
        actor_select_player_animation(e, 26);
    }
}
void effect_anchor_beam_frame_cycle(Obj *e)
{
    if (--e->delay < 0) {
        e->delay = 4;
        if (++e->index > 5)
            e->index = 0;
        model_bank_bind_part_origin(e->models[0], e->index, 4, player_effect_model_banks[e->id]);
    }
}
void effect_anchor_beam_tick(Obj *e)
{
    Owner *owner = (Owner *)e->owner;
    if (owner->action != e->frame) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 10;
    case 1:
        switch (e->subphase) {
        case 0:
            if (owner->cancel)
                e->timer = 0;
            if (--e->timer <= 0) {
                e->subphase++;
                e->fade_frame = 0;
            } else {
                e->scale.z += .019999999552965164f;
                e->velocity.z += 20.0f;
                e->position.y = 0.0f;
                e->position.x = 0.0f;
                e->position.z = e->velocity.z;
                vec3_transform_vector_with_matrix(&e->position, owner->anchor->transform);
            }
            break;
        default:
            e->red -= .10000000149011612f;
            e->green = e->blue = e->red;
            if (!(e->red > 0.0f)) {
                e->blue = 0.0f;
                e->green = 0.0f;
                e->red = 0.0f;
                e->phase++;
            }
            break;
        }
        effect_anchor_beam_frame_cycle(e);
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
