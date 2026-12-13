/* @unit 0c030eec-0c031354 @fill 00 @patch lobby_player_labels.patches -extra=a=400 */
#include "ps2_select.h"
#include "ps2_types.h"

typedef struct {
    char glyphs[4];
} DisplayGlyphLabel;

typedef struct {
    char pad0[104];
    DisplayGlyphLabel label;
    char pad6c[0x98 - 108];
} DisplayPlayer;

typedef struct {
    char pad0[1];
    unsigned char mode;
    char pad2[0x15c - 2];
    unsigned int flags;
} SceneState;

typedef struct {
    char pad0[8];
    signed char flag8;
    signed char flag9;
    char padA[2];
    signed char rule;
} RuleConfig;

typedef struct {
    char pad0[7];
    signed char icon;
    char pad8[0x44 - 8];
    short active;
    char pad46[0x78 - 0x46];
    int slot;
} HudObject;

extern PlayerResultView data_0c541d20[];
extern DisplayPlayer player_selection_slots[];
extern SceneState scene_state;
extern unsigned char scene_state_mode1[];
extern signed char data_0c542254;
extern RuleConfig game_settings;
extern signed char game_mode;
extern unsigned char new_entry_player_mask;
extern char *lobby_player_score_texts[];
extern char *lobby_player_marker_label_texts[];
extern char *lobby_player_name_label_texts[];
extern int lobby_player_label_layouts[];
extern int lobby_player_icon_label_layouts[];
extern int lobby_player_name_label_layouts[];
extern char *lobby_player_rank_texts[];
extern char lobby_wait_label_glyphs[];
extern char lobby_ready_label_glyphs[];
extern char lobby_secondary_ready_label_glyphs[];
extern char lobby_score_placeholder_glyphs[];

extern void text_glyph_queue_string(int, char *);

void lobby_draw_player_score_label(int *layouts, int player)
{
    int val = data_0c541d20[player].value;
    int tens = val / 10;
    int ones = val % 10;
    char *dst;

    if (tens == 0) {
        dst = lobby_player_score_texts[player] + 5;
        *dst = 32;
        dst = lobby_player_score_texts[player] + 6;
        *dst = ones + 16;
    } else {
        dst = lobby_player_score_texts[player] + 5;
        *dst = tens + 16;
        dst = lobby_player_score_texts[player] + 6;
        *dst = ones + 16;
    }
    text_glyph_queue_string(layouts[player], lobby_player_score_texts[player]);
}

void lobby_draw_player_marker_label(int *layouts, int player)
{
    char *dst = lobby_player_marker_label_texts[player] + 14;
    *dst = data_0c541d20[player].marker + 16;
    text_glyph_queue_string(layouts[player], lobby_player_marker_label_texts[player]);
}

void lobby_draw_player_name_label(int *layouts, int player)
{
    int i;
    char *dst;

    for (i = 0; i < (int)sizeof(player_selection_slots[player].label);) {
        dst = lobby_player_name_label_texts[player] + i;
        *dst = ((char *)&player_selection_slots[player].label)[i++];
    }
    text_glyph_queue_string(layouts[player], lobby_player_name_label_texts[player]);
}

void lobby_update_primary_ready_label(HudObject *obj)
{
    if (scene_state.mode == 2) {
        if (data_0c542254 || (!game_settings.flag8 && new_entry_player_mask)) {
            if (scene_state.flags & 32) {
                if (game_mode == 0 || game_mode == 4)
                    text_glyph_queue_string(lobby_player_label_layouts[obj->slot],
                                            lobby_ready_label_glyphs);
            }
        } else if (scene_state.flags & 32) {
            return;
        }
    }
}

void lobby_update_ready_or_wait_label(HudObject *obj)
{
    int i, count;
    if (scene_state.mode == 2) {
        if (data_0c542254 || (!game_settings.flag8 && new_entry_player_mask)) {
            if (scene_state.flags & 32) {
                if (game_settings.rule == 0)
                    text_glyph_queue_string(lobby_player_label_layouts[obj->slot],
                                            lobby_ready_label_glyphs);
                if (game_settings.rule == 4) {
                    for (count = 0, i = 0; i < 4; i++) {
                        if (new_entry_player_mask & (1 << i))
                            count++;
                    }
                    if (count < 2)
                        text_glyph_queue_string(lobby_player_label_layouts[obj->slot],
                                                lobby_ready_label_glyphs);
                }
            }
        } else {
            if (scene_state.flags & 32) {
                if (game_settings.rule == 0)
                    text_glyph_queue_string(lobby_player_label_layouts[obj->slot],
                                            lobby_wait_label_glyphs);
                if (game_settings.rule == 4) {
                    for (count = 0, i = 0; i < 4; i++) {
                        if (new_entry_player_mask & (1 << i))
                            count++;
                    }
                    if (count < 2)
                        text_glyph_queue_string(lobby_player_label_layouts[obj->slot],
                                                lobby_wait_label_glyphs);
                }
            }
        }
    }
}

void lobby_update_player_score_label(HudObject *obj)
{
    if (!game_settings.flag9) {
        if (scene_state_mode1[0] == 2) {
            if (obj->active) {
                if (game_settings.rule == 0 || game_settings.rule == 4)
                    lobby_draw_player_score_label(lobby_player_label_layouts, obj->slot);
            } else {
                if (game_settings.rule == 0 || game_settings.rule == 4)
                    text_glyph_queue_string(lobby_player_label_layouts[obj->slot],
                                            lobby_score_placeholder_glyphs);
            }
        }
    }
}

void lobby_update_player_marker_label(HudObject *obj)
{
    if (scene_state.mode == 2) {
        if (data_0c542254) {
            if (scene_state.flags & 32) {
                if (game_mode == 0 || game_mode == 4)
                    text_glyph_queue_string(lobby_player_label_layouts[obj->slot],
                                            lobby_ready_label_glyphs);
            }
        } else {
            if (game_mode == 0 || game_mode == 4)
                lobby_draw_player_marker_label(lobby_player_label_layouts, obj->slot);
        }
    }
}

void lobby_update_player_icon_and_name(HudObject *obj)
{
    if (scene_state_mode1[0] == 2) {
        if (game_mode == 0 || game_mode == 4) {
            text_glyph_queue_string(lobby_player_icon_label_layouts[obj->slot],
                                    lobby_player_rank_texts[obj->icon]);
            if (game_mode == 0 || game_mode == 4)
                lobby_draw_player_name_label(lobby_player_name_label_layouts, obj->slot);
        }
    }
}

void lobby_update_secondary_ready_label(HudObject *obj)
{
    if (scene_state.mode == 2) {
        if (scene_state.flags & 32) {
            if (game_mode == 0 || game_mode == 4)
                text_glyph_queue_string(lobby_player_label_layouts[obj->slot],
                                        lobby_secondary_ready_label_glyphs);
        }
    }
}
