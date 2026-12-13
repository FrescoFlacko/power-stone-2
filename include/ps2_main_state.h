/*
 * ps2_main_state.h - the main loop's global state blocks.
 *
 * C89 / SHC 5.x safe. Types only: the matching build gives the linker a
 * `define _<name>(<addr>)` for every global a C unit names, and build.sh
 * collects those names from src/*.c only, so the `extern` declarations of
 * these globals stay in each .c file.
 *
 * Phase 4: each block below is the canonical type of its global (one type
 * in every unit's extern). SceneState and GameState are the majority
 * layouts of their unit views: at each offset the member most views declare, named by
 * the most views, minority names after "also". Units whose code depends on
 * a different shape (an array where the canonical has bytes, other
 * signedness) keep their own view.
 *
 *   address       type
 *   0x0c541f3c    SceneState (680 bytes; +0x026 country code, +0x15c frame count)
 *   0x0c5421f8    GameState (round/ranking state; +0x068 frame, +0x166 boss kind)
 *   0x0c542430    ScreenRenderState
 *   0x0c5429a8    MenuDefaults
 *   0x0c5429c8    ModeRecord
 */
#ifndef PS2_MAIN_STATE_H
#define PS2_MAIN_STATE_H
/*
 * Screen render/clear state at 0x0c542430 (48 bytes; Phase 4 canonical type,
 * names by majority of the 16 unit views, minority names after "also").
 *   +0x00 enabled: the main loop clears it on skipped frames, the frame pass
 *         copies it to +0x04 active and only draws when it is set
 *   +0x10 background colour triple (ARGB words; per-stage table at
 *         0x0c286d34 via stage_store_world_position, result/option screens)
 *   +0x1c fade (screen_fade.c), +0x24 flash, +0x2c busy (frame pass skipped)
 */
typedef struct ScreenRenderState {
    int enabled; /* +0x00 also: skip */
    int active; /* +0x04 also: draw */
    char pad08[0x10 - 0x08];
    unsigned int color[3]; /* +0x10 also: colour, fade, left/right/background, c, f10 */
    signed char mode; /* +0x1c fade mode */
    signed char reverse; /* +0x1d */
    signed char duration; /* +0x1e */
    signed char remaining; /* +0x1f */
    unsigned int rgb; /* +0x20 fade colour */
    signed char flash; /* +0x24 */
    signed char timer; /* +0x25 */
    char pad26[0x2c - 0x26];
    int busy; /* +0x2c also: profiled */
} ScreenRenderState;

/*
 * Menu default option bytes at 0x0c5429a8 (12 bytes). The rule bytes that
 * follow (+0x0c..0x0e, RuleBlock.f12..f14; game_mode = +0x0c) are not
 * part of this type: keep sizeof(MenuDefaults) == 12.
 */
typedef struct MenuDefaults {
    char value[12];
} MenuDefaults;

/*
 * Mode/option record at 0x0c5429c8 (452 bytes).
 *   +0x000 [7] prefix (Cfg.c0..c2 at +0..2)
 *   +0x040 limit0 .. +0x044 limit4
 *   +0x1c2 pending (Cfg.c450)   +0x1c3 reserved (Cfg.c451)
 */
typedef struct ModeRecord {
    char prefix[7]; /* +0x000 */
    signed char opt7; /* +0x007 */
    signed char controls[4][7][2]; /* +0x008 also: cfg, buttons, keys */
    char limit0; /* +0x040 also: s0, extras */
    char limit1; /* +0x041 also: s1 */
    char limit2; /* +0x042 also: s2 */
    char limit3; /* +0x043 also: s3 */
    char limit4; /* +0x044 also: s4 */
    signed char s5; /* +0x045 */
    signed char s6; /* +0x046 */
    char pad047[0x048 - 0x047];
    int unlocks; /* +0x048 */
    char pad04c[0x1b8 - 0x04c];
    unsigned int total; /* +0x1b8 also: score, t.counter */
    char pad1bc[0x1c0 - 0x1bc];
    unsigned short visits; /* +0x1c0 */
    char pending; /* +0x1c2 also: level, primary, rank_a, option0 */
    signed char team; /* +0x1c3 also: secondary, rank_b, option1 */
} ModeRecord;


/* Scene/mode state at 0x0c541f3c, 680 bytes (majority of 47 unit views). */
typedef struct SceneState {
    signed char flags; /* +0x000 also: header */
    unsigned char state; /* +0x001 also: submode */
    char pad002[0x004 - 0x002];
    unsigned char phase; /* +0x004 also: sub, input, state, menu.phase */
    unsigned char stage; /* +0x005 also: screen, mode_anim, phase, menu.step */
    signed char paused; /* +0x006 also: u.phase.step, mode_next, step, phase, menu.page */
    unsigned char page; /* +0x007 also: u.state.busy, r, round, menu.ready */
    unsigned char style; /* +0x008 also: stage, load_step, state, step, menu.players */
    unsigned char substate; /* +0x009 also: phase, stage, row */
    unsigned char step; /* +0x00a also: state, sub */
    unsigned char sub; /* +0x00b */
    char pad00c[0x00e - 0x00c];
    short selection; /* +0x00e */
    short row; /* +0x010 also: vals, cursor.row, timer */
    short count; /* +0x012 also: timer, stage, counters_0_a, selected_variant, seq_timer, ... */
    short timer; /* +0x014 also: flags, counters_0_b, sno, work */
    short locked; /* +0x016 also: delay, warn */
    short ctr[4]; /* +0x018 also: timer(+2) */
    char pad020[0x022 - 0x020];
    signed char blocked; /* +0x022 also: view */
    char lighting; /* +0x023 */
    char debug; /* +0x024 */
    char pad025[0x026 - 0x025];
    unsigned char
        country_code; /* +0x026 also: rule, reset (0 Japan, 1 USA, 2 Europe, 3 Asia, 4 Oceania, 5 Hispanic, 6 Brazil) */
    char pad027[0x029 - 0x027];
    signed char sync; /* +0x029 */
    signed char input; /* +0x02a */
    signed char display; /* +0x02b */
    signed char selection_2c; /* +0x02c also: selection */
    char toggle; /* +0x02d */
    char pending; /* +0x02e */
    signed char scene; /* +0x02f */
    char port; /* +0x030 */
    char slot; /* +0x031 */
    char page_32; /* +0x032 also: page */
    char pad033[0x034 - 0x033];
    signed char vs_flag; /* +0x034 */
    signed char team_flag; /* +0x035 also: valid */
    char pad036[0x040 - 0x036];
    unsigned int c64; /* +0x040 */
    char pad044[0x04c - 0x044];
    unsigned int c76; /* +0x04c */
    char pad050[0x058 - 0x050];
    unsigned int c88; /* +0x058 */
    char pad05c[0x064 - 0x05c];
    unsigned int c100; /* +0x064 */
    char pad068[0x153 - 0x068];
    signed char saved; /* +0x153 also: pause_a, frozen */
    signed char pending_154; /* +0x154 also: pending */
    signed char mode; /* +0x155 */
    signed char flag; /* +0x156 also: pause_b, copy_blocked */
    char pad157[0x15c - 0x157];
    unsigned int frame_count; /* +0x15c also: buttons, flags, frame (unpaused frame counter) */
    char pad160[0x161 - 0x160];
    signed char ranked; /* +0x161 */
    char pad162[0x294 - 0x162];
    int selector; /* +0x294 also: scene, cable */
    int running; /* +0x298 */
    int pause_flag; /* +0x29c */
    char pad2a0[0x2a2 - 0x2a0];
    signed char music_cycle[1]; /* +0x2a2 */
    char pad2a3[0x2a5 - 0x2a3];
    signed char overlay; /* +0x2a5 */
    signed char override_mode; /* +0x2a6 */
    char pad2a7[0x2a8 - 0x2a7];
} SceneState;

/* Round/game state at 0x0c5421f8 (majority of 83 unit views). */
typedef struct GameState {
    signed char armed[10]; /* +0x000 also: kind(+1) */
    char pad00a[0x03d - 0x00a];
    signed char phase; /* +0x03d also: round_mode, players, round, sound, status, ... */
    signed char difficulty; /* +0x03e also: bonus, flag, route */
    signed char stage; /* +0x03f also: paused, state, world, alt_effects, scene, ... */
    char area[4]; /* +0x040 */
    signed char position_set; /* +0x044 also: stage, phase, paused, submode, state, ... */
    char pad045[0x04a - 0x045];
    unsigned char rank[2]; /* +0x04a also: level */
    char pad04c[0x05a - 0x04c];
    signed char clock[2]; /* +0x05a */
    signed char retry_transition; /* +0x05c */
    unsigned char f5d; /* +0x05d */
    char pad05e[0x05f - 0x05e];
    signed char f95; /* +0x05f */
    char pad060[0x061 - 0x060];
    signed char f97; /* +0x061 */
    signed char entry_mask; /* +0x062 */
    signed char prev_entry_mask; /* +0x063 */
    signed char toggle_mask; /* +0x064 */
    char pad065[0x068 - 0x065];
    unsigned int
        frame; /* +0x068 also: timer, tick.counter, tick.phase, time.ticks, time.bytes, ... */
    unsigned char full_bonus; /* +0x06c */
    char pad06d[0x06f - 0x06d];
    unsigned char flags_a[10]; /* +0x06f also: first_ids, player_a, first_flags */
    signed char initials_a[10][4]; /* +0x079 also: first_name, first_names, first_colors, names_a */
    char to_first_values[3]; /* +0x0a1 */
    int scores_a[10]; /* +0x0a4 also: first_score, first_scores, score_a, first_values */
    unsigned char flags_b[10]; /* +0x0cc also: second_ids, player_b, second_flags */
    signed char initials_b[10]
                          [4]; /* +0x0d6 also: second_name, second_names, second_colors, names_b */
    char to_second_values[2]; /* +0x0fe */
    int scores_b[10]; /* +0x100 also: second_score, second_scores, score_b, second_values */
    char pad128[0x133 - 0x128];
    signed char changed; /* +0x133 */
    char pad134[0x13c - 0x134];
    signed char masks[16]; /* +0x13c also: team_mask */
    signed char count; /* +0x14c also: team_count */
    char pad14d[0x14e - 0x14d];
    signed char entry_count; /* +0x14e */
    signed char join_mask; /* +0x14f also: present_mask */
    char pad150[0x152 - 0x150];
    signed char picks[4][5]; /* +0x152 also: values, option */
    signed char
        boss_kind; /* +0x166 also: active, enabled, handicap_on, pending, camera_mode, ... */
    signed char x167; /* +0x167 */
    signed char limit; /* +0x168 also: option */
    signed char score_hidden; /* +0x169 also: multiplayer */
    signed char transition; /* +0x16a */
    signed char player; /* +0x16b also: selected_player, slot, handicap_player, bit, boss, ... */
    signed char joined_mask; /* +0x16c */
    unsigned char last_option; /* +0x16d */
    signed char choice_bits; /* +0x16e also: legs */
    signed char selection[4][4]; /* +0x16f also: styles, extra, setting */
    signed char flag; /* +0x17f also: small_team */
    unsigned char phase_180; /* +0x180 also: phase */
    char pad181[0x184 - 0x181];
    signed char badges_a[10]; /* +0x184 also: valid_a, first_saved_flags, marks_a */
    signed char badges_b[10]; /* +0x18e also: valid_b, second_saved_flags, marks_b */
    char pad198[0x1a4 - 0x198];
} GameState;

#endif /* PS2_MAIN_STATE_H */
