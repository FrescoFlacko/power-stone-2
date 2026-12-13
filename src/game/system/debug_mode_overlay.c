/* @unit 0c02da78-0c02dc0c @fill 00 */
#include "ps2_math.h"
extern const char debug_overlay_status_format[];
extern const char debug_overlay_provider_sega_text[];
extern const char debug_overlay_provider_user_text[];
extern const char debug_overlay_tel_no_format[];
extern const char debug_overlay_record_string_format[];
extern const char debug_overlay_login_id_format[];
extern const char debug_overlay_password_format[];
extern const char debug_overlay_dns1_format[];
extern const char debug_overlay_dns2_format[];
extern float lobby_room_page_marker_x[];
extern int net_ntd_status_names[];
/* Lobby character-select objects (lobby_room_marker_sprite_step .. lobby_character_select_sprite_tick: per-frame state steps of the screen's
   sprite objects, p+0x14 the step, p+0xa8 a visible flag, p+0x28 / 0x2c the position), the copy of the
   two players' selection records at 0x0c83c61c into the match setup (configuration_merge_side_settings), the game's main()
   (system_main_frame_loop) with its system start-up (system_startup_init), a debug overlay (debug_overlay_mode_records) and a camera
   fit over the 19 parts of a body (render_draw_part_bounds_model). RAM names are not yet known. */
typedef unsigned char u8;
#define B(a) (*(volatile signed char *)(a))
#define W(a) (*(volatile short *)(a))
#define L(a) (*(volatile int *)(a))
#define PB(p, o) (*(signed char *)((char *)(p) + (o)))
#define PU(p, o) (*(u8 *)((char *)(p) + (o)))
#define PW(p, o) (*(short *)((char *)(p) + (o)))
#define PL(p, o) (*(int *)((char *)(p) + (o)))
#define PF(p, o) (*(float *)((char *)(p) + (o)))

extern int main_network_info_result;
extern char *network_user_record;
extern void menu_sprite_idle_color_pulse(void *object);
extern short menu_buttons_pressed(int mask);
extern signed char menu_tick_sprite_scale_pulse(void *object);

extern void sys_interrupt_set_stack(int value);
extern void syHwInit(void);
extern void system_cable_type_detect(void);
extern void system_video_mode_apply(int mode);
extern void syMallocInit(void *heap, int size);
extern void sbinit_call_init_tables(void);
extern void tcp_service_threads_start(int mode);
extern void syHwInit2(void);
extern void sys_interrupt_init_minimal(void);
extern void system_register_vblank_callbacks(void);
extern void main_service_and_dispatch_frame(void);
extern void perf_profile_frame_end(void);
extern void render_scene_pass_cycle_with_hooks(void);
extern void perf_profile_frame_begin(void);
extern void adxt_stop_errored_streams(void);
extern void system_shutdown_and_exit(void);
void system_startup_init(void);

extern void render_update_display_pitch(int size);
extern void render_display_flags_clear_bit20(void);
extern void render_enable_display_output(void);
extern void timer_initialize_default_tmu(void);
extern void render_set_pass0_list_type(int mode);
extern void system_graphics_init(void);
extern void matrix_select_stack(int mode);
extern void matrix_load_extension_identity(void);
extern void render_projection_set_fov_y_rh(int angle, float aspect, float near_z, float far_z);
extern void resource_memory_pools_init(void);
extern void screen_fade_render_init(void);
extern int ui_bind_idle_overlay_assets(void);
extern void pdInitPeripheralEx(int mode, void *ports, void *table, void *work, int count);
extern void controller_reset_polled_states(void);
extern int gdFsInit(int max_open, void *work, int max_dirent, void *dir_buf);
extern void pdExitPeripheral(void);
extern void sbinit_call_exit_tables(void);
extern void syMallocFinish(void);
extern void kamui_display_render_list_flush(void);
extern void syBtExit(void);
extern int gdFsCreateDirhn(void *buffer, int max_entries);
extern int syRtcInit(void);
extern void syRtcSetServerMode(int mode);
extern int syCfgInit(void *work);
extern int syCfgGetSoundMode(int *mode);
extern void adx_subsystem_init(void);
extern void gdFsEntryErrFuncAll(void *func, void *obj);
extern void system_gdrom_error_callback(int, int);
extern void main_reset_menu_defaults(void);
extern void perf_profile_reset(void);
extern void main_cache_network_info(void);

extern void debug_text_set_cursor(int x, int y);
extern int debug_text_printf(const char *format, ...);
extern void debug_text_draw_string(const char *text);

extern void matrix_load_scalar_bank(void *matrix);
extern float matrix_invert_lu_in_place(int mode);
extern void matrix_extract_translation_vec3(void *position, float *out);
extern void matrix_transform_point_xyz(const float *source, float *dest);
extern void matrix_translate_by_vector(float *translation);
extern void matrix_rotate_xz_by_angle(int angle);
extern void matrix_scale_columns_vector(float *scale);
extern void model_draw_world_submit(int handle);

extern void _builtin_set_imask(int);
extern int _builtin_get_fpscr(void);
extern void _builtin_set_fpscr(int);

#define LOBBY_TABLE (lobby_room_page_marker_x)

/* manual: a four-step object: start, wait for button 0x101 in the right lobby state, animate, hide. */
void lobby_cursor_sprite_step(char *p);

/* manual: a four-step object placed from the 12-byte table at 0x0c20ea00, y offset by 0x0c30ef60. */
void lobby_character_select_sprite_tick(char *p);

/* manual: copies player `side`'s selection record (68 bytes each at 0x0c83c61c) and the other's into the match setup. */
void configuration_merge_side_settings(int side);

/* manual: main(): start-up with interrupts masked, then the frame loop until 0x0c541f3c+664 clears. */
void system_main_frame_loop(void);

/* manual: system start-up: graphics, pads, GD file system (retried, halts on a fatal error), RTC, config. */
void system_startup_init(void);

/* manual: debug overlay: a mode name from 0x0c20ea7c, then (mode 0) one of two records' fields. */
void debug_overlay_mode_records(void)
{
    int y = 10;
    struct {
        int a;
        char b[28];
        char c[16];
    } * r;
    struct {
        int mode;
        int rest[32];
    } s;
    int t = main_network_info_result;
    s.mode = -t;
    debug_text_set_cursor(10, y++);
    debug_text_printf(debug_overlay_status_format, *(s.mode + net_ntd_status_names));
    if (main_network_info_result == 0) {
        if (((*((int *)network_user_record)) & 1) == 0) {
            debug_text_set_cursor(14, y++);
            debug_text_draw_string(debug_overlay_provider_sega_text);
            r = (void *)(network_user_record + 4);
        } else {
            debug_text_set_cursor(14, y++);
            debug_text_draw_string(debug_overlay_provider_user_text);
            r = (void *)network_user_record;
            r = (void *)((char *)r + 360);
        }
        debug_text_set_cursor(14, y++);
        debug_text_printf(debug_overlay_tel_no_format, (char *)((int)r + 48));
        debug_text_set_cursor(14, y++);
        debug_text_printf(debug_overlay_record_string_format, (char *)r + 88);
        debug_text_set_cursor(14, y++);
        debug_text_printf(debug_overlay_record_string_format, (char *)((int)((char *)r + 48) + 80));
        debug_text_set_cursor(14, y++);
        debug_text_printf(debug_overlay_login_id_format, r->b);
        debug_text_set_cursor(14, y++);
        debug_text_printf(debug_overlay_password_format, r->c);
        debug_text_set_cursor(14, y++);
        debug_text_printf(debug_overlay_dns1_format, *((u8 *)(((char *)r) + 168)),
                          *((u8 *)(((char *)r) + 169)), *((u8 *)(((char *)r) + 170)),
                          *((u8 *)(((char *)r) + 171)));
        debug_text_set_cursor(14, y);
        debug_text_printf(debug_overlay_dns2_format, *((u8 *)(((char *)r) + 172)),
                          *((u8 *)(((char *)r) + 173)), *((u8 *)(((char *)r) + 174)),
                          *((u8 *)(((char *)r) + 175)));
    }
}

/* manual: sets the camera to frame the 19 parts' screen x/z bounds (part pointers at p+196). */
void render_draw_part_bounds_model(char *p);
