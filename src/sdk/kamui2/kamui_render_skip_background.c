/* @unit 0c2e15c0-0c2e1674 @fill 00 @shc 5.1r13 -extra=a=800 */
typedef struct {
    unsigned int reserved[2];
    unsigned int control;
} BackgroundCommand;

typedef struct {
    unsigned int reserved[9];
    void *base;
} BackgroundInfo;

typedef struct {
    unsigned int state[6];
    BackgroundInfo bg;
    unsigned int reserved2[18];
    BackgroundCommand *command;
} RenderPacket;

int kamui_is_native_buffer_desc(RenderPacket *packet);

int kmySetSkipCount(RenderPacket *packet, unsigned int control)
{
    unsigned int skip = 1;
    RenderPacket *selected;
    if (!kamui_is_native_buffer_desc(packet))
        return 0xEEEE;
    selected = packet;
    if (control & 0x02000000) {
        ++skip;
        if (control & 0x01000000)
            ++skip;
        if ((control & 0x00400000) == 0)
            ++skip;
    }

    {
        selected->command->control = (selected->command->control & 0x00FFFFFF) | ((skip & 7) << 24);
    }
    return 0;
}

int kmyGetBGPlaneBase(RenderPacket *packet, void **base)
{
    if (!kamui_is_native_buffer_desc(packet))
        return 0xEEEE;
    {
        BackgroundInfo *background = &packet->bg;
        *base = background->base;
    }
    return 0;
}
