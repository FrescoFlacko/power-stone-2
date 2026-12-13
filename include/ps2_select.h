/*
 * ps2_select.h - character selection screen state and the match setup it
 * fills in (src/game/menu, src/game/net).
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 *   CharacterSelectState  character_selection_state (0x0c472cec), 0x10c
 *                         bytes; character_selection_player_ready
 *                         (0x0c472d30) is &players[0].ready and
 *                         character_selection_panels (0x0c472da8) is
 *                         &panels[0].
 *                         menu_scroll_banner_fade.c reads only +0x00.
 *   MatchSetup            match_setup (0x0c83c554): mode, the two option
 *                         bytes (net_match_session_loop.c writes the
 *                         entry kind and the local/remote option flags
 *                         there) and one 0x23-byte record per pad.
 *   PlayerResultScore     player_result_scores[] (0x0c541cfc): one 0x98-byte
 *                         record per player, the score at +0x00.
 *   PlayerResultView      data_0c541d20[] = player_result_scores + 0x24:
 *                         the same 0x98-byte records seen from +0x24 (a
 *                         decimal value at +0x00, a marker byte at +0x06).
 *   PlayerSelectorColumn  player_table_selector[] (0x0c535bb1): the
 *                         character selector byte of each GamePlayer
 *                         (include/ps2_actor.h, +0x3719, stride 0x3938),
 *                         like PlayerActionColumn there.
 *   SelectScreenObject    select_pedestal_slots[] (pointers): the selection
 *                         screen's pedestal objects (select_screen_objects.c);
 *                         selection_pick_and_team_scenes.c reads position.
 *   PlayerValueColumn     data_0c5325f8[]: GamePlayer +0x160, a float the
 *                         HUD portrait tests against 0 (stride 0x3938).
 *
 * Signedness is part of the match: every selection byte is `signed char`.
 */
#ifndef PS2_SELECT_H
#define PS2_SELECT_H

#include "ps2_math.h"

/* One player's selection status, 0x20 bytes. */
typedef struct CharacterSelectPlayer {
    int active; /* +0x00 */
    int f4; /* +0x04 */
    int ready; /* +0x08 */
    int value[2]; /* +0x0c */
    char pad20[12];
} CharacterSelectPlayer;

/* One selection panel, 0x14 bytes. */
typedef struct CharacterSelectPanel {
    int state; /* +0x00 */
    int team; /* +0x04 */
    int choice; /* +0x08 */
    int index; /* +0x0c */
    int mode; /* +0x10 */
} CharacterSelectPanel;

/* Character selection state, 0x10c bytes. */
typedef struct CharacterSelectState {
    int joined; /* +0x00 */
    int cursor[2]; /* +0x04 */
    int choice; /* +0x0c */
    int player; /* +0x10 */
    int needed; /* +0x14 */
    int count; /* +0x18 */
    int linked; /* +0x1c */
    int timer; /* +0x20 */
    signed char picked[16]; /* +0x24 */
    int picked_count; /* +0x34 */
    int all_flags; /* +0x38 */
    CharacterSelectPlayer players[4]; /* +0x3c */
    CharacterSelectPanel panels[4]; /* +0xbc */
} CharacterSelectState;

/* One pad's match setup, 0x23 bytes. */
typedef struct MatchSetupPad {
    signed char present; /* +0x00 */
    signed char cpu; /* +0x01 */
    signed char team; /* +0x02 */
    signed char color; /* +0x03 */
    signed char human; /* +0x04 */
    signed char low; /* +0x05 */
    signed char high; /* +0x06 */
    signed char pad7;
    signed char handicap; /* +0x08 */
    signed char character; /* +0x09 */
    char pad10[25];
} MatchSetupPad;

/* Match setup, 0xc8 bytes. */
typedef struct MatchSetup {
    signed char mode; /* +0x00 net: entry kind */
    signed char opt[2]; /* +0x01 net: local and remote option flags */
    char pad3[57];
    MatchSetupPad pads[4]; /* +0x3c */
} MatchSetup;

/* One player's result record, 0x98 bytes. */
typedef struct PlayerResultScore {
    unsigned int score; /* +0x00 */
    char reserved[148];
} PlayerResultScore;

/* A player's result record seen from +0x24, 0x98 bytes. */
typedef struct PlayerResultView {
    short value; /* +0x00 also: decimal */
    char pad2[4];
    signed char marker; /* +0x06 */
    char pad7[0x91];
} PlayerResultView;

/* GamePlayer +0x3719 column, stride 0x3938. */
typedef struct PlayerSelectorColumn {
    signed char selector; /* +0x00 (GamePlayer +0x3719) */
    char rest[0x3938 - 1];
} PlayerSelectorColumn;

/* GamePlayer +0x160 column, stride 0x3938. */
typedef struct PlayerValueColumn {
    float value; /* +0x00 (GamePlayer +0x160) */
    char pad4[0x3938 - 4];
} PlayerValueColumn;

/* Selection screen model part (partial ModelPart view), 0x90 bytes. */
typedef struct SelectScreenModel {
    signed char active; /* +0x00 */
    char pad01[5];
    short flags; /* +0x06 */
    void *anim; /* +0x08 */
    char pad0c[8];
    float alpha; /* +0x14 */
    float color_r, color_g, color_b; /* +0x18 */
    char pad24[0x6c - 0x24];
    Vec3 position; /* +0x6c */
    int rot_x, rot_y, rot_z; /* +0x78 */
    Vec3 scale; /* +0x84 */
} SelectScreenModel;

/* Selection screen object (pedestals, task objects), 0xd4 bytes. */
typedef struct SelectScreenObject {
    signed char tag; /* +0x00 */
    signed char player; /* +0x01 */
    signed char variant; /* +0x02 */
    char pad03;
    void (*update)(struct SelectScreenObject *); /* +0x04 */
    char pad08[8];
    struct SelectScreenObject *parent; /* +0x10 */
    signed char phase; /* +0x14 */
    char pad15[7];
    short timer; /* +0x1c */
    short step; /* +0x1e */
    short substate; /* +0x20 */
    short counter; /* +0x22 */
    char pad24[4];
    Vec3 position; /* +0x28 */
    int rot_x, rot_y, rot_z; /* +0x34 */
    Vec3 scale; /* +0x40 */
    char pad4c[4];
    float vel_y; /* +0x50 */
    char pad54[8];
    float accel_y; /* +0x5c */
    char pad60[0xa8 - 0x60];
    signed char visible; /* +0xa8 */
    signed char priority; /* +0xa9 */
    char padaa[2];
    short flags; /* +0xac */
    char padae[2];
    float alpha; /* +0xb0 */
    float color_r, color_g, color_b; /* +0xb4 */
    int model_count; /* +0xc0 */
    SelectScreenModel *models[4]; /* +0xc4 */
} SelectScreenObject;

#endif /* PS2_SELECT_H */
