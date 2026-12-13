/* @unit 0c2ca820-0c2ca9e0 @fill 00 -extra=a=800 */

typedef struct { unsigned int other[9]; unsigned int scaler; } KamuiRegisterBank;

struct KamuiScaleContext {
    unsigned char state[136];
    KamuiRegisterBank *register_bank;
};
extern int kamui_is_native_buffer_desc(void *context);

int kamui_set_vertical_scale_mode(struct KamuiScaleContext *context, unsigned int scale_mode)
{
    KamuiRegisterBank *registers;
    unsigned int value;
    unsigned int standard_scale;
    unsigned int double_scale;
    if (!kamui_is_native_buffer_desc(context)) return 0xeeee;
    {
        struct KamuiScaleContext *hold = context;
        registers = hold->register_bank;
    }
    double_scale = 0x800;
    standard_scale = 0x400;
    switch (scale_mode) {
    case 0: value = standard_scale; break;
    case 1: value = 0x401; break;
    case 2: case 4: value = double_scale; break;
    case 3: value = 0x472; break;
    case 10: value = 0x8e3; break;
    case 20: value = 0x3de; break;
    case 21: value = 0x3bf; break;
    case 22: value = 0x3a2; break;
    case 23: value = 0x387; break;
    case 24: value = 0x36d; break;
    case 30: value = 0x7bd; break;
    case 31: value = 0x780; break;
    case 32: value = 0x745; break;
    case 33: value = 0x70f; break;
    case 34: value = 0x6db; break;
    case 5: case 6: case 7: case 8: case 9:
    case 11: case 12: case 13: case 14: case 15: case 16:
    case 17: case 18: case 19:
    case 25: case 26: case 27: case 28: case 29:
    default: value = standard_scale; break;
    }
    {
        /* Keep the scaler register's unrelated upper bits. */
        registers->scaler = registers->scaler & 0xffff0000;
        registers->scaler |= value;
        return 0;
    }
}
