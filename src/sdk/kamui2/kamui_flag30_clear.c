/* @unit 0c2e1520-0c2e1560 @fill 00 @poolalign 32 */

void kamui_enable_pass_info_zclear(int a4)
{
    *(unsigned int *)((a4 + 0x0)) = ((*(int *)((a4 + 0x0))) & 0xBFFFFFFF);
}
