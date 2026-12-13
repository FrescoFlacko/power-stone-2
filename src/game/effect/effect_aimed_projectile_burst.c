/* @unit 0c12c728-0c12cb8c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Visual effect state handlers. Offsets follow the engine object layout. */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define W(p, o) (*(short *)((char *)(p) + (o)))
#define L(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
typedef Ang3 Rotation;
typedef ModelPart ProjectilePart;
typedef struct Projectile Projectile;
struct Projectile {
    signed char active, player;
    short pad02;
    void (*tick)(Projectile *);
    char pad08[8];
    Projectile *owner;
    signed char mode, phase;
    char pad22[6];
    short life, delay;
    char pad32[8];
    Vec3 position;
    Rotation turn;
    Vec3 scale, velocity;
    char pad88[80];
    signed char visible, priority;
    char pad170[2];
    short flags;
    char pad174[22];
    ProjectilePart *part;
    char pad200[102];
    short mask;
    char pad304[14348 - 304];
    Vec3 target;
};

extern void object_destroy_and_unlink(char *);
extern void effect_spawn_ground_shockwave(char *, int);
extern void player_voice_play_at(char *, int, char *);

extern int player_effect_model_banks[];
typedef struct {
    char *p;
    char pad[14644];
} P53257c;
extern P53257c player_table_node8[];
extern Projectile *object_create_with_initializer(int, int, int);
extern void effect_tick_pose_attachment(char *);
extern void effect_update_aimed_projectile(Projectile *);
extern void matrix_extract_origin_thunk(void *, void *);
extern void collision_body_config_set(char *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void actor_select_player_animation(char *, int);
extern int model_bank_bind_part_origin(char *, int, int, int);
extern float math_signed_sqrt(float);
extern int math_atan2_angle16(float, float);
extern int rand(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void vector3_add(void *, const void *, const void *);

/* manual: releases attached particles and refreshes their random radial velocities. */
void action_orbit_shard_tick(char *p);

/* manual: flickering landing effect gated by the parent's animation state. */
void effect_update_spinning_drop(char *p);

/* manual: staged child scale animation with parent-state synchronization. */
extern void effect_tick_variant_spin_envelope(char *p);

/* manual: parent-following rotating effect with expansion and fade stages. */
extern void effect_tick_accelerating_spin_pulse(char *p);

/* manual: allocates a projectile and optionally aims its pitch at the parent's target. */
void effect_create_aimed_projectile(Projectile *parent, signed char kind)
{
    Projectile *p;
    ProjectilePart *q;
    Vec3 delta;
    float length;
    signed char id;
    int resource;
    signed char kept = kind;
    (void)&kept;
    if ((p = object_create_with_initializer(1, 0, 1)) == 0)
        return;
    p->player = parent->player;
    p->tick = effect_update_aimed_projectile;
    p->position = parent->position;
    p->turn = parent->turn;
    p->velocity.x = p->velocity.y = p->velocity.z = 0.0f;
    p->scale.x = p->scale.y = p->scale.z = 1.0f;
    p->visible = 1;
    p->flags = 31;
    p->priority = 33;
    matrix_extract_origin_thunk(player_table_node8[parent->player].p + 40, &p->position);
    collision_body_config_set((char *)p, 1, 50, 2, 256, ~(1 << p->player), 0, 0);
    actor_select_player_animation((char *)p, 96);
    (void)&id;
    resource = player_effect_model_banks[id = p->player];
    model_bank_bind_part_origin((char *)p->part, id, 0, resource);
    p->part->active = 1;
    p->part->flags = 15;
    p->owner = parent;
    p->life = 180;
    p->delay = 5;
    p->mode = kept;
    p->phase = 0;
    switch (kept) {
    case 0:
        p->turn.x = (unsigned short)(p->turn.x + 0xf8e4);
        break;
    case 1:
        delta = parent->target;
        delta.y = delta.y - p->position.y;
        delta.x = delta.x - p->position.x;
        delta.z = delta.z - p->position.z;
        {
            float x = delta.x;
            float z = delta.z;
            if (0U) {
                z = z + z;
            }
            length = math_signed_sqrt(x * x + z * z);
        }
        {
            p->turn.x = math_atan2_angle16(length, delta.y);
            p->turn.x -= 16384;
        }
        break;
    }
}

/* manual: three-stage delayed expansion and fade of an effect child. */
void effect_update_growing_model(char *p);

/* manual: two variants rotate and expand while their child fades. */
extern void effect_spinning_ring_fade_tick(char *p);

/* manual: creates a two-child attachment effect, choosing its anchor by subtype. */
void effect_spawn_pose_attachment(char *parent, signed char kind);

/* from src/game_c12c8d0.c */
void vector3_add_in_place(void *, void *);
int player_voice_play(int, int);
int collision_regions_match_state_mask(char *, short);
int collision_regions_query_kind_push_y(char *, signed char, int);
int collision_region_list_has_entries(int);
/* Both original callers supply zero in R5 although the callee reads only R4. */
void effect_spawn_owner_fade_copy();
void effect_scatter_debris_tick(int);
void effect_spawn_debris_burst_variant(char *, signed char);
void effect_debris_variant_lifetime_tick(int);
void effect_spawn_scatter_debris(int);
void effect_tick_falling_scatter(int);
/* Mode is the signed byte at +20 (0 or 1; anything else tail-calls object_destroy_and_unlink).
   Phase is +21. Phase 1 calls player_voice_play on the pointer at +16 and stores 10 at +20.
   Phase 0 advances the short angle at +52 by 182 only for mode 0, writes the 40-degree
   velocity at +76/+80/+84, then either adds that velocity or calls vector3_add_in_place.
   The short at +28 is the life timer; +30 is the delay. A zero life or a hit spawns
   ten children and increments the phase. */
void effect_update_aimed_projectile(Projectile *object)
{
    int owner = (int)object->owner;
    float run_speed = 40.0f;
    int i;
    if (0U) {
        object->mode = 10;
    }
    switch (object->mode) {
    case 0:
        switch (object->phase) {
        case 0: {
            float speed = run_speed;
            if (0U) {
                speed = speed + speed;
            }
            object->turn.x = (unsigned short)(object->turn.x + 182);
            object->velocity.x = math_cos_angle16(-object->turn.y + 0x14000) *
                                 math_sin_angle16(-object->turn.x + 0x14000) * speed;
            object->velocity.z = math_sin_angle16(-object->turn.y + 0x14000) *
                                 math_sin_angle16(-object->turn.x + 0x14000) * speed;
            object->velocity.y = -(math_cos_angle16(-object->turn.x + 0x14000) * speed);
            object->position.x += object->velocity.x;
            object->position.z += object->velocity.z;
            object->position.y += object->velocity.y;
            {
                int low = object->life;
                low &= 3;
                if (low == 0)
                    effect_spawn_owner_fade_copy((char *)object, 0);
            }
            if (object->delay != 0)
                object->delay--;
            else
                object->mask = 240;
            if (--object->life == 0 || collision_regions_match_state_mask((char *)object, 48)) {
                for (i = 10; i != 0; i--)
                    effect_spawn_debris_burst_variant((char *)object, 0);
                object->phase++;
            } else {
                if (0U) {
                }
                if (collision_regions_query_kind_push_y((char *)object, 0, 99) == 0)
                    break;
                if (0U) {
                }
                for (i = 10; i != 0; i--)
                    effect_spawn_debris_burst_variant((char *)object, 2);
                object->phase++;
            }
            break;
        }
        case 1:
            player_voice_play(owner, 34);
            object->mode = 10;
            break;
        }
        break;
    case 1:
        switch (object->phase) {
        case 0: {
            float speed = run_speed;
            if (0U) {
                speed = speed + speed;
            }
            object->velocity.x = math_cos_angle16(-object->turn.y + 0x14000) *
                                 math_sin_angle16(-object->turn.x + 0x14000) * speed;
            object->velocity.z = math_sin_angle16(-object->turn.y + 0x14000) *
                                 math_sin_angle16(-object->turn.x + 0x14000) * speed;
            object->velocity.y = -(math_cos_angle16(-object->turn.x + 0x14000) * speed);
            vector3_add_in_place(&object->position, &object->velocity);
            {
                int low = object->life;
                low &= 3;
                if (low == 0)
                    effect_spawn_owner_fade_copy((char *)object, 0);
            }
            if (object->delay != 0)
                object->delay--;
            else
                object->mask = 240;
            if (--object->life == 0 || collision_regions_match_state_mask((char *)object, 48)) {
                for (i = 10; i != 0; i--)
                    effect_spawn_debris_burst_variant((char *)object, 0);
                object->phase++;
            } else {
                if (0U) {
                }
                if (collision_regions_query_kind_push_y((char *)object, 0, 99) == 0)
                    break;
                if (0U) {
                }
                for (i = 10; i != 0; i--)
                    effect_spawn_debris_burst_variant((char *)object, 2);
                object->phase++;
            }
            break;
        }
        case 1:
            player_voice_play(owner, 34);
            object->mode = 10;
            break;
        }
        break;
    default:
        object_destroy_and_unlink((char *)object);
        break;
    }
}

void effect_debris_variant_lifetime_tick(int object);
void effect_spawn_growing_model(int parent, signed char mode);
void effect_spawn_falling_scatter(int parent, signed char kind);
void effect_tick_falling_scatter(int object);
