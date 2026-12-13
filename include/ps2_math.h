/*
 * ps2_math.h - canonical vector, angle and colour layouts.
 *
 * C89 / SHC 5.x safe. These are the layouts the game uses everywhere in
 * its task objects and model parts (see include/ps2_actor.h and
 * include/ps2_effect.h for where they sit). Counted over src/ at the time
 * of writing:
 *
 *   Vec3   float x, y, z        727 local copies (716 float, 11 legacy int)
 *   Ang3   int   x, y, z        174 local copies, all int
 *   Ang3s  short x, y, z         19 copies (named `Angles` locally)
 *   Vec3i  int   x, y, z         Int3 / Vec3i / Vec / Vector int copies
 *   Vec2   float x, y            screen points / 2-D table rows
 *   Vec4   float x, y, z, w
 *   Rgba   float alpha, red, green, blue   (ARGB order, as in the
 *          model/sprite colour block at +0x14)
 *
 * Angles are 32-bit binary angle words in game objects (0x10000 = 360
 * degrees, wrapping at 32 bits). A few UI/camera tables store 16-bit
 * angles; those use Ang3s. Never substitute one for the other: the size
 * and signedness decide mov.l versus mov.w + exts.w.
 *
 * Struct tags equal the typedef names so `struct Vec3` also works. Tags
 * and typedef names have no effect on SHC code generation.
 */
#ifndef PS2_MATH_H
#define PS2_MATH_H

/* 12 bytes: +0x0 x, +0x4 y, +0x8 z. */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

/* 12 bytes: +0x0 x, +0x4 y, +0x8 z (32-bit binary angles). */
typedef struct Ang3 {
    int x, y, z;
} Ang3;

/* 6 bytes: +0x0 x, +0x2 y, +0x4 z (16-bit binary angles). */
typedef struct Ang3s {
    short x, y, z;
} Ang3s;

/* 12 bytes: integer triple (fixed-point positions, counters per axis). */
typedef Ang3 Vec3i;

/* 8 bytes: +0x0 x, +0x4 y (screen/text points, 2-D table rows). */
typedef struct Vec2 {
    float x, y;
} Vec2;

/* 16 bytes: +0x0 x, +0x4 y, +0x8 z, +0xc w. */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

/* 16 bytes: +0x0 alpha, +0x4 red, +0x8 green, +0xc blue (0.0 .. 1.0). */
typedef struct Rgba {
    float alpha, red, green, blue;
} Rgba;

/* 64 bytes: 4x4 float matrix, 16 consecutive floats (m[row][col]). */
typedef struct Mat4x4 {
    float m[4][4];
} Mat4x4;

#endif /* PS2_MATH_H */
