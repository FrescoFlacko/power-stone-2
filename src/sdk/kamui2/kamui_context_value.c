/* @unit 0c2e1e20-0c2e1e40 @fill 00 */
void kamui_set_dma_value(int a4, int a5)
{
    *(unsigned int *)((a4 + 0x2C)) = a5;
}
int kamui_get_dma_value(int a4)
{
    return (*(int *)((a4 + 0x2C)));
}
