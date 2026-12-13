/* @unit 0c1254e8-0c125704 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Impact burst on the player: drop in from above, flicker its ring, then widen, flatten and fade. */
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Object Object;
struct Object {
    signed char active, id;
    char pad2[2];
    void (*update)(Object *);
    char pad8[12];
    signed char phase, sub;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vec3 position;
    char pad34[12];
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char visible, mode;
    char padaa[2];
    short flags;
    char padae[2];
    struct {
        float alpha, red, green, blue;
    } tint;
    int count;
    Model *parts[2];
};
extern int player_effect_model_banks[];
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Object *);
void effect_impact_ring_burst_tick(Object *e);

void effect_spawn_impact_ring_burst(Object *p)
{
    Object *e;
    int i;
    if ((e = object_create_with_initializer(5, 0, 2)) != 0) {
        for (i = 0; i < e->count; i++)
            model_bank_bind_single_part(e->parts[i], i, 0, player_effect_model_banks[p->id]);
        e->update = effect_impact_ring_burst_tick;
        e->id = p->id;
        e->flags = 0x21f;
        e->mode = 33;
        e->update = effect_impact_ring_burst_tick;
        e->position = p->position;
        e->scale.x = e->scale.z = 2.0f;
        e->scale.y = 1.0f;
        e->tint.blue = 1.0f;
        e->tint.green = 1.0f;
        e->tint.red = 1.0f;
    }
}

void effect_impact_ring_burst_tick(Object *e)
{
    switch (e->phase) {
    case 0:
        e->position.y += 200.0f;
        e->timer = 8;
        e->phase++;
        e->sub = 0;
        e->visible = 1;
    case 1:
        switch (e->sub) {
        case 0:
            e->position.y -= 50.0f;
            if (e->timer & 1)
                e->parts[1]->rotation.y = 0;
            else
                e->parts[1]->rotation.y = 0x4000;
            if (e->timer & 2)
                e->scale.z = (e->scale.x += 0.2f);
            else
                e->scale.z = (e->scale.x -= 0.2f);
            e->timer--;
            if (e->timer == 0) {
                e->timer = 5;
                e->sub++;
            }
            break;
        case 1:
            if (e->timer & 1)
                e->parts[1]->rotation.y = 0;
            else
                e->parts[1]->rotation.y = 0x4000;
            if (e->timer & 2)
                e->scale.z = (e->scale.x += 0.2f);
            else
                e->scale.z = (e->scale.x -= 0.2f);
            e->scale.z = (e->scale.x += 0.8f);
            e->scale.y -= 0.1f;
            e->tint.red -= 0.2f;
            if (e->tint.red < 0.0f)
                e->tint.red = 0.0f;
            e->tint.green = e->tint.blue = e->tint.red;
            e->timer--;
            if (e->timer != 0)
                break;
            e->phase++;
            break;
        }
        break;
    case 2:
        object_destroy_and_unlink(e);
        break;
    }
}
