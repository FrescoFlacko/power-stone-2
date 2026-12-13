/* @unit 0c2b7cc0-0c2b7d20 @fill 00 @poolalign 32 */
int kmtex_ConfirmSmallVQ(int);
int kmyFreeSmallVQArea(int, int);
int kmyFreeArea(int);

int kmFreeTexture(int a4)
{
    int t1;
    int t6;

    if ((unsigned short)(*(int *)((a4 + 0x0))) == 3) {
        t1 = kmtex_ConfirmSmallVQ(a4);
        t6 = (kmyFreeSmallVQArea(t1, (*(int *)((a4 + 0x1C)))));
    } else {
        t6 = (kmyFreeArea((*(int *)((a4 + 0x1C)))));
    }
    return t6;
}
