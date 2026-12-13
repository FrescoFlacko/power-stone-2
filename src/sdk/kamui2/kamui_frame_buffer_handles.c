/* @unit 0c2c7900-0c2c7a58 @data 0c300084-0c30009c @fill 00 @poolalign 32 -extra=a=800 -noloop -speed */
typedef unsigned int Word;

typedef struct {
    Word status, bits_per_pixel, format, width, height;
    Word unused[2];
    void *address;
    Word reserved;
    void *alternate_address;
    Word occupied, width_in_blocks, reserved2;
} FrameBuffer;

struct display_state {
    int display_mode;
    unsigned int bpp;
    unsigned int pad1[26];
    unsigned int display_width;
    unsigned int display_height;
    unsigned int pad2[16];
    int alt_flag;
    int alt_height;
};

extern FrameBuffer km_frame_buffer_records[];
extern volatile struct display_state km_display_mode;
#define DISPLAY km_display_mode

void kmiInitFBControl(void)
{
    FrameBuffer *fb;

    fb = km_frame_buffer_records;
    do {
        fb->occupied = 0;
    } while (++fb < km_frame_buffer_records + 4);
}

FrameBuffer *kmyGetFrameBufferHandle(void *buffer)
{
    int found = 0;
    int bpp[6] = { 2, 2, 2, 2, 3, 4 };
    FrameBuffer *fb;
    int i;

    for (i = 0; i < 4; i++) {
        if (km_frame_buffer_records[i].occupied == 0) {
            found = 1;
            fb = &km_frame_buffer_records[i];
            break;
        }
    }
    if (!found)
        return 0;

    fb->occupied = 1;
    fb->address = buffer;
    fb->alternate_address = buffer;
    fb->status = 0;
    fb->bits_per_pixel = bpp[DISPLAY.bpp] * 8;
    fb->format = DISPLAY.bpp;
    fb->width = DISPLAY.display_width;
    fb->height = DISPLAY.display_height;
    fb->width_in_blocks = (DISPLAY.display_width * fb->bits_per_pixel) >> 6;
    return fb;
}

int kmyGetFrameBufferAddress(FrameBuffer *fb, register void **address)
{
    int i;
    int found = 0;

    if (address != 0) {
        for (i = 0; i < 4; i++) {
            if (&km_frame_buffer_records[i] == fb)
                found = 1;
        }
        if (found && fb->occupied)
            *address = fb->address;
        return 0;
    }
    return 0xeeee;
}
