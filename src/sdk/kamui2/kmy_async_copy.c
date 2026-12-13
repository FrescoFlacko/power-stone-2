/* @unit 0c2b5f20-0c2b5f80 @fill 00 @poolalign 32 */
extern int kamui_get_interrupt_level(void);
extern int kamui_word_0c8d0cb0;
int kmyEnableASyncCopy(int enable)
{
    if (kamui_get_interrupt_level() == 0) {
        kamui_word_0c8d0cb0 = enable ? 1 : 0;
        return 0;
    }
    return 0xEEEE;
}
