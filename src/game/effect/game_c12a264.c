/* @unit 0c12a264-0c12a3b8 @fill 00 */
#include "ps2_math.h"
#include "ps2_effect.h"
typedef Ang3 Angles;

typedef struct Object {
    char field00;
    signed char id, variant;
    char field03;
    void (*update)(struct Object *);
    int field08, field0c;
    struct Object *owner;
    signed char state;
    char pad15[7];
    short timer, radius, spin;
    short selected;
    char pad24[4];
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    float accel;
    char pad5c[0xa8 - 0x5c];
    char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float fade;
    Vec3 tint;
    char padc0[4];
    EffectModel *models[16];
    char pad104[0x126 - 0x104];
    signed char event;
    char pad127[0x131 - 0x127];
    char hit;
    char pad132[0x404 - 0x132];
    int collision;
} Object;

typedef struct PlayerRecord {
    Object *object;
    char rest[0x3938 - 4];
} PlayerRecord;
extern PlayerRecord player_table_node4[];
extern int player_effect_model_banks[];
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void matrix_extract_origin_thunk(void *, void *);
extern int model_bank_bind_part_origin(EffectModel *, int, int, int);
extern void collision_body_config_set(Object *, int, int, int, int, int, int, int);
extern void actor_select_player_animation(Object *, int);
extern void effect_tick_aimed_charge_orb(Object *);
/* manual: spawn linked two-model player effect with a selected variant and event. */
void effect_spawn_aimed_charge_orb(Object *owner, unsigned char variant)
{
    Object *o;
    if ((o = object_create_with_initializer(
             1, 0, model_bank_get_part_count(4, player_effect_model_banks[owner->id]) + 1)) != 0) {
        o->update = effect_tick_aimed_charge_orb;
        o->id = owner->id;
        o->owner = owner;
        model_bank_bind_object_parts(o, 4, player_effect_model_banks[owner->id]);
        o->enabled = 0;
        o->flags = 31;
        o->kind = 33;
        matrix_extract_origin_thunk(&player_table_node4[owner->id].object->position, &o->position);
        o->position.y += 50.0f;
        o->rotation.x = owner->rotation.x;
        o->rotation.y = owner->rotation.y;
        o->rotation.z = owner->rotation.z;
        o->scale.x = 0.0f;
        o->scale.y = 0.0f;
        o->scale.z = 0.0f;
        o->selected = variant;
        o->models[0]->active = 1;
        o->models[0]->flags = 15;
        model_bank_bind_part_origin(o->models[1], 0, 5, player_effect_model_banks[owner->id]);
        o->models[1]->active = 1;
        o->models[1]->flags = 63;
        o->models[1]->rotation.y = 16384;
        collision_body_config_set(o, 1, 49, 0, 256, ~(1 << o->id), 0, 48);
        actor_select_player_animation(o, 99);
        o->event = 2;
    }
}
