/* @unit 0c115d96-0c115dc8 @fill 00 */
extern void shop_intro_actor_tick(int p);
int object_create_with_initializer(int, int, int);
int shop_intro_actor_spawn(void)
{
    int t0;

    if ((t0 = object_create_with_initializer(0x5, 0x0, 0x1)) != 0) {
        *(signed char *)((t0 + 0x1)) = -1;
        *(unsigned int *)((t0 + 0x4)) = (int)shop_intro_actor_tick;
        return t0;
    }
    return 0x0;
}
