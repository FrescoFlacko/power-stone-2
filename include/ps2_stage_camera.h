/*
 * ps2_stage_camera.h - camera request record shared by the camera slot
 * manager and the units that build or replay requests.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 * camera_all_slots_apply_request() / camera_slot_apply_request() copy a
 * request into every camera slot (src/game/stage/camera_slot_manager.c):
 * the priority word gates the request, the mode and flag bytes are stored
 * in the slot's flag table, and non-null eye/target pointers replace the
 * slot's anchors. camera_request_presets is a table of pointers to these
 * records; camera_apply_command_variant() copies one and adds a variant to
 * its +0x09 flag byte before applying it.
 */
#ifndef PS2_STAGE_CAMERA_H
#define PS2_STAGE_CAMERA_H

#include "ps2_math.h"

/* Camera request, 0x14 bytes. */
typedef struct CameraRequest {
    int priority; /* +0x00 low byte compared with the slot priority; high bits force */
    signed char mode; /* +0x04 */
    char pad5[3]; /* +0x05 */
    signed char b6; /* +0x08 slot flag CAM_B6 */
    signed char b7; /* +0x09 slot flag CAM_B7 (the preset variant) */
    signed char b8; /* +0x0a slot flag CAM_B8 */
    signed char b9; /* +0x0b slot flag CAM_B9 */
    Vec3 *eye; /* +0x0c eye anchor, or null to keep the slot's */
    Vec3 *target; /* +0x10 target anchor, or null to keep the slot's */
} CameraRequest;

/*
 * A camera script as the script track code reads it (camera_script_groups,
 * the per-stage tables of script pointers; a slot keeps a copy at +0x248).
 * The same 0x80-byte record as CameraScript in ps2_camera.h, seen from
 * camera_script_install(): the value word, the kind/argument bytes and the
 * flags word. 0x80 bytes.
 */
typedef struct CameraTrackScript {
    int value; /* +0x00 */
    signed char kind; /* +0x04 */
    signed char arg; /* +0x05 */
    char pad06[0x14 - 0x06]; /* +0x06 */
    int flags; /* +0x14 */
    char pad18[0x80 - 0x18]; /* +0x18 */
} CameraTrackScript;

/*
 * player_aim_targets (0x0c5411c4 = camera_slots + 0xc8): the point each
 * player's camera slot aims at (CameraSlot look[1] in ps2_camera.h), one
 * per slot with the slot stride; effects read it to aim at a player.
 * 0x2f8 bytes.
 */
typedef struct PlayerAimTarget {
    Vec3 position; /* +0x000 also: target, aim, pos */
    char pad00c[0x2f8 - 0x00c]; /* +0x00c rest of the camera slot */
} PlayerAimTarget;

#endif /* PS2_STAGE_CAMERA_H */
