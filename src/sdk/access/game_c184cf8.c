/* @unit 0c184cf8-0c184ddc @fill 00 */
int tcp_disp_api_call(int,void *,void *);
int tcp_api_open_channel(int a,int b,int c)
{
    struct { int a; short b,c; unsigned char d,e,f,g; short h; int i,j; } request;
    request.a=a; request.b=b; request.c=c;
    request.e=0; request.f=0; request.g=0;
    request.h=0; request.i=0; request.j=0;
    return tcp_disp_api_call(0x4110,&request,0);
}
int tcp_api_close_channel(int a)
{
    short request=a;
    return tcp_disp_api_call(0x4113,&request,0);
}
int tcp_api_abort_channel(int a)
{
    short request=a;
    return tcp_disp_api_call(0x4115,&request,0);
}
int tcp_api_query_channel_status(int a,void *b)
{
union { int value; short words[2]; } request; request.words[0]=a; return tcp_disp_api_call(0x4117,&request,b);
}
int tcp_api_send_channel_data(int a,int b,int c)
{
    struct { short a; int b; unsigned char c,d; short e,f; int g; } request;
    request.a=a; request.b=0;
    request.c=0; request.d=1; request.f=c; request.g=b;
    return tcp_disp_api_call(0x4118,&request,0);
}
int tcp_api_receive_channel_data(int first,int pointer,int second)
{
    struct { short first,second; int pointer,zero; } request;
    request.first=first; request.second=second;
    request.pointer=pointer; request.zero=0;
    return tcp_disp_api_call(0x4119,&request,0);
}
