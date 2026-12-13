/* @unit 0c122714-0c12360c @fill 00 -extra=a=400 */
#include "ps2_stage_camera.h"
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
typedef struct Shard {
    char pad0[2];
    signed char life;
    char pad3[0x28 - 3];
    Vec3 position;
    char pad34[0x6c - 0x34];
    Vec3 velocity;
    int pitch, yaw, roll;
    Vec3 scale;
} Shard;
typedef struct {
    unsigned char active;
    char pad1[5];
    short flags;
    char pad8[16];
    float red, green, blue;
    char pad24[4];
    Vec3 position;
    char pad34[68];
    int pitch, yaw, roll;
    Vec3 scale;
} Model;
typedef struct Owner {
    char pad0[0x3715];
    signed char action;
} Owner;
typedef struct Effect {
    signed char active, player;
    char pad2[0x10 - 2];
    Owner *owner;
    signed char phase;
    char pad15[0x1c - 0x15];
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    char pad34[0xc4 - 0x34];
    struct {
        Shard *arr[10];
    } sub;
} Effect;
extern GamePlayer player_table[];
extern int rand(void);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void effect_spawn_model_frame_cycle(void *, Vec3 *, float, int);
extern void object_destroy_and_unlink(void *);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
void effect_shard_init_random_velocity(Shard *s);
void effect_shard_burst_destroy_thunk(Effect *p);

void effect_shard_init_random_velocity(Shard *s)
{
    float speed;
    s->pitch = (int)((float)((rand() % 36) * 10) * 65536.0f / 360.0f);
    s->yaw = (int)((float)((rand() % 36) * 10) * 65536.0f / 360.0f);
    s->roll = 0;
    speed = (float)(rand() % 200) + 50.0f;
    s->velocity.x = -(math_sin_angle16(s->yaw) * math_cos_angle16(s->pitch) * speed);
    s->velocity.z = -(math_cos_angle16(s->yaw) * math_cos_angle16(s->pitch) * speed);
    s->velocity.y = math_sin_angle16(s->pitch) * speed;
    s->life = rand() % 10 + 10;
    s->scale.x = 1.0f;
    s->scale.y = 1.0f;
    s->scale.z = 1.0f;
}

void effect_shard_burst_spawn_model(Effect *p)
{
    effect_spawn_model_frame_cycle(p, &p->position, 1.0f + 1.0f, 0);
    p->phase++;
}

void effect_shard_burst_destroy_thunk(Effect *p)
{
    object_destroy_and_unlink(p);
}

void effect_shard_burst_tick(Effect *e)
{
    int n;
    switch (e->phase) {
    case 0:
        matrix_extract_origin_thunk(&((Model *)player_table[e->player].models[0])->position,
                                    &e->position);
        for (n = 0; n < 10; n++) {
            if (--e->sub.arr[n]->life < 0)
                effect_shard_init_random_velocity(e->sub.arr[n]);
            e->sub.arr[n]->velocity.x -= e->sub.arr[n]->velocity.x / (float)e->sub.arr[n]->life;
            e->sub.arr[n]->velocity.z -= e->sub.arr[n]->velocity.z / (float)e->sub.arr[n]->life;
            e->sub.arr[n]->velocity.y -= e->sub.arr[n]->velocity.y / (float)e->sub.arr[n]->life;
        }
        if (--e->timer == 0 || e->owner->action != 26)
            e->phase = 5;
        break;
    case 5:
        effect_shard_burst_destroy_thunk(e);
        break;
    }
}

typedef struct {
    signed char pulse, flicker;
} Blink;
typedef struct {
    signed char active, owner;
    char pad2[18];
    unsigned char phase;
    char pad21[7];
    short age, pad30, delay, frame;
    char pad36[4];
    Vec3 position;
    int pitch, yaw;
    char pad60[4];
    Vec3 size, velocity;
    char pad88[112];
    Model *model;
    char pad204[94];
    short hit_mask;
    char pad300[5];
    signed char hit;
    char pad306[722];
    int impact;
    char pad1032[20];
    Blink blink;
} Shot;
extern GameState game_state;
extern int object_pool_free_count;

float math_signed_sqrt(float);
int math_atan_angle16(float);
void smoke_puff_spawn_rgb_delayed(Vec3 *, float, float, float, float, int);
void audio_play_default_positioned_effect(int, Vec3 *);

void effect_homing_blink_shot_tick(Shot *shot)
{
    GamePlayer *p = &player_table[shot->owner];
    Vec3 aim;
    int a, age;
    float speed;
    Blink *b = &shot->blink;
    if (--shot->delay == 0)
        shot->hit_mask = ~(1 << shot->owner);
    if (b->pulse) {
        if ((b->pulse + shot->frame) % 10 == 0) {
            shot->model->active = 1;
            shot->model->scale.x += 0.1f;
            shot->model->scale.y += 0.1f;
            shot->model->scale.z += 0.1f;
        } else {
            shot->model->active = 0;
        }
        if (--b->pulse == 0) {
            shot->model->scale.x = 1.2f;
            shot->model->scale.y = 1.2f;
            shot->model->scale.z = 0.7f;
        }
        if (game_state.frame % 20 == 0) {
            if (object_pool_free_count > 20)
                smoke_puff_spawn_rgb_delayed(&shot->position, 1.0f, 1.0f, 1.0f, 1.6f, 9);
        }
    } else {
        if ((++b->flicker + shot->frame) & 3)
            shot->model->active = 0;
        else
            shot->model->active = 1;
        if (game_state.frame % 10 == 0) {
            if (object_pool_free_count > 20)
                smoke_puff_spawn_rgb_delayed(&shot->position, 1.0f, 1.0f, 1.0f, 1.6f, 9);
        }
    }
    if (!p->kind) {
        age = shot->age;
        if (age >= 7 && age < 40) {
            aim = p->aim;
            aim.x = aim.x - shot->position.x;
            aim.y = aim.y - shot->position.y;
            aim.z = aim.z - shot->position.z;
            aim.y += 100.0f;
            if (aim.x == 0.0f)
                aim.x = 0.000001f;
            a = math_atan_angle16(-aim.z / aim.x) & 0xffff;
            if (aim.x < 0.0f)
                a += 0x8000;
            a = (unsigned short)(a + 0x4000);
            a = (unsigned short)(a - shot->yaw);
            if (a & 0x8000)
                a |= 0xffff0000;
            if (a > 0)
                a = 546;
            else
                a = -546;
            shot->yaw = (unsigned short)(shot->yaw + a);
            a = math_atan_angle16(-math_signed_sqrt(aim.x * aim.x + aim.z * aim.z) / aim.y);
            if (aim.y < 0.0f)
                a += 0x8000;
            a = (unsigned short)(a + 0x4000);
            a = -a;
            a = (unsigned short)(a - shot->pitch);
            if (a & 0x8000)
                a |= 0xffff0000;
            if (a > 0)
                a = 546;
            else
                a = -546;
            shot->pitch = (unsigned short)(shot->pitch + a);
        }
    }
    if (p->kind == 0)
        speed = 20.0f;
    else
        speed = 35.0f;
    shot->velocity.x = math_sin_angle16(shot->yaw) * math_cos_angle16(shot->pitch) * speed;
    shot->velocity.z = math_cos_angle16(shot->yaw) * math_cos_angle16(shot->pitch) * speed;
    shot->velocity.y = -(math_sin_angle16(shot->pitch) * speed);
    shot->position.x += shot->velocity.x;
    shot->position.z += shot->velocity.z;
    shot->position.y += shot->velocity.y;
    if (++shot->age >= 180 || shot->hit || (shot->age > 10 && shot->impact)) {
        shot->age = 10;
        shot->size.y = 1.0f;
        shot->size.z = 1.0f;
        shot->size.x = 1.0f;
        shot->phase = 4;
        audio_play_default_positioned_effect(208, &shot->position);
        effect_spawn_model_frame_cycle(shot, &shot->position, 2.0f, 0);
        object_destroy_and_unlink(shot);
    }
}

typedef Ang3 Angles;
typedef struct Actor {
    char pad0;
    signed char player;
    signed char state;
    char pad3[37];
    Vec3 position;
    Angles rotation;
    char pad40[0x3715 - 64];
    signed char action;
    char pad3716[14220 - 0x3716];
    float size;
} Actor;
typedef struct Obj {
    char pad0;
    signed char player;
    char pad2[2];
    void (*handler)(struct Obj *);
    char pad8[8];
    Actor *owner;
    signed char phase;
    char pad15[7];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Angles rotation;
    Vec3 size, velocity;
    char pad58[0xa8 - 0x58];
    signed char visible, layer;
    char padaa[2];
    short mode;
    char padae[0xc0 - 0xae];
    int count;
    struct {
        Model *m[16];
    } sub;
    char pad104[298 - 0x104];
    short hit_mask;
    char pad12c[0x41c - 300];
    Blink blink;
} Obj;
extern PlayerAimTarget player_aim_targets[];
extern int player_effect_model_banks[];
extern void vector3_normalize_in_place(Vec3 *);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern int model_bank_get_part_count(int, int);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
extern void actor_select_player_animation(Obj *, int);

void effect_homing_charge_orb_tick(Obj *e)
{
    Actor *p = e->owner;
    Model *m;
    Vec3 delta, origin;
    delta = player_aim_targets[p->player].position;
    origin.x = p->position.x;
    origin.z = p->position.z;
    origin.y = p->position.y + 110.0f * p->size;
    delta.x -= origin.x;
    delta.y -= origin.y;
    delta.z -= origin.z;
    vector3_normalize_in_place(&delta);
    e->position.x = origin.x + 50.0f * (delta.x * p->size);
    e->position.z = origin.z + 50.0f * (delta.z * p->size);
    e->position.y = origin.y + 50.0f * (delta.y * p->size);
    e->timer--;
    switch (e->phase) {
    case 0:
        e->sub.m[0]->active = 1;
        e->phase++;
    case 1:
        m = e->sub.m[0];
        m->scale.x += 0.25f;
        if (m->scale.x > 1.0f) {
            if (e->timer <= 0 || e->owner->action != 26) {
                m->flags |= 512;
                m->blue = 1.0f;
                m->green = 1.0f;
                m->red = 1.0f;
                e->timer = 10;
                e->phase++;
                break;
            } else {
                m->scale.x = 0.1f;
            }
        }
        m->scale.y = m->scale.z = m->scale.x;
        break;
    case 2:
        m = e->sub.m[0];
        m->scale.x *= 1.02f;
        m->scale.y = m->scale.z = m->scale.x;
        m->red *= 0.8f;
        m->blue = m->green = m->red;
        if (--e->timer <= 0)
            e->phase++;
        break;
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_homing_charge_ring_tick(Obj *e)
{
    Model *p = e->sub.m[0];
    p->yaw += rand() % 100;
    switch (e->phase) {
    case 0:
        e->sub.m[0]->active = 1;
        e->phase++;
    case 1:
        p->scale.x += 0.1f;
        p->scale.z += 0.1f;
        if (p->scale.x > 0.5f) {
            p->red *= 0.7f;
            p->green = p->blue = p->red;
            if (p->red < 0.1f) {
                p->green = p->blue = p->red = 1.0f;
                p->scale.x = p->scale.z = 0.1f;
            }
        }
        if (--e->timer <= 0 || e->owner->action != 26)
            e->phase++;
        break;
    case 2:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_homing_blink_shot_dispatch(Obj *o)
{
    switch (o->phase) {
    case 0:
        effect_homing_blink_shot_tick((Shot *)o);
        break;
    case 4:
        effect_shard_burst_spawn_model((Effect *)o);
        break;
    case 5:
        effect_shard_burst_destroy_thunk((Effect *)o);
        break;
    }
}

void effect_homing_shot_cluster_spawn(Actor *parent, signed char kind)
{
    Obj *e;
    Blink *b;
    int n, j, limit;
    switch (kind) {
    case 0:
        if ((e = object_create_with_initializer(5, 0, 10)) == 0)
            return;
        e->player = parent->player;
        e->handler = (void (*)(Obj *))effect_shard_burst_tick;
        e->visible = 1;
        e->mode = 15;
        e->layer = 33;
        e->rotation = parent->rotation;
        e->size.x = e->size.y = e->size.z = 1.0f;
        matrix_extract_origin_thunk(&((Model *)player_table[parent->player].models[0])->position,
                                    &e->position);
        for (n = 0; n < 10; n++) {
            model_bank_bind_single_part(e->sub.m[n], 0, 3,
                                        player_effect_model_banks[parent->player]);
            e->sub.m[n]->active = 1;
            e->sub.m[n]->flags = 31;
            effect_shard_init_random_velocity((Shard *)e->sub.m[n]);
        }
        e->owner = parent;
        e->timer = 65;
        break;
    case 1:
    case 2:
        if (parent->state == 0)
            limit = 20;
        else
            limit = 16;
        for (n = 0; n < limit; n++) {
            j = model_bank_get_part_count(0, player_effect_model_banks[parent->player]);
            if (j == 0)
                return;
            if ((e = object_create_with_initializer(1, 0, 2)) == 0)
                continue;
            model_bank_bind_single_part(e->sub.m[0], 2, 0,
                                        player_effect_model_banks[parent->player]);
            model_bank_bind_single_part(e->sub.m[1], 1, 0,
                                        player_effect_model_banks[parent->player]);
            e->player = parent->player;
            e->visible = 1;
            e->mode = 15;
            e->layer = 33;
            e->handler = effect_homing_blink_shot_dispatch;
            e->size.x = e->size.y = e->size.z = 1.0f;
            matrix_extract_origin_thunk(
                &((Model *)player_table[parent->player].models[0])->position, &e->position);
            for (j = 0; j < e->count; j++) {
                if (j == 0)
                    e->sub.m[j]->active = 1;
                else
                    e->sub.m[j]->active = 0;
                e->sub.m[j]->flags = 31;
                e->sub.m[j]->scale.x = e->sub.m[j]->scale.y = e->sub.m[j]->scale.z = 1.0f;
            }
            e->owner = parent;
            if (parent->state == 0) {
                if (kind == 1) {
                    if (n < 10) {
                        e->rotation.x = 0;
                        e->rotation.y = (int)((float)(n * 36) * 65536.0f / 360.0f);
                    } else if (n < 16) {
                        e->rotation.x = -5461;
                        e->rotation.y = (int)((float)((n - 10) * 60) * 65536.0f / 360.0f);
                    } else {
                        e->rotation.x = -9102;
                        e->rotation.y = (int)((float)((n - 16) * 90) * 65536.0f / 360.0f);
                    }
                } else {
                    if (n < 6) {
                        e->rotation.x = 0;
                        e->rotation.y = (int)((float)(n * 60) * 65536.0f / 360.0f);
                    } else if (n < 10) {
                        e->rotation.x = -5461;
                        e->rotation.y = (int)((float)((n - 6) * 90) * 65536.0f / 360.0f);
                    } else if (n < 13) {
                        e->rotation.x = -9102;
                        e->rotation.y = (int)((float)((n - 10) * 120) * 65536.0f / 360.0f);
                    } else if (n < 17) {
                        e->rotation.x = 5461;
                        e->rotation.y = (int)((float)((n - 13) * 90) * 65536.0f / 360.0f);
                    } else {
                        e->rotation.x = 9102;
                        e->rotation.y = (int)((float)((n - 17) * 120) * 65536.0f / 360.0f);
                    }
                }
            } else {
                if (kind == 1) {
                    if (n < 8) {
                        e->rotation.x = 0;
                        e->rotation.y =
                            (int)((float)(n * 45) * 65536.0f / 360.0f) + parent->rotation.y + 4004;
                    } else {
                        e->rotation.x = -3640;
                        e->rotation.y =
                            (int)((float)((n - 8) * 45) * 65536.0f / 360.0f) + parent->rotation.y;
                    }
                } else {
                    if (n < 8) {
                        e->rotation.x = 0;
                        e->rotation.y =
                            (int)((float)(n * 45) * 65536.0f / 360.0f) + parent->rotation.y + 4004;
                    } else {
                        e->rotation.x = 3640;
                        e->rotation.y =
                            (int)((float)((n - 8) * 45) * 65536.0f / 360.0f) + parent->rotation.y;
                    }
                }
            }
            e->rotation.z = 0;
            e->velocity.x =
                math_sin_angle16(e->rotation.y) * math_cos_angle16(e->rotation.x) * 35.0f;
            e->velocity.z =
                math_cos_angle16(e->rotation.y) * math_cos_angle16(e->rotation.x) * 35.0f;
            e->velocity.y = -(math_sin_angle16(e->rotation.x) * 35.0f);
            collision_body_config_set(e, 1, 48, 1, 256, 0, 0, 240);
            actor_select_player_animation(e, 100);
            e->timer = 0;
            b = &e->blink;
            b->pulse = 20;
            b->flicker = 0;
            if (parent->state == 0) {
                e->hit_mask = 0;
                e->delay = 4;
            } else if (n % 2 == 0) {
                e->hit_mask = 0;
                e->delay = 8;
            } else {
                e->hit_mask = ~(1 << e->player);
                e->delay = 2;
            }
            e->index = n;
        }
        break;
    case 3:
        if ((e = object_create_with_initializer(5, 0, 1)) == 0)
            return;
        e->player = parent->player;
        e->handler = effect_homing_charge_orb_tick;
        e->visible = 1;
        e->mode = 15;
        e->layer = 33;
        e->rotation = parent->rotation;
        e->size.x = e->size.y = e->size.z = 1.0f;
        e->owner = parent;
        matrix_extract_origin_thunk(&((Model *)player_table[parent->player].models[0])->position,
                                    &e->position);
        model_bank_bind_single_part(e->sub.m[0], 0, 8, player_effect_model_banks[parent->player]);
        e->sub.m[0]->active = 0;
        e->sub.m[0]->flags = 63;
        e->sub.m[0]->scale.x = e->sub.m[0]->scale.y = e->sub.m[0]->scale.z = 0.1f;
        e->timer = 55;
        e->frame = 0;
        e->delay = 0;
        break;
    case 4:
        if ((e = object_create_with_initializer(5, 0, 1)) == 0)
            return;
        e->player = parent->player;
        e->handler = effect_homing_charge_ring_tick;
        e->visible = 1;
        e->mode = 15;
        e->layer = 33;
        e->rotation = parent->rotation;
        e->size.x = e->size.y = e->size.z = 1.0f;
        e->owner = parent;
        e->position = parent->position;
        model_bank_bind_single_part(e->sub.m[0], 1, 8, player_effect_model_banks[parent->player]);
        e->sub.m[0]->active = 0;
        e->sub.m[0]->flags = 543;
        e->sub.m[0]->scale.x = e->sub.m[0]->scale.z = 0.1f;
        e->sub.m[0]->scale.y = 1.0f;
        e->sub.m[0]->red = e->sub.m[0]->green = e->sub.m[0]->blue = 1.0f;
        e->timer = 55;
        e->frame = 0;
        break;
    }
}
