/* @unit 0c2e29a0-0c2e3040 @fill 00:0009 -extra=a=800 -noloop -speed */
/* Kamui texture allocator: absolute/texture area allocation and entry queues. */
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

typedef struct QueueNode {
    int data;
    struct QueueNode *next;
    struct QueueNode *previous;
} QueueNode;

FBEntry *kmytex_FBAllocEntry(void);
void kmytex_FBFreeEntry(FBEntry *entry);
void kmytex_FBEnQueueTop(QueueNode **head, QueueNode **tail, QueueNode *entry);
void kmytex_FBEnQueueEntry(QueueNode **head, QueueNode *entry, QueueNode *sentinel);
void kmytex_FBDeQueueEntry(QueueNode **head, QueueNode **tail, QueueNode *entry);

int kmytex_ABSalloc(unsigned int flags, unsigned int size, unsigned int *address, short bank)
{
    U32 start, end;
    FBEntry *entry, *found, *piece, *rest;
    U32 old_size, gap, remain;

    start = *address;
    start = !(start & 31) ? start : (start + 32) & ~31;
    size = !(size & 31) ? size : (size + 32) & ~31;
    end = size + start;
    found = 0;
    entry = ALLOC->lists[bank].free;
    if (entry) do {
        if (entry->address <= start && entry->address + entry->size > start &&
            entry->address <= end && entry->address + entry->size >= end) {
            found = entry;
            entry = 0;
        } else {
            entry = entry->next;
        }
    } while (entry);
    if (!found)
        return 3;
    if (found->size == size) {
        kmytex_FBDeQueueEntry((QueueNode **)&ALLOC->lists[bank].free, (QueueNode **)&ALLOC->lists[bank].free_tail, (QueueNode *)found);
        kmytex_FBEnQueueTop((QueueNode **)&ALLOC->lists[bank].used, (QueueNode **)&ALLOC->lists[bank].used_tail, (QueueNode *)found);
        *address = found->address;
        found->owner = address;
        found->flags = 1;
        if (bank == 0)
            found->flags |= 0x40;
        else
            found->flags |= 0x80;
        found->flags |= flags;
        return 0;
    }
    if (found->address == start) {
        piece = kmytex_FBAllocEntry();
        if (!piece)
            return 3;
        piece->address = found->address;
        piece->size = size;
        remain = found->size - size;
        found->size = remain;
        found->address += size;
        kmytex_FBEnQueueTop((QueueNode **)&ALLOC->lists[bank].used, (QueueNode **)&ALLOC->lists[bank].used_tail, (QueueNode *)piece);
        *address = piece->address;
        piece->owner = address;
        piece->flags = 1;
        if (bank == 0)
            piece->flags |= 0x40;
        else
            piece->flags |= 0x80;
        piece->flags |= flags;
    } else if (found->address + found->size == end) {
        piece = kmytex_FBAllocEntry();
        if (!piece)
            return 3;
        remain = found->size - size;
        found->size = remain;
        piece->address = start;
        piece->size = size;
        kmytex_FBEnQueueTop((QueueNode **)&ALLOC->lists[bank].used, (QueueNode **)&ALLOC->lists[bank].used_tail, (QueueNode *)piece);
        *address = piece->address;
        piece->owner = address;
        piece->flags = 1;
        if (bank == 0)
            piece->flags |= 0x40;
        else
            piece->flags |= 0x80;
        piece->flags |= flags;
    } else {
        piece = kmytex_FBAllocEntry();
        if (!piece)
            return 3;
        rest = kmytex_FBAllocEntry();
        if (!rest) {
            kmytex_FBFreeEntry(piece);
            return 3;
        }
        old_size = found->size;
        gap = start - found->address;
        found->size = gap;
        piece->address = start;
        piece->size = size;
        kmytex_FBEnQueueTop((QueueNode **)&ALLOC->lists[bank].used, (QueueNode **)&ALLOC->lists[bank].used_tail, (QueueNode *)piece);
        rest->address = end;
        rest->size = old_size - size - gap;
        kmytex_FBEnQueueEntry((QueueNode **)&ALLOC->lists[bank].free_tail, (QueueNode *)rest, (QueueNode *)ALLOC->lists[bank].free_tail);
        *address = piece->address;
        piece->owner = address;
        piece->flags = 1;
        if (bank == 0)
            piece->flags |= 0x40;
        else
            piece->flags |= 0x80;
        piece->flags |= flags;
    }
    return 0;
}

int kmytex_TXalloc(unsigned int flags, unsigned int size, unsigned int *address, short bank)
{
    FBEntry *entry, *found, *piece;
    U32 remain;

    size = !(size & 31) ? size : (size + 32) & ~31;
    found = 0;
    entry = ALLOC->lists[bank].free;
    if (entry) do {
        if (entry->size >= size) {
            found = entry;
            entry = 0;
        } else {
            entry = entry->next;
        }
    } while (entry);
    if (!found)
        return 3;
    if (found->size == size) {
        kmytex_FBDeQueueEntry((QueueNode **)&ALLOC->lists[bank].free, (QueueNode **)&ALLOC->lists[bank].free_tail, (QueueNode *)found);
        kmytex_FBEnQueueTop((QueueNode **)&ALLOC->lists[bank].used, (QueueNode **)&ALLOC->lists[bank].used_tail, (QueueNode *)found);
        *address = found->address;
        found->owner = address;
        found->flags = 1;
        if (bank == 0)
            found->flags |= 0x10;
        else
            found->flags |= 0x20;
        found->flags |= flags;
        return 0;
    }
    piece = kmytex_FBAllocEntry();
    if (!piece)
        return 3;
    piece->address = found->address;
    piece->size = size;
    remain = found->size - size;
    found->size = remain;
    found->address += size;
    kmytex_FBEnQueueTop((QueueNode **)&ALLOC->lists[bank].used, (QueueNode **)&ALLOC->lists[bank].used_tail, (QueueNode *)piece);
    *address = piece->address;
    piece->owner = address;
    if (bank == 0)
        piece->flags |= 0x10;
    else
        piece->flags |= 0x20;
    piece->flags |= flags;
    return 0;
}

int kmytex_TXalloc2(unsigned int flags, unsigned int size, unsigned int *address, short bank)
{
    FBEntry *entry, *found, *first, *piece;
    U32 aligned, top, end;
    int mode;
    U32 remain;

    mode = 0;
    size = !(size & 31) ? size : (size + 32) & ~31;
    first = 0;
    found = 0;
    entry = ALLOC->lists[bank].free;
    if (entry) do {
        if (entry->size >= size) {
            if (!first)
                first = entry;
            if (entry->address & 0x7ff) {
                aligned = top = entry->address;
                aligned += 0x800;
                aligned &= ~0x7ff;
                end = top + entry->size;
                if (aligned >= end) {
                    mode = 1;
                    found = entry;
                    entry = 0;
                } else if (aligned - entry->address >= size) {
                    mode = 1;
                    found = entry;
                    entry = 0;
                } else if (end - aligned >= size) {
                    mode = 2;
                    found = entry;
                    entry = 0;
                } else {
                    entry = entry->next;
                }
            } else {
                aligned = entry->address;
                mode = 1;
                found = entry;
                entry = 0;
            }
        } else {
            entry = entry->next;
        }
    } while (entry);
    if (!mode && first) {
        mode = 1;
        found = first;
    }
    if (!found)
        return 3;
    if (mode == 2) {
        int result;

        *address = aligned;
        result = kmytex_ABSalloc(0, size, address, bank);
        return result;
    }
    if (found->size == size) {
        kmytex_FBDeQueueEntry((QueueNode **)&ALLOC->lists[bank].free, (QueueNode **)&ALLOC->lists[bank].free_tail, (QueueNode *)found);
        kmytex_FBEnQueueTop((QueueNode **)&ALLOC->lists[bank].used, (QueueNode **)&ALLOC->lists[bank].used_tail, (QueueNode *)found);
        *address = found->address;
        found->owner = address;
        found->flags = 1;
        if (bank == 0)
            found->flags |= 0x10;
        else
            found->flags |= 0x20;
        found->flags |= flags;
        return 0;
    }
    piece = kmytex_FBAllocEntry();
    if (!piece)
        return 3;
    piece->address = found->address;
    piece->size = size;
    remain = found->size - size;
    found->size = remain;
    found->address += size;
    kmytex_FBEnQueueTop((QueueNode **)&ALLOC->lists[bank].used, (QueueNode **)&ALLOC->lists[bank].used_tail, (QueueNode *)piece);
    *address = piece->address;
    piece->owner = address;
    if (bank == 0)
        piece->flags |= 0x10;
    else
        piece->flags |= 0x20;
    piece->flags |= flags;
    return 0;
}

FBEntry *kmytex_FBAllocEntry(void)
{
    U32 i;

    for (i = 0; i < ALLOC->fb_count; i++) {
        if (!(ALLOC->fb_pool[i].flags & 1)) {
            ALLOC->fb_pool[i].flags = 1;
            return &ALLOC->fb_pool[i];
        }
    }
    return 0;
}

void kmytex_FBFreeEntry(FBEntry *entry)
{
    unsigned int mask = 0xFFFE;
    unsigned int i;

    if ((i = 0) < kmytex_fb_work.fb_count) do {
        if (&kmytex_fb_work.fb_pool[i] == entry) {
            kmytex_fb_work.fb_pool[i].flags &= mask;
        }
        i++;
    } while (i < kmytex_fb_work.fb_count);
}

void kmytex_FBEnQueueTop(QueueNode **head, QueueNode **tail, QueueNode *entry)
{
    if (!*head) {
        entry->next = 0;
        entry->previous = 0;
        *head = entry;
        *tail = entry;
    } else {
        QueueNode *top = *head;

        entry->next = top->next;
        entry->previous = *head;
        top->next = entry;
        *head = entry;
    }
}

void kmytex_FBEnQueueEntry(QueueNode **head, QueueNode *entry, QueueNode *sentinel)
{
    if (!sentinel->previous) {
        *head = entry;
        entry->next = sentinel;
        entry->previous = 0;
    } else {
        head = (QueueNode **)sentinel->previous;
        ((QueueNode *)head)->next = entry;
        entry->next = sentinel;
        entry->previous = sentinel->previous;
    }
    sentinel->previous = entry;
}

void kmytex_FBDeQueueEntry(QueueNode **head, QueueNode **tail, QueueNode *entry)
{
    volatile struct {
        QueueNode *next;
        QueueNode *previous;
    } link;

    QueueNode *next;

    link.next = next = entry->next;
    link.previous = entry->previous;
    if (!next) {
        *head = entry->previous;
    } else {
        link.next->previous = entry->previous;
    }
    if (!entry->previous) {
        *tail = entry->next;
    } else {
        link.previous->next = entry->next;
    }
}
