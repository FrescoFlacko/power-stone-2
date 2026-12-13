/* @unit 0c197e54-0c197eb4 @fill 00 */
typedef struct {
    short command;
    int packet;
    short count;
    int buffer;
    short flags;
    int output;
} Request;
int net_packet_copy_to_buffer(int, int, int);
int net_packet_copy_to_callback(int (*callback)(int, Request *), short command, int packet,
                 int count, int buffer, short flags)
{
    Request request;
    request.command = command;
    request.packet = packet;
    request.count = count;
    request.buffer = buffer;
    request.flags = flags;
    if (callback(0, &request) == 0) {
        if (request.count >= (short)count) request.count = count;
        net_packet_copy_to_buffer(request.output, packet, request.count);
        callback(1, &request);
    }
}
