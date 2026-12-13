/* @unit 0c02d16c-0c02da78 @fill 00 -extra=a=400 */
#include "ps2_main_state.h"
typedef struct {
    unsigned int words[180];
} NetworkInfo;

extern int system_gdfs_handle, system_gdrom_poll_phase, system_gdrom_poll_counter,
    system_gdrom_error_count;
extern SceneState scene_state;
extern ScreenRenderState screen_render_state;
extern int system_gdrom_error;
extern MenuDefaults game_settings;
extern ModeRecord game_save_data;
extern char menu_defaults_reset_flag;
extern int main_network_info_result;
extern NetworkInfo main_network_info_cache;
extern char *network_user_record;
#define network_user_record (*(NetworkInfo **)&network_user_record) /* this unit's view */
extern int system_palette_vblank_count, system_frame_vblanks, system_frame_loop_counter_a,
    system_frame_loop_counter_b;
extern int system_frame_skip_count, system_frame_skip_interval, system_frame_skip_pending;
extern unsigned int frame_skip_cycle_counter;
extern int system_frame_loop_state;
extern char system_interrupt_stack_area[];
extern char *system_interrupt_stack_top;
extern int system_vblank_count;
extern signed char play_time_counting;
extern int play_time_frames;
extern int system_vblank_palette_flag;
extern float fog_ramp_table[];
extern char render_palette_bank_pool[];
extern char system_malloc_arena[];
extern char system_texture_manager_pool[], system_sprite_renderer_pool[],
    system_matrix_stack_pool[];
extern char system_peripheral_init_map[], system_peripheral_buffers[],
    system_peripheral_work_area[];
extern char system_gdfs_work_area[], system_gdfs_dir_buffer[], system_gdfs_dirhn_work_area[],
    system_config_work_area[];
extern int system_gdfs_init_result, system_gdfs_dir_handle;
extern int scene_shutdown_step;

void render_system_init_warm(int, int, int);
int gdFsReqDrvStat(void);
int gdFsGetSysHn(void);
int gdFsGetStat(int);
int gdFsGetDrvStat(void);
int syCblCheck(void);
void sys_interrupt_set_handler(int, int (*)(void));
int system_vblank_service_callback(void);
int system_vblank_palette_callback(void);
extern int _builtin_get_fpscr(void);
extern void _builtin_set_fpscr(int);
extern void _builtin_set_imask(int);
extern void sys_interrupt_set_stack(char *);
extern void syHwInit(void);
extern void syMallocInit(void *, int);
extern void sbinit_call_init_tables(void);
extern void tcp_service_threads_start(int);
extern void syHwInit2(void);
extern void sys_interrupt_init_minimal(void);
extern void perf_profile_frame_end(void);
extern void render_scene_pass_cycle_with_hooks(void);
extern void perf_profile_frame_begin(void);
extern void adxt_stop_errored_streams(void);
extern void adxt_service_playback_streams(void);
extern void sys_interrupt_dispatch_ack(int);
extern void render_upload_pending_palette(void);
extern void render_upload_fog_table(float *);
extern void render_set_fog_color(int);
extern void render_set_fog_density_word(int);
extern void render_palette_allocator_init(void *, int);
extern void render_palette_allocator_reset(void);
extern void render_set_palette_mode(int);
extern void render_set_palette_release_disabled(int);
extern void render_set_vertex_buffer_base(void *);
extern int render_begin_display_pipeline(int, int, int, int);
extern void render_set_display_pending(int);
extern void texture_manager_init(void *, int, int);
extern void sprite_renderer_init(void *, int, int);
extern void matrix_init_stacks(void *, int);
extern void render_set_border_color(int);
extern void render_refresh_background_geometry(int, int, int);
extern void debug_text_init(void);
extern void debug_text_enable_margin_wrap(void);
extern void material_texture_state_reset(void);
extern void render_light_build_falloff_table(void);
extern void model_draw_state_reset(int);
extern void kamui_display_pass0_attr_enable(void);
extern void model_draw_packet_mode_set(int);
extern void model_draw_fill_sign_set(int);
extern void render_update_display_pitch(int);
extern void render_display_flags_clear_bit20(void);
extern void render_enable_display_output(void);
extern void timer_initialize_default_tmu(void);
extern void render_set_pass0_list_type(int);
extern void matrix_select_stack(int);
extern void matrix_load_extension_identity(void);
extern void render_projection_set_fov_y_rh(int, float, float, float);
extern void resource_memory_pools_init(void);
extern void screen_fade_render_init(void);
extern void ui_bind_idle_overlay_assets(void);
extern void pdInitPeripheralEx(int, void *, void *, void *, int);
extern void controller_reset_polled_states(void);
extern int gdFsInit(int, void *, int, void *);
extern void pdExitPeripheral(void);
extern void sbinit_call_exit_tables(void);
extern void syMallocFinish(void);
extern void kamui_display_render_list_flush(void);
extern void syBtExit(void);
extern int gdFsCreateDirhn(void *, int);
extern void syRtcInit(void);
extern void syRtcSetServerMode(int);
extern void syCfgInit(void *);
extern void syCfgGetSoundMode(int *);
extern void adx_subsystem_init(void);
extern void gdFsEntryErrFuncAll(void (*)(int, int), void *);
extern void perf_profile_reset(void);
extern void adx_subsystem_finish(void);
extern void gdFsFinish(void);
extern void syCfgExit(void);
extern void syRtcFinish(void);
extern int scene_shutdown_wait_tick(void);
extern int pdExecPeripheralServer(void);
extern void controller_poll_active_ports(void);
extern void game_main_scene_frame_dispatch(void);
extern int ntInfInit(int, int);
extern int ntInfGetNetworkInfo(NetworkInfo **);
extern int ntInfExit(void);
void system_gdrom_error_callback(int, int);
void system_startup_init(void);
void system_shutdown_and_exit(void);
void main_service_and_dispatch_frame(void);
void main_reset_menu_defaults(void);
void main_cache_network_info(void);

void system_video_mode_apply(int arg)
{
    render_system_init_warm(arg, 128, 1);
}

int system_gdrom_drive_poll(void)
{
    register int result;
    system_gdrom_poll_counter++;
    if (system_gdrom_poll_counter > 0) {
        system_gdrom_poll_counter = 0;
        if (system_gdrom_poll_phase == 0) {
            result = gdFsReqDrvStat();
            if (result == 0)
                system_gdrom_poll_phase = 1;
        } else {
            system_gdfs_handle = gdFsGetSysHn();
            result = gdFsGetStat(system_gdfs_handle);
            if (result != 4)
                system_gdrom_poll_phase = 0;
            result = gdFsGetDrvStat();
            if (result == 6 || result == 7) {
                system_gdrom_error = 1;
                return 1;
            }
        }
    }
    return 0;
}

void system_gdrom_error_callback(int context, int result)
{
    if ((result == (-23)) || (result == (-33)))
        system_gdrom_error = 1;
    ++system_gdrom_error_count;
}

void system_cable_type_detect(void)
{
    switch (syCblCheck()) {
    case 1:
        scene_state.selector = 0;
        break;
    case 2:
        scene_state.selector = 19;
        break;
    case 0:
        scene_state.selector = 9;
        break;
    default:
        scene_state.selector = 9;
        break;
    }
}

void system_register_vblank_callbacks(void)
{
    sys_interrupt_set_handler(1, system_vblank_service_callback);
    sys_interrupt_set_handler(0, system_vblank_palette_callback);
}

void system_vblank_callbacks_clear(void)
{
    sys_interrupt_set_handler(1, 0);
    sys_interrupt_set_handler(0, 0);
}

void system_main_frame_loop(void)
{
    char *v;
    int f = _builtin_get_fpscr() & ~3;
    _builtin_set_fpscr(f);
    system_frame_skip_pending = 0;
    system_frame_skip_count = 0;
    system_frame_skip_interval = 3;
    _builtin_set_imask(14);
    scene_state.running = 1;
    v = system_interrupt_stack_area;
    v = (char *)(((int)v & ~0xff) + 0x100);
    system_interrupt_stack_top = v;
    sys_interrupt_set_stack(v);
    syHwInit();
    system_cable_type_detect();
    system_video_mode_apply(scene_state.selector);
    v = (char *)(((int)system_malloc_arena & ~31) + 32);
    syMallocInit(v, 0x80000);
    sbinit_call_init_tables();
    tcp_service_threads_start(0);
    _builtin_set_imask(14);
    syHwInit2();
    _builtin_set_imask(0);
    system_startup_init();
    sys_interrupt_init_minimal();
    system_register_vblank_callbacks();
    _builtin_set_imask(0);
    system_frame_loop_counter_b = 0;
    system_frame_loop_state = 0;
    system_frame_loop_counter_a = 0;
    do {
        main_service_and_dispatch_frame();
        if (screen_render_state.busy == 0)
            perf_profile_frame_end();
        if (scene_state.selector == 19) {
            frame_skip_cycle_counter++;
            if (frame_skip_cycle_counter >= 5) {
                screen_render_state.enabled = 0;
                frame_skip_cycle_counter = 0;
            } else {
                screen_render_state.enabled = 1;
            }
            if (screen_render_state.active != 0) {
                render_scene_pass_cycle_with_hooks();
                if (screen_render_state.busy == 0)
                    perf_profile_frame_begin();
            }
            system_frame_vblanks = 0;
        } else {
            screen_render_state.enabled = 1;
            if (screen_render_state.active != 0)
                render_scene_pass_cycle_with_hooks();
            if (screen_render_state.busy == 0)
                perf_profile_frame_begin();
            system_frame_vblanks = 0;
        }
        screen_render_state.busy = 0;
        adxt_stop_errored_streams();
    } while (scene_state.running != 0);
    system_shutdown_and_exit();
}

int system_vblank_service_callback(void)
{
    system_frame_vblanks++;
    system_vblank_count++;
    adxt_service_playback_streams();
    if (play_time_counting != 0)
        play_time_frames++;
    sys_interrupt_dispatch_ack(1);
    return 0;
}

int system_vblank_palette_callback(void)
{
    system_vblank_palette_flag = 1;
    system_palette_vblank_count++;
    render_upload_pending_palette();
    sys_interrupt_dispatch_ack(1);
    return 0;
}

void render_fog_defaults_init(void)
{
    int i;
    for (i = 0; i < 129; i++)
        fog_ramp_table[i] = 0.0f;
    render_upload_fog_table(fog_ramp_table);
    render_set_fog_color(0x101010);
    render_set_fog_density_word(0xff09);
}

void render_palette_bank_init(void)
{
    render_palette_allocator_init(render_palette_bank_pool, 64);
    render_set_palette_mode(1);
    render_set_palette_release_disabled(1);
}

void render_palette_bank_reload(void)
{
    render_palette_allocator_reset();
    render_set_palette_mode(1);
    render_set_palette_release_disabled(1);
}

extern char render_vertex_buffer_memory[];
void system_graphics_init(void)
{
    render_set_vertex_buffer_base(render_vertex_buffer_memory);
    render_begin_display_pipeline(0, 0x30000, 0x60000, 0x30000);
    render_set_display_pending(0);
    texture_manager_init(system_texture_manager_pool, 2048, 4096);
    sprite_renderer_init(system_sprite_renderer_pool, 2048, 4096);
    matrix_init_stacks(system_matrix_stack_pool, 63);
    render_set_border_color(0);
    render_refresh_background_geometry(0, 0, 0);
    debug_text_init();
    debug_text_enable_margin_wrap();
    render_fog_defaults_init();
    material_texture_state_reset();
    render_light_build_falloff_table();
    model_draw_state_reset(128);
    kamui_display_pass0_attr_enable();
    model_draw_packet_mode_set(1);
    model_draw_fill_sign_set(1);
    render_palette_bank_init();
}

void system_startup_init(void)
{
    int tries;
    int sound;
    char *work, *dirbuf;

    render_update_display_pitch(0x100000);
    render_display_flags_clear_bit20();
    render_enable_display_output();
    timer_initialize_default_tmu();
    render_set_pass0_list_type(0);
    system_graphics_init();
    matrix_select_stack(3);
    matrix_load_extension_identity();
    render_projection_set_fov_y_rh(7464, 4.0f / 3.0f, 0.3f, 12000.0f);
    matrix_select_stack(1);
    scene_state.debug = 1;
    scene_state.blocked = 0;
    scene_state.lighting = 1;
    scene_state.overlay = 0;
    resource_memory_pools_init();
    screen_fade_render_init();
    ui_bind_idle_overlay_assets();
    tries = 0;
    _builtin_set_imask(14);
    pdInitPeripheralEx(tries, system_peripheral_init_map, system_peripheral_buffers,
                       system_peripheral_work_area, 12);
    controller_reset_polled_states();
    work = (char *)(((int)system_gdfs_work_area & ~31) + 32);
    dirbuf = (char *)(((int)system_gdfs_dir_buffer & ~31) + 32);
    system_gdfs_init_result = gdFsInit(8, work, 1024, dirbuf);
    while (system_gdfs_init_result != 0) {
        tries++;
        if (system_gdfs_init_result == -23 || system_gdfs_init_result == -33 || tries > 256) {
            _builtin_set_imask(0);
            pdExitPeripheral();
            sbinit_call_exit_tables();
            syMallocFinish();
            kamui_display_render_list_flush();
            syBtExit();
            for (;;)
                ;
        } else {
            system_gdfs_init_result = gdFsInit(8, work, 1024, dirbuf);
            continue;
        }
        continue;
    }
    work = (char *)(((int)system_gdfs_dirhn_work_area & ~31) + 32);
    system_gdfs_dir_handle = gdFsCreateDirhn(work, 1024);
    system_gdrom_poll_phase = 0;
    system_gdrom_poll_counter = 0;
    system_gdrom_error_count = 0;
    system_gdrom_error = 0;
    syRtcInit();
    syRtcSetServerMode(1);
    work = (char *)(((int)system_config_work_area & ~31) + 32);
    syCfgInit(work);
    syCfgGetSoundMode(&sound);
    if (sound == 0)
        scene_state.selection_2c = 1;
    else
        scene_state.selection_2c = 0;
    _builtin_set_imask(0);
    adx_subsystem_init();
    gdFsEntryErrFuncAll(system_gdrom_error_callback, 0);
    main_reset_menu_defaults();
    perf_profile_reset();
    main_cache_network_info();
}

void system_services_shutdown(void)
{
    system_vblank_callbacks_clear();
    pdExitPeripheral();
    adx_subsystem_finish();
    gdFsFinish();
    syCfgExit();
    syRtcFinish();
    sbinit_call_exit_tables();
    syMallocFinish();
    kamui_display_render_list_flush();
}

void system_shutdown_and_exit(void)
{
    scene_shutdown_step = 0;
    while (scene_shutdown_wait_tick() == 0)
        render_scene_pass_cycle_with_hooks();
    system_services_shutdown();
    syBtExit();
}

void main_service_and_dispatch_frame(void)
{
    pdExecPeripheralServer();
    controller_poll_active_ports();
    game_main_scene_frame_dispatch();
}

void main_reset_menu_defaults(void)
{
    int zero = 0, one = 1, selection;
    game_settings.value[0] = scene_state.country_code = zero;
    scene_state.country_code = one;
    game_settings.value[0] = one;
    selection = scene_state.selection_2c;
    game_settings.value[1] = selection;
    game_save_data.prefix[4] = selection;
    scene_state.sync = one;
    menu_defaults_reset_flag = zero;
    scene_state.toggle = zero;
    scene_state.pending = zero;
    scene_state.input = one;
    game_settings.value[2] = zero;
    game_settings.value[3] = zero;
    game_settings.value[7] = zero;
    scene_state.display = one;
    game_settings.value[4] = one;
    scene_state.vs_flag = zero;
    game_settings.value[9] = zero;
    scene_state.team_flag = one;
    game_settings.value[8] = one;
    game_settings.value[11] = zero;
    game_save_data.pending = zero;
    game_settings.value[10] = zero;
    game_save_data.team = zero;
    game_save_data.prefix[0] = game_settings.value[5] = scene_state.scene = 3;
    scene_state.port = 2;
    game_settings.value[6] = 2;
    game_save_data.prefix[2] = 2;
    scene_state.slot = zero;
    game_save_data.prefix[1] = zero;
    game_save_data.prefix[3] = zero;
    game_save_data.prefix[5] = 15;
    game_save_data.prefix[6] = 15;
    game_save_data.limit0 = zero;
    game_save_data.limit1 = 2;
    game_save_data.limit2 = zero;
    game_save_data.limit3 = 2;
    game_save_data.limit4 = one;
}

void main_cache_network_info(void)
{
    int status = ntInfInit(0, 0);
    if (status == 0) {
        if ((main_network_info_result = ntInfGetNetworkInfo(&network_user_record)) != -3) {
            main_network_info_cache = *network_user_record;
            network_user_record = &main_network_info_cache;
        }
        ntInfExit();
    }
}

int main_network_status_ok(void)
{
    if (main_network_info_result != 0)
        return 0;
    return 1;
}
