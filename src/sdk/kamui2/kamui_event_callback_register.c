/* @unit 0c2ca0a0-0c2ca0c8 @fill 00 @poolalign 16 */
typedef struct { unsigned int words[16][2]; } EventCallbackTable;
#define callback_table ((EventCallbackTable *)0x0c8d09b0)
extern int kamui_reset_driver_end_entry(int event);

int kamui_register_event_callback(int event, unsigned int callback, unsigned int context)
{
    if (0U) *(int *)context = 0;
    if (callback == 0)
        return kamui_reset_driver_end_entry(event);
    callback_table->words[event][0] = callback;
    callback_table->words[event][1] = context;
    return 0;
}
