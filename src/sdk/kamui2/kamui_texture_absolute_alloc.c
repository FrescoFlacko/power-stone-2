/* @unit 0c2f1f20-0c2f1f48 @fill 00 @poolalign 32 */
extern unsigned int kamui_texture_bank_boundary;
extern int kmytex_ABSalloc(unsigned int, unsigned int, unsigned int *, short);

unsigned int kamui_allocate_absolute_texture(unsigned int flags, unsigned int size, unsigned int *address)
{
    unsigned int start = *address;
    if (start < kamui_texture_bank_boundary)
        return kmytex_ABSalloc(flags, size, address, 0);
    else
        return kmytex_ABSalloc(flags, size, address, 1);
}
