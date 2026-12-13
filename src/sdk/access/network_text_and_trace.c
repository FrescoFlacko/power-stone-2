/* @unit 0c193d46-0c193dc4 @fill 00:00:0900 @poolalign 32 */
void delay_noop_tick(void)
{
}

void delay_noop_repeat(int count)
{
    int i;

    for (i = 0; i < count; i++)
        delay_noop_tick();
}

void delay_noop_repeat_alt(int count)
{
    int i;

    for (i = 0; i < count; i++)
        delay_noop_tick();
}

void text_terminate_at_hash(unsigned char *s)
{
    while (*s && *s != '#')
        s++;
    *s = 0;
}

extern unsigned short network_trace_enabled;
int network_trace_enable(void) { network_trace_enabled = 1; return 0; }
int network_trace_disable(void) { network_trace_enabled = 0; return 0; }
