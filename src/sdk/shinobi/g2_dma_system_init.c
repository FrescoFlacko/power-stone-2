/* @unit 0c2bbaac-0c2bbc84 @fill 00 */
/* G2 bus: allocate and clear the G2 work block, reset the four DMA channels, open the protection window and hook the channel end interrupts. */
typedef unsigned int U32;
typedef unsigned char U8;
typedef enum { SYE_G2_ERR_NOTHING = 0 } SYE_G2_ERR;
typedef struct {
    int id;
    int state[5];
    int mode;
    int count[2];
    U32 handler;
    int status[3];
} G2Channel;
typedef struct {
    U32 registers;
    G2Channel channel[4];
    int enabled;
    int suspended;
    int pending[4];
    int done[4];
    int error[4];
    int total[2];
} G2Work;
extern G2Work *g2_work;
extern const char *g2_version_string;
extern U8 g2_work_area[];
extern unsigned int strlen(const char *);
extern void *memset(void *, int, unsigned int);
extern int syG2DmaReset(G2Channel *);
extern int syG2DmaSetProtect(U32, U32);
extern void syG2DmaEndIntrruptHandler(void *);
extern U32 syChainAddHandler(short, void (*)(void *), U32, void *);

/* G2 bus: allocate and clear the G2 work block, reset the four DMA channels, open the protection window and hook the channel end interrupts. */
U32 syG2SysInit(void)
{
    int i;
    unsigned int version_length = strlen(g2_version_string);
    (void)version_length;
    {
        const U32 work_alignment = 32;
        g2_work = (G2Work *)(((U32)g2_work_area + work_alignment - 1) & ~(work_alignment - 1));
    }
    memset(g2_work, 255, sizeof(G2Work));
    g2_work->registers = 0xa05f7800;
    g2_work->enabled = 1;
    g2_work->suspended = 0;
    for (i = 0; i < 4; i++) {
        g2_work->channel[i].id = i;
        g2_work->channel[i].status[0] = 0;
        g2_work->channel[i].status[1] = 0;
        g2_work->channel[i].status[2] = 0;
        g2_work->channel[i].state[0] = 0;
        g2_work->channel[i].state[1] = 0;
        g2_work->channel[i].state[2] = 0;
        g2_work->channel[i].state[3] = 0;
        g2_work->channel[i].state[4] = 0;
        g2_work->channel[i].mode = 3;
        g2_work->channel[i].count[0] = 0;
        g2_work->channel[i].count[1] = 0;
        syG2DmaReset(&g2_work->channel[i]);
        g2_work->pending[i] = 0;
        g2_work->error[i] = 0;
        g2_work->done[i] = 0;
    }
    g2_work->total[0] = 0;
    g2_work->total[1] = 0;
    syG2DmaSetProtect(0x0c000000, 0x0cffffff);
    g2_work->enabled = 1;
    g2_work->channel[0].handler = syChainAddHandler(0xa60, syG2DmaEndIntrruptHandler, 96, &g2_work->channel[0]);
    g2_work->channel[1].handler = syChainAddHandler(0xa80, syG2DmaEndIntrruptHandler, 96, &g2_work->channel[1]);
    g2_work->channel[2].handler = syChainAddHandler(0xaa0, syG2DmaEndIntrruptHandler, 96, &g2_work->channel[2]);
    g2_work->channel[3].handler = syChainAddHandler(0xac0, syG2DmaEndIntrruptHandler, 96, &g2_work->channel[3]);
    *(int *)0x0c8d3b84 = 0;
    return 0;
}
