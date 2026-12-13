/* @unit 0c2cb780-0c2cb7a4 @fill 00 */
/* Existing proven C, grouped in original address order. */
int kmyiUnloadPVR2Hardware(int a4)
{
    int t0;

    t0 = *(int *)((a4 + 0x8));
    if (t0 != 0) {
        *(unsigned int *)((t0 + 0x18)) = 0x0;
        *(unsigned int *)((t0 + 0x14)) = 0x0;
    }
    return 0x0;
}

int kmyiInitializePVR2Hardware(int a4)
{
    int t0;

    t0 = *(int *)((a4 + 0x8));
    if (t0 != 0) {
        *(unsigned int *)((t0 + 0x18)) = 0x0;
        *(unsigned int *)((t0 + 0x14)) = 0x0;
    }
    return 0x0;
}
