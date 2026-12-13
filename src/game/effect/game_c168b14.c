/* @unit 0c168b14-0c168c20 */
#include "ps2_math.h"
typedef struct Object {
    signed char pad0, kind, variant;
    char pad3;
    void (*update)(void);
    char pad8[12];
    signed char state;
    char pad21[19];
    Vec3 pos, angle;
} Object;
Object *object_create_with_initializer(int, int, int);
void actor_select_default_animation(Object *, int);
void collision_body_config_set(Object *, int, int, int, int, int, int, int);
int object_destroy_and_unlink(Object *);
void effect_heading_projectile_tick(void);

int effect_heading_projectile_launch(Object *p)
{
    Object *q;
    switch (p->state) {
    case 0:
        if (p->variant == 1) {
            if ((q = object_create_with_initializer(1, 0, 1)) != 0) {
                int mask;
                q->kind = p->kind;
                q->update = effect_heading_projectile_tick;
                mask = ~(1 << p->kind);
                actor_select_default_animation(q, 0x51);
                collision_body_config_set(q, 3, 9, 0, 0x100, mask, 0, 0xf0);
                q->pos = p->pos;
                q->angle = p->angle;
            }
        } else {
            if ((q = object_create_with_initializer(5, 0, 1)) != 0) {
                q->kind = p->kind;
                q->update = effect_heading_projectile_tick;
                q->pos = p->pos;
                q->angle = p->angle;
            }
        }
    }
    return object_destroy_and_unlink(p);
}
void effect_spawn_heading_projectile_launcher(int kind, Vec3 *pos, Vec3 *angle, int variant)
{
    Object *p;
    if ((p = object_create_with_initializer(5, 0, 1)) != 0) {
        p->kind = (signed char)kind;
        p->update = (void (*)(void))effect_heading_projectile_launch;
        p->variant = (signed char)variant;
        p->pos = *pos;
        p->angle = *angle;
    }
}
