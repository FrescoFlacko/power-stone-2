/* @unit 0c12cb8c-0c12d070 @fill 00 -extra=a=400 */
#include "ps2_math.h"
extern float effect_debris_burst_scales[];
extern int player_effect_model_banks[];
/* Related projectile and debris effects. Object fields retain their byte offsets. */
#define B(a) (*(signed char *)(a))
#define S(a) (*(short *)(a))
#define I(a) (*(int *)(a))
#define F(a) (*(float *)(a))
typedef struct {
    int v[3];
} Triple;
#define COPY3(d, s) (*(Triple *)(d) = *(Triple *)(s))
struct Debris;
struct Debris *object_create_with_initializer(int, int, int);
void object_destroy_and_unlink(int);
int model_bank_get_part_count(int, int);
int model_bank_bind_part_origin(int, int, int, int);
void vector3_add_in_place(int, int);
void player_voice_play(int, int);
int collision_regions_match_state_mask(int, short);
int collision_regions_query_kind_push_y(int, signed char, int);
int collision_region_list_has_entries(int);
void collision_body_config_set(int, signed char, signed char, signed char, short, short, short,
                               short);
void actor_select_player_animation(int, int);
void matrix_extract_origin_thunk(int, int);
void effect_spawn_owner_fade_copy(int);
void effect_scatter_debris_tick(int);
int rand(void);
float math_cos_angle16(int);
float math_sin_angle16(int);
void effect_spawn_debris_burst_variant(int, signed char);
void effect_debris_variant_lifetime_tick(int);
void effect_spawn_scatter_debris(int);
void effect_tick_falling_scatter(int);

/* manual: advances a projectile, emits trails and bursts, then schedules its removal. */
void effect_update_aimed_projectile(int object);

/* manual: creates one of four debris variants, with randomized scale, angles and velocity. */
typedef Ang3 Angles;
typedef struct {
    short group, flags, mask;
} Collision;
typedef struct DebrisPart {
    signed char visible;
    char pad1[5];
    short flags;
    char pad8[12];
    float alpha;
    char pad24[96];
    Angles spin;
    Vec3 scale;
} DebrisPart;
typedef struct Debris {
    char pad0;
    signed char player;
    char pad2[2];
    int callback;
    char pad8[8];
    int parent;
    signed char type, phase;
    char pad22[6];
    short timer;
    char pad30[10];
    Triple position, angles;
    Vec3 scale, velocity;
    char pad88[80];
    signed char active, render_mode;
    char pad170[2];
    short flags;
    char pad174[22];
    DebrisPart *part;
    char pad200[98];
    Collision collision;
} Debris;

void effect_spawn_debris_burst_variant(int parent, signed char mode)
{
    Debris *e;
    float speed;
    if (!(e = object_create_with_initializer(1, 0, 1)))
        return;
    e->player = B(parent + 1);
    e->callback = (int)effect_debris_variant_lifetime_tick;
    e->position = *(Triple *)(parent + 40);
    e->angles = *(Triple *)(parent + 52);
    e->velocity.x = e->velocity.y = e->velocity.z = 0.0f;
    e->scale.x = e->scale.y = e->scale.z = 1.0f;
    e->active = 1;
    e->flags = 1055;
    e->render_mode = 33;
    e->type = mode;
    e->phase = 0;
    switch (mode) {
    case 0:
    case 2:
        model_bank_bind_part_origin((int)e->part, e->player, 2,
                                    player_effect_model_banks[e->player]);
        e->part->visible = 1;
        e->part->flags = 1055;
        e->part->alpha = 1.0f;
        {
            collision_body_config_set((int)e, 1, 51, 2, 256, (short)~(1 << e->player), 0, 240);
            actor_select_player_animation((int)e, 97);
            if (mode == 2) {
                {
                    Collision *c = &e->collision;
                    c->group = c->flags = c->mask = 0;
                }
            }
        }
        e->part->scale.x = e->part->scale.y = e->part->scale.z =
            effect_debris_burst_scales[rand() % 8] + 3.0f;
        e->angles.v[0] += (int)((float)(rand() % 360) * 65536.0f / 360.0f);
        e->angles.v[1] += (int)((float)(rand() % 360) * 65536.0f / 360.0f);
        e->angles.v[2] += (int)((float)(rand() % 360) * 65536.0f / 360.0f);
        {
            e->angles.v[0] &= 65535;
            e->angles.v[1] &= 65535;
            e->angles.v[2] &= 65535;
        }
        speed = 60.0f;
        e->velocity.x = math_cos_angle16(0x14000 - e->angles.v[1]) *
                        math_sin_angle16(0x14000 - e->angles.v[0]) * speed;
        e->velocity.z = math_sin_angle16(0x14000 - e->angles.v[1]) *
                        math_sin_angle16(0x14000 - e->angles.v[0]) * speed;
        e->velocity.y = -(math_cos_angle16(0x14000 - e->angles.v[0]) * speed);
        e->parent = parent;
        e->timer = 10;
        break;
    case 1:
    case 3:
        if (mode == 3)
            COPY3((int)e + 40, I(parent + 16) + 40);
        model_bank_bind_part_origin((int)e->part, e->player, 2,
                                    player_effect_model_banks[e->player]);
        e->part->visible = 1;
        e->part->flags = 1055;
        e->part->alpha = 1.0f;
        e->part->scale.x = e->part->scale.y = e->part->scale.z =
            effect_debris_burst_scales[rand() % 8] + 2.0f;
        e->angles.v[0] += (int)((float)(rand() % 360) * 65536.0f / 360.0f);
        e->angles.v[2] += (int)((float)(rand() % 360) * 65536.0f / 360.0f);
        speed = 30.0f;
        e->velocity.x = math_cos_angle16(0x14000 - e->angles.v[1]) *
                        math_sin_angle16(0x14000 - e->angles.v[0]) * speed;
        e->velocity.z = math_sin_angle16(0x14000 - e->angles.v[1]) *
                        math_sin_angle16(0x14000 - e->angles.v[0]) * speed;
        e->velocity.y = -(math_cos_angle16(0x14000 - e->angles.v[0]) * speed);
        e->parent = parent;
        e->timer = 4;
        break;
    }
}

/* manual: runs debris lifetime and fade phases, clearing collision on inactive variants. */
void effect_debris_variant_lifetime_tick(int object)
{
    Debris *e = (Debris *)object;
    short zero = 0;
    switch (e->type) {
    case 0:
    case 2:
        switch (e->phase) {
        case 0:
            if (--e->timer == 0) {
                {
                    Collision *c = &e->collision;
                    c->group = c->flags = c->mask = zero;
                }
                e->timer = 4;
                ++e->phase;
            }
            break;
        case 1:
            goto fade;
        }
        goto update;
    case 1:
    case 3: {
        Collision *c = &e->collision;
        c->group = c->flags = c->mask = zero;
    }
        switch (e->phase) {
        case 0:
            if (--e->timer == 0) {
                e->timer = 4;
                ++e->phase;
            }
            break;
        case 1:
        fade:
            if (!((e->part->alpha = (float)e->timer / 4.0f) > 0.0f))
                e->type = 10;
            --e->timer;
            break;
        }
        goto update;
    default:
        goto destroy;
    }
update:
    vector3_add_in_place((int)&e->position, (int)&e->velocity);
    e->part->spin.x += 512;
    e->part->spin.y += 512;
    e->part->spin.z += 512;
    goto done;
destroy:
    object_destroy_and_unlink((int)e);
    return;
done:;
}

/* manual: allocates a parent-linked effect and initializes its default model variant. */
void effect_spawn_growing_model(int parent, signed char mode);


/* manual: scatters a model with random orientation, scale and spherical velocity. */


/* manual: spawns a falling effect over a player, optionally offset in a random direction. */
void effect_spawn_falling_scatter(int parent, signed char kind);

/* manual: integrates a falling effect, detects collision and emits an impact fragment. */
void effect_tick_falling_scatter(int object);
