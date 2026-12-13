/* @unit 0c0d352c-0c0d36fc @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_stage.h"
typedef ModelPart Part;
typedef StageRootView StageRoot;
typedef struct StageObj StageObj;
struct StageObj {
    char pad0[2];
    signed char variant; /* 0x02 */
    char pad3[0x14 - 3];
    signed char phase; /* 0x14 */
    char pad15[0x1b - 0x15];
    signed char root; /* 0x1b */
    short timer; /* 0x1c */
    char pad1e[0x28 - 0x1e];
    Vec3 position; /* 0x28 */
    Ang3 rotation; /* 0x34 */
    char pad40[0x4c - 0x40];
    Vec3 velocity; /* 0x4c */
    char pad58[0x64 - 0x58];
    float matrix[16]; /* 0x64 */
    float *anchor; /* 0xa4 */
    signed char enabled; /* 0xa8 */
    char padA9[3];
    short flags; /* 0xac */
    char padAE[2];
    float opacity; /* 0xb0 */
    char padB4[0xc0 - 0xb4];
    int part_count; /* 0xc0 */
    Part *parts[16]; /* 0xc4 */
};
extern signed char stage_area;
extern StageRoot *stage_anchor_objects[];
extern void object_destroy_and_unlink(StageObj *);
extern void actor_build_axis_flags(short *, Ang3 *);
extern void matrix_extract_translation_vec3(float *, Vec3 *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);

/* Stage part riding its root until the root reaches phase 2, then falling away and fading below -1500. */
void stage_root_falling_part_tick(StageObj *e)
{
    int i;
    if (stage_area) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->anchor = stage_anchor_objects[e->root]->matrix;
        actor_build_axis_flags(&e->flags, &e->rotation);
        for (i = 0; i < e->part_count; i++) {
            actor_build_axis_flags(&e->parts[i]->flags, &e->parts[i]->rotation);
        }
    case 1:
        if (stage_anchor_objects[e->root]->phase == 2) {
            e->phase = 2;
            matrix_extract_translation_vec3(e->matrix, &e->position);
            e->flags |= 0x402;
            e->opacity = 1.0f;
            e->anchor = 0;
            e->velocity.y = -1.0f;
            e->velocity.z = 0.0f;
            e->timer = 900;
        }
        break;
    case 2:
        if (!(-10.0f > e->velocity.y)) {
            e->velocity.y -= 0.025f;
        }
        if (!(-10.0f > e->velocity.z)) {
            e->velocity.z -= 0.1f;
        }
        vector3_add(&e->position, &e->position, &e->velocity);
        if (e->position.y < -1500.0f) {
            e->opacity = (e->position.y + 2300.0f) / 800.0f;
            if (e->opacity < 0.0f) {
                e->opacity = 0.0f;
            }
        }
        if (e->variant == 1) {
            e->rotation.x += 182;
        }
        if (--e->timer <= 0) {
            e->phase = 3;
        }
        break;
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}
