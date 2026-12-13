/* @unit 0c0ee318-0c0ee3d8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct Actor Actor;
typedef struct Part {
    unsigned char kind;
    char pad1[5];
    unsigned short flags;
    char pad8[100];
    Vec3 value;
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
extern int common_model_bank;
extern const Vec3 stage_bulb_burst_offset[];
extern Actor *object_create_with_initializer(int, int, int);
extern void stage_timed_reveal_tick(Actor *);
extern int model_bank_bind_single_part(Part *, int, int, int);

void stage_spawn_quad_part_actor(void)
{
    const Vec3 *src;
    int limit;
    Actor *actor;
    int i, offset, id;
    limit = 4;
    if ((actor = object_create_with_initializer(5, 0, limit)) == 0)
        return;
    actor->tick = stage_timed_reveal_tick;
    actor->layer = -1;
    actor->flags = 15;
    actor->mode = 33;
    actor->sx = actor->sz = actor->sy = 1.0f;
    src = stage_bulb_burst_offset + 1;
    id = 96;
    offset = i = 0;
    do {
        Part *part = *(Part **)((char *)actor->parts + offset);
        model_bank_bind_single_part(part, 0, id, common_model_bank);
        part->kind = 1;
        part->flags = 15;
        part->value = *src++;
        id++;
        offset += sizeof(Part *);
    } while (++i < limit);
}
