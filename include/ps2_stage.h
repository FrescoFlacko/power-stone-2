/*
 * ps2_stage.h - stage controller, stage collision shapes and spawn
 * records.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 * stage_control (0x0c540978) is a 0x3938-byte block (the size of a
 * fighter) whose head is the common object head (include/ps2_object.h);
 * stage_control_subphase (0x0c54098d) is its +0x15 byte. 63 local views
 * in src/ were merged into the offsets below. The range +0x41c..+0x59f is a per-stage
 * work area that every stage reinterprets (anchor/object/controller
 * pointer tables of 4..35 entries, attachment tables); it is kept as one
 * pointer table here. The item-queue and camera fields after it agree
 * across the views that use them:
 *
 *   +0x014 phase (10 views)   +0x015 subphase/step (18)  +0x01c timer (14)
 *   +0x5a0 kinds[30]          +0x618 next   +0x61c total/limit
 *   +0x620 busy  +0x622 queued  +0x623 queue[]  +0x62a spawned
 *   +0x62c item slots[16]     +0x6ec spawn_delay  +0x6ee delay_reset
 *   +0x6f0 starting_position[4]  +0x720/+0x724 camera bounds / clip
 *   +0x740 focus              +0x74c picks[20][2]  +0x774 pick count
 *
 * Signedness: byte fields are `signed char` in all views except one
 * `unsigned char busy` (stage_item_pool views); keep the accessed one.
 */
#ifndef PS2_STAGE_H
#define PS2_STAGE_H

#include "ps2_object.h"

/* Stage item spawn slot, 0x0c bytes (stage_control +0x62c). */
typedef struct StageItemSlot {
    signed char active; /* +0x00 */
    signed char id; /* +0x01 kind */
    char reserved[2]; /* +0x02 */
    void *object; /* +0x04 the spawned item */
    short timer; /* +0x08 */
    char pad0a[2];
} StageItemSlot;

/*
 * The stage controller at 0x0c540978, 0x3938 bytes (Phase 4 canonical type:
 * majority layout of the 68 unit views, head named like ObjectHead; the
 * per-stage work area +0x41c..+0x59f keeps the most common pointer-table
 * view, other stages read it through their own view).
 */
typedef struct StageControl {
    char pad0000[0x0001 - 0x0000];
    signed char player; /* +0x0001 */
    signed char kind; /* +0x0002 also: variant */
    char pad0003[0x000c - 0x0003];
    void *next; /* +0x000c */
    char pad0010[0x0014 - 0x0010];
    signed char phase; /* +0x0014 also: state */
    signed char subphase; /* +0x0015 also: phase, step, stage, level, progress, ... */
    signed char step; /* +0x0016 also: sub, audio_phase, pair_index, substep */
    signed char state; /* +0x0017 also: prev_area, wave, step */
    signed char choice; /* +0x0018 also: state */
    char pad0019[0x001b - 0x0019];
    signed char root; /* +0x001b */
    short timer; /* +0x001c */
    short frame; /* +0x001e also: spawn_index, spawn_count, swing, spawned, spawned_a, ... */
    short delay; /* +0x0020 also: audio_timer, cue, spawned_b, index, debris_index */
    short index; /* +0x0022 also: score, active_players, cue_time, flags, elapsed */
    char pad0024[0x0028 - 0x0024];
    Vec3 position; /* +0x0028 also: translation */
    int rotation[3]; /* +0x0034 */
    float scale[3]; /* +0x0040 */
    Vec3 velocity; /* +0x004c */
    Vec3 acceleration; /* +0x0058 also: origin */
    float matrix[16]; /* +0x0064 */
    float *attachment; /* +0x00a4 also: anchor, matrix_override */
    signed char visible; /* +0x00a8 also: enabled, draw.active, display */
    signed char mode; /* +0x00a9 also: draw.light */
    signed char solid; /* +0x00aa also: draw.kind */
    signed char layer; /* +0x00ab also: draw.scale_choice */
    short flags; /* +0x00ac also: draw.flags, axis */
    char pad00ae[0x00b4 - 0x00ae];
    float x; /* +0x00b4 also: draw.x */
    float y; /* +0x00b8 also: draw.y */
    float z; /* +0x00bc also: draw.z */
    int model_count; /* +0x00c0 also: part_count, count, channel_count, draw.entry_count, resource, ... */
    void *models[16]; /* +0x00c4 also: parts, channels, draw.entries */
    char pad0104[0x0114 - 0x0104];
    int link_count; /* +0x0114 also: uses_model */
    char pad0118[0x0128 - 0x0118];
    short glow; /* +0x0128 also: impulse_x */
    short impulse_y; /* +0x012a */
    short impulse_z; /* +0x012c */
    short impulse_w; /* +0x012e */
    signed char trigger; /* +0x0130 */
    signed char contact; /* +0x0131 */
    signed char reverse; /* +0x0132 */
    char pad0133[0x0160 - 0x0133];
    float opacity; /* +0x0160 */
    char pad0164[0x041c - 0x0164];
    void *controllers[35]; /* +0x041c also: anchors, slots, objects, child, roots, ... */
    void *parts[4]; /* +0x04a8 also: objs.parts */
    char pad04b8[0x059c - 0x04b8];
    void *drops; /* +0x059c also: stage, sparks */
    int kinds[30]; /* +0x05a0 also: order */
    int available; /* +0x0618 also: next, count */
    int total; /* +0x061c also: limit */
    signed char busy; /* +0x0620 also: frozen, ready */
    char pad0621[0x0622 - 0x0621];
    signed char queued; /* +0x0622 also: slots */
    signed char queue[9]; /* +0x0623 also: slot_items, spawned(+7), special_chance(+7) */
    char pad062c[0x06ec - 0x062c];
    short spawn_delay; /* +0x06ec also: delay */
    short spawn_gap; /* +0x06ee also: delay_reset */
    Vec3 point[4]; /* +0x06f0 also: starting_position, anchors, shake, corners, points, ... */
    float camera_a; /* +0x0720 also: view_x, floor, near_clip, height, camera_bottom, ... */
    float camera_b; /* +0x0724 also: view_y, far_clip, next, camera_top, camera_scale_y */
    char pad0728[0x0740 - 0x0728];
    Vec3 drop_area; /* +0x0740 also: x, focus, y(+4), z(+8) */
    signed char entries[20][2]; /* +0x074c also: picks */
    int npicks; /* +0x0774 also: count */
    int npickers; /* +0x0778 also: level */
    int elapsed; /* +0x077c also: queued */
    int queue_head; /* +0x0780 also: level */
    char pad0784[0x3708 - 0x0784];
    float world_translation[3]; /* +0x3708 */
    char pad3714[0x371a - 0x3714];
    signed char bank; /* +0x371a */
    char pad371b[0x372b - 0x371b];
    signed char attached; /* +0x372b */
    char pad372c[0x37e8 - 0x372c];
    float attachment_translation[3]; /* +0x37e8 */
    char pad37f4[0x3858 - 0x37f4];
    int attachment_rotation[3]; /* +0x3858 */
    char pad3864[0x3938 - 0x3864];
} StageControl;

/*
 * Collision shapes (stage geometry and object hit volumes). Every shape
 * starts with the same 0x14-byte header; `type` picks the volume.
 */
typedef struct CollisionShapeHeader {
    signed char flags; /* +0x00 active */
    signed char type; /* +0x01 sphere / box / cylinder */
    signed char part; /* +0x02 */
    signed char count; /* +0x03 */
    signed char group; /* +0x04 */
    char pad5[3];
    Vec3 centre; /* +0x08 */
} CollisionShapeHeader;

typedef struct CollisionSphere {
    CollisionShapeHeader header; /* +0x00 */
    float radius; /* +0x14 */
} CollisionSphere;

typedef struct CollisionBox {
    CollisionShapeHeader header; /* +0x00 */
    Vec3 half; /* +0x14 half extents */
} CollisionBox;

typedef struct CollisionCylinder {
    CollisionShapeHeader header; /* +0x00 */
    float radius; /* +0x14 */
    float height; /* +0x18 */
} CollisionCylinder;

/* Any shape, 0x20 bytes. */
typedef union CollisionShape {
    CollisionShapeHeader header;
    CollisionSphere sphere;
    CollisionBox box;
    CollisionCylinder cylinder;
} CollisionShape;

/* Player/item spawn point, 0x10 bytes (fixed-point position). */
typedef struct SpawnPoint {
    Vec3i position; /* +0x00 */
    int heading; /* +0x0c */
} SpawnPoint;

/* Spawn list reference, 8 bytes. */
typedef struct SpawnList {
    int list; /* +0x00 table address */
    int count; /* +0x04 */
} SpawnList;

/* Stage root object as the stage prop code reads it, 0xa4 bytes. */
typedef struct StageRootView {
    char pad0[0x14];
    signed char phase; /* +0x14 */
    char pad15[100 - 0x15];
    float matrix[16]; /* +0x64 */
} StageRootView;

#endif /* PS2_STAGE_H */
