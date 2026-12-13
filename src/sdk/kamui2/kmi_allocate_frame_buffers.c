/* @unit 0c2ce560-0c2ce65c @fill 00 @poolalign 32 */
typedef unsigned int U32;
typedef struct {
    char reserved0[24];
    U32 display_mode;
    char reserved1[0x7e0 - 28];
    U32 fb_handle[4];
} KamuiState;
typedef struct { char reserved[20]; U32 size; char pad[4]; U32 address; } KamuiFrameBuffer;
typedef struct { U32 reserved; U32 flags; KamuiFrameBuffer **buffers; U32 count; } KamuiFbConfig;
extern KamuiState gd_callback_state;
extern U32 kmyGetFrameBufferSize(U32);
extern int kmyAllocateFrameBuffer(U32, U32 *, U32 *);
extern int kmyReleaseFrameBufferHandle(U32);
extern U32 kmyGetFrameBufferHandle(U32);

/* Kamui: allocate the front/back frame buffers (and a second pair unless flag 2), record their handles and addresses. */
int kmiAllocateFB(KamuiFbConfig *config)
{
    U32 a, b, size;

    size = kmyGetFrameBufferSize(gd_callback_state.display_mode);
    kmyAllocateFrameBuffer(size, &a, &b);
    kmyReleaseFrameBufferHandle(gd_callback_state.fb_handle[0]);
    kmyReleaseFrameBufferHandle(gd_callback_state.fb_handle[1]);
    gd_callback_state.fb_handle[0] = kmyGetFrameBufferHandle(a);
    gd_callback_state.fb_handle[1] = kmyGetFrameBufferHandle(b);
    config->buffers[0]->address = a;
    config->buffers[0]->size = size;
    if (config->count > 1) {
        config->buffers[1]->address = b;
        config->buffers[1]->size = size;
    }
    if (!(config->flags & 2) && config->count > 2) {
        kmyAllocateFrameBuffer(size, &a, &b);
        kmyReleaseFrameBufferHandle(gd_callback_state.fb_handle[2]);
        kmyReleaseFrameBufferHandle(gd_callback_state.fb_handle[3]);
        gd_callback_state.fb_handle[2] = kmyGetFrameBufferHandle(a);
        gd_callback_state.fb_handle[3] = kmyGetFrameBufferHandle(b);
        config->buffers[2]->address = a;
        config->buffers[2]->size = size;
        if (config->count > 3) {
            config->buffers[3]->address = b;
            config->buffers[3]->size = size;
        }
    }
    return 0;
}
