/* @unit 0c01599c-0c018b28 @fill 00 -extra=a=400 */
#include "ps2_text.h"
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_menu.h"
#include "ps2_net.h"
#include "ps2_system.h"
typedef struct TextEntry TextEntry;
typedef Vec3 CanonVec3;
typedef Rgba CanonRgba;
typedef struct CanonEffect {
    unsigned char pad0[3];
    signed char variant_3;
    unsigned char pad4[12];
    TextEntry *menu;
    signed char phase, subphase;
    unsigned char pad16[6];
    short timer;
    short timer2;
    unsigned char pad20[8];
    CanonVec3 position;
    unsigned char pad34[12];
    CanonVec3 scale;
    unsigned char pad4c[92];
    signed char visible;
    unsigned char pada9[3];
    unsigned short flags;
    unsigned char padae[2];
    CanonRgba color;
} CanonEffect;

struct TextEntry {
    int f0;
    int closing;
    int flags;
    int x;
    int y;
    char *dest;
    int maxlen;
    int scroll;
    CanonEffect *selection;
    CanonEffect *selection_shadow;
    CanonEffect *f40;
    CanonEffect *mode;
    CanonEffect *mode_detail;
    CanonEffect *cursor;
    CanonEffect *back;
    unsigned int buttons[2];
    int repeat_key;
    unsigned char repeat;
    unsigned char f73;
    unsigned char f74;
    unsigned char f75;
    unsigned char f76;
    unsigned char f77;
    unsigned char f78;
    unsigned char f79;
    unsigned char len;
    unsigned char cursor_active;
    unsigned char key_repeat;
    unsigned char key[2];
};

typedef struct {
    char pad0[16];
    unsigned short held;
    char pad18[80 - 18];
} Pad;
typedef struct {
    short x, y;
} KeyPos;

extern TextEntry text_entry_session;
extern TextEntry *text_entry_current;
extern char text_entry_text[];
extern char text_entry_compose_text[];
extern char text_entry_compose_fullwidth[];
extern char text_entry_conversion_text[], text_entry_edit_text[];
extern MenuPad player_pad_inputs[];
#define player_pad_inputs ((Pad *)player_pad_inputs) /* this unit's view */
extern KeyboardState DAT_0c30ef9c;
extern unsigned char keyboard_last_key;
extern unsigned char keyboard_modifier_keys;
extern signed char text_entry_session_active;
extern unsigned char text_entry_key_navigation[][4];
extern KeyPos text_entry_key_positions[];
extern char *text_entry_keyboard_rows[10];
extern char *text_entry_ascii_keyboard_rows[4];
extern char *text_entry_vkey_kana_pages[4];
extern char *text_entry_vkey_ascii_pages[2];
extern unsigned char *text_entry_small_kana_pairs;
extern unsigned char *text_entry_dakuten_pairs;
extern unsigned char *text_entry_handakuten_pairs;
extern char *text_entry_romaji_table[232][3];
extern char *text_entry_digit_chars;
extern char *text_entry_n_kana[2];
extern char text_entry_fullwidth_space[];
extern char text_entry_cursor_glyph[];
extern char text_entry_small_tsu_hiragana[];
extern char text_entry_small_tsu_katakana[];

extern int (*asklibs_entry_48)(char *, char *);
extern int (*asklibs_entry_4c)(char *, char *);
extern int (*asklibs_entry_58)(char *, char *);
extern int (*asklibs_entry_5c)(char *, char *);
extern signed char menu_dialog_close_request, menu_dialog_open;
extern char text_entry_notice_wrap_buffer[], net_lobby_notice_text[];
extern const char *text_entry_leading_prohibited_chars, *text_entry_trailing_prohibited_chars;
extern int lobby_message_overlay_active;
extern char lobby_message_overlay_text[];
extern char net_lobby_message_text[];
extern int play_time_overlay_active;
extern int play_time_frames;
extern signed char menu_choice_panel_active;
extern char play_time_overlay_format[], texture_debug_free_format[], texture_debug_index_format[],
    test_text_initial_string[], test_text_screen_title[];
typedef struct {
    int major, minor, delay, color;
} DebugTexState;
extern DebugTexState texture_debug_state;
typedef struct {
    float x, y, z;
    int color;
} DebugVertex;
extern DebugVertex texture_debug_overlay_vertices[4];
extern int texture_debug_overlay_colors[];
extern char texture_debug_overlay_strip[];
typedef struct {
    char pad0[5];
    unsigned char step;
    char pad6[2];
    short timer;
} FadeState;
extern NetMenuTimers net_menu_timers;
#define net_menu_timers (*(FadeState *)&net_menu_timers) /* this unit's view */
extern ScreenRenderState screen_render_state;
extern char test_text_buffer[];
extern int test_text_entry_mode;
extern float test_text_line_width;
extern const short menu_mode_cursor_position[2];

extern void *memset(void *, int, unsigned int);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern char *strncpy(char *, const char *, int);
extern int strncmp(const char *, const char *, unsigned int);
extern char *strchr(const char *, int);
extern char *strstr(const char *, const char *);
extern int strlen(const char *);
extern int runtime_sprintf(char *, const char *, ...);
extern short menu_buttons_held(int);
extern short menu_buttons_pressed(int);
extern CanonEffect *menu_sprite_spawn_with_callback(int, void (*)(CanonEffect *));
extern void menu_sprite_release(CanonEffect *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void audio_play_player_sound(int, int);
extern void font_text_set_palette(int);
extern void font_text_set_alpha(float);
extern void font_text_set_scale_xy(float, float);
extern void font_text_queue_append_string(float, float, float, char *);
extern void debug_text_set_char_size(int, int);
extern void debug_text_set_list_type(int);
extern void debug_text_set_cursor(int, int);
extern int debug_text_printf(const char *, ...);
extern int texture_free_memory_total(void);
extern int texture_free_memory_max_block(void);
extern void render_submit_textured_strip_b(int, void *, int);
extern void render_submit_untextured_strip_a(int, void *);
extern void game_reset_flags_and_state(void);
extern void resource_scene_bank_dispatch(int);
extern void stage_light_fog_apply_scene_mode(int, int);

void text_entry_handle_pad_input(void);
void text_entry_activate_selected_key(void);
void text_entry_handle_keyboard_repeat(void);
void text_entry_dispatch_keyboard_key(void);
int text_entry_get_charset_mode(void);
void text_entry_set_charset_mode(int);
int text_entry_is_kana_mode(void);
int text_entry_is_romaji_mode(void);
int text_entry_prev_char_width(unsigned char *, int);
int text_entry_char_width_at(unsigned char *, int);
int text_entry_insert_substring(char *, char *, int, int);
int text_entry_apply_kana_diacritic(unsigned char *);
void text_entry_truncate_at_cursor(char *, int);
int text_entry_delete_prefix_bytes(char *, int);
void text_entry_select_charset_key(void);
void text_entry_cycle_charset_mode(void);
void text_entry_switch_to_kana(void);
void text_entry_switch_to_alnum(void);
void text_entry_toggle_kana_alnum(void);
void text_entry_cancel_session(void);
void text_entry_start_conversion(void);
void text_entry_commit_compose(void);
void text_entry_toggle_diacritic_mode(void);
void text_entry_apply_dakuten(void);
void text_entry_apply_handakuten(void);
void text_entry_delete_forward(void);
void text_entry_delete_backward(int);
void text_entry_insert_active_char(void);
void text_entry_insert_keyboard_char(void);
void text_entry_insert_vkey_char(void);
void text_entry_confirm_or_commit(void);
void text_entry_escape_action(void);
void text_entry_backspace_or_clear(void);
void text_entry_space_or_convert(int);
void text_entry_key_dakuten_or_char(void);
void text_entry_key_handakuten_or_char(void);
void text_entry_key_toggle_kana(void);
void text_entry_key_toggle_width(void);
void text_entry_key_cycle_mode_fwd(void);
void text_entry_key_cycle_mode_rev(void);
void text_entry_cursor_move_home(void);
void text_entry_delete_or_truncate(void);
void text_entry_cursor_move_end(void);
void text_entry_cursor_move_right(void);
void text_entry_cursor_move_left(void);
void text_entry_conversion_next(void);
void text_entry_conversion_prev(void);
void text_entry_key_kana_submode(void);
void text_entry_key_convert_or_next(void);
void text_entry_key_commit_or_reconvert(void);
void text_entry_render_text_line(void);
void text_entry_spawn_vkey_sprites(void);
void text_entry_expand_latin_fullwidth(char *, unsigned char *);
void menu_mode_selection_sprites_release(void);
void menu_mode_cursor_sprite_spawn(void);
void menu_mode_cursor_sprite_release(void);
void menu_mode_selection_sprites_spawn(void);
void text_entry_release_sprites(void);
void text_entry_release_closing_sprite(CanonEffect *);
void text_entry_update_cursor_position(CanonEffect *);
void text_entry_tick_cursor_pulse(CanonEffect *);
int text_entry_dispatch_init_slot(void);
int text_entry_dispatch_compose_slot(char *, char *, char *);
int text_entry_dispatch_pending_slot(char *, char *);
int text_entry_dispatch_refresh_slot(char *, char *);
int text_entry_dispatch_finalize_slot(char *);
int text_entry_overlay_move_forward(char *, char *);
int text_entry_overlay_move_backward(char *, char *);
int text_entry_overlay_select_mode_two(char *, char *);
int text_entry_overlay_select_mode_one(char *, char *);
void lobby_message_overlay_tick(CanonEffect *);
void play_time_overlay_tick(CanonEffect *);
void play_time_overlay_draw(float);
void text_entry_tick_notice_overlay(CanonEffect *);
void text_entry_draw_wrapped_notice(char *);

#define TE text_entry_current
/* Words of the code module ASKLIBS.BIN while it is loaded at extended_ram_region_base
 * (ps2_system.h): the dispatchers below read one and jump to it. */
extern ExtendedRamRegion extended_ram_region_base;
extern int (*asklibs_entry_18)(char *, char *, char *);
extern int (*asklibs_entry_1c)(char *, char *);
extern int (*asklibs_entry_20)(char *, char *);
extern int (*asklibs_entry_2c)(char *);

int text_entry_confirm_pressed(void)
{
    if (menu_buttons_pressed(128) || keyboard_last_key == 40)
        return 1;
    return 0;
}

void text_entry_session_open(int x, int y, char *dest, int maxlen, int flags)
{
    CanonEffect *sprite;

    TE = &text_entry_session;
    memset(&text_entry_session, 0, 88);
    {
        Pad *pad = player_pad_inputs;
        TE->buttons[0] |= pad->held;
    }
    TE->key[0] = DAT_0c30ef9c.code;
    TE->flags = flags;
    if (maxlen > 127)
        maxlen = 127;
    TE->x = x;
    TE->y = y;
    TE->dest = dest;
    TE->maxlen = maxlen;
    memset(text_entry_conversion_text, 0, 128);
    memset(text_entry_edit_text, 0, 128);
    if (!(flags & 128)) {
        sprite = menu_sprite_spawn_with_callback(7, text_entry_update_cursor_position);
        sprite->menu = TE;
        sprite->position.x = x;
        sprite->position.y = y;
        TE->x = x + 140;
        TE->y = y + 228;
    }
    TE->f79 = 4;
    switch (TE->flags & ~128) {
    default:
    case 3:
        TE->f74 = 1;
    case 0:
        TE->f75 = 4;
        break;
    case 5:
        TE->f74 = 10;
        TE->f75 = 2;
        break;
    case 6:
        TE->f74 = 50;
        TE->f75 = 2;
        break;
    case 4:
        TE->f74 = 6;
        TE->f75 = 2;
        break;
    case 1:
    case 2:
        TE->f74 = 2;
        TE->f75 = 3;
        break;
    }
    text_entry_spawn_vkey_sprites();
    memset(text_entry_text, 0, 128);
    memset(text_entry_compose_text, 0, 128);
    strcpy(text_entry_text, TE->dest);
    TE->len = strlen(text_entry_text);
    text_entry_dispatch_init_slot();
    text_entry_session_active = 1;
}

int text_entry_session_tick(void)
{
    text_entry_handle_keyboard_repeat();
    text_entry_handle_pad_input();
    if (!TE->closing)
        text_entry_render_text_line();
    if (TE->closing == 1)
        strcpy(TE->dest, text_entry_text);
    if (TE->closing)
        text_entry_session_active = 0;
    return TE->closing;
}

void text_entry_sprites_respawn(void)
{
    CanonEffect *sprite;

    if (!text_entry_session_active)
        return;
    if (!(TE->flags & 128)) {
        sprite = menu_sprite_spawn_with_callback(7, text_entry_update_cursor_position);
        sprite->menu = TE;
        sprite->position.x = TE->x + -140;
        sprite->position.y = TE->y + -228;
    }
    text_entry_spawn_vkey_sprites();
    if (TE->cursor_active != 0)
        menu_mode_cursor_sprite_spawn();
}

int text_entry_pad_button_repeat(int mask)
{
    unsigned int pressed;
    unsigned int now;
    pressed = ~TE->buttons[1] & (now = TE->buttons[0]);
    if (pressed)
        TE->repeat = 0;
    if (now & mask) {
        if (!(TE->repeat & 128)) {
            if (pressed & mask) {
                TE->repeat = 158;
                TE->repeat_key = mask;
                return 1;
            }
        } else if (mask == TE->repeat_key) {
            if (--TE->repeat == 128) {
                TE->repeat = 132;
                return 1;
            }
        }
    } else if (mask == TE->repeat_key) {
        TE->repeat_key = 0;
        TE->repeat = 0;
    }
    return 0;
}

void text_entry_handle_pad_input(void)
{
    int dir;

    TE->buttons[1] = TE->buttons[0];
    TE->buttons[0] = 0;
    {
        Pad *pad = player_pad_inputs;
        TE->buttons[0] |= pad->held;
    }
    if (TE->f73 == 0 && text_entry_pad_button_repeat(0xbfcc)) {
        text_entry_release_sprites();
        text_entry_spawn_vkey_sprites();
        return;
    }
    if (text_entry_pad_button_repeat(256)) {
        text_entry_activate_selected_key();
    } else if (text_entry_pad_button_repeat(64)) {
        text_entry_delete_backward(0);
        audio_play_player_sound(0, 7);
    } else if (text_entry_pad_button_repeat(512)) {
        text_entry_space_or_convert(1);
        audio_play_player_sound(0, 7);
    } else if (text_entry_pad_button_repeat(128)) {
        if (text_entry_compose_text[0] != 0) {
            text_entry_commit_compose();
            audio_play_player_sound(0, 7);
        } else {
            TE->closing = 1;
            audio_play_player_sound(0, 3);
        }
    } else if (text_entry_pad_button_repeat(8)) {
        text_entry_toggle_kana_alnum();
        audio_play_player_sound(0, 7);
    } else if (text_entry_pad_button_repeat(4)) {
        text_entry_cycle_charset_mode();
        audio_play_player_sound(0, 7);
    } else {
        if (text_entry_pad_button_repeat(2048))
            dir = 0;
        else if (text_entry_pad_button_repeat(1024))
            dir = 1;
        else if (text_entry_pad_button_repeat(8192))
            dir = 2;
        else if (text_entry_pad_button_repeat(4096))
            dir = 3;
        else
            return;
        TE->f79 = text_entry_key_navigation[TE->f79][dir];
        menu_mode_selection_sprites_release();
        text_entry_spawn_vkey_sprites();
        audio_play_player_sound(0, 35);
    }
}

void text_entry_activate_selected_key(void)
{
    TextEntry *te;
    int key;

    switch (TE->f79) {
    case 0:
    case 1:
    case 2:
    case 3:
        text_entry_select_charset_key();
        break;
    case 4:
        text_entry_switch_to_kana();
        break;
    case 71:
        text_entry_switch_to_alnum();
        break;
    case 5:
        text_entry_cursor_move_left();
        break;
    case 6:
        text_entry_cursor_move_right();
        break;
    case 7:
        text_entry_conversion_prev();
        break;
    case 8:
        text_entry_conversion_next();
        break;
    case 9:
        text_entry_cancel_session();
        break;
    case 38:
        text_entry_toggle_diacritic_mode();
        break;
    case 62:
        text_entry_apply_dakuten();
        break;
    case 63:
        text_entry_apply_handakuten();
        break;
    case 69:
        text_entry_space_or_convert(0);
        break;
    case 70:
        text_entry_confirm_or_commit();
        break;
    case 72:
        text_entry_delete_forward();
        break;
    case 73:
        text_entry_delete_backward(1);
        break;
    default:
        text_entry_insert_active_char();
        break;
    }
    te = TE;
    key = te->f79;
    if (key == 9 || (key == 70 && te->closing))
        audio_play_player_sound(0, 3);
    else
        audio_play_player_sound(0, 7);
}

void text_entry_handle_keyboard_repeat(void)
{
    TE->key[1] = TE->key[0];
    TE->key[0] = DAT_0c30ef9c.code;
    if (!(TE->key_repeat & 128)) {
    check:
        if (TE->key[0] != 0 && TE->key[0] != TE->key[1]) {
            TE->key_repeat = 158;
            text_entry_dispatch_keyboard_key();
        }
    } else if (TE->key[0] == TE->key[1]) {
        if (--TE->key_repeat == 128) {
            TE->key_repeat = 132;
            text_entry_dispatch_keyboard_key();
        }
    } else {
        TE->key_repeat = 0;
        goto check;
    }
}

void text_entry_dispatch_keyboard_key(void)
{
    unsigned char key;

    if (TE->f73 != 0) {
        menu_mode_cursor_sprite_release();
        menu_mode_selection_sprites_release();
        menu_mode_selection_sprites_spawn();
    }
    key = TE->key[0];
    if (key < 4 || (key >= 60 && key <= 72) || (key >= 83 && key <= 134) || key >= 140)
        return;
    switch (key) {
    case 49:
    case 73:
    case 75:
    case 78:
        return;
    case 40:
        text_entry_confirm_or_commit();
        break;
    case 41:
        text_entry_escape_action();
        break;
    case 42:
        text_entry_backspace_or_clear();
        break;
    case 44:
        text_entry_space_or_convert(0);
        break;
    case 47:
        text_entry_key_dakuten_or_char();
        break;
    case 48:
        text_entry_key_handakuten_or_char();
        break;
    case 53:
        text_entry_key_toggle_kana();
        break;
    case 57:
        text_entry_key_toggle_width();
        break;
    case 58:
        text_entry_key_cycle_mode_fwd();
        break;
    case 59:
        text_entry_key_cycle_mode_rev();
        break;
    case 74:
        text_entry_cursor_move_home();
        break;
    case 76:
        text_entry_delete_or_truncate();
        break;
    case 77:
        text_entry_cursor_move_end();
        break;
    case 79:
        text_entry_cursor_move_right();
        break;
    case 80:
        text_entry_cursor_move_left();
        break;
    case 81:
        text_entry_conversion_next();
        break;
    case 82:
        text_entry_conversion_prev();
        break;
    case 136:
        text_entry_key_kana_submode();
        break;
    case 138:
        text_entry_key_convert_or_next();
        break;
    case 139:
        text_entry_key_commit_or_reconvert();
        break;
    default:
        text_entry_insert_active_char();
        break;
    }
    if (key == 41 || (key == 40 && TE->closing))
        audio_play_player_sound(0, 3);
    else
        audio_play_player_sound(0, 7);
}

int text_entry_ctrl_modifier_held(void)
{
    return keyboard_modifier_keys & 0x44;
}

int text_entry_shift_modifier_held(void)
{
    return keyboard_modifier_keys & 0x22;
}

int text_entry_alt_modifier_held(void)
{
    return keyboard_modifier_keys & 0x11;
}

int text_entry_get_charset_mode(void)
{
    return TE->f75 & 3;
}

void text_entry_set_charset_mode(int mode)
{
    TE->f75 &= 12;
    TE->f75 |= mode;
}

int text_entry_is_kana_mode(void)
{
    return TE->f75 & 4;
}

void text_entry_toggle_kana_mode(void)
{
    TE->f75 ^= 4;
}

int text_entry_is_romaji_mode(void)
{
    return TE->f75 & 8;
}

void text_entry_toggle_romaji_mode(void)
{
    TE->f75 ^= 8;
}

void text_entry_enable_romaji_mode(void)
{
    TE->f75 |= 8;
}

void text_entry_disable_romaji_mode(void)
{
    TE->f75 &= 0xf7;
}

int text_entry_prev_char_width(unsigned char *s, int limit)
{
    int width = 0;
    int total = 0;
    int i;

    while (*s && total < limit) {
        width = *s;
        width = (width >= 128 && width <= 159) || (width >= 224 && width <= 255) ? 2 : 1;
        total += width;
        for (i = 0; i < width; i++)
            s++;
    }
    return width;
}

int text_entry_char_width_at(unsigned char *s, int limit)
{
    unsigned char *p = s;
    int total;
    int c;
    int width;

    if (!strlen((char *)p))
        return 0;
    total = 0;
    while (*p && total < limit) {
        c = *p;
        width = (c >= 128 && c <= 159) || (c >= 224 && c <= 255) ? 2 : 1;
        total += width;
        p += width;
    }
    if (total > limit)
        return -1;
    return (s[limit] >= 128 && s[limit] <= 159) || (s[limit] >= 224 && s[limit] <= 255) ? 2 : 1;
}

int text_entry_insert_substring(char *dst, char *ins, int pos, int limit)
{
    char tail[128];
    int len = strlen(dst);
    int inslen = strlen(ins);

    if (len + inslen > limit) {
        int n = (limit - len) / 2 * 2;
        ins[n] = 0;
    }
    strcpy(tail, dst + pos);
    dst[pos] = 0;
    strcat(dst, ins);
    strcat(dst, tail);
    return strlen(ins);
}

int text_entry_apply_kana_diacritic(unsigned char *table)
{
    unsigned char *p;
    unsigned short code;
    unsigned short entry;
    unsigned char count;
    unsigned char i;

    if (TE->f77 >= 2) {
        p = (unsigned char *)&text_entry_compose_text[TE->f77 - 2];
        code = p[0] << 8 | p[1];
        count = strlen((char *)table) / 4;
        for (i = 0; i < count; i++) {
            entry = (*table++ << 8) | *table++;
            if (entry == code) {
                *p++ = *table++;
                *p = *table;
                TE->f78 = 0;
                return 1;
            }
            table += 2;
        }
    }
    return 0;
}

void text_entry_truncate_at_cursor(char *s, int limit)
{
    if (strlen(s) > limit) {
        s[limit] = 0;
        TE->f78 = 0;
    }
}

int text_entry_delete_prefix_bytes(char *s, int n)
{
    if (!n)
        return 0;
    *s = 0;
    strcat(s, s + n);
    TE->f78 = 0;
    return n;
}


int text_entry_match_romaji_entry(int kind, unsigned char *s)
{
    unsigned char buf[8];
    unsigned char *src;
    unsigned char *dst;
    int len;
    int buflen;
    int i;
    char *key;
    char *kana;

    len = strlen((char *)s);
    if (!len)
        return 0;
    for (dst = buf, src = s; *src != 0; dst++, src++) {
        if ((*src >= 128 && *src <= 159) || (*src >= 224 && *src <= 255))
            return 0;
        *dst = *src++;
        if (*dst >= 'A' && *dst <= 'Z')
            *dst += 32;
    }
    *dst = 0;
    buflen = strlen((char *)buf);
    for (i = 0; i < 232; i++) {
        key = text_entry_romaji_table[i][0];
        if (strlen(key) != buflen)
            continue;
        if (!strncmp((char *)buf, key, buflen)) {
            text_entry_compose_text[TE->f77 - len] = 0;
            kana = text_entry_romaji_table[i][kind + 1];
            strcat(text_entry_compose_text, kana);
            strcat(text_entry_compose_text, text_entry_compose_text + TE->f77);
            if (!strncmp((char *)s, (char *)s - 2, 2))
                strncpy(&text_entry_compose_text[TE->f77 - len - 2],
                        kind == 0 ? text_entry_small_tsu_hiragana : text_entry_small_tsu_katakana,
                        2);
            TE->f77 -= len - strlen(kana);
            return 1;
        }
    }
    return 0;
}

void text_entry_convert_romaji_tail(int kind)
{
    unsigned char buf[10];
    int skip;
    int c;

    memset(buf, 0, 10);
    skip = 8 - TE->f77;
    if (skip < 0)
        skip = 0;
    strncpy((char *)&buf[skip], &text_entry_compose_text[TE->f77 + skip - 8], 8 - skip);
    if (text_entry_match_romaji_entry(kind, buf + 2))
        return;
    if (text_entry_match_romaji_entry(kind, buf + 4))
        return;
    if (text_entry_match_romaji_entry(kind, buf + 6))
        return;
    c = buf[4];
    if (c == 'N' || c == 'n') {
        c = buf[6];
        if (c != 'Y' && c != 'y')
            strncpy(&text_entry_compose_text[TE->f77 - 4], text_entry_n_kana[kind], 2);
    }
}

void text_entry_expand_latin_fullwidth(char *s, unsigned char *d)
{
    unsigned char c;

    while ((c = *s++) != 0) {
        if (c >= 'A' && c <= 'Z') {
            *d++ = 0x82;
            *d++ = c + 31;
            s++;
        } else if (c >= 'a' && c <= 'z') {
            *d++ = 0x82;
            *d++ = c + 32;
            s++;
        } else {
            *d++ = c;
            *d++ = *s++;
        }
    }
    *d = 0;
}

void text_entry_select_charset_key(void)
{
    int mode = text_entry_get_charset_mode();

    if (mode == TE->f79)
        return;
    switch (TE->f79) {
    case 0:
    case 1:
        if (TE->f74 & 2)
            return;
        TE->f75 = TE->f79 | 4;
        break;
    case 2:
        if (TE->f74 & 28)
            return;
    case 3:
        if (TE->f74 & 32)
            return;
        TE->f75 &= 4;
        TE->f75 |= TE->f79;
        break;
    }
    menu_mode_cursor_sprite_release();
    menu_mode_selection_sprites_release();
    text_entry_spawn_vkey_sprites();
}

void text_entry_cycle_charset_mode(void)
{
    int mode = text_entry_get_charset_mode();

    switch (mode) {
    case 0:
        text_entry_set_charset_mode(1);
        break;
    case 1:
        text_entry_set_charset_mode(2);
        break;
    case 2:
        if (TE->f74 & 28)
            return;
        text_entry_set_charset_mode(3);
        break;
    case 3:
        text_entry_set_charset_mode(!text_entry_is_kana_mode() ? 2 : 0);
    }
    menu_mode_cursor_sprite_release();
    menu_mode_selection_sprites_release();
    text_entry_spawn_vkey_sprites();
}

void text_entry_switch_to_kana(void)
{
    if (TE->f74 & 2)
        return;
    if (text_entry_is_kana_mode())
        return;
    text_entry_toggle_kana_mode();
    text_entry_set_charset_mode(0);
    menu_mode_selection_sprites_release();
    text_entry_spawn_vkey_sprites();
}

void text_entry_switch_to_alnum(void)
{
    if (TE->f74 & 1)
        return;
    if (!text_entry_is_kana_mode())
        return;
    if (text_entry_compose_text[0] != 0)
        text_entry_commit_compose();
    text_entry_toggle_kana_mode();
    if (text_entry_get_charset_mode() < 2)
        text_entry_set_charset_mode(3);
    menu_mode_selection_sprites_release();
    text_entry_spawn_vkey_sprites();
}

void text_entry_toggle_kana_alnum(void)
{
    if (TE->f74 & 3)
        return;
    if (!text_entry_is_kana_mode()) {
        text_entry_toggle_kana_mode();
        text_entry_set_charset_mode(0);
    } else {
        if (text_entry_compose_text[0])
            text_entry_commit_compose();
        text_entry_toggle_kana_mode();
        text_entry_set_charset_mode(3);
    }
    menu_mode_selection_sprites_release();
    text_entry_spawn_vkey_sprites();
}

void text_entry_cancel_session(void)
{
    TE->closing = -1;
}

void text_entry_start_conversion(void)
{
    unsigned char *p = (unsigned char *)text_entry_compose_text;
    unsigned char c;
    unsigned char next;

    while (*p) {
        c = p[0];
        next = p[2];
        if ((c == 'N' || c == 'n') && next != 'Y' && next != 'y')
            strncpy((char *)p, text_entry_n_kana[p[1] - 1], 2);
        p += 2;
    }
    text_entry_expand_latin_fullwidth(text_entry_compose_text,
                                      (unsigned char *)text_entry_compose_fullwidth);
    text_entry_dispatch_compose_slot(text_entry_compose_fullwidth, text_entry_conversion_text,
                                     text_entry_edit_text);
    text_entry_overlay_select_mode_two(text_entry_conversion_text, text_entry_edit_text);
    text_entry_dispatch_refresh_slot(text_entry_conversion_text, text_entry_edit_text);
    TE->f76 = 1;
}

void text_entry_commit_compose(void)
{
    int n;

    if (!text_entry_compose_text[0])
        return;
    text_entry_expand_latin_fullwidth(text_entry_compose_text,
                                      (unsigned char *)text_entry_compose_fullwidth);
    if (TE->f76) {
        text_entry_dispatch_finalize_slot(text_entry_compose_fullwidth);
        TE->f76 = 0;
    }
    n = text_entry_insert_substring(text_entry_text, text_entry_compose_fullwidth, TE->len,
                                    TE->maxlen);
    memset(text_entry_compose_text, 0, 128);
    TE->len += n;
    TE->f77 = 0;
    TE->f78 = 0;
    menu_mode_cursor_sprite_release();
}

void text_entry_toggle_diacritic_mode(void)
{
    if (TE->f76)
        return;
    if (text_entry_get_charset_mode() <= 1) {
        if (TE->cursor_active == 0)
            menu_mode_cursor_sprite_spawn();
        else
            menu_mode_cursor_sprite_release();
    }
}

void text_entry_apply_dakuten(void)
{
    if (TE->f76)
        return;
    if (text_entry_get_charset_mode() > 1 ||
        !text_entry_apply_kana_diacritic(text_entry_dakuten_pairs))
        text_entry_insert_active_char();
    else
        menu_mode_cursor_sprite_release();
}

void text_entry_apply_handakuten(void)
{
    if (TE->f76)
        return;
    if (text_entry_get_charset_mode() > 1 ||
        !text_entry_apply_kana_diacritic(text_entry_handakuten_pairs))
        text_entry_insert_active_char();
    else
        menu_mode_cursor_sprite_release();
}

void text_entry_delete_forward(void)
{
    char *buf;
    int pos;
    int width;

    if (TE->f76)
        return;
    if (text_entry_compose_text[0]) {
        buf = text_entry_compose_text;
        pos = TE->f77;
        width = 2;
    } else {
        buf = text_entry_text;
        pos = TE->len;
        width = text_entry_char_width_at((unsigned char *)text_entry_text, pos);
    }
    if (strlen(buf) > pos && width) {
        buf[pos] = 0;
        strcat(buf + pos, buf + pos + width);
        TE->f78 = 0;
        menu_mode_cursor_sprite_release();
    }
}

void text_entry_delete_backward(int keep)
{
    char *buf;
    int pos;
    int width;

    if (!TE->f76) {
        if (text_entry_compose_text[0]) {
            buf = text_entry_compose_text;
            pos = TE->f77;
            if (!pos)
                return;
            *(buf + pos - 2) = 0;
            strcat(buf, buf + pos);
            TE->f77 -= 2;
        } else {
            buf = text_entry_text;
            pos = TE->len;
            if (!pos)
                return;
            width = text_entry_prev_char_width((unsigned char *)buf, pos);
            buf[pos - width] = 0;
            strcat(buf, buf + pos);
            TE->len -= width;
        }
        TE->f78 = 0;
        menu_mode_cursor_sprite_release();
    } else if (!keep) {
        text_entry_dispatch_pending_slot(text_entry_conversion_text, text_entry_edit_text);
    } else {
        TE->f76 = 0;
        TE->f78 = 0;
    }
}

void text_entry_insert_active_char(void)
{
    if (TE->f73)
        text_entry_insert_vkey_char();
    else
        text_entry_insert_keyboard_char();
}

void text_entry_insert_keyboard_char(void)
{
    char buf[4];
    unsigned char shift;
    unsigned char sel;
    int key;
    int mode;
    int n;
    int c;
    char *src;

    if (TE->f76)
        text_entry_commit_compose();
    shift = text_entry_shift_modifier_held() ? 1 : 0;
    sel = TE->key[0];
    if (sel == 135)
        sel = 0;
    if (sel == 137)
        sel = 1;
    key = mode = text_entry_get_charset_mode();
    if (text_entry_is_kana_mode()) {
        if (!text_entry_is_romaji_mode() && key <= 1)
            key = 4;
        src = text_entry_keyboard_rows[shift * 5 + key] + sel * 2;
        strncpy(buf, src, 2);
        if (key == 4) {
            c = (unsigned char)buf[0];
            if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
                buf[1] = mode + 1;
        }
        buf[2] = 0;
        if (!strncmp(buf, text_entry_fullwidth_space, 2))
            goto insert;
        n = text_entry_insert_substring(text_entry_compose_text, buf, TE->f77, 38);
        TE->f77 += n;
        if (key == 4)
            text_entry_convert_romaji_tail(mode);
    } else {
        if (key < 2)
            return;
        sel = text_entry_ascii_keyboard_rows[shift * 2 + key - 2][sel];
        strchr(text_entry_digit_chars, sel);
        if (TE->f74 & 4) {
            if (sel < '0' || sel > '9')
                return;
        }
        if (TE->f74 & 8) {
            if ((sel < '0' || sel > '9') && sel != '-')
                return;
        }
        if (TE->f74 & 16) {
            if ((sel < '0' || sel > '9') && (sel < 'A' || sel > 'Z'))
                return;
        }
        buf[0] = sel;
        buf[1] = 0;
    insert:
        n = text_entry_insert_substring(text_entry_text, buf, TE->len, TE->maxlen);
        TE->len += n;
    }
    if (n)
        TE->f78 = 0;
    menu_mode_cursor_sprite_release();
}

void text_entry_insert_vkey_char(void)
{
    char buf[4];
    int key;
    int n;
    unsigned char ch;
    char *src;

    if (TE->f76)
        text_entry_commit_compose();
    key = text_entry_get_charset_mode();
    if (text_entry_is_kana_mode()) {
        src = text_entry_vkey_kana_pages[key] + (TE->f79 - 10) * 2;
        strncpy(buf, src, 2);
        buf[2] = 0;
        if (!strncmp(buf, text_entry_fullwidth_space, 2))
            goto insert;
        n = text_entry_insert_substring(text_entry_compose_text, buf, TE->f77, 38);
        TE->f77 += n;
        if (TE->cursor_active != 0)
            text_entry_apply_kana_diacritic(text_entry_small_kana_pairs);
    } else {
        if (key < 2)
            return;
        ch = text_entry_vkey_ascii_pages[key - 2][TE->f79 - 10];
        strchr(text_entry_digit_chars, ch);
        if (TE->f74 & 4) {
            if (ch < '0' || ch > '9')
                return;
        }
        if (TE->f74 & 8) {
            if ((ch < '0' || ch > '9') && ch != '-')
                return;
        }
        if (TE->f74 & 16) {
            if ((ch < '0' || ch > '9') && (ch < 'A' || ch > 'Z'))
                return;
        }
        buf[0] = ch;
        buf[1] = 0;
    insert:
        n = text_entry_insert_substring(text_entry_text, buf, TE->len, TE->maxlen);
        TE->len += n;
    }
    if (n)
        TE->f78 = 0;
    menu_mode_cursor_sprite_release();
}

void text_entry_confirm_or_commit(void)
{
    if (text_entry_compose_text[0] != 0)
        text_entry_commit_compose();
    else
        TE->closing = 1;
}

void text_entry_escape_action(void)
{
    if (TE->f76) {
        TE->f76 = 0;
        TE->f78 = 0;
    } else if (text_entry_compose_text[0]) {
        TE->f78 = 0;
        TE->f77 = 0;
        memset(text_entry_compose_text, 0, 128);
    } else {
        TE->closing = -1;
    }
}

void text_entry_backspace_or_clear(void)
{
    if (TE->f76 || !text_entry_alt_modifier_held()) {
        text_entry_delete_backward(1);
        return;
    }
    if (text_entry_compose_text[0])
        TE->f77 -= text_entry_delete_prefix_bytes(text_entry_compose_text, TE->f77);
    else
        TE->len -= text_entry_delete_prefix_bytes(text_entry_text, TE->len);
}

void text_entry_space_or_convert(int keep)
{
    if (!TE->f76) {
        if (!text_entry_compose_text[0]) {
            if (!keep)
                text_entry_insert_active_char();
        } else {
            text_entry_start_conversion();
        }
    } else {
        text_entry_dispatch_refresh_slot(text_entry_conversion_text, text_entry_edit_text);
    }
}

void text_entry_key_dakuten_or_char(void)
{
    if (TE->f76 == 0) {
        if (text_entry_is_romaji_mode())
            text_entry_apply_dakuten();
        else
            text_entry_insert_active_char();
    }
}

void text_entry_key_handakuten_or_char(void)
{
    if (TE->f76 == 0) {
        if (text_entry_is_romaji_mode())
            text_entry_apply_handakuten();
        else
            text_entry_insert_active_char();
    }
}

void text_entry_key_toggle_kana(void)
{
    int mode;

    if (TE->f74 & 3)
        return;
    if (!text_entry_is_kana_mode()) {
        text_entry_toggle_kana_mode();
        mode = 0;
    } else {
        if (text_entry_compose_text[0])
            text_entry_commit_compose();
        text_entry_toggle_kana_mode();
        mode = 3;
    }
    text_entry_set_charset_mode(mode);
    text_entry_release_sprites();
    menu_mode_selection_sprites_spawn();
}

void text_entry_key_toggle_width(void)
{
    int mode = text_entry_get_charset_mode();

    if (!text_entry_is_kana_mode()) {
        if (!text_entry_shift_modifier_held())
            return;
        if (mode == 3)
            text_entry_set_charset_mode(2);
        else
            text_entry_set_charset_mode(3);
    } else if (!text_entry_shift_modifier_held()) {
        if (mode > 1)
            return;
        text_entry_set_charset_mode(3);
    } else {
        if (mode == 3)
            text_entry_set_charset_mode(2);
        else
            text_entry_set_charset_mode(3);
    }
    text_entry_release_sprites();
    menu_mode_selection_sprites_spawn();
}

void text_entry_key_cycle_mode_fwd(void)
{
    switch (text_entry_get_charset_mode()) {
    case 0:
        text_entry_set_charset_mode(1);
        break;
    case 1:
        if (!text_entry_is_romaji_mode()) {
            text_entry_set_charset_mode(0);
            text_entry_toggle_romaji_mode();
        } else {
            text_entry_set_charset_mode(2);
        }
        break;
    case 2:
        if (TE->f74 & 28)
            return;
        text_entry_set_charset_mode(3);
        break;
    case 3:
        if (!text_entry_is_kana_mode()) {
            text_entry_set_charset_mode(2);
        } else {
            text_entry_set_charset_mode(0);
            text_entry_disable_romaji_mode();
        }
        break;
    }
    text_entry_release_sprites();
    menu_mode_selection_sprites_spawn();
}

void text_entry_key_cycle_mode_rev(void)
{
    switch (text_entry_get_charset_mode()) {
    case 0:
        if (text_entry_is_romaji_mode()) {
            text_entry_set_charset_mode(1);
            text_entry_toggle_romaji_mode();
        } else {
            text_entry_set_charset_mode(3);
        }
        break;
    case 1:
        text_entry_set_charset_mode(0);
        break;
    case 2:
        if (TE->f74 & 28)
            return;
        if (!text_entry_is_kana_mode()) {
            text_entry_set_charset_mode(3);
        } else {
            text_entry_set_charset_mode(1);
            text_entry_enable_romaji_mode();
        }
        break;
    case 3:
        text_entry_set_charset_mode(2);
        break;
    }
    text_entry_release_sprites();
    menu_mode_selection_sprites_spawn();
}

void text_entry_cursor_move_home(void)
{
    if (TE->f76 != 0)
        return;
    if (text_entry_compose_text[0] != 0)
        return;
    if (TE->len == 0)
        return;
    TE->len = 0;
    TE->f78 = 0;
}

void text_entry_delete_or_truncate(void)
{
    if (TE->f76 != 0)
        return;
    if (!text_entry_alt_modifier_held()) {
        text_entry_delete_forward();
    } else if (text_entry_compose_text[0]) {
        text_entry_truncate_at_cursor(text_entry_compose_text, TE->f77);
    } else {
        text_entry_truncate_at_cursor(text_entry_text, TE->len);
    }
}

void text_entry_cursor_move_end(void)
{
    int len;

    if (TE->f76 != 0)
        return;
    if (text_entry_compose_text[0] != 0)
        return;
    len = strlen(text_entry_text);
    if (TE->len != len) {
        TE->len = len;
        TE->f78 = 0;
    }
}

void text_entry_cursor_move_right(void)
{
    if (!TE->f76) {
        if (text_entry_compose_text[0] != 0) {
            if (TE->f77 < strlen(text_entry_compose_text)) {
                if (!text_entry_alt_modifier_held())
                    TE->f77 += 2;
                else
                    TE->f77 = strlen(text_entry_compose_text);
                TE->f78 = 0;
            }
        } else if (TE->len < strlen(text_entry_text)) {
            if (!text_entry_alt_modifier_held())
                TE->len += text_entry_char_width_at((unsigned char *)text_entry_text, TE->len);
            else
                TE->len = strlen(text_entry_text);
            TE->f78 = 0;
        }
        menu_mode_cursor_sprite_release();
    } else {
        text_entry_overlay_move_forward(text_entry_conversion_text, text_entry_edit_text);
        text_entry_overlay_select_mode_two(text_entry_conversion_text, text_entry_edit_text);
        text_entry_dispatch_refresh_slot(text_entry_conversion_text, text_entry_edit_text);
    }
}

void text_entry_cursor_move_left(void)
{
    if (TE->f76 == 0) {
        if (text_entry_compose_text[0] != 0) {
            if (TE->f77 != 0) {
                if (!text_entry_alt_modifier_held())
                    TE->f77 -= 2;
                else
                    TE->f77 = 0;
                TE->f78 = 0;
            }
        } else if (TE->len != 0) {
            if (!text_entry_alt_modifier_held())
                TE->len -= text_entry_prev_char_width((unsigned char *)text_entry_text, TE->len);
            else
                TE->len = 0;
            TE->f78 = 0;
        }
        menu_mode_cursor_sprite_release();
    } else {
        text_entry_overlay_move_backward(text_entry_conversion_text, text_entry_edit_text);
        text_entry_overlay_select_mode_two(text_entry_conversion_text, text_entry_edit_text);
        text_entry_dispatch_refresh_slot(text_entry_conversion_text, text_entry_edit_text);
    }
}

void text_entry_conversion_next(void)
{
    if (TE->f76)
        text_entry_dispatch_refresh_slot(text_entry_conversion_text, text_entry_edit_text);
}

void text_entry_conversion_prev(void)
{
    if (TE->f76)
        text_entry_dispatch_pending_slot(text_entry_conversion_text, text_entry_edit_text);
}

void text_entry_key_kana_submode(void)
{
    if (!text_entry_is_kana_mode())
        return;
    if (text_entry_ctrl_modifier_held())
        text_entry_toggle_romaji_mode();
    else if (text_entry_shift_modifier_held() && text_entry_get_charset_mode() != 1)
        text_entry_set_charset_mode(1);
    else if (text_entry_get_charset_mode())
        text_entry_set_charset_mode(0);
    text_entry_release_sprites();
    menu_mode_selection_sprites_spawn();
}

void text_entry_key_convert_or_next(void)
{
    if (TE->f76 == 0) {
        if (text_entry_compose_text[0] != 0)
            text_entry_start_conversion();
    } else {
        text_entry_dispatch_refresh_slot(text_entry_conversion_text, text_entry_edit_text);
    }
}

void text_entry_key_commit_or_reconvert(void)
{
    if (!text_entry_is_kana_mode())
        return;
    if (text_entry_compose_text[0] == 0)
        return;
    if (TE->f76 == 0) {
        text_entry_commit_compose();
    } else if (!text_entry_get_charset_mode()) {
        text_entry_overlay_select_mode_one(text_entry_conversion_text, text_entry_edit_text);
    } else {
        text_entry_expand_latin_fullwidth(text_entry_compose_text,
                                          (unsigned char *)text_entry_compose_fullwidth);
        text_entry_dispatch_compose_slot(text_entry_compose_fullwidth, text_entry_conversion_text,
                                         text_entry_edit_text);
    }
}

void text_entry_render_text_line(void)
{
    char buf[32];
    int delta;
    int start;
    int col;
    int n;
    int i;

    font_text_set_scale_xy(1.0f, 1.0f);
    if (!TE->f76)
        delta = TE->len + TE->f77 - TE->scroll;
    else
        delta = TE->len - TE->scroll;
    if (delta < 2) {
        TE->scroll += delta - 6;
        if (TE->scroll < 0)
            TE->scroll = 0;
    } else if (delta > 28) {
        TE->scroll += delta - 24;
    }
    if (strlen(text_entry_text) > TE->scroll) {
        if (TE->scroll > 0 &&
            text_entry_char_width_at((unsigned char *)text_entry_text, TE->scroll) < 0)
            TE->scroll--;
        strncpy(buf, text_entry_text + TE->scroll, 30);
        buf[30] = 0;
        if ((TE->flags & ~128) == 2) {
            n = strlen(buf);
            for (i = 0; i < n; i++)
                buf[i] = '*';
        }
        if (TE->flags & 128)
            font_text_set_palette(7);
        else
            font_text_set_palette(16);
        if (strlen(buf) == 30 && text_entry_char_width_at((unsigned char *)buf, 29) == 2)
            buf[29] = 0;
        font_text_queue_append_string(TE->x, TE->y, 630.2f, buf);
    }
    TE->f78++;
    if (text_entry_compose_text[0] == 0)
        goto skip_compose;
    {
        if (TE->len - TE->scroll < 0) {
            col = 0;
            start = TE->scroll - TE->len;
        } else {
            start = 0;
            col = TE->len - TE->scroll;
        }
        if (TE->f76 == 0) {
            strncpy(buf, text_entry_compose_text + start, 30 - col);
            buf[30 - col] = 0;
            text_entry_expand_latin_fullwidth(buf, (unsigned char *)buf);
            font_text_set_palette(17);
            font_text_queue_append_string(TE->x + col * 12, TE->y, 630.1f, buf);
        } else {
            if (strlen(text_entry_conversion_text) > start) {
                strncpy(buf, text_entry_conversion_text + start, 30 - col);
                buf[30 - col] = 0;
                font_text_set_palette(18);
                font_text_queue_append_string(TE->x + col * 12, TE->y, 630.1f, buf);
                col += strlen(buf);
            }
            if (col < 30) {
                strncpy(buf, text_entry_edit_text, 30 - col);
                buf[30 - col] = 0;
                font_text_set_palette(17);
                font_text_queue_append_string(TE->x + col * 12, TE->y, 630.1f, buf);
            }
        }
    }
skip_compose:
    if (!TE->f76 && !(TE->f78 & 32)) {
        if (TE->flags & 128)
            font_text_set_palette(7);
        else
            font_text_set_palette(0);
        font_text_set_scale_xy(0.2f, 1.0f);
        font_text_queue_append_string(TE->x + (TE->len + TE->f77 - TE->scroll) * 12, TE->y, 630.0f,
                                      text_entry_cursor_glyph);
        font_text_set_scale_xy(1.0f, 1.0f);
    }
}

void text_entry_spawn_vkey_sprites(void)
{
    CanonEffect *sprite;
    int index;

    sprite = menu_sprite_spawn_with_callback(text_entry_get_charset_mode(),
                                             text_entry_release_closing_sprite);
    sprite->menu = TE;
    TE->selection = sprite;
    sprite = menu_sprite_spawn_with_callback(53, text_entry_release_closing_sprite);
    sprite->menu = TE;
    index = !text_entry_is_kana_mode() ? 71 : 4;
    sprite->position.x = text_entry_key_positions[index].x;
    sprite->position.y = text_entry_key_positions[index].y;
    TE->mode = sprite;
    sprite = menu_sprite_spawn_with_callback(53, text_entry_release_closing_sprite);
    sprite->menu = TE;
    index = text_entry_get_charset_mode();
    sprite->position.x = text_entry_key_positions[index].x;
    sprite->position.y = text_entry_key_positions[index].y;
    sprite->flags |= 16;
    sprite->scale.x = 1.0f + 1.0f;
    sprite->scale.y = sprite->scale.z = 1.0f;
    TE->mode_detail = sprite;
    sprite = menu_sprite_spawn_with_callback(4, text_entry_tick_cursor_pulse);
    sprite->menu = TE;
    sprite->position.x = text_entry_key_positions[TE->f79].x;
    sprite->position.y = text_entry_key_positions[TE->f79].y;
    sprite->flags |= 16;
    sprite->scale.y = sprite->scale.z = 1.0f;
    switch (TE->f79) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 38:
        sprite->scale.x = 1.0f + 1.0f;
        break;
    case 72:
        sprite->scale.x = 3.0f;
        break;
    case 69:
    case 70:
    case 73:
        sprite->scale.x = 4.0f;
        break;
    default:
        sprite->scale.x = 1.0f;
        break;
    }
    TE->selection_shadow = sprite;
    TE->f73 = 1;
}

void menu_mode_selection_sprites_release(void)
{
    menu_sprite_release(TE->selection);
    menu_sprite_release(TE->selection_shadow);
    menu_sprite_release(TE->mode);
    menu_sprite_release(TE->mode_detail);
    TE->f73 = 0;
}

void menu_mode_cursor_sprite_spawn(void)
{
    CanonEffect *sprite = menu_sprite_spawn_with_callback(53, text_entry_release_closing_sprite);

    sprite->menu = TE;
    sprite->position.x = menu_mode_cursor_position[0];
    sprite->position.y = menu_mode_cursor_position[1];
    sprite->flags |= 16;
    sprite->scale.x = 1.0f + 1.0f;
    sprite->scale.y = sprite->scale.z = 1.0f;
    TE->cursor = sprite;
    TE->cursor_active = 1;
}

void menu_mode_cursor_sprite_release(void)
{
    TextEntry *state = TE;

    if (state->cursor_active)
        menu_sprite_release(state->cursor);
    TE->cursor_active = 0;
}

void menu_mode_selection_sprites_spawn(void)
{
    CanonEffect *sprite;
    int mode;

    {
        struct {
            int id;
        } tag;
        tag.id = !text_entry_is_kana_mode() ? 44 : 45;
        sprite = menu_sprite_spawn_with_callback(tag.id, text_entry_release_closing_sprite);
    }
    sprite->menu = TE;
    TE->mode = sprite;

    mode = text_entry_get_charset_mode();
    sprite = menu_sprite_spawn_with_callback(mode + 46, text_entry_release_closing_sprite);
    sprite->menu = TE;
    TE->mode_detail = sprite;

    if (mode <= 1) {
        struct {
            int id;
        } tag;
        tag.id = !text_entry_is_romaji_mode() ? 50 : 51;
        sprite = menu_sprite_spawn_with_callback(tag.id, text_entry_release_closing_sprite);
        sprite->menu = TE;
        TE->cursor = sprite;
    } else {
        TE->cursor = 0;
    }
    sprite = menu_sprite_spawn_with_callback(52, text_entry_release_closing_sprite);
    sprite->menu = TE;
    TE->back = sprite;
}

void text_entry_release_sprites(void)
{
    menu_sprite_release(TE->mode);
    menu_sprite_release(TE->mode_detail);
    if (TE->cursor)
        menu_sprite_release(TE->cursor);
    menu_sprite_release(TE->back);
}

void text_entry_release_closing_sprite(CanonEffect *sprite)
{
    if (TE->closing)
        menu_sprite_release(sprite);
}

void text_entry_update_cursor_position(CanonEffect *sprite)
{
    sprite->position.x = (float)(TE->x + -140);
    sprite->position.y = (float)(-TE->y + 228);
    if (TE->closing)
        menu_sprite_release(sprite);
}

void text_entry_tick_cursor_pulse(CanonEffect *sprite)
{
    switch (sprite->phase) {
    case 0:
        ++sprite->phase;
        sprite->timer = 0;
        break;
    case 1:
        ++sprite->timer;
        break;
    }
    sprite->flags |= 0x400;
    sprite->color.alpha = 0.5f + 0.5f * math_sin_angle16(sprite->timer << 11);
    if (TE->closing)
        menu_sprite_release(sprite);
}

int text_entry_dispatch_init_slot(void)
{
    int (*callback)(void) = extended_ram_region_base.asklibs_entry_00;
    return callback();
}

int text_entry_dispatch_compose_slot(char *src, char *left, char *right)
{
    int (*callback)(char *, char *, char *) = asklibs_entry_18;
    return callback(src, left, right);
}

int text_entry_dispatch_pending_slot(char *left, char *right)
{
    int (*callback)(char *, char *) = asklibs_entry_1c;
    return callback(left, right);
}

int text_entry_dispatch_refresh_slot(char *left, char *right)
{
    int (*callback)(char *, char *) = asklibs_entry_20;
    return callback(left, right);
}

int text_entry_dispatch_finalize_slot(char *src)
{
    int (*callback)(char *) = asklibs_entry_2c;
    return callback(src);
}

int text_entry_overlay_move_forward(char *left, char *right)
{
    int (*dispatch)(char *, char *) = asklibs_entry_48;
    return dispatch(left, right);
}

int text_entry_overlay_move_backward(char *left, char *right)
{
    int (*dispatch)(char *, char *) = asklibs_entry_4c;
    return dispatch(left, right);
}

int text_entry_overlay_select_mode_two(char *left, char *right)
{
    int (*dispatch)(char *, char *) = asklibs_entry_58;
    return dispatch(left, right);
}

int text_entry_overlay_select_mode_one(char *left, char *right)
{
    int (*dispatch)(char *, char *) = asklibs_entry_5c;
    return dispatch(left, right);
}

void text_entry_spawn_notice_overlay(void)
{
    CanonEffect *obj;
    menu_dialog_close_request = -1;
    menu_dialog_open = 1;
    obj = menu_sprite_spawn_with_callback(8, text_entry_tick_notice_overlay);
    obj->variant_3 = 0;
}

void ufExitSystem(void)
{
    menu_dialog_close_request = 0;
}

void text_entry_tick_notice_overlay(CanonEffect *obj)
{
    switch (obj->phase) {
    case 0:
        ++obj->phase;
        obj->position.z = 2.0f;
        obj->flags |= 16;
        obj->scale.x = obj->scale.y = 0.02f;
        obj->scale.z = 1.0f;
        obj->flags |= 1024;
        obj->color.alpha = 0.9f;
        obj->timer = 16;
        /* fall through */
    case 1:
        --obj->timer;
        obj->scale.x = math_cos_angle16(obj->timer * 1024);
        if (obj->timer)
            break;
        ++obj->phase;
        obj->timer = 16;
        /* fall through */
    case 2:
        --obj->timer;
        obj->scale.y = math_cos_angle16(obj->timer * 1024);
        if (obj->timer)
            break;
        ++obj->phase;
        obj->flags &= 0xffef;
        /* fall through */
    case 3:
        if (menu_dialog_close_request == obj->variant_3) {
            obj->phase = 4;
            obj->subphase = 0;
        }
        ++obj->timer;
        obj->color.alpha = 0.9f + 0.05f * math_sin_angle16(obj->timer * 1024);
        text_entry_draw_wrapped_notice(net_lobby_notice_text);
        break;
    case 4:
        switch (obj->subphase) {
        case 0:
            ++obj->subphase;
            obj->flags &= 0xfbff;
            obj->flags |= 16;
            obj->scale.y = 1.0f;
            obj->scale.x = 1.0f;
            obj->timer = 12;
            /* fall through */
        case 1:
            --obj->timer;
            obj->scale.x = 1.0f + 0.7f * math_cos_angle16(obj->timer * 1365);
            obj->scale.y = 1.0f - math_cos_angle16(obj->timer * 1365);
            if (!obj->timer) {
                obj->visible = 0;
                ++obj->subphase;
                if (menu_dialog_close_request != -1)
                    menu_dialog_open = 0;
                menu_sprite_release(obj);
            }
            break;
        }
        break;
    }
}

int text_entry_leading_prohibited_bytes(const char *text, int length)
{
    char suffix[3];
    switch (text_entry_char_width_at((unsigned char *)text, length)) {
    case 1:
        suffix[0] = text[length];
        suffix[1] = 0;
        break;
    case 2:
        suffix[0] = text[length];
        suffix[1] = text[length + 1];
        suffix[2] = 0;
        break;
    default:
        return 0;
    }
    if (strstr(text_entry_leading_prohibited_chars, suffix))
        return strlen(suffix);
    return 0;
}

int text_entry_trailing_prohibited_bytes(const char *text, int length)
{
    char suffix[3];
    switch (text_entry_prev_char_width((unsigned char *)text, length)) {
    case 1:
        suffix[0] = *(text + length - 1);
        suffix[1] = 0;
        break;
    case 2:
        suffix[0] = *(text + length - 2);
        suffix[1] = *(text + length - 1);
        suffix[2] = 0;
        break;
    default:
        return 0;
    }
    if (strstr(text_entry_trailing_prohibited_chars, suffix))
        return strlen(suffix);
    return 0;
}

void text_entry_draw_wrapped_notice(char *text)
{
    char *buffer = text_entry_notice_wrap_buffer;
    int remaining = strlen(text), lines = remaining / 32 + 1;
    int y = 228 - (lines - 1) * 18, offset = 0, i, count, x;
    for (i = 0; i < lines; i++) {
        if (remaining > 32) {
            count = 32;
            if (text_entry_char_width_at((unsigned char *)text + offset, 32) < 0)
                ++count;
            if (count != remaining) {
                count -= text_entry_trailing_prohibited_bytes(text + offset, count);
                count += text_entry_leading_prohibited_bytes(text + offset, count);
            }
        } else
            count = remaining;
        strncpy(buffer, text + offset, count);
        buffer[count] = 0;
        x = (640 - count * 12) / 2;
        font_text_set_palette(7);
        font_text_queue_append_string((float)x, (float)y, 3.0f, buffer);
        remaining -= count;
        offset += count;
        y += 36;
    }
}

void lobby_message_overlay_spawn(void)
{
    CanonEffect *obj = menu_sprite_spawn_with_callback(8, lobby_message_overlay_tick);
    obj->visible = 0;
    lobby_message_overlay_active = 1;
}

void lobby_message_overlay_close(void)
{
    lobby_message_overlay_active = 0;
}

void lobby_message_overlay_tick(CanonEffect *obj)
{
    switch (obj->phase) {
    case 0:
        if (!lobby_message_overlay_active) {
            menu_dialog_open = 0;
            menu_sprite_release(obj);
        }
        if (net_lobby_message_text[0] == 0)
            break;
        ++obj->phase;
        strcpy(lobby_message_overlay_text, net_lobby_message_text);
        net_lobby_message_text[0] = 0;
        /* fall through */
    case 1:
        if (menu_dialog_open != 0)
            break;
        ++obj->phase;
        obj->visible = 1;
        menu_dialog_close_request = -1;
        menu_dialog_open = 1;
        /* fall through */
    case 2:
        ++obj->phase;
        obj->position.z = 2.0f;
        obj->flags |= 16;
        obj->scale.x = obj->scale.y = 0.02f;
        obj->scale.z = 1.0f;
        obj->flags |= 1024;
        obj->color.alpha = 0.9f;
        obj->timer = 16;
        /* fall through */
    case 3:
        --obj->timer;
        obj->scale.x = math_cos_angle16(obj->timer * 1024);
        if (obj->timer)
            break;
        ++obj->phase;
        obj->timer = 16;
        /* fall through */
    case 4:
        --obj->timer;
        obj->scale.y = math_cos_angle16(obj->timer * 1024);
        if (obj->timer)
            break;
        ++obj->phase;
        obj->flags &= 0xffef;
        obj->timer2 = 300;
        /* fall through */
    case 5:
        if (!lobby_message_overlay_active) {
            obj->phase = 6;
            obj->subphase = 0;
        }
        ++obj->timer;
        obj->color.alpha = 0.9f + 0.05f * math_sin_angle16(obj->timer * 1024);
        text_entry_draw_wrapped_notice(lobby_message_overlay_text);
        break;
    case 6:
        switch (obj->subphase) {
        case 0:
            ++obj->subphase;
            obj->flags &= 0xfbff;
            obj->flags |= 16;
            obj->scale.y = 1.0f;
            obj->scale.x = 1.0f;
            obj->timer = 12;
            /* fall through */
        case 1:
            --obj->timer;
            obj->scale.x = 1.0f + 0.7f * math_cos_angle16(obj->timer * 1365);
            obj->scale.y = 1.0f - math_cos_angle16(obj->timer * 1365);
            if (!obj->timer) {
                obj->phase = 0;
                obj->visible = 0;
                menu_dialog_open = 0;
            }
            break;
        }
        break;
    }
}

void play_time_overlay_spawn(void)
{
    CanonEffect *obj = menu_sprite_spawn_with_callback(43, play_time_overlay_tick);
    obj->phase = 0;
    obj->subphase = 0;
    obj->visible = 0;
    obj->flags |= 1024;
    play_time_overlay_active = 1;
}

void play_time_overlay_close(void)
{
    play_time_overlay_active = 0;
}

void play_time_overlay_draw(float alpha)
{
    char text[32];
    char *s;
    register int frames;
    int hours, minutes, seconds;
    hours = play_time_frames / 216000;
    frames = play_time_frames;
    if (hours > 9999)
        hours = 9999;
    frames = frames % 216000;
    minutes = frames / 3600;
    frames %= 3600;
    seconds = frames / 60;
    runtime_sprintf(s = text, play_time_overlay_format, hours, minutes, seconds);
    font_text_set_palette(7);
    font_text_set_alpha(alpha);
    font_text_queue_append_string(54.0f, 434.0f, 637.2f, s);
    font_text_set_alpha(1.0f);
}

void play_time_overlay_tick(CanonEffect *obj)
{
    switch (obj->phase) {
    case 0:
        switch (obj->subphase) {
        case 0:
            ++obj->subphase;
            obj->timer = 120;
            break;
        case 1:
            if (!menu_choice_panel_active) {
                if (--obj->timer == 0)
                    obj->phase = 1;
                else if (!player_pad_inputs[0].held)
                    break;
            }
            obj->subphase = 0;
            break;
        }
        break;
    case 1:
        switch (obj->subphase) {
        case 0:
            ++obj->subphase;
            obj->timer = 16;
            obj->visible = 1;
            /* fall through */
        case 1:
            if (--obj->timer == 0)
                ++obj->subphase;
            obj->color.alpha = 1.0f - obj->timer * 0.0625f;
            play_time_overlay_draw(obj->color.alpha);
            break;
        case 2:
            if (player_pad_inputs[0].held != 0) {
                obj->phase = 2;
                obj->subphase = 0;
            }
            play_time_overlay_draw(1.0f);
            break;
        }
        break;
    case 2:
        switch (obj->subphase) {
        case 0:
            ++obj->subphase;
            obj->timer = 16;
            /* fall through */
        case 1:
            if (--obj->timer == 0)
                ++obj->subphase;
            obj->color.alpha = obj->timer * 0.0625f;
            play_time_overlay_draw(obj->color.alpha);
            break;
        case 2:
            obj->phase = 0;
            obj->subphase = 0;
            obj->visible = 0;
            break;
        }
        break;
    }
    if (!play_time_overlay_active)
        menu_sprite_release(obj);
}

void texture_debug_state_reset(void)
{
    memset(&texture_debug_state, 0, 16);
}

void texture_debug_overlay_draw(void)
{
    DebugVertex *v = texture_debug_overlay_vertices;
    int i;
    if (!menu_buttons_held(4))
        return;
    if (menu_buttons_pressed(0x1000))
        texture_debug_state.minor += 100;
    if (menu_buttons_pressed(0x2000))
        texture_debug_state.minor -= 100;
    if (menu_buttons_pressed(0x400))
        texture_debug_state.minor += 1;
    if (menu_buttons_pressed(0x800))
        texture_debug_state.minor -= 1;
    for (i = 0; i < 4; i++, v++)
        v->color = texture_debug_overlay_colors[texture_debug_state.color];
    for (i = 0; i < texture_debug_state.delay; i++)
        ;
    debug_text_set_char_size(16, 16);
    debug_text_set_list_type(1);
    debug_text_set_cursor(1, 0);
    debug_text_printf(texture_debug_free_format, texture_free_memory_max_block(),
                      texture_free_memory_total());
    debug_text_set_cursor(1, 1);
    debug_text_printf(texture_debug_index_format,
                      texture_debug_state.major * 100 + texture_debug_state.minor);
    debug_text_set_char_size(8, 8);
    debug_text_set_list_type(0);
    render_submit_textured_strip_b(4, texture_debug_overlay_strip,
                                   texture_debug_state.major * 100 + texture_debug_state.minor);
    render_submit_untextured_strip_a(4, texture_debug_overlay_vertices);
}

void test_text_screen_tick(void)
{
    unsigned char *step;
    switch (*(step = &net_menu_timers.step)) {
    case 0:
        ++*step;
        game_reset_flags_and_state();
        resource_scene_bank_dispatch(32);
        stage_light_fog_apply_scene_mode(3, 0);
        screen_render_state.color[0] = 0xff000040;
        screen_render_state.color[1] = 0xff000040;
        screen_render_state.color[2] = 0xff000080;
        strcpy(test_text_buffer, test_text_initial_string);
        /* fall through */
    case 1:
        if (!text_entry_confirm_pressed())
            break;
        ++net_menu_timers.step;
        net_menu_timers.timer = 0;
        text_entry_session_open(0, 0, test_text_buffer, 127, test_text_entry_mode);
        /* fall through */
    case 2:
        if (!text_entry_session_tick())
            break;
        ++net_menu_timers.step;
        net_menu_timers.timer = 30;
        break;
    case 3:
        if (--net_menu_timers.timer == 0) {
            net_menu_timers.step = 1;
            test_text_entry_mode &= ~0x80;
            test_text_entry_mode++;
            test_text_entry_mode %= 7;
            if (test_text_entry_mode == 2)
                test_text_entry_mode |= 128;
        }
        break;
    }
    font_text_set_palette(7);
    font_text_queue_append_string(24.0f, 72.0f, test_text_line_width, test_text_buffer);
    font_text_set_palette(7);
    font_text_queue_append_string(24.0f, 96.0f, test_text_line_width, text_entry_conversion_text);
    font_text_set_palette(7);
    font_text_queue_append_string(24.0f, 120.0f, test_text_line_width, text_entry_edit_text);
    debug_text_set_cursor(3, 10);
    debug_text_printf(test_text_screen_title);
}
