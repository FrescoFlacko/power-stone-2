/* @unit 0c2b6900-0c2b69a0 @fill 00 @poolalign 32 */
typedef struct {
    int pad0[4];
    int packet;
    int pad14[7];
    int count;
    int pad34[3];
    int current;
    int pad44[2];
    int flags;
    char pad50[0x908];
    int mode;
} RenderState;
extern RenderState gd_callback_state;
int kmiFLWCTRLLaunchPacket(int, int, int, int);
int kamui_render(int wait)
{
    int result;
    int mode;

    if ((gd_callback_state.flags & 3) == 1) {
        gd_callback_state.flags &= ~3;
        gd_callback_state.flags |= 2;
        if (wait == 1) {
            gd_callback_state.mode = 1;
            mode = 0;
        } else {
            gd_callback_state.mode = 0;
            mode = 1;
        }
        result = kmiFLWCTRLLaunchPacket(1, mode, gd_callback_state.packet, 0);
        gd_callback_state.current++;
        gd_callback_state.current = (unsigned int)gd_callback_state.current %
                                  (unsigned int)gd_callback_state.count;
    } else {
        result = -1;
    }
    return result;
}
