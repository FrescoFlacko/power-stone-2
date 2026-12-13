/* @unit 0c0d3f0c-0c0d4010 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Part;
typedef struct {
    short owner_id;
} Link;
typedef struct StageObj StageObj;
struct StageObj {
    char pad0[0x10];
    StageObj *owner; /* 0x10 */
    signed char phase; /* 0x14 */
    char pad15;
    signed char step; /* 0x16 */
    char pad17[0x24 - 0x17];
    short id; /* 0x24 */
    char pad26[0x34 - 0x26];
    Ang3 rotation; /* 0x34 */
    char pad40[0x64 - 0x40];
    float matrix[16]; /* 0x64 */
    char padA4[0xa8 - 0xa4];
    signed char enabled; /* 0xa8 */
    char padA9[3];
    short flags; /* 0xac */
    char padAE[0xc0 - 0xae];
    int part_count; /* 0xc0 */
    Part *parts[16]; /* 0xc4 */
    char pad104[0x41c - 0x104];
    Link link; /* 0x41c */
};
extern signed char stage_area;
extern void object_destroy_and_unlink(StageObj *);
extern void actor_build_axis_flags(short *, Ang3 *);
extern void matrix_extract_translation_vec3(float *, Vec3 *);
extern StageObj *item_spawn_by_type(int, int, int, Vec3 *, int);

/* Stage part tied to its parent: once the parent reaches step 3, spawn object 12 just below it. */
void stage_tick_linked_child_spawner(StageObj *e)
{
    Link *link = &e->link;
    Vec3 at;
    StageObj *child;
    int i;
    if (stage_area != 0) {
        object_destroy_and_unlink(e);
        return;
    }
    if (link->owner_id != e->owner->id) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        actor_build_axis_flags(&e->flags, &e->rotation);
        for (i = 0; i < e->part_count; i++) {
            actor_build_axis_flags(&e->parts[i]->flags, &e->parts[i]->rotation);
        }
    case 1:
        if (e->owner->step > 2) {
            matrix_extract_translation_vec3(e->matrix, &at);
            at.y -= 50.0f;
            child = item_spawn_by_type(12, 0, 0, &at, -1);
            e->owner->owner = child;
            e->phase++;
        }
        break;
    case 2:
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}
