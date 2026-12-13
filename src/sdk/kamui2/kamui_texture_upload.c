/* @unit 0c2b7da0-0c2b7ef0 @fill 00 @shc 5.1r13 -extra=a=800 */
typedef unsigned int U32;

typedef struct {
    U32 type;
    U32 width;
    U32 height;
    /* This word is passed in both signed and unsigned form to the level query. */
    union { int signed_size; unsigned int unsigned_size; } texture_size;
    U32 surface_size;
    U32 copy_size;
    U32 flags;
    unsigned char *pixels;
} TextureSurface;

extern const U32 texture_mip_level_size[], texture_split_first_stride[], texture_split_first_size[];
extern const U32 texture_split_second_stride[], texture_split_second_size[];
#define LEVEL_SIZE texture_mip_level_size
#define SPLIT_FIRST_STRIDE texture_split_first_stride
#define SPLIT_FIRST_SIZE texture_split_first_size
#define SPLIT_SECOND_STRIDE texture_split_second_stride
#define SPLIT_SECOND_SIZE texture_split_second_size

extern int kmtex_GetTextureLevel(int width, int height);
extern int kmyCopyToTexture(const void *source, void *destination, U32 size, int mode);
void kamui_copy_split_texture(const unsigned char *, unsigned char *, int, unsigned int);

int kmLoadTexture(const TextureSurface *surface, unsigned char *destination)
{
    int level;
    U32 flags;

    if ((unsigned short)surface->type == 3) {
        kamui_copy_split_texture(surface->pixels, destination, surface->texture_size.signed_size, surface->flags);
    } else {
        flags = surface->flags;
        if (!(flags & 0x04000000) && (flags & 0x80000000) &&
              !(flags & 0x40000000) && !(flags & 0x8000)) {
            level = kmtex_GetTextureLevel(surface->texture_size.signed_size, surface->texture_size.unsigned_size);
            kmyCopyToTexture(surface->pixels + 4, destination, LEVEL_SIZE[level] + 4, 0);
        } else {
            kmyCopyToTexture(surface->pixels, destination, surface->copy_size, 0);
        }
    }
    return 0;
}

void kamui_copy_split_texture(register const unsigned char *source, register unsigned char *destination, int width, unsigned int flags)
{
    register U32 first_size;
    U32 second_size;
    int level;

    level = kmtex_GetTextureLevel(width, width);
    if (flags & 0x80000000) {
        first_size = SPLIT_FIRST_STRIDE[level];
        second_size = SPLIT_FIRST_SIZE[level] + 10;
    } else {
        first_size = SPLIT_SECOND_STRIDE[level];
        second_size = SPLIT_SECOND_SIZE[level];
    }
    kmyCopyToTexture(source, destination, first_size, 0);
    source += 0x800;
    destination += first_size;
    kmyCopyToTexture(source, destination, second_size, 0);
}
