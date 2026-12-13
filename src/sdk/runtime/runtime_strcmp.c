/* @unit 0c187d60-0c187d74 @fill 00 */
extern int runtime_slow_strcmp1(int, int);
int strcmp(int first, int second)
{
    int result = runtime_slow_strcmp1(first, second);
    return result;
}
