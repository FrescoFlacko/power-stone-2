/*
 * ps2_effect.h - task object and model part layouts (EffectObject,
 * EffectPart).
 *
 * C89 / SHC 5.x safe, types only. Field names, types and order are those
 * of the former include/effect_fields_w4.h, which is now a two-line
 * wrapper of this file; the additions
 * are the hex offset of every field and EffectVector being Vec3.
 *
 * The same two layouts appear under many local names across src/:
 *   EffectObject  "task object": Object, Obj, Hud, Actor, MenuSprite,
 *                 SpriteObj, ... (anything with update callback at +0x04,
 *                 phase bytes at +0x14, position at +0x28, part[] at +0xc4)
 *   EffectPart    "model part": Model, Sprite, Part, DisplayPart, ...
 *                 (active at +0x00, flags at +0x06, ARGB colour at +0x14,
 *                 position/rotation/scale at +0x6c/+0x78/+0x84)
 * Local views name the bytes differently (e.g. +0x16 is `state` here and
 * `phase` in some menus) and sometimes with other signedness; keep a view's
 * accessed types when moving it onto these structs.
 */
#ifndef PS2_EFFECT_H
#define PS2_EFFECT_H

#include "ps2_math.h"

typedef Vec3 EffectVector;

/* 16 bytes: colour as raw words, as ARGB floats, or as a named Rgba. */
typedef union EffectColor {
    unsigned int word[4];
    float value[4];
    Rgba rgba;
} EffectColor;

/* Model part, 0xa4 bytes. */
typedef struct EffectPart {
    signed char active; /* +0x00 */
    char pad1[5];
    short flags; /* +0x06 */
    char pad8[12]; /* +0x08 */
    EffectColor color; /* +0x14 alpha, red, green, blue */
    char pad24[108 - 36]; /* +0x24 (+0x28 float[16] transform, +0x68 anchor) */
    EffectVector position; /* +0x6c */
    int angle_x; /* +0x78 */
    int angle; /* +0x7c (rotation y) */
    int angle_z; /* +0x80 */
    EffectVector scale; /* +0x84 */
    char pad90[4]; /* +0x90 */
    float width, height; /* +0x94, +0x98 */
    float scale_x, scale_y; /* +0x9c, +0xa0 */
} EffectPart;

/* Task object, 0x104 bytes (the head of every actor/player too). */
typedef struct EffectObject {
    signed char tag; /* +0x00 task list id */
    signed char player; /* +0x01 */
    signed char kind; /* +0x02 (players: character) */
    signed char variant; /* +0x03 */
    int callback; /* +0x04 update function */
    char pad8[8]; /* +0x08 */
    struct EffectObject *owner; /* +0x10 */
    signed char phase; /* +0x14 */
    signed char subphase; /* +0x15 */
    signed char state; /* +0x16 */
    signed char mode; /* +0x17 */
    char pad18[4]; /* +0x18 */
    short frame; /* +0x1c */
    short timer; /* +0x1e */
    short counter; /* +0x20 */
    short delay; /* +0x22 */
    char pad24[4]; /* +0x24 */
    EffectVector position; /* +0x28 */
    int rotation_x; /* +0x34 */
    int rotation_y; /* +0x38 */
    int rotation_z; /* +0x3c */
    EffectVector scale; /* +0x40 */
    EffectVector velocity; /* +0x4c */
    EffectVector acceleration; /* +0x58 */
    char pad64[68]; /* +0x64 */
    signed char visible; /* +0xa8 */
    signed char priority; /* +0xa9 */
    char padAA[2]; /* +0xaa */
    short flags; /* +0xac */
    char padAE[2]; /* +0xae */
    float opacity; /* +0xb0 */
    EffectVector color; /* +0xb4 */
    int part_count; /* +0xc0 */
    EffectPart *part[16]; /* +0xc4 */
} EffectObject;

/*
 * Effect model part as the effect spawners read it, 0x90 bytes (11 units
 * defined this exact view as `EffectModel`): alpha plus an RGB Vec3 at
 * +0x14, the local matrix as raw bytes at +0x28, the anchor link at +0x68.
 */
typedef struct EffectModel {
    signed char active; /* +0x00 */
    char pad01[5];
    short flags; /* +0x06 */
    char pad08[12];
    float alpha; /* +0x14 */
    Vec3 color; /* +0x18 */
    char pad24[4];
    char matrix[0x40]; /* +0x28 */
    void *link; /* +0x68 */
    Vec3 position; /* +0x6c */
    Ang3 rotation; /* +0x78 */
    Vec3 scale; /* +0x84 */
} EffectModel;

#endif /* PS2_EFFECT_H */
