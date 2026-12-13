/* @unit 0c2b7d60-0c2b7da0 @fill 00 @poolalign 32 */
extern int kmyGetFreeSize(int, int);
int kamui_get_free_texture_mem(int first, int second)
{
    int result;
    result = kmyGetFreeSize(first, second);
    return result;
}
