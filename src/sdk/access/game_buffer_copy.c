/* @unit 0c1a03b2-0c1a042c @fill 00 */
/* Shared packet-buffer copy helpers. The header occupies 152 bytes. */
typedef struct {
    unsigned char *cursor;
    unsigned short count;
    unsigned char reserved[146];
} CopyBuffer;
extern CopyBuffer game_copy_buffer;
void *memcpy(void *, const void *, unsigned int);
int net_buffer_create_from_copy(int source, unsigned short size)
{
    CopyBuffer *buffer;
    {
        unsigned char *data = (unsigned char *)&game_copy_buffer;
        buffer = (CopyBuffer *)data;
        data += sizeof(CopyBuffer);
        buffer->cursor = data;
        memcpy(data, (void *)source, size);
    }
    buffer->count = size;
    return (int)buffer;
}
int net_buffer_peek_bytes(CopyBuffer *buffer, int destination, unsigned short size)
{
    int count;
    int available;
    int requested;
    if (destination == 0) return 0;
    available = buffer->count;
    requested = size;
    if (available < requested) count = available;
    else count = requested;
    memcpy((void *)destination, buffer->cursor, (unsigned short)count);
    return count;
}
