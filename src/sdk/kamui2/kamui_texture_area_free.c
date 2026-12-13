/* @unit 0c2c7c00-0c2c7d88 @fill 00 @shc 5.1r13 -extra=a=800 -noloop -speed */
/* Kamui texture allocator, compaction, and DMA handle management. */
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
typedef struct { U32 format, size, field8, field12, count; } VQProfile;
typedef struct {
    U32 mode, memory_size, param8, param12;
    U32 start0, size0, start1, size1, param32;
    FBLists lists[2];
    VQEntry *vq;
    U32 param72, reserved_size, available_size;
    U32 *size_out;
} Allocator;
extern Allocator kmytex_fb_work;
extern U32 kamui_texture_bank_boundary;
extern FBLists km_heap_a[2];
#define ALLOC (&kmytex_fb_work)
extern void kmytex_FBDeQueueEntry(FBEntry **head, FBEntry **tail, FBEntry *entry);
extern void kmytex_FBEnQueueTop(FBEntry **head, FBEntry **tail, FBEntry *entry);
extern void kmytex_FBEnQueueEntry(FBEntry **tail, FBEntry *entry, FBEntry *previous);
extern FBEntry *kmytex_FBAllocEntry(void);
extern void kmytex_FBFreeEntry(FBEntry *entry);
FBEntry *kamui_texture_find_used_entry(unsigned int address, short *bank);
int kamui_texture_coalesce_free_entry(short bank, FBEntry *entry);

int kmyFreeArea(void *address)
{
    short bank;
    FBEntry *entry = kamui_texture_find_used_entry((U32)address, &bank);
    if (entry == 0)
        return 7;
    return kamui_texture_coalesce_free_entry(bank, entry);
}

FBEntry *kamui_texture_find_used_entry(unsigned int address, short *bank)
{
    FBEntry *entry, *found;
    if (address < kamui_texture_bank_boundary)
        *bank = 0;
    else
        *bank = 1;
    found = 0;
    entry = km_heap_a[*bank].used;
    if (entry) do {
        if (entry->address == address) { found = entry; entry = 0; }
        else { entry = entry->next; }
    } while (entry);
    return found;
}

int kamui_texture_coalesce_free_entry(short bank, FBEntry *entry)
{
    void (*remove)(FBEntry **, FBEntry **, FBEntry *) = kmytex_FBDeQueueEntry;
    FBLists *lists;
    FBEntry *p, *adjacent;
    remove((lists = &ALLOC->lists[bank], &lists->used), &ALLOC->lists[bank].used_tail, entry);
    adjacent = 0;
    p = ALLOC->lists[bank].free;
    if (p) do {
        if (p->address == entry->address + entry->size ||
            entry->address == p->address + p->size) {
            adjacent = p;
            p = 0;
        } else {
            p = p->next;
        }
    } while (p);
    while (adjacent) {
        if (adjacent->address == entry->address + entry->size) {
            adjacent->address = entry->address;
            adjacent->size += entry->size;
        } else {
            adjacent->size += entry->size;
        }
        kmytex_FBFreeEntry(entry);
        lists = &ALLOC->lists[bank];
        remove(&lists->free, &lists->free_tail, adjacent);
        entry = adjacent;
        adjacent = 0;
        p = ALLOC->lists[bank].free;
        if (p) do {
            U32 start = entry->address;
            if (p->address == start + entry->size ||
                start == p->address + p->size) {
                adjacent = p;
                p = 0;
            } else {
                p = p->next;
            }
        } while (p);
    }
    kmytex_FBEnQueueTop((lists = &ALLOC->lists[bank], &lists->free), &ALLOC->lists[bank].free_tail, entry);
    return 0;
}
