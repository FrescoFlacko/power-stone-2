/* @unit 0c021b98-0c021eb4 @fill 00 -extra=a=400 */
extern int controller_pad_port_ids[];
/* Controller translation: map the SDK button masks (pressed on both support and on words) to game buttons,
   turn the analog stick into magnitude, angle and an eight-way direction, and poll both ports. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Peripheral {
    u32 id, support, on, off, press, release;
    u16 r, l;
    short x1, y1, x2, y2;
} Peripheral;
typedef struct PadState {
    int present;
    u16 kind, angle, magnitude, raw, held, buttons;
} PadState;
#define PORTS (controller_pad_port_ids)
extern PadState modem_vs_pad_local_input[];
#define PADS modem_vs_pad_local_input
extern Peripheral *pdGetPeripheral(int port);
extern float math_signed_sqrt(float value);
extern int math_atan_angle16(float slope);

void pad_buttons_from_peripheral(u16 *out, Peripheral *pad)
{
    if ((pad->support & 0x10) && (pad->on & 0x10))
        *out |= 0x2000;
    if ((pad->support & 0x20) && (pad->on & 0x20))
        *out |= 0x1000;
    if ((pad->support & 0x40) && (pad->on & 0x40))
        *out |= 0x800;
    if ((pad->support & 0x80) && (pad->on & 0x80))
        *out |= 0x400;
    if ((pad->support & 0x400) && (pad->on & 0x400))
        *out |= 0x200;
    if ((pad->support & 4) && (pad->on & 4))
        *out |= 0x100;
    if ((pad->support & 0x200) && (pad->on & 0x200))
        *out |= 0x80;
    if ((pad->support & 2) && (pad->on & 2))
        *out |= 0x40;
    if ((pad->support & 0x100) && (pad->on & 0x100))
        *out |= 8;
    if ((pad->support & 1) && (pad->on & 1))
        *out |= 4;
    if ((pad->support & 0x20000) && (pad->on & 0x20000))
        *out |= 8;
    if ((pad->support & 0x10000) && (pad->on & 0x10000))
        *out |= 4;
    if ((pad->support & 8) && (pad->on & 8))
        *out |= 0x8000;
}

void pad_stick_direction_bits(PadState *s, short x, short y)
{
    float fx, fy;
    u16 dir;
    if ((s->magnitude = (int)math_signed_sqrt((float)(int)((u32)(x * x) + (u32)(y * y)))) > 15) {
        fx = (float)x;
        fy = (float)y;
        if (fx == 0.0f)
            fx = 0.000001f;
        s->angle = math_atan_angle16(-fy / fx) & 0xffff;
        if (fx < 0.0f)
            s->angle += 0x8000;
        s->angle += 0x4000;
        if (s->angle == 0)
            s->angle = 1;
        dir = 0;
        switch (((s->angle + 0x1000) / 0x2000) & 7) {
        case 0:
            dir = 0x1000;
            break;
        case 1:
            dir = 0x1400;
            break;
        case 2:
            dir = 0x400;
            break;
        case 3:
            dir = 0x2400;
            break;
        case 4:
            dir = 0x2000;
            break;
        case 5:
            dir = 0x2800;
            break;
        case 6:
            dir = 0x800;
            break;
        case 7:
            dir = 0x1800;
            break;
        }
        s->buttons |= dir;
        s->raw |= dir;
    }
}

void pad_state_poll_ports(void)
{
    int i;
    PadState *s = PADS;
    Peripheral *pad;
    for (i = 0; i < 2; i++, s++) {
        s->angle = 0;
        s->magnitude = 0;
        pad = pdGetPeripheral(PORTS[i]);
        if ((pad->support & 0x6fe) == 0x6fe) {
            if ((pad->support & 0x101) == 0x101)
                s->kind = 2;
            else
                s->kind = 1;
            s->present = 1;
            s->raw = 0;
            pad_buttons_from_peripheral(&s->raw, pad);
            s->buttons = s->held = s->raw;
            s->buttons &= 0xc3ff;
            if (pad->support & 0xc0000)
                pad_stick_direction_bits(s, pad->x1, pad->y1);
        } else {
            s->present = 0;
            s->kind = 0;
            s->raw = 0;
            s->held = 0;
            s->buttons = 0;
        }
    }
}
