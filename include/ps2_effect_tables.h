/*
 * ps2_effect_tables.h - small records of the effect data tables shared by
 * several src/game/effect units.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 */
#ifndef PS2_EFFECT_TABLES_H
#define PS2_EFFECT_TABLES_H

#include "ps2_math.h"

/*
 * A model part tint as the fade code copies and interpolates it
 * (interp_float4_linear): alpha, then the colour as a vector. The same 16
 * bytes as Rgba (ps2_math.h), spelled as an alpha and a Vec3 because the
 * units copy the colour as one vector. Tables: effect_action26_pulse_white_tint,
 * effect_action26_pulse_clear_tint, effect_aim_three_models_tint.
 */
typedef struct EffectTint {
    float alpha; /* +0x00 */
    Vec3 color; /* +0x04 */
} EffectTint;

/*
 * One scale keyframe: the frame it is reached on (999 ends the list) and
 * the target scale. Tables: effect_parent_keys_kind0..2,
 * effect_charge_glow_keys_kind0..2. 16 bytes.
 */
typedef struct EffectScaleKey {
    int frame; /* +0x00 */
    Vec3 scale; /* +0x04 */
} EffectScaleKey;

/*
 * A horizontal point or direction (x and z only), 8 bytes. Tables:
 * smoke_puff_double_ring_directions, stage_descending_model_spots,
 * stage_descending_model_stage_offsets, collision_quadrant_center(s).
 */
typedef struct VecXZ {
    float x, z; /* +0x00 */
} VecXZ;

#endif /* PS2_EFFECT_TABLES_H */
