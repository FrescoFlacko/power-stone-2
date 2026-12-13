/* @unit 0c2cbf80-0c2cdb68 @fill 00:0009 -extra=a=800 -noloop -speed */
/* Kamui2 flow control (kmflwctl): the render-packet queue, the vertex/native/frame buffer
   locks and the TA, render and display interrupt callbacks that advance queued packets. */

typedef struct {
    unsigned int nXmin, nYmin, nXmax, nYmax;
} KMRECT;

typedef struct {
    unsigned int nIndex, nX, nY, pad[3], nFinal;
} KMTILE;

typedef struct {
    unsigned int reserved[3];
    unsigned int width, height, reserved5, flags, stride;
} KMSURFACE;

/* One queued render packet: a TA pass list set on its way to render and display. */
typedef struct KMIPACKET KMIPACKET;
struct KMIPACKET {
    unsigned int status;            /* 1 while queued */
    unsigned int serial;
    unsigned int render_kind;
    KMIPACKET *prev;
    KMIPACKET *next;
    unsigned int phase;
    unsigned int final_phase;
    unsigned int vbuf;
    unsigned int nbuf;
    unsigned int locked_fb;
    unsigned int render_fb;
    unsigned int display_parameter;
    unsigned int dither;
    unsigned int field;
    unsigned int wait_vsync;
    unsigned int context;
    KMSURFACE *surface;
    unsigned int list_start[8][5];
    unsigned int list_size[8][5];
    unsigned int list_mask[8];
    KMRECT clip;
    KMRECT tiles;
};

/* TA list context handed to the pass functions. */
typedef struct {
    unsigned int reserved[3];
    unsigned int vertex_buffer;
    unsigned int pass;
} KMIPASSINFO;

typedef struct {
    unsigned int reserved[3];
    unsigned int special_list;
} KMICONFIG;

typedef struct {
    unsigned int **current;
    unsigned int reserved;
    KMIPASSINFO *pass;
    unsigned int (**base)[5];
    unsigned int reserved4[2];
    KMICONFIG *config;
} KMICONTEXT;

/* Flow-control work area (RAM 0c8bf118). */
typedef volatile struct {
    unsigned int vbuf_count, nbuf_count, fb_count;
    unsigned int vbuf_lock, nbuf_lock, fb_lock;
    unsigned int vbuf_pending, nbuf_pending, fb_pending;
    int vbuf_locked, nbuf_locked, fb_locked;
    KMIPACKET packet[8];
    unsigned int direct;
    unsigned int native_buffer[2];
    KMSURFACE *surface[4];
    unsigned int fb_slot[4];
    KMIPACKET *current;
    unsigned int rendering;
    KMIPACKET *render_packet;
    KMIPACKET *finished_packet;
    unsigned int displaying;
    unsigned int display_fb;
    KMIPACKET *display_packet;
    int display_count;
    unsigned int pass_count;
    unsigned int next_fb;
    unsigned int dma_status;
    unsigned int render_timeout;
    unsigned int serial;
    int nbuf_current;
    int nbuf_fixed;
} KMIFLWWORK;

/* Kamui system state (RAM 0c8be7a8). */
typedef struct {
    unsigned char pad0[32];
    unsigned int scale_mode;
    unsigned char pad24[4];
    unsigned int interlaced, blank_on_start;
    unsigned char pad30[0x48 - 0x30];
    unsigned int pass_count;
    unsigned char pad4c[0x710 - 0x4c];
    unsigned int first_list[8];
    unsigned int limit[8][5];
    unsigned int independent;
    unsigned int nbuf_owner;
    unsigned int native_buffer[2];
    unsigned int fb_handle[4];
    unsigned char pad7f0[4];
    unsigned int display_parameter;
    unsigned char pad7f8[0x808 - 0x7f8];
    KMRECT clip;
    KMRECT tiles;
    KMRECT *tile_rect;
    unsigned int render_timeout;
    unsigned int render_timeouts;
    unsigned int obj_overflows;
    unsigned int isp_overflows;
    unsigned int ta_info[6];
    unsigned int high_water[8][5];
    unsigned int ta_time[8];
    unsigned int render_time[8];
    unsigned int ta_start;
    unsigned int render_index;
    unsigned int started;
    unsigned int vsync_count;
    unsigned char pad944[0x954 - 0x944];
    unsigned int wait_vsync;
    unsigned char pad958[4];
    unsigned int error;
} KMSYSTEMSTATE;

extern KMSYSTEMSTATE gd_callback_state;
extern KMIFLWWORK kmi_work;
extern volatile unsigned int kmi_flow_work_pointer;
extern const unsigned int kmi_null_list[8];

/* Kamui2's internal assertion (kmflowcontrol.c). kamui2_d.lib keeps it as
   `while (!(f)) kmiAssertionFail(__FILE__, __LINE__, #f, "Test Fail : " #f)`, for example at
   line 779 (EOV callback, "0") and line 1386 (StartDMAEntry, "hDMA != NULL").
   The release kamui2.lib that the game links (byte-identical to the ROM) has no assertion calls
   or strings, only the dead loop statement. SHCGEN's while codegen (0x431f80) still picks a
   condition register (R3) for it, so the `1 << list` after kmyGetDMAHANDLE takes R2. */
#define KMASSERT(f) while (0 && !(f))

#define TMU_TCNT0 (*(volatile unsigned int *)0xffd8000c)
#define SQ_QACR0 (*(unsigned int *)0xff000038)
#define SQ_QACR1 (*(unsigned int *)0xff00003c)

extern int kamui_dispatch_event_callback(unsigned int);
extern unsigned int kamui_get_dma_value(unsigned int);
extern void kamui_get_native_buffer_status(unsigned int, void *);
extern void kmResetRenderer(void);
extern int kmyDeleteNativeBuffer(unsigned int, unsigned int);
extern void kmyReleaseFrameBufferHandle(unsigned int);
extern void kmyConnectInterrupt(unsigned int, unsigned int, unsigned int);
extern int kamui_set_dma_error_callback(unsigned int, unsigned int);
extern int kamui_adjust_render_buffer_end(unsigned int, unsigned int, unsigned int);
extern int kmWaitVBlank(void);
extern void kmyResetRenderer(void);
extern void kamui_init_region_array_layout(unsigned int);
extern int kmySetupTA(unsigned int);
extern int kmyContinueTA(unsigned int);
extern int kmyQueryFinishDMA(unsigned int);
extern unsigned int kmyGetDMAHANDLE(unsigned int);
extern int kmySetTADMA(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
extern unsigned int kmyRequestDMA(unsigned int);
extern void kamui_set_dma_callback(unsigned int, int (*)(unsigned int));
extern void kamui_set_dma_value(unsigned int, unsigned int);
extern void kmyUpdatePalette(void);
extern void kmyUpdateFogParameter(void);
extern void kmySetDitherMode(unsigned int, unsigned int);
extern void kmySetPixelClippingX(unsigned int, unsigned int, unsigned int);
extern void kmySetPixelClippingY(unsigned int, unsigned int, unsigned int);
extern void kamui_set_render_packet_callback(unsigned int, void (*)(KMTILE *));
extern void kamui_build_region_array_entries(unsigned int);
extern void kmyBlankScreen(unsigned int);
extern void kmiSetupRender(unsigned int, unsigned int);
extern unsigned int kmyIsDisplayOddField(void);
extern void kamui_select_interlace_field(unsigned int, unsigned int);
extern void kmyStartRender(unsigned int, unsigned int);
extern void kamui_set_vertical_scale_mode(unsigned int, unsigned int);
extern void kamui_submit_render_pass(unsigned int, unsigned int, unsigned int);
extern int kmySetDisplayFrameBuffer(unsigned int, unsigned int);
extern volatile unsigned int kamui_tile_render_disabled, kamui_flagged_surface_width;
extern int _builtin_get_imask(void);
extern void _builtin_prefetch(void *);
extern void _builtin_set_imask(int);

void kmiFLWCTRLCheckTimeOut(void);
int kmiFLWCTRLRotateReadyQueue(unsigned int advance);
int kmiFLWCTRLVsyncCallBackFunc(void);
int kmiFLWCTRLEORCallBackFunc(void);
int kmiFLWCTRLEOVCallBackFunc(unsigned int handle);
KMIPACKET *kmiFLWCTRLFindTopQueue(void);
int kmiFLWCTRLStartDMAEntry(KMIPACKET *packet);
int kmiFLWCTRLStartRenderEntry(KMIPACKET *entry);
int kmiFLWCTRLStartDisplayEntry(KMIPACKET *entry);
int kmiFLWCTRLCheckFinishPacket(KMIPACKET *packet);
void kmiFLWCTRLOBJOverflowCallback(void);
void kmiFLWCTRLITPOverflowCallback(void);

#pragma inline(kmiFLWCTRLGetVBufLockStatus, kmiFLWCTRLUnLockVBuf, kmiFLWCTRLUnLockNBuf, kmiFLWCTRLUnLockFB)

void kmiFLWCTRLOBJOverflowCallback(void)
{
    KMIPACKET *packet;
    if ((packet = kmiFLWCTRLFindTopQueue()) != 0) {
        do {
            if (packet->phase == 3) {
                kamui_adjust_render_buffer_end(packet->context, 0, 0x2000);
                break;
            }
            packet = packet->next;
        } while (packet != 0);
    }
    ++gd_callback_state.obj_overflows;
}

void kmiFLWCTRLITPOverflowCallback(void)
{
    KMIPACKET *packet;
    if ((packet = kmiFLWCTRLFindTopQueue()) != 0) {
        do {
            if (packet->phase == 3) {
                kamui_adjust_render_buffer_end(packet->context, 1, 0x8000);
                break;
            }
            packet = packet->next;
        } while (packet != 0);
    }
    ++gd_callback_state.isp_overflows;
    gd_callback_state.error = 3;
    kamui_dispatch_event_callback(8);
}

int kmiQueryFinishAllPacket(void)
{
    unsigned int i;
    if (kmi_work.nbuf_fixed != 0) {
        kmWaitVBlank();
        kmi_work.nbuf_fixed = 0;
    }
    for (i = 0; i < 8; ++i)
        if (kmi_work.packet[i].status != 0)
            return 0xeeee;
    return 0;
}

/* manual: resets flow queues and buffer locks, releasing old renderer resources on reinitialization. */
void kmiFLWCTRLInitFLWControl(void)
{
    unsigned int i;
    if (!kmi_flow_work_pointer) {
        kmi_flow_work_pointer = (unsigned int)&kmi_work;
        for (i = 0; i < 2; i++) gd_callback_state.native_buffer[i] = 0;
        for (i = 0; i < 4; i++) gd_callback_state.fb_handle[i] = 0;
    } else {
        kmResetRenderer();
        for (i = 0; i < 2; i++)
            if (gd_callback_state.native_buffer[i])
                kmyDeleteNativeBuffer(gd_callback_state.nbuf_owner, gd_callback_state.native_buffer[i]);
        for (i = 0; i < 4; i++) {
            kmi_work.fb_slot[i] = ~0u;
            if (gd_callback_state.fb_handle[i]) {
                unsigned int handle = gd_callback_state.fb_handle[i];
                kmyReleaseFrameBufferHandle(handle);
            }
        }
    }
    kmi_work.rendering = 0;
    kmi_work.displaying = 0;
    kmi_work.display_fb = ~0u;
    kmi_work.vbuf_lock = 0;
    kmi_work.nbuf_lock = 0;
    kmi_work.fb_lock = 0;
    kmi_work.vbuf_pending = 0;
    kmi_work.nbuf_pending = 0;
    kmi_work.fb_pending = 0;
    kmi_work.vbuf_locked = 0;
    kmi_work.nbuf_locked = 0;
    kmi_work.fb_locked = 0;
    kmi_work.next_fb = 0;
    kmi_work.dma_status = 0;
    kmi_work.serial = 0;
    for (i = 0; i < 8; i++) {
        kmi_work.packet[i].status = 0;
        kmi_work.packet[i].prev = 0;
        kmi_work.packet[i].next = 0;
    }
    kmi_work.render_packet = 0;
    kmi_work.finished_packet = 0;
    kmi_work.nbuf_current = 0;
    kmyConnectInterrupt(20, (unsigned int)kmiFLWCTRLEORCallBackFunc, 0);
    kmyConnectInterrupt(29, (unsigned int)kmiFLWCTRLVsyncCallBackFunc, 0);
    kamui_set_dma_error_callback(0, (unsigned int)kmiFLWCTRLOBJOverflowCallback);
    kamui_set_dma_error_callback(1, (unsigned int)kmiFLWCTRLITPOverflowCallback);
}

KMIPACKET *kmiFLWCTRLFindVacantQueue(void)
{
    unsigned int i;
    for (i = 0; i < 8; ++i)
        if (kmi_work.packet[i].status == 0)
            return (KMIPACKET *)&kmi_work.packet[i];
    return 0;
}

KMIPACKET *kmiFLWCTRLFindTopQueue(void)
{
    unsigned int i;
    for (i = 0; i < 8; ++i)
        if (kmi_work.packet[i].status == 1 && kmi_work.packet[i].prev == 0)
            return (KMIPACKET *)&kmi_work.packet[i];
    return 0;
}

KMIPACKET *kmiFLWCTRLFindTailQueue(void)
{
    int i;

    for (i = 0; i < 8; i++)
        if (kmi_work.packet[i].status == 1 && kmi_work.packet[i].next == 0)
            return (KMIPACKET *)&kmi_work.packet[i];
    return 0;
}

unsigned int kmiFLWCTRLGetVBufLockStatus(int n)
{
    unsigned int pending;

    pending = kmi_work.vbuf_pending;
    if (pending) {
        kmi_work.vbuf_pending = 0;
        kmi_work.vbuf_locked = 1;
        kmi_work.vbuf_lock &= ~pending;
        kmi_work.vbuf_locked = 0;
    }
    return (kmi_work.vbuf_lock >> n) & 1;
}

unsigned int kmiFLWCTRLGetNBufLockStatus(int n)
{
    unsigned int pending;

    pending = kmi_work.nbuf_pending;
    if (pending) {
        kmi_work.nbuf_pending = 0;
        kmi_work.nbuf_locked = 1;
        kmi_work.nbuf_lock &= ~pending;
        kmi_work.nbuf_locked = 0;
    }
    return (kmi_work.nbuf_lock >> n) & 1;
}

unsigned int kmiFLWCTRLGetFBLockStatus(int n)
{
    unsigned int pending;

    pending = kmi_work.fb_pending;
    if (pending) {
        kmi_work.fb_pending = 0;
        kmi_work.fb_locked = 1;
        kmi_work.fb_lock &= ~pending;
        kmi_work.fb_locked = 0;
    }
    return (kmi_work.fb_lock >> n) & 1;
}

void kmiFLWCTRLLockVBuf(int n)
{
    kmi_work.vbuf_locked = 1;
    kmi_work.vbuf_lock |= 1 << n;
    kmi_work.vbuf_locked = 0;
}

void kmiFLWCTRLLockFB(int n)
{
    kmi_work.fb_locked = 1;
    kmi_work.fb_lock |= 1 << n;
    kmi_work.fb_locked = 0;
}

void kmiFLWCTRLLockNBuf(int n)
{
    kmi_work.nbuf_locked = 1;
    kmi_work.nbuf_lock |= 1 << n;
    kmi_work.nbuf_locked = 0;
    if (kmi_work.nbuf_fixed)
        kmi_work.nbuf_current = (kmi_work.nbuf_current + 1) & 1;
}

void kmiFLWCTRLUnLockVBuf(unsigned int n)
{
    if (n < kmi_work.vbuf_count) {
        if (kmi_work.vbuf_locked)
            kmi_work.vbuf_pending |= 1 << n;
        else
            kmi_work.vbuf_lock &= ~(1 << n);
    }
}

void kmiFLWCTRLUnLockNBuf(unsigned int n)
{
    if (n < kmi_work.nbuf_count) {
        if (kmi_work.nbuf_locked)
            kmi_work.nbuf_pending |= 1 << n;
        else
            kmi_work.nbuf_lock &= ~(1 << n);
    }
}

void kmiFLWCTRLUnLockFB(unsigned int n)
{
    if (n < kmi_work.fb_count) {
        if (kmi_work.fb_locked)
            kmi_work.fb_pending |= 1 << n;
        else
            kmi_work.fb_lock &= ~(1 << n);
    }
}

int kmiFLWCTRLFindFreeNBuf(void)
{
    unsigned int pending;
    unsigned int i;

    pending = kmi_work.nbuf_pending;
    if (pending) {
        kmi_work.nbuf_pending = 0;
        kmi_work.nbuf_locked = 1;
        kmi_work.nbuf_lock &= ~pending;
        kmi_work.nbuf_locked = 0;
    }
    if (kmi_work.nbuf_fixed) {
        if (!((1 << kmi_work.nbuf_current) & kmi_work.nbuf_lock)) {
            return kmi_work.nbuf_current;
        } else {
            return -1;
        }
    } else {
        for (i = 0; i < kmi_work.nbuf_count; ++i) {
            if (!((1 << i) & kmi_work.nbuf_lock))
                return i;
        }
    }
    return -1;
}

/* Render watchdog: a render that outlives its timeout is finished by force and the renderer reset. */
void kmiFLWCTRLCheckTimeOut(void)
{
    unsigned int i;

    if (kmi_work.rendering) {
        kmi_work.render_timeout--;
        if (kmi_work.render_timeout == 0) {
            gd_callback_state.render_timeouts++;
            kmiFLWCTRLEORCallBackFunc();
            kmyResetRenderer();
            if (gd_callback_state.render_timeout != 1) {
                for (i = 0; i < 2; i++)
                    kamui_init_region_array_layout(gd_callback_state.native_buffer[i]);
            }
            kmi_work.render_timeout = gd_callback_state.render_timeout;
        }
    }
}

/* manual: expires the display countdown and releases its framebuffer lock before queue rotation. */
int kmiFLWCTRLVsyncCallBackFunc(void)
{
    if (kmi_work.displaying) {
        kmi_work.display_count--;
        if (kmi_work.display_count < 0) {
            kmi_work.display_packet->phase = 8;
            kmiFLWCTRLUnLockFB(kmi_work.display_packet->locked_fb);
            kmi_work.display_packet->locked_fb = ~0u;
            kmi_work.displaying = 0;
        }
    }
    kmiFLWCTRLCheckTimeOut();
    kmiFLWCTRLRotateReadyQueue(1);
    kamui_dispatch_event_callback(1);
    gd_callback_state.vsync_count++;
    return 0;
}

/* manual: completes rendering, records elapsed time, and releases or defers the native-buffer lock. */
int kmiFLWCTRLEORCallBackFunc(void)
{
    if (!kmi_work.rendering) return 0;
    gd_callback_state.render_time[gd_callback_state.render_index++] -= TMU_TCNT0;
    gd_callback_state.render_index &= 7;
    kmi_work.rendering = 0;
    kmi_work.render_packet->phase = 6;
    if (!kmi_work.nbuf_fixed) {
        kmiFLWCTRLUnLockNBuf(kmi_work.render_packet->nbuf);
        kmi_work.render_packet->nbuf = ~0u;
    }
    kmi_work.finished_packet = kmi_work.render_packet;
    kmiFLWCTRLRotateReadyQueue(0);
    kamui_dispatch_event_callback(0);
    return 0;
}

/* manual: finishes TA DMA, records its timing and frees the first submitted vertex-buffer entry. */
int kmiFLWCTRLEOVCallBackFunc(unsigned int handle)
{
    KMIPACKET *packet;
    unsigned int index;

    if ((packet = kmiFLWCTRLFindTopQueue()) == 0) {
        KMASSERT(0);
        return 0;
    }
    index = kamui_get_dma_value(handle);
    gd_callback_state.ta_time[index] = gd_callback_state.ta_start - TMU_TCNT0;
    kamui_get_native_buffer_status(packet->context, gd_callback_state.ta_info);
    do {
        if (packet->phase == 3) {
            kmiFLWCTRLUnLockVBuf(packet->vbuf);
            packet->vbuf = ~0u;
            packet->phase = 4;
            break;
        }
        packet = packet->next;
    } while (packet);
    kmiFLWCTRLRotateReadyQueue(0);
    kamui_dispatch_event_callback(5);
    return 0;
}

/* manual: acquires a vertex buffer and optional native buffer, then appends an initialized render packet. */
unsigned int kmiFLWCTRLGetRenderPacket(KMICONTEXT *context, unsigned int direct)
{
    register KMIPACKET *packet;
    register KMIPACKET *tail;
    int vertex;
    int native, imask;

    if (kmi_work.fb_count == 4 && gd_callback_state.interlaced)
        kmi_work.nbuf_fixed = 1;
    else
        kmi_work.nbuf_fixed = 0;
    while ((packet = kmiFLWCTRLFindVacantQueue()) == 0)
        kamui_dispatch_event_callback(7);
    vertex = context->pass->vertex_buffer;
    packet->vbuf = ~0u;
    packet->nbuf = ~0u;
    packet->locked_fb = ~0u;
    kmi_work.direct = direct;
    if (!direct) {
        while (kmiFLWCTRLGetVBufLockStatus(vertex))
            kamui_dispatch_event_callback(7);
        kmiFLWCTRLLockVBuf(vertex);
        packet->phase = 1;
        packet->vbuf = vertex;
        if (gd_callback_state.render_timeout == 1) {
        }
    } else {
        if (gd_callback_state.render_timeout == 1 && gd_callback_state.wait_vsync) {
        }
        while (kmiFLWCTRLGetVBufLockStatus(vertex))
            kamui_dispatch_event_callback(7);
        kmiFLWCTRLLockVBuf(vertex);
        packet->vbuf = vertex;
        while ((native = kmiFLWCTRLFindFreeNBuf()) == -1)
            kamui_dispatch_event_callback(7);
        kmiFLWCTRLLockNBuf(native);
        packet->nbuf = native;
        packet->context = kmi_work.native_buffer[native];
        packet->phase = 3;
        kmySetupTA(packet->context);
    }
    imask = _builtin_get_imask();
    _builtin_set_imask(15);
    if ((tail = kmiFLWCTRLFindTailQueue()) != 0) {
        tail->next = packet;
        packet->prev = tail;
    } else
        packet->prev = 0;
    packet->next = 0;
    packet->serial = kmi_work.serial & 0x7fffffff;
    packet->status = 1;
    _builtin_set_imask(imask);
    kmi_work.serial++;
    kmi_work.current = packet;
    return 0;
}

int kmiFLWCTRLStartPass(KMICONTEXT *context)
{
    KMIPACKET *packet;
    unsigned int pass;

    if (!kmi_work.direct) return 0;
    packet = kmi_work.current;
    pass = context->pass->pass;
    while (kmyQueryFinishDMA(kmi_work.dma_status) != 0x101)
        kamui_dispatch_event_callback(7);
    if (pass == 0)
        return kmySetupTA(packet->context);
    else
        return kmyContinueTA(packet->context);
}

typedef struct {
    unsigned char pad[228];
    unsigned int used[8][5];
} RenderContext;

int kmiFLWCTRLCheckVBufOverflow(unsigned int remaining, RenderContext *context,
                              unsigned int pass, unsigned int list)
{
    unsigned int used;

    if (0 != gd_callback_state.independent) {
        remaining = gd_callback_state.limit[pass][list];
        used = context->used[pass][list];
    } else {
        unsigned int i;
        remaining = 0;
        for (i = 0; i < pass; i++)
            remaining += context->used[i][list];

        used = context->used[pass][list] + remaining;
        remaining = gd_callback_state.limit[0][list] - remaining;
    }
    if (used > gd_callback_state.high_water[pass][list])
        gd_callback_state.high_water[pass][list] = used;
    if (remaining < context->used[pass][list]) {
        gd_callback_state.error = 2;
        kamui_dispatch_event_callback(8);
    }
    return 0;
}

/* manual: finalizes the five TA lists for a pass, pads list ends, and submits completed direct-mode DMA.
   register (SHCMDL proof): without it packet/list/context/pass/special weigh 29/23/21/6/5, below the
   list*4 temp (34, R9). With it (+65536) they sort 55070/55064/52945/52929/52928 -> R14..R10.
   register passinfo (65537) interferes with context, pass and special only, so each of them drops
   about 2185 and keeps that order; passinfo itself takes R4 (0c2cccf4). A plain passinfo (w 2)
   would lift context about 404, above packet. The second passinfo->pass read keeps passinfo live
   past pass's definition and costs no code, because SHCGEN reuses R11. */
int kmiFLWCTRLFinalizePass(register KMICONTEXT *context)
{
    register unsigned int special = context->config->special_list;
    register KMIPASSINFO *passinfo = context->pass;
    register unsigned int pass = passinfo->pass;
    register KMIPACKET *packet;
    register unsigned int list;
    unsigned int n, address, handle;

    (void)passinfo->pass;
    packet = kmi_work.current;
    packet->list_mask[pass] = 0;
    if (!kmi_work.direct)
        list = 0;
    else {
        list = special;
        gd_callback_state.ta_start = TMU_TCNT0;
    }
    for (n = 0; n < 5; n++) {
        packet->list_size[pass][list] = (unsigned int)context->current[list]
            - (packet->list_start[pass][list] = context->base[context->pass->vertex_buffer][pass][list]);
        if (!kmi_work.direct || list != special)
            kmiFLWCTRLCheckVBufOverflow((unsigned int)context, (RenderContext *)packet, pass, list);
        if (packet->list_size[pass][list]) {
            if (!kmi_work.direct) {
                address = ((unsigned int)context->current[list] & 0x03ffffff) | 0xe0000000;
                SQ_QACR0 = SQ_QACR1 = ((unsigned int)context->current[list] >> 24);
                *(unsigned int *)address = 0;
                _builtin_prefetch((void *)address);
                context->current[list] += 8;
                packet->list_size[pass][list] += 32;
                packet->list_mask[pass] |= 1 << list;
            } else {
                if (list != special) {
                    address = ((unsigned int)context->current[list] & 0x03ffffff) | 0xe0000000;
                    SQ_QACR0 = SQ_QACR1 = ((unsigned int)context->current[list] >> 24);
                    *(unsigned int *)address = 0;
                    _builtin_prefetch((void *)address);
                    packet->list_size[pass][list] += 32;
                    packet->list_mask[pass] |= 1 << list;
                } else {
                    packet->list_mask[pass] |= 1 << list;
                    packet->list_start[pass][list] = (unsigned int)kmi_null_list;
                    packet->list_size[pass][list] = 32;
                }
                context->current[list] += 8;
                if (pass != kmi_work.pass_count - 1) {
                    while ((handle = kmyGetDMAHANDLE(0)) == 0)
                        kamui_dispatch_event_callback(7);
                    kmySetTADMA(handle, packet->context, packet->list_start[pass][list],
                                packet->list_size[pass][list], 0, 1 << list);
                    kmi_work.dma_status = kmyRequestDMA(handle);
                }
            }
        }
        list++;
        if (list >= 5) list = 0;
    }
    return 0;
}

int kmiFLWCTRLCheckFreeNBuf(void)
{
    if (kmi_work.direct && kmiFLWCTRLFindFreeNBuf() == -1)
        return 0;
    return 1;
}

/* manual: seals packet metadata and submits remaining enabled lists with the completion callback on the last one. */
unsigned int kmiFLWCTRLLaunchPacket(unsigned int mode, unsigned int display, unsigned int dither, unsigned int surface)
{
    register KMIPACKET *packet = kmi_work.current;
    unsigned int i, list, first, last, pass, handle;

    if (gd_callback_state.wait_vsync && display)
        packet->wait_vsync = 1;
    else
        packet->wait_vsync = 0;
    packet->dither = dither;
    packet->render_kind = mode;
    packet->clip.nXmin = gd_callback_state.clip.nXmin;
    packet->clip.nXmax = gd_callback_state.clip.nXmax;
    packet->clip.nYmin = gd_callback_state.clip.nYmin;
    packet->clip.nYmax = gd_callback_state.clip.nYmax;
    packet->tiles.nXmin = gd_callback_state.tiles.nXmin;
    packet->tiles.nXmax = gd_callback_state.tiles.nXmax;
    packet->tiles.nYmin = gd_callback_state.tiles.nYmin;
    packet->tiles.nYmax = gd_callback_state.tiles.nYmax;
    if (!mode) {
        packet->surface = (KMSURFACE *)surface;
        display = 0;
    }
    packet->render_fb = kmi_work.next_fb;
    if (display) {
        packet->final_phase = 8;
        kmi_work.next_fb++;
        if (kmi_work.next_fb >= kmi_work.fb_count) kmi_work.next_fb = 0;
        if (kmi_work.nbuf_fixed) kmi_work.next_fb &= 1;
    } else
        packet->final_phase = 6;
    packet->display_parameter = gd_callback_state.display_parameter;
    if (!kmi_work.direct)
        packet->phase = 2;
    else {
        list = (first = gd_callback_state.first_list[gd_callback_state.pass_count - 1], first);
        i = 5;
        do {
            if (packet->list_mask[gd_callback_state.pass_count - 1] & (1 << list)) last = list;
            list = (list + 1) % 5;
        } while (--i);
        i = 5;
        list = first;
        do {
            if (packet->list_mask[kmi_work.pass_count - 1] & (1 << list)) {
                while ((handle = kmyGetDMAHANDLE(0)) == 0)
                    kamui_dispatch_event_callback(7);
                goto do_dma;
            }
            goto next;
        do_dma:
            kmySetTADMA(handle, packet->context, packet->list_start[kmi_work.pass_count - 1][list],
                        packet->list_size[kmi_work.pass_count - 1][list], 0, 1 << list);
            if (list == last) {
                kamui_set_dma_callback(handle, kmiFLWCTRLEOVCallBackFunc);
                kamui_set_dma_value(handle, kmi_work.pass_count);
            }
            kmi_work.dma_status = kmyRequestDMA(handle);
        next:
            list = (list + 1) % 5;
        } while (--i);
    }
    kmiFLWCTRLRotateReadyQueue(0);
    return packet->serial;
}

/* Kamui flow control: when a packet has drained, release its buffers and unlink it. */
int kmiFLWCTRLCheckFinishPacket(KMIPACKET *packet)
{
    KMIPACKET *prev, *next;

    if (packet->phase == packet->final_phase) {
        if (packet->vbuf != 0xffffffff) {
            unsigned int n = packet->vbuf;
            if (n < kmi_work.vbuf_count) {
                if (kmi_work.vbuf_locked)
                    kmi_work.vbuf_pending |= 1 << n;
                else
                    kmi_work.vbuf_lock &= ~(1 << n);
            }
        }
        if (packet->nbuf != 0xffffffff) {
            unsigned int n = packet->nbuf;
            if (n < kmi_work.nbuf_count) {
                if (kmi_work.nbuf_locked)
                    kmi_work.nbuf_pending |= 1 << n;
                else
                    kmi_work.nbuf_lock &= ~(1 << n);
            }
        }
        if (packet->locked_fb != 0xffffffff) {
            unsigned int n = packet->locked_fb;
            if (n < kmi_work.fb_count) {
                if (kmi_work.fb_locked)
                    kmi_work.fb_pending |= 1 << n;
                else
                    kmi_work.fb_lock &= ~(1 << n);
            }
        }
        packet->status = 0;
        prev = packet->prev;
        next = packet->next;
        if (prev) {
            if (next) {
                prev->next = next;
                next->prev = prev;
            } else
                prev->next = 0;
        } else if (next)
            next->prev = 0;
        return 0;
    }
    return 1;
}

int kmiFLWCTRLStartDMAEntry(KMIPACKET *packet)
{
    int native, i, last;
    unsigned int pass, list, first, mode, handle;

    native = kmiFLWCTRLFindFreeNBuf();
    if (native == -1) return 0;
    kmiFLWCTRLLockNBuf(native);
    packet->context = kmi_work.native_buffer[native];
    packet->nbuf = native;
    packet->phase = 3;
    for (i = 4; i >= 0; i--) {
        if (packet->list_mask[kmi_work.pass_count - 1] & (1 << i)) {
            last = i;
            break;
        }
    }
    for (pass = 0; pass < kmi_work.pass_count; pass++) {
        gd_callback_state.ta_start = TMU_TCNT0;
        first = 1;
        for (list = 0; list < 5; list++) {
            if (packet->list_mask[pass] & (1 << list)) {
                if (first) {
                    if (pass == 0) mode = 1;
                    else mode = 2;
                    first = 0;
                } else
                    mode = 0;
                handle = kmyGetDMAHANDLE(0);
                KMASSERT(handle != 0);
                kmySetTADMA(handle, packet->context, packet->list_start[pass][list],
                            packet->list_size[pass][list], mode, 1 << list);
                if (pass == kmi_work.pass_count - 1 && list == last) {
                    kamui_set_dma_callback(handle, kmiFLWCTRLEOVCallBackFunc);
                    kamui_set_dma_value(handle, pass);
                }
                kmyRequestDMA(handle);
            }
        }
    }
    return 0;
}

typedef struct { KMRECT *p; } KMSYS;
extern KMSYS kamui_tile_area;

void kamui_compute_render_tile(KMTILE *tile)
{
    unsigned int cols = kamui_tile_area.p->nXmax - kamui_tile_area.p->nXmin + 1;
    unsigned int rows = kamui_tile_area.p->nYmax - kamui_tile_area.p->nYmin + 1;
    tile->nX = tile->nIndex / rows + kamui_tile_area.p->nXmin;
    tile->nY = tile->nIndex % rows + kamui_tile_area.p->nYmin;
    if (tile->nIndex == cols * rows - 1) {
        tile->nFinal = 1;
    }
}

int kmiFLWCTRLStartRenderEntry(KMIPACKET *entry)
{
    KMSURFACE *surface;
    volatile KMSYSTEMSTATE *sys;
    unsigned int buffer;
    int render_error = 0xeeee;
    kmyUpdatePalette();
    kmyUpdateFogParameter();
    sys = &gd_callback_state;
    if (entry->render_kind) {
        if (kmi_work.fb_count != 1) {
            if (!kmiFLWCTRLGetFBLockStatus(entry->render_fb)) {
                if (kmi_work.display_fb == (buffer = entry->render_fb)) goto finish;
            } else goto finish;
        }
        if (sys->render_timeout == 1) kmyResetRenderer();
        entry->surface = kmi_work.surface[entry->render_fb];
        entry->locked_fb = entry->render_fb;
        if (kmi_work.fb_count != 1) {
            unsigned int n = entry->locked_fb;
            kmi_work.fb_locked = 1;
            kmi_work.fb_lock |= 1 << (int)n;
            kmi_work.fb_locked = 0;
        }
        {
            unsigned int dither = entry->dither;
            kmySetDitherMode(entry->context, dither);
        }
        kmySetPixelClippingX(entry->context, entry->clip.nXmin, entry->clip.nXmax - 1);
        kmySetPixelClippingY(entry->context, entry->clip.nYmin, entry->clip.nYmax - 1);
        if (entry->render_kind == 2 && !kamui_tile_render_disabled) {
            ((KMSYSTEMSTATE *)sys)->tile_rect = &entry->tiles;
            kamui_set_render_packet_callback(entry->context, kamui_compute_render_tile);
            {
                unsigned int context = entry->context;
                kamui_build_region_array_entries(context);
            }
        }
        if (sys->blank_on_start && sys->started) {
            ((KMSYSTEMSTATE *)sys)->started = 0;
            kmyBlankScreen(0);
        }
        kmiSetupRender(entry->nbuf, entry->context);
        sys->render_time[((KMSYSTEMSTATE *)sys)->render_index] = TMU_TCNT0;
        if (sys->interlaced) {
            entry->field = kmi_work.fb_slot[entry->render_fb] = kmyIsDisplayOddField();
            kamui_select_interlace_field(entry->context, entry->field);
        }
        kmyStartRender(entry->context, (unsigned int)entry->surface);
        kmi_work.render_packet = entry;
        kmi_work.rendering = 1;
        entry->phase = 5;
        kmi_work.render_timeout = ((KMSYSTEMSTATE *)sys)->render_timeout;
        render_error = 0;
        goto finish;
    } else {
        if (sys->render_timeout == 1) kmyResetRenderer();
        surface = entry->surface;
        kmySetDitherMode(entry->context, entry->dither);
        kmySetPixelClippingX(entry->context, 0, surface->width - 1);
        kmySetPixelClippingY(entry->context, 0, surface->height - 1);
        kmiSetupRender(entry->nbuf, entry->context);
        kamui_set_vertical_scale_mode(entry->context, 0);
        sys->render_time[((KMSYSTEMSTATE *)sys)->render_index] = TMU_TCNT0;
        if (surface->flags & 0x02000000) buffer = kamui_flagged_surface_width;
        else buffer = surface->width;
        kamui_submit_render_pass(entry->context, surface->stride, buffer);
        kamui_set_vertical_scale_mode(entry->context, ((KMSYSTEMSTATE *)sys)->scale_mode);
        kmi_work.render_packet = entry;
        kmi_work.rendering = 1;
        entry->phase = 5;
        kmi_work.render_timeout = ((KMSYSTEMSTATE *)sys)->render_timeout + 10;
        render_error = 0;
    }
finish:
    return render_error;
}

int kmiFLWCTRLStartDisplayEntry(KMIPACKET *entry)
{
    volatile KMSYSTEMSTATE *sys;
    kmi_work.displaying = 1;
    kmi_work.display_count = entry->display_parameter;
    kmi_work.display_packet = entry;
    kmi_work.display_fb = entry->render_fb;
    entry->phase = 7;
    sys = &gd_callback_state;
    if (sys->interlaced) {
        struct { unsigned int s; } tmp;
        register unsigned int v = (unsigned int)entry->surface;
        tmp.s = v;
        kmySetDisplayFrameBuffer(tmp.s, v);
    } else if (!sys->blank_on_start) {
        kmySetDisplayFrameBuffer((unsigned int)entry->surface, 0);
    }
    if (sys->started) {
        int z = 0;
        ((KMSYSTEMSTATE *)sys)->started = z;
        kmyBlankScreen(z);
    }
    return 0;
}

void kmiGuaranteeFFModeProcessOver(unsigned int advance, unsigned int rendered)
{
    int index;

    if (!kmi_work.nbuf_fixed) return;
    if (!advance) return;
    if (rendered) {
        if (kmi_work.finished_packet) {
            kmiFLWCTRLUnLockNBuf(kmi_work.finished_packet->nbuf);
            kmi_work.finished_packet->nbuf = ~0u;
        }
    } else {
        if (!kmi_work.rendering) {
            if (kmi_work.render_packet) {
                if (kmi_work.render_packet->locked_fb != ~0u) {
                    kmiFLWCTRLUnLockFB(kmi_work.render_packet->locked_fb);
                    kmi_work.render_packet->locked_fb = ~0u;
                }
                index = ((kmi_work.render_packet->render_fb + 1) & 1) + 2;
                kmiFLWCTRLUnLockFB(index);
                kmi_work.display_fb = ~0u;
                kmi_work.render_packet->render_fb = index;
                kmi_work.displaying = 0;
                kmiFLWCTRLStartRenderEntry(kmi_work.render_packet);
            }
        }
    }
}

int kmiFLWCTRLRotateReadyQueue(unsigned int advance)
{
    KMIPACKET *packet;
    unsigned int rendered;
    int imask;

    if ((packet = kmiFLWCTRLFindTopQueue()) == 0) return 0;
    rendered = 0;
    imask = _builtin_get_imask();
    _builtin_set_imask(15);
    do {
        if (kmiFLWCTRLCheckFinishPacket(packet)) {
            if (!(packet->phase & 1)) {
                switch (packet->phase) {
                case 2:
                    kmiFLWCTRLStartDMAEntry(packet);
                    break;
                case 4:
                    if ((!packet->wait_vsync || advance == 1) && !kmi_work.rendering) {
                        if (!kmiFLWCTRLStartRenderEntry(packet)) rendered = 1;
                    }
                    break;
                case 6:
                    if (!kmi_work.displaying && advance) kmiFLWCTRLStartDisplayEntry(packet);
                    break;
                }
            }
        }
        packet = packet->next;
    } while (packet);
    kmiGuaranteeFFModeProcessOver(advance, rendered);
    _builtin_set_imask(imask);
    return 0;
}
