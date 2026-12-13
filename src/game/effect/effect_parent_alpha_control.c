/* @unit 0c0e6b48-0c0e6c60 @fill EE -extra=a=400 */
#include "ps2_math.h"
typedef Vec3 Vector;
typedef struct Actor {
    char pad0[4];
    void (*callback)(struct Actor *);
    char pad8[8];
    struct Actor *parent;
    signed char phase, subphase;
    char pad16[6];
    short timer;
    char pad1e[70];
    Vector anchor_position;
    char pad70[52];
    Vector *anchor;
    signed char visible, priority;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha;
} Actor;
extern int common_model_bank;
int model_bank_get_part_count(int, int);
Actor *object_create_with_initializer(int, int, int);
int model_bank_bind_object_parts(Actor *, int, int);
void object_destroy_and_unlink(Actor *);
void effect_parent_alpha_tick(Actor *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->visible = 1;
        e->timer = 0;
        e->alpha = 0;
    case 1:
        switch (e->subphase) {
        case 0:
            e->alpha += 0.033333335f;
            if (!(e->alpha < 1.0f))
                e->subphase++;
            break;
        case 1:
            if (e->parent->subphase == 1)
                e->subphase++;
            break;
        case 2:
            if (e->parent->timer <= 40)
                e->subphase++;
            break;
        case 3:
            e->alpha -= 0.033333335f;
            if (!(e->alpha > 0.0f))
                object_destroy_and_unlink(e);
            break;
        }
    }
}
void effect_spawn_parent_alpha(Actor *parent)
{
    Actor *e;
    int resource = model_bank_get_part_count(72, common_model_bank);
    e = object_create_with_initializer(5, 0, resource);
    if (e) {
        model_bank_bind_object_parts(e, 72, common_model_bank);
        e->flags = 1039;
        e->priority = 33;
        e->anchor = &parent->anchor_position;
        e->parent = parent;
        e->callback = effect_parent_alpha_tick;
    }
}
