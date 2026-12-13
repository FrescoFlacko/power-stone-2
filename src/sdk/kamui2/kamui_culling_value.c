/* @unit 0c2e1d80-0c2e1dc0 @fill 00 @poolalign 32 */
extern int kmiWriteRegister(int, int);

int kmySetCullingValue(float value)
{
    kmiWriteRegister(120, *(int *)&value & 0x7fffffff);
    return 0;
}
