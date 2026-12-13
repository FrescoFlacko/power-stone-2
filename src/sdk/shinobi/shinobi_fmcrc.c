/* @unit 0c2db91c-0c2db958 @fill 00 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
typedef int Sint32;
extern const Uint16 fm_crc16_table[256];
unsigned int fmcalccrc(int size, const unsigned char *data);

unsigned int fmcalccrc(int size, const unsigned char *data)
{
    Uint16 crc = 0xffff;
    while (--size >= 0) {
        crc = (crc << 8) ^ fm_crc16_table[(crc >> 8) ^ *data++];
    }
    return ~crc & 0xffffUL;
}
