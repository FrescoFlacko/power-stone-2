/* @unit 0c14c7a0-0c14ca7e @fill 00 -extra=a=400 */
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
    char pad24[2];
    signed char animation_slot;
    char pad27;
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
    char pad260[36];
    unsigned short include, exclude[3];
    signed char flash;
    char pad305;
    signed char dirty;
    char pad307[45];
    float height;
    char pad356[696];
    float previous;
};


typedef struct {
    char pad0[1128];
    char limb[720 + sizeof(Model)];
    char pad2004[0x3938 - 1848 - sizeof(Model)];
} PlayerPart;
extern char player_table_limb_block[];
extern GamePlayer player_table[];
#define player_table ((PlayerPart *)player_table) /* this unit's view */
extern Vec3 effect_damage_marker_collision_configs[];
extern Obj *object_create_with_initializer(int, int, int);
extern void collision_body_config_copy(Obj *, Vec3 *), boss_reserve_init_for_axis(Obj *, int),
    actor_select_player_animation(Obj *, int);
extern float boss_damage_meter_apply_hit(Obj *, int, float);
void effect_set_damage_marker_tint(Model *m, int on)
{
    if (on) {
        m->flags |= 512;
        m->color.red = 1;
        m->color.green = m->color.blue = 0.3f;
    } else
        m->flags &= 0xfdff;
}
void effect_set_player_damage_marker(Obj *e, unsigned int on)
{

    effect_set_damage_marker_tint(
        (Model *)(&((char(*)[720])(player_table_limb_block + ((short)e->id * (short)14648)))[1][0]),
        on);
}
void effect_tick_damage_marker_flash(Obj *e)
{
    float *previous = &e->previous;
    float delta;
    if (e->dirty) {
        e->dirty = 0;
        delta = boss_damage_meter_apply_hit(e, 2, *previous - e->height);
        boss_reserve_init_for_axis(e, 2);
        *previous = e->height;
        if (delta > 0.0f)
            e->flash = 10;
        else
            e->flash = 0;
    }
    if (e->flash > 0) {
        effect_set_player_damage_marker(e, 1);
        --e->flash;
    } else
        effect_set_player_damage_marker(e, 0);
}
void effect_set_damage_marker_collision(Obj *e, int index)
{
    collision_body_config_copy(e, &effect_damage_marker_collision_configs[index]);
    e->include = 1 << e->id;
    e->exclude[0] = ~(1 << e->id) & e->exclude[0];
    e->exclude[1] = ~(1 << e->id) & e->exclude[1];
    e->exclude[2] = ~(1 << e->id) & e->exclude[2];
}
void effect_tick_player_damage_marker(Obj *);
void effect_spawn_player_damage_marker(Obj *owner)
{
    Obj *e;
    if ((e = object_create_with_initializer(2, 0, 0)) != 0) {
        e->head.callback = effect_tick_player_damage_marker;
        e->id = owner->id;
        e->flags = 15;
        e->kind = 0;
        e->owner = owner;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        effect_set_damage_marker_collision(e, 1);
        boss_reserve_init_for_axis(e, 2);
        {
            float *history = &e->previous;
            *history = e->height;
        }
        actor_select_player_animation(e, 8);
    }
}
void effect_tick_player_damage_marker(Obj *e)
{
    Obj *owner = e->owner;
    int model_offset = 720;
    switch (e->phase) {
    case 0:
        if (!*((signed char *)owner + 14100))
            return;
        ++e->phase;
        e->subphase = 0;
        e->animation_slot = 1;
        e->attachment = &((struct {
                             char pad[40];
                             char field;
                         } *)((char *)&player_table[e->id].limb + model_offset))
                             ->field;
    case 1:
        e->scale = ((Model *)((char *)&player_table[e->id].limb + model_offset))->scale;
        switch (e->subphase) {
        case 0:
            if (owner->phase == 1 && *((signed char *)owner + 14137) == 1 &&
                *((signed char *)owner + 23) > 1) {
                effect_set_damage_marker_collision(e, 0);
                e->subphase = 1;
                e->timer = 0;
            }
            break;
        default:
            if (owner->phase != 1 || *((signed char *)owner + 14137) != 1 ||
                *((signed char *)owner + 23) > 5) {
                e->subphase = 0;
                effect_set_damage_marker_collision(e, 1);
            } else
                effect_tick_damage_marker_flash(e);
            break;
        }
        break;
    }
}
