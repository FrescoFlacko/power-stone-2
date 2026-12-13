/* @unit 0c02fe7c-0c03036c @fill 00 -extra=a=400 */
#include "ps2_fixed_addr.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
#define B(p, o) (*(s8 *)((u8 *)(p) + (o)))
#define H(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S(p, o) (*(short *)((u8 *)(p) + (o)))
#define L(p, o) (*(int *)((u8 *)(p) + (o)))
#define W(p, o) L(p, o)
extern const int controller_poll_port_ids[];
typedef struct {
    int word[10];
} PadState;
extern PadState controller_port_inputs[];
typedef struct {
    char pad[12];
    unsigned short angle;
    unsigned short magnitude;
    short pressed;
    char pad2[14];
    short held;
} Pad;
extern void *pdGetPeripheral(int);
extern void *pdGetPeripheralInfo(int);
void controller_map_pressed_buttons(u16 *, u8 *);
void controller_update_analog_direction(Pad *, short, short);
typedef struct {
    int online;
    signed char type, slot_a, slot_b;
    char reserved;
    unsigned char axes[4];
    unsigned short angle, magnitude;
    unsigned short pressed, previous_pressed, pressed_edge, released_edge;
    unsigned short digital, previous_digital, digital_edge, digital_released;
    unsigned short held, previous_held, held_edge, held_released;
} PolledPad;
extern PolledPad request_settings_saved_slots[];
void controller_reset_polled_states(void)
{
    int count;
    int i;
    PolledPad *p = request_settings_saved_slots;
    unsigned char neutral;
    count = 4;
    neutral = 128;
    i = 0;
    do {
        unsigned char *byte;
        p->online = 0;
        p->pressed = 0;
        p->previous_pressed = 0;
        p->pressed_edge = 0;
        p->released_edge = 0;
        byte = p->axes;
        do {
            *byte = neutral;
            byte++;
        } while (byte < p->axes + 4);
        ++i;
        ++p;
    } while (i < count);
}
void controller_poll_active_ports(void)
{
    PolledPad *pad = request_settings_saved_slots;
    char *peripheral;
    void *slot1, *slot2;
    int port, j;
    for (port = 0; port < 4; ++port, ++pad) {
        pad->angle = 0;
        pad->magnitude = 0;
        peripheral = (char *)pdGetPeripheral(controller_poll_port_ids[port]);
        if ((W(peripheral, 4) & 1790) == 1790) {
            if ((W(peripheral, 4) & 0x101) == 0x101)
                pad->type = 2;
            else
                pad->type = 1;
            switch (port) {
            case 0:
                slot2 = pdGetPeripheralInfo(1);
                slot1 = slot2;
                slot2 = pdGetPeripheralInfo(2);
                break;
            case 1:
                slot1 = pdGetPeripheralInfo(7);
                slot2 = pdGetPeripheralInfo(8);
                break;
            case 2:
                slot1 = pdGetPeripheralInfo(13);
                slot2 = pdGetPeripheralInfo(14);
                break;
            case 3:
                slot1 = pdGetPeripheralInfo(19);
                slot2 = pdGetPeripheralInfo(20);
                break;
            }
            pad->slot_a = 0;
            if (W(slot1, 0) == 14)
                pad->slot_a |= 1;
            if (W(slot1, 0) & 256)
                pad->slot_a |= 2;
            pad->slot_b = 0;
            if (W(slot2, 0) == 14)
                pad->slot_b |= 1;
            if (W(slot2, 0) & 256)
                pad->slot_b |= 2;
            pad->online = 1;
            pad->previous_pressed = pad->pressed;
            pad->previous_digital = pad->digital;
            pad->previous_held = pad->held;
            pad->pressed = 0;
            controller_map_pressed_buttons(&pad->pressed, (u8 *)peripheral);
            pad->held = pad->digital = pad->pressed;
            pad->held &= 0xc3ff;
            if (W(peripheral, 4) & 0xc0000)
                controller_update_analog_direction((Pad *)pad, S(peripheral, 28),
                                                   S(peripheral, 30));
            pad->pressed_edge = pad->pressed & ~pad->previous_pressed;
            pad->released_edge = pad->previous_pressed & ~pad->pressed;
            pad->digital_edge = pad->digital & ~pad->previous_digital;
            pad->digital_released = pad->previous_digital & ~pad->digital;
            pad->held_edge = pad->held & ~pad->previous_held;
            pad->held_released = pad->previous_held & ~pad->held;
        } else {
            pad->online = 0;
            pad->type = 0;
            pad->released_edge = 0;
            pad->pressed_edge = 0;
            pad->pressed = 0;
            pad->previous_pressed = 0;
            pad->digital_released = 0;
            pad->digital_edge = 0;
            pad->digital = 0;
            pad->previous_digital = 0;
            pad->held_released = 0;
            pad->held_edge = 0;
            pad->held = 0;
            pad->previous_held = 0;
        }
    }
    for (j = 0; j < 4; ++j)
        controller_port_inputs[j] = ((PadState *)request_settings_saved_slots)[j];
}

int controller_get_device_type(int a4)
{
    struct entry {
        signed char state;
        char pad[39];
    };
    extern struct entry polled_pad_device_types[];
    switch (polled_pad_device_types[(signed char)a4].state) {
    case 1:
        return 1;
    case 2:
        return 2;
    default:
        return 0;
    }
}

void controller_copy_polled_states(void)
{
    int i;
    struct mv10 {
        int w[10];
    };
    for (i = 0; i < 4; i++) {
        /* controller_port_inputs / request_settings_saved_slots: fixed addresses on the Dreamcast
           build; with the symbols SHC swaps the operands of the strength-reduced base adds. */
        PS2_FIXED_ARRAY(struct mv10 *, controller_port_inputs, 0x0c5426c4)
        [i] = PS2_FIXED_ARRAY(struct mv10 *, request_settings_saved_slots, 0x0c542764)[i];
    }
}

float math_signed_sqrt(float);
int math_atan_angle16(float);
void controller_update_analog_direction(Pad *pad, short x, short y)
{
    float fx, fy;
    if ((pad->magnitude = (int)math_signed_sqrt(
             (float)(int)((unsigned int)((int)x * x) + (unsigned int)((int)y * y)))) > 15) {
        int direction;
        fx = (float)x;
        fy = (float)y;
        if (fx == 0.0f)
            fx = 0.000001f;
        pad->angle = math_atan_angle16(-fy / fx) & 65535U;
        if (fx < 0.0f)
            pad->angle += 32768;
        pad->angle += 16384;
        if (pad->angle == 0)
            pad->angle = 1;
        direction = 0;
        switch ((((unsigned short)pad->angle + 4096) / 8192) & 7) {
        case 0:
            direction = 4096;
            break;
        case 1:
            direction = 5120;
            break;
        case 2:
            direction = 1024;
            break;
        case 3:
            direction = 9216;
            break;
        case 4:
            direction = 8192;
            break;
        case 5:
            direction = 10240;
            break;
        case 6:
            direction = 2048;
            break;
        case 7:
            direction = 6144;
            break;
        }
        pad->held |= direction;
        pad->pressed |= direction;
    } else
        pad->magnitude = 0;
}

void controller_map_pressed_buttons(u16 *out, u8 *in)
{
#define MAP(a, b)                             \
    if ((L(in, 4) & (a)) && (L(in, 8) & (a))) \
    *out |= (b)
    MAP(0x10, 0x2000);
    MAP(0x20, 0x1000);
    MAP(0x40, 0x0800);
    MAP(0x80, 0x0400);
    MAP(0x400, 0x0200);
    MAP(4, 0x0100);
    MAP(0x200, 0x0080);
    MAP(2, 0x0040);
    MAP(0x20000, 8);
    MAP(0x10000, 4);
    MAP(0x100, 2);
    MAP(1, 1);
    MAP(8, 0x8000);
#undef MAP
}
