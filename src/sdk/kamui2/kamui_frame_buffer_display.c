/* @unit 0c2c7a60-0c2c7bf4 @data 0c30009c-0c3000b4 @fill 00:0009 -extra=a=800 -noloop -speed */

typedef unsigned int U32;
typedef struct { U32 mode; } KmDisplayMode;
extern volatile KmDisplayMode km_display_mode;
extern volatile U32 km_display_sync_enabled;
extern volatile U32 km_display_buffer_offset_a, km_display_buffer_offset_b;
extern int kmiWriteRegister(U32, U32);
int kamui_query_display_surface_metric(int, int, void *);

typedef struct { unsigned int status, bits_per_pixel, format, width, height; unsigned int unused[2]; unsigned int address; unsigned int reserved; unsigned int alternate_address; unsigned int occupied, width_in_blocks, reserved2; } FrameBuffer;

extern FrameBuffer km_frame_buffer_records[];


int kmyReleaseFrameBufferHandle(FrameBuffer *handle)
{
    int found = 0;
    if (handle) {
        FrameBuffer *fb = handle;
        int i;
        for (i = 0; i < 4; i++) {
            if (&km_frame_buffer_records[i] == fb) found = 1;
        }
        if (found && fb->occupied) fb->occupied = 0U;
    }
    return 0;
}

int kmySetDisplayFrameBuffer(FrameBuffer *first, FrameBuffer *second)
{
    register U32 a, b;
    U32 flag = 1;

    if (((km_display_mode.mode & flag) != 1 && (km_display_mode.mode & 44) == 32 && flag) ||
        km_display_sync_enabled == 1) {
        if (first) {
            a = first->address;
        } else {
            return 0xeeee;
        }
        if (second) {
            b = second->address;
        } else {
            return 0xeeee;
        }
        if (km_display_sync_enabled == 1) {
            kmiWriteRegister(96, a);
            kmiWriteRegister(100, b);
        }
    } else {
        if (first) {
            a = *(long *)&first->address + *(volatile unsigned long *)&km_display_buffer_offset_a;
            b = *(int *)&first->address + *(volatile unsigned long *)&km_display_buffer_offset_b;
        } else if (second) {
            a = *(long *)&second->address + *(volatile unsigned long *)&km_display_buffer_offset_a;
            b = *(int *)&second->address + *(volatile unsigned long *)&km_display_buffer_offset_b;
        } else {
            return 0xeeee;
        }
    }
    kmiWriteRegister(80, a);
    kmiWriteRegister(84, b);
    return 0;
}

int kmyGetFrameBufferSize(int mode)
{
    int bpp[6] = { 2, 2, 2, 2, 3, 4 };
    int factor, width, height, size;

    factor = bpp[mode];
    kamui_query_display_surface_metric(7, 0, &width);
    kamui_query_display_surface_metric(8, 0, &height);
    size = factor * width * height;
    return size;
}
