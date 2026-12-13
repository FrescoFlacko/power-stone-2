/* @unit 0c2b6420-0c2b6460 @fill 00 @poolalign 32 -align16 */
typedef unsigned int u32;
extern int kamui_register_event_callback(int, u32, u32);

/* manual: Register an event-four callback and context. */
int kamui_set_strip_overrun_callback(u32 callback, u32 context)
{
    return kamui_register_event_callback(4, callback, context);
}
