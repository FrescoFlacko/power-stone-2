/* @unit 0c2c6c20-0c2c6c60 @fill 00 @poolalign 32 */
/* This SDK object aligns its final literal pool to 32 bytes; the following gap is zero-filled. */
#define KMI_REGISTER_BASE 0xa05f8000
int kmiWriteRegister(int offset, unsigned int value)
{
    *(volatile unsigned int *)(KMI_REGISTER_BASE + offset) = value;
    return 1;
}

int kamui_read_register(int offset)
{
    return *(volatile int *)(KMI_REGISTER_BASE + offset);
}
