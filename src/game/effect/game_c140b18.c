/* @unit 0c140b18-0c140cc0 @fill 00 */
#include "ps2_math.h"
#include "ps2_effect.h"
#include "ps2_actor.h"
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
    char pad22[6];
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
    char pad104[0x131 - 0x104];
    char hit;
    char pad132[0x404 - 0x132];
    int collision;
} Object;

extern int player_effect_model_banks[];
#define RESOURCE_TABLE player_effect_model_banks
extern GamePlayer player_table[];
#define player_table ((char *)player_table) /* this unit's view */
#define PLAYER_OBJECT(id) ((Object *)(player_table + (id)*0x3938))
extern int effect_c140b18_model_slots[];
#define MODEL_SLOTS effect_c140b18_model_slots
extern void effect_tick_aimed_contact_burst(Object *);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void matrix_extract_origin_thunk(void *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void collision_body_config_set(Object *, int, int, int, int, int, int, int);
extern void actor_select_player_animation(Object *, int);

/* manual: attach an effect to the selected player part and offset it along its angles. */
void effect_spawn_aimed_contact_burst(Object *parent, char slot)
{
    Object *o;
    float distance;
    if ((o = object_create_with_initializer(
             1, 0, model_bank_get_part_count(0, RESOURCE_TABLE[parent->id]))) == 0)
        return;
    o->update = effect_tick_aimed_contact_burst;
    o->id = parent->id;
    o->owner = parent;
    model_bank_bind_object_parts(o, 0, RESOURCE_TABLE[parent->id]);
    o->enabled = 1;
    o->flags = 15;
    o->kind = 33;
    matrix_extract_origin_thunk(
        PLAYER_OBJECT(parent->id)->models[MODEL_SLOTS[(unsigned char)slot]]->matrix, &o->position);
    o->scale.x = o->scale.y = o->scale.z = 1.0f;
    o->rotation = parent->rotation;
    distance = 50.0f;
    o->position.x +=
        (math_sin_angle16(0x14000 - o->rotation.x) * math_cos_angle16(0x14000 - o->rotation.y)) *
        distance;
    o->position.y -= math_cos_angle16(0x14000 - o->rotation.x) * distance;
    o->position.z +=
        (math_sin_angle16(0x14000 - o->rotation.x) * math_sin_angle16(0x14000 - o->rotation.y)) *
        distance;
    collision_body_config_set(o, 1, 48, 0, 256, ~(1 << o->id), 0, 240);
    actor_select_player_animation(o, slot + 96);
}
