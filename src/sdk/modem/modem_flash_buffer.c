/* @unit 0c2fa4c4-0c2fa4f4 @fill 00 */

#define FLASH_BUFFER ((unsigned char *)0x0c8e0100)

void modem_flash_write_byte(unsigned char value, unsigned short offset)
{
    FLASH_BUFFER[offset] = value;
}

void modem_flash_read_bytes(int offset, int size, unsigned char *out)
{
    int count;

    unsigned short i = 0;

    offset = (int)(FLASH_BUFFER + (unsigned short)offset);
    if ((count = (unsigned short)size) > 0) {
        do {
            *out = *(unsigned char *)offset;
            ++offset;
            ++out;
        } while (++i < count);
    }
}

int modem_flash_commit(void)
{
    return 1;
}
