/* @unit 0c101c2c-0c101d38 @fill 00 */
#include "ps2_main_state.h"

extern unsigned char scene_state_mode7;
extern ScreenRenderState screen_render_state;
extern const char collection_title_text[];
extern const char collection_under_construction_text[];
extern void camera_all_slots_reset_defaults(void);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void screen_fade_in_start(int, int, int);
extern void debug_text_set_char_size(int, int);
extern void debug_text_set_color(unsigned int);
extern void debug_text_set_cursor(int, int);
extern void debug_text_draw_string(const char *);
extern int mode_menu_find_pad_pressed(int);
extern void mode_menu_set_ready_and_step(void);
extern void object_list_update_all(int);
extern void anim_blend_object_list_poses(int);
extern void anim_list_compose_model_channels(int);

void collection_draw_main_screen(void)
{
    switch (scene_state_mode7) {
    case 0:
        scene_state_mode7++;
        camera_all_slots_reset_defaults();
        stage_light_fog_apply_scene_mode(3, 0);
        screen_render_state.color[0] = 0xFF4040F0;
        screen_render_state.color[1] = 0xFF4040F0;
        screen_render_state.color[2] = 0xFF404080;
        screen_fade_in_start(-1, 0, 30);
    }
    debug_text_set_char_size(32, 32);
    debug_text_set_color(0xFFFFFF3F);
    debug_text_set_cursor(2, 2);
    debug_text_draw_string(collection_title_text);
    debug_text_set_char_size(16, 16);
    debug_text_set_color(0xFF1FFF3F);
    debug_text_set_cursor(5, 7);
    debug_text_draw_string(collection_under_construction_text);
    debug_text_set_char_size(8, 8);
    if (mode_menu_find_pad_pressed(64) || mode_menu_find_pad_pressed(0x8000)) {
        mode_menu_set_ready_and_step();
        goto clear_objects;
    }
clear_objects:
    object_list_update_all(5);
    anim_blend_object_list_poses(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
}
