/* @unit 0c2c2cac-0c2c2d0c @fill 00 */

extern int adx_lock_depth;
extern int adx_saved_interrupt_mask;

extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);

void adx_reset_lock_depth(void)
{
    adx_lock_depth = 0;
}

void ADXCRS_Lock(void)
{
    int *depth = &adx_lock_depth;
    if (*depth == 0) {
        int mask = _builtin_get_imask();
        _builtin_set_imask(15);
        adx_saved_interrupt_mask = mask;
    }
    *depth = *depth + 1;
}

void ADXCRS_Unlock(void)
{
    int *depth = &adx_lock_depth;
    *depth -= 1;
    if (*depth == 0)
        _builtin_set_imask(adx_saved_interrupt_mask);
}
