/*
 * ps2_camera.h - camera slot and camera script block layouts.
 *
 * C89 / SHC 5.x safe, types only (extern declarations of camera globals
 * stay in the .c files: build.sh collects linker symbol names from
 * src/*.c only).
 *
 * Reconciled from the views in src/camera_*.c; every view agrees on the
 * offsets below:
 *   camera_track_script_update.c    look/eye/offsets/roll/distance/angles,
 *                                   anchor_a/b, script (adopts this header)
 *   camera_battle_framing_modes.c   vecs[2] = look[0..1], yaw = angles[0][1]
 *   camera_stage_aim_bounds.c       sel[8], phase, script_buf, script
 *   camera_slot_preset_broadcasts.c eye = look[1], target = eye[1],
 *                                   cam = script_buf, param_ptr = script
 *
 * Each interpolated quantity is stored as four stages, index 0..3 (the
 * track code reads [0] as the live value and [1] as the target; see
 * camera_track_script_update.c).
 */
#ifndef PS2_CAMERA_H
#define PS2_CAMERA_H

#include "ps2_math.h"

/*
 * Camera script block, 0x80 bytes. Embedded in every slot at +0x248 and
 * pointed to by CameraSlot.script.
 */
typedef struct CameraScript {
    int duration; /* +0x00 frames for the whole move */
    int pad04; /* +0x04 */
    int flags; /* +0x08 interpolation mode nibbles */
    int anchors; /* +0x0c anchor selection bits */
    char pad10[8]; /* +0x10 */
    float distance; /* +0x18 */
    int angles[6]; /* +0x1c */
    Vec3 eye_offset; /* +0x34 */
    Vec3 look_offset; /* +0x40 */
    int distance_frames; /* +0x4c */
    int angle_frames[6]; /* +0x50 */
    Vec3i eye_frames; /* +0x68 */
    Vec3i look_frames; /* +0x74 */
} CameraScript;

/* One camera slot, 0x2f8 bytes. */
typedef struct CameraSlot {
    unsigned char index; /* +0x000 */
    unsigned char stage; /* +0x001 */
    signed char sel[8]; /* +0x002 per-player selection */
    signed char phase; /* +0x00a also: flags2 */
    char pad00b[0x012 - 0x00b];
    signed char cue; /* +0x012 */
    char pad013[0x014 - 0x013];
    int timer; /* +0x014 */
    char pad018[0x038 - 0x018];
    char view_matrix[64]; /* +0x038 */
    char world_matrix[64]; /* +0x078 */
    unsigned char priority; /* +0x0b8 */
    char pad0b9[0x0bc - 0x0b9];
    Vec3 look[4]; /* +0x0bc look-at point stages */
    Vec3 eye[4]; /* +0x0ec eye position stages */
    Vec3 eye_offset[4]; /* +0x11c */
    Vec3 look_offset[4]; /* +0x14c */
    int roll[4]; /* +0x17c */
    float distance[4]; /* +0x18c also: near_plane, far_plane(+4) */
    int angles[4][6]; /* +0x19c also: alternate, row0, primary(+4), row1(+24), row2(+72) */
    int pair[2]; /* +0x1fc also: limits.first, limits.second(+4) */
    float shake; /* +0x204 */
    int shake_amplitude; /* +0x208 */
    int shake_speed; /* +0x20c */
    int shake_left; /* +0x210 */
    int shake_length; /* +0x214 */
    int shake_kind; /* +0x218 */
    int shake_param; /* +0x21c */
    int shake_angle; /* +0x220 */
    char pad224[0x228 - 0x224];
    Vec3 offset; /* +0x228 */
    char pad234[0x240 - 0x234];
    Vec3 *anchor_a; /* +0x240 also: extra, eye */
    Vec3 *anchor_b; /* +0x244 also: target */
    CameraScript script_buf; /* +0x248 also: cam.ptr20(+32), cam.target(+52), cam.eye(+64) */
    CameraScript *script; /* +0x2c8 also: param_ptr */
    char pad2cc[0x2ec - 0x2cc];
    int angle; /* +0x2ec also: angle.full, angle.half, heading, state */
    char pad2f0[0x2f8 - 0x2f0];
} CameraSlot;

/*
 * player_camera_headings (0x0c5413e8): one 0x2f8-byte camera record per
 * player whose first halfword is the camera heading the actor code reads
 * (9 units defined this view as `AngleEntry`).
 */
typedef struct CameraHeading {
    short angle; /* +0x000 heading */
    char pad002[0x2f8 - 0x002];
} CameraHeading;

#endif /* PS2_CAMERA_H */
