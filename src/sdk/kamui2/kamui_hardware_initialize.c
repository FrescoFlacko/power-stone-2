/* @unit 0c2cb860-0c2cbc1c @fill 00:0009 @poolalign 32 -extra=a=800 -noloop -speed */
typedef unsigned int U32;
#define WORD(a) (*(volatile U32 *)(a))
extern U32 kamui_read_register(U32 reg);
extern void kmiWriteRegister(U32 reg, U32 value);
extern void kamui_mem_copy(void *dst, const void *src, U32 size);
extern volatile U32 kmy_init_flags;
extern volatile U32 kamui_hardware_class;
extern volatile U32 kmy_sysbus_feature_mask;
extern volatile U32 kmy_sysbus_revision;

int kamui_wait_scanline_wrap(void)
{
    U32 start = WORD(0xffd8000c);
    int status;
    int timed_out = 1;
    int completed = 0;
    if (start - WORD(0xffd8000c) < 15625) {
        do {
            status = kamui_read_register(268);
            if (status & 1023) {
                (&timed_out)[0] = completed;
                break;
            }
        } while (start - WORD(0xffd8000c) < 15625);
    }
    if ((&timed_out)[0] == completed) {
        if (start - WORD(0xffd8000c) < 15625) {
            do {
                status = kamui_read_register(268);
                if (!(status & 1023))
                    break;
            } while (start - WORD(0xffd8000c) < 15625);
        }
    }
    return 0;
}

/* Kamui: detects the PVR revision, programs its registers and clears the eight-megabyte VRAM aperture. */
int kmyInitializeHardware(unsigned int options)
{
    U32 flags;
    U32 id, revision, format, value, fog = 0, timing = 0x0dd18957;
    U32 zero;
    int i;
    flags = options & 0xffff0000;
    kmy_init_flags = flags;
    id = kamui_read_register(0);
    revision = kamui_read_register(4);
    kamui_hardware_class = 5;
    if (id != 0x17fd11db) {
        kamui_hardware_class = 5;
    } else if (revision == 1) {
        kamui_hardware_class = 5;
    } else if (revision >= 17) {
        kamui_hardware_class = 6;
        fog = 0x00800408;
        if (!flags)
            timing = 0x15d1c951;
        else
            timing = 0x15d1c955;
    }
    format = *(U32 *)0xa05f689c; /* system bus revision */
    kmy_sysbus_revision = format;
    switch (format) {
    case 0: kmy_sysbus_feature_mask = 0; value = 0; break;
    case 1: kmy_sysbus_feature_mask = 1; value = 0; break;
    case 2: kmy_sysbus_feature_mask = 3; value = 0x101; break;
    case 4: case 5: case 6: kmy_sysbus_feature_mask = 127; value = 0x10101; break;
    case 8: kmy_sysbus_feature_mask = 127; value = 0x101; break;
    case 9: kmy_sysbus_feature_mask = 111; value = 0x101; break;
    default: kmy_sysbus_feature_mask = 239; value = 0x101; break;
    }
    kmiWriteRegister(0xa8, timing);
    kmiWriteRegister(0xa0, 32);
    kmiWriteRegister(8, 0);
    kmiWriteRegister(0xe4, 3);
    kmiWriteRegister(72, 9);
    kamui_wait_scanline_wrap();
    kmiWriteRegister(68, kamui_read_register(68) & 0x00800000);
    kmiWriteRegister(92, 0);
    kmiWriteRegister(104, 0x02800000);
    kmiWriteRegister(108, 0x01e00000);
    if (kamui_hardware_class == 6) {
        kmiWriteRegister(0x110, 0x00093f39);
        kmiWriteRegister(0x98, fog);
    } else {
        kmiWriteRegister(0x110, 0x00092039);
    }
    kmiWriteRegister(76, 160);
    kmiWriteRegister(116, 0);
    kmiWriteRegister(120, 0x3f800000);
    kmiWriteRegister(132, 0);
    kmiWriteRegister(48, value);
    kmiWriteRegister(176, 0x007f7f7f);
    kmiWriteRegister(180, 0x007f7f7f);
    kmiWriteRegister(192, 0);
    kmiWriteRegister(188, 0xffffffff);
    kmiWriteRegister(128, 7);
    kmiWriteRegister(136, 0x3727c5a0);
    kmiWriteRegister(140, 0x01203000);
    kmiWriteRegister(116, 1);
    if (kamui_hardware_class != 6)
        while (1) {}
    kmiWriteRegister(124, kamui_hardware_class == 6 ? 0x0027df77 : 0x0007df77);
    zero = 0;
    for (i = 0; i < 0x200000; i++)
        kamui_mem_copy((void *)(0xa5000000 + i * 4), &zero, 4);
    return 0;
}

U32 kamui_get_init_flags(void)
{
    return kmy_init_flags;
}

U32 kamui_get_hardware_class(void)
{
    return kamui_hardware_class;
}

U32 kamui_get_sysbus_revision(void)
{
    return kmy_sysbus_revision;
}
