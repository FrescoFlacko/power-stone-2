/* @unit 0c2f3d0c-0c2f3e28 @fill 00 @shc 5.0r26 */

extern unsigned char modem_bmr_registers[];
void modem_setup_timer(int, int);
void modem_ini_link(void);
char modem_dte_get_rx_data(unsigned char **, short *);
void modem_dte_finish_rx_data(void);
int modem_dte_provide_tx_buffer(unsigned char **);
void modem_dte_finish_tx_data(int);
unsigned char modem_dce_get_rx_data(unsigned char **, short *);
void modem_dce_rx_data_done(void);
int modem_dce_set_tx_data(unsigned char **);
int modem_dce_tx_data_done(int, int);

int modem_poll_transfer_control(void);
void modem_copy_bidirectional_transfer(void);

int modem_poll_transfer_control(void)
{
    if (((unsigned char)(*(signed char *)0xC8D67BA) & 1) != 0) {
        modem_ini_link();
        return 0x1;
    }
    if (((unsigned char)modem_bmr_registers[27] & 2) != 0) {
        modem_setup_timer(0xC8D67CC, 0x64);
        *(unsigned char *)0xC8D67B6 = 0x6;
        return 0x1;
    }
    return 0x0;
}


void modem_copy_bidirectional_transfer(void)
{
    unsigned char *input;
    unsigned char *output;
    short size;
    register unsigned short remaining;

    modem_dte_get_rx_data(&input, &size);
    if (size && (unsigned short)modem_dce_set_tx_data(&output) >= (unsigned short)size) {
        remaining = (unsigned short)size;
        while (remaining--) {
            *output++ = *input++;
        }
        modem_dce_tx_data_done(size, 1);
        modem_dte_finish_rx_data();
    }
    modem_dce_get_rx_data(&input, &size);
    if (size && (unsigned short)modem_dte_provide_tx_buffer(&output) >= (unsigned short)size) {
        remaining = (unsigned short)size;
        while (remaining--) {
            *output++ = *input++;
        }
        modem_dte_finish_tx_data(size);
        modem_dce_rx_data_done();
    }
}
