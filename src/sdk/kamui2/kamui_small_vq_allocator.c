/* @unit 0c2c6d40-0c2c6fc0 @fill 00 -extra=a=800 -speed */


typedef unsigned int u32;
typedef struct { unsigned int format, stride, reserved, bytes, count; } VQProfile;
typedef struct VQEntry {
    unsigned short flags, reserved;
    struct VQEntry *next;
    u32 address;
    u32 *slots[16];
} VQEntry;
typedef struct {
    int mode;
    char pad04[8];
    unsigned int vq_count;
    char pad10[0x44 - 0x10];
    VQEntry *vq;
    VQEntry *vq_entries;
} TextureWork;
extern TextureWork kmytex_fb_work;
extern VQEntry *kamui_small_vq_list;

extern void kmytex_GetfreememEx(u32 *, u32 *);
extern int kmytex_TXalloc2(int, u32, u32 *, int);
extern int kmytex_TXalloc(int, u32, u32 *, int);
extern void kmytex_VQFreeEntry(VQEntry *);

int kmytex_GetSmallVQprofile(VQProfile *, int);
int kamui_allocate_small_vq_tile(int, u32 *, VQProfile);
void *kamui_vq_reserve_free_entry(void);
void kamui_link_vq_page(VQEntry **, VQEntry *);

int kmyAllocateSmallVQArea(int flags, int format, unsigned int *out)
{
    VQProfile profile;
    int result;
    if (0U) kmytex_fb_work.mode = format;
    kmytex_GetSmallVQprofile(&profile, format);
    if ((flags & 1) != 0) {
        result = kamui_allocate_small_vq_tile(1, out, profile);
    } else {
        result = kamui_allocate_small_vq_tile(0, out, profile);
    }
    return result;
}

int kamui_allocate_small_vq_tile(int alternate, u32 *out, VQProfile profile)
{
    if (0U) *out = alternate;
    {
        VQEntry *entry = kamui_small_vq_list;
        VQEntry *found = 0;
        u32 slot, i, low, high;
        int result;
        int (*allocate)(int, unsigned int, unsigned int *, int);
        int (*allocate2)(int, unsigned int, unsigned int *, int);
        unsigned int bytes;
        const VQProfile *p = &profile;
        (void)&out;
        if (0U) out[0] = p->format;
        if (0U) entry->flags = 17;
        if (entry) do {
            if ((entry->flags & 0xf000) == p->format) {
                unsigned int count = p->count;
                for (i = 0; i < count; ++i) {
                    if (!entry->slots[i]) {
                        found = entry;
                        slot = i;
                        i = count;
                        entry = 0;
                    }
                }
            }
            if (!found) entry = entry->next;
        } while (entry);
        if (!found) {
            found = kamui_vq_reserve_free_entry();
            if (!found) return 3;
            {
                u32 **slotp = found->slots;
                do { *slotp = 0; ++slotp; } while (slotp < found->slots + 16);
            }
            slot = 0;
            kamui_link_vq_page(&kamui_small_vq_list, found);
            found->flags |= p->format;
            allocate2 = kmytex_TXalloc2;
            allocate = kmytex_TXalloc;
            bytes = p->bytes;
            if (kmytex_fb_work.mode == 1) {
                if (alternate)
                    result = allocate2(4, bytes, &found->address, 0);
                else
                    result = allocate(4, bytes, &found->address, 0);
            } else {
                kmytex_GetfreememEx(&low, &high);
                if (low < high) {
                    if (alternate)
                        result = allocate2(4, bytes, &found->address, 1);
                    else
                        result = allocate(4, bytes, &found->address, 1);
                } else {
                    if (alternate)
                        result = allocate2(4, bytes, &found->address, 0);
                    else
                        result = allocate(4, bytes, &found->address, 0);
                }
            }
            if (result) {
                kmytex_VQFreeEntry(found);
                return 3;
            }
        }
        *out = found->address + (slot * (p->stride >> 2) << 2);
        found->slots[slot] = out;
        found->flags |= 2;
        return 0;
    }
}

void *kamui_vq_reserve_free_entry(void)
{
    unsigned int i, count = kmytex_fb_work.vq_count;
    const unsigned short stride = sizeof(VQEntry);
    unsigned int index;
    if (0U) { kmytex_fb_work.vq_entries->flags = 1; kmytex_fb_work.vq_count = stride; }
    if ((i = 0) < count) do {
        if ((((VQEntry *)((char *)kmytex_fb_work.vq_entries + i * stride))->flags & 1) == 0) {
            ((VQEntry *)((char *)kmytex_fb_work.vq_entries + i * stride))->flags = 1;
            return (char *)kmytex_fb_work.vq_entries + i * stride;
        }
        if (0U) index = i;
        i = i + 1U;
    } while (i < count);
    return 0;
}

void kamui_link_vq_page(VQEntry **head, VQEntry *entry)
{
    if (*head == 0) {
        entry->next = 0;
    } else {
        /* Keep the branch result in the same scratch register as the null arm. */
        if (0U) entry->flags = 1;
        entry->next = *head;
    }
    *head = entry;
}
