/* @unit 0c2ee56c-0c2ee63c @fill 00 @shc 5.0r26 -extra=a=400 */
extern signed char modem_target_is_dp_irq_installed(void);
extern void modem_target_install_dp_irq(void (*callback)(void));
extern void modem_dp_interrupt(void);
extern void modem_v14_initialize_rx(void);
extern void modem_init_dce_hdlc_rx(void);
extern void *memset(void *, int, unsigned int);

#define BYTE(addr) (*(unsigned char *)(addr))
#define SHORT(addr) (*(unsigned short *)(addr))

typedef struct { unsigned int word; unsigned short bits; } TxQueue;

void modem_reset_first_tx_queue(void)
{
    signed char resume;
    int cleared;
    TxQueue *state;
    void *buffer;
    if ((resume = (signed char)modem_target_is_dp_irq_installed()) != 0)
        modem_target_install_dp_irq(0);
    BYTE(0x0c8d7168) = (cleared = 0);
    BYTE(0x0c8d716a) = cleared;
    SHORT(0x0c8d83be) = cleared;
    SHORT(0x0c8d83c0) = cleared;
    buffer = (void *)0x0c8d717e;
    memset(buffer, cleared, 0x920);
    state = (TxQueue *)0x0c8d7174;
    switch (BYTE(0x0c8d7030)) {
    case 0:
    case 1:
    case 2:
        state->bits = cleared;
        modem_v14_initialize_rx();
        break;
    case 12:
        BYTE(0x0c8d7068) = 8;
        break;
    case 8:
    case 9:
        state->bits = cleared;
        modem_init_dce_hdlc_rx();
        break;
    }
    if (resume) {
        modem_target_install_dp_irq(modem_dp_interrupt);
        return;
    }
}
