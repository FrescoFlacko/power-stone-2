/* @unit 0c16cd3c-0c16d1ec @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    short pad0[3];
    short mask;
    char pad8[124];
    Vec3 scale;
} Part;
typedef struct Obj Obj;
struct Obj {
    char pad0;
    signed char player, index;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *parent;
    signed char state;
    char pad21[7];
    short timer, wave_a, wave_b;
    char pad34[6];
    Vec3 position;
    int pitch, yaw;
    char pad60[4];
    Vec3 scale;
    Vec3 velocity;
    char pad88[80];
    signed char visible, priority;
    char pad170[2];
    short mask;
    char pad174[22];
    Part *parts[1];
    char pad200[98];
    short flash;
};
extern signed char current_stage;
extern signed char stage_layout_switching;
extern int aux_model_bank;
typedef struct {
    char pad0[14];
    signed char effect, effect2;
    char pad16[10];
} EffectRow;
extern EffectRow effect_radial_wave_group_anims[];
extern EffectRow effect_radial_wave_flight_anims[];
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
extern void actor_select_default_animation(Obj *, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern Obj *object_create_with_initializer(int, int, int);
extern int rand(void);
void effect_spawn_radial_wave_launcher(Obj *source);
void effect_update_radial_wave_launcher(Obj *o);
void effect_spawn_radial_wave_group(Obj *parent);
void effect_update_radial_wave_flight(Obj *p);

void effect_spawn_radial_wave_launcher(Obj *source)
{
    Obj *o;
    model_bank_get_part_count(77, aux_model_bank);
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->callback = effect_update_radial_wave_launcher;
        o->player = -1;
        o->index = 0;
        model_bank_bind_single_part(o->parts[0], 0, 77, aux_model_bank);
        o->visible = 1;
        o->mask = 31;
        o->priority = 33;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->position = source->position;
        o->position.y += 50.0f;
    }
}

void effect_update_radial_wave_launcher(Obj *o)
{
    if (!current_stage && stage_layout_switching)
        o->state = 2;
    switch (o->state) {
    case 0:
        effect_spawn_radial_wave_group(o);
        o->timer = 480;
        o->state++;
        break;
    case 1:
        if (--o->timer == 0)
            o->state++;
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void effect_spawn_radial_wave_group(Obj *parent)
{
    Obj *p;
    int i, n;
    for (i = 0; i < 6; i++) {
        n = model_bank_get_part_count(77, aux_model_bank);
        if ((p = object_create_with_initializer(1, 0, n)) != 0) {
            p->callback = effect_update_radial_wave_flight;
            p->player = -1;
            p->index = i;
            model_bank_bind_single_part(p->parts[0], 1, 77, aux_model_bank);
            p->visible = 1;
            p->mask = 47;
            p->priority = 33;
            p->scale.x = p->scale.y = p->scale.z = 1.0f;
            p->position = parent->position;
            p->parent = parent;
            p->parts[0]->mask = 63;
            p->parts[0]->scale.x = p->parts[0]->scale.y = p->parts[0]->scale.z = 3.0f;
            actor_select_default_animation(p, effect_radial_wave_group_anims[0].effect2);
            collision_body_config_set(p, 3, 9, 0, 256, ~(1 << p->player), 0, 0);
            p->flash = 0;
        }
    }
}

void effect_update_radial_wave_flight(Obj *p)
{
    if (!current_stage && stage_layout_switching)
        p->state = 2;
    switch (p->state) {
    case 0:
        p->yaw = (p->pitch = -(int)((float)(rand() % 45) * 65536.0f / 360.0f), 10922) * p->index;
        p->velocity.x =
            math_sin_angle16(81920 - p->pitch) * math_cos_angle16(81920 - p->yaw) * 20.0f;
        p->velocity.y = math_cos_angle16(81920 - p->pitch) * 20.0f;
        p->velocity.z =
            math_sin_angle16(81920 - p->pitch) * math_sin_angle16(81920 - p->yaw) * 20.0f;
        p->wave_a = rand() % 180;
        p->wave_b = rand() % 180;
        p->timer = 480;
        p->state++;
        break;
    case 1:
        p->position.x += p->velocity.x;
        p->position.y -= p->velocity.y;
        p->position.z += p->velocity.z;
        p->velocity.x -= p->velocity.x / 10.0f;
        p->velocity.y -= p->velocity.y / 10.0f;
        p->velocity.z -= p->velocity.z / 10.0f;
        p->position.y += math_sin_angle16((int)((float)p->wave_a * 65536.0f / 360.0f)) * 5.0f;
        p->position.y += math_sin_angle16((int)((float)p->wave_b * 65536.0f / 360.0f)) * 5.0f;
        p->wave_a += 180;
        p->wave_b += 4;
        p->wave_b %= 360;
        if (p->wave_b > 0 && p->wave_b < 5) {
            actor_select_default_animation(p, effect_radial_wave_flight_anims[0].effect);
            collision_body_config_set(p, 3, 9, 0, 256, ~(1 << p->player), 0, 0);
        }
        if (!--p->timer)
            p->state++;
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
