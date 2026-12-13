/* @unit 0c2b97fc-0c2b9d90 @fill 00 @shc 5.0r26 -extra=a=400 */
/* Port adaptation of the SA2 modem dteapi.c reference. */
typedef unsigned long size_t;
extern void *memcpy(void *s1, const void *s2, size_t n);
extern void *memset(void *s, int c, size_t n);
extern unsigned short modem_blacklist_get_buffer(unsigned char **buffer);
struct com_buffer {
    union {
        volatile unsigned short all;
        struct {
            volatile unsigned short : 15;
            volatile unsigned short empty : 1;
        } bit;
    } status;
    volatile unsigned short length;
    volatile unsigned char data[128];
    union {
        volatile unsigned short slot[4];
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
        volatile unsigned char byte[2 * 3];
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
    volatile unsigned char prio[16];
    volatile unsigned char cmd_count;
    volatile unsigned char cmd[16];
    volatile unsigned char baud;
    volatile unsigned char lcr;
    volatile unsigned char mcr;
    volatile unsigned char msr;
    volatile unsigned char mode;
    struct com_buffer rx[8];
    struct com_buffer tx[8];
    volatile unsigned char speed;
    volatile unsigned char command_tx[128];
    volatile unsigned char command_rx[128];
};
extern struct com_memory modem_com_memory;
extern void modem_dte_tick_escape_timer(void);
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
    unsigned int mrblr;
    struct cmi_cchar cchar[3];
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
struct SCC_PC {
    volatile unsigned char entering_command;
    volatile unsigned int speed;
    struct CommonMemoryInformation *cmi;
    volatile struct com_memory *mem;
};
extern void modem_serial_controller_set_cmi(struct SCC_PC *scc, struct CommonMemoryInformation *cmi);
extern unsigned char modem_scc_init_com_memory(struct SCC_PC *scc);
extern void modem_scc_set_mcr(struct SCC_PC *scc, struct Mcr *mcr);
extern void modem_scc_set_lcr(struct SCC_PC *scc, unsigned char lcr);
extern void modem_scc_delta_baud_rate(struct SCC_PC *scc, unsigned char baud);
extern unsigned char modem_scc_send_int(struct SCC_PC *scc, struct Md *md);
struct SegaOptionalInterface {
    void *(*open_db)(void);
    void *reserved_db;
    void (*close_db)(void *db);
    unsigned char *(*open_country_db)(void);
    void *reserved_country;
    void (*close_country_db)(void *db);
};
extern void modem_dsp_db_set_api(struct SegaOptionalInterface *api);
struct ddalDataTransfer {
    unsigned char *data;
    unsigned int length;
};
struct ddal_result {
    unsigned int length;
    unsigned int remaining;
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
        unsigned int all;
        struct {
            unsigned int tx : 1;
            unsigned int rx : 1;
            unsigned int line : 1;
            unsigned int unk_bit28 : 1;
            unsigned int unk_bit27 : 1;
            unsigned int flush_out : 1;
            unsigned int flush_in : 1;
            unsigned int ready : 1;
        } bit;
    } event;
    unsigned int pad;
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
    unsigned int unk_4[4];
    struct ddal_api *ddal;
    struct SegaOptionalInterface *opt;
};
struct _DTEDEV_CLOSE {
    unsigned int flags;
};
struct dte_api {
    unsigned int (*open)(struct _DTEDEV_OPEN *open);
    int (*close)(struct _DTEDEV_CLOSE *close);
    void (*set_event)(struct _DTEDEV_SETEVENT *event);
};
extern struct SCC_PC *modem_scc_pc;
extern void modem_pacing_bind_queues(void);
extern void modem_pacing_service_output(void);
extern void modem_pacing_service_input(void);
extern void modem_dp_interrupt(void);
extern void thunk_FUN_0c2ec8ba(void);
extern void modem_osif_close_hook(void);
extern void thunk_FUN_0c2ec904(void);
extern void modem_target_set_optional_api(struct SegaOptionalInterface *api);
extern void modem_target_open(void);
extern void modem_target_close(void);
extern char modem_target_test_dp(void);
extern void modem_break_check(void);
extern void modem_tci_service_timers(void);
extern struct ddal_api *modem_dteapi_ddal_api;
extern void *modem_dteapi_host;
extern struct SCC_PC *modem_dteapi_scc_pc;
extern struct CommonMemoryInformation *modem_dteapi_cmi;
extern struct CommonMemoryInformation modem_dteapi_cmi_static;
extern struct SCC_PC modem_dteapi_scc_pc_static;
extern struct dte_api modem_dteapi_api;
extern struct dte_line modem_dteapi_mcr_shadow;
extern unsigned char modem_dteapi_modem_ready;
extern unsigned int modem_dteapi_ms;
extern unsigned char modem_dteapi_first_open;
extern unsigned char modem_dteapi_blacklist[2400];
extern unsigned char modem_dteapi_saved_calendar[8], modem_dteapi_saved_elapsed[4];
extern void rtc_read_calendar_fields(unsigned char *);
extern void modem_blacklist_get_clock(unsigned char **);
extern unsigned int modem_dte_rx_transfer_made;
extern struct ddal_result modem_dte_rx_transfer_result;
extern unsigned int modem_dte_rx_transfer_result_remaining;
extern unsigned int modem_dte_tx_transfer_made;
extern struct ddal_result modem_dte_tx_transfer_result;
extern unsigned int modem_dte_tx_transfer_result_remaining;
#pragma inline(Md_ct)
static struct Md *Md_ct(struct Md *md)
{
    md->ref = &md->value.byte;
    *md->ref = 0;
    return md;
}
#pragma inline(Mcr_ct)
static struct Mcr *Mcr_ct(struct Mcr *mcr)
{
    mcr->ref = &mcr->value.byte;
    *mcr->ref = 0;
    return mcr;
}
extern struct dte_api *modem_dte_get_api(void);
void modem_dte_dp_interrupt(void);
void modem_dte_timer_tick(void);
char modem_dte_timer_step_due(void);
unsigned int modem_dte_open(struct _DTEDEV_OPEN *open);
int modem_dte_close(void);
void modem_dte_set_event(struct _DTEDEV_SETEVENT *event);
extern struct ddal_result *modem_dte_get_tx_transfer(struct ddalDataTransfer *transfer);
extern struct ddal_result *modem_dte_set_rx_transfer(struct ddalDataTransfer *transfer);
void modem_dte_set_status(struct dteModemStatusRegister *status);
void modem_dte_apply_line_config(struct dte_line *line);
void modem_dte_restore_state(void);
void modem_dte_save_state(void);
void modem_dte_accumulate_elapsed(const unsigned char *base, const unsigned char *now, unsigned char *elapsed);
void modem_dte_copy_elapsed(unsigned char *out, const unsigned char *in);

extern struct dte_api *modem_dte_get_api(void)
{
    modem_dteapi_api.open = modem_dte_open;
    modem_dteapi_api.close = (int (*)(struct _DTEDEV_CLOSE *))modem_dte_close;
    modem_dteapi_api.set_event = modem_dte_set_event;
    return &modem_dteapi_api;
}

void modem_dte_dp_interrupt(void)
{
    modem_dp_interrupt();
}

void modem_dte_timer_tick(void)
{
    if (!modem_dteapi_modem_ready) {
        return;
    }
    modem_dteapi_ms += 17;
    while (modem_dte_timer_step_due()) {
        modem_tci_service_timers();
        modem_dte_tick_escape_timer();
        modem_break_check();
    }
    modem_pacing_service_output();
    thunk_FUN_0c2ec904();
    modem_pacing_service_input();
}

char modem_dte_timer_step_due(void)
{
    char due;
    if (modem_dteapi_ms / 10) {
        due = 1;
        modem_dteapi_ms -= 10;
    } else {
        due = 0;
    }
    return due;
}

unsigned int modem_dte_open(struct _DTEDEV_OPEN *open)
{

    struct _DTEDEV_SETEVENT mask;
    modem_dteapi_modem_ready = 0;
    modem_dteapi_host = open->host;
    modem_dsp_db_set_api(open->opt);
    modem_target_set_optional_api(open->opt);
    modem_dteapi_ddal_api = open->ddal;
    if (modem_dteapi_ddal_api == ((void *)0)) {
        return 0x04;
    }
    modem_target_open();
    modem_dteapi_cmi = &modem_dteapi_cmi_static;
    modem_dteapi_cmi->mem = &modem_com_memory;
    memset(&modem_dteapi_mcr_shadow, 0, sizeof(modem_dteapi_mcr_shadow));
    modem_dteapi_scc_pc = &modem_dteapi_scc_pc_static;
    modem_serial_controller_set_cmi(modem_dteapi_scc_pc, modem_dteapi_cmi);
    if (modem_dteapi_scc_pc != ((void *)0)) {
        modem_scc_pc = modem_dteapi_scc_pc;
    } else {
        return 0x200;
    }
    modem_scc_init_com_memory(modem_dteapi_scc_pc);
    if (!modem_target_test_dp()) {
        modem_dteapi_cmi = ((void *)0);
        modem_dteapi_scc_pc = ((void *)0);
        modem_scc_pc = ((void *)0);
        return 0x40;
    }
    modem_pacing_bind_queues();
    thunk_FUN_0c2ec8ba();
    modem_dte_restore_state();
    modem_dteapi_scc_pc->mem->event_mask_lo = 0;
    modem_dteapi_scc_pc->mem->event_mask_hi = 0;
    mask.event.all = 0xffffffff;
    modem_dteapi_ddal_api->set_mask(&mask);
    modem_osif_hook_timer_intr(1, (void (*)(void *))modem_dte_timer_tick);
    modem_dteapi_first_open = 0;
    return 0;
}

int modem_dte_close(void)
{
    modem_osif_close_hook();
    modem_dteapi_cmi = ((void *)0);
    modem_dteapi_scc_pc = ((void *)0);
    modem_scc_pc = ((void *)0);
    modem_osif_hook_timer_intr(0, ((void *)0));
    modem_osif_hook_data_pump_intr(0, ((void *)0));
    modem_target_close();
    modem_dte_save_state();
    modem_dteapi_modem_ready = 0;
    return (1);
}

void modem_dte_set_event(struct _DTEDEV_SETEVENT *event)
{
    if (event->event.bit.tx) {
    }
    if (event->event.bit.rx) {
    }
    if (event->event.bit.line) {
        if (modem_dteapi_modem_ready) {
            modem_dte_apply_line_config(modem_dteapi_ddal_api->get_line());
        }
    }
    if (event->event.bit.unk_bit28) {
    }
    if (event->event.bit.unk_bit27) {
    }
    if (event->event.bit.flush_out) {
        modem_scc_pc->cmi->flush_out = 1;
    }
    if (event->event.bit.flush_in) {
        modem_scc_pc->cmi->flush_in = 1;
    }
    if (event->event.bit.ready) {
        modem_dteapi_modem_ready = 1;
    }
}

extern struct ddal_result *modem_dte_get_tx_transfer(struct ddalDataTransfer *transfer)
{

    struct ddal_result *none;
    modem_dte_tx_transfer_made ? (void)0 : (void)modem_dte_tx_transfer_made++;
    if (transfer->length == 0 || !modem_dteapi_modem_ready) {
        modem_dte_tx_transfer_result.length = 0;
        modem_dte_tx_transfer_result_remaining = 1;
        none = &modem_dte_tx_transfer_result;
        return none;
    }
    return modem_dteapi_ddal_api->get_tx(transfer);
}

extern struct ddal_result *modem_dte_set_rx_transfer(struct ddalDataTransfer *transfer)
{

    modem_dte_rx_transfer_made ? (void)0 : (void)modem_dte_rx_transfer_made++;
    if (!modem_dteapi_modem_ready) {
        modem_dte_rx_transfer_result.length = 0;
        modem_dte_rx_transfer_result_remaining = 0;
        return &modem_dte_rx_transfer_result;
    }
    return modem_dteapi_ddal_api->set_rx(transfer);
}

void modem_dte_set_status(struct dteModemStatusRegister *status)
{
    if (!modem_dteapi_modem_ready) {
        return;
    }
    modem_dteapi_ddal_api->set_status(status);
}

void modem_dte_apply_line_config(struct dte_line *line)
{
    struct Md md;
    struct Mcr mcr;

    Md_ct(&md);
    if (line->mcr != modem_dteapi_mcr_shadow.mcr) {
        Mcr_ct(&mcr);
        modem_dteapi_mcr_shadow.mcr = line->mcr;
        *mcr.ref = line->mcr;
        modem_scc_set_mcr(modem_scc_pc, &mcr);
        md.value.bits.mcr = 1;
        modem_scc_send_int(modem_scc_pc, &md);
    }
    if (line->lcr != modem_dteapi_mcr_shadow.lcr) {
        modem_dteapi_mcr_shadow.lcr = line->lcr;
        modem_scc_set_lcr(modem_scc_pc, line->lcr);
        md.value.bits.lcr = 1;
        modem_scc_send_int(modem_scc_pc, &md);
    }
    if (line->baud != modem_dteapi_mcr_shadow.baud) {
        modem_dteapi_mcr_shadow.baud = line->baud;
        modem_scc_delta_baud_rate(modem_scc_pc, line->baud);
    }
}

void modem_dte_restore_state(void)
{
    unsigned char *list;
    unsigned short size;
    if (modem_dteapi_first_open) {
        return;
    }
    {
        unsigned char *time_out;
        unsigned char now[8];
        size = modem_blacklist_get_buffer(&list);
        memcpy(list, modem_dteapi_blacklist, size);
        rtc_read_calendar_fields(now);
        modem_dte_accumulate_elapsed(modem_dteapi_saved_calendar, now, modem_dteapi_saved_elapsed);
        modem_blacklist_get_clock(&time_out);
        modem_dte_copy_elapsed(time_out, modem_dteapi_saved_elapsed);
    }
}

void modem_dte_save_state(void)
{
    unsigned char *list;
    unsigned short size;
    unsigned char *time_out;
    size = modem_blacklist_get_buffer(&list);
    memcpy(modem_dteapi_blacklist, list, size);
    rtc_read_calendar_fields(modem_dteapi_saved_calendar);
    modem_blacklist_get_clock(&time_out);
    memcpy(modem_dteapi_saved_elapsed, time_out, 4);
}

void modem_dte_accumulate_elapsed(const unsigned char *base, const unsigned char *now, unsigned char *elapsed)
{
    volatile struct { signed char day, hour, minute, second; } delta;
    if ((delta.second = now[6] - base[6]) < 0) {
        delta.second += 60;
        delta.minute = -1;
    } else {
        delta.minute = 0;
    }
    if ((delta.minute = delta.minute + now[5] - base[5]) < 0) {
        delta.minute += 60;
        delta.hour = -1;
    } else {
        delta.hour = 0;
    }
    if ((delta.hour = delta.hour + now[4] - base[4]) < 0) {
        delta.hour += 24;
        delta.day = -1;
    } else {
        delta.day = 0;
    }
    delta.day = delta.day + now[3] - base[3];
    elapsed[3] += delta.second;
    elapsed[2] += delta.minute;
    elapsed[1] += delta.hour;
    elapsed[0] += delta.day;
}

void modem_dte_copy_elapsed(unsigned char *out, const unsigned char *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
}
