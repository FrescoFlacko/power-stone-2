/* @unit 0c2ee63c-0c2ee708 @fill EE @shc 5.0r26 -extra=a=400 */
extern int modem_target_is_dp_irq_installed(void);
extern void modem_target_install_dp_irq(void (*)(void));
extern void modem_dp_interrupt(void);
extern void modem_v14_initialize_tx(void);
extern void modem_init_dce_hdlc_tx(void);
extern void *memset(void *,int,unsigned int);
typedef struct { unsigned char pad[4]; unsigned short count; } ResetState;
void modem_reset_second_tx_queue(void) {
    signed char enabled;
    int clear;
    void *buffer;
    if ((enabled = modem_target_is_dp_irq_installed()) != 0)
        modem_target_install_dp_irq(0);
    *((unsigned char *) 0x0c8d7169) = (clear = 0);
    *((unsigned char *) 0x0c8d716b) = clear;
    *((unsigned short *) 0x0c8d83c2) = clear;
    *((unsigned short *) 0x0c8d83c4) = clear;
    buffer = (void *)0x0c8d7a9e;
    memset(buffer, 0, 0x920);
    switch (*((unsigned char *) 0x0c8d7030)) {
        case 0:
        case 1:
        case 2:
            ((ResetState *) 0x0c8d716c)->count = 4;
            modem_v14_initialize_tx();
            break;
        case 12:
            *((unsigned char *) 0x0c8d7057) = 8;
            break;
        case 8:
        case 9:
            ((ResetState *) 0x0c8d716c)->count = 4;
            modem_init_dce_hdlc_tx();
            break;
    }
    if (enabled)
        modem_target_install_dp_irq(modem_dp_interrupt);
}
