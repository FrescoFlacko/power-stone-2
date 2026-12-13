/* @unit 0c03f444-0c03f4d4 @fill 00 -extra=a=400 */
int object_list_insert_end(int, int);
void object_destroy_and_unlink(int);
int model_attach_subpart_pool_a(int, int);
extern int (*object_create_initializers[])(int, int);
char *object_create_with_initializer(int kind, int type, int flags)
{
    int object;
    int status;
    object = object_list_insert_end(kind, 1);
    if (object == 0)
        return 0;
    status = object_create_initializers[type](object, flags);
    if (status == 0) {
        object_destroy_and_unlink(object);
        return 0;
    }
    return (char *)object;
}
char *object_create_with_attachment(int kind, int type, int flags, int attachment)
{
    int object;
    int status;
    object = (int)object_create_with_initializer(kind, type, flags);
    if (object == 0)
        return 0;
    status = model_attach_subpart_pool_a(object, attachment);
    if (status == 0) {
        object_destroy_and_unlink(object);
        return 0;
    }
    return (char *)object;
}
