/* @unit 0c187eb0-0c1881c0 @fill 00:0009 -align16 */
#include "ps2_types.h"

typedef struct {
    u32 type;
    u32 field_04;
    u32 field_08;
    int size;
    u32 field_10;
    u32 bytes;
    u32 attribute;
    u32 address;
} TextureUpload;

extern int _builtin_get_imask(void);
extern int kmtex_GetTextureLevel(int, int);
extern void kamui_mem_copy(u32, const void *, u32);
extern int kamui_is_async_copy_enabled(void);
extern int kamui_get_interrupt_level(void);
extern int kmyGetDMAHANDLE(int);
extern void kmySetTextureDMA(int, u32, const void *, u32);
extern void kamui_set_dma_callback(int, void (*)(int));
extern int kmyRequestDMA(int);
extern int kmyQueryFinishDMA(int);
extern u32 texture_split_second_stride[];
extern u32 texture_split_first_stride[];
extern u32 texture_mip_level_size[];
extern u32 texture_split_second_size[];
extern u32 texture_split_first_size[];
extern int texture_upload_copy_override;
extern void (*texture_upload_aligned_copy)(const void *, u32, u32, int);
extern void (*texture_upload_unaligned_copy)(const void *, u32, u32);
extern int kamui_word_0c8d0cb4;

void texture_upload_split_mip(unsigned int, const u8 *, int, unsigned int);
int texture_upload_dma_or_sq(unsigned int, const void *, unsigned int, void (*)(int));

int texture_upload_dispatch(TextureUpload *upload, const void *source)
{
    int level;
    if ((unsigned short)upload->type == 3) {
        texture_upload_split_mip(upload->address, source, upload->size, upload->attribute);
    } else if (!(upload->attribute & 0x04000000) && (upload->attribute & 0x80000000) &&
               !(upload->attribute & 0x40000000) && !(upload->attribute & 0x8000)) {
        level = kmtex_GetTextureLevel(upload->size, upload->size);
        texture_upload_dma_or_sq(upload->address + 4, source, texture_mip_level_size[level] + 4, 0);
    } else {
        texture_upload_dma_or_sq(upload->address, source, upload->bytes, 0);
    }
    return 0;
}

void texture_upload_split_mip(unsigned int destination, const u8 *source, int size,
                              unsigned int attribute)
{
    u32 d = destination;
    int level = kmtex_GetTextureLevel(size, size);
    u32 first, second;
    if (attribute & 0x80000000) {
        first = texture_split_first_stride[level];
        second = texture_split_first_size[level] + 10;
    } else {
        first = texture_split_second_stride[level];
        second = texture_split_second_size[level];
    }
    texture_upload_dma_or_sq(d, source, first, 0);
    source += first;
    d = d + 0x800;
    texture_upload_dma_or_sq(d, source, second, 0);
}

int texture_upload_dma_or_sq(unsigned int destination, const void *source, unsigned int bytes,
                             void (*callback)(int))
{
    u32 aligned;
    int handle;
    int mask;
    if (!bytes)
        return 0xeeee;
    mask = _builtin_get_imask();
    if (texture_upload_copy_override == 1) {
        if (!(destination & 31) && !((u32)source & 31) && !mask)
            texture_upload_aligned_copy(source, (u32)((u8 *)0xa4000000 + destination), bytes & ~31U,
                                        0);
        else
            texture_upload_unaligned_copy(source, (u32)((u8 *)0xa4000000 + destination),
                                          bytes & ~31U);
        return 0;
    }
    if (!(destination & 31) && !((u32)source & 31) && !mask && kamui_is_async_copy_enabled()) {
        aligned = bytes & ~31U;
        if (aligned) {
            if (!kamui_get_interrupt_level()) {
                while ((handle = kmyGetDMAHANDLE(1)) == 0) {
                }
            } else {
                if ((handle = kmyGetDMAHANDLE(1)) == 0) {
                    kamui_mem_copy((u32)((u8 *)0xa4000000 + destination), source, bytes);
                    if (callback)
                        callback(0);
                    return 0;
                }
            }
            kmySetTextureDMA(handle, destination, source, bytes & ~31U);
            if (callback)
                kamui_set_dma_callback(handle, callback);
            handle = kmyRequestDMA(handle);
            kamui_word_0c8d0cb4 = handle;
        }
        if (bytes & 31)
            kamui_mem_copy(destination + aligned + 0xa4000000, (const u8 *)source + aligned,
                           bytes & 31);
        if (!callback && !kamui_get_interrupt_level() && !kamui_is_async_copy_enabled())
            while (kmyQueryFinishDMA(handle) != 0x101) {
            }
    } else {
        kamui_mem_copy((u32)((u8 *)0xa4000000 + destination), source, bytes);
        if (callback)
            callback(0);
    }
    return 0;
}
