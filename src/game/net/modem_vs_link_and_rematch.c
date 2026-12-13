/* @unit 0c01faa0-0c0214e0 @data 0c1a88d0-0c1a89e8 @fill 00 -extra=a=400 */
#include "ps2_net.h"
#include "ps2_lobby.h"
#define BUSY net_session_active
#define ONLINE modem_link_online
#define HANDLE modem_serial_handle
#define STATUS modem_serial_status
#define STATE net_lobby_state
#define WAITING net_lobby_mode
#define RESULT net_lobby_result_code
#define SYNC_COUNT modem_vs_sync_count
#define SYNC_DELAY modem_vs_sync_delay
#define SCRIPT modem_vs_script_cursor
#define WAIT_TEXT modem_vs_script_wait_text
#define LAST_LINE modem_vs_script_last_line
#define ECHO modem_vs_script_echo
#define TIMEOUT modem_vs_script_timeout
#define NET_INFO modem_vs_net_info
#define LINE modem_vs_line_buffer
#define LINE_LEN modem_vs_line_length
#define REDIAL data_0c3054c4
#define PULSE modem_pulse_dial
#define PREFIX network_user_dial_prefix
#define NUMBER net_text_buffer.dial_number
#define CTYPE runtime_ctype_table
#define PING_IDX modem_ping_index
#define PING_TIME modem_ping_times
#define HS_TIME modem_vs_handshake_time
#define SCRIPT_TONE modem_vs_script_tone
#define SCRIPT_PULSE modem_vs_script_pulse
#define SCRIPT_ANSWER modem_vs_script_answer

#define S_SEND "s \0"
#define S_CRLF "\r\n\0"
#define S_WAIT "w \0"
#define S_ATDP "ATDP\0\0\0"
#define S_ATDT "ATDT\0\0\0"
#define S_COMMA ",\0\0"
#define S_NOCARRIER "NOCARRIER\0\0"
#define S_CONNECT "CONNECT"
#define S_BUSY "BUSY\0\0\0"
#define S_DELAYED "DELAYED"
#define S_NODIALTONE "NO DIALTONE"
#define S_RING "RING\0\0\0"
#define S_ATA "ATA\r\n\0\0"
#define S_PONG "PONG\0\0\0"
#define S_PING_NL "PING\n\0\0"
#define S_START_NL "START\n\0"
#define S_PING "PING\0\0\0"
#define S_PONG_NL "PONG\n\0\0"
#define S_START "START\0\0"
#define S_REDY_NL "\nREDY\n\0"
#define S_REDY "REDY\0\0\0"
#define S_OK_NL "\nOK\n\0\0\0"
#define S_OK "OK\0"

/* the pad packet exchange */
#define SEND_PENDING modem_vs_pad_send_pending
#define LINK_SYNC modem_vs_pad_link_sync
#define LOCAL_IN modem_vs_pad_local_input
#define PLAY_SEQ modem_vs_pad_play_seq
#define LOCAL_SEQ modem_vs_pad_local_seq
#define LOCAL_HIST modem_vs_pad_local_history
#define REMOTE_HIST modem_vs_pad_remote_history
#define REMOTE_SEQ modem_vs_pad_remote_seq
#define TX modem_vs_pad_tx_buffer
#define RX modem_vs_pad_rx_packet
#define RX_COUNT modem_vs_pad_rx_count
#define RX_WAIT modem_vs_pad_rx_wait
#define PADS modem_vs_pad_states
#define PADS_A request_settings_saved_slots
#define PADS_B controller_port_inputs
#define PADS_C player_pad_inputs

typedef ModemSerialStatus Status;
typedef union {
    int align;
    short w[8];
} Half;
typedef struct {
    short seq;
    short a[8];
    short b[8];
} Packet;
typedef struct {
    int w0;
    char b4, b5, b6, pad7;
    short s8, s10, s12, s14;
    short held, prev, press, release;
    short held2, prev2, press2, release2;
    short held3, prev3, press3, release3;
} Pad;
extern Half modem_vs_pad_local_input[2];
extern Half modem_vs_pad_local_history[][2];
extern Half modem_vs_pad_remote_history[][2];
extern short modem_vs_pad_tx_buffer[];
extern Packet modem_vs_pad_rx_packet;
extern Pad modem_vs_pad_states[];
extern Pad controller_port_inputs[];
extern Pad player_pad_inputs[];
extern Pad request_settings_saved_slots[];
extern Status modem_serial_status;
extern char modem_vs_script_pulse[];
extern char modem_vs_script_tone[];
extern char modem_vs_script_answer[];
extern char modem_vs_script_echo[];
extern char *modem_vs_script_cursor;
extern char modem_vs_script_wait_text[];
extern char modem_vs_script_last_line[];
extern int *modem_vs_net_info;
extern char modem_vs_line_buffer[];
extern signed char data_0c3054c4;
extern char modem_vs_serial_tx_ring[];
extern char modem_vs_serial_rx_ring[];
extern char modem_link_online;
extern char modem_vs_pad_link_sync;
extern char modem_vs_pad_send_pending;
extern signed char net_lobby_state;
extern signed char net_lobby_mode;
extern signed char net_lobby_result_code;
extern char data_0c309863[];
extern NetTextBuffer net_text_buffer;
extern char modem_vs_sync_count;
extern char modem_vs_sync_delay;
extern char network_user_dial_prefix[];
extern char modem_pulse_dial;
extern int modem_serial_handle;
extern int modem_vs_line_length;
extern int modem_ping_times[];
extern int data_0c30983c;
extern int modem_vs_handshake_time;
extern int net_session_active;
extern short modem_vs_script_timeout;
extern short modem_vs_pad_rx_wait;
extern signed char modem_call_wait_step;
extern signed char net_service_threads_active;
extern signed char modem_pad_sync_active;
extern signed char data_0c3054c9;
extern signed char data_0c309585;
extern signed char data_0c309586;
extern signed char data_0c30982a;
extern signed char modem_ping_index;
extern signed char net_lobby_phase;
extern signed char net_lobby_step;
extern signed char net_boot_entry_mode;
extern signed char play_time_counting;
extern signed char profile_state_0c3052ca;
extern signed char profile_step_idx_0c309860;
extern unsigned char runtime_ctype_table[];
extern unsigned char modem_vs_pad_rx_count;
extern unsigned char modem_vs_pad_play_seq;
extern unsigned char modem_vs_pad_local_seq;
extern unsigned char modem_vs_pad_remote_seq;
extern unsigned short modem_vs_close_delay;
extern unsigned short data_0c30ac28;
typedef struct {
    int flags;
    int pad4;
    char id[28];
    char name[16];
    unsigned char host[120];
    char pad172[236];
    char dial[120];
} UserRecord;
extern char *network_user_record;
#define network_user_record ((UserRecord *)network_user_record) /* this unit's view */

extern unsigned int strlen(const char *);
extern int strncmp(const char *, const char *, unsigned int);
extern char *strcat(char *, const char *);
/* SHC expands its strcpy intrinsic to the aligned or byte-copy runtime helper. */

extern void serial_line_read_config_status(int, Status *);
extern void serial_line_apply_config(int, Status);
extern int ntInfInit(int, int);
extern int ntInfGetNetworkInfo(int **);
extern int ntInfExit();
extern int serial_write_pending_bytes(int, char *, int);
extern int serial_read_pending_bytes(int, char *, int);
extern int serial_read_available_count();
extern void pad_state_poll_ports(void);
extern void modem_link_poll_line_status(void);
extern void modem_dial_reply_noop(void);
extern void modem_serial_close_session(void);
extern short menu_buttons_pressed(int);
extern void menu_draw_formatted_text(unsigned char, unsigned char, unsigned char, const char *,
                                     ...);
extern void serial_set_ring_buffers(char *, char *, int, int);
extern int serial_service_open(int);
extern void serial_service_close(int);
extern void serial_service_stub(void);
extern void debug_text_set_char_size(int, int);
extern void debug_text_set_color(unsigned int);
extern void debug_text_set_cursor(int, int);
extern int debug_text_printf(const char *, ...);
char modem_load_dial_settings(void);
void modem_serial_open_session(void);

void modem_vs_entry_select_state(void)
{
    if (!net_boot_entry_mode || net_boot_entry_mode == 2) {
        STATE = 6;
        profile_state_0c3052ca = 0;
    } else {
        STATE = 1;
        profile_state_0c3052ca = 0;
    }
}

void modem_call_wait_menu_step(void)
{
    if (menu_buttons_pressed(256)) {
        switch (modem_call_wait_step) {
        case 0:
            REDIAL = 0;
            if (modem_load_dial_settings() == 0) {
                STATE = 0;
            } else {
                STATE = 8;
                net_lobby_mode = 0;
                net_lobby_phase = 0;
                net_lobby_step = 0;
                modem_serial_open_session();
            }
            break;
        default:
            REDIAL = 1;
            STATE = 8;
            net_lobby_mode = 0;
            net_lobby_phase = 0;
            net_lobby_step = 0;
            modem_serial_open_session();
            break;
        }
    } else if (menu_buttons_pressed(64)) {
        STATE = 0;
        modem_call_wait_step = 1;
    } else if ((unsigned short)player_pad_inputs[0].press & 0x2000) {
        modem_call_wait_step--;
        if (modem_call_wait_step < 0)
            modem_call_wait_step = 1;
    } else if ((unsigned short)player_pad_inputs[0].press & 0x1000) {
        modem_call_wait_step++;
        if (modem_call_wait_step > 1)
            modem_call_wait_step = 0;
    }
    switch (modem_call_wait_step) {
    case 0:
        menu_draw_formatted_text(10, 19, 1, "* TELEPHONE CALL\0\0\0");
        menu_draw_formatted_text(10, 20, 0, "  TELEPHONE WAIT\0\0\0");
        break;
    case 1:
        menu_draw_formatted_text(10, 19, 0, "  TELEPHONE CALL\0\0\0");
        menu_draw_formatted_text(10, 20, 1, "* TELEPHONE WAIT\0\0\0");
        break;
    }
}

void modem_link_poll_line_status(void)
{
    serial_line_read_config_status(HANDLE, &STATUS);
}

void modem_dial_reply_noop(void)
{
}

char modem_load_dial_settings(void)
{
    int i, j;

    _builtin_strcpy(net_text_buffer.dial_number, network_user_record->dial + 40);
    _builtin_strcpy(data_0c309863, network_user_record->dial + 80);
    if (network_user_record->flags & 256)
        PULSE = 1;
    else
        PULSE = 0;
    PREFIX[0] = 0;
    for (i = 0; i < 5; i++) {
        if (network_user_record->host[i] == ',') {
            for (j = 0; j < i; j++)
                PREFIX[j] = network_user_record->host[j];
            PREFIX[i] = 0;
            break;
        }
    }
    return 1;
}

void modem_serial_open_session(void)
{
    modem_serial_close_session();
    serial_set_ring_buffers(modem_vs_serial_rx_ring, modem_vs_serial_tx_ring, 256, 256);
    HANDLE = serial_service_open(1);
    if (HANDLE == -1)
        ONLINE = 0;
    else
        ONLINE = 1;
}

void modem_serial_close_session(void)
{
    if (ONLINE) {
        serial_service_close(HANDLE);
        serial_service_stub();
        ONLINE = 0;
        modem_pad_sync_active = 0;
        net_service_threads_active = 0;
        play_time_counting = 0;
    }
}

void modem_vs_reset_state(void)
{
    STATE = 0;
    WAITING = 0;
    net_lobby_phase = 0;
    net_lobby_step = 0;
    RESULT = 0;
    profile_step_idx_0c309860 = 0;
    data_0c30ac28 = 0;
    RX_WAIT = 0;
}

extern void (*const modem_vs_step_handlers[])(void);
int modem_vs_dispatch_step(void)
{
    modem_vs_step_handlers[STATE]();
    return RESULT;
}

/* manual: opens the modem link and picks the AT script (tone, pulse or answer) from the network settings. */
void modem_link_init_script(void)
{
    int r;

    BUSY = 1;
    if (ONLINE == 0) {
        STATE = 7;
        RESULT = -1;
        return;
    }
    serial_line_read_config_status(HANDLE, &STATUS);
    STATUS.b0 = 1;
    STATUS.b2 = 3;
    STATUS.b3 = 0;
    STATUS.b4 = 0;
    STATUS.b6 = 51;
    serial_line_apply_config(HANDLE, STATUS);
    if (REDIAL == 0) {
        SCRIPT = &SCRIPT_TONE[0];
        r = ntInfInit(0, 0);
        if (r == 0) {
            if ((r = ntInfGetNetworkInfo(&NET_INFO)) != -3) {
                if (*NET_INFO & 0x8000)
                    SCRIPT = SCRIPT_TONE;
                else
                    SCRIPT = SCRIPT_PULSE;
            }
            ntInfExit(r);
        } else if (PREFIX[0] == 0) {
            SCRIPT = SCRIPT_PULSE;
        } else {
            SCRIPT = SCRIPT_TONE;
        }
    } else {
        SCRIPT = SCRIPT_ANSWER;
    }
    LINE_LEN = 0;
    LAST_LINE[0] = 0;
    STATE++;
    WAITING = 0;
    RESULT = 0;
    SYNC_COUNT = 1;
    SYNC_DELAY = 20;
}

/* manual: runs one line of the AT script: "s \0" sends a command, "w \0" sets the reply to wait for; at the end it dials. */
void modem_at_script_step(void)
{
    char c;
    char buf[64];
    char *p;
    int i, len, n;

    BUSY = 1;
    modem_link_poll_line_status();
    if (WAITING == 0) {
        if (strncmp(SCRIPT, S_SEND, 2) == 0) {
            SCRIPT += 2;
            for (i = 0; *SCRIPT != '\n'; SCRIPT++)
                buf[i++] = *SCRIPT;
            SCRIPT++;
            buf[i] = 0;
            _builtin_strcpy(ECHO, buf);
            strcat(buf, S_CRLF);
            len = strlen(buf);
            p = buf;
            while (n != len) {
                n = serial_write_pending_bytes(HANDLE, p, len);
                len -= n;
                p += n;
            }
        } else if (strncmp(SCRIPT, S_WAIT, 2) == 0) {
            SCRIPT += 2;
            for (i = 0; *SCRIPT != '\n'; SCRIPT++)
                WAIT_TEXT[i++] = *SCRIPT;
            SCRIPT++;
            WAIT_TEXT[i] = 0;
            WAITING = 1;
            TIMEOUT = 300;
        } else {
            if (REDIAL == 0) {
                if (PULSE)
                    _builtin_strcpy(buf, S_ATDP);
                else
                    _builtin_strcpy(buf, S_ATDT);
                if (PREFIX[0]) {
                    strcat(buf, PREFIX);
                    strcat(buf, S_COMMA);
                }
                strcat(buf, NUMBER);
                strcat(buf, S_CRLF);
                len = strlen(buf);
                p = buf;
                while (n != len) {
                    n = serial_write_pending_bytes(HANDLE, p, len);
                    len -= n;
                    p += n;
                }
            }
            STATE++;
            WAITING = 0;
            TIMEOUT = 3600;
            LINE_LEN = 0;
        }
    } else {
        if (--TIMEOUT <= 0) {
            RESULT = -10;
            STATE = 21;
            return;
        }
        for (;;) {
            n = serial_read_pending_bytes(HANDLE, &c, 1);
            if (n == 0)
                return;
            if ((CTYPE[c & 0xff] & 0x17) == 0 && c != '\n' && c != '\r')
                continue;
            if (c == '\n' || c == '\r') {
                LINE[LINE_LEN] = 0;
                if (LINE_LEN)
                    _builtin_strcpy(LAST_LINE, LINE);
                LINE_LEN = 0;
                if (strncmp(LINE, WAIT_TEXT, strlen(WAIT_TEXT)) == 0) {
                    WAITING = 0;
                    return;
                }
                if (strncmp(LINE, ECHO, strlen(LINE)) == 0)
                    return;
                RESULT = -10;
                STATE = 21;
                return;
            } else {
                LINE[LINE_LEN++] = c;
            }
        }
    }
}

/* manual: waits for the modem's reply to the dial (CONNECT, NO CARRIER, BUSY, ...); answers a RING with ATA. */
void modem_dial_reply_step(void)
{
    char c;
    char buf[12];
    int n;

    BUSY = 1;
    modem_dial_reply_noop();
    if (REDIAL == 1) {
        if (--TIMEOUT < 0) {
            STATE = 21;
            RESULT = -16;
            _builtin_strcpy(LINE, S_NOCARRIER);
            return;
        }
    }
    for (;;) {
        n = serial_read_pending_bytes(HANDLE, &c, 1);
        if (n == 0) {
            RESULT = 0;
            return;
        }
        if ((CTYPE[c & 0xff] & 7) == 0 && c != '\n' && c != '\r')
            continue;
        if (c == '\n' || c == '\r') {
            LINE[LINE_LEN] = 0;
            if (LINE_LEN)
                _builtin_strcpy(LAST_LINE, LINE);
            LINE_LEN = 0;
            if (strncmp(LINE, S_CONNECT, 7) == 0) {
                RESULT = 1;
                STATE++;
                return;
            }
            if (strncmp(LINE, S_NOCARRIER, 9) == 0) {
                RESULT = -16;
                STATE = 21;
                return;
            }
            if (strncmp(LINE, S_BUSY, 4) == 0) {
                RESULT = -3;
                STATE = 21;
                return;
            }
            if (strncmp(LINE, S_DELAYED, 7) == 0) {
                RESULT = -4;
                STATE = 21;
                return;
            }
            if (strncmp(LINE, S_NODIALTONE, 11) == 0) {
                RESULT = -5;
                STATE = 21;
                return;
            }
            if (strncmp(LINE, S_RING, 4) == 0) {
                RESULT = 2;
                _builtin_strcpy(buf, S_ATA);
                serial_write_pending_bytes(HANDLE, buf, strlen(buf));
                TIMEOUT = 6000;
                return;
            }
        } else {
            LINE[LINE_LEN++] = c;
        }
    }
}


void modem_carrier_ready_step(void)
{
    char buf[12];

    BUSY = 1;
    serial_line_read_config_status(HANDLE, &STATUS);
    if (STATUS.b10 != 0) {
        if (REDIAL == 0) {
            _builtin_strcpy(buf, "\nPING\n\0");
            serial_write_pending_bytes(HANDLE, buf, strlen(buf));
            PING_IDX = 0;
            PING_TIME[0] = 0;
            STATE++;
        } else {
            STATE++;
            STATE++;
        }
    }
    RESULT = 0;
    LINE_LEN = 0;
}

/* manual: the caller's PING/PONG round: times each PONG, after four sends START with the average delay. */
void modem_ping_caller_step(void)
{
    char c;
    char buf[12];
    int n;

    BUSY = 1;
    serial_line_read_config_status(HANDLE, &STATUS);
    if (STATUS.b10 == 0) {
        STATE = 16;
        RESULT = -6;
        return;
    }
    if (++PING_TIME[PING_IDX] > 240) {
        STATE = 16;
        RESULT = -6;
        return;
    }
    for (;;) {
        n = serial_read_pending_bytes(HANDLE, &c, 1);
        if (n == 0) {
            RESULT = 0;
            return;
        }
        if ((CTYPE[c & 0xff] & 7) == 0 && c != '\n' && c != '\r')
            continue;
        if (c == '\n' || c == '\r') {
            LINE[LINE_LEN] = 0;
            LINE_LEN = 0;
            if (strncmp(LINE, S_PONG, 4) == 0) {
                if (PING_IDX++ < 3) {
                    _builtin_strcpy(buf, S_PING_NL);
                    serial_write_pending_bytes(HANDLE, buf, strlen(buf));
                    PING_TIME[PING_IDX] = 0;
                } else {
                    PING_TIME[3] = PING_TIME[4] =
                        (PING_TIME[0] + PING_TIME[1] + PING_TIME[2] + 3) / 6;
                    _builtin_strcpy(buf, S_START_NL);
                    serial_write_pending_bytes(HANDLE, buf, strlen(buf));
                    STATE++;
                    STATE++;
                }
                RESULT = 0;
                return;
            }
        } else {
            LINE[LINE_LEN++] = c;
        }
    }
}

/* manual: the answerer's side of PING/PONG: answers each PING, START ends it. */
void modem_ping_answer_step(void)
{
    char c;
    char buf[12];
    int n;

    BUSY = 1;
    serial_line_read_config_status(HANDLE, &STATUS);
    if (STATUS.b10 == 0) {
        STATE = 16;
        RESULT = -6;
        return;
    }
    for (;;) {
        n = serial_read_pending_bytes(HANDLE, &c, 1);
        if (n == 0) {
            RESULT = 0;
            return;
        }
        if ((CTYPE[c & 0xff] & 7) == 0 && c != '\n' && c != '\r')
            continue;
        if (c == '\n' || c == '\r') {
            LINE[LINE_LEN] = 0;
            LINE_LEN = 0;
            if (strncmp(LINE, S_PING, 4) == 0) {
                _builtin_strcpy(buf, S_PONG_NL);
                serial_write_pending_bytes(HANDLE, buf, strlen(buf));
                RESULT = 0;
                return;
            }
            if (strncmp(LINE, S_START, 5) == 0) {
                STATE = 7;
                RESULT = 3;
                return;
            }
        } else {
            LINE[LINE_LEN++] = c;
        }
    }
}

void modem_ping_delay_wait_step(void)
{
    BUSY = 1;
    if (--PING_TIME[3] <= 0) {
        STATE = 7;
        RESULT = 3;
    }
}

void modem_vs_idle_noop(void)
{
}

void modem_vs_advance_and_close(void)
{
    STATE++;
    modem_serial_close_session();
}

void modem_vs_disconnect_error(void)
{
    STATE = 7;
    net_service_threads_active = modem_pad_sync_active = 0;
    RESULT = -7;
}

int modem_pad_packet_exchange(void)
{
    int avail, n;
    unsigned char i;
    short *s0, *s1, *d0, *d1, *p;
    char *tx, *rx;

    if (SEND_PENDING == 0) {
        pad_state_poll_ports();
        {
            short *t1;
            s0 = LOCAL_IN[0].w;
            t1 = LOCAL_IN[1].w;
            s1 = t1;
        }
        if (PLAY_SEQ != LOCAL_SEQ + 1) {
            TX[0] = LOCAL_SEQ;
            LOCAL_HIST[LOCAL_SEQ][0] = LOCAL_IN[0];
            LOCAL_HIST[LOCAL_SEQ][1] = LOCAL_IN[1];
            i = 0;
            p = TX;
            for (; i < 8; i++, p++) {
                p[1] = *s0++;
                p[9] = *s1++;
            }
            LOCAL_SEQ++;
            i = 0;
            tx = (char *)TX;
            for (; i < 34; i++, tx++) {
                do {
                    n = serial_write_pending_bytes(HANDLE, tx, 1);
                } while (n == 0);
            }
        }
    }
    SEND_PENDING = 0;
    {
        int h = HANDLE;
        avail = serial_read_available_count(h);
    }
    rx = (char *)&RX;
    do {
        while (RX_COUNT < 34) {
            n = serial_read_pending_bytes(HANDLE, (char *)&RX + RX_COUNT, 1);
            if (n == 0)
                break;
            RX_COUNT++;
        }
        if (RX_COUNT == 34) {
            d0 = REMOTE_HIST[REMOTE_SEQ][0].w;
            d1 = REMOTE_HIST[REMOTE_SEQ][1].w;
            i = 0;
            p = (short *)rx;
            for (; i < 8; i++, p++) {
                *d0++ = p[1];
                *d1++ = p[9];
            }
            REMOTE_SEQ++;
            RX_WAIT = 0;
            RX_COUNT = 0;
            if (LINK_SYNC < 2)
                LINK_SYNC++;
            avail -= 34;
        } else if (LINK_SYNC > 1 && PLAY_SEQ == REMOTE_SEQ) {
            SEND_PENDING = 1;
            if (RX_WAIT > 900)
                modem_serial_close_session();
            else
                RX_WAIT++;
            return 0;
        }
    } while (avail >= 34);
    if (PLAY_SEQ != LOCAL_SEQ && PLAY_SEQ != REMOTE_SEQ && LINK_SYNC > 1)
        return 1;
    return 0;
}


void modem_pad_sync_reset(void)
{
    unsigned char i;
    register Pad *pad;

    RESULT = WAITING = 0;
    PLAY_SEQ = LOCAL_SEQ = REMOTE_SEQ = data_0c309585 = 1;
    RX_COUNT = data_0c3054c9 = 0;
    LINK_SYNC = data_0c30982a = data_0c309586 = 0;
    modem_pad_sync_active = 1;
    for (i = 0; i < 4; i++) {
        pad = &PADS[i];
        pad->s12 = 0;
        pad->s14 = 0;
        pad->w0 = 0;
        pad->b4 = 0;
        pad->prev = pad->held = pad->press = pad->release = 0;
        pad->prev2 = pad->held2 = pad->press2 = pad->release2 = 0;
        pad->prev3 = pad->held3 = pad->press3 = pad->release3 = 0;
    }
}

/* manual: the REDY/OK/START handshake before a match, one step per call; returns the step. */
char modem_match_handshake_step(char host)
{
    char c2;
    char c;
    char buf[16];
    int n;

    if (RX_WAIT > 1200)
        modem_serial_close_session();
    else
        RX_WAIT++;
    switch (RESULT) {
    case 0:
        if (host == 0) {
            _builtin_strcpy(buf, S_REDY_NL);
            serial_write_pending_bytes(HANDLE, buf, strlen(buf));
            RESULT = 2;
        } else {
            RESULT = 1;
        }
        LINE_LEN = 0;
        break;
    case 1:
    case 3:
        for (;;) {
            n = serial_read_pending_bytes(HANDLE, &c, 1);
            if (n == 0)
                break;
            if ((CTYPE[c & 0xff] & 7) == 0 && c != '\n' && c != '\r')
                continue;
            if (c == '\n' || c == '\r') {
                LINE[LINE_LEN] = 0;
                LINE_LEN = 0;
                if (strncmp(LINE, S_REDY, 4) == 0) {
                    _builtin_strcpy(buf, S_OK_NL);
                    serial_write_pending_bytes(HANDLE, buf, strlen(buf));
                    RESULT = 3;
                    break;
                }
                if (strncmp(LINE, S_START, 5) == 0) {
                    RESULT = 5;
                    break;
                }
            } else {
                LINE[LINE_LEN++] = c;
            }
        }
        return RESULT;
    case 2:
        n = serial_read_available_count(HANDLE);
        if (n == 0) {
            return RESULT;
        } else {
            for (;;) {
                n = serial_read_pending_bytes(HANDLE, &c2, 1);
                if (n == 0)
                    break;
                if ((CTYPE[c2 & 0xff] & 7) == 0 && c2 != '\n' && c2 != '\r')
                    continue;
                if (c2 == '\n' || c2 == '\r') {
                    LINE[LINE_LEN] = 0;
                    LINE_LEN = 0;
                    if (strncmp(LINE, S_OK, 2) == 0) {
                        _builtin_strcpy(buf, S_START_NL);
                        serial_write_pending_bytes(HANDLE, buf, strlen(buf));
                        RESULT = 4;
                        break;
                    }
                } else {
                    LINE[LINE_LEN++] = c2;
                }
            }
            break;
        }
        break;
    case 4:
        if (--PING_TIME[4] <= 0)
            RESULT = 5;
        break;
    }
    return RESULT;
}
/* manual: loads this frame's pads from the local and remote input histories (held, previous, pressed, released) and copies them out three times. */
void modem_pad_history_apply(char side)
{
    char local, remote;
    int j, k;
    Pad *pad, *pa, *pa0;
    Half *src;

    if (side == 0) {
        local = 0;
        remote = 2;
    } else {
        local = 2;
        remote = 0;
    }
    src = LOCAL_HIST[PLAY_SEQ];
    pa0 = PADS_A;
    pa = &pa0[local];
    pad = &PADS[local];
    for (j = 0; j < 2; j++, pad++, src++) {
        pad->s14 = src->w[4];
        pad->s12 = src->w[3];
        if (src->w[2] != 0) {
            pad->b4 = *((char *)src + 4);
            pad->w0 = *(int *)src;
            pad->prev = pad->held;
            pad->prev3 = pad->held3;
            pad->prev2 = pad->held2;
            pad->held = src->w[5];
            pad->held3 = src->w[7];
            pad->held2 = src->w[6];
            pad->press = pad->held & ~pad->prev;
            pad->release = pad->prev & ~pad->held;
            pad->press2 = pad->held2 & ~pad->prev2;
            pad->release2 = pad->prev2 & ~pad->held2;
            pad->press3 = pad->held3 & ~pad->prev3;
            pad->release3 = pad->prev3 & ~pad->held3;
            pad->b5 = pa->b5;
            pad->b6 = pa->b6;
        } else {
            pad->w0 = 0;
            pad->b4 = 0;
            pad->prev = pad->held = pad->press = pad->release = 0;
            pad->prev2 = pad->held2 = pad->press2 = pad->release2 = 0;
            pad->prev3 = pad->held3 = pad->press3 = pad->release3 = 0;
        }
    }
    src = REMOTE_HIST[PLAY_SEQ];
    pa = &pa0[remote];
    pad = &PADS[remote];
    for (j = 0; j < 2; j++, pad++, src++) {
        pad->s14 = src->w[4];
        pad->s12 = src->w[3];
        if (src->w[2] != 0) {
            pad->b4 = *((char *)src + 4);
            pad->w0 = *(int *)src;
            pad->prev = pad->held;
            pad->prev3 = pad->held3;
            pad->prev2 = pad->held2;
            pad->held = src->w[5];
            pad->held3 = src->w[7];
            pad->held2 = src->w[6];
            pad->press = pad->held & ~pad->prev;
            pad->release = pad->prev & ~pad->held;
            pad->press2 = pad->held2 & ~pad->prev2;
            pad->release2 = pad->prev2 & ~pad->held2;
            pad->press3 = pad->held3 & ~pad->prev3;
            pad->release3 = pad->prev3 & ~pad->held3;
            pad->b6 = 0;
            pad->b5 = 0;
        } else {
            pad->w0 = 0;
            pad->b4 = 0;
            pad->prev = pad->held = pad->press = pad->release = 0;
            pad->prev2 = pad->held2 = pad->press2 = pad->release2 = 0;
            pad->prev3 = pad->held3 = pad->press3 = pad->release3 = 0;
        }
    }
    PLAY_SEQ++;
    for (k = 0; k < 4; k++) {
        PADS_C[k] = PADS_B[k] = pa0[k] = PADS[k];
    }
}


void modem_vs_advance_state(void)
{
    STATE++;
}

void modem_vs_close_with_delay(void)
{
    STATE++;
    modem_serial_close_session();
    modem_vs_close_delay = 300;
}

void modem_vs_draw_connect_fail(void)
{
    debug_text_set_char_size(16, 16);
    debug_text_set_color(0xffc00000);
    debug_text_set_cursor(13, 15);
    debug_text_printf("VS CONNECT FAIL !!");
    STATE = 0;
}

void modem_vs_drop_dtr_step(void)
{
    profile_step_idx_0c309860++;
    serial_line_read_config_status(HANDLE, &STATUS);
    STATUS.b0 = 0;
    serial_line_apply_config(HANDLE, STATUS);
    RESULT = 0;
    serial_line_read_config_status(HANDLE, &STATUS);
}

void modem_vs_finish_and_close(void)
{
    profile_step_idx_0c309860++;
    RESULT = 1;
    play_time_counting = net_service_threads_active = modem_pad_sync_active = 0;
    modem_serial_close_session();
}

extern void (*const modem_vs_result_step_handlers[])(void);
extern void object_list_update_all(int);
extern void anim_blend_object_list_poses(int);
extern void anim_list_compose_model_channels(int);
extern void camera_slots_update_all(void);
extern void camera_light_update_intensities(void);
extern void font_text_queue_flush_draw(int);

void modem_vs_result_frame_tick(void)
{
    net_session_active = 1;
    modem_vs_result_step_handlers[profile_step_idx_0c309860]();
    object_list_update_all(5);
    anim_blend_object_list_poses(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
    camera_slots_update_all();
    camera_light_update_intensities();
    font_text_queue_flush_draw(0);
}

extern void menu_vs_result_screen_spawn(void);
extern int round_stage_flag_select_value();
extern int round_stage_slot_low_nibble(void);
extern void adxt_play_track_from_index(int);
extern void adxt_ramp_preset_zero_to_one(int, int);
extern void screen_fade_in_start(int, int, int);
extern signed char net_local_player_index;
extern int net_report_score;
extern short net_report_matches, net_session_matches;
extern short net_report_wins, net_profile_wins, net_session_wins;
extern unsigned short net_peer_wins;
extern short net_report_losses, net_profile_losses, net_session_losses;
extern unsigned short net_peer_losses;
extern signed char modem_vs_rematch_state[2];
extern signed char modem_vs_rematch_choice[2];
extern signed char profile_flag_0c30efa5;
extern short net_lobby_wait_frames, profile_state_0c30540e;
extern int modem_rematch_timer;

void modem_vs_result_init_step(void)
{
    int flags;

    profile_step_idx_0c309860++;
    menu_vs_result_screen_spawn();
    net_report_score += round_stage_flag_select_value(net_local_player_index);
    net_report_matches++;
    net_session_matches++;
    flags = round_stage_slot_low_nibble();
    if ((flags & 1) && (flags & 4)) {
        net_report_wins++;
        net_profile_wins++;
        net_session_wins++;
        net_peer_wins++;
    } else if (!(flags & 1) && !(flags & 4)) {
        net_report_losses++;
        net_profile_losses++;
        net_session_losses++;
        net_peer_losses++;
    } else if ((flags & 1) && !(flags & 4)) {
        if (!net_local_player_index) {
            net_report_wins++;
            net_profile_wins++;
            net_session_wins++;
            net_peer_losses++;
        } else {
            net_report_losses++;
            net_profile_losses++;
            net_session_losses++;
            net_peer_wins++;
        }
    } else if (!(flags & 1) && (flags & 4)) {
        if (!net_local_player_index) {
            net_report_losses++;
            net_profile_losses++;
            net_session_losses++;
            net_peer_wins++;
        } else {
            net_report_wins++;
            net_profile_wins++;
            net_session_wins++;
            net_peer_losses++;
        }
    }
    modem_vs_rematch_state[0] = modem_vs_rematch_state[1] = 0;
    modem_vs_rematch_choice[0] = modem_vs_rematch_choice[1] = 0;
    if (net_report_matches >= 10) {
        modem_vs_rematch_choice[0] = modem_vs_rematch_choice[1] = 1;
    }
    adxt_play_track_from_index(20);
    adxt_ramp_preset_zero_to_one(30, 0);
    profile_flag_0c30efa5 = 1;
    screen_fade_in_start(-1, 0, 20);
    net_lobby_wait_frames = 26;
    profile_state_0c30540e = 20;
    modem_rematch_timer = 3600;
}

extern void audio_play_player_sound(int, int);
extern short menu_player_buttons_pressed(unsigned char, int);
extern void net_session_reset_modes(void);
extern signed char net_local_option_flag, net_remote_option_flag, net_entry_kind,
    net_lobby_room_cursor;

void modem_vs_rematch_poll_step(void)
{
    unsigned char pad;
    signed char picked[2];
    int i;

    serial_line_read_config_status(modem_serial_handle, &modem_serial_status);
    if (modem_serial_status.b10 == 0 || modem_link_online == 0) {
        profile_step_idx_0c309860++;
        modem_vs_rematch_choice[0] = modem_vs_rematch_choice[1] = 1;
        modem_vs_rematch_state[0] = modem_vs_rematch_state[1] = 2;
        audio_play_player_sound(net_local_player_index * 2, 4);
        return;
    }
    if (!modem_pad_packet_exchange())
        return;
    modem_pad_history_apply(data_0c3054c4);
    if (profile_state_0c30540e) {
        profile_state_0c30540e--;
        return;
    }
    if (!net_local_player_index) {
        picked[0] = net_local_option_flag;
        picked[1] = net_remote_option_flag;
    } else {
        picked[1] = net_local_option_flag;
        picked[0] = net_remote_option_flag;
    }
    i = 0;
    do {
        if (!modem_vs_rematch_state[i]) {
            if (pad = i * 2, menu_player_buttons_pressed(pad, 0x101)) {
                switch (net_entry_kind) {
                case 2:
                    if (!(&controller_port_inputs[i * 2])[1].w0) {
                        if (modem_vs_rematch_choice[i])
                            modem_vs_rematch_state[i] = 2;
                        else
                            continue;
                    } else {
                        modem_vs_rematch_state[i] = modem_vs_rematch_choice[i] + 1;
                    }
                    break;
                case 3:
                    if (picked[i] && !(&controller_port_inputs[i * 2])[1].w0) {
                        if (!modem_vs_rematch_choice[i])
                            continue;
                        modem_vs_rematch_state[i] = 2;
                    } else {
                        modem_vs_rematch_state[i] = modem_vs_rematch_choice[i] + 1;
                    }
                    break;
                default:
                    modem_vs_rematch_state[i] = modem_vs_rematch_choice[i] + 1;
                    break;
                }
                audio_play_player_sound(net_local_player_index * 2, 3);
            } else if (menu_player_buttons_pressed(pad, 64) || net_report_matches >= 10) {
                modem_vs_rematch_choice[i] = 1;
            } else {
                if (menu_player_buttons_pressed(pad, 0x800) && modem_vs_rematch_choice[i] == 1) {
                    modem_vs_rematch_choice[i] = 0;
                } else {
                    if (!menu_player_buttons_pressed(pad, 0x400) || modem_vs_rematch_choice[i])
                        continue;
                    modem_vs_rematch_choice[i] = 1;
                }
                audio_play_player_sound(net_local_player_index * 2, 5);
            }
        }
    } while ((i = i + 1) < 2);
    if (modem_rematch_timer) {
        if (--modem_rematch_timer == 0) {
            modem_vs_rematch_choice[0] = modem_vs_rematch_choice[1] = 1;
            modem_vs_rematch_state[0] = modem_vs_rematch_state[1] = 2;
            audio_play_player_sound(net_local_player_index * 2, 4);
        }
    }
    if (modem_vs_rematch_state[0] == 1 && modem_vs_rematch_state[1] == 1) {
        if (--net_lobby_wait_frames == 0) {
            modem_vs_reset_state();
            net_session_reset_modes();
            modem_ping_times[3] = modem_ping_times[4] =
                (modem_ping_times[0] + modem_ping_times[1] + modem_ping_times[2] + 3) / 6;
        }
    } else if (modem_vs_rematch_state[0] == 2 || modem_vs_rematch_state[1] == 2) {
        modem_vs_rematch_choice[0] = modem_vs_rematch_choice[1] = 1;
        modem_vs_rematch_state[0] = modem_vs_rematch_state[1] = 2;
        if (--net_lobby_wait_frames == 0) {
            profile_step_idx_0c309860++;
            net_lobby_room_cursor = 0;
        }
    }
}

extern signed char profile_record_confirm_step;
extern short profile_record_confirm_timer;

void modem_vs_result_close_step(void)
{
    modem_serial_close_session();
    modem_pad_sync_active = 0;
    net_service_threads_active = 0;
    play_time_counting = 0;
    profile_step_idx_0c309860++;
    profile_record_confirm_step = 0;
    profile_record_confirm_timer = 3600;
}
