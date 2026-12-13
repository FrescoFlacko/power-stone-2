/* @unit 0c05f7a0-0c05fa74 @fill 00 -extra=a=400 */
/* Scene fade transitions: start a fade to a target mode (optionally carrying a value or resuming), the
   RTC server-mode toggles, the per-frame fade tick that switches the flow mode, and the shutdown wait. */
typedef struct Flow {
    signed char pad0, mode;
    char pad2[2];
    signed char sub[10];
    short value;
    char pad10[0x153 - 0x10];
    signed char saved;
    char pad154[2];
    signed char flag;
} Flow;
extern int scene_fade_delay_frames;
extern int scene_fade_next_mode;
extern int scene_shutdown_step;
extern int scene_shutdown_wait_frames;
extern int scene_fade_resume;
extern int scene_fade_mode;
extern int scene_fade_next_value;
extern signed char menu_shutdown_phase;
#define SHUTDOWN menu_shutdown_phase
extern Flow scene_state;
extern void vib_stop_all_ports(void);
extern void adxt_stream_resume_channel(int);
extern int syRtcGetStat(void);
extern void syRtcSetServerMode(int);
extern void render_refresh_background_geometry(int, int, int);
extern void object_system_reset_all(void);
extern int options_menu_restore_configs(void);
extern void audio_reset_playback_state(void);
extern void screen_fade_clear(void);
extern int menu_shutdown_phase_tick(void);
int scene_shutdown_wait_tick(void);
void rtc_server_mode_set_if_clear(void);
void rtc_server_mode_clear_if_set(void);

void scene_fade_start(int mode)
{
    vib_stop_all_ports();
    scene_fade_mode = (unsigned char)scene_state.mode;
    scene_state.mode = 99;
    scene_fade_delay_frames = 2;
    scene_fade_next_mode = mode;
    scene_fade_resume = 0;
    adxt_stream_resume_channel(1);
    scene_shutdown_step = 0;
    scene_fade_next_value = 0;
}

void scene_fade_start_with_value(int extra)
{
    scene_fade_start(4);
    scene_fade_next_value = extra;
}

void scene_fade_start_resume(int mode)
{
    scene_fade_start(mode);
    scene_fade_resume = 1;
}

void rtc_server_mode_clear_if_set(void)
{
    int status = syRtcGetStat();
    if (status == 1)
        syRtcSetServerMode(0);
}

void rtc_server_mode_set_if_clear(void)
{
    int status = syRtcGetStat();
    if (status == 0)
        syRtcSetServerMode(1);
}

void scene_fade_tick(void)
{
    switch (scene_fade_next_mode) {
    case 0:
    case 3:
    case 1:
        render_refresh_background_geometry(0xff000000, 0xff000000, 0xff000000);
        object_system_reset_all();
        break;
    case 2:
    case 5:
    case 7:
        object_system_reset_all();
    case 4:
        render_refresh_background_geometry(0xffc0c0c0, 0xffc0c0c0, 0xffc0c0c0);
        break;
    case 6:
        object_system_reset_all();
        if (scene_fade_mode == 7 || scene_fade_mode == 6)
            render_refresh_background_geometry(0xff000000, 0xff000000, 0xff000000);
        else
            render_refresh_background_geometry(0xffc0c0c0, 0xffc0c0c0, 0xffc0c0c0);
        break;
    }
    if ((scene_fade_mode == 6 || scene_fade_mode == 7) && scene_fade_resume) {
        if (!scene_shutdown_wait_tick())
            return;
    }
    if (--scene_fade_delay_frames >= 0)
        return;
    scene_state.mode = scene_fade_next_mode;
    scene_state.sub[0] = scene_state.sub[1] = scene_state.sub[2] = scene_state.sub[3] =
        scene_state.sub[4] = scene_state.sub[5] = scene_state.sub[6] = scene_state.sub[7] =
            scene_state.sub[8] = scene_state.sub[9] = 0;
    scene_state.flag = 0;
    scene_state.saved = 0;
    switch (scene_fade_next_mode) {
    case 1:
        if (scene_fade_mode == 7 || scene_fade_mode == 6)
            options_menu_restore_configs();
    case 0:
    case 3:
    case 2:
    case 7:
        rtc_server_mode_set_if_clear();
        audio_reset_playback_state();
        break;
    case 4:
        rtc_server_mode_set_if_clear();
        audio_reset_playback_state();
        scene_state.value = scene_fade_next_value;
        break;
    case 5:
        rtc_server_mode_set_if_clear();
        if (scene_fade_mode == 7 || scene_fade_mode == 6)
            options_menu_restore_configs();
        break;
    case 6:
        rtc_server_mode_clear_if_set();
        break;
    }
    screen_fade_clear();
}

int scene_shutdown_wait_tick(void)
{
    switch (scene_shutdown_step) {
    case 0:
        SHUTDOWN = 0;
        scene_shutdown_wait_frames = 1800;
        scene_shutdown_step++;
        break;
    case 1:
        if (--scene_shutdown_wait_frames < 0)
            return 1;
        if (menu_shutdown_phase_tick())
            return 1;
        return 0;
    }
    return 0;
}
