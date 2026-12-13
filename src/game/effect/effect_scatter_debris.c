/* @unit 0c12d4cc-0c12d748 @fill 00 */
#include "ps2_math.h"
extern const float effect_scatter_debris_scales[];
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
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad88[80];
    signed char visible, s169;
    char pad170[2];
    short fade;
    char pad174[2];
    float alpha;
    char pad180[16];
    Part *parts[1];
};
extern int player_effect_model_banks[];
#define effect_scatter_debris_scales (effect_scatter_debris_scales)
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Part *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern int rand(void);
void effect_scatter_debris_tick(Obj *);

void effect_spawn_scatter_debris(Obj *p)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 1)) == 0)
        return;
    o->id = p->id;
    o->callback = effect_scatter_debris_tick;
    o->position = p->position;
    o->rotation = p->rotation;
    o->velocity.x = o->velocity.y = o->velocity.z = 0.0f;
    o->scale.x = o->scale.y = o->scale.z = 1.0f;
    o->scale.x = o->scale.y = o->scale.z = effect_scatter_debris_scales[rand() % 8] + 3.0f;
    o->rotation.x += (int)((float)(rand() % 360) * 65536.0f / 360.0f);
    o->rotation.y += (int)((float)(rand() % 360) * 65536.0f / 360.0f);
    o->rotation.z += (int)((float)(rand() % 360) * 65536.0f / 360.0f);
    o->rotation.x &= 0xffff;
    o->rotation.y &= 0xffff;
    o->rotation.z &= 0xffff;
    o->velocity.x = math_cos_angle16(0x14000 - o->rotation.y) *
                    math_sin_angle16(0x14000 - o->rotation.x) * 50.0f;
    o->velocity.z = math_sin_angle16(0x14000 - o->rotation.y) *
                    math_sin_angle16(0x14000 - o->rotation.x) * 50.0f;
    o->velocity.y = -(math_cos_angle16(0x14000 - o->rotation.x) * 50.0f);
    o->visible = 1;
    o->fade = 1055;
    o->s169 = 33;
    o->alpha = 1.0f;
    o->owner = p;
    o->timer = 8;
    model_bank_bind_part_origin(o->parts[0], o->id, 2, player_effect_model_banks[o->id]);
    o->parts[0]->flag = 1;
    o->parts[0]->w6 = 15;
}

void effect_scatter_debris_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        switch (e->subphase) {
        case 0:
            if (--e->timer == 0) {
                e->timer = 4;
                e->subphase++;
            }
            break;
        case 1:
            if ((e->alpha = (float)e->timer / 4.0f) <= 0.0f)
                e->phase = 10;
            e->timer--;
            break;
        }
        vector3_add_in_place(&e->position, &e->velocity);
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
