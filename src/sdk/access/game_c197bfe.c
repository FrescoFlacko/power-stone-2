/* @unit 0c197bfe-0c197c16 @fill 00 */

int net_invoke_read_callback(short first, int (*callback)(int, int), short second)
{
    return callback(second, first);
}
