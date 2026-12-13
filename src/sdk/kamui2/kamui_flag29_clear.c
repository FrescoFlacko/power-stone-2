/* @unit 0c2e1460-0c2e14a0 @fill 00 @poolalign 32 */

void kamui_disable_pass_info_presort(int a4)
{
    *(unsigned int *)((a4 + 0x0)) = ((*(int *)((a4 + 0x0))) & 0xDFFFFFFF);
}
