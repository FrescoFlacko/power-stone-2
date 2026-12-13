/* @unit 0c2e27a0-0c2e2840 @fill 00 @poolalign 32 */
int kmiWriteRegister(int reg, unsigned int value);

int kmyCopyPaletteData(int first, unsigned int *colors, int count)
{
    int result = 0;
    if (count <= 0)
        goto invalid;
    if (first + count > 1024)
        goto invalid;
    if (first < 0)
        goto invalid;
    {
        int i;
        for (i = 0; i < count; i++) {
            kmiWriteRegister(0x1000 + (first + i) * 4, colors[i]);
        }
    }
    goto done;
invalid:
    result = 18;
done:
    return result;
}

int kmyWritePaletteDMA(void)
{
    return 0xEEEE;
}
