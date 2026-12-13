/*
 * ps2_effect_task.h - the object view shared by the effect task units that
 * were written from one template (owner pointer, model transform block,
 * tint and a 16-entry model table).
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 * It is the common pool node (ObjectHead in ps2_object.h, 0x430-byte
 * GameObject) with these units' names: +0x58 is the effect's origin, the
 * model transform block at +0x6c, the tint at +0xb0 and a target/distance
 * pair in the per-kind work area at +0x41c. The +0x04 word is either the
 * update callback or, for model parts, a flags short at +0x06.
 */
#ifndef PS2_EFFECT_TASK_H
#define PS2_EFFECT_TASK_H

#include "ps2_math.h"
#include "ps2_render.h"

/* Effect task object, 0x42c bytes used of the 0x430-byte pool node. */
typedef struct EffectTaskObject {
    signed char active, id, variant; /* +0x000 */
    char pad003;
    union {
        void (*callback)(struct EffectTaskObject *);
        struct {
            char pad0[2];
            short flags; /* +0x006 */
        } model;
    } head; /* +0x004 */
    char pad008[8];
    struct EffectTaskObject *owner; /* +0x010 */
    signed char phase, subphase; /* +0x014 */
    char pad016[6];
    short timer, frame, delay, index; /* +0x01c */
    char pad024[4];
    Vec3 position; /* +0x028 */
    Ang3 rotation; /* +0x034 */
    Vec3 scale; /* +0x040 */
    Vec3 velocity, origin; /* +0x04c */
    char anchor064[8]; /* +0x064 passed to render_spawn_owner_attachment */
    Vec3 model_position, model_rotation, model_scale; /* +0x06c */
    char pad090[20];
    void *attachment; /* +0x0a4 */
    signed char enabled, kind; /* +0x0a8 */
    char pad0aa[2];
    short flags; /* +0x0ac */
    char pad0ae[2];
    float alpha, red, green, blue; /* +0x0b0 */
    int model_count; /* +0x0c0 */
    ModelPart *models[16]; /* +0x0c4 */
    char pad104[792];
    struct {
        Vec3 target;
        float distance;
    } state; /* +0x41c */
} EffectTaskObject;

#endif /* PS2_EFFECT_TASK_H */
