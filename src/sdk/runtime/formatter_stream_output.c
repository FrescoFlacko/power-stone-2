/* @unit 0c19654a-0c1965cc */
typedef struct { char padding[16]; signed char flags; } FileState;
typedef struct {
    int status;
    char *buffer;
    int count;
    int (*put)(int, void *);
} Output;
extern void *memcpy(void *, const void *, unsigned int);

void formatter_stream_write_bytes(const signed char *text, int length, Output *out)
{
    if (out->status == 1) {
        memcpy(out->buffer, text, length);
        out->buffer += length;
        out->count += length;
    } else {
        int i;
        for (i = 0; i < length; i++) {
            if (out->put(*text++, out->buffer) == -1)
                return;
            out->count++;
        }
    }
}

typedef struct { int status; char *buffer; } Stream;
void buffer_clear_if_status_one(Stream *p)
{
    if (p->status == 1)
        *p->buffer = 0;
}

int formatter_stream_file_error(Output *out)
{
    if (out->status == 1)
        return 0;
    return ((FileState *)out->buffer)->flags & 0x40;
}
