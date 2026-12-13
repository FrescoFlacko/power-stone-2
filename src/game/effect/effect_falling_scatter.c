/* @unit 0c12d85c-0c12db58 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef Rgba Color;
typedef ModelPartMotion Model;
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
    char pad260[42];
    short collision;
    char pad304;
    signed char hit;
};


typedef struct {
    short base, range;
} RadiusRange;
extern GamePlayer player_table[];
extern RadiusRange effect_falling_scatter_radius_ranges[];
extern int player_effect_model_banks[];
extern Obj *object_create_with_initializer(int, int, int);
extern void model_bank_bind_part_origin(Model *, int, int, int), object_destroy_and_unlink(Obj *),
    collision_body_config_set(Obj *, int, int, int, int, int, int, int),
    actor_select_player_animation(Obj *, int), matrix_extract_origin_thunk(void *, Vec3 *),
    effect_spawn_scatter_debris(Obj *, int), player_voice_play(Obj *, int);
extern int rand(void), collision_region_list_has_entries(Obj *);
extern float math_sin_angle16(int), math_cos_angle16(int);
void effect_tick_falling_scatter(Obj *);
void effect_spawn_falling_scatter(Obj *owner, signed char kind)
{
    Obj *e;
    int angle;
    float radius;
    if (!(e = object_create_with_initializer(1, 0, 1)))
        return;
    e->id = owner->id;
    e->head.callback = effect_tick_falling_scatter;
    e->position = owner->position;
    e->rotation = owner->rotation;
    e->velocity.x = e->velocity.y = e->velocity.z = 0.0f;
    e->scale.x = e->scale.y = e->scale.z = 1.0f;
    e->enabled = 1;
    e->flags = 31;
    e->kind = 33;
    collision_body_config_set(e, 1, 50, 2, 256, ~(1 << e->id), 0, 0);
    actor_select_player_animation(e, 99);
    {
        signed char id;
        int resource = player_effect_model_banks[(id = e->id)];
        model_bank_bind_part_origin(e->models[0], id, 0, resource);
    }
    e->models[0]->active = 1;
    e->models[0]->flags = 15;
    e->owner = owner;
    if (kind == 127) {
        matrix_extract_origin_thunk((char *)((Model *)player_table[e->id].models[0]) + 40,
                                    &e->position);
    } else {
        matrix_extract_origin_thunk((char *)((Model *)player_table[e->id].models[0]) + 40,
                                    &e->position);
        {
            signed char index = kind;
            index &= 15;
            radius =
                (float)(effect_falling_scatter_radius_ranges[(unsigned char)index].base +
                        rand() % effect_falling_scatter_radius_ranges[(unsigned char)index].range);
        }
        angle = (int)((float)(rand() % 360) * 65536.0f / 360.0f);
        e->position.x += radius * math_sin_angle16(angle);
        e->position.z += radius * math_cos_angle16(angle);
    }
    e->position.y += 800.0f;
    e->velocity.y = 0;
    e->origin.y = -1;
    e->origin.z = 0;
    e->origin.x = 0;
    e->origin.x = owner->position.y;
    e->timer = 180;
    e->phase = 0;
}
void effect_tick_falling_scatter(Obj *e)
{
    Obj *owner = e->owner;
    switch (e->phase) {
    case 0:
        if (!(e->position.y > e->origin.x))
            e->collision = 240;
        e->position.y += e->velocity.y;
        e->velocity.y += e->origin.y;
        if (--e->timer == 0) {
            e->phase = 1;
            return;
        }
        if (!e->hit && !collision_region_list_has_entries(e))
            return;
        effect_spawn_scatter_debris(e, 0);
        if (rand() % 2 == 0)
            player_voice_play(owner, 34);
        object_destroy_and_unlink(e);
        break;
    default:
        object_destroy_and_unlink(e);
        return;
    }
}
