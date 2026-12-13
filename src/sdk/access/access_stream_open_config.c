/* @unit 0c1854a0-0c185548 @fill 00:00:0900 @poolalign 32 */
typedef struct {
    void *stream;
    int reserved;
} StreamLink;

extern int net_dns_get_ticket(int);
extern int net_dns_lookup(int, void *);
extern void net_dns_release_ticket(int);
#define stream_buffer (*(char *)0x0c8a2c40)
#define stream_link (*(StreamLink *)0x0c8a2c44)
#define stream_id (*(int *)0x0c8a2c4c)
#define stream_position (*(int * *)0x0c8a2c50)
extern int access_stream_mode;
#define stream_mode access_stream_mode
#define stream_width (*(int *)0x0c8a2c58)
#define stream_active_link (*(StreamLink * *)0x0c8a2c5c)

int *access_stream_open_and_configure(int stream)
{
    int handle = net_dns_get_ticket(stream);
    int status;
    StreamLink *link;
    do {
        status = net_dns_lookup(handle, &stream_buffer);
    } while (status == -2);
    if (status) {
        return 0;
    }
    net_dns_release_ticket(handle);
    stream_id = stream;
    *stream_position = 0;
    stream_mode = 2;
    stream_width = 4;
    (link = &stream_link)->stream = &stream_buffer;
    stream_link.reserved = 0;
    stream_active_link = link;
    return (int *)((unsigned int)&stream_mode - 8U);
}
