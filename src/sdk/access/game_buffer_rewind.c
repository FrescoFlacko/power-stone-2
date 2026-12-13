/* @unit 0c1a0388-0c1a03b2 @fill 00 */

typedef struct BufferHeader {
    unsigned char *cursor;
    unsigned short count;
    unsigned short reserved;
} BufferHeader;

void *net_buffer_prepend_space(BufferHeader *buffer, int size)
{
    if (buffer) {
        if ((int)(buffer->cursor - (unsigned char *)(buffer + 1)) >= (short)size) {
            buffer->cursor -= (short)size;
            buffer->count += size;
            return buffer;
        }
    }
    return 0;
}
