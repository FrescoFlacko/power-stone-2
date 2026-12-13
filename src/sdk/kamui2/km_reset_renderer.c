/* @unit 0c2e33a0-0c2e3400 @fill 00 @poolalign 32 */
int kmiQueryFinishAllPacket(void);
int kmyResetRenderer(void);
int kmyResetTA(void);
int kmResetRenderer(void);
int kmResetRenderer(void)
{
    while (kmiQueryFinishAllPacket() != 0) {
    }
    kmyResetRenderer();
    kmyResetTA();
    return 0;
}
