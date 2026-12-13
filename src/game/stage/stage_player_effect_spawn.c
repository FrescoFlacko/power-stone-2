/* @unit 0c0f2edc-0c0f2fe8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef Vec3i Vector;
typedef Ang3s Angles;
extern const Vector stage_effect_orientation;
extern const Vector stage_effect_pose[2];
typedef struct Actor {
    char pad0;
    signed char group;
    char pad2[2];
    void (*callback)(struct Actor *);
    char pad8[32];
    Vector position, rotation;
    float sx, sy, sz;
    char pad4c[93];
    signed char priority;
    char padaa[2];
    short flags;
    char padae[122];
    short mask;
    Angles angles;
} Actor;
typedef struct {
    int primary, secondary;
} Resource;
typedef struct {
    signed char priority;
    char rest[14647];
} PlayerPriority;
extern PlayerPriority player_table_priority[];
extern Resource player_model_banks_b[];
extern int player_model_banks[][2];
#define player_model_banks ((Resource *)player_model_banks) /* this unit's view */
int model_bank_get_part_count(int, int);
Actor *object_create_with_initializer(int, int, int);
int model_bank_bind_object_parts(Actor *, int, int);
void actor_charge_glow_arc_update(Actor *);
void collision_body_config_copy(Actor *, void *);
void boss_reserve_init_for_axis(Actor *, int);
Actor *stage_spawn_player_effect(int player)
{
    Actor *e;
    int resource;
    resource = model_bank_get_part_count(8, player_model_banks_b[player].primary);
    if ((e = object_create_with_initializer(2, 0, resource)) != 0) {
        model_bank_bind_object_parts(e, 8, player_model_banks[player].secondary);
        e->callback = actor_charge_glow_arc_update;
        e->group = player;
        e->flags = 15;
        e->priority = player_table_priority[player].priority;
        {
            const Vector *pose = stage_effect_pose;
            e->position = pose[0];
            e->rotation = pose[1];
        }
        collision_body_config_copy(e, (void *)&stage_effect_orientation);
        e->sx = e->sy = e->sz = 1.0f;
        e->mask = 1 << e->group;
        {
            Angles *axes = &e->angles;
            short *axis = &axes->y;
            *axis = ~(1 << e->group) & *axis;
        }
        e->angles.z = ~(1 << e->group);
        boss_reserve_init_for_axis(e, 3);
        return e;
    }
    return 0;
}
