/* @unit 0c2e20e0-0c2e21a0 @fill 00 @poolalign 32 */
typedef struct {
    int reserved[2];
    unsigned int ta_128, reserved2, ta_124, ta_130;
    unsigned int ta_12c, ta_164, ta_13c, reserved3, reserved4;
    int reserved5;
    unsigned int ta_140;
} TAState;

typedef struct {
    int reserved[4];
    int active;
    int reserved2;
    TAState state;
} Packet;

extern int kamui_is_native_buffer_desc(Packet *packet);
extern void kmiWriteRegister(int reg, unsigned int value);
extern int kamui_read_register(int reg);

/* manual: a scoped packet/state pointer retains the original spill and register-write sequence. */
int kmySetupTA(Packet *packet)
{
    if (!kamui_is_native_buffer_desc(packet))
        return 0xeeee;
    {
        Packet *p = packet;
        TAState *state = &p->state;
        p->active = 0;
        kmiWriteRegister(8, 1);
        kmiWriteRegister(8, 0);
        kmiWriteRegister(0x13c, state->ta_13c);
        kmiWriteRegister(0x140, state->ta_140);
        kmiWriteRegister(0x124, state->ta_124);
        kmiWriteRegister(0x128, state->ta_128);
        kmiWriteRegister(0x12c, state->ta_12c);
        kmiWriteRegister(0x130, state->ta_130);
        kmiWriteRegister(0x164, state->ta_164);
        kmiWriteRegister(0x144, 0x80000000);
        kamui_read_register(0x144);
    }
    return 0;
}
