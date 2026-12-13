/* @unit 0c191f2c-0c19225c @fill 00 */
extern short modem_link_command_pending;
extern short modem_link_reads_disabled;
extern int modem_link_opened;
extern int modem_link_port_handle;
int modem_link_send_command(unsigned short);
typedef struct { int w[4]; } Stk4;
void serial_service_close(int);
void serial_service_stub(void);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
void *memset(void *, int, unsigned int);
typedef struct { int w[3]; } Stk3;
typedef struct { unsigned char command; unsigned char status; unsigned char rest[10]; } NetCommand;
extern int serial_line_apply_config(int, NetCommand);
extern NetCommand serial_line_config;

void serial_set_ring_buffers(int, int, int, int);
int serial_service_open(int);
int serial_read_pending_bytes(int, void *, int);
typedef struct { int w[13]; } Stk13;
int serial_write_free_count(int);
int serial_write_pending_bytes(int, int, int);
int serial_read_available_count(int);
void serial_line_read_config_status(int, int);
extern int menu_sprite_spawn_with_callback(int, void (*)(void));

int modem_link_irq_lock(void)
{
    int t0;

    t0 = _builtin_get_imask();
    _builtin_set_imask(0xF);
    return t0;
}

int modem_link_irq_unmask_all(void)
{
    int previous = _builtin_get_imask();
    _builtin_set_imask(0);
    return previous;
}

void modem_link_irq_restore(int a4)
{
    _builtin_set_imask((short)a4 & 0xF);
}

int mb8_status_word_is_nonzero(int value)
{
    value = (unsigned short)value;
    if (value < 1)
        return 0;
    return 1;
}

void modem_link_flush_pending(void)
{
    short *flag = &modem_link_command_pending;
    if (*flag) {
        *flag = 0;
        modem_link_send_command(129);
    }
}

int modem_link_open(int *state) {
    short saved;
    int ret;
    register int *h;
    if (mb8_status_word_is_nonzero(*state) == 1)
        return 2;
    h = &modem_link_port_handle;
    saved = modem_link_irq_lock();
    if (modem_link_opened == 0) {
        serial_set_ring_buffers(0x0c8aae9c, 0x0c8aa21c, 3200, 3200);
        if ((*h = serial_service_open(1)) == (-1))
            return 2;
        modem_link_opened = 1;
    }
    else
        modem_link_send_command(130);
    modem_link_command_pending = 1;
    modem_link_irq_restore(saved);
    return 0;
}

int modem_link_read_block(unsigned short count, char *buffer, unsigned short *out)
{
    int result; char *data; unsigned short n; unsigned short *dest; int *handle;
    dest=(n=count, data=buffer, out); handle=&modem_link_port_handle;
    if (modem_link_reads_disabled == 1) {
        *(*(unsigned short **)((char *)&dest+0))=0;
    } else {
        memset(*(char **)((char *)&data+0), 0, (unsigned short)*(unsigned short *)((char *)&n+0));
        result=serial_read_pending_bytes(**(int **)((char *)&handle+0), *(char **)((char *)&data+0), (unsigned short)*(unsigned short *)((char *)&n+0));
        *(*(unsigned short **)((char *)&dest+0))=result;
    }
    return 0;
}

int modem_link_read_block_direct(unsigned short count, char *buffer, unsigned short *out)
{
    int result;
    char *data; unsigned short n; unsigned short *dest; int *handle;
    n=count; data=buffer;     handle=(dest=out, &modem_link_port_handle);
    memset(*(char **)((char *)&data+0),0,(unsigned short)*(unsigned short *)((char *)&n+0));
    result=serial_read_pending_bytes(**(int **)((char *)&handle+0),*(char **)((char *)&data+0),(unsigned short)*(unsigned short *)((char *)&n+0));
    *(*(unsigned short **)((char *)&dest+0))=result;
    return 0;
}

int modem_link_read_all(register unsigned short remaining, int destination)
{
    int *handle = &modem_link_port_handle;
    int (*read)(int, int, int) = serial_write_pending_bytes;
    int (*ready)(int) = serial_write_free_count;
    while (remaining != 0) {
        int count;
        if (!ready(*handle))
            break;
        count = read(*handle, destination, remaining);
        remaining -= count;
        destination += count;
    }
    return 0;
}

void network_auth_prepare_noop(void) {}

int modem_link_query_received(unsigned short *received)
{
    short save;
    unsigned short *output;
    int *handle;
    output=received; handle=&modem_link_port_handle;
    if (modem_link_reads_disabled==1) {
        **(unsigned short **)((char *)&output+0)=0;
    } else {
    save=modem_link_irq_lock();
    **(unsigned short **)((char *)&output+0)=serial_read_available_count(**(int **)((char *)&handle+0));
    modem_link_irq_restore(*(short *)((char *)&save+0));
    }
    return 0;
}

int modem_link_query_ready(unsigned short *received)
{
    unsigned short *o; int *h; short save;
    h=(o=received, &modem_link_port_handle); save=modem_link_irq_lock();
    **(unsigned short **)((char *)&o+0)=serial_write_free_count(**(int **)((char *)&h+0));
    modem_link_irq_restore(save);
    return 0;
}

int modem_link_send_command(unsigned short command) {
    int *handle = &modem_link_port_handle;
    const int zero = 0;
    NetCommand *packet = &serial_line_config;
    unsigned int result;
    unsigned short cmd = command;
    switch (cmd) {
        case 129:
            packet->command = zero;
            serial_line_apply_config(*handle, *packet);
            packet->status = zero;
            serial_line_apply_config(*handle, *packet);
            result = 1;
            break;
        case 130:
            packet->command = 1;
            packet->status = 2;
            serial_line_apply_config(*handle, *packet);
            result = 1;
            break;
        default:
            result = zero;
            break;
    }
    return result;
}

int modem_link_is_connected(void)
{
    register int result;
    struct { unsigned char before[10]; signed char connected; unsigned char unused; } data; short irq; int *handle;
    handle=&modem_link_port_handle;
    irq=modem_link_irq_lock();
    serial_line_read_config_status(**(int **)((char *)&handle+0),(int)&data);
    if (data.connected==0) result=0; else result=1;
    modem_link_irq_restore(*(short *)((char *)&irq+0));
    return result;
}

int modem_link_status_stub(void)
{
    return 0x0;
}

void modem_link_close(void)
{
    serial_service_close(1);
    modem_link_opened = 0x0;
    serial_service_stub();
}
