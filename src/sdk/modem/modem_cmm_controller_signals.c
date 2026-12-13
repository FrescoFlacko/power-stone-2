/* @unit 0c2d7940-0c2d8734 @fill 00 @shc 5.0r26 -extra=a=400 */
#ifndef SG_XPT_H
#define SG_XPT_H

#ifdef __LP64__

#else

#endif

#define FALSE (0)
#define TRUE (1)

#define NULL ((void *)0)

#endif

#ifndef STRING_H
#define STRING_H

#ifndef SIZE_T_DEFINED
#define SIZE_T_DEFINED
typedef unsigned long size_t;
#endif

#ifndef NULL
#define NULL ((void *)0)
#endif

void *memcpy(void *s1, const void *s2, size_t n);
int memcmp(const void *s1, const void *s2, size_t n);
void *memset(void *s, int c, size_t n);
char *strcpy(char *s1, const char *s2);
char *strncpy(char *s1, const char *s2, size_t n);
int strncmp(const char *s1, const char *s2, size_t n);
char *strcat(char *s1, const char *s2);
char *strncat(char *s1, const char *s2, size_t n);
char *strchr(const char *s, int c);
char *strpbrk(const char *string, const char *set);
size_t strlen(const char *s);
void *memmove(void *s1, const void *s2, size_t n);

int strcmp(const char *s1, const char *s2);

#endif

#ifndef MODEM_CMI_H
#define MODEM_CMI_H

#ifndef MODEM_DTE_VXD_H
#define MODEM_DTE_VXD_H

#define COM_BUFFER_SIZE 128

#define COM_BUFFERS 8
#define COM_PRIO_SIZE 16
#define COM_CMD_SIZE 16
#define COM_BREAKS 4

#define COM_CCHARS 3

#define CCHAR_END 0x80
#define CCHAR_REJECT 0x40

#define COM_STATUS_EMPTY 0x01
#define COM_STATUS_UNK_2 0x02
#define COM_STATUS_CCHAR 0x04

#define COM_MODE_HOLD_IN 0x01
#define COM_MODE_COMMAND 0x02
#define COM_MODE_HOLD_OUT 0x04
#define COM_MODE_INT_OFF 0x10

#define COM_MCR_DTR 0x01
#define COM_MCR_RTS 0x02
#define COM_MCR_IDLE 0x80

#define COM_LCR_WLS0 0x01
#define COM_LCR_WLS1 0x02
#define COM_LCR_PARITY 0x08
#define COM_LCR_EVEN 0x10
#define COM_LCR_STICK 0x20
#define COM_LCR_BREAK 0x40

#define COM_MSR_CTS 0x10
#define COM_MSR_DSR 0x20
#define COM_MSR_RI 0x40
#define COM_MSR_DCD 0x80

#define COM_EVENT_TX 0x0001
#define COM_EVENT_RX 0x0002
#define COM_EVENT_PRIO 0x0004
#define COM_EVENT_CMD_DONE 0x0008
#define COM_EVENT_MODE 0x0010
#define COM_EVENT_MSR 0x0020
#define COM_EVENT_MRBLR 0x0040
#define COM_EVENT_CCHAR 0x0080
#define COM_EVENT_BREAK 0x0100
#define COM_EVENT_RESTART 0x0200
#define COM_EVENT_TX_CLEAR 0x0400
#define COM_EVENT_SPEED 0x0800

#define COM_MD_RESET 0xff

#define COM_MD_RX 0x01
#define COM_MD_TX 0x02
#define COM_MD_CCHAR 0x08
#define COM_MD_PRIO_SENT 0x10
#define COM_MD_CMD 0x20
#define COM_MD_MCR 0x40
#define COM_MD_LCR 0x80

#define DTE_ASYNC_DATA 0

#define DTE_DIRECT_1 1
#define DTE_DIRECT_2 2
#define DTE_DIRECT_SYNC 3

#define DTE_UNK_4 4
#define DTE_UNK_5 5
#define DTE_ASYNC_CMD 6
#define DTE_HELD 7
#define DTE_UNK_10 10
#define DTE_RATE_CMD 11
#define DTE_REMOTE 13
#define DTE_NONE 0xfe

#define FLOW_XON_XOFF 2
#define FLOW_KEEP_XON_XOFF 4
#define FLOW_UNK_7 7

#define ESC_CHAR_MAX 127

#define SEVEN_BITS 0x7f

#define TX_EMPTY_TICKS 10

#define ESC_TEXT_MAX 40

#define S12_TICKS 2U

#define MESS_FULL_TRIES 1000

struct com_buffer {
    union {
        volatile unsigned short all;
        struct {
            volatile unsigned short : 15;
            volatile unsigned short empty : 1;
        } bit;
    } status;
    volatile unsigned short length;
    volatile unsigned char data[COM_BUFFER_SIZE];
    union {
        volatile unsigned short slot[COM_BREAKS];
        struct {
            volatile unsigned short first;
            volatile unsigned short second;
            volatile unsigned short third;
            volatile unsigned short fourth;
        } queue;
    } breaks;
};

struct com_memory {
    volatile unsigned char unk_0[60];
    volatile unsigned short mrblr;
    volatile unsigned char unk_3e;

    volatile unsigned char rx_index;
    volatile unsigned char tx_index;

    volatile unsigned char event_mask_lo;
    volatile unsigned char event_mask_hi;
    volatile unsigned char event_lo;
    volatile unsigned char event_hi;

    volatile unsigned char md_mask;
    volatile unsigned char md_ier;
    volatile unsigned char unk_47;
    volatile unsigned char unk_48;
    volatile unsigned char prio_char;

    union {
        volatile unsigned char byte[2 * COM_CCHARS];
        struct {
            volatile unsigned char stop_flags;
            volatile unsigned char stop_char;
            volatile unsigned char start_flags;
            volatile unsigned char start_char;
            volatile unsigned char escape_flags;
            volatile unsigned char escape_char;
        } entry;
    } cchar;

    volatile unsigned char prio_count;
    volatile unsigned char prio[COM_PRIO_SIZE];

    volatile unsigned char cmd_count;
    volatile unsigned char cmd[COM_CMD_SIZE];
    volatile unsigned char baud;
    volatile unsigned char lcr;
    volatile unsigned char mcr;
    volatile unsigned char msr;
    volatile unsigned char mode;
    struct com_buffer rx[COM_BUFFERS];
    struct com_buffer tx[COM_BUFFERS];

    volatile unsigned char speed;

    volatile unsigned char command_tx[COM_BUFFER_SIZE];
    volatile unsigned char command_rx[COM_BUFFER_SIZE];
};

extern struct com_memory Buffer_memory;

char vxd_dte_get_rx_data(unsigned char **data, unsigned short *length);

void vxd_dte_rx_data_done(void);

unsigned short vxd_dte_set_tx_data(unsigned char **data);

void vxd_dte_tx_data_done(unsigned short length);

void vxd_esc_seq_timr(void);

void vxd_dte_clr_rx_buff(void);

void vxd_dte_clr_tx_buff(void);

void vxd_dte_set_interface(unsigned char type, unsigned char speed, unsigned char format, unsigned char flow,
                           unsigned char esc, unsigned char guard_time, unsigned char xon, unsigned char xoff,
                           unsigned char rx_break_type);

void vxd_prog_esc_code(void);

void vxd_stop_esc_code(void);

void dte_simulate_rx_break(unsigned short length);

unsigned char dte_speed_restriction(unsigned char speed);

char vxd_dte_tx_brk(unsigned short length, unsigned char queued);

void vxd_send_next_dte_break(void);

void vxd_end_of_dte_brk_rx(unsigned short length);

char vxd_dte_tx_buff_empty(char wait);

char vxd_message_buff_empty(void);

char vxd_dte_tx_cmd_byte(unsigned char c);

char dte_get_anl(void);

char vxd_dte_get_dtr(void);

char dte_get_rdl(void);

void vxd_dte_set_cts(char on);
void vxd_dte_set_dcd(char on);
void vxd_dte_set_dsr(char on);
void vxd_dte_set_ri(char on);

void dte_set_tst(char on);

void GenerateIRQ(unsigned short event);

void vxd_dte_dce_rx_idle(void);

int vxd_dte_async_rx_direct_mode(unsigned char *data, unsigned char *control);

void vxd_dte_async_tx_direct_mode(unsigned char c);

void dteExecCallbackTx(void);
void dteExecCallbackRx(void);

#endif

struct Md {
    union {
        unsigned char byte;
        struct {
            unsigned char lcr : 1;
            unsigned char mcr : 1;
            unsigned char cmd : 1;
            unsigned char prio_sent : 1;
            unsigned char cchar : 1;
            unsigned char : 1;
            unsigned char tx : 1;
            unsigned char rx : 1;
        } bits;
    } value;
    unsigned char *ref;
};

struct cmi_mode {
    union {
        unsigned char byte;
        struct {
            unsigned char : 3;
            unsigned char int_off : 1;
            unsigned char unk_bit3 : 1;
            unsigned char hold_out : 1;
            unsigned char command : 1;
            unsigned char hold_in : 1;
        } bits;
    } value;
    unsigned char *ref;
};

struct SCC_Status {
    union {
        unsigned char byte;
        struct {
            unsigned char : 1;
            unsigned char idle : 1;
            unsigned char : 6;
        } bits;
    } value;
    unsigned char *ref;
};

#pragma inline(Md_ct, cmi_mode_ct)
static struct Md *Md_ct(struct Md *md)
{
    md->ref = &md->value.byte;
    *md->ref = 0;
    return md;
}

static struct cmi_mode *cmi_mode_ct(struct cmi_mode *mode)
{
    mode->ref = &mode->value.byte;
    *mode->ref = 0;
    return mode;
}

struct cmi_cchar {
    union {
        struct {
            unsigned char ch;
            unsigned char flags;
        } bytes;
        struct {
            unsigned short end : 1;
            unsigned short reject : 1;
            unsigned short : 6;
            unsigned short ch : 8;
        } bits;
    } value;
    unsigned char *ref_0;
    unsigned char *ref_1;
};

union cmi_lcr {
    unsigned char byte;
    struct {
        unsigned char : 2;
        unsigned char parity : 3;
        unsigned char : 3;
    } bits;
};

#define PARITY_BIT 0x80

#define PARITY_ODD 1
#define PARITY_EVEN 3
#define PARITY_MARK 5
#define PARITY_SPACE 7

struct Buffer_Descriptor_Pointer {
    unsigned char rx_index;
    unsigned char tx_index;
    unsigned short rx_count;
    unsigned short unk_4;
    unsigned char unk_6;
    unsigned char unk_7;
};

struct CommonMemoryInformation {
    unsigned short unk_0;
    unsigned char unk_2;
    unsigned char unk_3;
    struct com_memory *mem;
    unsigned long mrblr;
    struct cmi_cchar cchar[COM_CCHARS];
    struct cmi_mode mode;

    struct Md md_mask;
    union cmi_lcr lcr;
    unsigned char cchar_on;
    struct Buffer_Descriptor_Pointer descriptor;
    struct Buffer_Descriptor_Pointer *bd;
    struct SCC_Status status;

    unsigned char flush_out;
    unsigned char flush_in;
};

struct CommonMemoryInformation *
CommonMemoryInformation_ct(struct CommonMemoryInformation *cmi);

void CommonMemoryInformation_dt(struct CommonMemoryInformation *cmi);

long modem_cmi_send_int_to_device(
    struct CommonMemoryInformation *cmi);

void modem_bd_pointer_init(struct Buffer_Descriptor_Pointer *bd);

void modem_bd_pointer_init_tx(struct Buffer_Descriptor_Pointer *bd);

#endif

#ifndef MODEM_CMM_H
#define MODEM_CMM_H

struct Mcr {
    union {
        unsigned char byte;
        struct {
            unsigned char : 6;
            unsigned char rts : 1;
            unsigned char dtr : 1;
        } bits;
    } value;
    unsigned char *ref;
};

#pragma inline(Mcr_ct)
static struct Mcr *Mcr_ct(struct Mcr *mcr)
{
    mcr->ref = &mcr->value.byte;
    *mcr->ref = 0;
    return mcr;
}

struct SCC_PC {

    volatile unsigned char entering_command;

    volatile unsigned long speed;
    struct CommonMemoryInformation *cmi;

    volatile struct com_memory *mem;
};

struct SCC_PC *modem_serial_controller_construct_void(struct SCC_PC *scc);

void modem_serial_controller_set_cmi(struct SCC_PC *scc, struct CommonMemoryInformation *cmi);

unsigned char modem_scc_init_com_memory(struct SCC_PC *scc);

void modem_scc_fill_rx_buffer(struct SCC_PC *scc, unsigned char *data, unsigned long length,
                          unsigned long *written);

void modem_scc_tx_prio_char_buffer(struct SCC_PC *scc);

void modem_scc_rx_cmd_buffer_done(struct SCC_PC *scc);

void modem_scc_delta_msr(struct SCC_PC *scc);

void modem_scc_reset_bd(struct SCC_PC *scc);

void modem_scc_delta_mrblr(struct SCC_PC *scc);

void modem_scc_delta_cchar(struct SCC_PC *scc);

void modem_scc_set_mcr(struct SCC_PC *scc, struct Mcr *mcr);

void modem_scc_set_lcr(struct SCC_PC *scc, unsigned char lcr);

void modem_scc_close_buffer_timeout(struct SCC_PC *scc);

void modem_scc_delta_baud_rate(struct SCC_PC *scc, unsigned char baud);

unsigned char modem_scc_delta_md(struct SCC_PC *scc);

void modem_scc_close_tx_buffer(struct SCC_PC *scc);

void modem_scc_rx_break(struct SCC_PC *scc);

void modem_scc_rx_in_cmd_mode(struct SCC_PC *scc);

unsigned char modem_scc_send_int(struct SCC_PC *scc, struct Md *md);

unsigned short modem_scc_swap_byte(struct SCC_PC *scc, unsigned short value);

void modem_scc_delta_device_rate(struct SCC_PC *scc);

void modem_scc_restart_device(void);

void modem_scc_signal_idle_state(struct SCC_PC *scc);

#endif

#ifndef MODEM_DTEAPI_H
#define MODEM_DTEAPI_H

#ifndef ACCESS_DTE_IF_H
#define ACCESS_DTE_IF_H

struct ddalDataTransfer {
    unsigned char *data;
    unsigned long length;
};

struct ddal_result {
    unsigned long length;
    unsigned long remaining;
};

struct dteModemStatusRegister {
    unsigned char msr;
    unsigned char rx_break;
    unsigned char unk_2;
    unsigned char idle;
};

struct dte_line {
    unsigned char mcr;
    unsigned char lcr;
    unsigned short baud;
};

struct _DTEDEV_SETEVENT {
    union {
        unsigned long all;
        struct {
            unsigned long tx : 1;
            unsigned long rx : 1;
            unsigned long line : 1;
            unsigned long unk_bit28 : 1;
            unsigned long unk_bit27 : 1;
            unsigned long flush_out : 1;
            unsigned long flush_in : 1;
            unsigned long ready : 1;
        } bit;
    } event;
};

struct ddal_api {
    struct ddal_result *(*get_tx)(struct ddalDataTransfer *transfer);
    struct ddal_result *(*set_rx)(struct ddalDataTransfer *transfer);
    void (*set_status)(struct dteModemStatusRegister *status);
    struct dte_line *(*get_line)(void);
    void (*set_mask)(struct _DTEDEV_SETEVENT *mask);
};

struct _DTEDEV_OPEN {
    void *host;
    unsigned long unk_4[4];
    struct ddal_api *ddal;
    struct SegaOptionalInterface *opt;
};

struct _DTEDEV_CLOSE {
    unsigned long flags;
};

struct dte_api {
    unsigned long (*open)(struct _DTEDEV_OPEN *open);
    long (*close)(struct _DTEDEV_CLOSE *close);
    void (*set_event)(struct _DTEDEV_SETEVENT *event);
};

struct dte_api *dteGetApi(void);

#endif

extern struct SCC_PC *glbScc_Pc;

void ModemIntrCall(void *arg);

struct ddal_result *modem_dte_get_tx_transfer(struct ddalDataTransfer *transfer);

struct ddal_result *modem_dte_set_rx_transfer(struct ddalDataTransfer *transfer);

void modem_dte_set_status(struct dteModemStatusRegister *status);

#endif

#ifndef MODEM_PACING_H
#define MODEM_PACING_H

void OpenPacing(void);

void modem_pacing_service_output(void);

void SecondPacingFunc(void);

#endif

#define SPEED_DEFAULT 10
#define BAUD_DEFAULT 10

#define CHAR_PLAIN 0
#define CHAR_REJECT 1
#define CHAR_KEEP 2

#define EVENTS_MASKED 0xff

#pragma inline(SCC_Status_ct)
static struct SCC_Status *SCC_Status_ct(struct SCC_Status *status)
{
    status->ref = &status->value.byte;
    return status;
}

extern unsigned char cmm_prio_copy[16];
extern struct dteModemStatusRegister cmm_msr_status;
extern unsigned long cmm_msr_made;
extern unsigned char cmm_msr_rx_break, cmm_msr_unk_2;
extern struct dteModemStatusRegister cmm_break_status;
extern unsigned long cmm_break_made;
extern unsigned char cmm_break_rx_break, cmm_break_unk_2;
struct SCC_PC *modem_serial_controller_construct(struct SCC_PC *scc,
                             struct CommonMemoryInformation *cmi);

void modem_scc_get_control_char(struct SCC_PC *scc);

void modem_scc_enqueue_rx_data(struct SCC_PC *scc, unsigned char *data,
                                   unsigned long length);

unsigned char modem_scc_rx_buffer_ready(struct SCC_PC *scc);

int modem_scc_check_char(struct SCC_PC *scc, char c);

void modem_scc_close_rx_buffer(struct SCC_PC *scc, unsigned char status);

void modem_scc_set_md_ier(struct SCC_PC *scc, struct Md *md);
unsigned char modem_scc_modem_status(struct SCC_PC *scc);

void modem_scc_set_dtr(struct SCC_PC *scc, unsigned char on);
unsigned char modem_scc_get_mcr(struct SCC_PC *scc);
void modem_scc_set_rts(struct SCC_PC *scc, unsigned char on);

void modem_scc_reset_device(struct SCC_PC *scc);

void modem_scc_set_scc_status(struct SCC_PC *scc, struct SCC_Status *status);
unsigned char modem_scc_get_mode(struct SCC_PC *scc);

unsigned char modem_scc_add_parity(struct SCC_PC *scc, unsigned char *c);

void modem_scc_close_device(struct SCC_PC *scc);

extern struct SCC_PC *modem_serial_controller_construct(struct SCC_PC *scc,
                             struct CommonMemoryInformation *cmi)
{
    scc->cmi = cmi;
    scc->mem = cmi->mem;
    scc->entering_command = 0;
    scc->speed = SPEED_DEFAULT;
    return scc;
}

extern struct SCC_PC *modem_serial_controller_construct_void(struct SCC_PC *scc)
{
    scc->cmi = NULL;
    scc->entering_command = 0;
    scc->speed = SPEED_DEFAULT;
    return scc;
}

void modem_serial_controller_set_cmi(struct SCC_PC *scc, struct CommonMemoryInformation *cmi)
{
    scc->cmi = cmi;
    scc->mem = cmi->mem;
}

unsigned char modem_scc_init_com_memory(struct SCC_PC *scc)
{

    struct SCC_Status spare;
    struct Md md;
    struct SCC_Status status;
    int i;
    volatile struct com_memory *mem;

    SCC_Status_ct(&spare);
    Md_ct(&md);
    SCC_Status_ct(&status);
    if (scc->cmi == NULL) {
        return 0;
    }
    if (scc->mem->mode != COM_MODE_INT_OFF) {
        scc->mem->unk_47 = 0;
        scc->mem->md_ier = COM_MD_RESET;
        scc->mem->event_mask_lo = EVENTS_MASKED;
        scc->mem->event_mask_hi = EVENTS_MASKED;
        modem_cmi_send_int_to_device(scc->cmi);
        if (scc->mem->md_ier != 0) {
            return 1;
        }
    } else {
        scc->cmi->unk_3 = 1;
    }
    modem_scc_delta_mrblr(scc);
    modem_scc_delta_cchar(scc);
    modem_scc_delta_msr(scc);
    modem_scc_delta_md(scc);
    scc->mem->unk_3e = 0;
    modem_scc_reset_device(scc);
    scc->mem->prio_char = 0;
    scc->mem->cmd_count = 0;
    for (i = 0; i < COM_CMD_SIZE; i++) {

        (mem = scc->mem)->cmd[i] = 0;
    }
    scc->mem->baud = BAUD_DEFAULT;
    scc->mem->mcr = COM_MCR_DTR;
    *status.ref = 0;
    modem_scc_set_scc_status(scc, &status);
    md.value.bits.lcr = 1;
    md.value.bits.mcr = 1;
    modem_scc_set_md_ier(scc, &md);
    *scc->cmi->md_mask.ref = scc->mem->md_mask;
    if (scc->cmi->md_mask.value.bits.lcr == 0 ||
        scc->cmi->md_mask.value.bits.mcr == 0) {
        modem_cmi_send_int_to_device(scc->cmi);
    }
    return 0;
}

void modem_scc_get_control_char(struct SCC_PC *scc)
{
    unsigned char *from = (unsigned char *)scc->mem->cchar.byte;
    int i;

    if (scc->cmi == NULL) {
        return;
    }

    for (i = 0; i < COM_CCHARS; i++) {
        switch (i) {
        case 0:
            *scc->cmi->cchar[0].ref_1 = *from++;
            scc->cmi->cchar[0].value.bits.ch = *from++;
            scc->cmi->cchar_on = !scc->cmi->cchar[0].value.bits.end;
            break;
        case 1:
            *scc->cmi->cchar[1].ref_1 = *from++;
            scc->cmi->cchar[1].value.bits.ch = *from++;
            break;
        case 2:
            *scc->cmi->cchar[2].ref_1 = *from++;
            scc->cmi->cchar[2].value.bits.ch = *from++;
            break;
        }
    }
}

void modem_scc_enqueue_rx_data(struct SCC_PC *scc, unsigned char *data,
                                   unsigned long length)
{
    unsigned char *to;

    if (scc->cmi == NULL) {
        return;
    }
    to = (unsigned char *)scc->mem->rx[scc->cmi->bd->rx_index].data;
    to += scc->cmi->bd->rx_count;
    if (scc->cmi->status.value.bits.idle == 1) {
        struct Md md;

        Md_ct(&md);
        scc->mem->mcr &= (unsigned char)~COM_MCR_IDLE;
        scc->cmi->status.value.bits.idle = 0;
        md.value.bits.mcr = 1;
        modem_scc_send_int(scc, &md);
    }
    memcpy(to, data, length);

    scc->cmi->bd->rx_count += (unsigned short)length;
    if (scc->cmi->bd->rx_count == scc->cmi->mrblr) {
        modem_scc_close_rx_buffer(scc, 0);
    }
}

void modem_scc_fill_rx_buffer(struct SCC_PC *scc, unsigned char *data, unsigned long length,
                          unsigned long *written)
{
    unsigned long room;
    int kind;

    *written = 0;
    if (scc->cmi == NULL) {
        return;
    }
    if (scc->cmi->mode.value.bits.hold_out) {
        modem_scc_close_buffer_timeout(scc);
        return;
    }

    while (*written < length) {
        if (!modem_scc_rx_buffer_ready(scc)) {
            return;
        }
        room = scc->cmi->mrblr - scc->cmi->bd->rx_count;
        if (room > length - *written) {
            room = length - *written;
        }
        if (scc->cmi->cchar_on) {
            unsigned long i = 0;
            struct Md md;

            Md_ct(&md);

            while (i < room &&
                   (kind = modem_scc_check_char(scc, data[i])) == CHAR_PLAIN) {
                i++;
            }
            modem_scc_enqueue_rx_data(scc, data, i);
            *written += i;
            data += i;
            switch (kind) {
            case CHAR_PLAIN:
                break;
            case CHAR_REJECT:
                scc->mem->prio_char = *data++;
                (*written)++;
                modem_scc_close_rx_buffer(scc, 0);
                md.value.bits.cchar = 1;
                modem_scc_send_int(scc, &md);
                break;
            case CHAR_KEEP:
                modem_scc_enqueue_rx_data(scc, data, 1);
                data++;
                (*written)++;
                modem_scc_close_rx_buffer(scc, COM_STATUS_CCHAR);
                break;
            }
        } else {
            modem_scc_enqueue_rx_data(scc, data, room);
            data += room;
            *written += room;
        }
    }
}

unsigned char modem_scc_rx_buffer_ready(struct SCC_PC *scc)
{
    if (scc->cmi == NULL) {
        return 0;
    }
    return scc->mem->rx[scc->cmi->bd->rx_index].status.bit.empty;
}

int modem_scc_check_char(struct SCC_PC *scc, char c)
{
    int kind = CHAR_PLAIN;
    int i;

    if (scc->cmi == NULL) {
        return CHAR_PLAIN;
    }

    for (i = 0; i < COM_CCHARS; i++) {
        if (i == 0) {
            if (scc->cmi->cchar[0].value.bits.end) {
                kind = CHAR_PLAIN;
                break;
            }
            if (c == scc->cmi->cchar[0].value.bits.ch) {
                if (scc->cmi->cchar[0].value.bits.reject) {
                    kind = CHAR_REJECT;
                } else {
                    kind = CHAR_KEEP;
                }
                break;
            }
        } else if (i == 1) {
            if (scc->cmi->cchar[1].value.bits.end) {
                kind = CHAR_PLAIN;
                break;
            }
            if (c == scc->cmi->cchar[1].value.bits.ch) {
                if (scc->cmi->cchar[1].value.bits.reject) {
                    kind = CHAR_REJECT;
                } else {
                    kind = CHAR_KEEP;
                }
                break;
            }
        } else if (i == 2) {
            if (scc->cmi->cchar[2].value.bits.end) {
                kind = CHAR_PLAIN;
                break;
            }
            if (c == scc->cmi->cchar[2].value.bits.ch) {
                if (scc->cmi->cchar[2].value.bits.reject) {
                    kind = CHAR_REJECT;
                } else {
                    kind = CHAR_KEEP;
                }
                break;
            }

            break;
        }
    }
    return kind;
}

void modem_scc_close_rx_buffer(struct SCC_PC *scc, unsigned char status)
{
    struct Md md;
    unsigned short i;
    unsigned char *data;
    union cmi_lcr *lcr;

    Md_ct(&md);
    if (scc->cmi == NULL) {
        return;
    }
    if (scc->cmi->bd->rx_count == 0) {
        return;
    }

    lcr = &scc->cmi->lcr;
    if (lcr->bits.parity) {
        data = (unsigned char *)scc->mem->rx[scc->cmi->bd->rx_index].data;
        for (i = 0; i < scc->cmi->bd->rx_count; i++) {
            modem_scc_add_parity(scc, &data[i]);
        }
    }
    scc->mem->rx[scc->cmi->bd->rx_index].status.all = status;
    scc->mem->rx[scc->cmi->bd->rx_index].length =
        modem_scc_swap_byte(scc, scc->cmi->bd->rx_count);
    scc->cmi->bd->rx_index++;
    if (scc->cmi->bd->rx_index == COM_BUFFERS) {
        scc->cmi->bd->rx_index = 0;
    }
    scc->cmi->bd->rx_count = 0;
    scc->mem->rx_index = scc->cmi->bd->rx_index;
    md.value.bits.rx = 1;
    modem_scc_send_int(scc, &md);
}

void modem_scc_tx_prio_char_buffer(struct SCC_PC *scc)
{
    struct Md md;
    struct ddalDataTransfer transfer;
    struct ddal_result *result;

    Md_ct(&md);
    if (scc->mem->prio_count == 0) {
        return;
    }
    memcpy(cmm_prio_copy, (unsigned char *)scc->mem->prio, scc->mem->prio_count);
    transfer.data = cmm_prio_copy;
    transfer.length = scc->mem->prio_count;
    result = modem_dte_set_rx_transfer(&transfer);
    if (result->length != scc->mem->prio_count) {
        if (result->length != 0) {
            memcpy((unsigned char *)scc->mem->prio,
                   (unsigned char *)scc->mem->prio + result->length,
                   scc->mem->prio_count - result->length);
            scc->mem->prio_count -= result->length;
        }
    } else {
        md.value.bits.prio_sent = 1;
        modem_scc_send_int(scc, &md);
    }
}

void modem_scc_rx_cmd_buffer_done(struct SCC_PC *scc)
{
    scc->mem->cmd_count = 0;
}

void modem_scc_delta_msr(struct SCC_PC *scc)
{

    cmm_msr_made ? (void)0 : (void)cmm_msr_made++;
    cmm_msr_status.msr = modem_scc_modem_status(scc);
    cmm_msr_rx_break = 0;
    cmm_msr_unk_2 = 1;
    modem_dte_set_status(&cmm_msr_status);
}

void modem_scc_reset_bd(struct SCC_PC *scc)
{
    int i;

    if (scc->cmi == NULL) {
        return;
    }
    scc->mem->tx_index = 0;
    scc->cmi->bd->tx_index = 0;
    scc->cmi->bd->unk_7 = 0;
    for (i = 0; i < COM_BUFFERS; i++) {
        scc->mem->tx[i].length = 0;
        scc->mem->tx[i].status.bit.empty = 1;
    }
    scc->cmi->flush_in = 1;
    modem_bd_pointer_init_tx(scc->cmi->bd);
}

void modem_scc_delta_mrblr(struct SCC_PC *scc)
{
    if (scc->cmi == NULL) {
        return;
    }
    scc->cmi->mrblr = modem_scc_swap_byte(scc, scc->mem->mrblr);
}

void modem_scc_delta_cchar(struct SCC_PC *scc)
{
    modem_scc_get_control_char(scc);
}

void modem_scc_set_md_ier(struct SCC_PC *scc, struct Md *md)
{
    if (scc->cmi == NULL) {
        return;
    }
    if (scc->cmi->mode.value.bits.int_off) {
        scc->mem->md_ier = 0;
        return;
    }
    scc->mem->md_ier |= *md->ref;
}

unsigned char modem_scc_modem_status(struct SCC_PC *scc)
{
    return scc->mem->msr;
}

void modem_scc_set_dtr(struct SCC_PC *scc, unsigned char on)
{
    struct Mcr mcr;
    struct Md md;

    Mcr_ct(&mcr);
    Md_ct(&md);
    *mcr.ref = modem_scc_get_mcr(scc);
    mcr.value.bits.dtr = on;
    modem_scc_set_mcr(scc, &mcr);
    md.value.bits.mcr = 1;
    modem_scc_send_int(scc, &md);
}

unsigned char modem_scc_get_mcr(struct SCC_PC *scc)
{
    return scc->mem->mcr;
}

void modem_scc_set_mcr(struct SCC_PC *scc, struct Mcr *mcr)
{
    scc->mem->mcr = *mcr->ref;
}

void modem_scc_set_rts(struct SCC_PC *scc, unsigned char on)
{
    struct Mcr mcr;
    struct Md md;

    Mcr_ct(&mcr);
    Md_ct(&md);
    *mcr.ref = modem_scc_get_mcr(scc);
    mcr.value.bits.rts = on;
    modem_scc_set_mcr(scc, &mcr);
    md.value.bits.mcr = 1;
    modem_scc_send_int(scc, &md);
}

void modem_scc_reset_device(struct SCC_PC *scc)
{
    int i;

    if (scc->cmi == NULL) {
        return;
    }
    scc->mem->cmd_count = 0;
    scc->mem->rx_index = 0;
    scc->cmi->bd->rx_index = 0;
    scc->cmi->bd->unk_6 = 0;
    for (i = 0; i < COM_BUFFERS; i++) {
        scc->mem->rx[i].length = 0;
        scc->mem->rx[i].status.bit.empty = 1;
    }
    scc->mem->prio_count = 0;
    scc->mem->tx_index = 0;
    scc->cmi->bd->tx_index = 0;
    scc->cmi->bd->unk_7 = 0;
    for (i = 0; i < COM_BUFFERS; i++) {
        scc->mem->tx[i].length = 0;
        scc->mem->tx[i].status.bit.empty = 1;
    }
    modem_bd_pointer_init(scc->cmi->bd);
}

void modem_scc_set_scc_status(struct SCC_PC *scc, struct SCC_Status *status)
{
    if (scc->cmi == NULL) {
        return;
    }
    *scc->cmi->status.ref = *status->ref;
}

void modem_scc_set_lcr(struct SCC_PC *scc, unsigned char lcr)
{
    if (scc->cmi == NULL) {
        return;
    }
    scc->mem->lcr = lcr;
    scc->cmi->lcr.byte = lcr;
}

void modem_scc_close_buffer_timeout(struct SCC_PC *scc)
{
    struct Md md;

    if (scc->cmi == NULL) {
        return;
    }
    Md_ct(&md);
    modem_scc_close_rx_buffer(scc, 0);
    scc->mem->mcr |= COM_MCR_IDLE;
    scc->cmi->status.value.bits.idle = 1;
    md.value.bits.mcr = 1;
    modem_scc_send_int(scc, &md);
}

void modem_scc_delta_baud_rate(struct SCC_PC *scc, unsigned char baud)
{
    struct Md md;

    if (scc->cmi == NULL) {
        return;
    }
    Md_ct(&md);
    scc->mem->baud = baud;
    md.value.bits.mcr = 1;
    modem_scc_set_md_ier(scc, &md);
    modem_cmi_send_int_to_device(scc->cmi);
}

unsigned char modem_scc_delta_md(struct SCC_PC *scc)
{
    struct cmi_mode old;

    if (scc->cmi == NULL) {
        return 0;
    }
    cmi_mode_ct(&old);
    *old.ref = *scc->cmi->mode.ref;
    *scc->cmi->mode.ref = modem_scc_get_mode(scc);

    if (old.value.bits.hold_out ^ scc->cmi->mode.value.bits.hold_out) {
        if (scc->cmi->mode.value.bits.hold_out) {
            modem_scc_close_rx_buffer(scc, 0);
        }
    }
    if (old.value.bits.command ^ scc->cmi->mode.value.bits.command) {
        if (scc->cmi->mode.value.bits.command) {
            scc->entering_command = 1;
            *scc->cmi->mode.ref = 0;
            if (scc->entering_command) {
                modem_pacing_service_output();
            }
            scc->cmi->mode.value.bits.command = 1;
            scc->entering_command = 0;
        }
    }
    if (*old.ref != 0 && *scc->cmi->mode.ref == 0) {
        struct Md md;

        Md_ct(&md);
        scc->mem->mcr |= COM_MCR_IDLE;
        scc->cmi->status.value.bits.idle = 1;
        md.value.bits.mcr = 1;
        modem_scc_send_int(scc, &md);
    }
    return 1;
}

unsigned char modem_scc_get_mode(struct SCC_PC *scc)
{
    return scc->mem->mode;
}

void modem_scc_close_tx_buffer(struct SCC_PC *scc)
{
    struct Md md;

    Md_ct(&md);
    if (scc->cmi == NULL) {
        return;
    }
    scc->mem->tx[scc->cmi->bd->tx_index].status.bit.empty = 1;
    scc->cmi->bd->tx_index++;
    if (scc->cmi->bd->tx_index == COM_BUFFERS) {
        scc->cmi->bd->tx_index = 0;
    }
    scc->cmi->bd->unk_4 = 0;
    scc->mem->tx_index = scc->cmi->bd->tx_index;
    if (!scc->cmi->mode.value.bits.unk_bit3) {

        *md.ref = 0;
        md.value.bits.tx = 1;
        modem_scc_send_int(scc, &md);
    }
}

void modem_scc_rx_break(struct SCC_PC *scc)
{

    cmm_break_made ? (void)0 : (void)cmm_break_made++;
    cmm_break_status.msr = modem_scc_modem_status(scc);
    cmm_break_rx_break = 1;
    cmm_break_unk_2 = 1;
    modem_dte_set_status(&cmm_break_status);
}

void modem_scc_rx_in_cmd_mode(struct SCC_PC *scc)
{
    struct Md md;
    struct ddalDataTransfer transfer;
    struct ddal_result *result;

    Md_ct(&md);
    if (scc->mem->cmd_count != 0) {
        return;
    }
    transfer.data = (unsigned char *)scc->mem->cmd;
    transfer.length = COM_CMD_SIZE;
    result = modem_dte_get_tx_transfer(&transfer);
    if (result->length == 0) {
        return;
    }
    scc->mem->cmd_count = result->length;
    md.value.bits.cmd = 1;
    modem_scc_send_int(scc, &md);
}

unsigned char modem_scc_send_int(struct SCC_PC *scc, struct Md *md)
{
    if (scc->cmi == NULL) {
        return 0;
    }

    if (scc->cmi->mode.value.bits.int_off) {
        return 1;
    } else {
        modem_scc_set_md_ier(scc, md);
        modem_cmi_send_int_to_device(scc->cmi);
    }
    return 1;
}

unsigned char modem_scc_add_parity(struct SCC_PC *scc, unsigned char *c)
{
    unsigned char ones = 0;
    union cmi_lcr *lcr;

    if (scc->cmi == NULL) {
        return 0;
    }
    if (*c & 0x01) {
        ones++;
    }
    if (*c & 0x02) {
        ones++;
    }
    if (*c & 0x04) {
        ones++;
    }
    if (*c & 0x08) {
        ones++;
    }
    if (*c & 0x10) {
        ones++;
    }
    if (*c & 0x20) {
        ones++;
    }
    if (*c & 0x40) {
        ones++;
    }
    ones &= 1;

    lcr = &scc->cmi->lcr;

    switch (lcr->bits.parity) {
    case PARITY_ODD:
        if (ones == 0) {
            *c |= PARITY_BIT;
        }
        break;
    case PARITY_EVEN:
        if (ones != 0) {
            *c |= PARITY_BIT;
        }
        break;
    case PARITY_MARK:
        *c |= PARITY_BIT;
        break;
    case PARITY_SPACE:
        *c &= (unsigned char)~PARITY_BIT;
        break;
    }
    return *c;
}

unsigned short modem_scc_swap_byte(struct SCC_PC *scc, unsigned short value)
{
    return value;
}

void modem_scc_close_device(struct SCC_PC *scc)
{
    struct Md md;

    Md_ct(&md);
    *md.ref = (unsigned char)~COM_MD_RX;
    modem_scc_send_int(scc, &md);
}

void modem_scc_delta_device_rate(struct SCC_PC *scc)
{
    scc->speed = scc->mem->speed;
}

extern struct dteModemStatusRegister cmm_restart_status;
extern unsigned long cmm_restart_made;
extern unsigned char cmm_restart_unk_2;
extern struct dteModemStatusRegister cmm_idle_status;
extern unsigned long cmm_idle_made;
extern unsigned char cmm_idle_rx_break, cmm_idle_unk_2, cmm_idle_idle;

void modem_scc_restart_device(void)
{

    cmm_restart_made ? (void)0 : (void)cmm_restart_made++;
    cmm_restart_unk_2 = 0;
    modem_dte_set_status(&cmm_restart_status);
}

void modem_scc_signal_idle_state(struct SCC_PC *scc)
{

    cmm_idle_made ? (void)0 : (void)cmm_idle_made++;
    cmm_idle_status.msr = modem_scc_modem_status(scc);
    cmm_idle_rx_break = 0;
    cmm_idle_idle = 1;
    cmm_idle_status.unk_2 = 1;
    modem_dte_set_status(&cmm_idle_status);
}
