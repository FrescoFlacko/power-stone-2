/* @unit 0c0deb00-0c0deb54 @fill 00 */
extern void effect_debris_burst_emitter_tick(int object);
int object_create_with_initializer(int, int, int);
void effect_spawn_debris_burst_emitter(int a4, int a5)
{
    int t0;

    if ((t0 = object_create_with_initializer(0x5, 0x0, 0x1)) != 0) {
        *(signed char *)((t0 + 0x1)) = -1;
        *(unsigned int *)((t0 + 0x4)) = (int)effect_debris_burst_emitter_tick;
        *(unsigned short *)((t0 + 0xAC)) = 0x1;
        *(unsigned char *)((t0 + 0xA9)) = 0x21;
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x28)) = *(struct mv3 *)(a4);
        }
        *(unsigned int *)((t0 + 0x38)) = a5;
    }
}
