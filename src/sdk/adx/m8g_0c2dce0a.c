/* @unit 0c2dcdc8-0c2dce40 @fill 00 */
extern char mwsnd_err_mblk_stat[];
extern char mwsnd_driver_interface[];
typedef struct {
    char reserved0[5];
    signed char previous;
    char reserved6[90];
    signed char current;
} StreamState;

typedef struct {
    char reserved0[44];
    int dma[1];
} SndObj;

extern int nlsnd_g2_dma_get_status(int ch);
extern void middleware_mw_rna_err_call_func(const char *fmt, ...);


int mwsnd_get_mblk_stat(void *handle, int idx)
{
    SndObj *obj = (SndObj *)handle;
    int ret;
    int st = nlsnd_g2_dma_get_status(obj->dma[idx]);
    if (st == 0x100) {
        ret = 1;
    } else if (st == 0x101) {
        ret = 2;
    } else {
        middleware_mw_rna_err_call_func((const char *)mwsnd_err_mblk_stat);
        ret = 0;
    }
    return ret;
}

void mwsnd_empty_method(void)
{

}

int mwsnd_latch_current_state(StreamState *state, int unused, int *result)
{
    state->previous = state->current;
    state->current = 0;
    *result = 0;
    return 0;
}

int mwsnd_query_always_zero(void)
{
    return 0x0;
}

void *mwsnd_get_driver_interface(void)
{
    return (void *)mwsnd_driver_interface;
}
