/* @unit 0c0102c4-0c011972 @fill 00 -extra=a=400 */
/* Network boot flow: top-level mode dispatcher, VMU profile probe/load, main network menu,
   modem VS session flow, utility/currency transfer menus, console ID check and debug menu. */
enum {
    MODE,
    MENU,
    STEP,
    SUB,
    FLAG,
    CHOICE,
    PHASE
};

typedef struct BootState {
    union {
        unsigned char v[8]; /* indexed by MODE .. PHASE */
        int words[2];
    } h;
    union {
        short timer[1];
        short count;
    } t; /* 0x08 */
    char pad0a[0x18 - 0x0a];
} BootState;

typedef struct ProfileSave {
    char pad000[0x80];
    char name[0x208 - 0x80];
    int coins; /* 0x208 */
    char pad20c[0x73a - 0x20c];
    unsigned char id[6]; /* 0x73a */
    char pad740[0x980 - 0x740];
} ProfileSave;

typedef struct ProfileSource {
    char pad[0xb4];
    char name[48];
} ProfileSource;

extern BootState net_menu_timers;
extern unsigned char net_boot_menu_work[32];
extern signed char profile_flag_0c30efa5;
extern signed char text_entry_session_active;
extern signed char vmu_disconnect_poll_enabled;
extern signed char vmu_slot_disconnected;
extern unsigned char net_money_limit_warning;
extern signed char profile_editor_text_prepared;
extern unsigned char net_boot_vmu_dialog_options[3];
extern void (*net_boot_mode_handlers[])(void);
extern void (*net_boot_main_menu_handlers[])(void);
extern signed char net_boot_main_menu_enabled[];
extern void (*net_boot_utility_menu_handlers[])(void);
extern char net_boot_debug_menu_format[];
extern signed char net_boot_profile_owner;
extern unsigned char net_console_id[6];
extern ProfileSave save_profile_buffer;
extern char *network_user_record;
#define network_user_record ((ProfileSource *)network_user_record) /* this unit's view */
extern int net_money_monthly_limit;
extern int net_money_monthly_usage;
extern char net_entered_peer_id[];
extern signed char net_chat_message[];
extern char net_chat_entry_text[];
extern char net_profile_comment[];
extern signed char net_chat_sender_name[];
extern char net_lobby_notice_text[];
#define net_lobby_notice_text (*(unsigned char *)&net_lobby_notice_text) /* this unit's view */
extern char net_lobby_message_text[];
extern short net_report_losses;
extern short net_report_wins;
extern signed char net_boot_menu_choice;
extern signed char net_boot_entry_mode;
extern short net_lobby_wait_frames;
extern short profile_state_0c30540e;
extern int network_link_wait_frames;
extern unsigned int screen_clear_colors[3];

extern void debug_text_printf(char *, ...);
extern void debug_text_set_cursor(int, int);
extern void *memset(void *, int, int);
extern char *strncpy(char *, const char *, int);
extern void pdKbdInit(void);
extern void menu_keyboard_poll(void);
extern void vmu_poll_slot_disconnect(void);
extern void game_reset_flags_and_state(void);
extern void object_list_update_all(int);
extern void anim_blend_object_list_poses(int);
extern void anim_list_compose_model_channels(int);
extern void font_text_queue_flush_draw(int);
extern void font_glyph_cache_shutdown(void);
extern void scene_fade_start(int);
extern void resource_scene_bank_dispatch(int);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void font_glyph_cache_init(int);
extern void adxt_ramp_preset_zero_to_one(int, int);
extern void adxt_ramp_preset_one_to_zero(int, int);
extern void scene_fade_start_with_value(int);
extern void net_menu_init(int);
extern short menu_confirm_flow_tick(unsigned char *);
extern void syCfgGetIndividualID(unsigned char *);
extern void menu_dialog_open_message(char);
extern void menu_dialog_open_with_cursor(char, unsigned char *);
extern void menu_dialog_open_three_options(char, char, char, char);
extern void menu_dialog_request_close(char);
extern void menu_spawn_diagonal_sprites(void);
extern void screen_fade_in_start(int, int, int);
extern void screen_fade_out_start(int, int, int);
extern void screen_fade_clear(void);
extern short menu_buttons_pressed(int);
extern short menu_buttons_equal_held(int);
extern void audio_play_player_sound(int, int);
extern void vmu_profile_probe_init(void);
extern unsigned char vmu_profile_probe_step(unsigned char *);
extern int vmu_ready_slot_mask(void);
extern int vmu_slot_flag32_mask(void);
extern int vmu_six_free_blocks_mask(void);
extern int vmu_load_extra_image_step(int);
extern void save_profile_unpack_buffer(void);
extern void menu_spawn_primary_confirm_sprites(unsigned char *);
extern void menu_spawn_secondary_confirm_sprites(unsigned char *);
extern int menu_adjust_value_with_sound(unsigned char *, unsigned char, unsigned char);
extern void vmu_save_flow_reset_state(void);
extern int vmu_load_flow_startup_check(void);
extern short profile_editor_menu_update(unsigned char *);
extern short backup_editor_menu_update(unsigned char *);
extern void sound_load_primary_voice_banks(int, int, int, int, int);
extern void modem_vs_reset_state(void);
extern int modem_vs_dispatch_step(void);
extern void modem_serial_close_session(void);
extern void net_session_prepare_match_seed(void);
extern void menu_reset_reload_and_fade(int);
extern void menu_reset_state_only(int);
extern short menu_currency_transfer_update(unsigned char *);
extern void save_profile_backup_to_shadow(void);
extern void save_profile_pack_buffer(void);
extern int vmu_save_flow_auto_update(void);
extern void save_profile_restore_from_shadow(void);
extern void debug_lobby_room_list_tick(void);
extern void debug_menu_empty_handler(void);
extern void test_text_screen_tick(void);
extern void rank_result_preview_state_update(void);
extern void debug_voice_bank_browser_tick(void);

void net_boot_request_exit(void);
void net_boot_request_return_menu(void);
void net_boot_request_alt_exit(void);
int net_boot_compare_console_id(unsigned char *id);

void net_boot_state_reset(void)
{
    memset(&net_menu_timers, 0, sizeof(BootState));
    profile_flag_0c30efa5 = 1;
}

void net_boot_mode_dispatch(void)
{
    BootState *s;

    switch ((s = &net_menu_timers)->h.v[MODE]) {
    case 0:
        s->h.v[MODE]++;
        pdKbdInit();
        vmu_disconnect_poll_enabled = 0;
        text_entry_session_active = 0;
        profile_editor_text_prepared = 0;
    case 1:
        menu_keyboard_poll();
        if (vmu_disconnect_poll_enabled)
            vmu_poll_slot_disconnect();
        net_boot_mode_handlers[net_menu_timers.h.v[MENU]]();
        object_list_update_all(5);
        anim_blend_object_list_poses(5);
        anim_list_compose_model_channels(5);
        object_list_update_all(8);
        anim_list_compose_model_channels(8);
        font_text_queue_flush_draw(0);
        break;
    case 2:
        s->h.words[0] = 0;
        net_menu_timers.h.words[1] = 0;
        game_reset_flags_and_state();
        font_glyph_cache_shutdown();
        scene_fade_start(5);
        net_menu_init(profile_flag_0c30efa5 + 1);
        break;
    case 3:
        s->h.words[0] = 0x201;
        net_menu_timers.h.words[1] = 0;
        text_entry_session_active = 0;
        game_reset_flags_and_state();
        resource_scene_bank_dispatch(31);
        stage_light_fog_apply_scene_mode(3, 0);
        font_glyph_cache_init(2);
        if (profile_flag_0c30efa5 == 0) {
            adxt_ramp_preset_zero_to_one(30, 0);
            profile_flag_0c30efa5 = 1;
        }
        break;
    case 4:
        s->h.words[0] = 0;
        net_menu_timers.h.words[1] = 0;
        game_reset_flags_and_state();
        font_glyph_cache_shutdown();
        scene_fade_start_with_value(8);
        net_menu_init(profile_flag_0c30efa5 + 1);
        break;
    }
}

void net_boot_noop(void)
{
}

void net_boot_request_exit(void)
{
    net_menu_timers.h.v[MODE] = 2;
}

void net_boot_request_return_menu(void)
{
    net_menu_timers.h.v[MODE] = 3;
}

void net_boot_request_alt_exit(void)
{
    net_menu_timers.h.v[MODE] = 4;
}

void net_boot_scene_setup(void)
{
    resource_scene_bank_dispatch(31);
    stage_light_fog_apply_scene_mode(3, 0);
    font_glyph_cache_init(2);
    game_reset_flags_and_state();
    net_menu_timers.h.v[STEP] = 0;
    net_menu_timers.h.v[MENU]++;
}

void net_boot_intro_step(void)
{
    switch (net_menu_timers.h.v[STEP]) {
    case 0:
        memset(net_boot_menu_work, 0, 32);
        net_menu_timers.h.v[STEP]++;
        game_reset_flags_and_state();
    case 1:
        switch (menu_confirm_flow_tick(net_boot_menu_work)) {
        case 1:
            net_menu_timers.h.v[MENU]++;
            net_menu_timers.h.v[STEP] = 0;
            net_menu_timers.h.v[SUB] = 0;
            break;
        case 2:
            net_boot_request_exit();
            break;
        }
        break;
    }
}

void net_boot_vmu_profile_flow(void)
{
    int result;
    int i;

    switch (net_menu_timers.h.v[STEP]) {
    case 0:
        switch (net_menu_timers.h.v[SUB]) {
        case 0:
            net_boot_profile_owner = 0;
            syCfgGetIndividualID(net_console_id);
            net_money_limit_warning = 0;
            net_menu_timers.t.timer[0] = 32;
            game_reset_flags_and_state();
            menu_dialog_open_message(69);
            menu_spawn_diagonal_sprites();
            screen_fade_in_start(0xff000000, 0, 20);
            net_menu_timers.h.v[SUB]++;
        case 1:
            if (--net_menu_timers.t.timer[0] > 0)
                break;
            net_menu_timers.h.v[SUB]++;
        case 2:
            if (menu_buttons_pressed(64)) {
                net_menu_timers.h.v[STEP] = 104;
                net_menu_timers.h.v[SUB] = 0;
                net_menu_timers.h.v[FLAG] = 0;
                audio_play_player_sound(0, 4);
                net_menu_timers.t.timer[0] = 20;
                screen_fade_out_start(-1, 0, 20);
                break;
            }
            if (!menu_buttons_pressed(0x8000))
                break;
            audio_play_player_sound(0, 3);
            net_menu_timers.h.v[SUB]++;
            menu_dialog_request_close(69);
            net_menu_timers.t.timer[0] = 12;
        case 3:
            if (--net_menu_timers.t.timer[0] > 0)
                break;
            net_menu_timers.t.timer[0] = 92;
            menu_dialog_open_message(29);
            net_menu_timers.h.v[STEP] = 1;
            net_menu_timers.h.v[SUB] = 0;
            vmu_profile_probe_init();
            break;
        }
        break;
    case 1:
        if (net_menu_timers.t.timer[0] > 0) {
            net_menu_timers.t.timer[0]--;
            break;
        }
        if (!vmu_profile_probe_step(&net_boot_vmu_dialog_options[1]))
            break;
        net_menu_timers.h.v[STEP] = 2;
    case 2:
        if ((result = vmu_ready_slot_mask()) < 0)
            return;
        if (!(result & 1)) {
            net_menu_timers.h.v[STEP] = 99;
            net_menu_timers.h.v[SUB] = 58;
            break;
        }
        if ((result = vmu_slot_flag32_mask()) < 0)
            break;
        if (!(result & 1)) {
            if ((result = vmu_six_free_blocks_mask()) < 0)
                break;
            if (!(result & 1)) {
                net_menu_timers.h.v[STEP] = 99;
                net_menu_timers.h.v[SUB] = 58;
                break;
            }
            vmu_slot_disconnected = 0;
            net_menu_timers.h.v[STEP] = 4;
            net_menu_timers.h.v[FLAG] = 0;
            net_boot_vmu_dialog_options[0] = 0;
            if (profile_editor_text_prepared)
                return;
            memset(&save_profile_buffer, 0, sizeof(ProfileSave));
            for (i = 0; i < 6; i++)
                save_profile_buffer.id[i] = net_console_id[i];
            strncpy(save_profile_buffer.name, network_user_record->name, 48);
            save_profile_buffer.coins = 2000;
            save_profile_unpack_buffer();
            break;
        } else {
            net_menu_timers.h.v[STEP] = 3;
        }
        break;
    case 3:
        if ((result = vmu_load_extra_image_step(0)) == 0) {
            net_menu_timers.h.v[STEP] = 4;
            net_menu_timers.h.v[FLAG] = 1;
            net_boot_vmu_dialog_options[0] = 1;
            vmu_slot_disconnected = 0;
            vmu_disconnect_poll_enabled = 1;
        } else if (result != -1) {
            net_menu_timers.h.v[STEP] = 99;
            net_menu_timers.h.v[SUB] = 57;
        }
        break;
    case 4:
        net_menu_timers.h.v[STEP]++;
        net_menu_timers.t.timer[0] = 12;
        menu_dialog_request_close(29);
        if (net_menu_timers.h.v[FLAG] == 0) {
            net_menu_timers.h.v[SUB] = 56;
            break;
        }
        if (net_boot_compare_console_id(save_profile_buffer.id)) {
            net_menu_timers.h.v[SUB] = 5;
            net_boot_profile_owner = 2;
            save_profile_unpack_buffer();
            syCfgGetIndividualID(net_console_id);
        } else {
            net_boot_profile_owner = 1;
            net_menu_timers.h.v[SUB] = 56;
            save_profile_unpack_buffer();
        }
        if (net_money_monthly_limit < net_money_monthly_usage)
            net_money_limit_warning = 1;
        break;
    case 5:
        if (--net_menu_timers.t.timer[0] > 0)
            break;
        menu_dialog_open_three_options(70, net_boot_vmu_dialog_options[0],
                                       net_boot_vmu_dialog_options[1],
                                       net_boot_vmu_dialog_options[2]);
        net_menu_timers.h.v[STEP]++;
        net_menu_timers.t.timer[0] = 332;
    case 6:
        if (--net_menu_timers.t.timer[0] > 180)
            break;
        if (net_menu_timers.t.timer[0] > 0 && !menu_buttons_pressed(257))
            break;
        net_menu_timers.h.v[STEP]++;
        net_menu_timers.t.timer[0] = 12;
        menu_dialog_request_close(70);
        break;
    case 7:
        if (--net_menu_timers.t.timer[0] > 0)
            break;
        net_menu_timers.h.v[STEP]++;
        menu_dialog_open_message(net_menu_timers.h.v[SUB]);
        net_menu_timers.t.timer[0] = 62;
        break;
    case 8:
        if (net_menu_timers.t.timer[0] > 0) {
            net_menu_timers.t.timer[0]--;
            break;
        }
        if (!menu_buttons_pressed(257))
            break;
        audio_play_player_sound(0, 3);
        net_menu_timers.h.v[STEP]++;
        screen_fade_out_start(0xff000000, 0, 20);
        net_menu_timers.t.timer[0] = 20;
        break;
    case 9:
        if (--net_menu_timers.t.timer[0] > 0)
            break;
        net_menu_timers.h.v[MENU]++;
        net_menu_timers.h.v[STEP] = 0;
        net_menu_timers.h.v[SUB] = 0;
        break;
    case 99:
        menu_dialog_request_close(29);
        net_menu_timers.t.timer[0] = 14;
        net_menu_timers.h.v[STEP]++;
        break;
    case 100:
        if (--net_menu_timers.t.timer[0] > 0)
            break;
        net_menu_timers.h.v[STEP]++;
        net_menu_timers.h.v[FLAG] = 1;
        menu_dialog_open_with_cursor(net_menu_timers.h.v[SUB], &net_menu_timers.h.v[FLAG]);
        net_menu_timers.t.timer[0] = 32;
        break;
    case 101:
        if (--net_menu_timers.t.timer[0] > 0)
            break;
        net_menu_timers.h.v[STEP]++;
    case 102:
        menu_adjust_value_with_sound(&net_menu_timers.h.v[FLAG], 1, 2);
        if (!menu_buttons_pressed(257))
            break;
        net_menu_timers.t.timer[0] = 16;
        net_menu_timers.h.v[STEP]++;
        audio_play_player_sound(0, 3);
        break;
    case 103:
        if (--net_menu_timers.t.timer[0] > 0)
            break;
        net_menu_timers.h.v[STEP]++;
        net_menu_timers.t.timer[0] = 20;
        if (net_menu_timers.h.v[FLAG] == 0)
            screen_fade_out_start(-1, 0, 20);
        else
            screen_fade_out_start(0xff000000, 0, 20);
    case 104:
        if (--net_menu_timers.t.timer[0] > 0)
            break;
        if (net_menu_timers.h.v[FLAG] == 0) {
            net_boot_request_exit();
            break;
        }
        net_menu_timers.h.v[STEP] = net_menu_timers.h.v[SUB] = net_menu_timers.h.v[FLAG] = 0;
        break;
    }
}

void net_boot_main_menu_flow(void)
{
    int i;
    short n;
    short result;

    switch (net_menu_timers.h.v[STEP]) {
    case 0:
        game_reset_flags_and_state();
        if (net_boot_profile_owner == 1)
            net_menu_timers.h.v[SUB] = 1;
        else
            net_menu_timers.h.v[SUB] = 0;
        net_menu_timers.h.v[FLAG] = 0;
        net_menu_timers.h.v[STEP]++;
        net_menu_timers.t.timer[0] = 0;
        screen_fade_in_start(0xff000000, 0, 20);
        menu_spawn_primary_confirm_sprites(&net_menu_timers.h.v[SUB]);
        for (i = 0; i < 8; i++)
            net_entered_peer_id[i] = 0;
        for (i = 0; i < 128; i++)
            net_profile_comment[i] = net_chat_entry_text[i] = net_chat_message[i] = 0;
        net_report_wins = net_report_losses = net_lobby_message_text[0] = net_lobby_notice_text = 0;
        for (i = 0; i < 18; i++)
            net_chat_sender_name[i] = 0;
        break;
    case 1:
        switch (net_menu_timers.h.v[FLAG]) {
        case 0:
            if (++net_menu_timers.t.timer[0] < 20)
                break;
            if (net_money_limit_warning == 0) {
                net_menu_timers.h.v[STEP]++;
                net_menu_timers.h.v[FLAG] = 0;
                break;
            }
            net_menu_timers.h.v[FLAG]++;
            break;
        case 1:
            net_money_limit_warning = 0;
            menu_dialog_open_message(4);
            net_menu_timers.t.timer[0] = 1232;
            net_menu_timers.h.v[FLAG]++;
            break;
        case 2:
            if (--net_menu_timers.t.timer[0] > 0 && !menu_buttons_pressed(257))
                break;
            menu_dialog_request_close(4);
            net_menu_timers.t.timer[0] = 12;
            net_menu_timers.h.v[FLAG]++;
        case 3:
            if (--net_menu_timers.t.timer[0] > 0)
                break;
            net_menu_timers.h.v[FLAG] = 0;
            net_menu_timers.h.v[STEP]++;
            return;
        }
        break;
    case 2:
        for (n = 0; n < 10; n++) {
            menu_adjust_value_with_sound(&net_menu_timers.h.v[SUB], 3, 2);
            if (net_boot_main_menu_enabled[net_boot_profile_owner * 4 + net_menu_timers.h.v[SUB]] ==
                0)
                break;
        }
        if ((result = menu_buttons_pressed(64))) {
            audio_play_player_sound(result - 1, 4);
            net_menu_timers.h.v[STEP] += 2;
            net_menu_timers.h.v[SUB] = 3;
            net_menu_timers.t.timer[0] = 0;
            screen_fade_out_start(-1, 0, 20);
            break;
        }
        if ((result = menu_buttons_pressed(257))) {
            audio_play_player_sound(result - 1, 3);
            net_menu_timers.t.timer[0] = 0;
            net_menu_timers.h.v[STEP]++;
            net_boot_menu_choice = net_menu_timers.h.v[SUB];
            if (net_boot_menu_choice == 1) {
                net_boot_entry_mode = 1;
                net_menu_timers.h.v[STEP] = 6;
                net_menu_timers.h.v[FLAG] = 0;
                net_menu_timers.h.v[CHOICE] = 0;
                vmu_save_flow_reset_state();
            } else if (net_boot_menu_choice == 0) {
                net_boot_entry_mode = net_boot_menu_choice;
            } else if (net_boot_menu_choice == 2) {
                net_boot_entry_mode = net_boot_menu_choice;
            }
        }
        break;
    case 3:
        if (++net_menu_timers.t.timer[0] < 16)
            break;
        if (net_menu_timers.h.v[SUB] == 3)
            screen_fade_out_start(-1, 0, 20);
        else
            screen_fade_out_start(0xff000000, 0, 20);
        net_menu_timers.t.timer[0] = 0;
        net_menu_timers.h.v[STEP]++;
        break;
    case 4:
        if (++net_menu_timers.t.timer[0] < 20)
            break;
        if (net_menu_timers.h.v[SUB] == 3) {
            net_boot_request_exit();
            break;
        }
        net_menu_timers.h.v[STEP]++;
        net_menu_timers.h.words[1] = 0;
        break;
    case 5:
        net_boot_main_menu_handlers[net_menu_timers.h.v[SUB]]();
        break;
    case 6:
        if (++net_menu_timers.t.timer[0] < 16)
            break;
        net_menu_timers.h.v[STEP]++;
    case 7:
        i = vmu_load_flow_startup_check();
        if (i == 1) {
            screen_fade_out_start(0xff000000, 0, 20);
            net_menu_timers.t.timer[0] = 0;
            net_menu_timers.h.v[STEP] = 4;
        } else if (i == -3) {
            net_menu_timers.h.v[SUB] = 3;
            screen_fade_out_start(0xff000000, 0, 20);
            net_menu_timers.t.timer[0] = 20;
            net_menu_timers.h.v[STEP]++;
        } else if (i == -4) {
            net_menu_timers.h.v[SUB] = 3;
            screen_fade_out_start(-1, 0, 20);
            net_menu_timers.t.timer[0] = 20;
            net_menu_timers.h.v[STEP] += 2;
        }
        break;
    case 8:
        if (--net_menu_timers.t.timer[0] > 0)
            break;
        net_menu_timers.h.v[STEP] = 0;
        net_menu_timers.h.v[FLAG] = 0;
        break;
    case 9:
        if (--net_menu_timers.t.timer[0] > 0)
            break;
        net_boot_request_exit();
        break;
    }
}

void net_boot_profile_edit_flow(void)
{
    switch (net_menu_timers.h.v[FLAG]) {
    case 0:
        net_menu_timers.h.v[FLAG]++;
        game_reset_flags_and_state();
        memset(net_boot_menu_work, 0, 32);
    case 1:
        switch (profile_editor_menu_update(net_boot_menu_work)) {
        case 1:
            net_menu_timers.h.v[SUB] = 1;
            net_menu_timers.h.v[FLAG] = 0;
            net_menu_timers.h.v[CHOICE] = 0;
            break;
        case 2:
            net_menu_timers.h.v[STEP] = 0;
            net_menu_timers.h.v[FLAG] = 0;
            break;
        }
        break;
    }
}

void net_boot_modem_vs_flow(void)
{
    signed char result;

    switch (net_menu_timers.h.v[FLAG]) {
    case 0:
        switch (net_menu_timers.h.v[CHOICE]) {
        case 0:
            game_reset_flags_and_state();
            resource_scene_bank_dispatch(32);
            sound_load_primary_voice_banks(12, -1, -1, -1, -1);
            modem_vs_reset_state();
            memset(net_boot_menu_work, 0, 32);
            adxt_ramp_preset_one_to_zero(30, 0);
            net_menu_timers.h.v[CHOICE]++;
            net_menu_timers.t.count = 32;
            break;
        case 1:
            if (--net_menu_timers.t.count <= 0) {
                net_menu_timers.h.v[CHOICE] = 0;
                net_menu_timers.h.v[FLAG]++;
                profile_flag_0c30efa5 = 0;
            }
            break;
        }
        break;
    case 1:
        result = modem_vs_dispatch_step();
        switch (result) {
        case 1:
        case 2:
            return;
        case 3:
            net_menu_timers.h.v[FLAG]++;
            break;
        case -1:
            game_reset_flags_and_state();
            screen_fade_clear();
            menu_spawn_diagonal_sprites();
            menu_dialog_open_message(37);
            net_boot_entry_mode = 3;
            net_menu_timers.h.v[FLAG] = 3;
            net_menu_timers.t.count = 600;
            break;
        case -2:
            game_reset_flags_and_state();
            screen_fade_clear();
            menu_spawn_diagonal_sprites();
            menu_dialog_open_message(8);
            net_menu_timers.h.v[FLAG] = 3;
            net_menu_timers.t.count = 600;
            net_boot_entry_mode = 3;
            break;
        case -3:
            game_reset_flags_and_state();
            screen_fade_clear();
            menu_spawn_diagonal_sprites();
            menu_dialog_open_message(73);
            net_menu_timers.h.v[FLAG] = 3;
            net_menu_timers.t.count = 600;
            net_boot_entry_mode = 3;
            break;
        case -4:
            game_reset_flags_and_state();
            screen_fade_clear();
            menu_spawn_diagonal_sprites();
            menu_dialog_open_message(10);
            net_menu_timers.h.v[FLAG] = 3;
            net_menu_timers.t.count = 600;
            net_boot_entry_mode = 3;
            break;
        case -5:
            game_reset_flags_and_state();
            screen_fade_clear();
            menu_spawn_diagonal_sprites();
            menu_dialog_open_message(37);
            net_menu_timers.h.v[FLAG] = 3;
            net_menu_timers.t.count = 600;
            net_boot_entry_mode = 3;
            break;
        case -6:
            return;
        case -7:
            game_reset_flags_and_state();
            screen_fade_clear();
            menu_spawn_diagonal_sprites();
            menu_dialog_open_message(7);
            net_menu_timers.h.v[FLAG] = 3;
            net_menu_timers.t.count = 600;
            return;
        case -9:
            modem_serial_close_session();
            net_boot_request_exit();
            break;
        case -10:
            game_reset_flags_and_state();
            screen_fade_clear();
            menu_spawn_diagonal_sprites();
            menu_dialog_open_message(68);
            net_menu_timers.h.v[FLAG] = 3;
            net_menu_timers.t.count = 600;
            break;
        case -16:
            game_reset_flags_and_state();
            screen_fade_clear();
            menu_spawn_diagonal_sprites();
            menu_dialog_open_message(79);
            net_menu_timers.h.v[FLAG] = 3;
            net_menu_timers.t.count = 600;
            net_boot_entry_mode = 3;
            break;
        case -11:
            net_boot_request_alt_exit();
            break;
        case -8:
            net_menu_timers.h.v[FLAG] = 6;
            net_menu_timers.t.count = 0;
            net_boot_entry_mode = 0;
            net_menu_timers.h.v[CHOICE] = network_link_wait_frames > 60 ? 54 : 75;
            break;
        case -12:
            net_menu_timers.t.count = 0;
            if (net_boot_entry_mode == 3) {
                net_menu_timers.h.v[FLAG] = 9;
                net_menu_timers.h.v[CHOICE] = 78;
            } else {
                net_boot_entry_mode = 0;
                net_menu_timers.h.v[FLAG] = 6;
                net_menu_timers.h.v[CHOICE] = 40;
            }
            break;
        case -13:
            net_menu_timers.h.v[FLAG] = 6;
            net_menu_timers.t.count = 0;
            net_boot_entry_mode = 0;
            net_menu_timers.h.v[CHOICE] = 41;
            return;
        case -14:
            net_menu_timers.h.v[FLAG] = 6;
            net_menu_timers.t.count = 0;
            net_boot_entry_mode = 0;
            net_menu_timers.h.v[CHOICE] = 8;
            return;
        case -15:
            net_menu_timers.h.v[FLAG] = 6;
            net_menu_timers.t.count = 0;
            net_boot_entry_mode = 0;
            net_menu_timers.h.v[CHOICE] = network_link_wait_frames > 60 ? 54 : 75;
            break;
        }
        break;
    case 2:
        font_glyph_cache_shutdown();
        net_session_prepare_match_seed();
        break;
    case 3:
        if (--net_menu_timers.t.count > 540)
            break;
        if (--net_menu_timers.t.count >= 0 && !menu_buttons_pressed(257))
            break;
        net_menu_timers.h.v[FLAG]++;
        net_menu_timers.t.count = 20;
        screen_fade_out_start(0xff000000, 0, 20);
        break;
    case 4:
        if (--net_menu_timers.t.count > 0)
            break;
        modem_serial_close_session();
        menu_reset_reload_and_fade(3);
        break;
    case 5:
        if (--net_menu_timers.t.count >= 0 && !menu_buttons_pressed(257))
            break;
        net_menu_timers.h.v[FLAG]++;
        net_menu_timers.t.count = 20;
        screen_fade_out_start(0xff000000, 0, 20);
        break;
    case 6:
        if (--net_menu_timers.t.count > 0)
            break;
        game_reset_flags_and_state();
        screen_fade_clear();
        menu_spawn_diagonal_sprites();
        menu_dialog_open_message(net_menu_timers.h.v[CHOICE]);
        net_menu_timers.h.v[FLAG]++;
        net_lobby_wait_frames = 0;
        break;
    case 7:
        net_lobby_wait_frames++;
        if (net_lobby_wait_frames >= 480) {
            net_menu_timers.h.v[FLAG] = 8;
            net_menu_timers.t.count = 20;
            screen_fade_out_start(0xff000000, 0, 20);
        } else if (net_lobby_wait_frames >= 60 && menu_buttons_pressed(64)) {
            net_menu_timers.h.v[FLAG] = 8;
            net_menu_timers.t.count = 20;
            screen_fade_out_start(0xff000000, 0, 20);
        } else if (menu_buttons_pressed(257)) {
            net_menu_timers.h.v[FLAG] = 8;
            net_menu_timers.t.count = 20;
            screen_fade_out_start(0xff000000, 0, 20);
        }
        break;
    case 8:
        if (--net_menu_timers.t.count > 0)
            break;
        net_boot_request_return_menu();
        break;
    case 9:
        if (--net_menu_timers.t.count > 0)
            break;
        game_reset_flags_and_state();
        screen_fade_clear();
        menu_spawn_diagonal_sprites();
        net_lobby_wait_frames = 0;
        profile_state_0c30540e = 0;
        menu_dialog_open_with_cursor(net_menu_timers.h.v[CHOICE],
                                     (unsigned char *)&profile_state_0c30540e);
        net_menu_timers.h.v[FLAG]++;
    case 10:
        if (++net_lobby_wait_frames < 32)
            break;
        net_menu_timers.h.v[FLAG]++;
    case 11:
        menu_adjust_value_with_sound((unsigned char *)&profile_state_0c30540e, 1, 2);
        if (!menu_buttons_pressed(257))
            break;
        audio_play_player_sound(0, 3);
        net_lobby_wait_frames = 16;
        net_menu_timers.h.v[FLAG]++;
        break;
    case 12:
        if (--net_lobby_wait_frames > 0)
            break;
        screen_fade_out_start(0xff000000, 0, 20);
        net_lobby_wait_frames = 20;
        net_menu_timers.h.v[FLAG]++;
        break;
    case 13:
        if (--net_lobby_wait_frames > 0)
            break;
        if (profile_state_0c30540e == 0)
            menu_reset_state_only(1);
        else
            net_boot_request_return_menu();
        break;
    }
}

void net_boot_utility_menu_flow(void)
{
    short key;

    switch (net_menu_timers.h.v[FLAG]) {
    case 0:
        screen_fade_in_start(0xff000000, 0, 20);
        net_menu_timers.t.timer[0] = 0;
        net_menu_timers.h.v[FLAG]++;
        game_reset_flags_and_state();
        memset(net_boot_menu_work, 0, 32);
        menu_spawn_secondary_confirm_sprites(&net_menu_timers.h.v[CHOICE]);
    case 1:
        if (net_menu_timers.t.timer[0] < 20) {
            net_menu_timers.t.timer[0]++;
            break;
        }
        menu_adjust_value_with_sound(&net_menu_timers.h.v[CHOICE], 2, 2);
        if ((key = menu_buttons_pressed(64))) {
            audio_play_player_sound(key - 1, 4);
            net_menu_timers.h.v[FLAG] = 3;
            net_menu_timers.h.v[CHOICE] = 2;
            net_menu_timers.t.timer[0] = 0;
            screen_fade_out_start(0xff000000, 0, 20);
            return;
        }
        if ((key = menu_buttons_pressed(257))) {
            audio_play_player_sound(key - 1, 3);
            switch (net_menu_timers.h.v[CHOICE]) {
            case 0:
            case 1:
            case 2:
                net_menu_timers.h.v[FLAG]++;
                net_menu_timers.t.timer[0] = 0;
                break;
            }
        }
        break;
    case 2:
        if (++net_menu_timers.t.timer[0] < 16)
            break;
        net_menu_timers.t.timer[0] = 0;
        net_menu_timers.h.v[FLAG] = 3;
        screen_fade_out_start(0xff000000, 0, 20);
    case 3:
        if (++net_menu_timers.t.timer[0] < 20)
            break;
        switch (net_menu_timers.h.v[CHOICE]) {
        case 2:
            net_menu_timers.h.v[STEP] = 0;
            net_menu_timers.h.v[FLAG] = 0;
            break;
        case 0:
        case 1:
            net_menu_timers.h.v[FLAG]++;
            net_menu_timers.h.v[PHASE] = 0;
            break;
        }
        break;
    case 4:
        net_boot_utility_menu_handlers[net_menu_timers.h.v[CHOICE]]();
        break;
    }
}

void net_boot_backup_edit_flow(void)
{
    switch (net_menu_timers.h.v[PHASE]) {
    case 0:
        net_menu_timers.h.v[PHASE]++;
        game_reset_flags_and_state();
        memset(net_boot_menu_work, 0, 32);
    case 1:
        switch (backup_editor_menu_update(net_boot_menu_work)) {
        case 1:
            net_menu_timers.h.v[SUB] = 1;
            net_menu_timers.h.v[FLAG] = 0;
            net_menu_timers.h.v[CHOICE] = net_menu_timers.h.v[PHASE] = 0;
            break;
        case 2:
            net_menu_timers.h.v[FLAG] = 0;
            net_menu_timers.h.v[PHASE] = 0;
            break;
        }
        break;
    }
}

void net_boot_currency_transfer_flow(void)
{
    int result;

    switch (net_menu_timers.h.v[PHASE]) {
    case 0:
        net_menu_timers.h.v[PHASE]++;
        game_reset_flags_and_state();
        memset(net_boot_menu_work, 0, 32);
        save_profile_backup_to_shadow();
    case 1:
        switch (menu_currency_transfer_update(net_boot_menu_work)) {
        case 1:
            net_menu_timers.h.v[PHASE]++;
            break;
        case 2:
            net_menu_timers.h.v[FLAG] = 0;
            net_menu_timers.h.v[PHASE] = 0;
            break;
        }
        break;
    case 2:
        game_reset_flags_and_state();
        menu_spawn_diagonal_sprites();
        screen_fade_in_start(0xff000000, 0, 20);
        net_menu_timers.t.timer[0] = 140;
        menu_dialog_open_message(34);
        net_menu_timers.h.v[PHASE]++;
        save_profile_pack_buffer();
        vmu_save_flow_reset_state();
    case 3:
        if (--net_menu_timers.t.timer[0] > 0)
            break;
        net_menu_timers.h.v[PHASE]++;
    case 4:
        result = vmu_save_flow_auto_update();
        if (result == 0)
            break;
        if (result == 1) {
            net_menu_timers.h.v[FLAG] = 0;
            net_menu_timers.h.v[PHASE] = 0;
        } else if (result == -3) {
            save_profile_restore_from_shadow();
            net_boot_request_exit();
        }
        break;
    }
}

int net_boot_compare_console_id(unsigned char *id)
{
    int i;

    i = 0;
    do {
        if (*id != net_console_id[i])
            return 1;
    } while (id++, ++i < 6);
    return 0;
}

void net_boot_debug_menu_flow(void)
{
    short key;

    switch (net_menu_timers.h.v[STEP]) {
    case 0:
        if (menu_buttons_pressed(0x2000)) {
            if (net_menu_timers.h.v[SUB] == 0)
                net_menu_timers.h.v[SUB] = 4;
            else
                net_menu_timers.h.v[SUB]--;
        } else if (menu_buttons_pressed(0x1000)) {
            if (net_menu_timers.h.v[SUB] == 4)
                net_menu_timers.h.v[SUB] = 0;
            else
                net_menu_timers.h.v[SUB]++;
        }
        debug_text_set_cursor(3, 10);
        debug_text_printf(net_boot_debug_menu_format, net_menu_timers.h.v[SUB]);
        if ((key = menu_buttons_pressed(257))) {
            audio_play_player_sound(key - 1, 3);
            net_menu_timers.h.v[STEP]++;
        }
        break;
    case 1:
        net_menu_timers.h.v[STEP]++;
        game_reset_flags_and_state();
        stage_light_fog_apply_scene_mode(3, 0);
        screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0xff000000;
        break;
    default:
        switch (net_menu_timers.h.v[SUB]) {
        case 0:
            debug_lobby_room_list_tick();
            break;
        case 1:
            debug_menu_empty_handler();
            break;
        case 2:
            test_text_screen_tick();
            break;
        case 3:
            rank_result_preview_state_update();
            break;
        case 4:
            debug_voice_bank_browser_tick();
            break;
        }
        break;
    }
    if ((key = menu_buttons_equal_held(321))) {
        audio_play_player_sound(key - 1, 4);
        scene_fade_start(5);
        net_menu_init(1);
    }
}
