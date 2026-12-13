/* @unit 0c2e14a0-0c2e14e0 @fill 00 @poolalign 32 */

void kamui_disable_pass_info_zclear(int a4)
{
    *(unsigned int *)((a4 + 0x0)) = ((*(int *)((a4 + 0x0))) | 0x40000000);
}
