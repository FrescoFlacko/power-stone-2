/* @unit 0c13052c-0c130a4c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef struct Player Player;
struct Player {
    char pad0;
    signed char index;
    char pad2[38];
    Vec3 position;
    char pad52[4];
    int heading;
    char pad60[14041];
    signed char action;
    char pad14102[6];
    signed char armed;
    char pad14109[67];
    Player *target;
};
typedef ModelPart Part;
typedef struct Obj Obj;
struct Obj {
    char pad0;
    signed char player, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Player *owner;
    signed char state;
    char pad21[7];
    short timer, ticks, life;
    char pad34[6];
    Vec3 position;
    Ang3 angle;
    Ang3 scale;
    Vec3 velocity;
    char pad88[80];
    signed char visible, priority;
    char pad170[2];
    short mask;
    char pad174[22];
    Part *parts[2];
    char pad204[94];
    short spin_a, spin_c, spin_b;
    char pad304;
    signed char hit;
    char pad306[722];
    int struck;
};
extern int player_effect_model_banks[];
extern Vec3 effect_aimed_burst_projectile_offset;
extern Ang3 effect_aimed_burst_projectile_scale;
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void actor_select_player_animation(Obj *, int);
extern void effect_spawn_spin_variant(Obj *, Vec3 *, int);
extern void effect_spawn_ten_part_burst(Vec3 *, int);
extern int math_atan2_angle16(float, float);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern Obj *object_create_with_initializer(int, int, int);
extern int rand(void);
int effect_compute_aimed_launch_velocity(Vec3 *out, float speed, Vec3 *origin, Vec3 *target,
                                         int yaw);
void effect_tick_aimed_burst_projectile(Obj *e);
void effect_spawn_aimed_burst_projectile(Player *owner, signed char variant);

int effect_compute_aimed_launch_velocity(Vec3 *out, float speed, Vec3 *origin, Vec3 *target,
                                         int yaw)
{
    Vec3 d;
    Vec3 t;
    int pitch;
    float cp;
    float cy;
    float sp;
    float sy;
    float r;
    t = *target;
    r = (((float)(rand() % 40)) - 20.0f) * 10.0f;
    t.x += r;
    r = (((float)(rand() % 40)) - 20.0f) * 10.0f;
    t.z += r;
    d.x = t.x - origin->x;
    d.y = t.y - origin->y;
    d.z = t.z - origin->z;
    r = _builtin_sqrtf((d.x * d.x) + (d.z * d.z));
    pitch = math_atan2_angle16(d.y, r);
    if (!((pitch >= 0xc000) && (pitch <= 0xeaab))) {
        if (pitch < 0x4000)
            pitch = 0xeaab;
        else if (pitch > 0xeaab)
            pitch = 0xeaab;
        else
            pitch = 0;
    }
    cp = math_cos_angle16(pitch);
    cy = math_cos_angle16(yaw);
    sp = math_sin_angle16(pitch);
    sy = math_sin_angle16(yaw);
    out->x = speed * cp * sy;
    out->y = speed * sp;
    out->z = speed * cp * cy;
    return pitch;
}

void effect_tick_aimed_burst_projectile(Obj *e)
{
    Player *owner = e->owner;
    int burst_flag;
    switch (e->state) {
    case 0:
        if (e->struck || e->hit) {
            ++e->state;
            e->timer = 20;
            vector3_add_in_place(&e->position, &e->velocity);
            e->spin_a = 0;
            e->spin_b = 0;
            e->spin_c = 0;
            effect_spawn_spin_variant(e, &e->position, 3);
            return;
        }
        if ((--e->life) <= 0) {
            e->timer = 20;
            e->state = 2;
            return;
        }
        e->parts[1]->scale.z += 0.07f;
        if (e->parts[1]->scale.z > 1.5f)
            e->parts[1]->scale.z = 1.5f;
        e->parts[1]->red += 0.15f;
        if (e->parts[1]->red > 1.0f)
            e->parts[1]->red = 1.0f;
        e->parts[1]->green = e->parts[1]->blue = e->parts[1]->red;
        vector3_add_in_place(&e->position, &e->velocity);
        return;
    case 1:
        if ((((--e->timer) <= 0) || (owner->action != 26)) || (!owner->armed)) {
            e->timer = 0;
            if ((++e->state, (burst_flag = 0)) == 0)
                effect_spawn_ten_part_burst(&e->position, e->player);
            effect_spawn_spin_variant(e, &e->position, 4);
            collision_body_config_set(e, 1, 53, 0, 256, ~(1 << e->player), 0, 0);
            actor_select_player_animation(e, 101);
            return;
        }
        e->parts[1]->red -= 0.1f;
        if (e->parts[1]->red < 0.0f)
            e->parts[1]->red = 0.0f;
        e->parts[1]->green = e->parts[1]->blue = e->parts[1]->red;
        return;
    default:
        e->visible = e->timer % 2;
        if ((++e->timer) >= 10)
            object_destroy_and_unlink(e);
    }
}

void effect_spawn_aimed_burst_projectile(Player *owner, signed char variant)
{
    int n = model_bank_get_part_count(8, player_effect_model_banks[owner->index]);
    Obj *e;
    int pitch;
    if ((e = object_create_with_initializer(1, 0, n)) == 0)
        return;
    model_bank_bind_object_parts(e, 8, player_effect_model_banks[owner->index]);
    e->player = owner->index;
    e->variant = variant;
    e->visible = 1;
    e->mask = 15;
    e->priority = 33;
    e->timer = 0;
    e->ticks = 0;
    e->life = 300;
    e->callback = effect_tick_aimed_burst_projectile;
    e->owner = owner;
    e->position = owner->position;
    e->position.x += effect_aimed_burst_projectile_offset.x * math_sin_angle16(owner->heading);
    e->position.y += effect_aimed_burst_projectile_offset.y;
    e->position.z += effect_aimed_burst_projectile_offset.z * math_cos_angle16(owner->heading);
    e->angle.y = owner->heading;
    e->angle.z = 0;
    e->scale = effect_aimed_burst_projectile_scale;
    pitch = effect_compute_aimed_launch_velocity(&e->velocity, 30.0f, &owner->position,
                                                 &owner->target->position, e->angle.y);
    e->angle.x = 0x10000 - pitch;
    collision_body_config_set(e, 1, 50, 0, 256, ~(1 << e->player), 0, 240);
    actor_select_player_animation(e, 100);
    e->parts[0]->active = 1;
    e->parts[0]->flags = 15;
    e->parts[1]->active = 1;
    e->parts[1]->flags = 543;
    e->parts[1]->scale.x = e->parts[1]->scale.y = 1.0f;
    e->parts[1]->scale.z = 0.0f;
    e->parts[1]->red = e->parts[1]->green = e->parts[1]->blue = 0.0f;
}
