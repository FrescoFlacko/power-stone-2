/* @unit 0c2c6c60-0c2c6d40 @fill 00 @poolalign 32 */
extern int kmytex_TXalloc(int, int, int, int);
extern int kmytex_TXalloc2(int, int, int, int);
extern int kmytex_fb_work;
extern int kmytex_GetfreememEx(unsigned int *, unsigned int *);

int kmyAllocateArea(int flags, int width, int height)
{
    int area;
    int result;
    unsigned int first, second;

    area = 0;
    if ((flags & 2) != 0) {
        area = 2;
    }
    if (kmytex_fb_work == 1) {
        if ((flags & 1) != 0) {
            result = kmytex_TXalloc2(area, width, height, 0);
        } else {
            result = kmytex_TXalloc(area, width, height, 0);
        }
        /* SHC's value-use at this join preserves the original call registers. */
        (void)result;
    } else {
        kmytex_GetfreememEx(&first, &second);
        if (first < second) {
            if ((flags & 1) != 0) {
                result = kmytex_TXalloc2(area, width, height, 1);
            } else {
                result = kmytex_TXalloc(area, width, height, 1);
            }
        } else {
            if ((flags & 1) != 0) {
                result = kmytex_TXalloc2(area, width, height, 0);
            } else {
                result = kmytex_TXalloc(area, width, height, 0);
            }
        }
    }
    return result;
}
