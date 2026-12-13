/* @unit 0c2b5ac0-0c2b5b00 @fill 00 @poolalign 32 */
typedef struct { int w[4]; } Stk4;
extern int kamui_fog_color;
extern volatile int kamui_fog_flags;
int kmSetFogTableColor(Stk4 color)
{
    kamui_fog_color = color.w[0];
    kamui_fog_flags |= 1;
    return 0;
}
