/* @unit 0c04f5a4-0c04f824 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Allocate the fading scene graphic and position its nine model parts. */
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
extern int common_model_bank;
extern Vec3 route_map_place_positions[9];

#define PLACE_PART(k, frame)                                     \
    m = e->parts[k];                                             \
    model_bank_bind_single_part(m, 0, frame, common_model_bank); \
    m->active = 1;                                               \
    m->flags = 31;                                               \
    p = &route_map_place_positions[k];                           \
    m->position.x = p->x - 150.0f;                               \
    m->position.y = p->y;                                        \
    m->position.z = 10000.0f;

void scene_spawn_fading_graphic(void)
{
    Obj *e;
    Model *m;
    Vec3 *p;
    if ((e = object_create_with_initializer(8, 0, 9)) == 0)
        return;
    e->handler = scene_timed_alpha_fade;
    e->owner = -1;
    e->position.x /= 64.0f;
    e->position.y /= 64.0f;
    e->position.z = -10.0f;
    e->scale.x = e->scale.y = 0.015625f;
    e->scale.z = 0.00000015625f;
    e->attr = 0x41f;
    e->layer = 33;
    e->position.x = 0.0f;
    e->position.y = 0.0f;
    e->position.x += 2.34375f;
    PLACE_PART(0, 2)
    PLACE_PART(1, 2)
    PLACE_PART(2, 2)
    PLACE_PART(3, 2)
    PLACE_PART(4, 2)
    PLACE_PART(5, 3)
    PLACE_PART(6, 2)
    PLACE_PART(7, 2)
    {
        const float depth = 10000.0f;
        m = e->parts[8];
        model_bank_bind_single_part(m, 0, 3, common_model_bank);
        m->active = 1;
        m->flags = 31;
        p = &route_map_place_positions[8];
        m->position.x = p->x - 150.0f;
        m->position.y = p->y;
        m->position.z = depth;
    }
}
