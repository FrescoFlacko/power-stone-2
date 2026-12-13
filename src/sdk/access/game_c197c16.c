/* @unit 0c197c16-0c197c32 @fill 00 */


int net_invoke_send_callback(short first, int (*callback)(int,int,void *), short second, void *context)
{
    return callback((short)second,(short)first,context);
}
