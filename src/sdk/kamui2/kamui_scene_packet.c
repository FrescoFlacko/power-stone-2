/* @unit 0c2b6860-0c2b6900 @fill 00 @poolalign 32 */
typedef struct {
    char pad00[16];
    int packet;
    char pad14[28];
    int capacity;
    char pad34[12];
    int index;
    char pad44[8];
    unsigned int state;
    char pad50[2312];
    int wait;
} SceneState;
extern SceneState gd_callback_state;
extern int kmiFLWCTRLLaunchPacket(int, int, int, int);

int kamui_render_rect(int wait)
{
    int result;
    int mode;

    if ((gd_callback_state.state & 3) == 1) {
        gd_callback_state.state &= ~3;
        gd_callback_state.state |= 2;
        if (wait == 1) {
            gd_callback_state.wait = 1;
            mode = 0;
        } else {
            gd_callback_state.wait = 0;
            mode = 1;
        }
        result = kmiFLWCTRLLaunchPacket(2, mode, gd_callback_state.packet, 0);
        gd_callback_state.index++;
        gd_callback_state.index = (unsigned int)gd_callback_state.index %
                                  (unsigned int)gd_callback_state.capacity;
    } else {
        result = -1;
    }
    return result;
}
