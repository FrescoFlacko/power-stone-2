/* @unit 0c193b80-0c193c48 @fill 00 */
/* Small command wrappers. Each one builds a stack record and calls the same request. */
extern int tcp_disp_api_call(int command, void *request, void *response);

void request_blank_buffer(void)
{
    int buffer[5];
    tcp_disp_api_call(0x4101, buffer, buffer);
}

int request_pair_then_retry(int first, int second)
{
    struct {
        short head;
        short unused2;
        short zero4;
        short unused6;
        int arg0;
        int arg1;
        int zero16;
    } req;
    int result;
    req.zero4 = 0;
    req.arg0 = first;
    req.arg1 = second;
    req.zero16 = 0;
    result = tcp_disp_api_call(0x4105, &req.zero4, &req.zero4);
    if ((short)result != 0) {
        req.head = 0;
        tcp_disp_api_call(0x4106, &req, &req);
        result = tcp_disp_api_call(0x4105, &req.zero4, &req.zero4);
    }
    return result;
}

void request_zero_clear(void)
{
    short slot;
    slot = 0;
    tcp_disp_api_call(0x4106, &slot, &slot);
}

void request_value_and_ten(int value)
{
    struct { int zero; int value; short ten; } request;
    request.zero = 0;
    request.value = value;
    request.ten = 10;
    tcp_disp_api_call(0x4130, &request, &request);
}

void request_value_after_zero(int argument)
{
    struct { int zero; int value; } command;
    command.zero = 0;
    command.value = argument;
    tcp_disp_api_call(0x4131, &command, &command);
}
