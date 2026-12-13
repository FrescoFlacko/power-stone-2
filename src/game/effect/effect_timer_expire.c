/* @unit 0c12fed4-0c130364 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
extern short effect_homing_shard_retarget_delays[];
/* Homing shard effect: its hit/retarget timer, the homing update, the shard spawner and the burst that releases
   seven shards around the parent's heading. */
typedef ModelPart Model;
typedef struct Resource {
    char pad0[140];
    int *attachment;
} Resource;
typedef struct Effect {
    char pad0;
    signed char player;
    char pad2[2];
    void (*update)(struct Effect *);
    char pad8[8];
    struct Effect *parent;
    signed char state, phase;
    char pad16[6];
    short timer, type, delay;
    char pad22[6];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale;
    Vec3 velocity;
    char pad58[12];
    char anchor[68];
    signed char visible;
    unsigned char alpha;
    char padaa[2];
    short layer;
    char padae[22];
    Model *model;
    char padc8[105];
    signed char hit;
    char pad132[0x404 - 0x132];
    int active;
    char pad408[0x375a - 0x408];
    signed char mode;
} Effect;
extern GamePlayer player_table[];
extern Vec3 effect_homing_shard_zero_angles, effect_homing_shard_unit_scale;
extern char effect_homing_shard_left_offset[], effect_homing_shard_right_offset[];
extern Resource *player_effect_model_banks[];
extern void object_destroy_and_unlink(Effect *);
extern float vector3_normalize_and_get_length(Vec3 *);
extern int math_atan2_angle16(float, float);
extern float _builtin_sqrtf(float);
extern void actor_select_player_animation(Effect *, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern Effect *object_create_with_initializer(int, int, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void collision_body_config_set(Effect *, signed char, signed char, signed char, int, int,
                                      int, int);
extern int model_bank_bind_single_part(Model *, int, int, Resource *);
extern void render_spawn_owner_attachment(signed char, void *, Effect *, int, int, int, char *,
                                          char *);
extern void player_voice_play(Effect *, int);

int effect_homing_shard_retarget_due(Effect *effect)
{
    if (effect->active != 0 && effect->type >= 3) {
        effect->active = 0;
        effect->timer = 0x384;
        return 1;
    }
    if (--effect->delay <= 0) {
        effect->delay = (effect_homing_shard_retarget_delays)[effect->type];
        return 1;
    }
    return 0;
}

void effect_homing_shard_update(Effect *p)
{
    Vec3 target;

    float x, z;
    switch (p->state) {
    case 0:
        if ((signed char)effect_homing_shard_retarget_due(p)) {
            if (p->parent->state) {
                p->state++;
                break;
            }
            if (++p->type > 3) {
                p->state++;
                break;
            }
            target = player_table[p->player].aim;
            p->velocity.x = target.x - p->position.x;
            p->velocity.y = target.y - p->position.y;
            p->velocity.z = target.z - p->position.z;
            vector3_normalize_and_get_length(&p->velocity);
            if (p->velocity.z == 0.0f)
                p->velocity.z = 0.00001f;
            x = p->velocity.x;
            z = p->velocity.z;
            p->pitch = math_atan2_angle16(-p->velocity.y, _builtin_sqrtf(x * x + z * z));
            if (p->pitch > 4004)
                p->pitch = 4004;
            if (p->pitch < -4004)
                p->pitch = -4004;
            p->heading = math_atan2_angle16(p->velocity.x, p->velocity.z);
            p->velocity.x *= 37.0f;
            p->velocity.y *= 37.0f;
            p->velocity.z *= 37.0f;
        }
        if (p->timer % 30 == 0)
            actor_select_player_animation(p, 99);
        vector3_add_in_place(&p->position, &p->velocity);
        p->model->rotation.x += 5461;
        if (++p->timer >= 900)
            p->state++;
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}

void effect_spawn_homing_shard(Effect *parent, int angle, signed char variant)
{
    Effect *e;
    if ((e = object_create_with_initializer(1, 0, 1)) == 0)
        return;
    e->player = parent->player;
    e->visible = 1;
    e->layer = 7;
    e->alpha = 33;
    e->state = 0;
    e->phase = 0;
    e->timer = 0;
    e->type = 0;
    e->delay = 29;
    e->update = effect_homing_shard_update;
    e->parent = parent->parent;
    e->position = parent->position;
    *(Vec3 *)&e->pitch = effect_homing_shard_zero_angles;
    e->heading = angle;
    e->scale = effect_homing_shard_unit_scale;
    e->velocity.x = math_sin_angle16(e->heading) * 37.0f;
    e->velocity.z = math_cos_angle16(e->heading) * 37.0f;
    if (parent->parent->mode == 4)
        e->velocity.y = -((float)(variant + 1) * 10.0f);
    else
        e->velocity.y = (float)variant * 10.0f;
    collision_body_config_set(e, 1, 20, 0, 256, ~(1 << e->player), 0, 240);
    actor_select_player_animation(e, 99);
    model_bank_bind_single_part(e->model, 0, 2, player_effect_model_banks[e->player]);
    e->model->active = 1;
    e->model->flags = 11;
    e->model->rotation.z = 16384;
    render_spawn_owner_attachment(
        e->player, e->anchor, e, *player_effect_model_banks[e->player]->attachment, 900, 111,
        effect_homing_shard_left_offset, effect_homing_shard_right_offset);
}

void effect_travelling_emitter_update(Effect *e)
{
    int angle, n;
    switch (e->state) {
    case 0:
        switch (e->phase) {
        case 0:
            if (e->hit || e->active) {
                e->phase++;
                return;
            }
            if (++e->timer >= 10)
                e->phase++;
            vector3_add_in_place(&e->position, &e->velocity);
            e->model->rotation.x += 5461;
            break;
        default:
            angle = e->heading + 32768;
            for (n = 0; n < 7; n++) {
                angle += 8192;
                effect_spawn_homing_shard(e, angle, n % 2);
            }
            player_voice_play(e->parent, 33);
            e->state++;
            break;
        }
        break;
    default:
        e->visible = e->timer % 2;
        if (++e->timer >= 20)
            object_destroy_and_unlink(e);
        break;
    }
}
