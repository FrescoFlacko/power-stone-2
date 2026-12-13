/*
 * ps2_stage_props.h - stage prop object views and UV-scroll records shared
 * by several src/game/stage and src/game/effect units.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 * mesh_shift_uv_with_wrap(mesh, step) scrolls the texture coordinates of a
 * model part's mesh by one step record; the animated props pass the mesh
 * handle a model part keeps at +0x08 and a 24-byte step from a per-stage
 * table (stage_backdrop_uv_shifts, stage_c_uv_scroll_records,
 * stage_round_gate_banner_uv_scroll, stage_volley_launcher_uv_scrolls,
 * effect_floating_sequence_uv_shifts, effect_owner_sequence_uv_shifts).
 */
#ifndef PS2_STAGE_PROPS_H
#define PS2_STAGE_PROPS_H

#include "ps2_math.h"
#include "ps2_object.h"

/* A model part as the UV-scroll code reads it, 12 bytes. */
typedef struct UvMeshPart {
    char pad00[8];
    int mesh; /* +0x08 mesh handle for mesh_shift_uv_with_wrap */
} UvMeshPart;

/* One UV-scroll step record, 24 bytes (second argument of mesh_shift_uv_with_wrap). */
typedef struct UvScrollStep {
    char data[24];
} UvScrollStep;

/*
 * A stage prop placed from a per-stage position/heading table, 0x128 bytes
 * (m8d_0c0d7e24.c, m8d_0c0d9540.c; tables stage_timed_prop_positions,
 * stage_delayed_prop_positions): `type` indexes the tables, the position
 * is copied as three words, the heading is converted from degrees, and
 * `mode` (+0x126, past the object head) selects the prop's draw mode.
 */
typedef struct StageTableProp {
    signed char active, player, type; /* +0x000 */
    char pad003[0x014 - 0x003];
    signed char phase, subphase; /* +0x014 */
    char pad016[0x01c - 0x016];
    short timer; /* +0x01c */
    char pad01e[0x028 - 0x01e];
    Vec3i position; /* +0x028 copied word for word from the position table */
    int pitch, heading; /* +0x034 */
    char pad03c[0x0a8 - 0x03c];
    signed char visible; /* +0x0a8 */
    char pad0a9[0x126 - 0x0a9];
    signed char mode; /* +0x126 */
} StageTableProp;

/*
 * stage_area_pair_table: per stage area, the pair of anchor slots the movers
 * use (slots.first / slots.second) and, read as four words, the area ids the
 * anchor sequence picks next (ids[2] / ids[3]). 16 bytes.
 */
typedef union StageAreaPair {
    struct {
        int first, second; /* +0x00 */
        int unused[2]; /* +0x08 */
    } slots;
    int ids[4]; /* +0x00 */
} StageAreaPair;

/*
 * stage_glow_anchor_slot (0x0c540dd4, in the per-stage area of
 * stage_control): the object the glow and launcher props attach to; they
 * read its matrix (+0x64). One pointer, declared as a one-element struct
 * so SHC addresses it like the original.
 */
typedef struct StageAnchorSlot {
    ObjectHead *value[1]; /* +0x00 */
} StageAnchorSlot;

#endif /* PS2_STAGE_PROPS_H */
