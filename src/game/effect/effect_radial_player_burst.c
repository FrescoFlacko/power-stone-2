/* @unit 0c133748-0c133aec @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
typedef struct {
    signed char first, second, radius;
} State;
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
    union {
        struct {
            signed char phase, subphase;
            char pad16[6];
            short timer, frame, delay, index;
            char pad24[4];
        } effect;
        struct {
            float alpha;
            Vec3 color;
        } render;
    } body;
    Vec3 position;
    struct {
        int x, y, z;
    } rotation;
    Vec3 scale;
    char pad4c[32];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[22];
    Obj *models[16];
    char pad104[792];
    State state;
};

extern Obj *object_create_with_initializer(int, int, int);
extern void effect_tick_radial_player_burst(Obj *);
extern int actor_heading_to_goal_point(GamePlayer *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int model_bank_bind_part_origin(Obj *, int, int, int);
extern void actor_select_player_animation(Obj *, int);
extern int player_effect_model_banks[];
extern Vec3 effect_radial_player_burst_scale;
extern GamePlayer player_table[];
#define PLAYER(e) (&player_table[(e)->id])
void effect_spawn_radial_player_burst(GamePlayer *owner, signed char variant, signed char radius)
{
    Obj *e, *m;
    GamePlayer *player;
    int heading;
    float distance;
    if ((e = object_create_with_initializer(1, 0, 1)) != 0) {
        e->id = owner->player;
        {
            signed char selected = variant;
            e->variant = selected;
        }
        e->flags = 31;
        e->kind = 33;
        e->head.callback = effect_tick_radial_player_burst;
        heading = actor_heading_to_goal_point(PLAYER(e));
        e->position.x = PLAYER(e)->position.x +
                        math_sin_angle16((unsigned short)(e->variant * 8192 + heading)) *
                            (distance = radius * 150 + 200);
        e->position.z = (player = PLAYER(e))->position.z +
                        math_cos_angle16((unsigned short)(e->variant * 8192 + heading)) * distance;
        e->position.y = owner->position.y;
        e->scale = effect_radial_player_burst_scale;
        e->body.effect.timer = (short)0;
        model_bank_bind_part_origin(e->models[0], 0, 3, player_effect_model_banks[e->id]);
        e->models[0]->active = 1;
        e->models[0]->head.model.flags = 31;
        m = e->models[0];
        m->model_scale.x = m->model_scale.y = m->model_scale.z = 1.0f;
        actor_select_player_animation(e, radius == 3 ? 103 : 100);
        {
            State *state = &e->state;
            state->first = state->second = 0;
            state->radius = radius;
        }
    }
}
void effect_spawn_radial_player_burst_ring(GamePlayer *owner, signed char radius)
{
    int i;
    for (i = 0; i < 8; i++)
        effect_spawn_radial_player_burst(owner, i, radius);
}

extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void object_destroy_and_unlink(Obj *);

void effect_radial_burst_advance_frame(Obj *e)
{
    State *state = &e->state;
    if (--state->first <= 0) {
        state->first = 2;
        if (++state->second > 5)
            state->second = 0;
        model_bank_bind_part_origin(e->models[0], state->second, 3,
                                    player_effect_model_banks[e->id]);
        e->models[0]->active = 1;
        e->models[0]->head.model.flags = 31;
    }
}

void effect_tick_radial_player_burst(Obj *e)
{
    State *state = &e->state;
    Obj *model;

    switch (e->body.effect.phase) {
    case 0:
        e->body.effect.phase++;
        e->enabled = 1;
        e->body.effect.timer = 10;
        collision_body_config_set(e, 1, 52, 2, 256, ~(1 << e->id), 0, 0);
        /* fall through */
    case 1:
        effect_radial_burst_advance_frame(e);
        if ((e->scale.y += 0.1f) > 1.0f)
            e->scale.y = 1.0f;
        e->rotation.y += 0x5555;
        e->rotation.y &= 0xffff;
        if (--e->body.effect.timer == 0) {
            e->body.effect.phase++;
            e->body.effect.timer = 10;
            if (e->variant == 0 && state->radius < 3)
                effect_spawn_radial_player_burst_ring((GamePlayer *)e, state->radius + 1);
            e->models[0]->head.model.flags = 543;
            model = e->models[0];
            model->body.render.color.x = model->body.render.color.y = model->body.render.color.z =
                1.0f;
        }
        break;
    case 2:
        if (--e->body.effect.timer < 0)
            e->body.effect.phase++;
        e->rotation.y += 0x5555;
        e->rotation.y &= 0xffff;
        e->models[0]->body.render.color.x -= 0.08f;
        if (e->models[0]->body.render.color.x < 0.0f)
            e->models[0]->body.render.color.x = 0.0f;
        model = e->models[0];
        model->body.render.color.y = model->body.render.color.z = model->body.render.color.x;
        e->scale.x -= 0.05f;
        if (e->scale.x < 0.0001f)
            e->scale.x = 0.0001f;
        e->scale.z -= 0.05f;
        if (e->scale.z < 0.0001f)
            e->scale.z = 0.0001f;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
