/* @unit 0c2ec10c-0c2ec410 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;

#define BREAK_HANGUP_TICKS 160U
#define SECOND_TICKS 100
#define MINUTE_SECONDS 60
#define BREAK_DEFAULT_TICKS 30
#define LAPM_BREAKS 4
#define ECDC_RESPONSE_RESET 6
#define ECDC_RESPONSE_ESCAPE 16
#define ECDC_RESPONSE_DTE_BREAK 17
#define ECDC_RESPONSE_DCE_BREAK 18
#define BMR25_BREAK_PENDING 0x08
#define BMR27_LAPM 0x80
#define BMR29_MNP 0x20
#define OIS1_SEND_BREAK 0x01
#define OIS1_BREAK_IN_SEQUENCE 0x04
#define OIS1_BREAK_TYPE 0x06
#define OIS1_KEEP_LENGTH 0x08
#define OIS3_LINE_IDLE 0x07
#define OIS25_LONG_SPACE_DISCONNECT 0x40
#define STATUS_COMMAND_MODE 0x04
#define STATUS_INACTIVE 0x08
#define IDLE_PHASE 1
#define DTE_HELD 7
#define DCE_HELD 7

extern Uint8 modem_bmr_registers[33];
extern Uint8 modem_ois_registers[29];
extern Uint8 modem_scm_main_phase;
extern Uint16 modem_req_link;
extern Uint8 modem_status_bits;
extern Uint16 modem_dte_inactivity_timer, modem_dce_inactivity_timer;
extern Uint8 modem_ecdc_prsc_1;
extern Uint16 modem_v42_tx_break_lengths[4];
#define BMRregisters modem_bmr_registers
#define OISregisters modem_ois_registers
#define BMR(number) (*(volatile Uint8 *)(BMRregisters + (number)))
#define OIS(number) (*(Uint8 *)(OISregisters + (number)))
#define scm_main_phase modem_scm_main_phase
#define REQ_LINK modem_req_link
#define STATUS_BITS modem_status_bits
#define DTE_INAC_TIM modem_dte_inactivity_timer
#define DCE_INAC_TIM modem_dce_inactivity_timer
#define prsc_1 modem_ecdc_prsc_1
#define TxBreakLength modem_v42_tx_break_lengths

extern void modem_cmd_resp_to_host(unsigned char response);
extern void modem_cmd_halt(void);
extern void modem_dte_clear_rx_buffer(void);
extern void modem_dte_clear_tx_buffer(void);
extern void modem_reset_first_tx_queue(void);
extern void modem_reset_second_tx_queue(void);
extern char modem_dte_queue_tx_break(Uint16 length, Uint8 queued);
extern Uint8 modem_dce_tx_break(Uint16 length, Uint8 queued);
extern void modem_configure_dce(Uint8 mode);
extern void modem_configure_dte(Uint8 mode);

void modem_tci_dce_break_rx(unsigned short length);
void modem_tci_dte_break_rx(unsigned short length);
Uint16 modem_tci_get_dte_break(void);
void modem_tci_dte_escape_found(void);
void modem_session_reset(void);
void modem_session_tick_timeout(void);

#define clear_link_buffers()                                                   \
    modem_dte_clear_rx_buffer();                                                            \
    modem_dte_clear_tx_buffer();                                                            \
    modem_reset_first_tx_queue();                                              \
    modem_reset_second_tx_queue()

void modem_tci_dce_break_rx(unsigned short length)
{
    if (!(BMR(27) & BMR27_LAPM) && !(BMR(29) & (BMR29_MNP | 0x10)) &&
        !(BMR(28) & 0x80)) {
        modem_cmd_resp_to_host(ECDC_RESPONSE_DCE_BREAK);
        if (!(OIS(1) & OIS1_BREAK_TYPE)) {
            clear_link_buffers();
        }
        if (length >= BREAK_HANGUP_TICKS &&
            (OIS(25) & OIS25_LONG_SPACE_DISCONNECT)) {
            modem_cmd_halt();
        } else {
            if (!(OIS(1) & OIS1_KEEP_LENGTH)) {
                length = BREAK_DEFAULT_TICKS;
            }
            modem_dte_queue_tx_break(length, (OIS(1) & OIS1_BREAK_IN_SEQUENCE) ? 1 : 0);
        }
    }
}

void modem_tci_dte_break_rx(unsigned short length)
{
    Uint8 slot;

    if (!(OIS(1) & OIS1_SEND_BREAK)) {
        modem_cmd_resp_to_host(ECDC_RESPONSE_DTE_BREAK);
        return;
    }
    if (!(OIS(1) & OIS1_KEEP_LENGTH)) {
        length = BREAK_DEFAULT_TICKS;
    }
    if (!(BMR(27) & BMR27_LAPM) && !(BMR(29) & BMR29_MNP) &&
        !(BMR(28) & 0x80)) {
        if (!(OIS(1) & OIS1_BREAK_TYPE)) {
            clear_link_buffers();
        }
        modem_dce_tx_break(length, (OIS(1) & OIS1_BREAK_IN_SEQUENCE) ? 1 : 0);
    } else {
        for (slot = 0; TxBreakLength[slot]; slot++) {
            if (slot == LAPM_BREAKS - 1) {
                return;
            }
        }
        TxBreakLength[slot] = length;
        BMR(25) |= BMR25_BREAK_PENDING;
        if (0) {
            if ((Uint32)BMRregisters != 0) {
            }
        }
    }
}

Uint16 modem_tci_get_dte_break(void)
{
    Uint16 length = TxBreakLength[0];

    TxBreakLength[0] = TxBreakLength[1];
    TxBreakLength[1] = TxBreakLength[2];
    TxBreakLength[2] = TxBreakLength[3];
    TxBreakLength[3] = 0;
    if (!TxBreakLength[0]) {
        BMR(25) &= ~BMR25_BREAK_PENDING;
    }
    return length;
}

void modem_tci_dte_escape_found(void)
{
    modem_cmd_resp_to_host(ECDC_RESPONSE_ESCAPE);
}

void modem_session_reset(void)
{
    Uint8 *status;

    REQ_LINK = 0;
    status = &STATUS_BITS;
    *status = STATUS_COMMAND_MODE;
    BMR(28) &= 0x10;
    BMR(27) = 0;
    BMR(29) = 0;
    modem_configure_dte(DTE_HELD);
    modem_configure_dce(DCE_HELD);
    scm_main_phase = IDLE_PHASE;
    clear_link_buffers();
    modem_cmd_resp_to_host(ECDC_RESPONSE_RESET);
}

void modem_session_tick_timeout(void)
{
    int minutes;

    if (++prsc_1 >= SECOND_TICKS) {
        prsc_1 = 0;
        if (STATUS_BITS & STATUS_COMMAND_MODE) {
            DTE_INAC_TIM = 0;
        } else {
            DTE_INAC_TIM++;
            minutes = OIS(4) & ~0x80;
            if (minutes && minutes * MINUTE_SECONDS <= DTE_INAC_TIM) {
                STATUS_BITS |= STATUS_INACTIVE;
            }
        }
        DCE_INAC_TIM++;
        minutes = OIS(3) & OIS3_LINE_IDLE;
        if (minutes && minutes * MINUTE_SECONDS <= DCE_INAC_TIM) {
            STATUS_BITS |= STATUS_INACTIVE;
        }
    }
}
