/* @unit 0c2c89a0-0c2c8b68 @fill 00:0009 -extra=a=800 -noloop -speed */
/* Kamui texture allocator initialisation. */
typedef unsigned int U32;
typedef struct FBEntry FBEntry;
struct FBEntry {
    unsigned short flags, reserved;
    FBEntry *prev, *next;
    U32 address, size;
    U32 *owner;
};
typedef struct { FBEntry *used, *used_tail, *free, *free_tail; } FBLists;
typedef struct VQEntry VQEntry;
struct VQEntry {
    unsigned short flags, reserved;
    VQEntry *next;
    U32 address;
    U32 *slots[16];
};
typedef struct {
    U32 mode, memory_size, fb_count, vq_count;
    U32 start0, size0, start1, size1;
    FBEntry *fb_pool;
    FBLists lists[2];
    VQEntry *vq;
    VQEntry *vq_pool;
    U32 reserved_size, available_size;
    U32 *size_out;
} Allocator;
extern Allocator kmytex_fb_work;
#define ALLOC (&kmytex_fb_work)
extern FBEntry *kmytex_FBAllocEntry(void);
extern int kmiWriteRegister(U32 reg, U32 value);
int kamui_allocator_reset_entries(void);

int kmyInitAllocator(unsigned int memory_size, unsigned int fb_count, FBEntry *fb_pool, unsigned int vq_count, VQEntry *vq_pool)
{
    FBEntry *entry;
    U32 reserved;

    ALLOC->fb_count = fb_count;
    ALLOC->fb_pool = fb_pool;
    ALLOC->vq_count = vq_count;
    /* Round the reserved area up to a 32-byte boundary. */
    ALLOC->reserved_size = (ALLOC->vq_pool = vq_pool, reserved = ALLOC->reserved_size, !(reserved & 31))
        ? reserved : (reserved + 32) & ~31;
    ALLOC->memory_size = memory_size;
    if (ALLOC->mode == 1) {
        if (ALLOC->memory_size == 0x1000000) {
            ALLOC->available_size = 0x1000000 - ALLOC->reserved_size;
            ALLOC->start0 = 0;
            ALLOC->size0 = ALLOC->available_size;
            ALLOC->start1 = 0x1000000;
            ALLOC->size1 = 0;
            kmiWriteRegister(0xe4, 0);
        } else {
            ALLOC->available_size = 0x800000 - ALLOC->reserved_size;
            ALLOC->start0 = 0;
            ALLOC->size0 = ALLOC->available_size;
            ALLOC->start1 = 0x800000;
            ALLOC->size1 = 0;
            kmiWriteRegister(0xe4, 0);
        }
        kamui_allocator_reset_entries();
        entry = kmytex_FBAllocEntry();
        if (!entry) return 3;
        entry->address = ALLOC->start0;
        entry->size = ALLOC->size0;
        entry->next = ALLOC->lists[0].free;
        ALLOC->lists[0].free = entry;
        entry->prev = ALLOC->lists[0].free_tail;
        ALLOC->lists[0].free_tail = entry;
    } else {
        if (ALLOC->memory_size == 0x1000000) {
            ALLOC->available_size = 0x800000 - ALLOC->reserved_size;
            ALLOC->start0 = 0;
            ALLOC->size0 = ALLOC->available_size;
            ALLOC->start1 = 0x800000;
            ALLOC->size1 = 0x800000;
            kmiWriteRegister(0xe4, 0);
        } else {
            ALLOC->available_size = 0x400000 - ALLOC->reserved_size;
            ALLOC->start0 = 0;
            ALLOC->size0 = ALLOC->available_size;
            ALLOC->start1 = 0x400000;
            ALLOC->size1 = 0x400000;
            kmiWriteRegister(0xe4, 0);
        }
        kamui_allocator_reset_entries();
        entry = kmytex_FBAllocEntry();
        if (!entry) return 3;
        entry->address = ALLOC->start0;
        entry->size = ALLOC->size0;
        entry->next = ALLOC->lists[0].free;
        ALLOC->lists[0].free = entry;
        entry->prev = ALLOC->lists[0].free_tail;
        ALLOC->lists[0].free_tail = entry;
        entry = kmytex_FBAllocEntry();
        if (!entry) return 3;
        entry->address = ALLOC->start1;
        entry->size = ALLOC->size1;
        entry->next = ALLOC->lists[1].free;
        ALLOC->lists[1].free = entry;
        entry->prev = ALLOC->lists[1].free_tail;
        ALLOC->lists[1].free_tail = entry;
    }

    if (ALLOC->reserved_size) *ALLOC->size_out = ALLOC->available_size;
    return 0;
}

int kamui_allocator_reset_entries(void)
{
    U32 i;
    for (i = 0; i < ALLOC->fb_count; i++) ALLOC->fb_pool[i].flags = 0;
    ALLOC->lists[0].used = 0;
    ALLOC->lists[0].used_tail = 0;
    ALLOC->lists[0].free = 0;
    ALLOC->lists[0].free_tail = 0;
    ALLOC->lists[1].used = 0;
    ALLOC->lists[1].used_tail = 0;
    ALLOC->lists[1].free = 0;
    ALLOC->lists[1].free_tail = 0;
    for (i = 0; i < ALLOC->vq_count; i++) ALLOC->vq_pool[i].flags = 0;
    ALLOC->vq = (VQEntry *)0;
    return 0;
}
