/* @unit 0c197c80-0c197d7c @fill 00 */
typedef struct {
    unsigned char type,state,pad2[2];
    int mtu,zero8,handle,zero10,zero14;
    short count;
    unsigned char protocol,pad1b;
    int descriptor;
    char pad20[2];
    signed char address[6];
} Channel;
Channel *network_channel_get_slot(int);
Channel *network_channel_get_open_slot(int);
int net_handle_apply_config(int);
int net_open_socket_pair(void);
int net_socket_send_mode6(void *);
int net_close_socket_pair(void);
int net_iface_init_slot(int id)
{
    Channel *channel;
    if ((channel=network_channel_get_slot(id)) == 0 || net_handle_apply_config(id))
        return -1;
    channel->type=1;
    channel->mtu=1500;
    channel->zero8=0;
    channel->handle=-1;
    channel->zero10=0;
    channel->zero14=0;
    channel->count=1;
    channel->protocol=6;
    channel->address[0]=-1;
    channel->address[1]=-1;
    channel->address[2]=-1;
    channel->address[3]=-1;
    channel->address[4]=-1;
    channel->address[5]=-1;
    channel->state=1;
    return 0;
}
int net_iface_open_slot(int id)
{
    Channel *channel;
    if ((channel=network_channel_get_slot(id)) == 0) return -1;
    if (channel->state == 2) return -1;
    if (net_open_socket_pair()) return -1;
    if (net_socket_send_mode6(&channel->descriptor)) return -1;
    channel->state=2;
    return 0;
}
int net_iface_close_slot(int id)
{
    Channel *channel;
    if ((channel=network_channel_get_open_slot(id)) == 0) return -1;
    if (net_close_socket_pair()) return -1;
    channel->state=1;
    return 0;
}
