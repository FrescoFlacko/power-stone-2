/* @unit 0c0e648c-0c0e6580 @fill EE @poolalign 4 -extra=a=400 */
#include "ps2_stage_props.h"
#include "ps2_math.h"
typedef Vec3i Vector;
typedef struct {
    char pad[6];
    short flags;
} Part;
typedef struct Actor {
    char pad0;
    signed char group;
    char pad2[2];
    void (*callback)(struct Actor *);
    char pad8[8];
    struct Actor *owner;
    char pad14[16];
    short index;
    char pad26[2];
    Vector position;
    char pad34[12];
    float scale_x, scale_y, scale_z;
    char pad4c[93];
    unsigned char priority;
    char padaa[2];
    short flags;
    char padae[6];
    float value_x, value_y, value_z;
    int count;
    Part *parts[2];
    char padcc[848];
    short model_index;
} Actor;
extern StageAnchorSlot stage_glow_anchor_slot;
#define stage_anchor (stage_glow_anchor_slot.value[0])
extern int common_model_bank;
extern Vector stage_glow_anchor_template_position;
#define template_position stage_glow_anchor_template_position
Actor *object_create_with_initializer(int, int, int);
int model_bank_bind_single_part(Part *, int, int, int);
void vec3_transform_vector_with_matrix(Vector *, Vector *);
void stage_glow_owner_cued_tick(Actor *);
Actor *stage_glow_owner_cued_spawn(Actor *parent)
{
    ObjectHead *anchor = stage_anchor;
    Actor *e;
    unsigned int off;
    Part *p;
    if ((e = object_create_with_initializer(5, 0, 2)) != 0) {
        int (*prepare)(Part *, int, int, int) = model_bank_bind_single_part;
        int *bank = &common_model_bank;
        for (off = 0;;) {
            int resource_bank = *bank;
            p = *(Part **)((char *)e->parts + off);
            prepare(p, 0, 85, resource_bank);
            p->flags = 15;
            off += 4;
            if (off >= 8)
                break;
        }
        e->callback = stage_glow_owner_cued_tick;
        e->group = -1;
        e->flags = 543;
        e->priority = 33;
        e->scale_x = e->scale_y = e->scale_z = 0.5f;
        e->value_x = 1.0f;
        e->value_y = 1.0f;
        e->value_z = 0.0f;
        e->position = template_position;
        vec3_transform_vector_with_matrix(&e->position, (Vector *)anchor->matrix);
        {
            short *model_index = &e->model_index;
            e->owner = parent;
            *model_index = parent->index;
        }
        return e;
    }
    return 0;
}
