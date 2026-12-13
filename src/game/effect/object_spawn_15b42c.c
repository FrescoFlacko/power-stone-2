/* @unit 0c15b42c-0c15b478 @fill 00 */
extern int effect_raised_puff_sequence_tick(int a4, int a5, int a6, int a7);
int object_create_with_initializer(int, int, int);
void effect_spawn_raised_puff_sequence(int a4, int a5);
void effect_spawn_raised_puff_sequence(int a4, int a5)
{
    int t0;

    if ((t0 = object_create_with_initializer(0x5, 0x0, 0x1)) != 0) {
        *(signed char *)((t0 + 0x1)) = -1;
        *(unsigned int *)((t0 + 0x4)) = (int)effect_raised_puff_sequence_tick;
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x28)) = *(struct mv3 *)(a4);
        }
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x4C)) = *(struct mv3 *)(a5);
        }
    }
}
