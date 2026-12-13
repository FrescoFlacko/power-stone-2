/* @unit 0c151904-0c151c18 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[0x7c - 8];
    int rot_y;
    char pad80[4];
    Vec3 scale;
} Model;
typedef struct Obj Obj;
struct Obj {
    signed char kind, id;
    char pad2[2];
    void (*handler)(Obj *);
    char pad8[12];
    signed char state;
    char pad15[7];
    short timer;
    char pad1e[10];
    Vec3 position;
    int rot_x, rot_y, rot_z;
    char pad40[24];
    Vec3 accel;
    char pad64[0xa8 - 0x64];
    signed char enabled, alpha;
    char padaa[2];
    unsigned short flags;
    char padae[2];
    float fade;
    Vec3 color;
    char padc0[4];
    Model *models[3];
};

extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern int rand(void);
extern int effect_model_bank;
extern char scene_puff_color_white;

void effect_triple_puff_tick(Obj *o);

void effect_triple_puff_spawn(Vec3 *position, int heading)
{
    Obj *o;
    signed char i;
    if ((o = object_create_with_initializer(5, 1, 3)) != 0) {
        o->id = -1;
        o->handler = effect_triple_puff_tick;
        o->enabled = 1;
        o->flags = 527;
        o->alpha = 1;
        o->rot_x = o->rot_z = 0;
        o->position = *position;
        o->rot_y = heading;
        for (i = 0; i < 3; i++) {
            model_bank_bind_single_part(o->models[i], 0, 13, effect_model_bank);
            o->models[i]->active = 1;
            o->models[i]->flags = 63;
        }
    }
}

void effect_triple_puff_spawn_thunk(Vec3 *position, int heading)
{
    effect_triple_puff_spawn(position, heading);
}

/* Legacy callers supply the effect and part index, but the hook consumes neither. */
void effect_model_noop(char *effect, signed char model_index)
{
}

void effect_triple_puff_tick(Obj *o)
{
    signed char i;
    /* Unreachable stores: SHC colouring weights for the shared 0 / 0.0f / 1.0f registers. */
    if (0U) {
        o->rot_x = 0;
        o->rot_x = 0;
        o->rot_x = 0;
        o->fade = 0.0f;
        o->fade = 1.0f;
        o->fade = 0.0f;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 30;
        if (scene_puff_color_white == 0) {
            o->color.x = 0.75f;
            o->color.y = 0.0f;
            o->color.z = 0.0f;
        } else {
            o->color.x = 1.0f;
            o->color.y = 1.0f;
            o->color.z = 1.0f;
        }
        for (i = 0; i < 3; i++) {
            o->models[i]->scale.x = o->models[i]->scale.y = o->models[i]->scale.z = 0.25f;
            {
                short d = rand() % 21 - 11;
                o->models[i]->rot_y += (int)((float)d * 65536.0f / 360.0f);
            }
            o->models[i]->rot_y &= 0xffff;
            rand();
        }
        if (0U) {
            o->fade = 0.25f;
            o->rot_x = 21;
            o->fade = 1.0f;
        }
        o->accel.z = 0.0f;
        o->accel.x = 0.0f;
        o->accel.y = -0.75f;
    case 1:
        for (i = 0; i < 3; i++) {
            effect_model_noop((char *)o, i);
            if (0U)
                o->rot_x = 0;
            o->models[i]->scale.x += 0.0625f;
            o->models[i]->scale.y += 0.0625f;
            o->models[i]->scale.z += 0.0625f;
        }
        if (--o->timer == 25) {
            o->state++;
            o->flags |= 0x400;
            o->fade = 1.0f;
        }
        break;
    case 2:
        for (i = 0; i < 3; i++) {
            effect_model_noop((char *)o, i);
            o->models[i]->scale.x += 0.0625f;
            o->models[i]->scale.y += 0.0625f;
            o->models[i]->scale.z += 0.0625f;
        }
        o->fade += -0.04f;
        if (--o->timer == 0) {
            o->state++;
            o->fade = 0.0f;
        }
        break;
    default:
        object_destroy_and_unlink(o);
    }
}
