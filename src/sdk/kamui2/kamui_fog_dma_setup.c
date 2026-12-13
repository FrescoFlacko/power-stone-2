/* @unit 0c2e1ec0-0c2e1f08 @fill EE @poolalign 32 */

typedef struct {
    unsigned int link;
    unsigned int active;
    unsigned int type;
    unsigned int size;
    unsigned int source;
    unsigned int destination;
    unsigned int auxiliary;
    unsigned short control;
    unsigned short channel;
    unsigned int remaining[4];
    unsigned int complete;
} FogDma;

void kmiSetFogDMA(FogDma *dma, unsigned int offset,
                  unsigned int source, unsigned int size)
{
    FogDma *descriptor = dma;
    dma = 0;
    descriptor->complete = (unsigned int)dma;
    descriptor->source = source;
    descriptor->destination = (offset & 0x1e0) + 0x5f8200;
    descriptor->size = size;
    descriptor->type = 7;
    descriptor->active = 1;
    descriptor->control = 0x4000;
    descriptor->channel = (unsigned short)(unsigned int)dma;
}
