/* @unit 0c2d67cc-0c2d68f4 @fill 00 @shc 5.0r26 */
typedef unsigned short Uint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef Uint32 SYCHAIN;
extern void syChainDeleteHandler(SYCHAIN chain);
extern void pdGunSetCallback(Sint32 (*func)(void));
typedef Uint16 SY_TMR_CLOCK;
extern Uint32 syTmrGetCount(void);
extern Uint32 syTmrCountToMicro(Uint32 count);
extern void syTmrGenSetInt(void (*func)(void *), void *arg);
extern Sint32 syTmrInt1Set(Uint32 count, void (*func)(void *), void *arg);
extern Sint32 syTmrInt1SetEx(Uint32 count, void (*func)(void *), void *arg,
                      SY_TMR_CLOCK clock);
extern void modem_osif_hook_data_pump_intr(char hook, void (*func)(void *));
extern void modem_osif_hook_timer_intr(char hook, void (*func)(void *));
extern Uint32 modem_osif_wraps;
extern SYCHAIN modem_osif_timer_chain;
extern SYCHAIN modem_osif_pump_chain;
extern char modem_osif_timer_on;
extern char modem_osif_pump_on;
extern char modem_osif_counting;
extern Uint32 modem_osif_last_count;
extern Uint32 modem_osif_ticks;
void modem_osif_hook_data_pump_intr(char hook, void (*func)(void *));
void modem_osif_hook_timer_intr(char hook, void (*func)(void *));
unsigned int modem_osif_get10ms_count(void);

void modem_osif_hook_data_pump_intr(char hook, void (*func)(void *))
{
    if (hook) {
        modem_osif_pump_chain = syChainAddHandler(0x0b40, func,
                                            16, ((void *)0));
        modem_osif_pump_on = 1;
    } else if (modem_osif_pump_on) {
        syChainDeleteHandler(modem_osif_pump_chain);
        modem_osif_pump_on = 0;
    }
}

void modem_osif_hook_timer_intr(char hook, void (*func)(void *))
{
    if (hook) {
        modem_osif_timer_chain = syChainAddHandler(0x0900, func,
                                             72, ((void *)0));
        modem_osif_timer_on = 1;
    } else if (modem_osif_timer_on) {
        syChainDeleteHandler(modem_osif_timer_chain);
        modem_osif_timer_on = 0;
    }
}

unsigned int modem_osif_get10ms_count(void)
{
    Uint32 count;
    Uint32 half;
    Uint32 total;
    if (!modem_osif_counting) {
        modem_osif_counting = 1;
        count = syTmrGetCount();
        if (modem_osif_last_count > count) {
            modem_osif_wraps++;
        }
        modem_osif_last_count = count;
        half = count / 2;
        count -= half;
        total = syTmrCountToMicro(count) / 10000;
        count = syTmrCountToMicro(half);
        total += count / 10000;
        total = total + (modem_osif_wraps * 515396);
        modem_osif_counting = 0;
        modem_osif_ticks = total;
    }
    return modem_osif_ticks;
}
