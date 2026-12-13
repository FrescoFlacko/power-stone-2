/* @unit 0c197c58-0c197c6e */
void network_dispatch_socket_event(short first, void (*function)(int, int), short second)
{
    function(first, second);
}
