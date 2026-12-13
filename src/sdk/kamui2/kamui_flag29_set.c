/* @unit 0c2e14e0-0c2e1520 @fill 00 @poolalign 32 */

void kamui_enable_pass_info_presort(int a4)
{
    *(unsigned int *)((a4 + 0x0)) = ((*(int *)((a4 + 0x0))) | 0x20000000);
}
