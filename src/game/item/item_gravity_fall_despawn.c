/* @unit 0c0e4ce8-0c0e4dac @fill 00 */
#include "ps2_math.h"
typedef Ang3s Angles;
typedef struct Item {
    signed char active, player, variant;
    char pad3[17];
    signed char phase, state;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    int pitch, yaw, roll;
    Vec3 scale, velocity, acceleration, model_position;
    char pad112[52];
    void *anchor;
    signed char visible, mode;
    short pad170;
    short flags;
    char pad174[18];
    int model_count;
    void *models[16];
    char pad260[38];
    Angles angles;
    char pad304[748];
    unsigned char kind;
} Item;
extern signed char item_definition_anims[];
extern void item_enter_state(void *, int, int);
extern void effects_spawn_configured_burst(void *, int, int, int);
extern int item_spawn_random_thrown(Vec3 *, int, int), rand(void);
extern void effect_spawn_at_position(int, Vec3 *);

typedef struct {
    char pad[6];
    short flags;
    char pad8[112];
    int rotation[3];
} Model;
extern void actor_build_axis_flags(void *, void *), object_destroy_and_unlink(Item *),
    vector3_add(Vec3 *, Vec3 *, Vec3 *);
void item_gravity_fall_despawn_tick(Item *p)
{
    int i;
    Model *m;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->visible = 1;
        actor_build_axis_flags(&p->flags, &p->pitch);
        for (i = 0; i < p->model_count; i++) {
            m = (Model *)p->models[i];
            actor_build_axis_flags(&m->flags, m->rotation);
        }
    case 1:
        p->velocity.y += p->acceleration.y;
        vector3_add(&p->position, &p->position, &p->velocity);
        if (p->velocity.y < 0.0f && p->position.y < -100.0f)
            object_destroy_and_unlink(p);
        break;
    }
}
