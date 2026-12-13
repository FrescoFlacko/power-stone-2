/* @unit 0c126c4c-0c127068 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_actor.h"
typedef ObjectPosition Model;
typedef struct {
    signed char visible;
    char pad1[103];
    Vec3 *follow;
    Vec3 position;
    Ang3 angle;
    char pad132[12];
    Vec3 velocity;
    Ang3 spin;
} Shard;
typedef struct Effect Effect;
struct Effect {
    char pad0;
    signed char player;
    char pad2[2];
    void (*callback)(Effect *);
    char pad8[8];
    GamePlayer *owner;
    signed char state, phase;
    char pad22[6];
    short timer, ticks, shown;
    char pad34[6];
    Vec3 position;
    Ang3 angle;
    char pad64[104];
    signed char visible, priority;
    char pad170[2];
    short mask;
    char pad174[18];
    int count;
    Shard *shards[8];
};
extern GamePlayer player_table[];
extern int player_effect_model_banks[];
extern Vec3 action_orbit_shard_zero_position;
extern Ang3 action_orbit_shard_zero_angle;
extern int model_bank_bind_single_part(Shard *, int, int, int);
extern void object_destroy_and_unlink(Effect *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void *object_create_with_initializer(int, int, int);
extern int rand(void);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);

void action_orbit_shard_tick(Effect *e);

void action_orbit_shard_spawn(GamePlayer *owner)
{
    Effect *e;
    int i;
    if (!((e = object_create_with_initializer(5, 1, 4)) != 0))
        return;
    for (i = 0; i < e->count; i++)
        model_bank_bind_single_part(e->shards[i], i + 1, 14,
                                    player_effect_model_banks[owner->player]);
    e->visible = 1;
    e->mask = 15;
    e->priority = owner->mode;
    e->owner = owner;
    e->callback = action_orbit_shard_tick;
    e->player = owner->player;
    e->position = action_orbit_shard_zero_position;
    e->angle = action_orbit_shard_zero_angle;
    e->timer = 80;
}

void action_orbit_shard_tick(Effect *e)
{
    int i;
    long angle;
    Shard *q;
    GamePlayer *player;
    if (e->owner->action != 20) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->state) {
    case 0:
        ++e->state;
        for (i = 0; i < e->count; ++i) {
            Shard *part = e->shards[i];
            part->follow = &((Model *)e->owner->models[12])->position;
        }
    case 1:
        switch (e->phase) {
        case 0:
            --e->timer;
            if (e->timer != 0)
                break;
            e->phase++;
            for (i = 0; i < e->count; ++i) {
                q = e->shards[i];
                matrix_extract_origin_thunk(
                    &((Model *)player_table[e->player].models[12])->position, &q->position);
                q->follow = 0;
                angle = player_table[e->player].heading + ((rand() % 16) * 1024);
                q->velocity.x = math_sin_angle16(angle) * 2.0f;
                q->velocity.z = math_cos_angle16(angle) * 2.0f;
                q->velocity.y = -1.0f;
                q->spin.x = (int)((((float)((rand() % 16) - 8)) * 65536.0f) / 360.0f);
                q->spin.y = (int)((((float)((rand() % 16) - 8)) * 65536.0f) / 360.0f);
                q->spin.z = (int)((((float)((rand() % 16) - 8)) * 65536.0f) / 360.0f);
            }
            e->timer = 30;
            e->ticks = 0;
            e->shown = 1;
            break;
        case 1:
            ++e->ticks;
            if ((e->ticks % 8) == 0) {
                ++e->shown;
                if (e->shown > e->count)
                    e->shown = e->count;
            }
            for (i = 0; i < e->shown; ++i) {
                q = e->shards[i];
                vector3_add(&q->position, &q->position, &q->velocity);
                q->angle.x += q->spin.x;
                q->angle.y += q->spin.y;
                q->angle.z += q->spin.z;
            }
            --e->timer;
            if (e->timer != 0)
                break;
            for (i = 0; i < e->count; ++i) {
                q = e->shards[i];
                angle = player_table[e->player].heading + ((rand() % 16) * 1024);
                q->velocity.x = math_sin_angle16(angle) * 2.0f;
                q->velocity.z = math_cos_angle16(angle) * 2.0f;
            }
            e->timer = 10;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
