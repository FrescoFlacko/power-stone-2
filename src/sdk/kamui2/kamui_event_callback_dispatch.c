/* @unit 0c2ca0e0-0c2ca124 @fill 00 @poolalign 32 */
typedef struct {
    void (*fn)(void *);
    void *arg;
} EventCallback;

#define callback_table ((EventCallback *)0x0c8d09b0)

int kamui_dispatch_event_callback(int event)
{
    while (0U) {}
    callback_table[event].fn(callback_table[event].arg);
    return 0;
}
