/* @unit 0c2b63e0-0c2b6420 @fill 00 @poolalign 32 */
int kamui_register_event_callback(int, int, int);
extern int kamui_default_0c8bf10c;

int kamui_set_palext_callback(int a4)
{
    return kamui_register_event_callback(0xB, a4, (int)&kamui_default_0c8bf10c);
}
