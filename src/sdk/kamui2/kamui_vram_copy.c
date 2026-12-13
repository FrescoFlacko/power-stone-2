/* @unit 0c2df400-0c2df44c @fill 00 @poolalign 32 */
void kamui_mem_copy(void *destination, const void *source, unsigned int bytes);

int kamui_copy_to_vram(unsigned int destination, const void *source, unsigned int bytes)
{
    if (bytes == 0)
        return 0xEEEE;
    kamui_mem_copy((void *)(0xA5000000u + destination), source, bytes);
    return 0;
}
