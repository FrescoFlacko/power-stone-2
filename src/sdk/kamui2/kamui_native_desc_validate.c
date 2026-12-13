/* @unit 0c2e25a0-0c2e25e8 @fill 00 @poolalign 32 -speed */
typedef struct {
    unsigned char body[140];
} KMNativeDesc;

typedef struct {
    unsigned int reserved[3];
    unsigned int count;
    unsigned int reserved2[2];
    KMNativeDesc desc[1];
} KMNativeBuffer;

extern KMNativeBuffer kamui_native_buffer;

int kamui_is_native_buffer_desc(KMNativeDesc *desc)
{
    register KMNativeBuffer *p = &kamui_native_buffer;
    unsigned int i;
    unsigned int stride = sizeof(KMNativeDesc);
    int found;

    for (found = i = 0; i < p->count; i++) {
        if ((char *)desc == (char *)p->desc + i * stride) {
            found = 1;
            break;
        }
    }
    return found;
}
