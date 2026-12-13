/* @unit 0c2b64e0-0c2b6520 @fill 00 @poolalign 32 */
int kamui_register_event_callback(int, int, int);

int kamui_set_wait_vsync_callback(int a4, int a5)
{
    return kamui_register_event_callback(0x7, a4, a5);
}
