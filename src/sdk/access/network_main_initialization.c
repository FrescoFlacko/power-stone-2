/* @unit 0c19106c-0c191108 @fill 00 */
extern void access_debug_trace_noop(int, const char *, ...);
extern short network_pp_timer_driver_initialize(void);
extern short network_ppp_session_init(int);
extern const char network_main_debug_format[], network_main_source_file[];

/* The debug selector goes in r4. The format, file and line go on the stack.
   The second check is historically called with a zero in r4. */
int network_initialize_main_with_trace(void)
{
    access_debug_trace_noop(1, network_main_debug_format, network_main_source_file, 52);
    if (network_pp_timer_driver_initialize()) {
        return 1;
    }
    access_debug_trace_noop(1, network_main_debug_format, network_main_source_file, 58);
    if (network_ppp_session_init(0)) {
        return 1;
    }
    access_debug_trace_noop(1, network_main_debug_format, network_main_source_file, 62);
    return 0;
}

int network_initialize_main(void)
{
    if (network_pp_timer_driver_initialize()) {
        return 1;
    }
    if (network_ppp_session_init(0)) {
        return 1;
    }
    return 0;
}
