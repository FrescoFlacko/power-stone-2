/* @unit 0c2c7820-0c2c78a0 @fill 00 @poolalign 32 */
typedef struct { int reserved[9]; unsigned int flags; } FlagPacket;
typedef struct { int reserved[34]; FlagPacket *packet; } FlagContext;
int kamui_is_native_buffer_desc(int);
int kamui_enable_horizontal_scaler(int state, int enable)
{
    if (!kamui_is_native_buffer_desc(state)) return 0xeeee;
    state = (int)((FlagContext *)state)->packet;
    if (enable) ((FlagPacket *)state)->flags = (int)((FlagPacket *)state)->flags | 0x10000;
    else ((FlagPacket *)state)->flags = (int)((FlagPacket *)state)->flags & 0xfffeffff;
    return 0;
}
