/* @unit 0c2cbc20-0c2cbed4 @fill 00 -extra=a=800 -speed */
typedef struct TileCoordinates {
    unsigned int linear;
    unsigned int x, y;
    unsigned int column_major, row_major;
} TileCoordinates;

typedef struct {
    unsigned int index;
    char reserved[136];
} TileBufferEntry;

typedef struct {
    unsigned int size, cursor, pending, count;
    void (*row_major)(TileCoordinates *);
    void (*column_major)(TileCoordinates *);
    TileBufferEntry entry[4];
} TileBuffer;

typedef struct {
    char reserved[8];
    TileBuffer *buffer;
} TileBufferOwner;

typedef struct {
    unsigned int index;
    char reserved[136];
} NativeEntry;

typedef struct {
    unsigned int size, active, flags, count;
    void (*open)(void);
    void (*close)(void);
    NativeEntry entries[4];
} NativeQueue;

typedef struct {
    int (*initialize)(void *);
    char reserved0[4];
    NativeQueue *queue;
    char reserved1[8];
    void (*reset)(void);
    unsigned int low, high;
    char reserved2[104];
    unsigned int *registers;
} NativeDevice;

typedef struct NativePool {
    unsigned int reserved;
    unsigned int used_mask;
    unsigned int used;
    unsigned int count;
    void (*row_major)(void);
    void (*column_major)(void);
    NativeDevice entries[4];
} NativePool;

extern NativePool kamui_native_buffer;

int kamui_is_native_buffer_address(unsigned int address)
{
    unsigned int expected = (unsigned int)&kamui_native_buffer;
    int result;
    if (expected == address) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

void kamui_native_buffer_row_coordinates(TileCoordinates *coordinates)
{
    coordinates->x = coordinates->linear / coordinates->row_major;
    coordinates->y = coordinates->linear % coordinates->row_major;
}

void kamui_native_buffer_column_coordinates(TileCoordinates *coordinates)
{
    coordinates->x = coordinates->linear % coordinates->column_major;
    coordinates->y = coordinates->linear / coordinates->column_major;
}

void kamui_native_buffer_init_slots(TileBufferOwner *owner)
{
    TileBuffer *buffer = owner->buffer;
    unsigned int i;
    unsigned int stride;

    buffer->size = 952;
    i = 0;
    buffer->cursor = i;
    buffer->pending = i;
    buffer->row_major = kamui_native_buffer_row_coordinates;
    buffer->column_major = kamui_native_buffer_column_coordinates;
    buffer->count = 4;
    stride = sizeof(TileBufferEntry);
    for (; i < buffer->count; ++i) {
        ((TileBufferEntry *)((char *)&buffer->entry + i * stride))->index = i;
    }
}

extern int (* volatile kmy_ta_driver_init)(void *);
extern char kmy_ta_driver[];
extern char driver_object[];
extern int (* volatile driver_add)(void *, void *, void *);
extern volatile struct { unsigned int a, b; } kmy_native_buffer_regs;

int kmyi_initialize_ta_queue(void *context) {
    NativeDevice *device = context;
    NativeQueue *queue;
    unsigned int index = 0;
    unsigned int stride;
    device->reset = (void (*)(void))kamui_native_buffer_init_slots;
    queue = device->queue;
    queue->size = 952;
    queue->active = index;
    queue->flags = index;
    queue->open = (void (*)(void))kamui_native_buffer_row_coordinates;
    queue->close = (void (*)(void))kamui_native_buffer_column_coordinates;
    queue->count = 4;
    stride = sizeof(NativeEntry);
    for (; index < queue->count; ++index) {
        ((NativeEntry *)((char *)&queue->entries + index * stride))->index = index;
    }
    return 0;
}

int kmyInitializeTA(void **device) {
    NativeDevice *native = (NativeDevice *)&kamui_native_buffer;
    *device = native;
    kmy_ta_driver_init = kmyi_initialize_ta_queue;
    return driver_add(driver_object, kmy_ta_driver, native);
}

int kmyiInitializeNativeBuffer(NativeDevice *device, unsigned int low, unsigned int high, unsigned int flag) {
    device->registers[10] = kmy_native_buffer_regs.a;
    device->registers[9] = kmy_native_buffer_regs.b;
    device->high = high;
    device->low = low;
    device->registers[7] = flag;
    if (flag != 0) {
        if (0U) {}
        device->registers[9] |= 0x10000u;
    }
    return 0;
}

extern int kmyGetRenderPacket(NativePool *, unsigned int **);
extern int kmyReleaseRenderPacket(unsigned int *);
extern int kamui_is_native_buffer_desc(unsigned int);

int kmyRegisterNativeBuffer(unsigned int device, NativeDevice **out, unsigned int low, unsigned int high, unsigned int flag)
{
    NativePool *pool;
    int registered;
    int i;
    NativeDevice *entry;

    pool = &kamui_native_buffer;
    *out = 0;
    registered = 0;
    if (!kamui_is_native_buffer_address(device)) {
        return 0xEEEE;
    }
    if (pool->used < pool->count) {
        for (i = 0; i < 4; i++) {
            if ((pool->used_mask & (1 << i)) == 0) {
                pool->used_mask |= 1 << i;
                pool->used++;
                entry = &pool->entries[i];
                if (kmyGetRenderPacket(pool, &entry->registers) == 0) {
                    kmyiInitializeNativeBuffer(entry, low, high, flag);
                    *out = entry;
                    registered = 1;
                }
                break;
            }
        }
    }
    if (registered != 1) {
        return 0xEEEE;
    }
    return 0;
}

int kmyDeleteNativeBuffer(int device, int entry_address)
{
    NativePool *pool = &kamui_native_buffer;
    NativeDevice *entry = (NativeDevice *)entry_address;
    unsigned int index;

    if (!kamui_is_native_buffer_address((unsigned int)device) || !kamui_is_native_buffer_desc(entry_address)) {
        return 0xEEEE;
    }
    index = ((NativeEntry *)entry)->index;
    if (pool->used_mask & (1 << index)) {
        pool->used_mask &= ~(1 << index);
        pool->used--;
    }
    kmyReleaseRenderPacket(entry->registers);
    entry->high = 0;
    *(unsigned int *)((char *)entry + 32) = 0;
    return 0;
}
