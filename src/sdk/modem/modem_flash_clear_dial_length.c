/* @unit 0c2f29c8-0c2f2a44 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;

extern void modem_flash_read_bytes(Uint16 offset, Uint16 count, Uint8 *buf);
extern void modem_flash_write_byte(Uint8 data, Uint16 offset);
extern int modem_flash_commit(void);

void modem_flash_clear_signature(void)
{
    Uint8 offset = 0;

    while (offset < 0 + 4) {
        modem_flash_write_byte(0xff, offset++);
    }
    modem_flash_commit();
}

unsigned short modem_flash_dial_string_length(unsigned char slot)
{
    Uint16 start;
    Uint16 end;
    int index;

    modem_flash_read_bytes(((index = slot) << 1) + 12, 2, (Uint8 *)&start);
    modem_flash_read_bytes(((index + 1) * 2) + 12, 2, (Uint8 *)&end);
    return end - start;
}
