/* @unit 0c191108-0c1912dc @fill 00 */
typedef unsigned char Uint8;
typedef unsigned int Uint32;
struct ppp_timer {
    struct ppp_timer *next;
    Uint32 interval, timeout, started;
    void (*callback)(void *);
    void *argument;
    Uint8 state;
};
extern int network_pp_timer_task_running, network_pp_timer_task_stop;
extern int access_ppp_connect_pending, access_ppp_abort_requested, access_ppp_open_requested;
extern void handshake_store_slot(void);
extern void handshake_jump_slot(void);
extern void handshake_jump_step(void);
extern long handshake_shift_count(void);
extern int network_ppp_receive_frame(void);
extern int access_session_connect_sequence(void);
extern short access_session_apply_request(void);
extern void network_pp_delay(unsigned short milliseconds);
enum { TIMER_STOPPED, TIMER_RUNNING, TIMER_EXPIRED };
extern struct ppp_timer *network_pp_timer_list;
extern int network_pp_arp_timer_state, network_pp_arp_timeout;
void network_pp_start_timer(struct ppp_timer *timer);
void retry_timer_disarm(struct ppp_timer *timer);
void network_pp_set_timer(struct ppp_timer *timer, unsigned long interval);
void network_pp_timerproc(void);
void network_pp_timer_task(void);
short network_pp_timer_driver_initialize(void);
void network_pp_start_arp_timer(void);
void network_pp_stop_arp_timer(void);
long network_pp_get_time_low(void);

void network_pp_start_timer(struct ppp_timer *timer)
{
    if (timer) {
        if (timer->state == TIMER_RUNNING) {
            retry_timer_disarm(timer);
        }
        if (timer->interval) {
            timer->timeout = timer->interval;
            if (!timer->timeout) {
                timer->timeout = 1;
            }
            timer->started = network_pp_get_time_low();
            if (timer->callback) {
                timer->state = TIMER_RUNNING;
            }
        }
    }
}

void retry_timer_disarm(struct ppp_timer *timer)
{
    if (timer && timer->state == TIMER_RUNNING) {
        timer->state = TIMER_STOPPED;
    }
}

void network_pp_set_timer(struct ppp_timer *timer, unsigned long interval)
{
    struct ppp_timer *entry;
    if (timer) {
        timer->interval = interval;
        if (network_pp_timer_list) {
            entry = network_pp_timer_list;
            while (entry->next) {
                if (entry == timer) {
                    timer->state = TIMER_STOPPED;
                    return;
                }
                entry = entry->next;
            }
            entry->next = timer;
            timer->next = ((void *)0);
        } else {
            network_pp_timer_list = timer;
            timer->next = ((void *)0);
        }
        timer->state = TIMER_STOPPED;
    }
}

void network_pp_timerproc(void)
{
    struct ppp_timer *timer;
    Uint32 now;
    handshake_store_slot();
    while (network_ppp_receive_frame() && 0) {
        handshake_jump_slot();
        network_pp_delay(1);
        handshake_store_slot();
    }
    now = network_pp_get_time_low();
    for (timer = network_pp_timer_list; timer; timer = timer->next) {
        if (timer->state == TIMER_RUNNING &&
            now - timer->started > timer->timeout) {
            retry_timer_disarm(timer);
            timer->state = TIMER_EXPIRED;
            if (timer->callback) {
                timer->state = TIMER_STOPPED;
                timer->callback(timer->argument);
            }
        }
    }
    handshake_jump_slot();
}

void network_pp_timer_task(void)
{
    ++network_pp_timer_task_running;
    while (!network_pp_timer_task_stop) {
        if (access_ppp_abort_requested) {
            handshake_store_slot();
            access_session_apply_request();
            handshake_jump_slot();
        } else if (access_ppp_connect_pending) {
            handshake_store_slot();
            access_session_connect_sequence();
            handshake_jump_slot();
        } else if (access_ppp_open_requested) {
            handshake_jump_step();
            network_pp_timerproc();
        } else {
            handshake_jump_step();
        }
    }
    --network_pp_timer_task_running;
    for (;;) {
        handshake_jump_step();
    }
}

short network_pp_timer_driver_initialize(void)
{
    network_pp_timer_list = ((void *)0);
    network_pp_arp_timer_state = 1;
    network_pp_arp_timeout = 0;
    return 0;
}

void network_pp_start_arp_timer(void)
{
    network_pp_arp_timer_state = 0;
    network_pp_arp_timeout = 100;
}

void network_pp_stop_arp_timer(void)
{
    network_pp_arp_timer_state = 0;
}

long network_pp_get_time_low(void)
{
    return handshake_shift_count();
}
