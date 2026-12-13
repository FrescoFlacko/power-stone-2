/* @unit 0c2b0d2c-0c2b0f04 @fill 00 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef struct {
    Uint8 on;
    Uint8 old;
    Uint8 connect;
    Uint8 remove;
    Uint8 response;
    Uint8 dst_ap;
    Uint8 src_ap;
    Uint8 datasize;
    void *recvdata;
    Sint32 errcode;
    Uint32 reserved[2];
} KDS_DEVICE;
typedef struct {
    Uint32 function;
    Uint8 fd[3][4];
    Uint8 is_root;
    Uint8 area_code;
    Uint8 connector_dir[2];
    char product_name[32];
    char license[64];
    Uint16 stdby_pow;
    Uint16 max_pow;
} KDS_DEVICEINFO;
extern const KDS_DEVICEINFO *kdGetDeviceInfo(Sint32 device);
extern const KDS_DEVICE *kdGetDevice(Sint32 device);
extern const Uint8 *kdDevGetFD(const KDS_DEVICEINFO *dev, Uint32 func);
extern void kdSetGunCallback(Sint32 (*func)(void));
typedef struct {
    Uint8 lang;
    Uint8 type;
    Uint8 led;
    Uint8 led_ctrl;
} PDS_KEYBOARDINFO;
typedef struct {
    Uint8 ctrl;
    Uint8 led;
    Uint8 key[6];
    PDS_KEYBOARDINFO *info;
} PDS_KEYBOARD;
typedef struct PDS_PERIPHERALINFO {
    Uint32 type;
    Uint32 reserved[3];
    Uint8 is_root;
    Uint8 area_code;
    Uint8 connector_dir[2];
    char product_name[32];
    char license[64];
    Uint16 stdby_pow;
    Uint16 max_pow;
} PDS_PERIPHERALINFO;
typedef struct PDS_PERIPHERAL {
    Uint32 id;
    Uint32 support;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
    Uint16 r, l;
    Sint16 x1, y1, x2, y2;
    char *name;
    void *extend;
    Uint32 old;
    struct PDS_PERIPHERALINFO *info;
} PDS_PERIPHERAL;
extern const PDS_PERIPHERAL *pdGetPeripheral(Uint32 port);
extern void pdGunSetCallback(Sint32 (*func)(void));
typedef Uint16 SY_TMR_CLOCK;
extern void syTmrGenSetInt(void (*func)(void *), void *arg);
extern Sint32 syTmrInt1Set(Uint32 count, void (*func)(void *), void *arg);
extern Sint32 syTmrInt1SetEx(Uint32 count, void (*func)(void *), void *arg,
                      SY_TMR_CLOCK clock);
typedef unsigned long size_t;
extern void *memset(void *s, int c, size_t n);
extern const Uint8 pd_kbd_scan_ports[4];
extern Uint32 pd_keyboard_function;
extern PDS_KEYBOARD pd_kbd_data[24];
extern PDS_KEYBOARDINFO pd_kbd_info[24];
void pdKbdInit(void);
void pdSetKbdData(long port, const KDS_DEVICE *device,
                         const KDS_DEVICEINFO *info, const unsigned char *function_data);
void pdSetKbdDataNull(long port);
const PDS_KEYBOARDINFO *pdKbdGetInfo(unsigned long port);
const PDS_KEYBOARD *pdKbdGetData(unsigned long port);
void pdKbdExecServer(void);
void pdKbdExit(void);

void pdKbdInit(void)
{
    Sint32 i;
    memset(pd_kbd_data, 0, sizeof(pd_kbd_data));
    memset(pd_kbd_info, 0, sizeof(pd_kbd_info));
    for (i = 0; i < 24; i++) {
        pd_kbd_data[i].info = &pd_kbd_info[i];
    }
    kdSetHandler(pd_keyboard_function, pdKbdExecServer);
}

void pdSetKbdData(long port, const KDS_DEVICE *device,
                         const KDS_DEVICEINFO *info, const unsigned char *function_data)
{
    PDS_KEYBOARD *report;
    PDS_KEYBOARDINFO *layout;
    const Uint8 *input;
    Uint8 *keys;
    Uint32 i;
    input = device->recvdata;
    input += 8;
    report = &pd_kbd_data[port];
    layout = report->info;
    report->ctrl = *input++;
    report->led = *input++;
    keys = report->key;
    for (i = 0; i < sizeof(report->key); i++) {
        *keys++ = *input++;
    }
    if (function_data) {
        layout->lang = function_data[0];
        layout->type = function_data[1];
        layout->led = function_data[2];
        layout->led_ctrl = function_data[3];
    }
}

void pdSetKbdDataNull(long port)
{
    PDS_KEYBOARD *report;
    PDS_KEYBOARDINFO *layout;
    Uint8 *keys;
    Uint32 i;
    report = &pd_kbd_data[port];
    layout = report->info;
    report->ctrl = 0;
    report->led = 0;
    keys = report->key;
    for (i = 0; i < sizeof(report->key); i++) {
        *keys++ = 0;
    }
    layout->lang = 0;
    layout->type = 0;
    layout->led = 0;
    layout->led_ctrl = 0;
}

const PDS_KEYBOARDINFO *pdKbdGetInfo(unsigned long port)
{
    return &pd_kbd_info[port];
}

const PDS_KEYBOARD *pdKbdGetData(unsigned long port)
{
    const PDS_PERIPHERAL *peripheral = pdGetPeripheral(port);
    if (peripheral->info->type & (1 << 6)) {
        return &pd_kbd_data[port];
    }
    return ((void *)0);
}

void pdKbdExecServer(void)
{
    Sint32 port;
    const KDS_DEVICE *device;
    const KDS_DEVICEINFO *info;
    const Uint8 *function_data;
    Uint32 i;
    for (i = 0; i < sizeof(pd_kbd_scan_ports); i++) {
        port = pd_kbd_scan_ports[i];
        device = kdGetDevice(port);
        info = kdGetDeviceInfo(port);
        function_data = kdDevGetFD(info, 0x00000040);
        if ((info->function & 0x00000040) && !device->connect &&
            device->response == 0x08) {
            pdSetKbdData(port, device, info, function_data);
        } else {
            pdSetKbdDataNull(port);
        }
    }
}

void pdKbdExit(void)
{
    Sint32 i;
    kdSetHandler(pd_keyboard_function, ((void *)0));
    memset(pd_kbd_data, 0, sizeof(pd_kbd_data));
    memset(pd_kbd_info, 0, sizeof(pd_kbd_info));
    for (i = 0; i < 24; i++) {
        pd_kbd_data[i].info = &pd_kbd_info[i];
    }
}
