/* @unit 0c2dc204-0c2dc594 @fill 00 */
extern char mwsnd_err_illegal_nch[];
extern char mwsnd_err_no_instance[];
extern char mwsnd_err_open_dma_handle[];
extern char mwsnd_err_open_free_dma_handle[];
extern char mwsnd_err_stream_open[];
extern char mwsnd_err_create_shdhn[];
extern char mwsnd_err_close_dma_handle[];
extern char mwsnd_port_interface[];

void *memset(void *, int, unsigned int);
void mw_rna_dma_slot_free(void *);
typedef unsigned char U8;
typedef struct {
    void *vtbl;
    U8 used, f5;
    short port;
    int nch8, nch12;
    int f16, f20, f24;
    int *shdhn;
    int f32, f36, f40;
    int dma0[2];
    int dma1[2];
    int f60, f64, f68;
    int f72, f76, f80, f84;
    short f88, f90;
    int f92;
    U8 f96;
    signed char f97;
    short f98;
    char padding[4];
} MwSndPort;
extern void middleware_mw_rna_err_call_func(const char *fmt, ...);
extern int nlsnd_g2_dma_alloc_handle(void);
extern int nlsnd_g2_dma_free_handle(int handle);
extern short sound_stream_allocate_channel(short nch);
extern void sound_stream_release_channel(short port);
extern void nlsnd_stream_init_header(int a);
extern int sound_stream_get_channel_word(short port, short ch, int *out);
typedef struct {
    void *vtable;
    U8 used, configured;
    short port;
    int channels, mode, volume, pan, active;
    int *sound;
    int reserved[3];
    int dma0[2], dma1[2];
    int f60, f64, f68, f72, f76, f80, f84;
    short f88, f90;
    int f92, tail[2];
} SoundPort;
extern void nlsnd_stream_stop_channel(short);

typedef struct { int used; char *data; } DmaSlot;
extern DmaSlot mw_sound_dma_slots[8];
extern MwSndPort mw_sound_ports[8];
extern char mw_sound_dma_buffers[8][256];

void mw_rna_sound_port_init(void)
{
    memset(mw_sound_dma_buffers, 0, sizeof(mw_sound_dma_buffers));
    memset(mw_sound_dma_slots, 0, sizeof(mw_sound_dma_slots));
    memset(mw_sound_ports, 0, sizeof(mw_sound_ports));
}

void mw_rna_sound_port_reset(void)
{
    memset(mw_sound_dma_buffers, 0, sizeof(mw_sound_dma_buffers));
    memset(mw_sound_dma_slots, 0, sizeof(mw_sound_dma_slots));
    memset(mw_sound_ports, 0, sizeof(mw_sound_ports));
}



void *mw_rna_dma_slot_alloc(short port)
{
    int i;
    DmaSlot *result;
    if (port < 0)
        return 0;
    result = 0;
    for (i = 0; i < 8; i++) {
        if (mw_sound_dma_slots[i].used == 0) {
            result = &mw_sound_dma_slots[i];
            result->data = mw_sound_dma_buffers[i];
            result->used = 1;
            break;
        }
    }
    return result;
}

void mw_rna_dma_slot_free(void *handle)
{
    DmaSlot *slot = handle;
    if (slot) {
        memset(slot->data, 0, 256);
        memset(slot, 0, sizeof(*slot));
        slot->used = 0;
    }
}

void *mw_rna_sound_port_alloc(void)
{
    register MwSndPort *entry, *slot;
    MwSndPort *end = mw_sound_ports;
    register MwSndPort *result = 0;
    entry = end;
    slot = end;
    end += 8;
    for (; entry < end; ++entry, ++slot) {
        if (entry->used == 0) {
            result = slot;
            break;
        }
    }
    return result;
}

void *mw_rna_sound_port_open(int nch)
{
    MwSndPort *p;
    int i, n;
    int extra;
    if (nch < 1 || nch > 2) {
        middleware_mw_rna_err_call_func((const char *)mwsnd_err_illegal_nch);
        return 0;
    }
    p = (MwSndPort *)mw_rna_sound_port_alloc();
    if (p == 0) {
        middleware_mw_rna_err_call_func((const char *)mwsnd_err_no_instance);
        return 0;
    }
    p->vtbl = (void *)mwsnd_port_interface;
    {
        for (n = 0; n < nch; n++) {
            int h = nlsnd_g2_dma_alloc_handle();
            if (h == 0) {
                middleware_mw_rna_err_call_func((const char *)mwsnd_err_open_dma_handle);
                for (i = 0; i < n; i++) {
                    if (nlsnd_g2_dma_free_handle(p->dma0[i]) < 0) middleware_mw_rna_err_call_func((const char *)mwsnd_err_open_free_dma_handle);
                    p->dma0[i] = 0;
                }
                return 0;
            }
            p->dma0[n] = h;
        }
        for (n = 0; n < nch; n++) {
            int h = nlsnd_g2_dma_alloc_handle();
            if (h == 0) {
                middleware_mw_rna_err_call_func((const char *)mwsnd_err_open_dma_handle);
                for (i = 0; i < n; i++) {
                    if (nlsnd_g2_dma_free_handle(p->dma1[i]) < 0) middleware_mw_rna_err_call_func((const char *)mwsnd_err_open_free_dma_handle);
                    p->dma0[i] = 0;
                }
                return 0;
            }
            p->dma1[n] = h;
        }
    }
    p->port = sound_stream_allocate_channel(nch);
    if (p->port < 0 || p->port > 7) {
        middleware_mw_rna_err_call_func((const char *)mwsnd_err_stream_open);
        return 0;
    }
    p->shdhn = (int *)mw_rna_dma_slot_alloc(p->port);
    if (p->shdhn == 0) {
        middleware_mw_rna_err_call_func((const char *)mwsnd_err_create_shdhn);
        sound_stream_release_channel(p->port);
        return 0;
    }
    nlsnd_stream_init_header((int)((DmaSlot *)p->shdhn)->data);
    p->f96 = 0;
    p->f5 = 0;
    p->f24 = 0;
    p->nch12 = nch;
    p->nch8 = nch;
    p->f32 = sound_stream_get_channel_word(p->port, 0, &extra);
    p->f36 = sound_stream_get_channel_word(p->port, 1, &extra);
    p->f40 = extra;
    p->f72 = -1;
    p->f76 = 0;
    p->f80 = 0;
    p->f84 = 0;
    p->f88 = 0;
    p->f90 = 0;
    p->f97 = -1;
    p->f98 = -1;
    p->used = 1;
    return p;
}

void mw_rna_sound_port_close(SoundPort *port)
{
    int i;
    if (!port) return;
    if (port->active) nlsnd_stream_stop_channel(port->port);
    {
        for (i = 0; i < port->channels; ++i)
            if (nlsnd_g2_dma_free_handle(port->dma0[i]) < 0)
                middleware_mw_rna_err_call_func((const char *)mwsnd_err_close_dma_handle);
        for (i = 0; i < port->channels; ++i)
            if (nlsnd_g2_dma_free_handle(port->dma1[i]) < 0)
                middleware_mw_rna_err_call_func((const char *)mwsnd_err_close_dma_handle);
    }
    sound_stream_release_channel(port->port);
    mw_rna_dma_slot_free(port->sound);
    port->channels = 0;
    port->mode = 0;
    memset(port, 0, 104);
    port->used = 0;
}
