/* @unit 0c16e178-0c16e8f0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
extern const Vec3 effect_orbit_tether_target;
typedef struct {
    char pad_0[40];
    Vec3 pos; /* 0x28 */
    char pad_34[0x6c - 0x34];
    Vec3 joint; /* 0x6c */
    int pitch; /* 0x78 */
    int yaw; /* 0x7c */
} Segment;
typedef struct {
    char pad_0;
    signed char player; /* 0x01 */
    char pad_2[0x24 - 2];
    short id; /* 0x24 */
    char pad_26[0x64 - 0x26];
    Vec3 pos; /* 0x64 */
    char pad_70[0xa8 - 0x70];
    signed char visible; /* 0xa8 */
    char pad_a9[0x41d - 0xa9];
    signed char kind; /* 0x41d */
} Owner;
typedef struct {
    char pad_0;
    signed char player; /* 0x01 */
    char pad_2[14];
    Owner *owner; /* 0x10 */
    signed char state; /* 0x14 */
    signed char orbiting; /* 0x15 */
    signed char leaving; /* 0x16 */
    char pad_17[5];
    short angle; /* 0x1c */
    short radius; /* 0x1e */
    short ticks; /* 0x20 */
    short step; /* 0x22 */
    char pad_24[4];
    Vec3 pos; /* 0x28 */
    char pad_34[0x40 - 0x34];
    Vec3 scale; /* 0x40 */
    char pad_4c[4];
    float vy; /* 0x50 */
    char pad_54[8];
    float ay; /* 0x5c */
    char pad_60[0xa8 - 0x60];
    signed char visible; /* 0xa8 */
    char pad_a9;
    signed char shown; /* 0xaa */
    signed char shown2; /* 0xab */
    char pad_ac[0xc0 - 0xac];
    int count; /* 0xc0 */
    struct {
        Segment *s[41];
    } seg; /* 0xc4 */
    float floor; /* 0x168 */
    char pad_16c[0x41c - 0x16c];
    short owner_id; /* 0x41c */
} Orbit;
typedef struct {
    char pad_0[0x17];
    signed char phase; /* 0x17 */
    char pad_18[0x168 - 0x18];
    float floor; /* 0x168 */
    char pad_16c[0x378c - 0x16c];
    float scale; /* 0x378c */
    char pad_3790[0x3938 - 0x3790];
} PlayerSlot;
extern GamePlayer player_table[];
#define player_table ((PlayerSlot *)player_table) /* this unit's view */
extern void object_destroy_and_unlink(Orbit *);
extern int collision_body_rising(Orbit *);
extern void vec3_transform_vector_with_matrix(Vec3 *, Vec3 *);
extern void vec3_scale_components(Vec3 *, float, float, float);
extern void matrix_extract_translation_vec3(Vec3 *, Vec3 *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern float math_signed_sqrt(float);
extern int math_atan2_angle16(float, float);
extern void matrix_transform_point_xyz(Vec3 *, Vec3 *);
extern void matrix_invert_lu_in_place(int);
extern void matrix_select_stack(int);
extern void matrix_set_bank_translation(Vec3 *);
extern void matrix_load_extension_identity(void);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern float vector3_length(Vec3 *);


/* The orbit controller calls this hook on phase changes and periodic updates. */
void effect_orbit_phase_hook()
{
}

void effect_orbit_tether_update(Orbit *p)
{
    Vec3 delta, target, point, previous;
    float radius, distance, factor, horizontal;
    int kind, count, i;
    short *oid = &p->owner_id;

    if (*oid != p->owner->id) {
        object_destroy_and_unlink(p);
        return;
    }
    switch (p->state) {
    case 0:
        p->state++;
        p->visible = 1;
        p->vy = 0.0f;
        p->ay = 0.0f;
        p->shown = 1;
        p->shown2 = 1;
    case 1:
        p->visible = p->owner->visible;
        if (p->visible)
            p->shown = 1;
        else
            p->shown = 0;
        if (p->orbiting == 1) {
            if (p->owner->kind != 7) {
                p->step = -50;
                effect_orbit_phase_hook(p, 0);
                p->leaving = 1;
            } else if (!p->leaving && player_table[p->owner->player].phase >= 2) {
                p->step = -15;
                effect_orbit_phase_hook(p, 0);
                p->leaving = 1;
            }
            if (!p->leaving) {
                if (250.0f > (float)p->radius)
                    p->radius = p->radius + p->step;
                if ((float)p->radius > 250.0f)
                    p->radius = 250;
            } else {
                if ((float)p->radius > 100.0f)
                    p->radius += p->step;
                if (!((float)p->radius > 100.0f)) {
                    p->radius = 100;
                    p->orbiting = 0;
                }
            }
            radius = (float)p->radius;
            p->angle += 2730;
            target = effect_orbit_tether_target;
            vec3_transform_vector_with_matrix(&target, &p->owner->pos);
            target.z += (float)p->radius * math_cos_angle16(p->angle);
            target.x += (float)p->radius * math_sin_angle16(p->angle);
            target.y -= (float)p->radius / 3.0f;
            vector3_subtract(&delta, &target, &p->pos);
            vec3_scale_components(&delta, 0.5f, 0.5f, 0.5f);
            /* Step half-way to the target, then re-measure; the length is unused.
           SHCMDL numbers leaves in tree pre-order (callee before arguments), so
           nesting the step inside the length call gives vector3_length leaf 15 and
           vector3_add leaf 16. Kind-0 nodes are created in leaf/bucket order, and the
           SHCMDL quicksort then colours vector3_add R11 and vector3_length R8 as in ROM.
           The code is the same as three statements. */
            vector3_length((vector3_add(&p->pos, &delta, &p->pos),
                            vector3_subtract(&delta, &target, &p->pos), &delta));
            p->ticks++;
            if (p->ticks > 5) {
                if (!p->leaving && !(p->ticks & 15))
                    effect_orbit_phase_hook(p, 1);
            } else {
            }
            matrix_select_stack(1);
            matrix_load_extension_identity();
            matrix_set_bank_translation(&p->pos);
            matrix_invert_lu_in_place(0);
            count = p->count;
            target = effect_orbit_tether_target;
            vec3_transform_vector_with_matrix(&target, &p->owner->pos);
            previous = p->pos;
            for (i = 1; i < count; i++) {
                matrix_extract_translation_vec3(&p->seg.s[0]->pos, &point);
                distance = (float)(count - i) / (float)count * radius;
                vector3_subtract(&delta, &point, &target);
                factor = vector3_length(&delta);
                factor = distance / factor;
                vec3_scale_components(&delta, factor, factor, factor);
                vector3_add(&point, &target, &delta);
                matrix_transform_point_xyz(&point, &p->seg.s[i]->joint);
                vector3_subtract(&delta, &previous, &point);
                previous = point;
                horizontal = math_signed_sqrt(delta.x * delta.x + delta.z * delta.z);
                if (horizontal == 0.0f)
                    horizontal = 1e-06f;
                p->seg.s[i]->yaw = math_atan2_angle16(delta.x, delta.z);
                p->seg.s[i]->pitch = math_atan2_angle16(-delta.y, horizontal) - 0x4000;
            }
        } else {
            kind = p->owner->kind;
            if (collision_body_rising(p)) {
                p->vy = 0.0f;
                p->ay = 0.0f;
            } else if ((kind == 4 || kind == 5) && p->owner->player >= 0 &&
                       player_table[p->owner->player].floor + 10.0f > p->pos.y) {
                p->vy = 0.0f;
                p->ay = 0.0f;
                {
                    PlayerSlot *pl = player_table;
                    p->pos.y = pl[p->owner->player].floor + 10.0f;
                    pl += p->owner->player;
                    p->scale.x = p->scale.y = p->scale.z = pl->scale;
                }
            } else {
                p->ay = -2.0f;
                p->scale.x = p->scale.y = p->scale.z = 1.0f;
            }
            p->vy += p->ay;
            p->pos.y += p->vy;
            target = effect_orbit_tether_target;
            vec3_transform_vector_with_matrix(&target, &p->owner->pos);
            vector3_subtract(&delta, &p->pos, &target);
            distance = vector3_length(&delta);
            radius = 100.0f;
            if (distance > radius) {
                distance = radius / distance;
                vec3_scale_components(&delta, distance, distance, distance);
                vector3_add(&p->pos, &target, &delta);
            }
            {
                Owner *o = p->owner;
                if (o->kind == 7 && player_table[o->player].phase < 2) {
                    p->orbiting = 1;
                    p->leaving = 0;
                    p->player = p->owner->player;
                    p->vy = 0.0f;
                    p->ay = 0.0f;
                    p->angle = 0;
                    p->radius = 50;
                    p->ticks = 0;
                    p->step = 15;
                }
            }
            matrix_select_stack(1);
            matrix_load_extension_identity();
            matrix_set_bank_translation(&p->pos);
            matrix_invert_lu_in_place(0);
            count = p->count;
            target = effect_orbit_tether_target;
            vec3_transform_vector_with_matrix(&target, &p->owner->pos);
            previous = p->pos;
            for (i = 1; i < count; i++) {
                matrix_extract_translation_vec3(&p->seg.s[i]->pos, &point);
                distance = ((float)(count - i) + -0.9f) / (float)count * radius;
                if (p->floor > (point.y += p->vy))
                    point.y = p->floor;
                vector3_subtract(&delta, &point, &target);
                factor = vector3_length(&delta);
                if (factor > distance) {
                    factor = distance / factor;
                    vec3_scale_components(&delta, factor, factor, factor);
                    vector3_add(&point, &target, &delta);
                }
                matrix_transform_point_xyz(&point, &p->seg.s[i]->joint);
                vector3_subtract(&delta, &previous, &point);
                previous = point;
                horizontal = math_signed_sqrt(delta.x * delta.x + delta.z * delta.z);
                if (horizontal == 0.0f)
                    horizontal = 1e-06f;
                p->seg.s[i]->yaw = math_atan2_angle16(delta.x, delta.z);
                p->seg.s[i]->pitch = math_atan2_angle16(-delta.y, horizontal) - 0x4000;
            }
        }
        break;
    }
}
