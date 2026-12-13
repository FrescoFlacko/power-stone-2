/* @unit 0c19d19c-0c19d1d0 */
void network_pp_fsm_close(void *);
typedef struct { unsigned char value, reserved, flags; } State;
int network_pp_channel_clear_and_close(State *p)
{
    p->flags &= 63;
    network_pp_fsm_close(p);
    return 0;
}
int network_pp_channel_mark_up(State *p)
{
    p->flags &= 191;
    p->flags |= 128;
    if (p->value < 1) p->value = 1;
    return 0;
}
