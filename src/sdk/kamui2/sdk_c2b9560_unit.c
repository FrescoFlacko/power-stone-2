/* @unit 0c2b9560-0c2b95a0 @fill 00 @poolalign 32 */
/* Hardware and driver helper. */
typedef struct { int color; } BorderColor;

int kmSetBorderColor(BorderColor s)
{
    kmySetBorderColor(s.color);
    return 0x0;
}
