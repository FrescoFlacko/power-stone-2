/* @unit 0c0d0238-0c0d0488 @fill 00 -extra=a=400 */
extern int rand(void);
extern void *memset(void *, int, unsigned int);

typedef struct {
    char pad[0x423];
    signed char slot_id;
} ItemObject;

typedef struct {
    signed char active;
    signed char id;
    char reserved[2];
    ItemObject *object;
    short timer;
} ItemSlot;

typedef struct {
    char reserved[0x59c];
    void *stage;
    int kinds[30];
    int available;
    int total;
    char reserved2[2];
    signed char queued;
    signed char queue[9];
    ItemSlot slots[16];
} ItemPool;

extern ItemPool stage_control;
#define pool stage_control

int stage_item_pool_pop_queued(void)
{
    if (pool.queued > 0) {
        pool.queued--;
        return pool.queue[pool.queued];
    }
    return -1;
}

void stage_item_pool_init(void *stage)
{
    int i;
    pool.available = 0;
    pool.total = 0;
    pool.stage = stage;
    memset(pool.slots, 0, sizeof(pool.slots));
    for (i = 0; i < 16; i++) {
        pool.slots[i].active = 0;
        pool.slots[i].id = -1;
    }
}

void stage_item_pool_clear_slots(void)
{
    int i;
    pool.available = 0;
    pool.total = 0;
    memset(pool.slots, 0, sizeof(pool.slots));
    for (i = 0; i < 16; i++) {
        pool.slots[i].active = 0;
        pool.slots[i].id = -1;
    }
}

void stage_item_pool_shuffle_kinds(void)
{
    int index;
    for (index = pool.available; index < pool.total; ++index) {
        int other = pool.available + rand() % (pool.total - pool.available - 1);
        int kind = pool.kinds[index];
        pool.kinds[index] = pool.kinds[other];
        pool.kinds[other] = kind;
    }
}

void stage_item_pool_add_kind_range(int first, int last)
{
    int i;
    for (i = first; i <= last; ++i) {
        pool.kinds[pool.total] = i;
        ++pool.total;
    }
    stage_item_pool_shuffle_kinds();
}

void stage_item_pool_remove_kind_range(int first, int last)
{
    int id, index, i;
    for (id = first; id <= last; ++id) {
        for (index = 0; index < pool.total; ++index) {
            if (pool.kinds[index] == id) {
                if (index < pool.available) {
                    --pool.available;
                    pool.kinds[index] = pool.kinds[pool.available];
                    --pool.total;
                    pool.kinds[pool.available] = pool.kinds[pool.total];
                } else {
                    --pool.total;
                    pool.kinds[index] = pool.kinds[pool.total];
                }
                break;
            }
        }
        for (i = 0; i < 16; ++i) {
            ItemSlot *slot = &pool.slots[i];
            if (slot->id == id) {
                slot->object->slot_id = -1;
                slot->active = 0;
                slot->id = -1;
                slot->object = 0;
                slot->timer = 0;
                break;
            }
        }
    }
}
