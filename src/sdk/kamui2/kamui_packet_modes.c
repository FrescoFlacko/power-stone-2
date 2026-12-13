/* @unit 0c2e1560-0c2e15c0 @fill 00 @poolalign 32 */
int kamui_generate_pass_info(int a4, int a5, int a6, int a7, int a8, int a9)
{
    a6 = ((a6 & 3) << 4) | ((a7 & 3) << 8) |
        ((a8 & 3) << 12) | ((a9 & 3) << 16);
    a5 &= 3;
    a6 |= a5;
    a5 = 0x100000 | a6;
    *(unsigned int *)a4 = a5;
    return 0;
}
