/* @unit 0c2e18e0-0c2e19a0 @fill 00 @poolalign 32 */
typedef struct { unsigned int reserved, count, command[15]; } PlaneSetup;
extern PlaneSetup kamui_plane_setup;
extern int kamui_set_background_depth(int, float);
extern int kmyGetBGPlaneBase(int, int);
extern int kamui_copy_to_vram(int, int, int);
extern int kmySetSkipCount(int, int);
int kamui_initialize_bg_plane(int state)
{
    int base;
    PlaneSetup *p = &kamui_plane_setup;
    p->command[0] = 0x80800000;
    p->command[1] = 0x20800000;
    p->command[2] = 0;
    p->command[3] = 0x40000000;
    p->command[4] = 0x43820000;
    p->command[5] = 0x3727c5ac;
    p->command[6] = 0xff000000;
    p->command[7] = 0x43160000;
    p->command[8] = 0x40000000;
    p->command[9] = 0x3727c5ac;
    p->command[10] = 0xff000000;
    p->command[11] = 0x440c0000;
    p->command[12] = 0x43820000;
    p->command[13] = 0x3727c5ac;
    p->command[14] = 0xff000000;
    p->count = 60;
    kamui_set_background_depth(state, *(float *)&p->command[5]);
    kmyGetBGPlaneBase(state, (int)&base);
    kamui_copy_to_vram(base, (int)p->command, p->count);
    return kmySetSkipCount(state, p->command[0]);
}
