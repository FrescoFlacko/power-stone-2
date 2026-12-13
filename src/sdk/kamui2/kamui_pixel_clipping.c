/* @unit 0c2e2500-0c2e25a0 @fill 00 @poolalign 32 */
typedef struct {
    unsigned int words[8];
} Registers;

typedef struct {
    char reserved[136];
    Registers *regs;
} Device;

extern int kamui_is_native_buffer_desc(Device *);

int kmySetPixelClippingX(Device *dev, int low, int high)
{
    if (!kamui_is_native_buffer_desc(dev)) return 0xeeee;
    dev = (Device *)dev->regs;
    ((Registers *)dev)->words[5] = ((high & 0x7ff) << 16) | (low & 0x7ff);
    return 0;
}

int kmySetPixelClippingY(Device *dev, int low, int high)
{
    if (!kamui_is_native_buffer_desc(dev)) return 0xeeee;
    dev = (Device *)dev->regs;
    ((Registers *)dev)->words[6] = ((high & 0x7ff) << 16) | (low & 0x7ff);
    return 0;
}

