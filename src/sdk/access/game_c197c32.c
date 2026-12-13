/* @unit 0c197c32-0c197c58 @fill 00 */

int net_invoke_complete_callback(short first, int (*callback)(int, int, int), short second, short third)
{
    int result = callback(second, first, third);
    return result;
}
