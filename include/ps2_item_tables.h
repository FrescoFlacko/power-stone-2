/*
 * ps2_item_tables.h - records of the item data tables that only the item
 * and actor units read.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files). The globals
 * are named by symbol here; their addresses are in symbols.txt.
 */
#ifndef PS2_ITEM_TABLES_H
#define PS2_ITEM_TABLES_H

#include "ps2_math.h"

/* One way of holding an item: the limb it attaches to and the offset, 40 bytes. */
typedef struct ItemAttachment {
    signed char part; /* +0x00 fighter limb */
    char reserved[3]; /* +0x01 */
    Vec3 position; /* +0x04 */
    Vec3 scale; /* +0x10 */
    int pitch; /* +0x1c */
    int yaw; /* +0x20 */
    int roll; /* +0x24 */
} ItemAttachment;

/* item_attachment_presets[ItemInfo.hold_type]: hold kind and the per-fighter
 * attachments (indexed by model variant), 8 bytes. */
typedef struct ItemAttachmentPreset {
    signed char kind; /* +0x00 */
    char reserved[3]; /* +0x01 */
    const ItemAttachment *variants; /* +0x04 */
} ItemAttachmentPreset;

/* item_style_definitions[style]: an item style's animations and team/part
 * settings, 10 bytes. */
typedef struct ItemStyle {
    signed char id[2]; /* +0x00 pickup animations */
    signed char pick[3]; /* +0x02 */
    char pad5; /* +0x05 */
    signed char kind; /* +0x06 team group */
    signed char flags; /* +0x07 per-mode bits */
    signed char f8; /* +0x08 team group (box) */
    signed char parts; /* +0x09 visible parts */
} ItemStyle;

/* item_style_anim_picks[style]: the box styles' animations, 8 bytes. */
typedef struct ItemStylePicks {
    signed char id[2]; /* +0x00 pickup animations */
    signed char pick[2]; /* +0x02 */
    char pad4[3]; /* +0x04 */
    signed char paired; /* +0x07 */
} ItemStylePicks;

/* item_definition_launch_classes = item_definitions + 0x06: the
 * ItemInfo.launch_class column, stride 0x34. */
typedef struct ItemLaunchClassColumn {
    signed char launch_class; /* +0x00 = ItemInfo.launch_class (+0x06) */
    char pad01[0x34 - 0x01]; /* +0x01 */
} ItemLaunchClassColumn;

/* item_definition_categories = item_definitions + 0x10: the ItemInfo.category
 * column, stride 0x34. */
typedef struct ItemCategoryColumn {
    signed char category; /* +0x00 = ItemInfo.category (+0x10), spawn group */
    signed char flags; /* +0x01 = ItemInfo.b11; bit 1 tested on hits */
    char pad02[0x34 - 0x02]; /* +0x02 */
} ItemCategoryColumn;

#endif /* PS2_ITEM_TABLES_H */
