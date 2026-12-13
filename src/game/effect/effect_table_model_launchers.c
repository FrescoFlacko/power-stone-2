/* @unit 0c162770-0c1629b0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    int model, collide, sound;
    float speed, gravity;
} LaunchDef;
typedef struct {
    signed char model, count, frame, collide, sound;
} SpawnDef;
typedef struct Part {
    signed char flag;
    char pad1[5];
    short w6;
} Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[32];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    Vec3 accel;
    char pad100[68];
    signed char visible, s169;
    char pad170[2];
    short fade;
    char pad174[22];
    Part *parts[16];
};
extern int effect_model_bank;
extern const SpawnDef effect_table_model_spawn_defs[];
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Part *, int, int, int);
extern void actor_select_default_animation(Obj *, int);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);

Obj *effect_launch_configured_projectile(int player, Vec3 *pos, Ang3 *angles, LaunchDef *def)
{
    Obj *obj;
    int mask;
    float speed;
    float gravity;
    int part_count;
    if (player < 0)
        mask = 1103;
    else
        mask = ~(1 << player);
    part_count = model_bank_get_part_count(def->model, effect_model_bank);
    if ((obj = object_create_with_initializer(1, 0, part_count)) != 0) {
        model_bank_bind_object_parts(obj, def->model, effect_model_bank);
        obj->id = player;
        obj->fade = 15;
        obj->s169 = 33;
        actor_select_default_animation(obj, def->sound);
        collision_body_config_set(obj, 3, def->collide, 0, 256, mask, mask, 240);
        obj->position = *pos;
        obj->rotation = *angles;
        speed = def->speed;
        gravity = def->gravity;
        obj->velocity.z = speed * math_cos_angle16(angles->y);
        obj->velocity.x = speed * math_sin_angle16(angles->y);
        obj->velocity.y = 0.0f;
        obj->accel.y = gravity;
        obj->scale.x = (obj->scale.y = (obj->scale.z = 1.0f));
        return obj;
    }
    return 0;
}

Obj *effect_spawn_table_model_set(int player, int index)
{
    const SpawnDef *def = &effect_table_model_spawn_defs[index];
    Obj *obj;
    int i, stride;
    long n;
    int mask;
    if (def->count <= 0) {
        if ((obj = object_create_with_initializer(
                 1, 0, model_bank_get_part_count(def->model, effect_model_bank))) != 0)
            model_bank_bind_object_parts(obj, def->model, effect_model_bank);
    } else {
        if ((obj = object_create_with_initializer(1, 0, n = def->count)) != 0) {
            /* Keep the byte offset separate from the part count. */
            for (i = 0, stride = 0; i < n; ++i, stride += 4) {
                model_bank_bind_part_origin((*(Part **)((char *)&obj->parts[0] + stride)),
                                            def->frame, def->model, effect_model_bank);
                (*(Part **)((char *)&obj->parts[0] + stride))->flag = 1;
                (*(Part **)((char *)&obj->parts[0] + stride))->w6 = 15;
            }
        }
    }
    if (obj) {
        obj->id = player;
        obj->fade = 15;
        obj->s169 = 33;
        mask = (player < 0) ? (15) : (~(1 << player));
        actor_select_default_animation(obj, def->sound);
        collision_body_config_set(obj, 3, def->collide, 0, 256, mask, mask, 240);
    }
    return obj;
}
