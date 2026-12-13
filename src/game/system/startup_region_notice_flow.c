/* @unit 0c05c158-0c05c538 @fill 00 -extra=a=400 */
#include "ps2_menu.h"

typedef struct {
    char pad0[4];
    unsigned char mode[2];
    char pad6[10];
    short timer;
    char pad12[0x294 - 0x12];
    int selector;
} Flow;


typedef struct {
    short x, y;
} Pos;

typedef struct {
    int x, y;
    char *text;
} CreditLine;

typedef struct {
    int font;
    CreditLine *lines;
    int count;
} CreditGroup;

typedef struct {
    signed char lang;
    char pad1[0x25 - 1];
    signed char param0;
    signed char param1;
} Options;

extern Flow scene_state;
extern unsigned int screen_clear_colors[3];
extern int startup_notice_step;
extern Options game_settings;
extern ControllerPadState controller_port_inputs[];
extern Pos startup_banner_text_positions[4];
extern Pos startup_build_banner_positions[];
extern char startup_build_date_text[];
extern char startup_build_time_text[];
extern char startup_location_test_text[];
extern CreditGroup startup_region_notices[];
extern char *startup_banner_title_texts[];
extern char *startup_banner_region_texts[];
extern signed char location_test_build_flag;

extern void screen_fade_clear(void);
extern void audio_reset_playback_state(void);
extern void item_availability_table_build(int);
extern void item_table_rebuild_categories(void);
extern void continue_menu_update_sequence(void);
extern void resource_scene_bank_dispatch(int);
extern void menu_vmu_screen_enter_tick(void);
extern void options_menu_apply_stereo_volumes(int, int);
extern void scene_fade_start(int);
extern void debug_text_set_color(int);
extern void debug_text_set_char_size(int, int);
extern void debug_text_set_cursor(int, int);
extern void debug_text_draw_string(char *);

void startup_draw_scaled_text(char *str, int x, int y, int unused, int sx, int sy);
void startup_draw_build_banner(void);

void startup_dispatch_notice_modes(void)
{
    switch (scene_state.mode[0]) {
    case 0:
        scene_state.mode[1] = 0;
        screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0U;
        screen_fade_clear();
        audio_reset_playback_state();
        item_availability_table_build(0);
        item_table_rebuild_categories();
        scene_state.mode[0]++;
    case 1:
        if (scene_state.selector == 19) {
            scene_state.mode[0]++;
            startup_notice_step = 0;
        } else {
            scene_state.mode[0] += 2;
        }
        scene_state.mode[1] = 0;
        break;
    case 2:
        continue_menu_update_sequence();
        break;
    case 3:
        scene_state.mode[0]++;
        scene_state.mode[1] = 0;
        if (!startup_notice_step) {
            resource_scene_bank_dispatch(0);
            startup_notice_step++;
        }
    case 4:
        menu_vmu_screen_enter_tick();
        break;
    case 5:
        scene_state.mode[0] = 99;
        options_menu_apply_stereo_volumes(game_settings.param0, game_settings.param1);
        break;
    default:
        scene_fade_start(1);
        break;
    }
}

void startup_draw_scaled_text(char *str, int x, int y, int unused, int sx, int sy)
{
    debug_text_set_char_size(sx, sy);
    debug_text_set_cursor(x, y);
    debug_text_draw_string(str);
    debug_text_set_char_size(8, 8);
}

void startup_draw_build_banner(void)
{
    debug_text_set_color(startup_region_notices[game_settings.lang].font);
    startup_draw_scaled_text(startup_banner_title_texts[0], startup_banner_text_positions[0].x,
                             startup_banner_text_positions[0].y, 7, 16, 16);
    startup_draw_scaled_text(startup_banner_region_texts[game_settings.lang],
                             startup_banner_text_positions[1].x, startup_banner_text_positions[1].y,
                             7, 16, 16);
    startup_draw_scaled_text(startup_build_date_text, startup_banner_text_positions[2].x,
                             startup_banner_text_positions[2].y, 7, 16, 16);
    startup_draw_scaled_text(startup_build_time_text, startup_banner_text_positions[3].x,
                             startup_banner_text_positions[3].y, 7, 16, 16);
    if (location_test_build_flag) {
        startup_draw_scaled_text(startup_location_test_text, startup_build_banner_positions[0].x,
                                 startup_build_banner_positions[0].y, 7, 16, 16);
        debug_text_set_color(-1);
        return;
    }
    debug_text_set_color(-1);
}

void startup_enter_build_banner(void)
{
    scene_state.mode[1]++;
    startup_draw_build_banner();
}

void startup_init_build_banner_timer(void)
{
    scene_state.mode[1]++;
    scene_state.timer = 180;
    if (!startup_notice_step) {
        resource_scene_bank_dispatch(0);
        startup_notice_step++;
    }
    startup_draw_build_banner();
}

void startup_tick_build_banner(void)
{
    if ((controller_port_inputs[0].pressed & 0x3cf) ||
        (controller_port_inputs[1].pressed & 0x3cf)) {
        scene_state.timer = 1;
    }
    startup_draw_build_banner();
    scene_state.timer--;
    if (scene_state.timer == 0) {
        scene_state.mode[0]++;
        scene_state.mode[1] = 0;
    }
}

void startup_init_region_notice_timer(void)
{
    scene_state.mode[1]++;
    scene_state.timer = 180;
}

void startup_tick_region_notice(void)
{
    int n;
    if ((controller_port_inputs[0].pressed & 0x3cf) ||
        (controller_port_inputs[1].pressed & 0x3cf)) {
        scene_state.timer = 1;
    }
    scene_state.timer--;
    if (scene_state.timer == 0) {
        scene_state.mode[0]++;
        scene_state.mode[1] = 0;
        return;
    }
    debug_text_set_color(startup_region_notices[game_settings.lang].font);
    for (n = 0; n < startup_region_notices[game_settings.lang].count; n++) {
        debug_text_set_char_size(16, 16);
        debug_text_set_cursor(startup_region_notices[game_settings.lang].lines[n].x,
                              startup_region_notices[game_settings.lang].lines[n].y);
        debug_text_draw_string(startup_region_notices[game_settings.lang].lines[n].text);
        debug_text_set_char_size(8, 8);
    }
    debug_text_set_color(-1);
}
