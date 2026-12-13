/* @unit 0c17a5e0-0c17a6d0 @fill EE:00 -align16 */
typedef union {
    unsigned int packed;
    struct {
        unsigned char b, g, r, a;
    } byte;
} KMPackedColor;
extern int kmSetFogDensity(unsigned long value);
extern int kmSetFogTable(float *table);
extern int kmSetFogTableColor(KMPackedColor color);
void render_clear_fog_table(void);
void render_set_fog_color(int color);
void render_set_fog_density_word(int density);
void render_upload_fog_table(float *table);
int render_set_fog_density_float(float density);

void render_clear_fog_table(void)
{
    float table[128];
    float *p;
    p = table;
    do {
        *p++ = 0.0f;
    } while (p < table + 128);
    render_upload_fog_table(table);
}
void render_set_fog_color(int color)
{
    KMPackedColor c;
    int a = (signed char)((unsigned int)color >> 24);
    int r = (short)((unsigned int)color >> 16);
    int g = color >> 8;
    c.byte.a = a;
    c.byte.r = r;
    c.byte.g = g;
    c.byte.b = color;
    kmSetFogTableColor(c);
}
void render_set_fog_density_word(int density)
{
    kmSetFogDensity(density);
}
void render_upload_fog_table(float *table)
{
    kmSetFogTable(table);
}
int render_set_fog_density_float(float density)
{
    int bits = *(int *)&density;
    int exponent = (bits >> 23) - 127;
    int mantissa = (short)((unsigned int)bits >> 16);
    int fraction = mantissa | 0x80;
    unsigned long value;
    mantissa = (unsigned char)fraction;
    if (exponent < 0) {
        mantissa >>= -exponent;
        exponent = 0;
    }
    mantissa <<= 8;
    exponent &= 0xff;
    value = mantissa;
    value |= exponent;
    kmSetFogDensity(value);
    return value;
}
