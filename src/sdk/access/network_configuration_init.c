/* @unit 0c18ff14-0c18ffa4 @fill 00 */
typedef struct {
    int pad0;
    int id;
    int pad8;
    int value;
    int channel_flag;
    int pad14;
} NetworkConfiguration;

typedef struct {
    int pad0[2];
    int id;
    unsigned int flags;
    int pad10;
    int value;
} NetworkChannel;

extern void *memcpy(void *, const void *, unsigned int);
extern NetworkChannel *network_channel_get_open_slot(int);
extern const char access_const_ip_mib[], access_const_tcp_mib[];
extern const char network_configuration_defaults[], access_const_mib_addrs[];
extern char access_ip_mib[], access_tcp_mib[], access_mib_addrs[];
extern NetworkConfiguration network_configuration;
extern unsigned char access_channel_count;
extern unsigned short access_tcp_mib_max_conn;

void network_initialize_configuration(void)
{
    NetworkChannel *channel;
    memcpy(access_ip_mib, access_const_ip_mib, 76);
    memcpy(access_tcp_mib, access_const_tcp_mib, 48);
    memcpy(&network_configuration, network_configuration_defaults, 24);
    memcpy(access_mib_addrs, access_const_mib_addrs, 40);
    channel = network_channel_get_open_slot(0);
    if (channel) {
        network_configuration.id = channel->id;
        network_configuration.value = channel->value;
        network_configuration.channel_flag = channel->flags & 0x01000000 ? 1 : 0;
    }
    access_tcp_mib_max_conn = access_channel_count;
}
