/* @unit 0c141358-0c1415e0 @fill 00 */
#include "ps2_math.h"
#include "ps2_object.h"
extern const int owner_node_spark_fan_nodes[];
typedef ObjectPosition Node;
typedef struct {
    Node *nodes[16];
    char pad[0x3938 - 64];
} PlayerModels;
typedef struct Owner {
    signed char active, id;
    char pad2[38];
    Vec3 position;
    Ang3 rotation;
} Owner;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Owner *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad88[0xa8 - 88];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
};
extern int player_effect_model_banks[];
extern PlayerModels player_table_node0[];
#define NODE_FOR_VARIANT (owner_node_spark_fan_nodes)
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void actor_select_player_animation(Obj *, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
void update_owner_node_spark_fan(Obj *e);

void spawn_owner_node_spark_fan(Owner *owner, unsigned char variant)
{
    Obj *o;
    if ((o = object_create_with_initializer(
             1, 0, model_bank_get_part_count(9, player_effect_model_banks[owner->id]))) != 0) {
        o->callback = update_owner_node_spark_fan;
        o->id = owner->id;
        o->owner = owner;
        o->variant = variant;
        model_bank_bind_object_parts(o, 9, player_effect_model_banks[owner->id]);
        o->visible = 1;
        o->fade = 31;
        o->s169 = 33;
        matrix_extract_origin_thunk(
            &player_table_node0[owner->id].nodes[NODE_FOR_VARIANT[variant]]->position,
            &o->position);
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->rotation = owner->rotation;
        o->position.y = owner->position.y;
        collision_body_config_set(o, 1, 48, 0, 256, ~(1 << o->id), 0, 240);
        actor_select_player_animation(o, 99);
    }
}

void update_owner_node_spark_fan(Obj *e)
{
    switch (e->phase) {
    case 0:
        if (e->variant < 3)
            e->rotation.y = (int)((-10.0f + (float)(e->variant - 0) * 15.0f) * 65536.0f / 360.0f) +
                            e->rotation.y;
        else
            e->rotation.y = (int)((-20.0f + (float)(e->variant - 3) * 15.0f) * 65536.0f / 360.0f) +
                            e->rotation.y;
        e->velocity.x = math_sin_angle16(0x14000 - e->rotation.x) *
                        math_cos_angle16(0x14000 - e->rotation.y) * 50.0f;
        e->velocity.y = math_cos_angle16(0x14000 - e->rotation.x) * 50.0f;
        e->velocity.z = math_sin_angle16(0x14000 - e->rotation.x) *
                        math_sin_angle16(0x14000 - e->rotation.y) * 50.0f;
        e->timer = 20;
        e->phase++;
    case 1:
        e->position.x += e->velocity.x;
        e->position.y -= e->velocity.y;
        e->position.z += e->velocity.z;
        if (--e->timer == 0) {
            e->timer = 10;
            e->phase++;
        }
        break;
    case 2:
        e->scale.y -= 0.1f;
        if (--e->timer == 0)
            e->phase++;
        break;
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}
