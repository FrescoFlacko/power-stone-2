/* @unit 0c2c78a0-0c2c7900 @fill 00 @poolalign 32 */
extern void _builtin_set_imask(int);
typedef struct { int reserved, active, saved_mask; } ABI_km_irq_state_View;
extern int km_irq_state[];
#define km_irq_state ((ABI_km_irq_state_View *)km_irq_state)
int kmyEnableInterrupt(void)
{
    int result = 0xeeee;
    if (km_irq_state[0].active == 0) {
        result = 0;
        _builtin_set_imask(km_irq_state[0].saved_mask);
    }
    return result;
}
