/* @unit 0c193de4-0c193fc0 @fill 00:0900:0900 @poolalign 32 */
typedef struct {
    short handle, device, position, state, readable, queued, writable;
    short kind, mode, argument;
    unsigned char reserved[30];
    short immediate;
} Channel;

extern Channel network_socket_channels[];
extern Channel *network_current_channel;
#define CHANNELS network_socket_channels
#define CURRENT network_current_channel
extern Channel *network_child_channel;
extern int network_child_code;
extern int network_child_payload;
extern int network_child_code_payload;
extern unsigned short network_child_extra_swapped;
#define OPENED network_child_channel
#define WORD_A network_child_code
#define WORD_B network_child_payload
#define WORD_C network_child_code_payload
#define SWAPPED network_child_extra_swapped

extern int network_descriptor_index_by_handle(int index);
extern int network_descriptor_find_available_index(void);
extern void net_copy_bytes_return_end(void *destination, void *source, int size);

struct SixBytes { char bytes[6]; };

int network_channel_set_transfer_state(short selector, short index)
{
    int found;
    found = network_descriptor_index_by_handle(index);
    if ((short)found < 0)
        return;
    CURRENT = &CHANNELS[(short)found];
    switch (selector) {
    case 1:
        CURRENT->state = 7;
        break;
    case 2:
    case 3:
    case 4:
        return 0;
    case 10:
        CURRENT->state = 8;
        break;
    case 11:
    case 12:
    case 13:
    default:
        return 0;
    }
    CURRENT->readable = 1;
    CURRENT->writable = 1;
    return 0;
}

int network_channel_set_transfer_state_swapped(short index, short selector)
{
    network_channel_set_transfer_state(selector, index);
    return 0;
}

int network_channel_open_child_slot(short tag, short index, int payload, short code, short extra)
{
    int found;
    found = network_descriptor_index_by_handle(index);
    if ((short)found < 0)
        return;
    CURRENT = &CHANNELS[(short)found];
    if (tag & 0x8000)
        return;
    if ((short)(found = network_descriptor_find_available_index()) < 0)
        return;
    CURRENT->position = tag;
    OPENED = &CHANNELS[(short)found];
    OPENED->state = 5;
    OPENED->readable = 1;
    OPENED->writable = 1;
    OPENED->handle = (short)(found + 1);
    OPENED->device = tag;
    OPENED->kind = CURRENT->kind;
    OPENED->mode = CURRENT->mode;
    OPENED->argument = CURRENT->argument;
    net_copy_bytes_return_end(&OPENED->reserved[8], &CURRENT->reserved[8], 16);
    *(struct SixBytes *)&OPENED->reserved[26] = *(struct SixBytes *)&CURRENT->reserved[26];
    SWAPPED = (unsigned short)extra;
    SWAPPED = (unsigned short)(((SWAPPED & 0xff00) >> 8) | ((SWAPPED & 0x00ff) << 8));
    *(short *)&OPENED->reserved[0] = extra;
    WORD_A = code;
    WORD_B = payload;
    WORD_C = (WORD_A << 16) | WORD_B;
    *(int *)&OPENED->reserved[4] = payload;
    return 0;
}
