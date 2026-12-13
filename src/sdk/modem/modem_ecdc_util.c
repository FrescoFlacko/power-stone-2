/* @unit 0c2ec410-0c2ec888 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;

#define ECDC_RESPONSE_CONNECTED 5
#define STATUS_LINKING 0x01
#define STATUS_CONNECTED 0x02
#define STATUS_COMMAND_MODE 0x04
#define STATUS_LAPM_FAILED 0x10
#define STATUS_HANGUP 0x20
#define REQ_RAW 0x10
#define REQ_ORIGINATE 0x40
#define REQ_OFFER_LAPM 0x80
#define LINK_MODE 0x0f
#define BMR27_LAPM 0x80
#define BMR28_RAW_SYNC 0x40
#define BMR28_RAW_ASYNC 0x80
#define BMR29_ESTABLISHING 0x10
#define BMR29_MNP 0x20
#define BMR29_DCE_HDLC 0x40
#define BMR29_COMPRESSION 0x80
#define OIS1_BREAK_IN_SEQUENCE 0x04
#define OIS9_ANSWER_DETECT 0x20
#define OIS11_ENCRYPTION 0x10
#define OIS11_XON_XOFF 0x40
#define OIS11_KEEP_XON_XOFF 0x80
#define OIS25_FOLLOW_LINE 0x10
#define DCE_ASYNC 0
#define DCE_DIRECT_1 1
#define DCE_DIRECT_2 2
#define DCE_DIRECT_SYNC 3
#define DCE_HDLC16 8
#define DCE_HDLC32 9
#define DCE_FORMAT_FF 100
#define DCE_FORMAT_FE 101
#define DTE_ASYNC_DATA 0
#define DTE_DIRECT_1 1
#define DTE_DIRECT_2 2
#define DTE_DIRECT_SYNC 3
#define DTE_HELD 7
#define FLOW_XON_XOFF 2
#define FLOW_KEEP_XON_XOFF 4
#define TCI_SPEED_1200 2
#define INITIALIZE 0
#define ESTABLISH_PHASE 2
#define DATA_PHASE 4

extern Uint8 modem_bmr_registers[33];
extern Uint8 modem_ois_registers[29];
extern Uint8 modem_scm_main_phase;
extern Uint16 modem_req_link;
extern Uint8 modem_status_bits;
extern Uint32 modem_rate_reset_source;
extern Uint8 modem_ecdc_last_bmr27, modem_ecdc_last_bmr29;
extern Uint8 modem_ec_estab_phase;
extern Uint8 modem_v42_crc;
extern Uint8 modem_v42bis_encryption;
extern Uint8 modem_mnp_bit_oriented_mode;
#define BMRregisters modem_bmr_registers
#define OISregisters modem_ois_registers
#define BMR(number) (*(volatile Uint8 *)(BMRregisters + (number)))
#define OIS(number) (*(Uint8 *)(OISregisters + (number)))
#define scm_main_phase modem_scm_main_phase
#define REQ_LINK modem_req_link
#define STATUS_BITS modem_status_bits
#define TIM_10MS modem_rate_reset_source
#define Last_BMR27 modem_ecdc_last_bmr27
#define Last_BMR29 modem_ecdc_last_bmr29
#define ec_estab_phase modem_ec_estab_phase
#define crc modem_v42_crc
#define encryption modem_v42bis_encryption
#define bit_oriented_mode modem_mnp_bit_oriented_mode

extern Uint32 modem_osif_get10ms_count(void);
extern void modem_session_reset(void);
extern void modem_cmd_resp_to_host(unsigned char response);
extern void modem_dce_set_interface(unsigned char type, unsigned char speed, unsigned char format, unsigned char flow,
                                    unsigned char esc, unsigned char guard_time, unsigned char xon_xoff);
extern Uint8 modem_dte_speed_restriction(Uint8 speed);
extern void modem_dte_set_interface(Uint8 type, Uint8 speed, Uint8 format, Uint8 flow,
                         Uint8 esc, Uint8 guard_time, Uint8 xon, Uint8 xoff,
                         Uint8 rx_break_type);
void modem_setup_timer(Uint32 *deadline, unsigned long ticks);
char modem_timer_expired(unsigned long deadline);
void modem_start_measurement_timer(Uint32 *start);
Uint32 modem_read_measurement_timer(unsigned long start);
void modem_ini_link(void);
void modem_link_made(void);
void modem_reconfigure_dce(void);
void modem_configure_dce(unsigned char mode);
void modem_reconfigure_dte(void);
void modem_configure_dte(unsigned char mode);
void modem_setup_timer(Uint32 *deadline, unsigned long ticks)
{
    modem_timer_expired(0);
    *deadline = TIM_10MS + ticks;
}

char modem_timer_expired(unsigned long deadline)
{
    TIM_10MS = modem_osif_get10ms_count();
    return deadline <= TIM_10MS;
}

void modem_start_measurement_timer(Uint32 *start)
{
    *start = TIM_10MS;
}

Uint32 modem_read_measurement_timer(unsigned long start)
{
    /* @hack spelling: the difference held in start, where returning it would
     * do */
    start = TIM_10MS - start;
    return start;
}

void modem_ini_link(void)
{
    Uint8 mode;

    if (STATUS_BITS & STATUS_HANGUP) {
        STATUS_BITS &= ~STATUS_HANGUP;
        modem_link_made();
    } else if (!(REQ_LINK & 0x717)) {
        modem_session_reset();
    } else if (STATUS_BITS & STATUS_LAPM_FAILED) {
        mode = OIS(0) & LINK_MODE;
        if (mode == 2 || mode == 4 || mode == 5) {
            STATUS_BITS &= ~STATUS_LAPM_FAILED;
            modem_session_reset();
        } else {
            modem_configure_dce(DCE_ASYNC);
            modem_link_made();
        }
    } else if ((REQ_LINK & REQ_OFFER_LAPM) ||
               (!(REQ_LINK & REQ_ORIGINATE) && (OIS(9) & OIS9_ANSWER_DETECT))) {
        ec_estab_phase = INITIALIZE;
        scm_main_phase = ESTABLISH_PHASE;
    } else {
        if (REQ_LINK & REQ_RAW) {
            if (OIS(6) & 0x40) {
                BMR(28) |= BMR28_RAW_SYNC;
            } else {
                BMR(28) |= BMR28_RAW_ASYNC;
            }
        }
        modem_link_made();
    }
}

void modem_link_made(void)
{
    BMR(29) &= ~BMR29_ESTABLISHING;
    if ((OIS(11) & OIS11_ENCRYPTION) &&
        (!(BMR(27) & BMR27_LAPM) || !(BMR(29) & BMR29_COMPRESSION) ||
         !encryption)) {
        STATUS_BITS |= STATUS_HANGUP;
    }
    BMR(27) &= ~8;
    STATUS_BITS |= STATUS_CONNECTED;
    STATUS_BITS &= ~STATUS_LINKING;
    if (!(BMR(29) & BMR29_DCE_HDLC)) {
        modem_reconfigure_dce();
    }
    REQ_LINK &= 0x71;
    scm_main_phase = DATA_PHASE;
    Last_BMR27 = BMR(27);
    Last_BMR29 = BMR(29);
    if (!(BMR(26) & 0x20)) {
        modem_cmd_resp_to_host(ECDC_RESPONSE_CONNECTED);
    }
}

void modem_reconfigure_dce(void)
{
    if (BMR(27) & BMR27_LAPM) {
        if (crc) {
            modem_configure_dce(DCE_HDLC32);
        } else {
            modem_configure_dce(DCE_HDLC16);
        }
    } else if (BMR(29) & BMR29_MNP) {
        if (bit_oriented_mode) {
            modem_configure_dce(DCE_HDLC16);
        } else {
            modem_configure_dce(DCE_FORMAT_FE);
        }
    } else if (BMR(28) & BMR28_RAW_SYNC) {
        modem_configure_dce(DCE_DIRECT_SYNC);
    } else if (BMR(28) & BMR28_RAW_ASYNC) {
        if (OIS(6) & 0x80) {
            modem_configure_dce(DCE_DIRECT_2);
        } else {
            modem_configure_dce(DCE_DIRECT_1);
        }
    } else {
        modem_configure_dce(DCE_ASYNC);
    }
}

void modem_configure_dce(unsigned char mode)
{
    Uint8 speed = OIS(28);
    Uint8 format;
    Uint8 flow;
    Uint8 queued_break;

    if (mode == DCE_ASYNC) {
        format = 16;
        flow = 0;
        if ((OIS(11) & OIS11_XON_XOFF) && !(BMR(29) & BMR29_ESTABLISHING)) {
            if (OIS(11) & OIS11_KEEP_XON_XOFF) {
                flow = FLOW_KEEP_XON_XOFF;
            } else {
                flow = FLOW_XON_XOFF;
            }
        }
        if (OIS(1) & OIS1_BREAK_IN_SEQUENCE) {
            queued_break = 1;
        } else {
            queued_break = 0;
        }
    } else {
        if (mode == DCE_FORMAT_FE) {
            mode = DCE_ASYNC;
            format = 0xfe;
        } else if (mode == DCE_FORMAT_FF) {
            mode = DCE_ASYNC;
            format = 0xff;
        } else {
            format = OIS(6) & 0x18;
        }
        flow = 0;
        queued_break = 0;
    }
    modem_dce_set_interface(mode, speed, format, flow, OIS(14) & 0x7f, OIS(15) & 0x7f,
                      queued_break);
}

void modem_reconfigure_dte(void)
{
    if (!(STATUS_BITS & STATUS_COMMAND_MODE)) {
        if (BMR(28) & BMR28_RAW_SYNC) {
            modem_configure_dte(DTE_DIRECT_SYNC);
        } else if (BMR(28) & BMR28_RAW_ASYNC) {
            if (OIS(6) & 0x80) {
                modem_configure_dte(DTE_DIRECT_2);
            } else {
                modem_configure_dte(DTE_DIRECT_1);
            }
        } else {
            modem_configure_dte(DTE_ASYNC_DATA);
        }
    }
}

void modem_configure_dte(unsigned char mode)
{
    Uint8 speed = OIS(28);
    Uint8 format;
    Uint8 flow;
    Uint8 queued_break;

    if (!speed) {
        speed = TCI_SPEED_1200;
    }
    if (mode == DTE_ASYNC_DATA) {
        if (!(OIS(25) & OIS25_FOLLOW_LINE)) {
            speed = OIS(27);
        }
        format = OIS(6) & 0x3f;
        /* @bug uninitialized: passes modem_dte_set_interface an unset flow where
         * OIS(5) & 0xe0 is 0xa0, 0xc0 or 0xe0, which no case takes. the switch
         * leaves for those at 0x0caf0ee0, and the call takes flow at
         * 0x0caf0f6c */
        switch (OIS(5) & 0xe0) {
        case 0:
            flow = 0;
            break;
        case 0x20:
            if (OIS(11) & OIS11_KEEP_XON_XOFF) {
                flow = FLOW_KEEP_XON_XOFF;
            } else {
                flow = FLOW_XON_XOFF;
            }
            break;
        case 0x40:
            flow = 5;
            break;
        case 0x60:
            flow = 1;
            break;
        case 0x80:
            flow = 3;
            break;
#ifdef NONMATCHING
        /* this side repairs the bug tagged above: another value takes flow 0 */
        default:
            flow = 0;
            break;
#endif
        }
        if (OIS(1) & OIS1_BREAK_IN_SEQUENCE) {
            queued_break = 1;
        } else {
            queued_break = 0;
        }
    } else {
        format = OIS(6) & 0x18;
        if (mode == DTE_HELD && (OIS(4) & 0x80)) {
            flow = 5;
        } else {
            flow = 0;
        }
        queued_break = 0;
    }
    modem_dte_set_interface(mode, modem_dte_speed_restriction(speed), format, flow,
                          OIS(16), OIS(17), OIS(12), OIS(13), queued_break);
}
