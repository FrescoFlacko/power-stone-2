/* @unit 0c014930-0c01599c @fill 00 -extra=a=400 */
#include "ps2_types.h"
#include "ps2_text.h"
#define PHASE name_entry_phase
#define STATE name_entry_state
#define CHOICE name_entry_choice
#define KEY_CODE keyboard_last_key
#define ROW name_entry_row
#define SCROLL name_entry_scroll
#define TIMER name_entry_timer
#define SELECT name_entry_select

typedef struct NameSprite {
    char pad0[40];
    float x, y;
    char pad48[16];
    float scale, scale_x, scale_y;
    char pad76[92];
    signed char visible;
    char pad169[3];
    unsigned short flags;
} NameSprite;

extern signed char name_entry_phase, name_entry_state, name_entry_choice, name_entry_row,
    name_entry_scroll;
extern signed char name_entry_select;
extern int name_entry_timer;
extern unsigned char keyboard_last_key;
extern void game_reset_flags_and_state(void);
extern char net_entered_peer_id[];
extern signed char name_entry_peer_id_valid;
extern int data_0c5426ec[];
extern signed char net_lobby_step;
extern short menu_choice_panel_result;
extern signed char net_lobby_phase, network_profile_reply_result, net_profile_rank;
extern short net_profile_matches, net_profile_wins;
extern signed char net_lobby_challenge_accept;
extern NameEntryRecord name_entry_records[50];
extern char save_profile_entries[];
extern int strlen(const char *);
extern char *strcpy(char *, const char *);
extern void *memcpy(void *, const void *, unsigned int);
extern short menu_input_confirm_requested(void), menu_input_cancel_requested(void),
    menu_buttons_pressed(int);
extern int text_entry_confirm_pressed(void), text_entry_session_tick(void);
extern void audio_play_player_sound(int, int);
extern void text_entry_session_open(int, int, char *, int, int);
extern char net_profile_comment[];
extern void menu_dialog_open_message(int);
extern void menu_dialog_request_close(int);
extern void network_profile_send_details(void);
extern void name_entry_row_highlight_tick(char *);
extern void menu_dialog_open_owner_cursor(int, signed char *, char *);
extern int menu_adjust_value_with_sound(signed char *, int, int);
extern void save_profile_pack_buffer(void);
extern void vmu_save_flow_reset_state(void);
extern int vmu_save_flow_reload_update(void);
extern void menu_lobby_exit_state_reset(void);
extern int menu_lobby_exit_handshake_tick(void);
extern void net_boot_request_exit(void);
extern void (*name_entry_page_handlers[])(void);
extern void menu_sprite_noop_callback(void);
extern void menu_name_record_cursor_update(char *);
extern char *menu_sprite_spawn_with_callback(short, void (*)(char *));
extern void menu_spawn_diagonal_sprites(void);
extern void play_time_overlay_spawn(void);
extern void screen_fade_in_start(int, int, int);
extern void screen_fade_out_start(int, int, int);
extern void network_profile_finish_exchange(void);
int name_entry_network_result();
int match_stats_exceed_limits(void);

void menu_currency_primary_marker_update(NameSprite *sprite)
{
    sprite->flags |= 16;
    sprite->x = 130.0f;
    sprite->y = -25.0f;
    sprite->scale = 1.2f;
    sprite->scale_x = 1.0f;
    sprite->scale_y = 1.0f;
    sprite->visible = data_0c5426ec[0] != 1 ? 1 : 0;
}

void menu_currency_limit_warning_update(NameSprite *sprite)
{
    sprite->x = -154.0f;
    sprite->y = -40.0f;
    sprite->visible = match_stats_exceed_limits() ? 1 : 0;
}

void menu_currency_limit_badge_update(NameSprite *sprite)
{
    sprite->flags |= 16;
    sprite->x = 130.0f;
    sprite->y = -40.0f;
    sprite->scale = 1.2f;
    sprite->scale_x = 1.0f;
    sprite->scale_y = 1.0f;
    sprite->visible = match_stats_exceed_limits() ? 1 : 0;
}

void name_entry_choice_marker_update(NameSprite *sprite)
{
    if (CHOICE == 4 && STATE) {
        sprite->visible = 1;
        sprite->x = 170.0f;
        sprite->y = -28.0f;
    } else if (CHOICE == 5 && STATE) {
        sprite->visible = 1;
        sprite->x = 170.0f;
        sprite->y = -82.0f;
    } else {
        sprite->visible = 0;
    }
}

void name_entry_reset_editor(void)
{
    PHASE = 0;
    STATE = 0;
    CHOICE = 0;
    SCROLL = 0;
    game_reset_flags_and_state();
    if (net_entered_peer_id[0] && strlen(net_entered_peer_id) == 6) {
        name_entry_peer_id_valid = 1;
    } else {
        name_entry_peer_id_valid = 0;
    }
    memcpy(name_entry_records, save_profile_entries, 0x514);
}

void name_entry_handle_name_input(void)
{
    short input;
    switch (STATE) {
    case 0:
        if ((input = menu_input_confirm_requested()) || text_entry_confirm_pressed()) {
            ++STATE;
            audio_play_player_sound(0, 3);
            text_entry_session_open(0, 0, net_entered_peer_id, 6, 6);
            return;
        }
        if ((input = menu_buttons_pressed(0x2000)) || KEY_CODE == 82) {
            CHOICE = 2;
            audio_play_player_sound(0, 6);
        }
        if ((input = menu_buttons_pressed(0x1000)) || KEY_CODE == 81) {
            ++CHOICE;
            audio_play_player_sound(0, 6);
        }
        if ((input = menu_buttons_pressed(0x800)) || KEY_CODE == 80 ||
            (input = menu_buttons_pressed(0x400)) || KEY_CODE == 79) {
            CHOICE = 4;
            audio_play_player_sound(0, 5);
        }
        if ((input = menu_input_cancel_requested())) {
            CHOICE = 3;
            audio_play_player_sound(0, 3);
        }
        break;
    default:
        if (text_entry_session_tick()) {
            STATE = 0;
            if (net_entered_peer_id[0] != 0 && strlen(net_entered_peer_id) == 6)
                name_entry_peer_id_valid = 1;
            else
                name_entry_peer_id_valid = 0;
            audio_play_player_sound(0, 3);
        }
        break;
    }
}

void name_entry_handle_comment_input(void)
{
    short input;
    switch (STATE) {
    case 0:
        if ((input = menu_input_confirm_requested()) || text_entry_confirm_pressed()) {
            ++STATE;
            audio_play_player_sound(0, 3);
            text_entry_session_open(0, 0, net_profile_comment, 48, 3);
            return;
        }
        if ((input = menu_buttons_pressed(0x2000)) || KEY_CODE == 82) {
            --CHOICE;
            audio_play_player_sound(0, 6);
        }
        if ((input = menu_buttons_pressed(0x1000)) || KEY_CODE == 81) {
            ++CHOICE;
            audio_play_player_sound(0, 6);
        }
        if ((input = menu_buttons_pressed(0x400)) || KEY_CODE == 79 ||
            (input = menu_buttons_pressed(0x800)) || KEY_CODE == 80) {
            CHOICE = 5;
            audio_play_player_sound(0, 5);
        }
        if ((input = menu_input_cancel_requested())) {
            CHOICE = 3;
            audio_play_player_sound(0, 3);
        }
        break;
    default:
        if (text_entry_session_tick()) {
            STATE = 0;
            audio_play_player_sound(0, 3);
        }
    }
}

void name_entry_handle_network_send(void)
{
    short input;
    switch (STATE) {
    case 0:
        if (name_entry_peer_id_valid && (input = menu_input_confirm_requested())) {
            ++STATE;
            audio_play_player_sound(0, 3);
            menu_dialog_open_message(SELECT = 53);
            TIMER = 20;
            network_profile_send_details();
            return;
        }
        if ((input = menu_buttons_pressed(0x2000)) || KEY_CODE == 82) {
            --CHOICE;
            audio_play_player_sound(0, 6);
        }
        if ((input = menu_buttons_pressed(0x1000)) || KEY_CODE == 81) {
            CHOICE = 0;
            audio_play_player_sound(0, 6);
        }
        if ((input = menu_buttons_pressed(0x800)) || KEY_CODE == 80 ||
            (input = menu_buttons_pressed(0x400)) || KEY_CODE == 79) {
            ++CHOICE;
            audio_play_player_sound(0, 5);
        }
        if ((input = menu_input_cancel_requested())) {
            CHOICE = 3;
            audio_play_player_sound(0, 3);
        }
        break;
    case 1:
        TIMER -= 1;
        if (TIMER <= 0)
            ++STATE;
        break;
    case 2:
        ++STATE;
    case 3:
        STATE = 4;
    case 4:
        switch ((signed char)name_entry_network_result(0)) {
        case 0:
            break;
        case 1:
            STATE = 32;
            menu_dialog_request_close(SELECT);
            TIMER = 16;
            break;
        case 2:
            STATE = 48;
            menu_dialog_request_close(SELECT);
            TIMER = 16;
            break;
        case 5:
            STATE = 16;
            menu_dialog_request_close(SELECT);
            TIMER = 16;
            break;
        default:
            STATE = 5;
            break;
        }
        break;
    case 5:
        ++STATE;
    case 6:
    case 7:
    case 8:
        break;
    case 16:
        if (net_lobby_step)
            ++STATE;
        else
            STATE = 64;
        break;
    case 17:
        TIMER -= 1;
        if (TIMER > 0)
            break;
        menu_dialog_open_message(SELECT = 26);
        goto next_timer;
    case 18:
        return;
    case 32:
        TIMER -= 1;
        if (TIMER > 0)
            break;
        menu_dialog_open_message(SELECT = 14);
        goto next_state;
    case 33:
        break;
    case 48:
        TIMER -= 1;
        if (TIMER > 0)
            break;
        menu_dialog_open_message(SELECT = 67);
        goto next_timer;
    next_timer:
    next_state:
        TIMER = 300;
        ++STATE;
        break;
    case 49:
        break;
    case 64:
        TIMER -= 1;
        if (TIMER <= 0) {
            PHASE = STATE = 0;
        }
        break;
    }
}

void name_entry_handle_save_confirm(void)
{
    short input;
    switch (STATE) {
    case 0:
        if ((input = menu_input_confirm_requested())) {
            ++STATE;
            audio_play_player_sound(0, 3);
            net_lobby_challenge_accept = 0;
            memcpy(save_profile_entries, name_entry_records, 1300);
            return;
        }
        if ((input = menu_buttons_pressed(0x800)) || KEY_CODE == 80 ||
            (input = menu_buttons_pressed(0x400)) || KEY_CODE == 79) {
            --CHOICE;
            audio_play_player_sound(0, 5);
        }
        if ((input = menu_buttons_pressed(0x2000)) || KEY_CODE == 82) {
            CHOICE = 1;
            audio_play_player_sound(0, 6);
        }
        if ((input = menu_buttons_pressed(0x1000)) || KEY_CODE == 81) {
            CHOICE = 0;
            audio_play_player_sound(0, 6);
        }
        break;
    case 1:
        ++STATE;
        break;
    default:
        ++PHASE;
        break;
    }
}

void name_entry_handle_record_select(void)
{
    short input;
    int count;
    switch (STATE) {
    case 0:
        if ((input = menu_input_confirm_requested())) {
            ++STATE;
            audio_play_player_sound(0, 3);
            ROW = 0;
            menu_sprite_spawn_with_callback(59, name_entry_row_highlight_tick);
            return;
        }
        if ((input = menu_buttons_pressed(0x2000)) || KEY_CODE == 82 ||
            (input = menu_buttons_pressed(0x1000)) || KEY_CODE == 81) {
            ++CHOICE;
            audio_play_player_sound(0, 6);
        }
        if ((input = menu_buttons_pressed(0x800)) || KEY_CODE == 80 ||
            (input = menu_buttons_pressed(0x400)) || KEY_CODE == 79) {
            CHOICE = 0;
            audio_play_player_sound(0, 5);
        }
        if ((input = menu_input_cancel_requested())) {
            CHOICE = 3;
            audio_play_player_sound(0, 3);
        }
        break;
    case 1:
    default:
        if ((input = menu_input_confirm_requested()) &&
            name_entry_records[SCROLL + ROW].name[0] != 0) {
            STATE = 0;
            audio_play_player_sound(0, 3);
            strcpy(net_entered_peer_id, name_entry_records[SCROLL + ROW].name);
            if (net_entered_peer_id[0] && strlen(net_entered_peer_id) == 6)
                name_entry_peer_id_valid = 1;
            else
                name_entry_peer_id_valid = 0;
            return;
        }
        if ((input = menu_input_cancel_requested())) {
            STATE = 0;
            audio_play_player_sound(0, 4);
            break;
        }
        if ((input = menu_buttons_pressed(0x2000)) || KEY_CODE == 82) {
            --ROW;
            audio_play_player_sound(0, 6);
            if (ROW < 0) {
                if (SCROLL == 0) {
                    for (count = 0; count < 50; ++count)
                        if (name_entry_records[count].name[0] == 0)
                            break;
                    if (count < 3)
                        ROW = count == 0 ? 0 : count - 1;
                    else {
                        SCROLL = count - 3;
                        ROW = 2;
                    }
                } else {
                    --SCROLL;
                    ROW = 0;
                }
            }
        }
        if ((input = menu_buttons_pressed(0x1000)) || KEY_CODE == 81) {
            ++ROW;
            audio_play_player_sound(0, 6);
            if (ROW > 2) {
                if (SCROLL + ROW >= 50 || name_entry_records[SCROLL + ROW].name[0] == 0) {
                    ROW = 0;
                    SCROLL = 0;
                } else {
                    ROW = 2;
                    ++SCROLL;
                }
            } else if (name_entry_records[SCROLL + ROW].name[0] == 0) {
                --ROW;
            }
        }
        break;
    }
}

void name_entry_handle_record_delete(void)
{
    short input;
    int count, status;
    switch (STATE) {
    case 0:
        if ((input = menu_input_confirm_requested())) {
            ++STATE;
            ROW = 0;
            audio_play_player_sound(0, 3);
            menu_sprite_spawn_with_callback(59, name_entry_row_highlight_tick);
            break;
        }
        if ((input = menu_buttons_pressed(0x2000)) || KEY_CODE == 82 ||
            (input = menu_buttons_pressed(0x1000)) || KEY_CODE == 81) {
            --CHOICE;
            audio_play_player_sound(0, 6);
        }
        if ((input = menu_buttons_pressed(0x400)) || KEY_CODE == 79 ||
            (input = menu_buttons_pressed(0x800)) || KEY_CODE == 80) {
            CHOICE = 1;
            audio_play_player_sound(0, 5);
        }
        if ((input = menu_input_cancel_requested())) {
            CHOICE = 3;
            audio_play_player_sound(0, 3);
        }
        break;
    case 1:
        if ((input = menu_input_confirm_requested()) &&
            name_entry_records[SCROLL + ROW].name[0] != 0) {
            ++STATE;
            audio_play_player_sound(0, 3);
            SELECT = 1;
            net_lobby_challenge_accept = 0;
            menu_dialog_open_owner_cursor(60, &SELECT, name_entry_records[SCROLL + ROW].name);
            return;
        }
        if ((input = menu_input_cancel_requested())) {
            STATE = 0;
            audio_play_player_sound(0, 4);
            break;
        }
        if ((input = menu_buttons_pressed(0x2000)) || KEY_CODE == 82) {
            --ROW;
            audio_play_player_sound(0, 6);
            if (ROW < 0) {
                if (SCROLL == 0) {
                    for (count = 0; count < 50; ++count)
                        if (name_entry_records[count].name[0] == 0)
                            break;
                    if (count < 3)
                        ROW = count == 0 ? 0 : count - 1;
                    else {
                        SCROLL = count - 3;
                        ROW = 2;
                    }
                } else {
                    --SCROLL;
                    ROW = 0;
                }
            }
        }
        if ((input = menu_buttons_pressed(0x1000)) || KEY_CODE == 81) {
            ++ROW;
            audio_play_player_sound(0, 6);
            if (ROW > 2) {
                if (SCROLL + ROW >= 50 || name_entry_records[SCROLL + ROW].name[0] == 0) {
                    ROW = 0;
                    SCROLL = 0;
                } else {
                    ROW = 2;
                    ++SCROLL;
                }
            } else if (name_entry_records[SCROLL + ROW].name[0] == 0) {
                --ROW;
            }
        }
        break;
    case 2:
        if ((input = menu_buttons_pressed(0x101))) {
            menu_dialog_request_close(60);
            audio_play_player_sound(0, 3);
            if (SELECT == 0) {
                ++STATE;
                memcpy(&name_entry_records[ROW + SCROLL], &name_entry_records[ROW + SCROLL + 1],
                       (ROW - SCROLL + 50) * 26);
                name_entry_records[49].name[0] = 0;
                name_entry_records[49].comment[0] = 0;
                net_lobby_challenge_accept = 0;
                memcpy(save_profile_entries, name_entry_records, 1300);
                save_profile_pack_buffer();
                vmu_save_flow_reset_state();
            } else {
                STATE = 0;
                net_lobby_challenge_accept = 1;
            }
            break;
        }
        menu_adjust_value_with_sound(&SELECT, 1, 0);
        break;
    case 3:
        if ((status = vmu_save_flow_reload_update()) == 0)
            return;
        if (status == -3) {
            ++STATE;
            menu_lobby_exit_state_reset();
            return;
        }
        STATE = 0;
        net_lobby_challenge_accept = 1;
        break;
    default:
        if (menu_lobby_exit_handshake_tick()) {
            net_lobby_challenge_accept = 1;
            net_boot_request_exit();
            return;
        }
        break;
    }
}

void name_entry_update(void)
{
    char *object;

    switch (PHASE) {
    case 0:
        ++PHASE;
        menu_spawn_diagonal_sprites();
        menu_sprite_spawn_with_callback(18, (void (*)(char *))menu_sprite_noop_callback);
        if ((object = menu_sprite_spawn_with_callback(26, menu_name_record_cursor_update)) != 0)
            object[3] = 0;
        if ((object = menu_sprite_spawn_with_callback(27, menu_name_record_cursor_update)) != 0)
            object[3] = 1;
        menu_sprite_spawn_with_callback(58, (void (*)(char *))name_entry_choice_marker_update);
        play_time_overlay_spawn();
        screen_fade_in_start(0xff000000, 0, 20);
        /* fall through */
    case 1:
        if (menu_choice_panel_result == 2)
            ++PHASE;
        else
            name_entry_page_handlers[CHOICE]();
        break;
    case 2:
        ++PHASE;
        TIMER = 20;
        screen_fade_out_start(0xff000000, 0, 20);
        /* fall through */
    case 3:
        TIMER -= 1;
        if (TIMER <= 0)
            ++PHASE;
        break;
    default:
        net_lobby_challenge_accept = 1;
        network_profile_finish_exchange();
        break;
    }
}

int name_entry_network_result(void)
{
    int result;
    if (net_lobby_phase >= 2)
        result = -1;
    else
        result = network_profile_reply_result;
    return result;
}

int match_stats_exceed_limits(void)
{
    if (net_profile_rank > 14 || net_profile_matches > 20 || net_profile_wins > 12)
        return -1;
    return 0;
}

void debug_menu_empty_handler(void)
{
}
