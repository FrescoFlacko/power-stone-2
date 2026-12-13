/* @unit 0c2ca580-0c2ca5c0 @fill 00 */
/* Existing proven C, grouped in original address order. */
int kamui_separate_pass_info(int a4, int a5, int a6, int a7, int a8, int a9)
{
    *(unsigned int *)((a5 + 0x0)) = (a4 & 0x3);
    *(unsigned int *)((a6 + 0x0)) = (((unsigned int)((unsigned int)a4 >> 2) >> 2) & 0x3);
    *(unsigned int *)((a7 + 0x0)) = (((unsigned int)a4 >> 8) & 0x3);
    *(unsigned int *)((a8 + 0x0)) = (((unsigned int)((unsigned int)((unsigned int)a4 >> 8) >> 2) >> 2) & 0x3);
    *(unsigned int *)((a9 + 0x0)) = (((unsigned int)a4 >> 16) & 0x3);
    return 0x0;
}
