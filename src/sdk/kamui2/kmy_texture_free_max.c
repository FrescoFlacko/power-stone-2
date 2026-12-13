/* @unit 0c2e31e0-0c2e32a0 @fill 00 @poolalign 32 */
typedef struct TextureBlock {
    int unknown[2];
    struct TextureBlock *next;
    int unknown_c;
    unsigned int size;
} TextureBlock;
extern TextureBlock texture_free_list_a, texture_free_list_b;
int kmytex_GetfreememEx(unsigned int *first, unsigned int *second)
{
    register TextureBlock *block = &texture_free_list_a;
    unsigned int max_b = 0;
    unsigned int max_a;
    block = block->next;
    max_a = max_b;
    if (block) do {
        if (block->size > max_a) max_a = block->size;
        block = block->next;
    } while (block);
    block = &texture_free_list_b;
    block = block->next;
    if (block) do {
        if (block->size > max_b) max_b = block->size;
        block = block->next;
    } while (block);
    *first = max_a;
    *second = max_b;
    return 0;
}
