/* @unit 0c2e23c0-0c2e248c @fill 00 -extra=a=800 -speed */
#pragma inline(get_ok)
static int get_ok(void) { return 0; }
int kmyUseAnotherList(unsigned int *context, int list)
{
    register unsigned int mode = *context;
    int result;
    register int error = 0xeeee;
    register int success = get_ok();

    switch (list) {
    case 0:
        result = error;
        break;
    case 1:
        if (mode & 0x3000) {
            mode &= ~0xb0;
            mode |= 0x40;
            result = success;
        } else {
            result = error;
        }
        break;
    case 2:
        result = error;
        break;
    case 3:
        if (mode & 0x30) {
            mode &= ~0xb000;
            mode |= 0x4000;
            result = success;
        } else {
            result = error;
        }
        break;
    case 4:
        if (mode & 0x300) {
            mode &= ~0x30000;
            mode |= 0x40000;
            result = success;
        } else {
            result = error;
        }
        break;
    default:
        result = error;
        break;
    }
    *context = mode;
    return result;
}
