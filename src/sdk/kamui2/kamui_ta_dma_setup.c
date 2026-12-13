/* @unit 0c2e2080-0c2e20c8 @fill EE @poolalign 32 */
typedef struct TADMA {
    unsigned int reserved;
    unsigned int control;
    unsigned int count;
    unsigned int source;
    unsigned int destination;
    unsigned int region;
    unsigned int reserved18;
    unsigned short mode;
    unsigned short status;
    unsigned int reserved20[4];
    unsigned int next;
} TADMA;

int kmySetTADMA(int a4, int a5, int a6, int a7, int a8, int a9) {
    register TADMA *dma;
    (dma = (TADMA *)a4)->next = a5;
    dma->destination = a6;
    dma->region = 0x10000000;
    dma->source = a7;
    dma->count = a8;
    dma->control = 9;
    dma->mode = 0x8000 | ((short) a9);
    dma->status = 0;
    return 0;
}
