/* @unit 0c1587c4-0c158ca0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Effect objects: timed bursts, an orbiting flare and drifting sparks. Offsets retain the original layout. */
typedef struct Object Object;
typedef Ang3 Angles;
typedef struct {
    signed char visible;
    char pad1[5];
    short flags;
    char pad8[124];
    Vec3 position;
} SparkPart;
struct Object {
    char pad0;
    signed char player;
    char pad2[2];
    void (*update)(Object *);
    char pad8[12];
    signed char phase;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    char pad52[12];
    Vec3 scale, velocity;
    char pad88[80];
    signed char visible, kind;
    char pad170[2];
    short flags;
    char pad174[22];
    SparkPart *parts[2];
};
extern int effect_model_bank;
extern int rand(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void object_destroy_and_unlink(Object *);
extern int model_bank_bind_single_part(SparkPart *, int, int, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern void vector3_normalize_in_place(Vec3 *);
extern void interp_float4_linear(Object *, int *, int *, int, int, int);
extern void matrix_extract_origin_thunk(Object *, Vec3 *);
extern void smoke_puff_spawn_white_single(int, Object *);
extern void effect_spawn_radial_drift(int, Object *);
extern void effect_spawn_radial_offset_spark(Object *);
extern void effect_spawn_random_offset_marker(Object *);
extern void effect_spawn_camera_facing_marker(int, Object *);
extern void effect_spawn_random_burst(Object *);
extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern void effect_radial_spark_tick(Object *);
extern void effect_blue_puff_spawn(Vec3 *, Vec3 *, Vec3 *);

void effect_spawn_waypoint_spark(Object *p);

/* manual: burst that flies to a random point near its start, holds, then returns, keyed by a frame table. */
extern void effect_random_burst_tick(Object *e);

/* manual: follow the owner's position and spawn sparks of four kinds in their frame windows. */
void effect_player_burst_emitter_tick(Object *e);

/* manual: spawn a spark near the parent, aimed outward from a random direction. */
/* Phase is the byte at +20. Phase 0 sets the visible byte, the first part and a
   10-frame count, then falls into the same step as phase 1. Any other phase
   tail-calls object_destroy_and_unlink. Nothing is returned. */
void effect_radial_spark_tick(Object *object)
{
    register Object *state = object;
    switch (state->phase) {
    case 0:
        state->phase++;
        state->visible = 1;
        state->parts[0]->visible = 1;
        state->timer = 10;
    case 1:
        --state->timer;
        vector3_add_in_place(&state->position, &state->velocity);
        if (state->timer)
            break;
        state->phase++;
        break;
    default:
        object_destroy_and_unlink(state);
        break;
    }
}

void effect_spawn_waypoint_spark(Object *p)
{
    Object *e;
    Object *spawn;
    Object *parent = p;
    struct {
        Angles angles[2];
        Vec3 at;
        Vec3 delta[2];
    } work;
    Angles *layout;
    int *ax;
    int *ay;
    int *az;
    Vec3 *d;
    Vec3 *t;
    if (!(spawn = object_create_with_initializer(5, 0,
                                                 model_bank_get_part_count(35, effect_model_bank))))
        return;
    e = spawn;
    model_bank_bind_single_part(e->parts[0], 2, 35, effect_model_bank);
    e->player = -1;
    e->update = effect_radial_spark_tick;
    e->flags = 63;
    e->kind = 33;
    e->scale.x = (e->scale.y = (e->scale.z = 0.6f));
    layout = work.angles;
    ax = &layout->x;
    *ax = (rand() % 16) * 4096;
    ay = &layout->y;
    *ay = (rand() % 16) * 4096;
    az = &layout->z;
    if (0U) {
        rand();
        rand();
        rand();
    }
    if (0U) {
        *az = 0;
        *ay = 0;
    }
    *az = (rand() % 16) * 4096;
    if (0U) {
        e->flags = (int)layout;
        e->flags = (int)layout;
        e->flags = (int)layout;
    }
    spawn->position.x = parent->position.x + (math_cos_angle16(*ax) * 60.0f);
    spawn->position.y = parent->position.y + (math_sin_angle16(*ay) * 60.0f);
    spawn->position.z = parent->position.z + (math_sin_angle16(*az) * 60.0f);
    t = &work.at;
    t->x = parent->position.x + (math_cos_angle16(*ax) * 100.0f);
    t->y = parent->position.y + (math_sin_angle16(*ay) * 100.0f);
    if (0U) {
        math_sin_angle16(0);
    }
    t->z = parent->position.z + (math_sin_angle16(*az) * 100.0f);
    vector3_subtract(d = work.delta, t, (Vec3 *)((char *)e + 40));
    spawn->velocity.x = d->x / 10.0f;
    spawn->velocity.y = d->y / 10.0f;
    spawn->velocity.z = d->z / 10.0f;
}

#define MOVE_PART(n)                                                 \
    do {                                                             \
        part = e->parts[n];                                          \
        (void)&part;                                                 \
        vector3_add(&part->position, &part->position, &e->velocity); \
    } while (0)
#define MOVE_BOTH(e)  \
    do {              \
        MOVE_PART(0); \
        MOVE_PART(1); \
    } while (0)

extern Vec3 effect_waypoint_burst_waypoints[], effect_waypoint_burst_part_positions[];

void effect_waypoint_burst_tick(Object *e)
{
    int i;
    Vec3 *waypoints;
    void (*subtract)(Vec3 *, Vec3 *, Vec3 *) = vector3_subtract;
    waypoints = effect_waypoint_burst_waypoints;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->timer = 5;
        e->parts[0]->visible = 1;
        e->parts[1]->visible = 0;
        e->parts[0]->position = effect_waypoint_burst_part_positions[0];
        e->parts[1]->position = effect_waypoint_burst_part_positions[1];
        e->parts[0]->flags = 31;
        e->parts[1]->flags = 31;
        subtract(&e->velocity, (Vec3 *)(12 + ((char *)waypoints)), &waypoints[0]);
        e->velocity.x /= 5.0f;
        e->velocity.y /= 5.0f;
        e->velocity.z /= 5.0f;
    case 1:
        do {
            do {
                vector3_add(&e->parts[0]->position, &e->parts[0]->position, &e->velocity);
            } while (0);
            do {
                vector3_add(&e->parts[1]->position, &e->parts[1]->position, &e->velocity);
            } while (0);
        } while (0);
        if (e->timer)
            goto dec;
        e->phase++;
    case 2:
        e->phase++;
        e->parts[1]->visible = 1;
        e->timer = 2;
        for (i = 16; i; --i)
            effect_spawn_waypoint_spark(e);
    case 3:
        if (e->timer != 0) {
            do {
                do {
                    vector3_add(&e->parts[0]->position, &e->parts[0]->position, &e->velocity);
                } while (0);
                do {
                    vector3_add(&e->parts[1]->position, &e->parts[1]->position, &e->velocity);
                } while (0);
            } while (0);
            goto dec;
        }
        e->phase++;
    case 4:
        e->phase++;
        subtract(&e->velocity, (Vec3 *)(((char *)waypoints) + 24),
                 (Vec3 *)(((char *)waypoints) + 12));
        e->velocity.x /= 2.0f;
        e->velocity.y /= 2.0f;
        e->velocity.z /= 2.0f;
        e->timer = 2;
    case 5:
        if (e->timer != 0) {
            do {
                do {
                    vector3_add(&e->parts[0]->position, &e->parts[0]->position, &e->velocity);
                } while (0);
                do {
                    vector3_add(&e->parts[1]->position, &e->parts[1]->position, &e->velocity);
                } while (0);
            } while (0);
            --e->timer;
            return;
        }
        e->phase++;
    case 6:
        e->phase++;
        subtract(&e->velocity, &waypoints[3], (Vec3 *)(((char *)waypoints) + 24));
        e->velocity.x /= 3.0f;
        e->velocity.y /= 3.0f;
        e->velocity.z /= 3.0f;
        e->timer = 3;
    case 7:
        if (e->timer) {
            do {
                do {
                    vector3_add(&e->parts[0]->position, &e->parts[0]->position, &e->velocity);
                } while (0);
                do {
                    vector3_add(&e->parts[1]->position, &e->parts[1]->position, &e->velocity);
                    if (0U)
                        goto dec;
                } while (0);
            } while (0);
        dec:
            --e->timer;
            goto done;
        }
        e->phase++;
    default:
        object_destroy_and_unlink(e);
        return;
    }
done:
    return;
}
