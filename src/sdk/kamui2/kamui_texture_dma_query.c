/* @unit 0c2b6290-0c2b62e0 @fill 00 @poolalign 32 */
extern int kamui_get_last_texture_dma_id(void);
extern int kmyQueryFinishDMA(int);
/* manual: map the completion query result while keeping its assignment in the condition. */
int kmQueryFinishLastTextureDMA(void)
{
    int value;
    if ((value = kmyQueryFinishDMA(kamui_get_last_texture_dma_id())) == 257)
        value = 0;
    else
        value = 120;

    return value;
}
