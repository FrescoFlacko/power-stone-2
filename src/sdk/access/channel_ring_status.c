/* @unit 0c18ca00-0c18cb48 @fill EE */
/* Channel rings: copy up to the requested byte count out of the receive ring or into the transmit ring with
   interrupts masked, and report how much moved and how much is left. */
typedef struct Request {
    unsigned char *data;
    unsigned int size;
} Request;
typedef struct Result {
    int done;
} Result;
extern unsigned int channel_rx_size;
extern unsigned int channel_tx_size;
extern unsigned char *channel_rx_base;
extern unsigned char *channel_rx_read;
extern unsigned int channel_rx_free;
extern unsigned char *channel_tx_base;
extern unsigned char *channel_tx_write;
extern unsigned int channel_tx_free;
extern int channel_rx_moved, channel_rx_left;
extern int channel_tx_moved, channel_tx_left;
int _builtin_get_imask(void);
void _builtin_set_imask(int);

Result *channel_ring_receive(Request *r) {
    unsigned short mask;
    unsigned char *src;
    unsigned char *dst;
    int n;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    dst = r->data;
    src = channel_rx_read;
    if ((channel_rx_size - channel_rx_free) > r->size) {
        n = r->size;
        channel_rx_moved = n;
        channel_rx_left = (int)(channel_rx_size - channel_rx_free) - n;
    }
    else
    {
        n = channel_rx_size - channel_rx_free;
        channel_rx_moved = n;
        channel_rx_left = 0;
    }
    channel_rx_free += n;
    while (n > 0) {
        *(dst++) = *(src++);
        if (src == (channel_rx_base + channel_rx_size))
            src = channel_rx_base;
        n--;
    }
    channel_rx_read = src;
    _builtin_set_imask(mask);
    return (Result *)&channel_rx_moved;
}

Result *channel_ring_transmit(Request *r) {
    unsigned short mask;
    unsigned char *src;
    unsigned char *dst;
    register int n;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    dst = channel_tx_write;
    n = channel_tx_free;
    src = r->data;
    if ((unsigned int)n > r->size) {
        channel_tx_moved = n = r->size;
        channel_tx_left = 0;
    } else {
        channel_tx_moved = n;
        channel_tx_left = r->size - n;
    }
    channel_tx_free -= n;
    while (n > 0) {
        *(dst++) = *(src++);
        if (dst == (channel_tx_base + channel_tx_size))
            dst = channel_tx_base;
        n--;
    }
    channel_tx_write = dst;
    _builtin_set_imask(mask);
    return (Result *)&channel_tx_moved;
}
