/* @unit 0c164d20-0c164fa8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char state;
    char pad21[7];
    short timer;
    short life;
    char pad32[8];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    Vec3 velocity;
    char pad88[0xa8 - 88];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[0xc4 - 174];
    Part *parts[8];
    char pad228[305 - 228];
    signed char hit_a, hit_b;
    char pad307[1028 - 307];
    int hit_c;
};
extern signed char current_stage;
extern signed char stage_layout_switching;
extern int effect_model_bank;
extern float effect_random_offset_tilt_radius[];
extern Vec3 effect_tilt_unit_scale;
extern Vec3 effect_tilt_zero_vector;
extern Obj *object_create_with_initializer(int, int, int);
extern int rand(void);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void actor_select_default_animation(Obj *, int);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void object_destroy_and_unlink(Obj *);
void effect_twin_part_tilt_envelope_tick(Obj *);

void effect_spawn_random_offset_tilt(signed char id, Vec3 *position)
{
    Obj *o;
    int a[3];
    if ((o = object_create_with_initializer(1, 0, 2)) != 0) {
        o->id = id;
        o->callback = effect_twin_part_tilt_envelope_tick;
        o->variant = 0;
        o->timer = 0;
        o->position = *position;
        a[0] = (rand() % 16) << 12;
        a[1] = (rand() % 16) << 12;
        o->position.x += math_cos_angle16(a[0]) * effect_random_offset_tilt_radius[0];
        o->position.y += math_sin_angle16(a[1]) * effect_random_offset_tilt_radius[0];
        actor_select_default_animation(o, 116);
        collision_body_config_set(o, 3, 6, 0, 256, -1, 0, 0);
    }
}

void effect_tick_spinning_tilt_emitter(Obj *o)
{
    if (!current_stage) {
        if (stage_layout_switching)
            o->state = 2;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->visible = 1;
        o->fade = 15;
        o->scale = effect_tilt_unit_scale;
        model_bank_bind_single_part(o->parts[0], 0, 50, effect_model_bank);
        model_bank_bind_single_part(o->parts[1], 1, 50, effect_model_bank);
        o->parts[0]->flags = 47;
        o->parts[1]->flags = 31;
        o->parts[1]->scale = effect_tilt_zero_vector;
    case 1:
        o->parts[1]->rotation.y += 2048;
        if (o->hit_a || o->hit_b)
            goto hit;
        if (o->hit_c) {
        hit:
            o->state++;
            effect_spawn_random_offset_tilt(o->id, &o->position);
            return;
        }
        if (o->timer <= 10)
            interp_vec3_linear(&o->parts[1]->scale, &effect_tilt_unit_scale,
                               &effect_tilt_zero_vector, o->timer, 10, 0);
        if (++o->timer >= o->life) {
            effect_spawn_random_offset_tilt(o->id, &o->position);
            object_destroy_and_unlink(o);
            return;
        }
        vector3_add(&o->position, &o->position, &o->velocity);
        break;
    default:
        object_destroy_and_unlink(o);
    }
}
