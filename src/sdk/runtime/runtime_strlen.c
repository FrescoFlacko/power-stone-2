/* @unit 0c187d88-0c187d98 @fill 00 */
int strlen(int string)
{
    int length = 0;
    while (*(signed char *)string++) ++length;
    return length;
}
