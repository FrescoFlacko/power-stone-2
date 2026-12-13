/* @unit 0c12ebe4-0c12f304 @fill 00 -extra=a=400 */
#include "ps2_actor.h"
#include "ps2_math.h"
/* Nine-variant model envelopes: a factory choosing a model/scale record and the
 * starting timer, the per-variant fade/pulse/rotation dispatcher, and two
 * owner-anchored position helpers. */
typedef struct {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    float fade, tint_r, tint_g, tint_b;
} Model;
typedef struct Effect Effect;
struct Effect {
    signed char active, player;
    short pad2;
    void (*update)(Effect *);
    char pad08[8];
    GamePlayer *owner;
    signed char state, phase;
    char pad16[6];
    short timer, duration;
    char pad20[8];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale, velocity;
    char pad58[80];
    signed char draw, blend;
    char padaa[2];
    short mask;
    char padae[22];
    Model *models[5];
};
typedef struct {
    int model, bank, flags;
    Vec3 scale;
} EnvelopeRecord;
typedef struct {
    Effect *node;
    char pad4[0x3938 - 4];
} PlayerSlot;

extern EnvelopeRecord actor_model_envelope_records[];
extern int player_effect_model_banks[];
extern PlayerSlot player_table_node2[];
extern PlayerSlot game_player_objects_0c53256c[];
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Effect *);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
void actor_model_envelope_tick(Effect *e);
void actor_model_envelope_follow_owner_xz(Effect *e);
void actor_model_envelope_follow_player_node(Effect *e);

void actor_model_envelope_spawn(GamePlayer *owner, signed char variant)
{
    Effect *e;
    Model *m;
    if ((e = object_create_with_initializer(5, 0, 1)) == 0)
        return;
    e->player = owner->player;
    e->update = actor_model_envelope_tick;
    e->position = owner->position;
    e->velocity.x = e->velocity.y = e->velocity.z = 0;
    e->scale.x = e->scale.y = e->scale.z = 0;
    e->state = variant;
    e->phase = 0;
    e->draw = 1;
    e->mask = 31;
    e->blend = 33;
    m = e->models[0];
    model_bank_bind_single_part(m, actor_model_envelope_records[variant].model,
                                actor_model_envelope_records[variant].bank,
                                player_effect_model_banks[owner->player]);
    m->flags = 0x20f;
    m->fade = m->tint_r = m->tint_g = m->tint_b = 1.0f;
    e->scale = actor_model_envelope_records[variant].scale;
    e->owner = owner;
    switch (variant) {
    case 0:
        e->timer = 61;
        break;
    case 1:
        matrix_extract_origin_thunk(&player_table_node2[owner->player].node->position,
                                    &e->position);
        e->timer = 20;
        break;
    case 2:
        e->timer = 60;
        e->position.y = owner->height;
        break;
    case 3:
        e->timer = 60;
        break;
    case 4:
        e->timer = 30;
        e->position.y = owner->height;
        break;
    case 5:
        e->timer = 60;
        break;
    case 6:
        e->timer = 60;
        break;
    case 7:
        e->timer = 60;
        break;
    case 8:
        e->timer = 20;
        break;
    }
}

#define FADE3(m, d)                                      \
    (m)->tint_r = (float)e->timer / (d);                 \
    (m)->tint_g = (float)e->timer / (d);                 \
    if (!(((m)->tint_b = (float)e->timer / (d)) > 0.0f)) \
        e->state = 10;                                   \
    e->timer--
#define FADE1(m, d)                                    \
    if (!(((m)->fade = (float)e->timer / (d)) > 0.0f)) \
        e->state = 10;                                 \
    e->timer--

void actor_model_envelope_tick(Effect *e)
{
    Model *m = e->models[0];
    int pose = e->owner->action;
    if (pose == 26 || pose == 33 || pose == 20)
        goto update;
    e->state = -1;
update:
    switch (e->state) {
    case 0:
        switch (e->phase) {
        case 0:
            actor_model_envelope_follow_owner_xz(e);
            e->rotation.y += 0x800;
            if (--e->timer == 0) {
                e->timer = 30;
                e->phase++;
            }
            break;
        case 1:
            e->rotation.y += 0x800;
            FADE3(m, 30.0f);
            break;
        }
        break;
    case 1:
        switch (e->phase) {
        case 0:
            e->rotation.y += 0x4000;
            e->scale.x += 0.02f;
            e->scale.z += 0.02f;
            FADE3(m, 20.0f);
            break;
        }
        break;
    case 2:
        switch (e->phase) {
        case 0:
            e->duration = 2;
            e->phase++;
        case 1:
            e->scale.x += 0.5f;
            e->scale.z += 0.5f;
            if (--e->duration == 0) {
                e->duration = 2;
                e->phase++;
            }
            break;
        case 2:
            if (--e->duration == 0) {
                e->duration = 3;
                e->phase++;
            }
            break;
        case 3:
            e->scale.x -= 0.5f;
            e->scale.z -= 0.5f;
            if (--e->duration == 0) {
                e->duration = 2;
                e->phase++;
            }
            break;
        case 4:
            e->scale.x += 0.02f;
            e->scale.z += 0.02f;
            FADE3(m, 60.0f);
            break;
        }
        e->rotation.y += 0x200;
        break;
    case 3:
        switch (e->phase) {
        case 0:
            e->duration = 2;
            e->phase++;
        case 1:
            e->scale.x += 0.5f;
            e->scale.z += 0.5f;
            if (--e->duration == 0) {
                e->duration = 2;
                e->phase++;
            }
            break;
        case 2:
            if (--e->duration == 0) {
                e->duration = 3;
                e->phase++;
            }
            break;
        case 3:
            e->scale.x -= 0.5f;
            e->scale.z -= 0.5f;
            if (--e->duration == 0) {
                e->duration = 2;
                e->phase++;
            }
            break;
        case 4:
            e->scale.x += 0.02f;
            e->scale.z += 0.02f;
            FADE3(m, 60.0f);
            break;
        }
        e->rotation.y += 0x400;
        break;
    case 4:
        switch (e->phase) {
        case 0:
            e->rotation.y += 0x200;
            e->scale.x -= 0.01f;
            e->scale.z -= 0.01f;
            if (--e->timer == 0) {
                e->phase++;
                e->timer = 30;
            }
            break;
        case 1:
            e->rotation.y += 0x400;
            e->scale.x -= 0.02f;
            e->scale.z -= 0.02f;
            FADE1(m, 30.0f);
            break;
        }
        break;
    case 5:
        switch (e->phase) {
        case 0:
            e->rotation.y += 0x400;
            e->scale.x += 0.03f;
            e->scale.z += 0.03f;
            e->scale.y -= 0.01f;
            FADE1(m, 60.0f);
            break;
        }
        break;
    case 6:
        switch (e->phase) {
        case 0:
            e->scale.x -= 0.01f;
            e->scale.z -= 0.01f;
            e->scale.y += 0.01f;
            FADE1(m, 60.0f);
            break;
        }
        break;
    case 7:
        switch (e->phase) {
        case 0:
            e->velocity.x += 0.001f;
            e->velocity.y += 0.001f;
            e->velocity.z += 0.001f;
            e->scale.x += e->velocity.x;
            e->scale.y += e->velocity.y;
            e->scale.z += e->velocity.z;
            FADE3(m, 60.0f);
            break;
        }
        break;
    case 8:
        switch (e->phase) {
        case 0:
            actor_model_envelope_follow_player_node(e);
            e->scale.x -= 0.04f;
            e->scale.y += 0.02f;
            e->scale.z -= 0.04f;
            FADE3(m, 20.0f);
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void actor_model_envelope_follow_owner_xz(Effect *e)
{
    GamePlayer *o = e->owner;
    matrix_extract_origin_thunk(&player_table_node2[o->player].node->position, &e->position);
    e->position.x = o->position.x;
    e->position.z = o->position.z;
}

void actor_model_envelope_follow_player_node(Effect *e)
{
    GamePlayer *o = e->owner;
    matrix_extract_origin_thunk(&game_player_objects_0c53256c[o->player].node->position,
                                &e->position);
}
