/* @unit 0c2b2114-0c2b2180 @fill 00 */
typedef struct {
    unsigned char reserved[18];
    unsigned char state[2];
} DeviceInfo;
extern DeviceInfo *kdGetDeviceInfo(int);
extern unsigned char device_routing[];
extern unsigned char device_matrix[];

/* manual: select the routed device state and combine both device states. */
int peripheral_lcd_get_direction(int port)
{
    DeviceInfo *first;
    DeviceInfo *second;
    int offset;
    second = (first = kdGetDeviceInfo(device_routing[port]), kdGetDeviceInfo(port));
    switch (port) {
    case 2:
    case 8:
    case 14:
    case 20:
        offset = 1;
        break;
    default:
        offset = 0;
        break;
    }
    return device_matrix[(first->state[offset] << 2) + second->state[0]];
}

void peripheral_lcd_exit(void)
{
}
