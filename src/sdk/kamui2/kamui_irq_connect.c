/* @unit 0c2c7040-0c2c70c0 @fill 00 @poolalign 32 */
typedef struct { unsigned int callback, pending, id, argument; } Interrupt;
typedef struct { char pad[48]; Interrupt entry[32]; } InterruptState;
extern int km_irq_state[];
#define km_irq_state (*(InterruptState *)km_irq_state)
int kmyConnectInterrupt(int id, int callback, int argument)
{
    InterruptState *p = &km_irq_state;
    int mask = _builtin_get_imask();
    _builtin_set_imask(15);
    p->entry[id].callback = callback;
    p->entry[id].argument = argument;
    p->entry[id].pending = 0;
    p->entry[id].id = id;
    _builtin_set_imask(mask);
    return 0;
}
