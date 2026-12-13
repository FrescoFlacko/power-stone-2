/* @unit 0c2cbee0-0c2cbf78 @fill 00 @poolalign 32 */
typedef struct {
    char pad[0x940];
    int flag;
} CallbackState;
typedef struct {
    int *remaining;
    int *flag;
    int timeout;
} VBlankWait;

extern CallbackState gd_callback_state;
extern int kamui_get_interrupt_level(void);
extern int kamui_dispatch_event_callback(int event);

int kmWaitVBlank(void)
{
    VBlankWait wait;
    int (*dispatch)(int);
    int seen;
    int result;

    if (kamui_get_interrupt_level() == 0) {
        seen = gd_callback_state.flag;
        (&wait)->flag = &gd_callback_state.flag;
        wait.timeout = 0x100000;
        (&wait)->remaining = &wait.timeout;
        dispatch = kamui_dispatch_event_callback;
        if (*wait.flag == seen && *wait.remaining != 0) {
            do {
                dispatch(7);
                --*wait.remaining;
            } while (*wait.flag == seen && *wait.remaining != 0);
        }
        if (*wait.remaining == 0)
            result = 0xeeee;
        else
            result = 0;
    } else {
        result = 0;
    }
    return result;
}
