/* @unit 0c1605f4-0c1606f4 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct {
    char pad0[20];
    signed char state;
    char pad21[7];
    short timer, timer2;
    char pad32[164];
    Model *model;
} Object;
extern int effect_model_bank;
extern int effect_spinning_scale_frames[][2];
int model_bank_bind_part_origin(Model *, int, int, int);
void object_destroy_and_unlink(Object *);
void effect_spinning_scale_tick(Object *p)
{
    Model *m = p->model;
    if (++p->timer >= 8)
        p->timer = 0;
    model_bank_bind_part_origin(m, effect_spinning_scale_frames[p->timer][0], 18,
                                effect_model_bank);
    m->rotation.z -= 728;
    switch (p->state) {
    case 0:
        m->scale.x += 0.03f;
        m->scale.y = m->scale.z = m->scale.x;
        if (m->scale.x > 0.5f) {
            p->timer2 = 6;
            ++p->state;
        }
        break;
    case 1:
        if (--p->timer2 <= 0)
            ++p->state;
        break;
    case 2:
        m->scale.x -= 0.08f;
        if (!(m->scale.x > 0.0f)) {
            m->scale.x = 0.0f;
            ++p->state;
        }
        m->scale.y = m->scale.z = m->scale.x;
        break;
    case 3:
        object_destroy_and_unlink(p);
        return;
    }
}
