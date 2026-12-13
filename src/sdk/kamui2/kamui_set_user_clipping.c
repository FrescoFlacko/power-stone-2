/* @unit 0c2b7180-0c2b735c @fill 00 @poolalign 32 -extra=a=800 -noloop -speed */
typedef unsigned long KMDWORD;
typedef int KMSTATUS;

typedef struct { KMDWORD pListBase[5]; } KMVERTEXBUFFERPOINTER;
typedef struct { KMVERTEXBUFFERPOINTER *pCurrentBank; } KMVERTEXBUFFDESC;
typedef struct { KMDWORD w[8]; } KMPACKET32;
typedef struct { KMDWORD w[16]; } KMPACKET64;
typedef struct { KMDWORD x, y, w, h; } KMRECT;

extern const KMPACKET32 kamui_user_clip_packet_template;
extern const KMPACKET32 kamui_user_clip_command_template;
extern const KMPACKET64 kamui_user_clip_padding_template;
extern void kamui_mem_copy(void *dst, const void *src, KMDWORD size);
extern void _builtin_prefetch(void *);

#define QACR0 (*(KMDWORD *)0xff000038)
#define QACR1 (*(KMDWORD *)0xff00003c)


int kmSetUserClipping(KMVERTEXBUFFDESC *pBufferDesc, unsigned long mode, unsigned long list, KMRECT *pClip)
{
    KMPACKET32 clip, command;
    KMPACKET64 padding;
    KMDWORD *queue;
    KMPACKET32 *pCommand;
    int i;

    clip = kamui_user_clip_packet_template;
    pCommand = &command;
    command = kamui_user_clip_command_template;
    padding = kamui_user_clip_padding_template;
    {
        KMDWORD *pCtrl = pCommand->w;
        KMDWORD g = 0x00800000;
        if (list & 1) {
            mode <<= 16;
            mode |= g;
            mode |= 0x81000040;
            *pCtrl = mode;
        } else {
            mode <<= 16;
            mode |= g;
            mode |= 0xa0000000;
            *pCtrl = mode;
        }
    }
    queue = (KMDWORD *)(((*(KMDWORD **)pBufferDesc)[list] & 0x03ffffff) | 0xe0000000);
    QACR0 = QACR1 = pBufferDesc->pCurrentBank->pListBase[list] >> 24;
    kamui_mem_copy(queue, pCommand, 32);
    _builtin_prefetch(queue);
    (*(KMDWORD **)pBufferDesc)[list] += 32;

    i = 2;
    do {
        queue = (KMDWORD *)(((*(KMDWORD **)pBufferDesc)[list] & 0x03ffffff) | 0xe0000000);
        QACR0 = QACR1 = pBufferDesc->pCurrentBank->pListBase[list] >> 24;
        kamui_mem_copy(queue, &padding, 64);
        _builtin_prefetch(queue);
        _builtin_prefetch(queue + 8);
        (*(KMDWORD **)pBufferDesc)[list] += 64;
    } while (--i);

    clip.w[4] = pClip->x;
    clip.w[5] = pClip->y;
    clip.w[6] = pClip->w;
    clip.w[7] = pClip->h;
    queue = (KMDWORD *)(((*(KMDWORD **)pBufferDesc)[list] & 0x03ffffff) | 0xe0000000);
    QACR0 = QACR1 = pBufferDesc->pCurrentBank->pListBase[list] >> 24;
    kamui_mem_copy(queue, &clip, 32);
    _builtin_prefetch(queue);
    (*(KMDWORD **)pBufferDesc)[list] += 32;
    return 0;
}
