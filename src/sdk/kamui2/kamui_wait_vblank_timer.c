/* @unit 0c2ca9e0-0c2caa70 @fill 00 @poolalign 32 */
extern int kamui_read_register(unsigned int reg);
#define WORD(a) (*(volatile unsigned int *)(a))

int kmyWaitVBlank(void)
{
    unsigned int start = WORD(0xffd8000c);
    int timed_out = 1;
    int completed = 0;

    if (start - WORD(0xffd8000c) < 15625) {
        do {
            unsigned int line = kamui_read_register(268);
            if ((line & 8192) == 0) {
                (&timed_out)[0] = completed;
                break;
            }
        } while (start - WORD(0xffd8000c) < 15625);
    }
    if ((&timed_out)[0] == completed) {
        if (start - WORD(0xffd8000c) < 15625) {
            do {
                unsigned int line = kamui_read_register(268);
                if ((line & 8192) != 0)
                    break;
            } while (start - WORD(0xffd8000c) < 15625);
        }
    }
    return 0;
}
