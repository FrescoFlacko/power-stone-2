/* @unit 0c198bb0-0c198f00 @fill 00 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef struct _AT_Vptr {
    Uint32 buff;
    Uint8 type;
} AT_Vptr;
struct memory_pool;
extern Uint8 *access_memory_pool_buffer;
extern struct memory_pool *access_memory_pools;
extern Uint8 access_memory_pool_page_count;
struct pool_fragment {
    Sint16 owner;
    Uint16 offset;
    Uint16 size;
};
struct memory_pool {
    Uint8 *base;
    Sint32 unowned_fragments;
    Sint32 free_size;
    struct pool_fragment fragments[8];
};
extern Uint32 access_memory_pool_page_size;
extern Uint8 *access_memory_pool_cursor;
int access_mp_init(void);
int access_mp_alloc(AT_Vptr *pointer, int size, int kind);
int access_mp_free(AT_Vptr *pointer);

int access_mp_init(void)
{
    unsigned int page;
    unsigned int index;
    struct memory_pool *pool;
    access_memory_pool_cursor = access_memory_pool_buffer;
    for (page = 0; page < access_memory_pool_page_count; page++) {
        pool = &access_memory_pools[page];
        pool->base = access_memory_pool_cursor;
        access_memory_pool_cursor += (Uint16)access_memory_pool_page_size;
        pool->unowned_fragments = ((int)(sizeof(access_memory_pools->fragments) / sizeof(access_memory_pools->fragments[0])));
        pool->free_size = access_memory_pool_page_size;
        pool->fragments[0].owner = (-1);
        pool->fragments[0].offset = 0;
        pool->fragments[0].size = access_memory_pool_page_size;
        for (index = 1; index < ((int)(sizeof(access_memory_pools->fragments) / sizeof(access_memory_pools->fragments[0]))); index++) {
            pool->fragments[index].owner = 0;
            pool->fragments[index].offset = access_memory_pool_page_size;
            pool->fragments[index].size = 0;
        }
    }
    return 0;
}

int access_mp_alloc(AT_Vptr *pointer, int size, int kind)
{
    unsigned int page;
    int index;
    struct memory_pool *pool;
    if (size < 1024) {
        size = 1024;
    }
    for (page = 0; page < access_memory_pool_page_count; page++) {
        pool = &access_memory_pools[page];
        if (pool->unowned_fragments == 0 || size > pool->free_size) {
            continue;
        }
        for (index = 0; index < ((int)(sizeof(access_memory_pools->fragments) / sizeof(access_memory_pools->fragments[0]))); index++) {
            if (pool->fragments[index].owner == 0) {
                continue;
            }
            if (pool->fragments[index].owner == (-1) &&
                pool->fragments[index].size >= (unsigned int)size) {
                pointer->buff = ((Uint32)page << 24) +
                                ((Uint32)index << 16);
                pointer->type = 2;
                pool->fragments[index].owner = kind;
                if (index + 1 < ((int)(sizeof(access_memory_pools->fragments) / sizeof(access_memory_pools->fragments[0]))) &&
                    pool->fragments[index].size - size != 0) {
                    if (pool->fragments[index + 1].owner == 0) {
                        pool->fragments[index + 1].offset =
                            pool->fragments[index].offset + size;
                        pool->fragments[index + 1].size =
                            pool->fragments[index].size - size;
                        pool->fragments[index + 1].owner = (-1);
                        pool->fragments[index].size = size;
                    } else {
                    }
                }
                pool->unowned_fragments--;
                pool->free_size -= pool->fragments[index].size;
                return 0;
            }
        }
    }
    if (kind == 1) {
    } else if (kind == 2) {
    }
    return -1;
}

int access_mp_free(AT_Vptr *pointer)
{
    unsigned int page;
    int index;
    int next;
    int prev;
    struct memory_pool *pool;
    page = pointer->buff >> 24;
    index = (Uint8)(pointer->buff >> 16);
    if (page > access_memory_pool_page_count || index > ((int)(sizeof(access_memory_pools->fragments) / sizeof(access_memory_pools->fragments[0])))) {
        return -1;
    }
    pool = &access_memory_pools[page];
    if (pool->fragments[index].owner == (-1)) {
        return -1;
    }
    pool->fragments[index].owner = (-1);
    pool->unowned_fragments++;
    pool->free_size += pool->fragments[index].size;
    if (index == ((int)(sizeof(access_memory_pools->fragments) / sizeof(access_memory_pools->fragments[0]))) - 1 ||
        pool->fragments[index + 1].owner != (-1)) {
        next = index;
    } else {
        next = index + 1;
    }
    for (prev = next - 1; prev >= 0 && pool->fragments[prev].owner <= 0;
         next--, prev--) {
        if (pool->fragments[prev].owner == 0) {
            pool->fragments[prev].owner = (-1);
            pool->fragments[next].owner = 0;
            pool->fragments[prev].offset = pool->fragments[next].offset;
            pool->fragments[prev].size = pool->fragments[next].size;
            pool->fragments[next].offset += pool->fragments[prev].size;
            pool->fragments[next].size = 0;
        } else if (pool->fragments[prev].owner == (-1)) {
            pool->fragments[next].owner = 0;
            pool->fragments[prev].size += pool->fragments[next].size;
            pool->fragments[next].size = 0;
            pool->fragments[next].offset =
                pool->fragments[prev].offset + pool->fragments[prev].size;
        } else {
            break;
        }
    }
    return 0;
}
