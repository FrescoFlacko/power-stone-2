/* @unit 0c2b7c00-0c2b7cb8 @fill 00 -extra=a=800 */
typedef struct TexSurface {
    unsigned int head[2];
    unsigned int flags;
    int width;
    int height;
    unsigned int byte_count;
    unsigned int type;
    unsigned int addr;
    unsigned int pad20[2];
    int bound;
    int loaded;
    unsigned int tsp;
    unsigned int tcw;
    int link;
} TexSurface;

int kmtex_CheckTextureFormat(TexSurface *, int, int, int);
int kmtex_ConfirmSmallVQ(TexSurface *);
int kmyAllocateSmallVQArea(int, int, unsigned int *);
int kmyAllocateArea(int, int, unsigned int *);
int kamui_dispatch_event_callback(int);

int kamui_create_texture_surface(TexSurface *s, int width, int height, int format)
{
    int error;
    int pool_enabled;
    int allocation;
    goto validate_format;
validate_format:
    error = kmtex_CheckTextureFormat(s, width, height, format);
    if (error != 0)
        return error;
    pool_enabled = *(int *)0xC8BF108;
    if ((unsigned short)s->head[0] == 3) {
        if (pool_enabled != 0)
            allocation = kmyAllocateSmallVQArea(1, kmtex_ConfirmSmallVQ(s), &s->addr);
        else
            allocation = kmyAllocateSmallVQArea(0, kmtex_ConfirmSmallVQ(s), &s->addr);
    } else {
        if (pool_enabled != 0)
            allocation = kmyAllocateArea(1, s->byte_count, &s->addr);
        else
            allocation = kmyAllocateArea(0, s->byte_count, &s->addr);
    }
    if (allocation == 3)
        kamui_dispatch_event_callback(3);

    return allocation;
}
