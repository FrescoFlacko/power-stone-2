/* @unit 0c2b6580-0c2b66ec @fill 00 -extra=a=800 */
typedef struct {
    unsigned int mode;
    const unsigned char *display_table;
    const unsigned char *render_table;
    char pad_0c[0x7d4-0xc];
    char ta[0x24];
    unsigned int vram_size;
    char pad_7fc[0x940-0x7fc];
    unsigned int field_940;
    unsigned int field_944;
    unsigned int field_948;
    unsigned int field_94c;
    unsigned int field_950;
    char pad_954[8];
    struct { unsigned int request, result; } callback_8, callback_11;
} KamuiState;
extern KamuiState gd_callback_state;
extern const unsigned char kamui2_copyright_string[], kamui2_version_string[];
extern int kamui_dispatch_event_callback(unsigned int);
extern int kmyInitializeDriver(void);
extern int kamui_initialize_callback(void);
extern int kamui_register_event_callback(unsigned int, void (*)(void), void *);
extern int kmyRegisterPALEXTCallback(void (*)(void));
extern int kmyInitializeHardware(unsigned int);
extern int kmyInitializeFog(void);
extern int kamui_irq_driver_register(void);
extern int kmyConnectInterrupt(unsigned int, int (*)(void), unsigned int);
extern int kmyInitDMADevice(void);
extern int kmyEnableInterrupt(void);
extern int kmyInitializeTA(void *);

int kamui_ack_driver_interrupt(void)
{
    kamui_dispatch_event_callback(2);
    return 1;
}

void kamui_default_fatal_error_callback(void)
{
}

void kamui_default_palext_callback(int a4)
{
    *(unsigned int *)(a4 + 4) = 1;
}

void kamui_publish_palette_event(int a4)
{
    *(unsigned int *)(a4 + 4) = *(unsigned int *)0x0c8bf114;
}

int kamui_startup_driver(unsigned int mode)
{
    KamuiState *state = &gd_callback_state;
    unsigned int zero;
    state->mode = mode & 0xffff0000u;
    state->display_table = kamui2_copyright_string;
    state->render_table = kamui2_version_string;
    if (state->mode == 0x10000u)
        state->vram_size = 0x01000000u;
    else
        state->vram_size = 0x00800000u;
    kmyInitializeDriver();
    kamui_initialize_callback();
    kamui_register_event_callback(8, kamui_default_fatal_error_callback, &state->callback_8);
    kamui_register_event_callback(11, (void (*)(void))kamui_default_palext_callback, &state->callback_11);
    kmyRegisterPALEXTCallback((void (*)(void))kamui_publish_palette_event);
    kmyInitializeHardware(mode);
    kmyInitializeFog();
    state->field_950 = 15;
    state->field_94c = 40;
    zero = 0;
    state->field_948 = zero;
    state->field_944 = zero;
    kamui_irq_driver_register();
    kmyConnectInterrupt(30, kamui_ack_driver_interrupt, zero);
    kmyInitDMADevice();
    kmyEnableInterrupt();
    kmyInitializeTA(&state->ta);
    *(unsigned int *)((char *)state + 0x940) = zero;
    return zero;
}
