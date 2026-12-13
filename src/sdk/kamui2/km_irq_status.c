/* @unit 0c2c88a0-0c2c88e0 @fill 00 @poolalign 32 */
typedef struct { int reserved,active,saved_mask; } IRQ; extern int km_irq_state[];
#define km_irq_state ((IRQ *)km_irq_state)
int kamui_get_interrupt_level(void)
{
IRQ *p = km_irq_state; return p->active;
}
