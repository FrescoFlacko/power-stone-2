/* @unit 0c2ce660-0c2ce7d0 @fill 00 @shc 5.1r13 -extra=a=800 -noloop -speed */
typedef unsigned int U32;
typedef struct {
    unsigned int mode;
    unsigned int pixel_bytes;
    unsigned int pixel_format;
    unsigned int width, height, unused, flags;
} FrameSurface;
typedef struct {
    char pad[4];
    U32 flags;
    FrameSurface **surfaces;
    U32 surface_count;
    char pad2[20];
    void **vertex_desc;
    char pad3[16];
    U32 strip_descriptor;
} KmiConfig;
typedef struct {
    char pad[24];
    U32 pixel_format;
    char pad2[12];
    U32 extra_surfaces, interlaced;
    char pad3[4];
    U32 ordinary[5], list_flags, strip;
    char pad4[32];
    char dma[64], vertices[160], vertex_end[4];
} GraphicsState;
typedef struct { U32 first, second; } SurfaceFormatPair;
typedef union { U32 bytes[6]; SurfaceFormatPair pair[3]; } SurfaceFormats;
extern const SurfaceFormats kamui_surface_pixel_sizes;
#define km_surface_pixel_sizes kamui_surface_pixel_sizes
extern GraphicsState gd_callback_state;
extern int kamui_query_display_surface_metric(int, void *, void *);

int kmiInitVertexBufferDesc(KmiConfig *config)
{
    void **desc = config->vertex_desc;
    unsigned int dma;

    gd_callback_state.ordinary[3] = 0;
    gd_callback_state.ordinary[2] = 0;
    gd_callback_state.ordinary[1] = 0;
    gd_callback_state.ordinary[4] = 0;
    gd_callback_state.ordinary[0] = 0;
    gd_callback_state.strip = 0;
    desc[0] = gd_callback_state.vertices;
    desc[4] = gd_callback_state.vertices;
    dma = (U32)gd_callback_state.dma;
    desc[1] = (void *)(dma & ~31U);
    desc[2] = &gd_callback_state.ordinary[0];
    desc[3] = gd_callback_state.vertex_end;
    desc[6] = &config->strip_descriptor;
    return 0;
}

int kmiSetFBSurfaceDesc(KmiConfig *config)
{
    U32 formats[6];
    U32 i, count;
    FrameSurface *surface;
    *(SurfaceFormats *)formats = km_surface_pixel_sizes;
    if (config->flags & 2)
        count = 2;
    else
        count = config->surface_count;
    for (i = 0; i < count; i++) {
        surface = config->surfaces[i];
        surface->mode = 1;
        surface->pixel_format = gd_callback_state.pixel_format;
        surface->pixel_bytes = formats[gd_callback_state.pixel_format];
        surface->flags = 0;
        if (gd_callback_state.interlaced)
            surface->flags |= 1;
        kamui_query_display_surface_metric(7, 0, &surface->width);
        kamui_query_display_surface_metric(8, 0, &surface->height);
    }
    return 0;
}

int kmiCheckSysConfigSetting(KmiConfig *config)
{
    if ((config->flags & 2) || gd_callback_state.extra_surfaces != 0) {
        if (config->surface_count != 2 || (config->flags & 32))
            return 0xeeee;
    }
    return 0;
}
