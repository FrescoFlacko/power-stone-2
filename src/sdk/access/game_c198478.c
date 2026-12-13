/* @unit 0c198478-0c198540 */
int access_os_init(void);
int network_channel_table_initialize(void);
int maple_endpoint_tables_reset(void);
int net_iface_table_reset(void);
int access_udp_init(void);
int access_tcp_init(void);
int access_mp_init(void);
int network_channel_open_configured(int, int, int, int);
int maple_endpoint_enable_mask(int);
int network_channel_close_slot(int);
int maple_endpoint_disable_mask(int);

int access_init_protocol_stack(void)
{
    if (access_os_init()) return -1;
    if (network_channel_table_initialize()) return -1;
    if (maple_endpoint_tables_reset()) return -1;
    if (net_iface_table_reset()) return -1;
    if (access_udp_init()) return -1;
    if (access_tcp_init()) return -1;
    if (access_mp_init()) return -1;
    return 0;
}
int access_open_interface(int a4,int a5,int a6,int a7)
{
    if (network_channel_open_configured(a4,a5,a6,a7)) return -1;
    if (maple_endpoint_enable_mask(a7)) {
        network_channel_close_slot(a7);
        return -1;
    }
    return 0;
}
int kmContinuePass(int a4)
{
    maple_endpoint_disable_mask(a4);
    network_channel_close_slot(a4);
    return 0x0;
}
