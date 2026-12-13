/* @unit 0c197bcc-0c197bfe @fill EE */
typedef int (*DrawCallback)(int, int, int, int, int);
int net_invoke_accept_callback(short y, DrawCallback callback, short x, int color,
                 unsigned short width, unsigned short height)
{
    return ((int (*)(int, int, int, int, int))callback)(x, y, color, width, height);
}
