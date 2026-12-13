/* @unit 0c19afb0-0c19b0e8 @fill 00 */
typedef struct {
    unsigned int address;
    unsigned char type;
    char pad5[3];
} StreamDescriptor;
typedef struct {
    int address;
    unsigned char type;
    char pad5[3];
    short length, used;
    int id;
} Block;
typedef struct {
    StreamDescriptor ring;
    unsigned int count;
    int field_c;
    unsigned int write_at;
    char metadata[4];
    int total;
    char pad1c[180];
    int context;
    char padd4[7];
    union {
        signed char byte;
        struct { unsigned char ready : 1; unsigned char other : 7; } bits;
    } flags;
} Queue;
extern int stream_get_total_queued_bytes(Queue *);
extern void access_os_set_vptr_local(StreamDescriptor *, Block *);
extern void access_os_inc_vptr(StreamDescriptor *, int);
extern void access_os_vmemcpy(StreamDescriptor *, StreamDescriptor *, int);
extern void *memcpy(void *, const void *, unsigned int);

int stream_queue_install_header(const void *header, Queue *queue, int context)
{
    if (queue->flags.bits.ready == 1) {
        if (stream_get_total_queued_bytes(queue) != 0)
            return -1;
    }
    queue->context = context;
    memcpy(queue->metadata, header, 152);
    queue->flags.bits.ready = 0;
    return 0;
}

int stream_queue_append_block(const int *address, short length, Queue *queue, int id)
{
    Block block;
    StreamDescriptor source, ring;
    source.type = 1;
    ring.type = 1;
    if (!queue->flags.bits.ready && stream_get_total_queued_bytes(queue) != 0)
        return -1;
    if (queue->count > 8)
        return -1;
    block.address = *address;
    block.type = 3;
    block.length = length;
    block.used = 0;
    block.id = id;
    access_os_set_vptr_local(&source, &block);
    memcpy(&ring, queue, 8);
    if (queue->write_at)
        access_os_inc_vptr(&ring, queue->write_at * 16);
    access_os_vmemcpy(&ring, &source, 16);
    queue->total += length;
    ++queue->count;
    if (queue->write_at < 8)
        ++queue->write_at;
    else
        queue->write_at = 0;
    queue->flags.bits.ready = 1;
    return 0;
}
