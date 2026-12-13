/* @unit 0c19bd58-0c19c19c @fill 00 */

extern void *memcpy(void *, const void *, int);
extern int net_service_complete_callback(int index, int id, int done, int span);
extern void access_os_inc_vptr(void *desc, int at);
extern void access_os_vmemcpy(void *dst, void *src, unsigned short length);
extern int access_tcp_output(void *stream);
extern int access_mp_alloc(void *desc, int ring, int mode);
extern int access_mp_free(void *desc);

typedef struct {
    int ptr;
    char type;
    char pad[3];
    unsigned int buffered;
    unsigned int read_at;
    unsigned int write_at;
} RingDesc;

typedef struct {
    int ptr;
    char type;
} Desc;

typedef struct {
    char gap0[8];
    unsigned int field_08;
    char gap12[12];
    unsigned int field_18;
    char gap28[144];
    Desc ring;
    unsigned int buffered;
    unsigned int read_at;
    unsigned int write_at;
    Desc request;
    unsigned int size;
    unsigned int done;
    int gap208;
    int id;
    char gap216[3];
    signed char flags;
    char gap220[28];
    int base;
    int end;
    char gap256[58];
    unsigned short state;
    char gap316[56];
} Stream;

extern Stream *channel_data_0c8a73c0;
extern unsigned short access_tcp_window_size;
#define STREAM_INDEX(s) ((s) - channel_data_0c8a73c0)

int stream_flush_pending_requests(Stream *stream)
{
    while (stream->request.type != 0) {
        stream->request.type = 0;
        net_service_complete_callback(STREAM_INDEX(stream), stream->id, 0, stream->end - stream->base);
    }
    return 0;
}

int stream_submit_ring_read_request(Stream *stream, Desc *buf, int size, int id)
{
    Desc ring;
    Desc dst;
    unsigned int len;

    if (stream->request.type)
        goto invalid;
    if (stream->flags & 0x40)
        goto invalid;
    stream->id = id;
    memcpy(&stream->request, buf, 8);
    stream->size = size;
    stream->done = 0;
    if (stream->buffered == 0) {
        switch (stream->state) {
        case 5: case 7: case 10: case 0: case 8:
            stream->request.type = 0;
            net_service_complete_callback(STREAM_INDEX(stream), stream->id, 0, stream->end - stream->base);
            while (stream->request.type) {
                stream->request.type = 0;
                net_service_complete_callback(STREAM_INDEX(stream), stream->id, 0, stream->end - stream->base);
            }
            break;
        }
        return 0;
    }
    do {
        len = (unsigned)stream->buffered > (unsigned)stream->size ? stream->size : stream->buffered;
        stream->done = len;
        memcpy(&ring, &stream->ring, 8);
        access_os_inc_vptr(&ring, stream->read_at);
        memcpy(&dst, &stream->request, 8);
        if (stream->read_at + len > access_tcp_window_size) {
            unsigned short part = access_tcp_window_size - stream->read_at;
            access_os_vmemcpy(&dst, &ring, part);
            access_os_inc_vptr(&dst, part);
            len -= part;
            stream->buffered -= part;
            stream->read_at = 0;
            memcpy(&ring, &stream->ring, 8);
        }
        access_os_vmemcpy(&dst, &ring, len);
        stream->buffered -= len;
        stream->read_at += len;
        if ((unsigned)stream->read_at >= access_tcp_window_size)
            stream->read_at -= access_tcp_window_size;
        stream->request.type = 0;
        net_service_complete_callback(STREAM_INDEX(stream), stream->id, stream->done,
                     (int)(stream->end - stream->base) + (int)stream->done);
    } while (stream->request.type != 0 && stream->buffered > 0);
    access_tcp_output(stream);
    if (stream->request.type) {
        switch (stream->state) {
        case 5: case 7: case 10: case 0: case 8:
            net_service_complete_callback(STREAM_INDEX(stream), stream->id, 0, stream->end - stream->base);
            break;
        }
    }
    return 0;
invalid:
    return -1;
}

int stream_queue_deferred_request(Stream *stream, Desc *buf, int size, int id)
{
    if (stream->request.type != 0)
        return -1;
    stream->id = id;
    memcpy(&stream->request, buf, 8);
    stream->size = size;
    stream->done = 0;
    return 0;
}

int stream_ring_free_capacity_for_flags(Stream *stream)
{
    if (stream->flags & 128)
        return access_tcp_window_size;
    else
        return access_tcp_window_size - stream->field_08;
}

int stream_ring_available_space(Stream *stream)
{
    return access_tcp_window_size - stream->buffered;
}

int stream_get_total_queued_bytes(Stream *stream)
{
    if (stream->flags & 128)
        return stream->field_18;
    return stream->field_08 + stream->field_18;
}

int stream_get_buffered_bytes(Stream *stream)
{
    return stream->buffered;
}

int stream_get_ring_capacity(void)
{
    return access_tcp_window_size;
}

int stream_ring_desc_alloc(RingDesc *desc)
{
    if (desc->type != 0)
        return -1;
    if (access_mp_alloc(desc, access_tcp_window_size, 1) != 0)
        return -1;
    desc->buffered = desc->read_at = desc->write_at = 0;
    return 0;
}

int stream_alloc_ring_buffer(Stream *stream)
{
    if (stream->ring.type != 0)
        return -1;
    if (access_mp_alloc(&stream->ring, access_tcp_window_size, 1) != 0)
        return -1;
    stream->buffered = stream->read_at = stream->write_at = 0;
    return 0;
}

int stream_ring_desc_free(Desc *desc)
{
    if (desc->type == 0)
        return -1;
    access_mp_free(desc);
    desc->type = 0;
    return 0;
}

int stream_free_ring_buffer(Stream *stream)
{
    if (stream->ring.type == 0)
        return -1;
    access_mp_free(&stream->ring);
    stream->ring.type = 0;
    return 0;
}
