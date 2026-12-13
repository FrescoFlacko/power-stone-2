/* @unit 0c010080-0c0102c4 @fill 00 -extra=a=400 */
extern void debug_text_set_cursor(int, int);
extern void debug_text_printf(const char *, ...);
extern void render_scene_pass_cycle_with_hooks(void);
extern void system_register_vblank_callbacks(void);
extern int ADXF_Open(const char *, int);
extern int ADXF_GetFsizeSct(int);
extern int ADXF_GetFsizeByte(int);
extern int ADXF_ReadNw32(int, int, void *);
extern int ADXF_Stop(int);
extern void ADXF_Close(int);
extern int ADXF_GetStat(int);
extern int system_gdrom_drive_poll(void);
extern void scene_reset_render_and_audio(void);
extern void system_shutdown_and_exit(void);
extern void adxt_stop_errored_streams(void);
extern int gdFsReinit(void);
extern void _builtin_set_imask(int);

extern const char *gdrom_error_code_names[];
extern const char gdrom_debug_error_format[];
extern int gdrom_read_state;
extern const char *gdrom_current_file_name;
extern int gdrom_file_read_count;
extern int gdrom_read_wait_count;
extern int system_vblank_count;
extern int vmu_switch_busy;
extern const char *gdrom_file_names[];

void gdrom_debug_print_error_code(int x, int y, int index)
{
    debug_text_set_cursor(x, y);
    debug_text_printf(gdrom_debug_error_format, gdrom_error_code_names[index]);
    render_scene_pass_cycle_with_hooks();
}

int gdrom_adxf_read_file_blocking(const char *name, void *buffer, int *size)
{
    int handle;
    int sectors;
    int tick;
    int status;

    system_register_vblank_callbacks();
    handle = ADXF_Open(name, 0);
    if (handle == 0) {
        gdrom_read_state = 1;
        return 1;
    }
    sectors = ADXF_GetFsizeSct(handle);
    if (sectors * 2048 > 0x200000) {
        gdrom_read_state = 3;
        return 3;
    }
    *size = ADXF_GetFsizeByte(handle);
    ADXF_ReadNw32(handle, sectors, buffer);
    tick = system_vblank_count;
    do {
        system_register_vblank_callbacks();
        gdrom_read_wait_count = 0;
        while (tick == system_vblank_count) {
            gdrom_file_read_count++;
            gdrom_read_wait_count++;
            if (gdrom_read_wait_count >= 0x600000) {
                _builtin_set_imask(0);
                gdrom_read_wait_count = 0;
            }
        }
        tick = system_vblank_count;
        if (vmu_switch_busy == 0 && system_gdrom_drive_poll() != 0) {
            ADXF_Stop(handle);
            ADXF_Close(handle);
            scene_reset_render_and_audio();
            system_shutdown_and_exit();
            for (;;) {
            }
        }
        adxt_stop_errored_streams();
        status = ADXF_GetStat(handle);
        if (status == 4) {
            ADXF_Stop(handle);
            ADXF_Close(handle);
            gdrom_read_state = 2;
            return 2;
        }
    } while (status != 3);
    ADXF_Close(handle);
    gdrom_read_state = 0;
    return 0;
}

int gdrom_load_indexed_file_with_retry(void *buffer, int index)
{
    int size;
    const char *name;
    int result;
    name = gdrom_file_names[index];
    gdrom_current_file_name = name;
    while (gdrom_adxf_read_file_blocking(name, buffer, &size) != 0) {
        gdrom_file_read_count++;
        result = gdFsReinit();
        while (result != 0) {
            if (result == -23 || result == -5 || result == -33) {
                scene_reset_render_and_audio();
                system_shutdown_and_exit();
                for (;;) {
                }
            }
            result = gdFsReinit();
        }
    }
    return size;
}
