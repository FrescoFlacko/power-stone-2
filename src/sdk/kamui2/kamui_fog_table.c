/* @unit 0c2b5b00-0c2b5b80 @fill 00 @poolalign 32 */
typedef struct { unsigned int entry[128]; } KamuiFogTable;
extern volatile KamuiFogTable kamui_fog_table;
extern volatile unsigned int km_fog_flags;

/* Kamui: quantise the 128 fog-table samples into byte pairs (each entry holds a sample and its successor). */
int kmSetFogTable(float *table)
{
    int i, prev, cur;

    i = 128;
    cur = (int)(table[127] * 255.0f) & 255;
    do {
        i--;
        prev = cur;
        cur = (int)(table[i] * 255.0f) & 255;
        {
            unsigned int packed = ((cur << 8) | prev) & 0xffffu;
            kamui_fog_table.entry[i] = packed;
        }
    } while (i != 0);
    km_fog_flags |= 4;
    return 0;
}
