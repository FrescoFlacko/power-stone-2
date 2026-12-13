/* @unit 0c2b7d20-0c2b7d60 @fill 00 @poolalign 32 */
extern int kmyGarbageCollection(void);
int kamui_garbage_collect_texture(void)
{
    int result;
    result = kmyGarbageCollection();
    return result;
}
