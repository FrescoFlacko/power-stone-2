/* @unit 0c2c7f20-0c2c836c @fill 00:0009 -extra=a=800 */
/* Kamui texture allocator garbage collection and list compaction. */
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
    U32 mode, memory_size, param8, param12;
    U32 start0, size0, start1, size1, param32;
    FBLists lists[2];
    VQEntry *vq;
    U32 param72, reserved_size, available_size;
    U32 *size_out;
} Allocator;

extern Allocator kmytex_fb_work;
extern void kmytex_FBDeQueueEntry(FBEntry **head, FBEntry **tail, FBEntry *entry);
extern void kmytex_FBEnQueueTop(FBEntry **head, FBEntry **tail, FBEntry *entry);
extern void kmytex_FBEnQueueEntry(FBEntry **tail, FBEntry *entry, FBEntry *previous);
extern FBEntry *kmytex_FBAllocEntry(void);
extern void kmytex_FBFreeEntry(FBEntry *entry);
extern int kamui_purge_cache(void *address);
extern int kmyCopyFromTexture(void *destination, U32 source, U32 size);
extern int kmyCopyToTexture(U32 destination, void *source, U32 size, int mode);

extern void kamui_fb_sort_by_address(FBEntry **head, FBEntry **tail);
extern VQEntry *kamui_vq_find_by_address(U32 address);
int kamui_texture_compact_bank();
int kmyGarbageCollection(void) {
    Allocator *work = &kmytex_fb_work;
    int error;
    kamui_fb_sort_by_address(&work->lists[0].used, &work->lists[0].used_tail);
    kamui_fb_sort_by_address(&work->lists[1].used, &work->lists[1].used_tail);
    kamui_fb_sort_by_address(&(*(work->lists + 0)).free, &work->lists[0].free_tail);
    kamui_fb_sort_by_address(&work->lists[1].free, &work->lists[1].free_tail);
    error = kamui_texture_compact_bank(&work->lists[0].free, &work->lists[0].free_tail, &work->lists[0].used, &work->lists[0].used_tail);
    if (error == 0)
        error = kamui_texture_compact_bank(&work->lists[1].free, &(*(work->lists + 1)).free_tail, &work->lists[1].used, &work->lists[1].used_tail);
    return error;
}

void kamui_texture_move_buffered(unsigned int destination, unsigned int source, unsigned int size) {
    char buffer[2048];
    int n;
    char *line;
    if (size > 2048) {
        do {
            kmyCopyFromTexture(&buffer[0], source, 2048);
            line = &buffer[0];
            n = 64;
            while (n) {
                kamui_purge_cache(line);
                line += 32;
                n--;
            }
            kmyCopyToTexture(destination, &buffer[0], 2048, 0);
            size -= 2048;
            source += 2048;
            destination += 2048;
        } while (size > 2048);
    }
    kmyCopyFromTexture(&buffer[0], source, size);
    line = &buffer[0];
    n = 64;
    while (n) {
        kamui_purge_cache(line);
        line += 32;
        n--;
    }
    kmyCopyToTexture(destination, &buffer[0], size, 0);
}
void kamui_fb_sort_by_address(FBEntry **head, FBEntry **tail) {
    FBEntry *p;
    FBEntry *max;
    int count = 0;
    int pass;
    int bound;
    int i;
    if (*head) {
        max = (p = *head);
        do
        {
            if (p->address > max->address)
                max = p;
            p = p->next;
            ++count;
        }
        while (p);
        if (1 < count) {
            if ((*tail) != max) {
                kmytex_FBDeQueueEntry(head, tail, max);
                kmytex_FBEnQueueEntry(tail, max, *tail);
            }
            count = count - 2;
            bound = count;
            pass = 0;
            if (count > 0) do {
                max = (p = *head);
                i = 0;
                if (bound > 0) do {
                    p = p->next;
                    if (p->address > max->address)
                        max = p;
                    ++i;
                } while (i < bound);
                if (p != max) {
                    kmytex_FBDeQueueEntry(head, tail, max);
                    kmytex_FBEnQueueEntry(tail, max, p);
                }
                --bound;
            } while (++pass < count);
        }
    }
}

VQEntry *kamui_vq_find_by_address(unsigned int address)
{
    VQEntry *p, *found = 0;
    p = kmytex_fb_work.vq;
    do {
        if (p->address == address) {
            found = p;
            p = 0;
        }
        if (!found)
            p = p->next;
    } while (p);
    return found;
}


int kamui_texture_compact_bank(FBEntry **free_head, FBEntry **free_tail, FBEntry **used_head) {
    FBEntry *hole = *free_head;
    FBEntry *used = *used_head;
    FBEntry *prefix;
    FBEntry *next;
    VQEntry *vq;
    U32 delta;
    FBEntry *prev;
    unsigned int i;
    int kind;
    int status = 0;
    if (!hole)
        goto done;
    if (!used)
        goto done;
    do
    {
        kind = 0;
        if (!(used->flags & 2)) {
            if (used->flags & 4)
                kind = 2;
            else
                kind = 1;
        }
        if (kind) {
            if ((hole->address + hole->size) == used->address) {
                if (hole->address & 31) {
                    prefix = kmytex_FBAllocEntry();
                    if (!prefix)
                        { status = 3; return status; }
                    prefix->address = hole->address;
                    hole->address = (hole->address + 31) & (~31U);
                    prefix->size = hole->address - prefix->address;
                    hole->size = hole->size - prefix->size;
                    if ((prev = hole->prev) == 0)
                        kmytex_FBEnQueueTop(free_head, free_tail, prefix);
                    else
                        kmytex_FBEnQueueEntry(free_tail, prefix, prev);
                }
                kamui_texture_move_buffered(hole->address, used->address, used->size);
                next = (FBEntry *)used->address;
                delta = (U32)next - hole->address;
                used->address = hole->address;
                hole->address += used->size;
                if (kind == 1)
                    *used->owner = used->address;
                else
                {
                    vq = kamui_vq_find_by_address((U32)next);
                    vq->address = used->address;
                    i = 0;
                    do {
                        if (vq->slots[i])
                            *vq->slots[i] -= (delta >> 2) << 2;
                    } while (++i < 16);
                }
                next = hole->next;
                if (next && ((hole->address + hole->size) == next->address)) {
                    hole->size += next->size;
                    kmytex_FBDeQueueEntry(free_head, free_tail, next);
                    kmytex_FBFreeEntry(next);
                }
            }
            if ((used != 0) && (hole->address > used->address)) {
                do
                {
                    used = used->next;
                }
                while ((used != 0) && (hole->address > used->address));
            }
            if (used)
                continue;
            return 0;
        }
        else
        {
            if ((0 != hole) && (hole->address < used->address)) {
                do
                {
                    hole = hole->next;
                }
                while (hole && (hole->address < used->address));
            }
            if (!hole)
                return status;
            if (used && (hole->address > used->address)) {
                do
                {
                    used = used->next;
                }
                while (used && (hole->address > used->address));
            }
            if (!used)
                goto done;
        }
    }
    while (hole);
    done:
    return 0;
}
