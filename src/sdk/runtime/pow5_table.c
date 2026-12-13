/* @unit 0c1a32c0-0c1a32e4 @fill 00 */
extern int memcpy(int, int, int);
extern unsigned char runtime_pow5_table[];
int _pow5(int index, int result)
{
    return memcpy(result, ((index << 2) << 1) + (int)runtime_pow5_table, 8);
}
