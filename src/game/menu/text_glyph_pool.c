/* @unit 0c057cb4-0c057de0 @fill 00 -extra=a=400 */
extern void *memset(void *dst, int value, unsigned int size);
typedef struct {
    int a, b;
    int *tables;
} FontBank;
extern FontBank ui_texture_bank;
extern int sprite_glyph_queue_count;
extern int sprite_glyph_queue_saved_count;
extern char sprite_glyph_queue[];

void text_glyph_pool_reset(void)
{
    sprite_glyph_queue_count = sprite_glyph_queue_saved_count = 0;
    memset(sprite_glyph_queue, 0, 0x4200);
}

void FUN_0c057cc8(void)
{
    sprite_glyph_queue_count = 0;
}

void FUN_0c057cd0(void)
{
    sprite_glyph_queue_count = 192;
}

int text_glyph_pool_alloc(void)
{
    if (sprite_glyph_queue_count < 192)
        return (int)&sprite_glyph_queue[sprite_glyph_queue_count++ * 88];
    return 0;
}

void text_glyph_queue_string(float *layout, signed char *text)
{
    FontBank *bank = &ui_texture_bank;
    float x = layout[0];
    float advance = layout[1];
    float width, height, depth;
    int font;
    float fontf;
    signed char glyph;
    depth = layout[2];
    fontf = layout[4];
    width = layout[5];
    height = layout[6];

    for (font = (int)fontf << 2; (glyph = *text) != 0;) {
        switch (glyph) {
        case 32:
            x += advance;
            break;
        case 31:
            x -= advance;
            break;
        default: {
            int object;
            if ((object = text_glyph_pool_alloc()) != 0) {
                *(float *)(object + 12) = x;
                *(float *)(object + 16) = depth;
                *(float *)(object + 20) = 0.1f;
                *(float *)(object + 52) = 1.0f;
                *(int *)(object + 48) = 0;
                *(int *)(object + 60) = 5;
                *(float *)(object + 24) = width;
                *(float *)(object + 28) = height;
                *(int *)(object + 4) = *(int *)(font + (char *)bank->tables) + glyph * 28;
                *(char *)(object + 1) = 0;
                *(char *)object = 0;
            }
            x += advance;
            break;
        }
        }
        text += 1;
    }
    if (0U)
        sprite_glyph_queue[0] = font;
}
