/* @unit 0c2b6360-0c2b63a0 @fill 00 @poolalign 32 */
int kamui_register_event_callback(int, int, int);
extern int kamui_default_0c8bf104;

int kamui_set_fatal_error_callback(int a4)
{
    return kamui_register_event_callback(0x8, a4, (int)&kamui_default_0c8bf104);
}
