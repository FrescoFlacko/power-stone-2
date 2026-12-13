/* @unit 0c191c60-0c191cf4 @fill 00 */
typedef void *(*Receiver)(void *driver, int status, int length, void *buffer);
struct pd_handle {
    unsigned char used;
    unsigned char if_class;
    unsigned short if_type;
    unsigned char if_number;
    char type[8];
    unsigned short type_length;
    Receiver receive;
};
struct ppp_buffer {
    unsigned char *data;
    short length;
};
extern struct pd_handle ppp_packet_driver_slots[];
extern unsigned char ppp_pseudo_mac_addresses[];
extern void *memcpy(void *dst, const void *src, unsigned int n);

short ppp_deliver_ipv4_frame(struct ppp_buffer *packet)
{
    short length;
    Receiver receive;
    unsigned char *frame;

    if ((length = packet->length + 14) < 64) {
        length = 64;
    }
    if ((receive = ppp_packet_driver_slots[0].receive) == 0) {
        return -1;
    }
    if ((frame = receive(0, 0, length, 0)) == 0) {
        return -1;
    }
    memcpy(frame, ppp_pseudo_mac_addresses, 6);
    memcpy(frame + 6, ppp_pseudo_mac_addresses + 6, 6);
    frame[12] = 8;
    frame[13] = 0;
    memcpy(frame + 14, packet->data, (unsigned short)packet->length);
    if (receive(0, 1, length, frame) != 0) {
        return -1;
    }
    return 0;
}
