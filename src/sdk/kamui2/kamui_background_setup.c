/* @unit 0c2ca5c0-0c2ca620 @fill 00 @poolalign 32 */
typedef struct {
    int pad, size, count;
} Background;
extern Background kamui_background;
extern int kmyGetBGPlaneBase(int, void **);
extern int kamui_copy_to_vram(void *, int *, int);
extern int kmySetSkipCount(int, int);

/* manual: query the plane buffer and retain its setup state across both calls. */
int kmySetBGPlane(int handle)
{
    void *base;
    Background *background = &kamui_background;
    kmyGetBGPlaneBase(handle, &base);
    kamui_copy_to_vram(base, &background->count, background->size);
    return kmySetSkipCount(handle, background->count);
}
