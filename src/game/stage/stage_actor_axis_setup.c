/* @unit 0c0d1d44-0c0d1e00 @fill 00 */
#include "ps2_math.h"
typedef struct Actor Actor;
typedef struct Part {
    char pad0[6];
    short flags;
    void *model;
    char padc[108];
    Vec3 direction;
} Part;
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

extern signed char stage_area;
extern const char stage_actor_axis_uv_scroll[];
extern void object_destroy_and_unlink(Actor *);
extern void actor_build_axis_flags(unsigned short *, Vec3 *);
extern void mesh_shift_uv_with_wrap(void *, const void *);

void stage_tick_actor_axis_setup(Actor *actor)
{
    int i;
    if (stage_area) {
        object_destroy_and_unlink(actor);
        return;
    }
    switch (actor->phase) {
    case 0:
        actor->phase++;
        actor->visible = 1;
        actor_build_axis_flags(&actor->flags, &actor->rotation);
        for (i = 0; i < actor->count; i++) {
            Part *part = actor->parts[i];
            actor_build_axis_flags((unsigned short *)&part->flags, &part->direction);
        }
        /* fall through */
    case 1:
        switch (actor->variant) {
        case 0:
            break;
        case 1:
            mesh_shift_uv_with_wrap(actor->parts[0]->model, stage_actor_axis_uv_scroll);
            break;
        }
        break;
    }
}
