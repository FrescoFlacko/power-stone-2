/* @unit 0c05e51c-0c05edf0 @fill 00 -extra=a=400 */
#include "ps2_main_state.h"
/* Debug mode menu: page dispatch, option rows, glyph rows and the mode setup. */
typedef struct {
    int a, b, c, d;
} Glyph;
typedef struct {
    int mode;
    char pad4[12];
    unsigned short held;
    char pad18[2];
    unsigned short pressed;
    char pad22[18];
} Pad;
typedef struct {
    char pad0[4];
    signed char state;
    signed char b5;
    unsigned char phase;
    unsigned char page;
    unsigned char step;
    unsigned char row;
    char pad10[28];
    signed char b38;
    char pad39[3];
    unsigned char b42;
    char pad43[4];
    signed char b47;
    char pad48[0x2a2 - 48];
    signed char b2a2;
    char pad2a3[2];
    signed char b2a5;
} Menu;
typedef struct {
    int v[3];
} Vec3i;
typedef struct {
    char pad0[2];
    signed char b2;
    char pad3[0x28 - 3];
    Vec3i v40;
    char pad34[0x3714 - 0x34];
    signed char b3714;
    char pad3715[0x3938 - 0x3715];
} Player;

extern SceneState scene_state;
#define scene_state (*(Menu *)&scene_state) /* this unit's view */
extern unsigned char scene_state_mode4[];
extern signed char debug_menu_open_flag;
extern Pad controller_port_inputs[];
extern int data_0c5426ec[];
#define data_0c5426ec ((Pad *)data_0c5426ec) /* this unit's view */
typedef struct {
    signed char o0, o1, o2, o3, o4, o5, o6, o7, o8, o9, o10, o11, o12, o13, o14, o15;
} Opt;
extern Opt game_settings;
typedef struct {
    signed char c0, c1, c2;
    char pad3[450 - 3];
    signed char c450, c451, c452;
} Cfg;
extern Cfg game_save_data;
extern unsigned int screen_clear_colors[3];
extern signed char location_test_build_flag;
extern GameState game_state;
extern Player player_table[];
typedef struct {
    char pad0[20];
    signed char b20;
    signed char b21;
    char pad22[0xa8 - 22];
    signed char ba8;
    char pada9[0xc0 - 0xa9];
    int wc0;
} Camera;
extern Camera stage_control;
extern int camera_request_presets[];
extern char debug_menu_cursor_text[];
extern Vec3i debug_test_round_player_positions[];
extern Glyph debug_menu_test_mode_texts[];
extern Glyph debug_menu_test_mode_items[];
extern Glyph debug_menu_exit_text[];
extern Glyph debug_menu_config1_texts[];
extern Glyph debug_menu_config1_items[];
extern Glyph debug_menu_country_values[];
extern Glyph debug_menu_panel_type_values[];
extern Glyph debug_on_off_labels[];
extern Glyph debug_option_value_glyphs[];
extern Glyph debug_menu_config2_texts[];
extern Glyph debug_menu_config2_items[];
extern Glyph debug_menu_hidden_char_values[];
extern Glyph debug_menu_hidden_stage_values[];
extern Glyph debug_menu_release_item_values[];
extern Glyph debug_menu_game_mode_values[];
extern Glyph debug_menu_extra_option_values[];
extern Glyph debug_menu_player_count_values[];

extern void camera_all_slots_apply_request(int);
extern void object_system_reset_all(void);
extern void resource_scene_bank_dispatch(int);
extern void debug_text_set_char_size(int, int);
extern void debug_text_set_cursor(int, int);
extern void debug_text_set_color(int);
extern void debug_text_draw_string(int);
extern void scene_fade_start(int);
extern void debug_menu_session_tick(void);
extern void collision_debug_editor_scene_tick(void);
extern void debug_sound_test_dispatch(void);
extern void anim_blend_active_player_poses(void);
extern void anim_compose_all_player_channels(void);
extern void anim_list_compose_model_channels(int);
extern void object_list_update_all(int);
extern void anim_blend_object_list_poses(int);
extern void round_intro_sequence_tick(void);
extern void stage_intro_sequence_tick(void);
extern void screen_fade_in_start(int, int, int);
extern void player_set_present_mask(int);
extern void player_init_present_slots(void);
extern void sound_load_alternate_voice_banks(int, int, int, int, int);
extern void player_round_start_reset(int);
extern void item_round_setup(int);
extern void collision_stage_cache_build_thunk(void);
extern void camera_slots_set_script_limits(int, int, int);
extern void effect_screen_bars_create(int);

void debug_menu_open(void);
void debug_text_draw_entry(int a4, int a5, int a6, int a7);
void debug_text_draw_list(Glyph *list, int count);
void debug_text_draw_list_shifted(Glyph *list, int count, int dy);
void debug_menu_cursor_update(int count, int index, Glyph *list);
int debug_menu_exit_chord_pressed(void);
void debug_menu_run_pages(void);
void debug_menu_close(void);
void debug_menu_start_test_round(void);
void debug_menu_page2_update(void);
void debug_menu_page3_update(void);
void debug_option_cycle_value(int count, signed char *value);
void debug_menu_options_page(void);
void debug_menu_settings_page(void);

void debug_menu_tick(void)
{
    switch (scene_state_mode4[0]) {
    case 0:
        debug_menu_open();
    case 1:
        debug_menu_run_pages();
        break;
    default:
        debug_menu_close();
        break;
    }
}

void debug_menu_open(void)
{
    Menu *m = &scene_state;
    m->state++;
    m->b5 = 0;
    m->phase = 0;
    camera_all_slots_apply_request(camera_request_presets[0]);
    object_system_reset_all();
    resource_scene_bank_dispatch(1);
}

void debug_text_draw_entry(int a4, int a5, int a6, int a7)
{
    debug_text_set_char_size(16, 16);
    debug_text_set_cursor(a5, a6);
    debug_text_set_color(a7);
    debug_text_draw_string(a4);
    debug_text_set_char_size(8, 8);
}

void debug_text_draw_list(Glyph *list, int count)
{
    int i;
    for (i = 0; i < count; i++)
        debug_text_draw_entry(list[i].d, list[i].a, list[i].b, list[i].c);
}

void debug_text_draw_list_shifted(Glyph *list, int count, int dy)
{
    int i;
    for (i = 0; i < count; i++)
        debug_text_draw_entry(list[i].d, list[i].a, list[i].b + dy, list[i].c);
}

void debug_menu_cursor_update(int count, int index, Glyph *list)
{
    unsigned char *p;
    p = scene_state_mode4;
    p += index;
    if (controller_port_inputs[0].pressed & 0x2000) {
        if (*p == 0)
            *p = count + 0xff;
        else
            --*p;
    } else if (controller_port_inputs[0].pressed & 0x1000) {
        if ((unsigned char)*p == count - 1)
            *p = 0;
        else
            *p = *p + 1;
    }
    debug_text_draw_entry((int)debug_menu_cursor_text, list[scene_state_mode4[index]].a - 2,
                          list[scene_state_mode4[index]].b, -1);
    debug_text_draw_list(list, count);
}
int debug_menu_exit_chord_pressed(void)
{
    int pressed;
    if ((((pressed = controller_port_inputs[0].pressed) & 0x8000) &&
         (controller_port_inputs[0].held & 0x80)) ||
        ((pressed & 0x80) && (controller_port_inputs[0].held & 0x8000)))
        return 1;
    return 0;
}
void debug_menu_run_pages(void)
{
    int page;
    Menu *m = &scene_state;
    unsigned char *ph = &m->phase;
    switch (*ph) {
    case 0:
        debug_text_draw_list(debug_menu_test_mode_texts, 3);
        debug_menu_cursor_update(10, 3, debug_menu_test_mode_items);
        if (controller_port_inputs[0].pressed & 0x200) {
            m->phase++;
            m->step = 0;
            m->row = 0;
            if (m->page == 2)
                debug_menu_start_test_round();
        }
        break;
    case 1:
        switch (m->page) {
        case 0:
            debug_menu_session_tick();
            break;
        case 1:
            collision_debug_editor_scene_tick();
            break;
        case 2:
            debug_menu_page2_update();
            break;
        case 3:
            debug_menu_page3_update();
            break;
        case 4:
            debug_sound_test_dispatch();
            break;
        case 5:
            debug_menu_options_page();
            break;
        case 6:
            debug_menu_settings_page();
            break;
        case 7:
        case 8:
            *ph = 0;
            break;
        default:
            m->state = 2;
            m->b5 = 0;
            break;
        }
        debug_text_draw_list(debug_menu_exit_text, 1);
        if (debug_menu_exit_chord_pressed()) {
            m->phase = 0;
            object_system_reset_all();
        }
        break;
    }
    page = m->page;
    if (page != 2 && page != 3 && page != 7) {
        anim_blend_active_player_poses();
        anim_compose_all_player_channels();
        object_list_update_all(9);
        anim_blend_object_list_poses(9);
        anim_list_compose_model_channels(9);
        object_list_update_all(5);
        anim_blend_object_list_poses(5);
        anim_list_compose_model_channels(5);
        object_list_update_all(8);
        anim_list_compose_model_channels(8);
    }
}
void debug_menu_close(void)
{
    debug_menu_open_flag = 0;
    scene_fade_start(0);
}

void debug_menu_start_test_round(void)
{
    int i;
    Camera *c;
    if (location_test_build_flag)
        return;
    object_system_reset_all();
    game_state.stage = 6;
    game_state.position_set = 1;
    player_set_present_mask(7);
    player_table[0].b2 = 0;
    player_table[1].b2 = 0;
    player_table[2].b2 = 13;
    game_state.player = 2;
    resource_scene_bank_dispatch(5);
    player_init_present_slots();
    resource_scene_bank_dispatch(7);
    sound_load_alternate_voice_banks(game_state.stage, player_table[0].b2, player_table[1].b2,
                                     player_table[2].b2, player_table[3].b2);
    for (i = 0; i < 4; i++) {
        if (player_table[i].b3714) {
            player_round_start_reset(i);
            player_table[i].v40 = debug_test_round_player_positions[i];
        }
    }
    item_round_setup(game_state.stage);
    c = &stage_control;
    c->b20 = 1;
    c->b21 = 7;
    c->wc0 = 0;
    c->ba8 = 0;
    screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0xff000000;
    collision_stage_cache_build_thunk();
    camera_slots_set_script_limits(0, 0xaaa, 1);
}
void debug_menu_page2_update(void)
{
    Menu *m;
    round_intro_sequence_tick();
    m = &scene_state;
    if (m->phase == 0) {
        screen_fade_in_start(-1, 0, 30);
        m->page = 2;
        m->step = 0;
        object_system_reset_all();
        screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0xff000000;
    }
}

void debug_menu_page3_update(void)
{
    Menu *m;
    stage_intro_sequence_tick();
    m = &scene_state;
    if (m->phase == 0) {
        screen_fade_in_start(0xff000000, 0, 30);
        m->page = 3;
        m->step = 0;
    }
}

void debug_option_cycle_value(int count, signed char *value)
{
    if (controller_port_inputs[0].pressed & 0x800) {
        if (*value == 0)
            *value = count - 1;
        else
            (*value)--;
    } else if (controller_port_inputs[0].pressed & 0x400) {
        if (*value == count - 1)
            *value = 0;
        else
            (*value)++;
    }
}
void debug_menu_options_page(void)
{
    Menu *m = &scene_state;
    unsigned char *st = &m->step;
    switch (*st) {
    case 0:
        (*st)++;
        m->row = 0;
    case 1:
        break;
    default:
        return;
    }
    debug_text_draw_list(debug_menu_config1_texts, 3);
    debug_menu_cursor_update(11, 5, debug_menu_config1_items);
    switch (m->row) {
    case 0:
        debug_option_cycle_value(7, &m->b38);
        break;
    case 1:
        debug_option_cycle_value(3, &game_settings.o7);
        break;
    case 2:
        debug_option_cycle_value(2, &m->b2a5);
        break;
    case 3:
        debug_option_cycle_value(2, (signed char *)&m->b42);
        break;
    case 4:
        debug_option_cycle_value(2, &game_settings.o2);
        break;
    case 5:
        debug_option_cycle_value(2, &game_settings.o3);
        break;
    case 6:
        debug_option_cycle_value(2, &game_settings.o4);
        break;
    case 7:
        debug_option_cycle_value(2, &game_settings.o8);
        break;
    case 8:
        debug_option_cycle_value(2, &game_settings.o9);
        break;
    case 9:
        debug_option_cycle_value(8, &game_settings.o5);
        break;
    case 10:
        debug_option_cycle_value(8, &game_settings.o6);
        break;
    }
    m->b47 = game_save_data.c0 = game_settings.o5;
    game_save_data.c2 = game_settings.o6;
    game_settings.o0 = m->b38;
    debug_text_draw_list(&debug_menu_country_values[game_settings.o0], 1);
    debug_text_draw_list(&debug_menu_panel_type_values[game_settings.o7], 1);
    debug_text_draw_list_shifted(&debug_on_off_labels[m->b2a5], 1, 10);
    debug_text_draw_list_shifted(&debug_on_off_labels[m->b42], 1, 12);
    debug_text_draw_list_shifted(&debug_on_off_labels[game_settings.o2], 1, 14);
    debug_text_draw_list_shifted(&debug_on_off_labels[game_settings.o3], 1, 16);
    debug_text_draw_list_shifted(&debug_on_off_labels[game_settings.o4], 1, 18);
    debug_text_draw_list_shifted(&debug_on_off_labels[game_settings.o8], 1, 20);
    debug_text_draw_list_shifted(&debug_on_off_labels[game_settings.o9], 1, 22);
    debug_text_draw_list_shifted(&debug_option_value_glyphs[game_settings.o5], 1, 24);
    debug_text_draw_list_shifted(&debug_option_value_glyphs[game_settings.o6], 1, 26);
    if (data_0c5426ec[0].pressed & 0x200) {
        object_system_reset_all();
        m->b2a2++;
        resource_scene_bank_dispatch(16);
        effect_screen_bars_create(60);
    }
}
void debug_menu_settings_page(void)
{
    Menu *m = &scene_state;
    unsigned char *st = &m->step;
    switch (*st) {
    case 0:
        (*st)++;
        m->row = 0;
    case 1:
        break;
    default:
        return;
    }
    debug_text_draw_list(debug_menu_config2_texts, 3);
    debug_menu_cursor_update(6, 5, debug_menu_config2_items);
    switch (m->row) {
    case 0:
        debug_option_cycle_value(3, &game_save_data.c450);
        break;
    case 1:
        debug_option_cycle_value(7, &game_save_data.c451);
        break;
    case 2:
        debug_option_cycle_value(9, &game_save_data.c452);
        break;
    case 3:
        debug_option_cycle_value(6, &game_settings.o11);
        break;
    case 4:
        debug_option_cycle_value(3, &game_settings.o12);
        break;
    case 5:
        debug_option_cycle_value(2, &game_settings.o14);
        break;
    }
    debug_text_draw_list(&debug_menu_hidden_char_values[game_save_data.c450], 1);
    debug_text_draw_list(&debug_menu_hidden_stage_values[game_save_data.c451], 1);
    debug_text_draw_list(&debug_menu_extra_option_values[game_save_data.c452], 1);
    debug_text_draw_list(&debug_menu_release_item_values[game_settings.o11], 1);
    debug_text_draw_list(&debug_menu_game_mode_values[game_settings.o12], 1);
    debug_text_draw_list(&debug_menu_player_count_values[game_settings.o14], 1);
    game_settings.o10 = game_save_data.c450;
}
