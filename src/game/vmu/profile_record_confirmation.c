/* @unit 0c0214e0-0c021828 @fill 00 -extra=a=400 */
typedef unsigned char u8;
typedef unsigned short u16;
extern signed char profile_record_confirm_step;
extern short profile_record_confirm_timer;
extern const char profile_record_seconds_format[];

extern short net_lobby_wait_frames;
extern short profile_state_0c30540e;
extern char save_profile_entries[];
extern char net_peer_id;
extern char net_peer_name;
extern signed char net_lobby_room_cursor;
extern signed char net_local_player_index;
extern signed char profile_step_idx_0c309860;
extern signed char profile_flag_0c30efa5;

extern short menu_buttons_pressed(int mask);
extern int runtime_slow_strcmp1(const char *left, const char *right);
extern void menu_dialog_open_with_cursor(int id, void *value);
extern void font_text_set_palette(int value);
extern int runtime_sprintf(char *dst, const char *format, ...);
extern void font_ascii_to_sjis_string(const char *source, char *destination);
extern void font_text_queue_append_string(float x, float y, const char *text, float scale);
extern void audio_play_player_sound(int player, int sound);
extern int menu_adjust_value_with_sound(unsigned char *value, unsigned char a, unsigned char b);
extern void menu_dialog_request_close(int id);
extern void menu_dialog_open_message(int id);

extern void adxt_ramp_current_to_preset_zero(int id, int value);
extern void screen_fade_out_start(int a, int b, int c);

void profile_record_confirm_tick(void)
{
    int i;
    short ticks;
    char *slot;
    char *destination;
    const char *source;
    char *text_ptr;
    char *converted_ptr;
    union {
        struct {
            char text[8], converted[8];
        } buffers;
        long align;
    } storage;
    switch (profile_record_confirm_step) {
    case 0:
        profile_record_confirm_step += 1;
        {
            unsigned short index;
            const char *name = &net_peer_id;
            for (index = 0; index < 50; ++index) {
                if (!_builtin_strcmp(&save_profile_entries[index * 26], name))
                    profile_record_confirm_step = 9;
            }
        }
        break;
    case 1:
        profile_record_confirm_step += 1;
        menu_dialog_open_with_cursor(32, (void *)(&net_lobby_room_cursor));
        net_lobby_wait_frames = 34;
        profile_state_0c30540e = 0;
    case 2:
        if (--net_lobby_wait_frames != 0)
            break;
        profile_record_confirm_step += 1;
        break;
    case 3:
        (void)&converted_ptr;
        ticks = profile_record_confirm_timer;
        if (ticks < 0)
            ticks = 0;
        font_text_set_palette(3);
        runtime_sprintf(text_ptr = storage.buffers.text, profile_record_seconds_format,
                        (u16)(ticks / 60));
        font_ascii_to_sjis_string(text_ptr, converted_ptr = storage.buffers.converted);
        font_text_queue_append_string(296.0f, 368.0f, converted_ptr, 2.0f);
        if (menu_buttons_pressed(0x101)) {
            if (!net_lobby_room_cursor)
                profile_state_0c30540e = 1;
            else
                profile_state_0c30540e = 2;
            profile_record_confirm_step += 1;
            net_lobby_wait_frames = 16;
            audio_play_player_sound(net_local_player_index * 2, 3);
        } else {
            if (menu_buttons_pressed(64) || ((--profile_record_confirm_timer) == 0)) {
                profile_state_0c30540e = 2;
                profile_record_confirm_step += 1;
                net_lobby_wait_frames = 2;
                net_lobby_room_cursor = 1;
                audio_play_player_sound(net_local_player_index * 2, 4);
            } else {
                menu_adjust_value_with_sound((unsigned char *)(&net_lobby_room_cursor), 1, 2);
            }
        }
        break;
    case 4:
        if ((--net_lobby_wait_frames) != 0)
            break;
        profile_record_confirm_step += 1;
        net_lobby_wait_frames = 14;
        menu_dialog_request_close(32);
    case 5:
        if (--net_lobby_wait_frames != 0)
            break;
        if (profile_state_0c30540e == 1)
            profile_record_confirm_step = 6;
        else {
            profile_record_confirm_step = 7;
            net_lobby_wait_frames = 34;
            menu_dialog_open_message(66);
        }
        break;
    case 6:
        profile_record_confirm_step = 7;
        net_lobby_wait_frames = 34;
        {
            typedef struct {
                char name[8], details[18];
            } ProfileRecord;
            unsigned short j;
            ProfileRecord *table = (ProfileRecord *)save_profile_entries;
            for (j = 0; j < 50; ++j) {
                if (!table[j].name[0]) {
                    char *first = table[j].name;
                    if (0U)
                        first = (char *)&net_peer_name;
                    _builtin_strcpy(first, &net_peer_id);
                    _builtin_strcpy(table[j].details, &net_peer_name);
                    goto found;
                }
            }
            profile_state_0c30540e = 3;
            menu_dialog_open_message(22);
            break;
        found:
            menu_dialog_open_message(21);
        }
        break;
    case 7:
        if (0U)
            (void)net_lobby_wait_frames;
        if (--net_lobby_wait_frames != 0)
            break;
        profile_record_confirm_step += 1;
        net_lobby_wait_frames = 300;
        break;
    case 8:
        if (--net_lobby_wait_frames > 240)
            break;
        if (!net_lobby_wait_frames)
            profile_record_confirm_step = 9;
        if (menu_buttons_pressed(0x141)) {
            profile_record_confirm_step = 9;
            audio_play_player_sound(net_local_player_index * 2, 3);
        }
        break;
    case 9:
        if (0U) {
            menu_buttons_pressed(64);
            menu_buttons_pressed(64);
        }
        break;
    }
}

void profile_record_confirm_advance(void)
{
    long t1;
    profile_record_confirm_tick();
    if ((t1 = profile_record_confirm_step) == 9) {
        profile_step_idx_0c309860++;
        net_lobby_wait_frames = 0x20;
        adxt_ramp_current_to_preset_zero(0x1E, 0x0);
        profile_flag_0c30efa5 = 0;
        screen_fade_out_start(0, 0, 20);
    }
}
