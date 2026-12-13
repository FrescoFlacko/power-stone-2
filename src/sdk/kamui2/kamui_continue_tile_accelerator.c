/* @unit 0c2df300-0c2df39c @fill 00 @poolalign 32 */
typedef struct ContinueSlots {
    int pad[12];
    struct ContinueSlot { int low, high; } slot[8];
} ContinueSlots;

typedef struct {
    int pad[4];
    int index;
    int pad2;
} ContinueIndex;

typedef struct {
    ContinueIndex counters;
    ContinueSlots list;
} ContinueCtx;

extern int kamui_is_native_buffer_desc(void *context);
extern void kmiWriteRegister(int reg, unsigned int value);
extern int kamui_read_register(int reg);

int kmyContinueTA(ContinueCtx *context)
{
    int next;
    ContinueIndex *index;
    ContinueSlots *slots;
    void (*write_register)(int, unsigned int);


    if (!kamui_is_native_buffer_desc(context))
        return 0xeeee;
    write_register = kmiWriteRegister;
    index = &context->counters;
    slots = &((ContinueCtx *)index)->list;
    next = ++index->index;
    {
        int low_register = 0x140;
        write_register(low_register, slots->slot[next].low);
    }
    write_register(0x124, slots->slot[next].high);
    write_register(0x160, 0x80000000u);
    return kamui_read_register(0x144);
}
