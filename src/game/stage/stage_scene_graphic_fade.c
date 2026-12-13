/* @unit 0c04f824-0c04f8c4 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, owner;
    char pad2[2];
    void (*handler)(Obj *);
    char pad8[12];
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[10];
    Vec3 position;
    char pad34[12];
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char visible, layer;
    char padaa[2];
    short attr;
    char padae[2];
    float alpha;
    char padb4[0xc4 - 0xb4];
    Model *parts[9];
};
extern Obj *object_create_with_initializer(int, int, int);
extern void scene_timed_alpha_fade(Obj *);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern int common_model_bank;
extern Vec3 route_map_place_positions[9];

void stage_scene_graphic_fade_tick(Obj *o)
{
    switch (o->phase) {
    case 0:
        o->visible = 1;
        o->alpha = 0.0f;
        o->timer = 180;
        o->phase++;
        /* fall through */
    case 1:
        if (--o->timer == 0) {
            o->timer = 20;
            o->phase++;
        }
        break;
    case 2:
        o->alpha += 0.05f;
        if (--o->timer == 0) {
            o->timer = 120;
            o->phase++;
        }
        break;
    case 3:
        if (--o->timer == 0) {
            o->timer = 20;
            o->phase++;
        }
        break;
    case 4:
        o->alpha -= 0.05f;
        if (--o->timer == 0) {
            o->timer = 60;
            o->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(o);
    }
}
