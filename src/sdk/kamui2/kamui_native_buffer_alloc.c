/* @unit 0c2def60-0c2defc8 @fill 00 */
int kamui_allocate_absolute_texture(int region, unsigned int bytes, unsigned int *address);
unsigned int kmyConvertAddress64to32(unsigned int address);

int kamui_allocate_native_buffer(unsigned int bytes, unsigned int *first, unsigned int *second)
{
    int result;
    while (0U) {}
    bytes = ((bytes & 31) == 0) ? bytes : ((bytes + 32) & ~31u);
    *first = 0;
    result = kamui_allocate_absolute_texture(2, bytes * 2, first);
    if (result == 0) {
        unsigned int address = *first;
        *first = kmyConvertAddress64to32(address);
        *second = kmyConvertAddress64to32(address + 4);
    }
    return result;
}
