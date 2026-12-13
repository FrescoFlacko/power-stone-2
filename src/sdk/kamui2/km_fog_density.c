/* @unit 0c2b5a80-0c2b5ac0 @fill 00 @poolalign 32 */
extern volatile int kamui_fog_density;
extern volatile int kamui_fog_flags;
int kmSetFogDensity(int value)
{
    kamui_fog_density = value;
    kamui_fog_flags |= 2;
    return 0;
}
