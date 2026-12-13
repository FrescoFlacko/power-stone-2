/* @unit 0c1a027c-0c1a0388 @fill 00 */

typedef struct Buffer {
    unsigned char *cursor;
    unsigned short count;
    unsigned char reserved[146];
    unsigned char data[2048];
} Buffer;
extern Buffer game_buffers[2];
void *memcpy(void *, const void *, unsigned int);
int net_buffer_acquire_reset(unsigned short index)
{
    if (index == 0 || index == 1) {
        Buffer *buffer = &game_buffers[index];
        game_buffers[index].cursor = buffer->data;
        buffer->count = 0;
        return (int)buffer;
    }
    return 0;
}
int net_buffer_get_length(Buffer *buffer)
{
    return (short)buffer->count;
}
void net_buffer_trim_length(Buffer **head, int size)
{
    if (head && *head) {
        int amount = (short)size;
        if (amount) {
            Buffer *buffer = *head;
            if (buffer->count >= amount) buffer->count = size;
        }
    }
}
int net_buffer_read_bytes(Buffer **head, unsigned char *destination, int size)
{
    int total = 0;
    Buffer *buffer;
    if (head == 0) return 0;
    while ((unsigned short)size != 0 && (buffer = *head) != 0) {
        int taken;
        taken = (unsigned short)size < buffer->count ? (unsigned short)size : buffer->count;
        if (destination) {
            if ((short)taken == 1) *destination = *buffer->cursor;
            else if ((short)taken > 1) memcpy(destination, buffer->cursor, (short)taken);
            destination += (short)taken;
        }
        total += taken;
        buffer->cursor += (short)taken;
        buffer->count -= taken;
        size -= taken;
        if (buffer->count == 0) size = 0;
    }
    return total;
}
