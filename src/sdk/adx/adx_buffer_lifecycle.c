/* @unit 0c2db958-0c2dba70 @fill 00 */
typedef struct AdxBuffer AdxBuffer;
struct AdxBuffer {
    short used;
    char reserved02[6];
    void *decoder;
    char reserved0c[12];
    int pending_end;
    char reserved1c[28];
    int stream, format, available_end, buffer_size;
    char reserved48[64];
    int (*get_positions)(AdxBuffer *, int *, int *, int *);
    AdxBuffer *get_positions_context;
    void (*advance_position)(AdxBuffer *, int, int);
    AdxBuffer *advance_context;
    int pending_pos, read_pos;
    char reserveda0[12];
};

#define ADX_BUFFERS ((AdxBuffer *)0x0c8d4d8c)
extern void adxpd_clear_decoder_slots(void);
extern void *ADXPD_Create(void);
extern void ADXPD_Destroy(void *decoder);
extern void *memset(void *, int, unsigned int);
void ADXB_Destroy(AdxBuffer *buffer);

void adx_buffer_init_pool(void)
{
    adxpd_clear_decoder_slots();
    memset(ADX_BUFFERS, 0, 8 * sizeof(AdxBuffer));
}

int adx_buffer_get_read_positions(AdxBuffer *buffer, int *position, int *remaining, int *pending)
{
    *position = buffer->read_pos;
    *remaining = buffer->available_end - buffer->read_pos;
    *pending = buffer->pending_end - buffer->pending_pos;
    return buffer->format;
}

void adx_buffer_advance_read_positions(AdxBuffer *buffer, int unused, int count)
{
    buffer->read_pos += count;
    buffer->pending_pos += count;
}

AdxBuffer *ADXB_Create(int stream, int format, int end, int size)
{
    AdxBuffer *buffer;
    int index;
    for (index = 0; index < 8; ++index) {
        if (!ADX_BUFFERS[index].used)
            break;
    }
    if (index == 8)
        return 0;
    buffer = &ADX_BUFFERS[index];
    memset(buffer, 0, sizeof(*buffer));
    buffer->used = 1;
    buffer->decoder = ADXPD_Create();
    if (!buffer->decoder) {
        ADXB_Destroy(buffer);
        return 0;
    }
    buffer->stream = stream;
    buffer->format = format;
    buffer->available_end = end;
    buffer->buffer_size = size;
    buffer->get_positions = adx_buffer_get_read_positions;
    buffer->get_positions_context = buffer;
    buffer->advance_position = adx_buffer_advance_read_positions;
    buffer->advance_context = buffer;
    return buffer;
}

void ADXB_Destroy(AdxBuffer *buffer)
{
    if (buffer) {
        ADXPD_Destroy(buffer->decoder);
        memset(buffer, 0, sizeof(*buffer));
        buffer->used = 0;
    }
}
