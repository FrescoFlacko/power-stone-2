/* @unit 0c2df3a0-0c2df400 @fill 00 @poolalign 32 */
typedef struct { int w[3]; } Stk3;
typedef struct { int w[5]; } Stk5;
int kamui_mem_copy(int, int, int);
int kmyCopyFromTexture(int a4, int a5, int a6)
{
    if (a6 == 0) {
        return 0xEEEE;
    }
    kamui_mem_copy(a4, (a5 + 0xA4000000), a6);
    return 0x0;
}
