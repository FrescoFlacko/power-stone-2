/* @unit 0c1949a0-0c194a74 @fill 00:00:0900 -extra=a=800 */
struct Slot52 {
    short id;
    short key;
    short pad4;
    short pad6;
    short ready;
    short uses;
    char rest[40];
};
struct ReqRec {
    short key;
    short pad2;
    int pad4;
    short flag;
    short pad10;
    int extra;
    short tag;
    short pad18;
    char * path;
};
struct FileRec {
    short kind;
    short pad2;
    short flag;
    short pad6;
    int extra;
    short tag;
    char data[1536];
};
extern struct Slot52 network_socket_channels[];
extern struct Slot52 *network_current_channel;
extern struct FileRec *network_socket_current_packet;
extern struct FileRec *network_connection_append_unused_slot(short);
extern struct FileRec *network_connection_find_pending_by_id(short);

int tcp_channel_event_callback(unsigned short mode, struct ReqRec *request)
{
    short i = 0;
    struct Slot52 *cursor = network_socket_channels;
    unsigned short selected_mode = mode;
    int key = request->key;
    unsigned char *publish = (unsigned char *)cursor;
    do {
        if (cursor->key == key) {
            network_current_channel = (struct Slot52 *)publish;
            if (selected_mode == 0) {
                if (network_current_channel->ready < 1) break;
                if ((network_socket_current_packet = network_connection_append_unused_slot(network_current_channel->id)) == 0) break;
                { char *p = network_socket_current_packet->data; request->path = p; }
                return 0;
            } else if (selected_mode == 1) {
                if ((network_socket_current_packet = network_connection_find_pending_by_id(network_current_channel->id)) == 0) break;
                network_socket_current_packet->extra = request->extra;
                network_socket_current_packet->tag = request->tag;
                network_socket_current_packet->flag = request->flag;
                network_current_channel->uses++;
                network_socket_current_packet->kind = 2;
                if (request->flag == 0) { }
                return 0;
            }
            break;
        }
        ++i;
        publish += sizeof *cursor;
        ++cursor;
    } while (i < 10);
    request->flag = 0;
    return 1;
}
