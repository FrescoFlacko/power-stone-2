/* @unit 0c2b6320-0c2b6360 @fill 00 @poolalign 32 -align16 */
typedef unsigned int u32;
extern int kamui_register_event_callback(int, u32, u32);

/* manual: Register an event-five callback and context. */
int kamui_set_end_of_vertex_callback(u32 callback, u32 context)
{
    return kamui_register_event_callback(5, callback, context);
}
