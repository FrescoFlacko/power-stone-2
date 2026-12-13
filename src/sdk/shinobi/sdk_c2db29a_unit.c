/* @unit 0c2db29a-0c2db2a0 @fill 00 */
/* Existing proven C, grouped in original address order. */
void vmsfs_setword_little(int a4, int a5, int a6)
{
    *(unsigned short *)(((a4 + a5) + 0x0)) = a6;
}
