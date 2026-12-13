/* @unit 0c2ca660-0c2ca680 @fill 00 */
/* Existing proven C, grouped in original address order. */
void kamui_set_dma_callback(int a4, int a5)
{
    *(unsigned int *)((a4 + 0x18)) = a5;
}
