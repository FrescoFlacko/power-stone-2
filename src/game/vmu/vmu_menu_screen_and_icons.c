/* @unit 0c0fe108-0c0ffcf8 @fill 00 -extra=a=400 */
#include "ps2_vmu.h"
typedef VmuMenuState MenuState;

typedef struct {
    char pad[0xb4];
    float x, y, z;
} ScreenObject;

extern MenuState vmu_menu_state;
extern signed char game_settings;

extern int menu_input_slot_is_active(int);
extern int mode_menu_find_pad_pressed(int);
extern void audio_play_player_sound(int, int);
extern int menu_input_slot_has_flags(int, int);
extern int vmu_ready_slot_mask(void);
extern int vmu_five_free_blocks_mask(void);
extern int vmu_save_slot_mask(void);
extern int vmu_net_slot_mask(void);
extern int vmu_ready_save_capacity_mask(void);
extern int vmu_slot_flag28_mask(void);
extern int vmu_slot_flag40_mask(void);
extern int vmu_slot_flag32_mask(void);
extern int vmu_slot_flag36_mask(void);
extern int vmu_six_free_blocks_mask(void);
extern int vmu_ready_slots_min5_blocks_mask(void);
extern void mode_menu_set_ready_and_step(void);
extern void scene_fade_start(int);
extern void rtc_server_mode_set_if_clear(void);
extern void net_menu_open_top(int);
extern void *memset(void *, int, int);

void vmu_menu_set_object_scale(ScreenObject *object, float scale)
{
    object->x = object->y = object->z = scale;
}

int vmu_menu_poll_active_ports_mask(void)
{
    int active = 0;
    int port;
    for (port = 0; port < 4; port++) {
        if (menu_input_slot_is_active(port))
            active |= 1 << port;
    }
    return active;
}

int vmu_menu_read_port_input_unlocked(int port)
{
    int state;
    if ((state = mode_menu_find_pad_pressed(port)) != 0 && vmu_menu_state.locked == 0)
        return state;
    return 0;
}

void vmu_menu_set_input_locked(int locked)
{
    vmu_menu_state.locked = locked;
}

void vmu_menu_update_setting_vertical(void)
{
    int port;
    for (port = 0; port < 4; port++) {
        if (menu_input_slot_has_flags(port, 0x2000)) {
            vmu_menu_state.setting--;
            if (vmu_menu_state.setting < 0)
                vmu_menu_state.setting = 4;
            if (game_settings) {
                if (vmu_menu_state.setting == 3)
                    vmu_menu_state.setting--;
            }
            audio_play_player_sound(port, 6);
        } else if (menu_input_slot_has_flags(port, 0x1000)) {
            vmu_menu_state.setting++;
            if (vmu_menu_state.setting > 4)
                vmu_menu_state.setting = 0;
            if (game_settings) {
                if (vmu_menu_state.setting == 3)
                    vmu_menu_state.setting++;
            }
            audio_play_player_sound(port, 6);
        }
    }
}

void vmu_menu_toggle_setting_extremes(void)
{
    int port;
    for (port = 0; port < 4; port++) {
        if (menu_input_slot_has_flags(port, 0x2000)) {
            if (vmu_menu_state.setting == 0)
                vmu_menu_state.setting = 4;
            else
                vmu_menu_state.setting = 0;
            audio_play_player_sound(port, 6);
        } else if (menu_input_slot_has_flags(port, 0x1000)) {
            if (vmu_menu_state.setting == 0)
                vmu_menu_state.setting = 4;
            else
                vmu_menu_state.setting = 0;
            audio_play_player_sound(port, 6);
        }
    }
}

void vmu_menu_seek_valid_slot(int step)
{
    int i;
    int found = 0;
    if (vmu_menu_state.slot < 0)
        vmu_menu_state.slot = 0;
    for (i = 0; i < 8; i++) {
        if ((1 << vmu_menu_state.slot) & vmu_menu_state.ready_mask) {
            found = 1;
            break;
        }
        vmu_menu_state.slot += step;
        if (vmu_menu_state.slot > 7)
            vmu_menu_state.slot = 0;
        else if (vmu_menu_state.slot < 0)
            vmu_menu_state.slot = 7;
    }
    if (found) {
        vmu_menu_state.group = vmu_menu_state.slot >> 1;
    } else {
        vmu_menu_state.group = -1;
        vmu_menu_state.slot = -1;
    }
}

void vmu_menu_refresh_slot_masks(void)
{
    vmu_menu_state.ready_mask = vmu_ready_slot_mask();
    vmu_menu_state.free5_mask = vmu_five_free_blocks_mask();
    vmu_menu_state.save_mask = vmu_save_slot_mask();
    vmu_menu_state.net_mask = vmu_net_slot_mask();
    vmu_menu_state.capacity_mask = vmu_ready_save_capacity_mask();
    vmu_menu_state.flag28_mask = vmu_slot_flag28_mask();
    vmu_menu_state.flag40_mask = vmu_slot_flag40_mask();
    vmu_menu_state.flag32_mask = vmu_slot_flag32_mask();
    vmu_menu_state.flag36_mask = vmu_slot_flag36_mask();
    vmu_menu_state.free6_mask = vmu_six_free_blocks_mask();
    vmu_menu_state.min5_mask = vmu_ready_slots_min5_blocks_mask();
}

void vmu_menu_clear_slot_masks(void)
{
    vmu_menu_state.ready_mask = 0;
    vmu_menu_state.free5_mask = 0;
    vmu_menu_state.save_mask = 0;
    vmu_menu_state.net_mask = 0;
    vmu_menu_state.capacity_mask = 0;
    vmu_menu_state.flag28_mask = 0;
    vmu_menu_state.flag40_mask = 0;
    vmu_menu_state.flag32_mask = 0;
    vmu_menu_state.flag36_mask = 0;
    vmu_menu_state.free6_mask = 0;
    vmu_menu_state.min5_mask = 0;
}

void vmu_menu_update_slot_horizontal(void)
{
    int port;
    for (port = 0; port < 4; port++) {
        int previous = vmu_menu_state.slot;
        if (menu_input_slot_has_flags(port, 0x800)) {
            vmu_menu_state.slot--;
            if (vmu_menu_state.slot < 0)
                vmu_menu_state.slot = 7;
            vmu_menu_seek_valid_slot(-1);
        } else if (menu_input_slot_has_flags(port, 0x400)) {
            vmu_menu_state.slot++;
            if (vmu_menu_state.slot > 7)
                vmu_menu_state.slot = 0;
            vmu_menu_seek_valid_slot(1);
        }
        if (previous != vmu_menu_state.slot)
            audio_play_player_sound(port, 5);
    }
    vmu_menu_seek_valid_slot(1);
}

void vmu_menu_dispatch_screen_exit(void)
{
    rtc_server_mode_set_if_clear();
    switch (vmu_menu_state.screen) {
    case 0:
    case 1:
        mode_menu_set_ready_and_step();
        break;
    case 2:
        scene_fade_start(1);
        break;
    case 3:
    default:
        mode_menu_set_ready_and_step();
        break;
    case 4:
        net_menu_open_top(0);
        break;
    case 5:
        net_menu_open_top(2);
        break;
    case 6:
        net_menu_open_top(0);
        break;
    }
}

void vmu_menu_reset_state_for_screen(int screen)
{
    memset(&vmu_menu_state, 0, 0x80);
    vmu_menu_state.screen = screen;
}

typedef struct {
    int type;
    int yes;
    int no;
    int pad[2];
} MenuMessage;
typedef struct {
    int word[4];
} Quad;
typedef struct {
    char pad0[20];
    Quad layout;
} Part;
typedef struct Icon Icon;
struct Icon {
    signed char active, hidden, kind, player;
    void (*callback)(Icon *);
    char pad8[12];
    signed char state, step, phase;
    char pad23[5];
    short selected;
    char pad30[10];
    float x, y, z;
    char pad52[0xa8 - 52];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[2];
    float alpha;
    float sx, sy, sz;
    int count;
    Part *parts[8];
};

extern MenuMessage vmu_menu_messages[];
extern int vmu_slot_icon_models[4][2][3];
extern Quad vmu_menu_overlay_layouts[];
extern int vmu_menu_overlay_layout_indices[2][4][6];
extern unsigned int screen_clear_colors[3];
extern int menu_model_bank;

extern void object_system_reset_all(void);
extern void camera_all_slots_reset_defaults(void);
extern void resource_scene_bank_dispatch(int);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void screen_fade_in_start(int, int, int);
extern void ui_spawn_idle_overlay(void);
extern void rtc_server_mode_clear_if_set(void);
extern void vmu_menu_label_spawn(int);
extern void vmu_menu_cursor_spawn(void);
extern void vmu_menu_caption_spawn(void);
extern void menu_label_spawn_with_numbers(int);
extern int vmu_load_game_data_step(int);
extern int vmu_load_minigame_step(int);
extern int vmu_save_game_data_step(int);
extern int vmu_update_minigame_step(int);
extern int vmu_install_minigame_step(int);
extern int vmu_download_file_import_step(int);
extern int vmu_download_file_delete_step(int);
extern int vmu_save_extra_image_step(int);
extern int vmu_load_extra_image_step(int);
extern int vmu_reset_and_save_tick(int);
extern void object_list_update_all(int);
extern void anim_blend_object_list_poses(int);
extern void anim_list_compose_model_channels(int);
extern int model_bank_get_part_count(int, int);
extern Icon *object_create_with_initializer(int, int, int);
extern void model_bank_bind_object_parts(Icon *, int, int);
extern void object_destroy_and_unlink(Icon *);

void vmu_menu_slot_icons_spawn(void);

#define vmu vmu_menu_state
#define SLOT_BIT (1 << vmu.target)
#define MESSAGE vmu_menu_messages[vmu.message]

void vmu_menu_screen_update(void)
{
    int button;
    int available;
    int result;

    switch (vmu.seq[0]) {
    case 0:
        vmu.seq[0]++;
        object_system_reset_all();
        camera_all_slots_reset_defaults();
        resource_scene_bank_dispatch(27);
        stage_light_fog_apply_scene_mode(3, 0);
        screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0xff000000;
        screen_fade_in_start(-1, 0, 30);
        ui_spawn_idle_overlay();
        rtc_server_mode_clear_if_set();
        vmu.seq[1] = 0;
        vmu_menu_slot_icons_spawn();
        vmu_menu_label_spawn(0);
        vmu_menu_label_spawn(1);
        vmu_menu_cursor_spawn();
        vmu_menu_caption_spawn();
        vmu_menu_set_input_locked(40);
        switch (vmu.screen) {
        case 0:
            vmu.seq[1] = 0;
            vmu.selection = 0;
            vmu.profile = 0;
            break;
        case 1:
            vmu.seq[1] = 2;
            vmu.selection = 1;
            vmu.setting = 0;
            vmu.previous = -1;
            vmu.seq[2] = 1;
            vmu.message = 7;
            vmu.profile = 0;
            break;
        case 2:
        case 3:
            vmu.seq[1] = 2;
            vmu.selection = 1;
            vmu.setting = 0;
            vmu.previous = -1;
            vmu.seq[2] = 1;
            vmu.message = 6;
            vmu.profile = 0;
            break;
        case 4:
            vmu.seq[1] = 1;
            vmu.selection = 1;
            vmu.setting = 0;
            vmu.previous = 5;
            vmu.seq[2] = 0;
            vmu.profile = 0;
            break;
        case 5:
            vmu.seq[1] = 1;
            vmu.selection = 1;
            vmu.setting = 0;
            vmu.previous = 5;
            vmu.seq[2] = 1;
            vmu.message = 31;
            vmu.profile = 1;
            break;
        case 6:
            vmu.seq[1] = 1;
            vmu.selection = 1;
            vmu.setting = 0;
            vmu.previous = 5;
            vmu.seq[2] = 1;
            vmu.message = 25;
            vmu.profile = 2;
            break;
        case 7:
            vmu.seq[1] = 2;
            vmu.selection = 1;
            vmu.setting = 0;
            vmu.previous = 6;
            vmu.seq[2] = 1;
            vmu.message = 7;
            vmu.profile = 0;
            break;
        }
        if ((available = vmu_ready_slot_mask()) != -1) {
            vmu.port_mask = vmu_menu_poll_active_ports_mask();
            vmu.ready_mask = available;
            vmu_menu_update_slot_horizontal();
        }
    }
    if (vmu.locked > 0)
        vmu.locked--;
    switch (vmu.seq[1]) {
    case 0:
        if ((available = vmu_ready_slot_mask()) != -1) {
            vmu.port_mask = vmu_menu_poll_active_ports_mask();
            vmu.ready_mask = available;
            vmu_menu_update_setting_vertical();
            vmu.previous = vmu.setting;
            vmu_menu_update_slot_horizontal();
            if (available && (button = vmu_menu_read_port_input_unlocked(257)) != 0 &&
                vmu.setting != 4) {
                vmu_menu_set_input_locked(20);
                vmu.seq[1] = 2;
                vmu.seq[2] = 0;
                vmu.previous = -1;
                vmu.target = vmu.slot;
                audio_play_player_sound(button - 1, 3);
                break;
            }
            if ((button = vmu_menu_read_port_input_unlocked(64)) != 0) {
                vmu_menu_set_input_locked(20);
                if (vmu.setting != 4) {
                    vmu.setting = 4;
                    audio_play_player_sound(button - 1, 6);
                } else {
                    audio_play_player_sound(button - 1, 4);
                    vmu_menu_dispatch_screen_exit();
                }
                break;
            }
            if ((button = vmu_menu_read_port_input_unlocked(257)) != 0 && vmu.setting == 4) {
                vmu_menu_set_input_locked(20);
                audio_play_player_sound(button - 1, 3);
                vmu_menu_dispatch_screen_exit();
            }
        }
        break;
    case 1:
        if ((available = vmu_ready_slot_mask()) != -1) {
            vmu.port_mask = vmu_menu_poll_active_ports_mask();
            vmu.ready_mask = available;
            if (vmu.setting != 4)
                vmu.setting = 0;
            vmu_menu_toggle_setting_extremes();
            if (vmu.setting == 0)
                vmu.previous = 5;
            else
                vmu.previous = 4;
            vmu_menu_update_slot_horizontal();
            if (available && (button = vmu_menu_read_port_input_unlocked(257)) != 0 &&
                vmu.setting != 4) {
                vmu_menu_set_input_locked(20);
                vmu.seq[1] = 2;
                vmu.seq[2] = 0;
                vmu.previous = -1;
                vmu.target = vmu.slot;
                audio_play_player_sound(button - 1, 3);
                switch (vmu.profile) {
                case 1:
                    vmu.setting = 6;
                    break;
                case 2:
                    vmu.setting = 5;
                    break;
                }
            }
            if ((button = vmu_menu_read_port_input_unlocked(64)) != 0) {
                vmu_menu_set_input_locked(20);
                if (vmu.setting != 4) {
                    vmu.setting = 4;
                    audio_play_player_sound(button - 1, 6);
                } else {
                    audio_play_player_sound(button - 1, 4);
                    vmu_menu_dispatch_screen_exit();
                }
                break;
            }
            if ((button = vmu_menu_read_port_input_unlocked(257)) != 0 && vmu.setting == 4) {
                vmu_menu_set_input_locked(20);
                audio_play_player_sound(button - 1, 3);
                vmu_menu_dispatch_screen_exit();
            }
        }
        break;
    case 2:
        switch (vmu.seq[2]) {
        case 0:
            if ((available = vmu_ready_slot_mask()) == -1)
                vmu_menu_clear_slot_masks();
            else
                vmu_menu_refresh_slot_masks();
            switch (vmu.setting) {
            case 0:
                if (vmu.save_mask >= 0 && (SLOT_BIT & vmu.save_mask)) {
                    vmu.message = 2;
                    break;
                }
                if (vmu.free5_mask >= 0) {
                    if (SLOT_BIT & vmu.free5_mask) {
                        vmu.message = 1;
                        break;
                    } else {
                        vmu.message = 0;
                        break;
                    }
                } else
                    vmu.message = 5;
                break;
            case 1:
                if (vmu.save_mask >= 0 && (SLOT_BIT & vmu.save_mask)) {
                    vmu.message = 16;
                    break;
                } else {
                    vmu.message = 15;
                    break;
                }
                break;
            case 2:
                if (vmu.flag28_mask >= 0 && (SLOT_BIT & vmu.flag28_mask))
                    vmu.message = 9;
                else if (vmu.capacity_mask >= 0) {
                    if (SLOT_BIT & vmu.capacity_mask)
                        vmu.message = 11;
                    else if (vmu.net_mask >= 0 && (SLOT_BIT & vmu.net_mask)) {
                        vmu.message = 11;
                        break;
                    } else {
                        vmu.message = 8;
                        break;
                    }
                } else {
                    vmu.message = 14;
                    break;
                }
                break;
            case 3:
                if (vmu.save_mask >= 0 && (SLOT_BIT & vmu.flag40_mask)) {
                    vmu.message = 36;
                    break;
                } else {
                    vmu.message = 41;
                    break;
                }
                break;
            case 5:
                if ((available = vmu_ready_slot_mask()) == -1)
                    vmu_menu_clear_slot_masks();
                else
                    vmu_menu_refresh_slot_masks();
                if (vmu.flag32_mask >= 0) {
                    if (SLOT_BIT & vmu.flag32_mask) {
                        vmu.message = 26;
                        break;
                    }
                } else {
                    vmu.message = 29;
                    break;
                }
                if (vmu.free6_mask >= 0) {
                    if (!(SLOT_BIT & vmu.free6_mask)) {
                        vmu.message = 24;
                        break;
                    }
                } else {
                    vmu.message = 29;
                    break;
                }
                vmu.message = 25;
                break;
            case 6:
                if ((available = vmu_ready_slot_mask()) == -1)
                    vmu_menu_clear_slot_masks();
                else
                    vmu_menu_refresh_slot_masks();
                if (vmu.flag36_mask >= 0) {
                    if (SLOT_BIT & vmu.flag36_mask) {
                        vmu.message = 32;
                        break;
                    }
                } else {
                    vmu.message = 35;
                    break;
                }
                if (vmu.min5_mask >= 0) {
                    if (!(SLOT_BIT & vmu.min5_mask)) {
                        vmu.message = 30;
                        break;
                    }
                } else {
                    vmu.message = 35;
                    break;
                }
                vmu.message = 31;
                break;
            }
            vmu.seq[2]++;
        case 1:
            vmu_menu_label_spawn(2);
            vmu.seq[2]++;
        case 2:
            menu_label_spawn_with_numbers(vmu.message);
            vmu.seq[2]++;
            vmu.seq[3] = 0;
        case 3:
            available = vmu_ready_slot_mask();
            switch (MESSAGE.type) {
            case 0:
                if ((button = vmu_menu_read_port_input_unlocked(0x83cf)) != 0) {
                    vmu_menu_set_input_locked(20);
                    if (vmu.selection) {
                        vmu.seq[1] = 1;
                        vmu.seq[2] = 0;
                        vmu.previous = 5;
                    } else {
                        vmu.seq[1] = 0;
                        vmu.seq[2] = 0;
                    }
                    audio_play_player_sound(button - 1, 4);
                }
                break;
            case 1:
                if ((button = vmu_menu_read_port_input_unlocked(0x83cf)) != 0) {
                    vmu_menu_set_input_locked(20);
                    audio_play_player_sound(button - 1, 3);
                    if (vmu.screen) {
                        vmu_menu_dispatch_screen_exit();
                    } else if (vmu.selection) {
                        vmu.seq[1] = 1;
                        vmu.seq[2] = 0;
                        vmu.previous = 5;
                    } else {
                        vmu.seq[1] = 0;
                        vmu.seq[2] = 0;
                    }
                }
                break;
            case 2:
                if ((button = vmu_menu_read_port_input_unlocked(0x83cf)) != 0) {
                    vmu_menu_set_input_locked(20);
                    vmu.message = MESSAGE.yes;
                    vmu.seq[2] = 2;
                    audio_play_player_sound(button - 1, 3);
                }
                break;
            case 16:
                if ((button = vmu_menu_read_port_input_unlocked(64)) != 0) {
                    vmu_menu_set_input_locked(20);
                    if (vmu.selection) {
                        vmu.seq[1] = 1;
                        vmu.seq[2] = 0;
                        vmu.previous = 5;
                    } else {
                        vmu.seq[1] = 0;
                        vmu.seq[2] = 0;
                    }
                    audio_play_player_sound(button - 1, 4);
                } else if ((button = vmu_menu_read_port_input_unlocked(257)) != 0) {
                    vmu_menu_set_input_locked(20);
                    vmu.seq[2] = 2;
                    vmu.message = MESSAGE.yes;
                    audio_play_player_sound(button - 1, 3);
                }
                break;
            case 17:
                if ((button = vmu_menu_read_port_input_unlocked(64)) != 0) {
                    vmu_menu_set_input_locked(20);
                    vmu_menu_dispatch_screen_exit();
                    audio_play_player_sound(button - 1, 4);
                } else if ((button = vmu_menu_read_port_input_unlocked(257)) != 0) {
                    vmu_menu_set_input_locked(20);
                    vmu.seq[1] = 1;
                    vmu.seq[2] = 0;
                    vmu.previous = 5;
                    audio_play_player_sound(button - 1, 3);
                }
                break;
            case 18:
                if ((button = vmu_menu_read_port_input_unlocked(64)) != 0) {
                    vmu_menu_set_input_locked(20);
                    if (vmu.selection) {
                        vmu.seq[1] = 1;
                        vmu.seq[2] = 0;
                        vmu.previous = 5;
                    } else {
                        vmu.seq[1] = 0;
                        vmu.seq[2] = 0;
                    }
                    audio_play_player_sound(button - 1, 4);
                } else if ((button = vmu_menu_read_port_input_unlocked(257)) != 0) {
                    vmu_menu_set_input_locked(20);
                    audio_play_player_sound(button - 1, 3);
                    vmu.seq[2] = 2;
                    if ((available = vmu_ready_slot_mask()) == -1)
                        vmu_menu_clear_slot_masks();
                    else
                        vmu_menu_refresh_slot_masks();
                    if (vmu.free5_mask >= 0) {
                        if (!(SLOT_BIT & vmu.free5_mask)) {
                            vmu.message = 0;
                            break;
                        }
                    } else {
                        vmu.message = 5;
                        break;
                    }
                    if (vmu.capacity_mask >= 0) {
                        if (!(SLOT_BIT & vmu.capacity_mask) &&
                            (vmu.net_mask < 0 || !(SLOT_BIT & vmu.net_mask))) {
                            vmu.message = 8;
                            break;
                        }
                    } else {
                        vmu.message = 14;
                        break;
                    }
                    if (vmu.save_mask >= 0) {
                        if (SLOT_BIT & vmu.save_mask) {
                            vmu.message = 21;
                            break;
                        }
                    } else {
                        vmu.message = 5;
                        break;
                    }
                    vmu.message = 22;
                }
                break;
            case 19:
                if ((button = vmu_menu_read_port_input_unlocked(64)) != 0) {
                    vmu_menu_set_input_locked(20);
                    if (vmu.selection) {
                        vmu.seq[1] = 1;
                        vmu.seq[2] = 0;
                        vmu.previous = 5;
                    } else {
                        vmu.seq[1] = 0;
                        vmu.seq[2] = 0;
                    }
                    audio_play_player_sound(button - 1, 4);
                } else if ((button = vmu_menu_read_port_input_unlocked(257)) != 0) {
                    vmu_menu_set_input_locked(20);
                    audio_play_player_sound(button - 1, 3);
                    vmu.seq[2] = 2;
                    if ((available = vmu_ready_slot_mask()) == -1)
                        vmu_menu_clear_slot_masks();
                    else
                        vmu_menu_refresh_slot_masks();
                    if (vmu.free5_mask >= 0) {
                        if (!(SLOT_BIT & vmu.free5_mask)) {
                            vmu.message = 0;
                            break;
                        }
                    } else {
                        vmu.message = 5;
                        break;
                    }
                    if (vmu.save_mask >= 0) {
                        if (SLOT_BIT & vmu.save_mask) {
                            vmu.message = 2;
                            break;
                        }
                    } else {
                        vmu.message = 5;
                        break;
                    }
                    vmu.message = 3;
                }
                break;
            case 32:
                switch (vmu.seq[3]) {
                case 0:
                    vmu.seq[3]++;
                    if (available == -1 || !(SLOT_BIT & available)) {
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                case 1:
                    switch (vmu_load_game_data_step(vmu.target)) {
                    case -1:
                        break;
                    case 0:
                        if (SLOT_BIT & vmu.net_mask)
                            vmu.seq[3]++;
                        else {
                            vmu.message = MESSAGE.yes;
                            vmu.seq[2] = 2;
                        }
                        break;
                    default:
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                    break;
                case 2:
                    vmu.seq[3]++;
                    if (available == -1 || !(SLOT_BIT & available)) {
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                case 3:
                    switch (vmu_load_minigame_step(vmu.target)) {
                    case -1:
                        break;
                    case 0:
                        vmu.message = MESSAGE.yes;
                        vmu.seq[2] = 2;
                        break;
                    default:
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                    break;
                }
                break;
            case 33:
                switch (vmu.seq[3]) {
                case 0:
                    vmu.seq[3]++;
                    if (available == -1 || !(SLOT_BIT & available)) {
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                case 1:
                    switch (vmu_save_game_data_step(vmu.target)) {
                    case -1:
                        break;
                    case 0:
                        if (vmu.net_mask >= 0 && (SLOT_BIT & vmu.net_mask))
                            vmu.seq[3]++;
                        else {
                            vmu.message = MESSAGE.yes;
                            vmu.seq[2] = 2;
                        }
                        break;
                    default:
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                    break;
                case 2:
                    vmu.seq[3]++;
                    if (available == -1) {
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    } else {
                        vmu_menu_refresh_slot_masks();
                        if (!(SLOT_BIT & available)) {
                            vmu.message = MESSAGE.no;
                            vmu.seq[2] = 2;
                            break;
                        }
                    }
                case 3:
                    switch (vmu_update_minigame_step(vmu.target)) {
                    case -1:
                        break;
                    case 0:
                        vmu.message = MESSAGE.yes;
                        vmu.seq[2] = 2;
                        break;
                    default:
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                    break;
                }
                break;
            case 34:
                switch (vmu.seq[3]) {
                case 0:
                    vmu.seq[3]++;
                    if (available == -1 || !(SLOT_BIT & available)) {
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                case 1:
                    switch (vmu_save_game_data_step(vmu.target)) {
                    case -1:
                        break;
                    case 0:
                        vmu.message = MESSAGE.yes;
                        vmu.seq[2] = 2;
                        if ((available = vmu_ready_slot_mask()) == -1)
                            vmu_menu_clear_slot_masks();
                        else
                            vmu_menu_refresh_slot_masks();
                        if (vmu.capacity_mask >= 0) {
                            if (!(SLOT_BIT & vmu.capacity_mask)) {
                                if (vmu.net_mask >= 0 && (SLOT_BIT & vmu.net_mask)) {
                                    vmu.message = 12;
                                    break;
                                } else {
                                    vmu.message = 8;
                                    break;
                                }
                            }
                        } else {
                            vmu.message = 14;
                            break;
                        }
                        if (vmu.flag28_mask >= 0 && (SLOT_BIT & vmu.flag28_mask))
                            vmu.message = 9;
                        else
                            vmu.message = 12;
                        break;
                    default:
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                    break;
                }
                break;
            case 35:
                switch (vmu.seq[3]) {
                case 0:
                    vmu.seq[3]++;
                    if (available == -1) {
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    } else {
                        vmu_menu_refresh_slot_masks();
                        if (!(SLOT_BIT & available)) {
                            vmu.message = MESSAGE.no;
                            vmu.seq[2] = 2;
                            break;
                        }
                    }
                    if (vmu.net_mask >= 0 && (SLOT_BIT & vmu.net_mask))
                        vmu.seq[3] = 2;
                case 1:
                case 2:
                    if (vmu.seq[3] == 1)
                        result = vmu_install_minigame_step(vmu.target);
                    else
                        result = vmu_update_minigame_step(vmu.target);
                    switch (result) {
                    case -1:
                        break;
                    case 0:
                        vmu.message = MESSAGE.yes;
                        vmu.seq[2] = 2;
                        break;
                    default:
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                    break;
                }
                break;
            case 36:
                switch (vmu.seq[3]) {
                case 0:
                    vmu.seq[3]++;
                    if (available == -1 || !(SLOT_BIT & available)) {
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                case 1:
                    switch (vmu_download_file_import_step(vmu.target)) {
                    case -1:
                        break;
                    case 0:
                        vmu.seq[3]++;
                        break;
                    default:
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                    break;
                case 2:
                    switch (vmu_download_file_delete_step(vmu.target)) {
                    case -1:
                        break;
                    case 0:
                        vmu.message = MESSAGE.yes;
                        vmu.seq[2] = 2;
                        break;
                    default:
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                    break;
                }
                break;
            case 37:
                switch (vmu.seq[3]) {
                case 0:
                    vmu.seq[3]++;
                    if (available == -1 || !(SLOT_BIT & available)) {
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                case 1:
                    switch (vmu_save_extra_image_step(vmu.target)) {
                    case -1:
                        break;
                    case 0:
                        vmu.message = MESSAGE.yes;
                        vmu.seq[2] = 2;
                        break;
                    default:
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                    break;
                }
                break;
            case 38:
                switch (vmu.seq[3]) {
                case 0:
                    vmu.seq[3]++;
                    if (available == -1 || !(SLOT_BIT & available)) {
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                case 1:
                    switch (vmu_load_extra_image_step(vmu.target)) {
                    case -1:
                        break;
                    case 0:
                        vmu.message = MESSAGE.yes;
                        vmu.seq[2] = 2;
                        break;
                    default:
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                    break;
                }
                break;
            case 39:
                switch (vmu.seq[3]) {
                case 0:
                    vmu.seq[3]++;
                    if (available == -1 || !(SLOT_BIT & available)) {
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                case 1:
                    switch (vmu_reset_and_save_tick(vmu.target)) {
                    case -1:
                        break;
                    case 0:
                        vmu.message = MESSAGE.yes;
                        vmu.seq[2] = 2;
                        break;
                    default:
                        vmu.message = MESSAGE.no;
                        vmu.seq[2] = 2;
                        break;
                    }
                    break;
                }
                break;
            }
            break;
        }
        break;
    }
    object_list_update_all(5);
    anim_blend_object_list_poses(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
}

void vmu_menu_slot_icon_tick(Icon *icon)
{
    int selected;
    int idx;
    float base;

    switch (icon->state) {
    case 0:
        icon->state++;
        icon->step = 0;
        icon->selected = 0;
    }
    if (vmu.seq[1] == 1 || vmu.seq[1] == 0)
        base = 1.0f;
    else
        base = 0.5f;
    switch (icon->kind) {
    case 0:
    case 1:
        idx = icon->player * 2 + icon->kind;
        if (idx == vmu.slot)
            selected = 1;
        else
            selected = 0;
        if ((vmu.ready_mask >> (icon->player * 2 + icon->kind)) & 1)
            vmu_menu_set_object_scale((ScreenObject *)icon, base * 1.0f);
        else
            vmu_menu_set_object_scale((ScreenObject *)icon, base * 0.2f);
        if (icon->selected == selected)
            break;
        icon->selected = selected;
        model_bank_bind_object_parts(icon, vmu_slot_icon_models[icon->player][selected][icon->kind],
                                     menu_model_bank);
        switch (icon->player) {
        case 0:
            icon->x -= 210.0f;
            break;
        case 1:
            icon->x -= 70.0f;
            break;
        case 2:
            icon->x += 70.0f;
            break;
        case 3:
            icon->x += 210.0f;
            break;
        }
        break;
    case 2:
        if (icon->player == vmu.group)
            selected = 1;
        else
            selected = 0;
        if ((vmu.port_mask >> icon->player) & 1)
            vmu_menu_set_object_scale((ScreenObject *)icon, base * 1.0f);
        else
            vmu_menu_set_object_scale((ScreenObject *)icon, base * 0.2f);
        if (icon->selected == selected)
            break;
        icon->selected = selected;
        model_bank_bind_object_parts(icon, vmu_slot_icon_models[icon->player][selected][icon->kind],
                                     menu_model_bank);
        switch (icon->player) {
        case 0:
            icon->x -= 210.0f;
            break;
        case 1:
            icon->x -= 70.0f;
            break;
        case 2:
            icon->x += 70.0f;
            break;
        case 3:
            icon->x += 210.0f;
            break;
        }
        break;
    }
}

void vmu_menu_slot_icons_spawn(void)
{
    int player, kind;
    Icon *icon;

    for (player = 0; player < 4; player++) {
        for (kind = 0; kind < 3; kind++) {
            {
                int init = model_bank_get_part_count(vmu_slot_icon_models[player][0][kind],
                                                     menu_model_bank);
                if ((icon = object_create_with_initializer(5, 0, init))) {
                    model_bank_bind_object_parts(icon, vmu_slot_icon_models[player][0][kind],
                                                 menu_model_bank);
                    icon->visible = 1;
                    icon->fade = 527;
                    icon->s169 = 0x80;
                    icon->sx = icon->sy = icon->sz = 1.0f;
                    icon->hidden = -1;
                    icon->kind = kind;
                    icon->player = player;
                    icon->callback = vmu_menu_slot_icon_tick;
                    switch (icon->player) {
                    case 0:
                        icon->x -= 210.0f;
                        break;
                    case 1:
                        icon->x -= 70.0f;
                        break;
                    case 2:
                        icon->x += 70.0f;
                        break;
                    case 3:
                        icon->x += 210.0f;
                        break;
                    }
                }
            }
        }
    }
}

void vmu_menu_overlay_panel_tick(Icon *icon, float scale)
{
    int i;
    int set, variant;

    switch (icon->state) {
    case 0:
        icon->state++;
        icon->step = 0;
        icon->phase = 0;
    }
    switch (icon->kind) {
    case 0:
        scale = 1.0f;
        break;
    case 1:
        scale = 1.0f;
        if (game_settings == 0)
            set = 0;
        else
            set = 1;
        if (vmu.selection == 0)
            variant = 0;
        else
            variant = 2;
        if (vmu.seq[1] != 0 && vmu.seq[1] != 1)
            variant++;
        for (i = 0; i < icon->count; i++)
            icon->parts[i]->layout =
                vmu_menu_overlay_layouts[vmu_menu_overlay_layout_indices[set][variant][i]];
        break;
    case 2:
        if (vmu.seq[1] != 2) {
            object_destroy_and_unlink(icon);
            return;
        }
        scale = 1.0f;
        break;
    }
    switch (icon->step) {
    case 0:
        icon->step++;
    case 1:
        if (scale != icon->alpha)
            icon->alpha = icon->sx = icon->sy = icon->sz = scale;
        break;
    }
}
