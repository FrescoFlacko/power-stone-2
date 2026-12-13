/*
 * ps2_menu.h - menu / HUD / lobby views shared verbatim by several units.
 *
 * C89 / SHC 5.x safe, types only. Each type below was defined identically
 * (same fields, same types, same order) in two or more units under a
 * generic local name; the shared copy gets a distinct name so it cannot
 * clash with the hundreds of other local `Sprite` / `Model` / `Pad` views.
 * They are partial views of the layouts in include/ps2_effect.h and
 * include/ps2_render.h:
 *
 *   HudSprite         = EffectPart  (local `Sprite`: hud_player_health_bar,
 *                                    hud_score_stone_panel)
 *   UiModel           = ModelPart   (local `Model`: hud_player_model_layers,
 *                                    menu_wobble_and_countdown)
 *   MenuCursorSprite  = EffectObject (local `MenuSprite`:
 *                                    menu_option_cursor_sprites,
 *                                    menu_name_record_cursor)
 *   MenuPad           controller state, player_pad_inputs[4] (local `Pad`:
 *                                    menu_input_repeat_and_cursor,
 *                                    menu_pad_direction_queries)
 *
 * Signedness is part of the match: `unsigned short` pad words load with
 * extu.w, `signed char` flags with plain mov.b. Do not "tidy" them.
 */
#ifndef PS2_MENU_H
#define PS2_MENU_H

#include "ps2_math.h"
#include "ps2_render.h"

/* HUD model part, 0x8c bytes. */
typedef struct HudSprite {
    signed char visible; /* +0x00 */
    char pad01[5];
    short layer; /* +0x06 */
    char pad08[24 - 8];
    float r, g, b; /* +0x18 colour (alpha at +0x14) */
    char pad24[108 - 36];
    float x, y, z; /* +0x6c */
    char pad78[128 - 120];
    int angle; /* +0x80 rotation y */
    float sx, sy; /* +0x84 scale */
} HudSprite;

/*
 * UI model part: the base model part (ModelPart, include/ps2_render.h,
 * 0x90 bytes). The phase-2 units name it UiModel; same type.
 */
typedef ModelPart UiModel;

/* Menu cursor / footer sprite task, 0xc0 bytes. */
typedef struct MenuCursorSprite {
    char pad0[3];
    signed char variant; /* +0x03 */
    char pad4[16];
    signed char state, step; /* +0x14, +0x15 */
    char pad22[5];
    signed char transition; /* +0x1b */
    short delay, phase; /* +0x1c, +0x1e */
    char pad32[2];
    short transition_timer; /* +0x22 */
    char pad36[4];
    float x, y; /* +0x28, +0x2c */
    char pad48[120];
    signed char visible; /* +0xa8 */
    char pad169[3];
    unsigned short flags; /* +0xac */
    char pad174[2];
    float alpha, red, green, blue; /* +0xb0 */
} MenuCursorSprite;

/* Polled controller state as the menus read it, 0x28 bytes per port. */
typedef struct MenuPad {
    int id; /* +0x00 */
    signed char kind; /* +0x04 device kind */
    signed char dev1; /* +0x05 */
    signed char dev2; /* +0x06 */
    char pad07[0x08 - 0x07];
    short s8_8; /* +0x08 */
    short s10; /* +0x0a */
    short s12; /* +0x0c */
    short s14; /* +0x0e */
    unsigned short held0; /* +0x10 also: held, flags, v, buttons, masks */
    short prev; /* +0x12 also: previous */
    unsigned short press0; /* +0x14 also: pressed, flags, edges, press, buttons, ... */
    unsigned short rel0; /* +0x16 also: release, previous_more */
    unsigned short held1; /* +0x18 also: held2 */
    short prev2; /* +0x1a */
    unsigned short press1; /* +0x1c also: press2 */
    unsigned short rel1; /* +0x1e also: release2 */
    unsigned short alt_press; /* +0x20 also: held3 */
    short prev3; /* +0x22 */
    short press3; /* +0x24 */
    short release3; /* +0x26 */
} MenuPad;

/* Menu banner placement record, 0x1c bytes (data tables at 0x0c1a94d0..). */
typedef struct MenuBanner {
    Vec3 position; /* +0x00 */
    Vec3 scale; /* +0x0c */
    signed char model; /* +0x18 */
    signed char group; /* +0x19 */
    char pad1a[2];
} MenuBanner;

/* Polled pad state, 40 bytes per port (0x0c5426c4, four ports) */
typedef struct ControllerPadState {
    int connected; /* +0x00 also: word */
    char connected_4; /* +0x04 also: connected */
    char b5; /* +0x05 */
    char b6; /* +0x06 */
    char pad07[0x08 - 0x07];
    short s8_8; /* +0x08 */
    short s10; /* +0x0a */
    short raw; /* +0x0c */
    short s14; /* +0x0e */
    unsigned short held; /* +0x10 also: pressed */
    short prev; /* +0x12 */
    unsigned short pressed; /* +0x14 also: flags, press */
    short release; /* +0x16 */
    short held2; /* +0x18 */
    short prev2; /* +0x1a */
    short press2; /* +0x1c */
    short release2; /* +0x1e */
    short held3; /* +0x20 */
    short prev3; /* +0x22 */
    short press3; /* +0x24 */
    short release3; /* +0x26 */
} ControllerPadState;

/* Character-select slot at 0x0c541cdc, one per player; majority layout of the unit views */
typedef struct PlayerSelectSlot {
    char first; /* +0x00 */
    unsigned char a; /* +0x01 also: phase */
    unsigned char b; /* +0x02 also: step */
    unsigned char c; /* +0x03 also: cursor */
    unsigned char d; /* +0x04 also: letter */
    char pad05[0x09 - 0x05];
    unsigned char number; /* +0x09 also: index */
    short timer; /* +0x0a */
    char pad0c[0x20 - 0x0c];
    unsigned int score; /* +0x20 */
    int field24; /* +0x24 */
    char pad28[0x44 - 0x28];
    short request; /* +0x44 also: count */
    char pad46[0x49 - 0x46];
    signed char flag; /* +0x49 also: character */
    signed char clock[2]; /* +0x4a */
    unsigned char b76; /* +0x4c */
    char pad4d[0x56 - 0x4d];
    signed char round; /* +0x56 also: option_slot */
    char pad57[0x58 - 0x57];
    short timer_58; /* +0x58 also: timer */
    unsigned char pending[4]; /* +0x5a also: state */
    char pad5e[0x60 - 0x5e];
    short wait[2]; /* +0x60 */
    char pad64[0x68 - 0x64];
    char glyphs[4]; /* +0x68 also: label.glyphs, initials */
    unsigned int buttons; /* +0x6c */
    char pad70[0x78 - 0x70];
    int index; /* +0x78 also: identity */
    int active; /* +0x7c also: request */
    signed char field80; /* +0x80 */
    signed char last_choice; /* +0x81 */
    signed char choice; /* +0x82 */
    signed char choice_bits; /* +0x83 */
    signed char hist[20]; /* +0x84 also: options */
} PlayerSelectSlot;

/* One player's credit line in CreditBoard (16 bytes). */
typedef struct CreditCountLine {
    int value; /* +0x00 credits */
    int minor; /* +0x04 low digit glyph */
    int major; /* +0x08 high digit glyph */
    int pad; /* +0x0c */
} CreditCountLine;

/*
 * Credit display block at 0x0c54239c (148 bytes): per-player credit lines
 * and the per-player split flag; the controller debug overlay keeps its
 * voice-test button bytes at +0x24/+0x25 and clears the whole block.
 */
typedef struct CreditBoard {
    char pad00[0x24];
    signed char voice_pressed; /* +0x24 */
    signed char voice_previous; /* +0x25 */
    char pad26[0x28 - 0x26];
    CreditCountLine lines[4]; /* +0x28 */
    int pad68; /* +0x68 */
    int split; /* +0x6c per-player credits */
    char pad70[148 - 0x70];
} CreditBoard;

#endif /* PS2_MENU_H */
