/* @unit 0c2b0f04-0c2b1584 @fill 00 */
extern char pd_no_device_name[];
typedef unsigned char U8;
typedef unsigned int U32;
typedef struct {
    int w0, w4;
    U32 buttons;
    int w12, w16, w20;
    short h24, h26, h28, h30, h32, h34;
    void *p36;
    int w40, w44;
    int info;
} PdPeripheral;
extern int pd_init_called;
extern int pd_peripheral_initialized;
extern int pd_gun_port_mask;
extern PdPeripheral pd_peripheral_table[24];
extern int pd_port_status[24];
extern int pd_logic_mode;
extern unsigned char pd_trigger_on_level;
extern unsigned char pd_trigger_off_level;
extern signed char pd_right_trigger_latch[24];
extern signed char pd_left_trigger_latch[24];
extern void *memset(void *, int, unsigned int);
extern int kdInitSystem(int, int);
extern int kdInitSystemEx(int, int, int, int);
extern int kdGetDeviceInfo(int);
extern int kdGetDevice(int);
void pd_peripheral_reset_state(PdPeripheral *per);
void pdInitPeripheral(int mode, int a5, int a6)
{
    int i;
    pd_logic_mode = mode;
    pd_peripheral_initialized = 0;
    pd_init_called = 1;
    pd_gun_port_mask = 0;
    memset(pd_peripheral_table, 0, sizeof(pd_peripheral_table));
    if (a6 && a5) {
        pd_peripheral_initialized = 1;
        kdInitSystem(a5, a6);
    }
    for (i = 0; i < 24; i++) {
        pd_peripheral_table[i].info = kdGetDeviceInfo(i);
        pd_peripheral_reset_state(&pd_peripheral_table[i]);
        pd_port_status[i] = 0;
        pd_right_trigger_latch[i] = 0;
        pd_left_trigger_latch[i] = 0;
    }
    pd_trigger_on_level = 0xc0;
    pd_trigger_off_level = 0xa0;
}

void pdInitPeripheralEx(int mode, int a5, int a6, int a7, int a8)
{
    int i;
    pd_logic_mode = mode;
    pd_peripheral_initialized = 0;
    pd_init_called = 1;
    pd_gun_port_mask = 0;
    memset(pd_peripheral_table, 0, sizeof(pd_peripheral_table));
    if (a7 && a6) {
        pd_peripheral_initialized = 1;
        kdInitSystemEx(a5, a6, a7, a8);
    }
    for (i = 0; i < 24; i++) {
        pd_peripheral_table[i].info = kdGetDeviceInfo(i);
        pd_peripheral_reset_state(&pd_peripheral_table[i]);
        pd_port_status[i] = 0;
        pd_right_trigger_latch[i] = 0;
        pd_left_trigger_latch[i] = 0;
    }
    pd_trigger_on_level = 0xc0;
    pd_trigger_off_level = 0xa0;
}

void pd_peripheral_reset_state(PdPeripheral *per)
{
    per->w0 = 0;
    per->w4 = 0;
    if (pd_logic_mode == 0) {
        per->buttons = 0;
        per->w12 = -1;
        per->w16 = 0;
        per->w20 = 0;
    } else {
        per->buttons = -1;
        per->w12 = 0;
        per->w16 = -1;
        per->w20 = -1;
    }
    per->h24 = 0;
    per->h26 = 0;
    per->h34 = 0;
    per->h32 = 0;
    per->h30 = 0;
    per->h28 = 0;
    per->w40 = 0;
    per->p36 = (void *)pd_no_device_name;
}

void pd_peripheral_decode_buttons(PdPeripheral *out, U8 *data, int unit)
{
    U32 buttons;
    data = *(U8 **)(data + 8) + 8;
    buttons = data[0] | ((U32)data[1] << 8) | 0xffff0000;
    if ((U32)(int)(signed char)data[3] >= (U32)(int)(signed char)pd_trigger_on_level) {
        buttons &= ~0x20000; pd_right_trigger_latch[unit] = 1;
    } else if ((U32)(int)(signed char)data[3] <= (U32)(int)(signed char)pd_trigger_off_level) {
        buttons |= 0x20000; pd_right_trigger_latch[unit] = 0;
    } else if (pd_right_trigger_latch[unit]) buttons &= ~0x20000;
    if ((U32)(int)(signed char)data[2] >= (U32)(int)(signed char)pd_trigger_on_level) {
        buttons &= ~0x10000; pd_left_trigger_latch[unit] = 1;
    } else if ((U32)(int)(signed char)data[2] <= (U32)(int)(signed char)pd_trigger_off_level) {
        buttons |= 0x10000; pd_left_trigger_latch[unit] = 0;
    } else if (pd_left_trigger_latch[unit]) buttons &= ~0x10000;
    if (!pd_logic_mode) buttons ^= 0xffffffff;
    out->buttons = buttons;
    out->h24 = (out->w4 & 0x10000) ? data[2] : 0;
    out->h26 = (out->w4 & 0x20000) ? data[3] : 0;
    out->h28 = (out->w4 & 0x40000) ? data[4] - 128 : 0;
    out->h30 = (out->w4 & 0x80000) ? data[5] - 128 : 0;
    out->h32 = (out->w4 & 0x100000) ? data[6] - 128 : 0;
    out->h34 = (out->w4 & 0x200000) ? data[7] - 128 : 0;
}

typedef struct {
    U32 flags;
    char reserved[16];
    char data[1];
} KdDeviceInfo;

extern int kdDevGetControllerInfo(U32 *, KdDeviceInfo *);
extern int kdGetDriverMode(int);
extern void pdExecPeripheralServerUser(void);
extern int pd_server_user_enabled;

U32 pd_peripheral_pack_capabilities(unsigned int flags)
{
    U32 buttons = (flags >> 10) & 0x003fff00;
    if (flags & 0x20000)
        buttons |= 0xf0;
    if (flags & 0x10000)
        buttons |= 0x0f;
    return buttons;
}

void pd_peripheral_read_controller_info(PdPeripheral *out, KdDeviceInfo *info)
{
    U32 state;

    /* Without controller bit 0 the SDK retains the existing scratch word. */
    if ((info->flags & 1) && kdDevGetControllerInfo(&state, info) < 0) {
        out->w4 = 0;
        out->w0 = 0;
        return;
    }
    if (kdGetDriverMode(5) == 1)
        out->w4 = pd_peripheral_pack_capabilities(state);
    else
        out->w4 = state;
    out->w0 = out->w4;
    out->p36 = info->data;
}

U32 pd_peripheral_device_type_status(PdPeripheral *out, KdDeviceInfo *info, U8 *device)
{
    switch (device[4]) {
    case 0xfc:
        return 0xff0000fc;
    case 0xff:
    case 8:
    case 5:
    case 6:
    case 0:
        return 0;
    default:
        return 0xff000000;
    }
}

void pdExecPeripheralServer(void)
{
    if (pd_server_user_enabled)
        pdExecPeripheralServerUser();
}

void pdExecPeripheralServerUser(void)
{
    int port;
    register int invert = -1;
    for (port = 0; port < 24; ++port) {
        U8 *device = (U8 *)kdGetDevice(port);
        KdDeviceInfo *info = (KdDeviceInfo *)kdGetDeviceInfo(port);
        PdPeripheral *out = &pd_peripheral_table[port];

        out->info = (int)info;
        out->w44 = out->buttons;
        pd_port_status[port] = pd_peripheral_device_type_status(out, info, device);
        if (port % 6 == 0) {
            if ((info->flags & 33) && device[2] == 0 && device[4] == 8) {
                pd_peripheral_read_controller_info(out, info);
                pd_peripheral_decode_buttons(out, device, port);
            } else {
                pd_peripheral_reset_state(out);
            }
            out->w12 = ~out->buttons;
            if (!pd_logic_mode) {
                U32 changed = out->w44 ^ out->buttons;
                out->w16 = out->buttons & changed;
                out->w20 = changed & out->w12;
            } else {
                U32 changed = out->w44 ^ out->buttons;
                changed ^= invert;
                out->w16 = out->buttons | changed;
                out->w20 = changed | out->w12;
            }
        } else {
            out->p36 = info->data;
        }
    }
}

PdPeripheral *pdGetPeripheral(int port)
{
    return &pd_peripheral_table[port];
}

extern void kdExitSystem(void);
extern int kdSetDriverMode(int, int);
extern void kdSetHandler(int, int);
extern void kdGetGunPosition(short *, short *);
extern int kdGetGunLatchedPort(void);
extern int pd_gun_handler_index;
extern const int pd_gun_latched_ports[];

void pdExitPeripheral(void)
{
    register PdPeripheral *p;
    register int *errors;

    if (pd_peripheral_initialized)
        kdExitSystem();
    memset(&pd_peripheral_table, 0, sizeof(pd_peripheral_table));
    p = pd_peripheral_table;
    errors = pd_port_status;
    do {
        pd_peripheral_reset_state(p);
        ++p;
        *errors++ = 0;
    } while (p < pd_peripheral_table + 24);
}

int pdGetPeripheralError(int port)
{
    return pd_port_status[port];
}

int pdGetPeripheralInfo(int port)
{
    unsigned int slot = port;
    return kdGetDeviceInfo(slot++);
}

void pdSetMode(int mode)
{
    kdSetDriverMode(5, mode);
}

void pdGetMode(void)
{
    kdGetDriverMode(5);
}

void pdSetOptimize(int enabled)
{
    kdSetDriverMode(0, enabled);
}

void pdGetOptimize(void)
{
    int driver_mode = kdGetDriverMode(0);
    (void)driver_mode;
}

void pdSetThreshold(unsigned char on, unsigned char off)
{
    pd_trigger_on_level = on;
    pd_trigger_off_level = off;
}

void pdGunEnter(int port_mask)
{
    if (port_mask) {
        kdSetDriverMode(8, port_mask);
        kdSetDriverMode(9, -1);
        pd_gun_port_mask = port_mask;
    }
}

void pdGunLeave(void)
{
    kdSetDriverMode(8, 0);
    kdSetDriverMode(9, 0);
    kdSetHandler(pd_gun_handler_index, 0);
    pd_gun_port_mask = 0;
}

void pdGunCheck(void)
{
    kdGetDriverMode(8);
}

void pdGunGetPosition(short *x, short *y)
{
    kdGetGunPosition(x, y);
}

void pdGunSetFlashColor(int color)
{
    kdSetDriverMode(9, color);
}

void pdGunGetFlashColor(void)
{
    int driver_mode = kdGetDriverMode(9);
    (void)driver_mode;
}

int pdGunGetLatchedPort(void)
{
    int port = kdGetGunLatchedPort();
    if (port > 0)
        port = pd_gun_latched_ports[port];
    return port;
}
