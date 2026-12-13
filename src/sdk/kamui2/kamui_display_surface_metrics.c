/* @unit 0c2e1680-0c2e1860 @data 0c300e0c-0c300e24 @fill 00 @poolalign 32 -extra=a=800 -noloop -speed */
typedef struct {
    int surface_type;
    int bit_depth;
    int pixel_format;
    int width;
    int height;
    int reserved[6];
    int stride_bytes;
} SurfaceInfo;

struct display_state {
    int display_mode;
    unsigned int bpp;
    unsigned int pad1[26];
    int display_width;
    int display_height;
    unsigned int pad2[16];
    int alt_flag;
    int alt_height;
};

extern volatile struct display_state km_display_mode;
#define DISPLAY km_display_mode

#define KM_VGA 1
#define KMI_HEIGHT_480 0x20
#define KMI_FIELD_MODES 0x2c
#define KMI_FLICKER_FREE ((DISPLAY.display_mode & KM_VGA) == KM_VGA ? 0 : (DISPLAY.display_mode & KMI_FIELD_MODES) == KMI_HEIGHT_480 ? 1 : 0)

extern int kamui_get_display_mode_scale_factors(unsigned int mode, int *width_scale, int *height_scale, SurfaceInfo *info);

int kamui_query_display_surface_metric(unsigned int query, SurfaceInfo *info, int *out)
{
    int width_scale;
    int height_scale;
    int pixel_bits[6] = { 16, 16, 16, 16, 24, 32 };

    switch (query) {
    case 7:
        if (info) {
            SurfaceInfo *surface = info;
            *out = surface->width;
        } else {
            *out = DISPLAY.display_width;
        }
        break;
    case 8:
        if (info) {
            SurfaceInfo *surface = info;
            *out = surface->height;
        } else if (DISPLAY.alt_flag == 0) {
            if (KMI_FLICKER_FREE) {
                *out = DISPLAY.display_height / 2;
            } else {
                *out = DISPLAY.display_height;
            }
        } else {
            *out = DISPLAY.alt_height;
        }
        break;
    case 9:
        if (info) {
            SurfaceInfo *surface = info;
            *out = surface->pixel_format;
        } else {
            *out = DISPLAY.bpp;
        }
        break;
    case 10:
        if (info) {
            SurfaceInfo *surface = info;
            *out = surface->bit_depth;
        } else {
            *out = pixel_bits[DISPLAY.bpp];
        }
        break;
    case 11:
        if (info) {
            SurfaceInfo *surface = info;
            *out = surface->stride_bytes * 8;
        } else {
            *out = DISPLAY.display_width * (pixel_bits[DISPLAY.bpp] / 8);
        }
        break;
    case 0:
        *out = DISPLAY.display_width;
        break;
    case 1:
        *out = DISPLAY.display_height;
        break;
    case 2:
        *out = DISPLAY.bpp;
        break;
    case 3:
        *out = pixel_bits[DISPLAY.bpp];
        break;
    case 4:
        kamui_get_display_mode_scale_factors(DISPLAY.display_mode, out, 0, info);
        break;
    case 5:
        kamui_get_display_mode_scale_factors(DISPLAY.display_mode, 0, out, info);
        break;
    case 6:
        kamui_get_display_mode_scale_factors(DISPLAY.display_mode, &width_scale, &height_scale, info);
        *out = width_scale * height_scale;
        break;
    }
    return 0;
}
