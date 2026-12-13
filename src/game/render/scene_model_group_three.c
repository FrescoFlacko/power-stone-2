/* @unit 0c051958-0c051a14 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef struct Actor Actor;
typedef LightPart Part;
struct Actor {
    char pad0;
    signed char layer, variant, pad3;
    void (*tick)(Actor *);
    char pad8[8];
    Actor *parent;
    signed char phase;
    char pad15[15];
    short heading;
    char pad26[2];
    Vec3 position, rotation;
    float sx, sy, sz;
    char pad4c[88];
    void *attachment;
    unsigned char visible, mode;
    char padaa[2];
    unsigned short flags;
    char padae[18];
    int count;
    Part *parts[1];
};
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Actor *, int, int);
extern Actor *object_create_with_initializer(int, int, int);

extern int common_model_bank;
extern int scene_model_group_three_models[];
extern int scene_model_group_three_count;
extern void object_destroy_and_unlink(Actor *);

void scene_tick_group_three_model(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->phase++;
        actor->visible = 1;
        break;
    case 1:
        return;
    default:
        object_destroy_and_unlink(actor);
        break;
    }
}

void scene_spawn_group_three_model(int model)
{
    Actor *actor;
    int n = model_bank_get_part_count(model, common_model_bank);
    if ((actor = object_create_with_initializer(5, 0, n)) != 0) {
        model_bank_bind_object_parts(actor, model, common_model_bank);
        actor->layer = -1;
        actor->tick = scene_tick_group_three_model;
        actor->flags = 15;
        actor->mode = 33;
    }
}

void scene_spawn_model_group_three(void)
{
    int i;
    register int *model;
    for (i = 0, model = scene_model_group_three_models; i < scene_model_group_three_count; i++) {
        int model_id = *model;
        ++model;
        scene_spawn_group_three_model(model_id);
    }
}
