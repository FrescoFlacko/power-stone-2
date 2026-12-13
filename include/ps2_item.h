/*
 * ps2_item.h - item definition table and item object layouts.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 * item_definitions (0x0c2738b8) is an array of 52-byte ItemInfo records,
 * one per item kind (indices up to 194 are read; the profile code walks
 * the first 144 for unlock ranks). item_definition_anims (0x0c2738ca) is the SAME array
 * seen from +0x12, so ItemAttr.animation is ItemInfo.anim and
 * ItemAttr.delay is ItemInfo.life. Field names below are the majority
 * names of the 42 item_definitions / 26 item_definition_anims views in
 * src/ (other names per offset in the comments). All bytes are read as
 * `signed char` except +0x0f in item_return_homing_states.c (ret_idx,
 * unsigned): keep the accessed signedness when adopting.
 *
 * ItemObject is the 0x430-byte pool node (include/ps2_object.h) as the
 * item handlers see it: the common ObjectHead, then the item work area.
 */
#ifndef PS2_ITEM_H
#define PS2_ITEM_H

#include "ps2_object.h"

/* One item kind, 0x34 bytes (item_definitions[]). */
typedef struct ItemInfo {
    signed char kind; /* +0x00 type, category */
    signed char model; /* +0x01 models, available, bank */
    signed char b02; /* +0x02 also: category */
    signed char rank; /* +0x03 score, level, availability tier */
    signed char group; /* +0x04 */
    signed char form; /* +0x05 pattern */
    signed char launch_class; /* +0x06 */
    signed char hold_type; /* +0x07 */
    signed char flags; /* +0x08 */
    signed char b09; /* +0x09 */
    signed char row; /* +0x0a */
    signed char launch_profile; /* +0x0b */
    signed char pose_a; /* +0x0c */
    signed char pose_b; /* +0x0d */
    signed char remap; /* +0x0e face14 */
    signed char remap_alt; /* +0x0f face15, ret_idx */
    signed char category; /* +0x10 spawn group */
    signed char b11; /* +0x11 */
    signed char anim; /* +0x12 motion (= ItemAttr.animation) */
    signed char sound; /* +0x13 also: anim, model */
    signed char b14; /* +0x14 */
    signed char b15; /* +0x15 */
    signed char layer; /* +0x16 */
    signed char hold_class; /* +0x17 also: flag */
    signed char anchor; /* +0x18 also: model */
    signed char parts; /* +0x19 */
    short life; /* +0x1a animation, frames, energy (= ItemAttr.delay) */
    Vec3 offset; /* +0x1c held/spawn offset */
    Ang3 rotation; /* +0x28 pitch, yaw, roll */
} ItemInfo;

/* The same record seen from +0x12 (item_definition_anims[]), 0x34 bytes. */
typedef struct ItemAttr {
    signed char animation; /* +0x00 (ItemInfo +0x12) */
    char rest[51]; /* +0x01; short delay at +0x08 (ItemInfo.life) */
} ItemAttr;

/* The same record seen from +0x1a (item_definition_values[]), 0x34 bytes. */
typedef struct ItemLifeColumn {
    short life; /* +0x00 (ItemInfo +0x1a) */
    char rest[50]; /* +0x02 */
} ItemLifeColumn;

/* Shop prices of one item (item_price_table[], 8 bytes; the buy column is also its own symbol). */
typedef struct ItemPrice {
    int sell; /* +0x00 paid for one sold item */
    int buy; /* +0x04 charged for one bought item */
} ItemPrice;

/* Item object, 0x430 bytes (a pool node). */
typedef struct ItemObject {
    ObjectHead head; /* +0x000 */
    char pad118[0x125 - 0x118];
    unsigned char cancel; /* +0x125 */
    signed char landed; /* +0x126 */
    char pad127;
    short mask; /* +0x128 */
    Ang3s angles; /* +0x12a spin */
    signed char flash; /* +0x130 */
    signed char flag131; /* +0x131 */
    signed char hit_flag; /* +0x132 */
    char pad133[0x160 - 0x133];
    float delay; /* +0x160 */
    char pad164[4];
    float rest_height; /* +0x168 */
    char pad16c[0x404 - 0x16c];
    int collided; /* +0x404 */
    char pad408[0x418 - 0x408];
    ItemInfo *target; /* +0x418 */
    unsigned char item_kind; /* +0x41c index into item_definitions */
    signed char item_mode; /* +0x41d */
    char pad41e;
    signed char variant; /* +0x41f */
    short life; /* +0x420 */
    signed char hold_422; /* +0x422 */
    signed char hold; /* +0x423 */
    signed char mode_424; /* +0x424 */
    signed char b425; /* +0x425 */
    short age; /* +0x426 */
    short link_id; /* +0x428 */
    short menu_count; /* +0x42a */
    short extra_timer; /* +0x42c */
    char pad42e[2];
} ItemObject;

#endif /* PS2_ITEM_H */
