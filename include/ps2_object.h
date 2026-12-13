/*
 * ps2_object.h - the game object pool node and its common head.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 * The object manager (src/game/system/object_pool_and_list_manager.c,
 * unit 0c03eee0-0c03f444) owns a pool of OBJECT_POOL_SIZE nodes of
 * 0x430 bytes each, ten doubly linked object lists (object_list_heads[10]
 * at 0x0c532434, matching tail table right after it), and a free list
 * chained through `prev`. The four 0x3938-byte fighter blocks
 * (include/ps2_actor.h, GamePlayer) and the stage controller
 * (include/ps2_stage.h) are objects of list 0 with the same head.
 *
 * Every task object starts with ObjectHead. Its first 0x104 bytes are the
 * EffectObject view in include/ps2_effect.h (which leaves the list links
 * at +0x08/+0x0c as padding and still spells +0x1c/+0x1e frame/timer).
 * Member names follow the majority of the 1,486 unit-local object views
 * (the "object head" names); minority
 * names are listed after "also" on each member:
 *
 *   +0x000 active (441 views; tag 288)   +0x001 player   +0x002 kind
 *   +0x004 update callback run once per frame
 *   +0x008 prev / +0x00c next   list links (prev = free-list link)
 *   +0x010 owner         (fighters: the partner block, `pair`)
 *   +0x014 phase (453; state 246)  +0x015 subphase  +0x016 step  +0x017 state
 *   +0x01c timer (836) +0x01e frame (186) +0x020 delay (147) +0x022 index
 *   +0x028 position, +0x034 rotation, +0x040 scale, +0x04c velocity,
 *   +0x058 acceleration, +0x064 matrix[16], +0x0a4 attachment (118; anchor 57)
 *   +0x0a8 visible, +0x0a9 mode, +0x0ac flags, +0x0b0 alpha, +0x0b4 colour
 *   +0x0c0 model_count (120), +0x0c4 models[20] (278; parts 188; most views
 *   declare 16), +0x114 link_count, +0x118 per-kind work area to the end
 *
 * The fighter block (GamePlayer, ps2_actor.h) and the stage controller
 * (StageControl, ps2_stage.h) spell their head with these names.
 *
 * Every byte field is `signed char` in the views that read it; keep each
 * view's accessed signedness when adopting (exts.b versus extu.b).
 */
#ifndef PS2_OBJECT_H
#define PS2_OBJECT_H

#include "ps2_math.h"

#define OBJECT_POOL_SIZE 200 /* nodes in the pool */
#define OBJECT_LIST_COUNT 10 /* object_list_heads[] / tail table */
#define OBJECT_NODE_SIZE 0x430
#define PLAYER_BLOCK_SIZE 0x3938

struct EffectPart;

/* Common head of every pool object, 0x118 bytes. */
typedef struct ObjectHead {
    signed char active; /* +0x000 also: tag, list (pool: list id) */
    signed char player; /* +0x001 */
    signed char kind; /* +0x002 */
    signed char variant; /* +0x003 */
    void (*update)(struct ObjectHead *); /* +0x004 */
    struct ObjectHead *prev; /* +0x008 also the free-list link */
    struct ObjectHead *next; /* +0x00c */
    struct ObjectHead *owner; /* +0x010 */
    signed char phase; /* +0x014 also: state */
    signed char subphase; /* +0x015 also: phase, step, substate */
    signed char step; /* +0x016 also: phase, state, sub */
    signed char state; /* +0x017 also: step, phase, mode */
    signed char b18, b19, b1a, b1b; /* +0x018 */
    short timer; /* +0x01c also: frame */
    short frame; /* +0x01e also: timer2, count, delay */
    short delay; /* +0x020 also: count, counter */
    short index; /* +0x022 */
    short serial; /* +0x024 */
    char pad26[2]; /* +0x026 */
    Vec3 position; /* +0x028 */
    Ang3 rotation; /* +0x034 */
    Vec3 scale; /* +0x040 */
    Vec3 velocity; /* +0x04c */
    Vec3 acceleration; /* +0x058 */
    float matrix[16]; /* +0x064 */
    void *attachment; /* +0x0a4 also: anchor, link */
    signed char visible; /* +0x0a8 */
    signed char mode; /* +0x0a9 also: kind, priority, layer */
    signed char solid; /* +0x0aa */
    signed char layer; /* +0x0ab */
    short flags; /* +0x0ac */
    char padAE[2]; /* +0x0ae */
    float alpha; /* +0x0b0 */
    Vec3 color; /* +0x0b4 */
    int model_count; /* +0x0c0 also: count, part_count */
    struct EffectPart *models[20]; /* +0x0c4 also: parts, model, part */
    int link_count; /* +0x114 */
} ObjectHead;

/* One pool node, 0x430 bytes. */
typedef struct GameObject {
    ObjectHead head; /* +0x000 */
    union {
        void *link[(0x430 - 0x118) / 4]; /* object manager: link table */
        unsigned char work[0x430 - 0x118]; /* per-kind state */
    } u; /* +0x118 */
} GameObject;

/* Position-only view used by attach/anchor code, 0x34 bytes. */
typedef struct ObjectPosition {
    char pad0[40];
    Vec3 position; /* +0x028 */
} ObjectPosition;

#endif /* PS2_OBJECT_H */
