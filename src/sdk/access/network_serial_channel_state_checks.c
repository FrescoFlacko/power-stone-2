/* @unit 0c194660-0c194728 @fill 00:0900:0900 -extra=a=800 */
typedef struct { unsigned short channel; short reserved; } SerialRequest;
typedef struct { unsigned short state; short reserved; int value; } SerialReply;
extern short tcp_disp_api_call(int command, SerialRequest *request, SerialReply *reply);
extern void network_vs_wait_v_sync(int count);
short network_serial_wait_channel_state_four(unsigned short channel);

short network_serial_wait_channel_state_four(unsigned short channel)
{
    SerialRequest request;
    SerialReply reply;
    short status;
    do {
        request.channel = channel;
        status = tcp_disp_api_call(0x4117, &request, &reply);
        if (status) return status;
        network_vs_wait_v_sync(1);
    } while (reply.state != 4);
    return 0;
}

short network_serial_classify_channel_state(unsigned short channel)
{
    SerialRequest request;
    SerialReply reply;
    short result;
    request.channel = channel;
    result = tcp_disp_api_call(0x4117, &request, &reply);

    if ((short)result != 0)
        return result;
    if (reply.state == 4)
        return 1;
    if (reply.state == 5 || reply.state == 7 || reply.state == 8 || reply.state == 10)
        return -1;
    return 0;
}
