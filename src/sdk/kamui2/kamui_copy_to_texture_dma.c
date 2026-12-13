/* @unit 0c2c70c0-0c2c7248 @fill 00 -extra=a=800 */

extern int _builtin_get_imask(void);
extern int kamui_is_async_copy_enabled(void);
extern int kamui_get_interrupt_level(void);
extern int kmyGetDMAHANDLE(int);
extern int kamui_mem_copy(void *, const void *, unsigned int);
extern int kmySetTextureDMA(int, unsigned int, const void *, unsigned int);
extern int kamui_set_dma_callback(int, void (*)(int));
extern int kmyRequestDMA(int);
extern int kmyQueryFinishDMA(int);
extern int kamui_word_0c8d0cb4;

/* Copy bytes to texture memory: DMA the 32-byte aligned part when the
   addresses are aligned, interrupts are enabled and DMA is available, copy
   the tail through the P2 area, and optionally wait for completion. */
int kmyCopyToTexture(unsigned int destination, const void *source, unsigned int bytes, void (*callback)(int))
{
    unsigned int aligned;
    int handle;
    int mask;
    if (!bytes) return 0xeeee;
    mask = _builtin_get_imask();
    if (!(destination & 31) && !((unsigned int)source & 31) && !mask && kamui_is_async_copy_enabled()) {
        aligned = bytes & ~31U;
        if (aligned) {
            if (!kamui_get_interrupt_level()) {
                while ((handle = kmyGetDMAHANDLE(1)) == 0) {}
                goto dma;
            } else {
                if ((handle = kmyGetDMAHANDLE(1)) != 0) goto dma;
                kamui_mem_copy((void *)(destination + 0xa4000000), source, bytes);
                if (callback) callback(0);
                return 0;
                goto dma;   /* unreachable; keeps the original's R2/R3 choice */
            }
        dma:
            kmySetTextureDMA(handle, destination, source, aligned);
            if (callback) kamui_set_dma_callback(handle, callback);
            handle = kmyRequestDMA(handle);
            kamui_word_0c8d0cb4 = handle;
        }
        if (bytes & 31)
            kamui_mem_copy((void *)(destination + aligned + 0xa4000000), (const unsigned char *)source + aligned, bytes & 31);
        if (!callback && !kamui_get_interrupt_level() && !kamui_is_async_copy_enabled())
            while (kmyQueryFinishDMA(handle) != 0x101) {}
    } else {
        kamui_mem_copy((void *)(destination + 0xa4000000), source, bytes);
        if (callback) callback(0);
    }
    return 0;
}
