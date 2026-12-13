/* @unit 0c194728-0c1947a0 @fill 00:0900:0900 @poolalign 32 */
typedef struct { unsigned short channel; short reserved; } SerialRequest;
typedef struct { unsigned short state; short reserved; int value; } SerialReply;
extern short tcp_disp_api_call(int command, SerialRequest *request, SerialReply *reply);
extern void network_vs_wait_v_sync(int count);
short network_serial_wait_channel_ready(unsigned short channel);

short network_serial_wait_channel_ready(unsigned short channel)
{
    SerialRequest request;
    SerialReply reply;
    short status;
    do {
        request.channel = channel;
        status = tcp_disp_api_call(0x4117, &request, &reply);
        if (status) return status;
        network_vs_wait_v_sync(1);
    } while (reply.state != 1);
    return 0;
}
