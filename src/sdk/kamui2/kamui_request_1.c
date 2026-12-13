/* @unit 0c2b64a0-0c2b64e0 @fill 00 @poolalign 32 */
int kamui_register_event_callback(int, int, int);

int kamui_set_vsync_callback(int a4, int a5)
{
    return kamui_register_event_callback(0x1, a4, a5);
}
