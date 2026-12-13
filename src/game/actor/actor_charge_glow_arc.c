/* @unit 0c0f2ad4-0c0f2edc @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
extern GamePlayer player_table[];
#define player_table ((char *)player_table) /* this unit's view */

typedef struct {
    char pad0;
    signed char kind;
    char gap2[19];
    signed char state;
    signed char timer;
    char gap23[0xac - 23];
    unsigned short flags;
    char gapae[6];
    float at_b4;
    float at_b8;
    float at_bc;
    char gapc0[0x130 - 0xc0];
    unsigned char counter;
    char gap131;
    unsigned char mode;
    char gap133[0x160 - 0x133];
    float charge;
} Actor;


int actor_block_ready_predicate(GamePlayer *p);

void actor_reset_subphase_timer(Actor *p, int state)
{
    p->state = state;
    p->timer = 0;
}

void actor_charge_glow_mode_tick(Actor *obj)
{
    GamePlayer *block = (GamePlayer *)(player_table + (short)obj->kind * (short)0x3938);

    if (obj->mode) {
        obj->mode = 0;
        if (obj->charge <= 0.0f) {
            if (actor_block_ready_predicate(block)) {
                obj->charge = 1.0f;
                obj->counter = 10;
            } else {
                actor_reset_subphase_timer(obj, 3);
                return;
            }
        } else {
            obj->counter = 10;
        }
    }
    if (obj->counter) {
        obj->flags |= 0x200;
        obj->at_b4 = 1.0f;
        obj->at_b8 = obj->at_bc = 0.3f;
        obj->counter--;
    } else
        obj->flags &= ~0x200;
}

int actor_block_ready_predicate(GamePlayer *p)
{
    if (p->phase == 0 && p->action == 7 && p->move == 4)
        return 1;
    return 0;
}

typedef struct {
    Vec3 position;
    Ang3 rotation;
} Pose;
typedef struct {
    char pad[0x82];
    unsigned char motion;
    char pad83[0x8c - 0x83];
    float frame;
} Animation;
typedef struct {
    char pad[0x2c];
    int busy;
} Logic;
typedef ModelPart Bone;
typedef struct {
    char pad[0xf4];
    Bone *bone;
    char padf8[0x118 - 0xf8];
    Animation *animation;
    char pad11c[0x38f8 - 0x11c];
    Logic logic;
} Player;
typedef struct {
    char pad0;
    signed char kind;
    char pad2[18];
    signed char phase_14, phase, phase_16;
    char pad17[5];
    short timer;
    char pad1e[2];
    short yaw_step, pitch_step;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    char pad40[12];
    Vec3 velocity;
    char pad58[12];
    char matrix[0xa4 - 0x64];
    float *attachment;
    signed char visible;
} Shard;

extern const Ang3 stage_effect_pose[2];
#define stage_effect_pose ((Pose *)stage_effect_pose) /* this unit's view */
extern void player_sfx_play_at(int, int, Vec3 *);
extern void matrix_extract_translation_vec3(void *, Vec3 *);
extern void vec3_transform_vector_with_matrix(Vec3 *, void *);
extern int math_atan2_angle16(float, float);
extern float math_signed_sqrt(float);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void effect_spawn_radial_debris(int, Vec3 *);
extern void object_destroy_and_unlink(Shard *);

void actor_charge_glow_arc_update(Shard *o)
{
    Player *player = (Player *)(player_table + (short)o->kind * (short)0x3938);
    Logic *logic = &player->logic;
    float x, z, duration, fall;
    Vec3 direction;

    switch (o->phase_14) {
    case 0:
        o->phase_14++;
        o->visible = 1;
        actor_reset_subphase_timer((Actor *)o, 0);
    }
    actor_charge_glow_mode_tick((Actor *)o);
    switch (o->phase) {
    case 0:
        switch (o->phase_16) {
        case 0:
            o->phase_16++;
            o->attachment = 0;
            o->position = stage_effect_pose[0].position;
            o->rotation = stage_effect_pose[0].rotation;
        case 1:
            if (!actor_block_ready_predicate((GamePlayer *)player))
                break;
            if (player->animation->motion != 6)
                return;
            if (player->animation->frame < 41.0f)
                break;
            actor_reset_subphase_timer((Actor *)o, 1);
            return;
        }
        break;
    case 1:
        switch (o->phase_16) {
        case 0:
            o->phase_16++;
            player_sfx_play_at(o->kind, 29, &o->position);
            o->attachment = player->bone->transform;
            o->position = stage_effect_pose[1].position;
            o->rotation = stage_effect_pose[1].rotation;
        case 1:
            if (actor_block_ready_predicate((GamePlayer *)player)) {
                if (player->animation->motion != 7)
                    return;
                if (player->animation->frame < 11.0f)
                    break;
            }
            actor_reset_subphase_timer((Actor *)o, 2);
            return;
        }
        break;
    case 2:
        switch (o->phase_16) {
        case 0:
            o->phase_16++;
            o->attachment = 0;
            matrix_extract_translation_vec3(o->matrix, &o->position);
            direction.x = direction.y = 0.0f;
            direction.z = 1.0f;
            vec3_transform_vector_with_matrix(&direction, o->matrix);
            o->rotation.y = math_atan2_angle16(direction.x, direction.z);
            x = direction.x;
            z = direction.z;
            o->rotation.x = math_atan2_angle16(-direction.y, math_signed_sqrt(x * x + z * z));
            duration = 30.0f;
            fall = (o->position.y - stage_effect_pose[0].position.y + 675.0f) * 2.0f;
            fall /= 1.5f;
            fall = math_signed_sqrt(fall);
            duration += fall;
            o->timer = duration;
            o->yaw_step = (stage_effect_pose[0].rotation.y - o->rotation.y) / duration;
            o->pitch_step = (stage_effect_pose[0].rotation.x - o->rotation.x) / duration;
            o->velocity.x = (stage_effect_pose[0].position.x - o->position.x) / duration;
            o->velocity.z = (stage_effect_pose[0].position.z - o->position.z) / duration;
            o->velocity.y = 45.0f;
        case 1:
            vector3_add(&o->position, &o->position, &o->velocity);
            o->velocity.y -= 1.5f;
            o->rotation.y += o->yaw_step;
            o->rotation.x += o->pitch_step;
            if (--o->timer > 0)
                break;
            actor_reset_subphase_timer((Actor *)o, 0);
            return;
        }
        break;
    case 3:
        audio_send_indexed_command_pair(52, &o->position);
        effect_spawn_radial_debris(o->kind, &o->position);
        logic->busy = 0;
        object_destroy_and_unlink(o);
        break;
    }
}
