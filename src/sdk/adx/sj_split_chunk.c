/* @unit 0c2c6be4-0c2c6c20 @fill 00 */
typedef struct {
    char *data;
    int size;
} Chunk;
/* manual: copy and split a typed chunk while retaining the original alias-sensitive reloads. */
void SJ_SplitChunk(Chunk *source, int size, Chunk *head, Chunk *tail)
{
    *head = *source;
    tail->size = head->size;
    if (head->size > size)
        head->size = size;
    tail->data = head->data + head->size;
    tail->size -= head->size;
}
