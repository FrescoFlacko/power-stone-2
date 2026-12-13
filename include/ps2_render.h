/*
 * ps2_render.h - model part, colour and model bank layouts used by the
 * renderer, the model/animation code and most object handlers.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 * A model part is 0x90 bytes: the model-part pools are arrays with a
 * 0x90 stride (effect_owner_part_attachment.c indexes one: part 79 at
 * +0x2c80). Sprite and fighter-limb parts extend it to 0xa4 bytes with
 * four floats at +0x94 (EffectPart in include/ps2_effect.h: width,
 * height, scale_x, scale_y; ModelBlend below: blend weights).
 * EffectPart is the effect handlers' view of the same memory (colour as a
 * word/float union, rotation as three named ints); ModelPart is the view
 * most model, UI and stage code uses, with the colour as four floats and
 * the rotation as an Ang3. Fields (128 local views adopt it):
 *
 *   +0x00 active   +0x06 flags   +0x14 alpha/red/green/blue
 *   +0x28 transform[16] (local world matrix)   +0x68 anchor
 *   +0x6c position  +0x78 rotation  +0x84 scale
 *
 * The actor animation code reads +0x8c and +0x94..+0xa0 of an extended
 * part as an animation frame and four blend weights (ModelBlend).
 *
 * Keep each view's accessed signedness/width when adopting: `active` is
 * `signed char` everywhere, `flags` a signed `short`.
 */
#ifndef PS2_RENDER_H
#define PS2_RENDER_H

#include "ps2_math.h"

/* Model part, 0x90 bytes. */
typedef struct ModelPart {
    signed char active; /* +0x00 */
    char pad1[5];
    short flags; /* +0x06 */
    char pad8[12];
    float alpha; /* +0x14 */
    float red; /* +0x18 */
    float green; /* +0x1c */
    float blue; /* +0x20 */
    char pad24[4];
    float transform[16]; /* +0x28 */
    void *anchor; /* +0x68 */
    Vec3 position; /* +0x6c */
    Ang3 rotation; /* +0x78 */
    Vec3 scale; /* +0x84 */
} ModelPart;

/*
 * The same model part with the colour block as one Rgba, 0x90 bytes: the
 * view of code that copies or interpolates the whole colour
 * (interp_float4_linear, struct assignment from a colour table).
 */
typedef struct ModelPartRgba {
    signed char active; /* +0x00 */
    char pad1[5];
    short flags; /* +0x06 */
    char pad8[12];
    Rgba color; /* +0x14 alpha, red, green, blue */
    char pad24[4];
    float transform[16]; /* +0x28 */
    void *anchor; /* +0x68 */
    Vec3 position; /* +0x6c */
    Ang3 rotation; /* +0x78 */
    Vec3 scale; /* +0x84 */
} ModelPartRgba;

/*
 * A model part that carries its own velocity, 0x9c bytes (debris, sparks
 * and other particle effects move their parts with it each frame).
 */
typedef struct ModelPartMotion {
    signed char active; /* +0x00 */
    char pad1[5];
    short flags; /* +0x06 */
    char pad8[12];
    Rgba color; /* +0x14 alpha, red, green, blue */
    char pad24[4];
    float transform[16]; /* +0x28 */
    void *anchor; /* +0x68 */
    Vec3 position; /* +0x6c */
    Ang3 rotation; /* +0x78 */
    Vec3 scale; /* +0x84 */
    Vec3 velocity; /* +0x90 */
} ModelPartMotion;

/* Animation view of an extended (0xa4-byte) part (actor code), 0xa4 bytes. */
typedef struct ModelBlend {
    char reserved[0x8c];
    float frame; /* +0x8c animation frame */
    char pad90[4];
    float blend94; /* +0x94 blend weights */
    float blend98; /* +0x98 */
    float blend9c; /* +0x9c */
    float blenda0; /* +0xa0 */
} ModelBlend;

/* Light / direction part (render and stage lighting), 0x84 bytes. */
typedef struct LightPart {
    char pad0[6];
    short flags; /* +0x06 */
    char pad8[112];
    Vec3 direction; /* +0x78 */
} LightPart;

/* Colour as four floats in A, R, G, B order (16 bytes). */
typedef struct ColorArgb {
    float a, r, g, b;
} ColorArgb;

/* Colour as four floats in R, G, B, A order (16 bytes). */
typedef struct ColorRgba {
    float r, g, b, a;
} ColorRgba;

/* Colour block as raw words (16 bytes; see EffectColor for the union). */
typedef struct ColorWords {
    unsigned int word[4];
} ColorWords;

/*
 * Texture surface record, 0x3c bytes: the entries of the texture slot
 * table (tex_surfaces) and tex_default_surface; head..addr are the Kamui
 * surface descriptor, bound/loaded/link the game's slot bookkeeping.
 */
typedef struct TextureSurface {
    unsigned int head[2]; /* +0x00 */
    unsigned int flags; /* +0x08 */
    int width; /* +0x0c */
    int height; /* +0x10 */
    unsigned int pad14;
    unsigned int type; /* +0x18 */
    unsigned int addr; /* +0x1c */
    unsigned int pad20[2];
    int bound; /* +0x28 */
    int loaded; /* +0x2c */
    unsigned int tsp; /* +0x30 */
    unsigned int tcw; /* +0x34 */
    int link; /* +0x38 */
} TextureSurface;

/* Texture slot table entry (tex_slots[], 8 bytes): users of a texture and its tex_surfaces index. */
typedef struct TextureSlot {
    unsigned int used; /* +0x00 reference count */
    int surface; /* +0x04 index into tex_surfaces, -1 when free */
} TextureSlot;

/* Model bank reference, 8 bytes. */
typedef struct ModelBankRef {
    int bank; /* +0x00 model bank id */
    int extra; /* +0x04 */
} ModelBankRef;

/* Clip/depth constants the frustum setup keeps at 0x0c8a6c68 (44 bytes). */
typedef struct RenderClipPlanes {
    float unused0[3];
    float neg_near; /* +0x0c -near */
    float unused10[4];
    float inv_near; /* +0x20 1 / near */
    float near_z; /* +0x24 */
    float far_z; /* +0x28 */
} RenderClipPlanes;

/*
 * 48-byte render block at 0x0c8a6c68 with three users (Phase 4 union):
 * the frustum setup stores the clip constants that the cull helpers compare
 * against, render_basis_projection transforms the two light vectors into it,
 * and model_draw_object_submit builds a polygon packet header in its first
 * words. 48 bytes.
 */
typedef union RenderSharedScratch {
    RenderClipPlanes clip; /* +0x00 frustum setup / cull helpers */
    Vec4 light[2]; /* +0x00 light vectors in view space */
    unsigned int header[3]; /* +0x00 polygon packet header words */
    float value[12]; /* +0x00 the clip constants as an array (cull helpers) */
} RenderSharedScratch;

#endif /* PS2_RENDER_H */
