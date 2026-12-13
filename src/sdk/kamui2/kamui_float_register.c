/* @unit 0c2e1ce0-0c2e1d40 @fill 00 @poolalign 32 */
typedef struct {
    unsigned int words[8];
} Registers;

typedef struct {
    char reserved[136];
    Registers *regs;
} Device;

extern int kamui_is_native_buffer_desc(Device *);

int kamui_set_background_depth(Device *dev, float value)
{
    if (!kamui_is_native_buffer_desc(dev)) return 0xeeee;
    dev = (Device *)dev->regs;
    ((Registers *)dev)->words[3] = *(int *)&value;
    return 0;
}
