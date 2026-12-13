/* @unit 0c2c7da0-0c2c7f08 @fill 00 @shc 5.1r13 -extra=a=800 -noloop -speed */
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
typedef struct { unsigned int format, size, field8, field12, count; } VQProfile;
typedef struct {
    U32 mode, memory_size, param8, param12;
    U32 start0, size0, start1, size1, param32;
    FBLists lists[2];
    VQEntry *vq;
    U32 param72, reserved_size, available_size;
    U32 *size_out;
} Allocator;
extern Allocator kmytex_fb_work;
#define ALLOC (&kmytex_fb_work)
extern int kmytex_GetSmallVQprofile(VQProfile *profile, U32 format);
extern int kmyFreeArea(U32 address);
extern void kmytex_VQFreeEntry(VQEntry *entry);
int kamui_release_vq_slot(unsigned int address, VQProfile profile);
void kamui_unlink_vq_page(VQEntry **head, VQEntry *entry);

void kmyFreeSmallVQArea(unsigned int format, unsigned int address)
{
    VQProfile profile;
    kmytex_GetSmallVQprofile(&profile, format);
    kamui_release_vq_slot(address, profile);
}

int kamui_release_vq_slot(unsigned int address, VQProfile profile)
{
    VQEntry *p, *found = 0;
    U32 i, slot, count;
    int busy, error;

    p = ALLOC->vq;
    count = profile.count;
    if (p) {
        U32 mask;
        mask = 0xf000;
        do {
            if ((p->flags & mask) == profile.format) {
                for (i = 0; i < count; ++i) {
                    if (p->slots[i]) {
                        U32 size = profile.size >> 2;
                        U32 offset = i * size;
                        if ((offset << 2) + p->address == address) {
                            found = p;
                            slot = i;
                            i = count;
                            p = 0;
                        }
                    }
                }
            }
            if (!found)
                p = p->next;
        } while (p);
    }
    if (found) {
        found->slots[slot] = 0;
        busy = 0;
        for (i = 0; i < profile.count; ++i)
            if (found->slots[i])
                busy = 1;
        if (!busy) {
            error = kmyFreeArea(found->address);
            if (error)
                return error;
            kamui_unlink_vq_page(&ALLOC->vq, found);
            kmytex_VQFreeEntry(found);
        }
        return 0;
    }
    return 7;
}

void kamui_unlink_vq_page(VQEntry **head, VQEntry *entry)
{
    VQEntry *current = *head;
    VQEntry *previous = 0;

    if (current) do {
        if (current->next == entry) {
            previous = current;
            current = 0;
        } else {
            current = current->next;
        }
    } while (current);
    if (*head == entry)
        *head = entry->next;
    else
        previous->next = entry->next;
}
