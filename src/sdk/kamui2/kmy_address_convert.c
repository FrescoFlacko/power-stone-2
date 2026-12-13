/* @unit 0c2f1f60-0c2f1fc0 @fill 00 @poolalign 32 */
int kmyConvertAddress64to32(int address)
{
    unsigned int converted = ((unsigned int)address & ~7u) >> 1;
    converted += address & 3;
    if (address & 4) converted += 0x400000;
    if ((unsigned int)address >= 0x800000) converted += 0x400000;
    return converted;
}
