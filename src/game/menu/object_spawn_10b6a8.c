/* @unit 0c10b6a8-0c10b6e4 @fill 00 */
extern void menu_score_display_phase_tick(int p);
int object_create_with_initializer(int, int, int);
int menu_score_display_spawn(int a4);
int menu_score_display_spawn(int a4)
{
    int t0;

    if ((t0 = object_create_with_initializer(0x8, 0x1, 0x12)) != 0) {
        *(signed char *)((t0 + 0x1)) = -1;
        *(unsigned int *)((t0 + 0x4)) = (int)menu_score_display_phase_tick;
        *(unsigned char *)((t0 + 0x2)) = a4;
        return t0;
    }
    return 0x0;
}
