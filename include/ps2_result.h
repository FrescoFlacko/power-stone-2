/*
 * ps2_result.h - result screen object views shared by several units under
 * src/game/menu (Phase 6).
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 *   ResultPanelObject  the object that places a pair of result panel parts
 *                      from a MenuBanner layout entry (include/ps2_menu.h):
 *                      result_panel_layout_animations.c,
 *                      result_panel_pair_animations.c.
 *   MenuColorModel     a ModelPart (include/ps2_render.h) read with
 *                      unsigned flags and the colour as a Vec3:
 *                      result_ending_flow_and_overlays.c,
 *                      net_menu_screen_flow.c. `unsigned short flags`
 *                      loads with extu.w, so it is not ModelPart.
 */
#ifndef PS2_RESULT_H
#define PS2_RESULT_H

#include "ps2_math.h"
#include "ps2_render.h"

/* Result panel object (partial object view), 0xcc bytes. */
typedef struct ResultPanelObject {
    char pad00[2];
    signed char index; /* +0x02 layout entry */
    char pad03;
    void *update; /* +0x04 */
    char pad08[20 - 8];
    signed char phase; /* +0x14 */
    signed char step; /* +0x15 */
    char pad16[28 - 22];
    short timer; /* +0x1c */
    char pad1e[40 - 30];
    Vec3 position; /* +0x28 */
    char pad34[64 - 52];
    float sx, sy, sz; /* +0x40 */
    char pad4c[168 - 76];
    signed char active; /* +0xa8 */
    signed char kind; /* +0xa9 */
    char padaa[2];
    short depth; /* +0xac */
    char padae[196 - 174];
    ModelPart *part[2]; /* +0xc4 */
} ResultPanelObject;

/* Model part with unsigned flags and a Vec3 colour, 0x90 bytes. */
typedef struct MenuColorModel {
    signed char active; /* +0x00 */
    char pad01[5];
    unsigned short flags; /* +0x06 */
    char pad08[16];
    Vec3 color; /* +0x18 */
    char pad24[0x6c - 0x24];
    Vec3 position; /* +0x6c */
    char pad78[12];
    Vec3 scale; /* +0x84 */
} MenuColorModel;

#endif /* PS2_RESULT_H */
