/* @unit 0c18da38-0c18df5c @fill 00 */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef struct _AT_Vptr {
    Uint32 buff;
    Uint8 type;
} AT_Vptr;
typedef struct {
    Sint16 len;
    AT_Vptr vptr;
} AT_VptrArray;
typedef struct _AT_MaxBuffs {
    Sint32 bufnum;
    Sint32 total_len;
    AT_VptrArray buffers[12];
} AT_MaxBuffs;
struct memory_pool;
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
typedef unsigned long size_t;
extern void *memcpy(void *s1, const void *s2, size_t n);
struct buffer_slot {
    AT_MaxBuffs buffers;
    Uint8 in_use;
};
extern struct buffer_slot access_os_buffer_slots[5];
extern struct memory_pool *access_memory_pools[1];
int access_os_init(void);
AT_MaxBuffs *access_os_alloc_buffs(void);
void access_os_free_buffs(AT_MaxBuffs *buffs);
unsigned int access_os_htonl(unsigned int value);
unsigned short access_os_htons(unsigned short value);
void access_os_vmemcpy(AT_Vptr *destination, AT_Vptr *source, unsigned short size);

int access_os_init(void)
{
    Sint32 index;
    for (index = 0; index < 5; index++) {
        access_os_buffer_slots[index].in_use = 0;
    }
    return 0;
}

AT_MaxBuffs *access_os_alloc_buffs(void)
{
    Sint32 index;
    for (index = 0; index < 5; index++) {
        if (!access_os_buffer_slots[index].in_use) {
            access_os_buffer_slots[index].in_use = 1;
            return &access_os_buffer_slots[index].buffers;
        }
    }
    return ((void *)0);
}

void access_os_free_buffs(AT_MaxBuffs *buffs)
{
    struct buffer_slot *slot;
    Sint32 index;
    for (index = 0; index < 5; index++) {
        slot = &access_os_buffer_slots[index];
        if (&slot->buffers == buffs) {
            access_os_buffer_slots[index].in_use = 0;
            return;
        }
    }
}

unsigned int access_os_htonl(unsigned int value)
{
    return ((value & 0xff) << 24) | ((value & 0xff00) << 8) |
           ((value & 0xff0000) >> 8) | ((value & 0xff000000) >> 24);
}

unsigned short access_os_htons(unsigned short value)
{
    return ((value & 0xff) << 8) | ((value & 0xff00) >> 8);
}

void access_os_vmemcpy(AT_Vptr *destination, AT_Vptr *source, unsigned short size)
{
    Uint32 source_address;
    Uint32 destination_address;
    switch (((Sint8)(source)->type)) {
    case 1:
        if (0) {
            destination->type = 2;
        }
        switch (((Sint8)(destination)->type)) {
        case 1:
            memcpy((void *)destination->buff, (void *)source->buff, size);
            break;
        case 2: {
            Uint32 encoded;
            Sint32 pool_index;
            Uint32 fragment_index;
            encoded = destination->buff;
            pool_index = (encoded & 0xff000000) >> 24;
            fragment_index = (encoded & 0x00ff0000) >> 16;
            destination_address = (Uint32)(*access_memory_pools)[pool_index].base;
            destination_address +=
                (*access_memory_pools)[pool_index].fragments[fragment_index].offset +
                (encoded & 0x0000ffff);
        }
            memcpy((void *)destination_address, (void *)source->buff, size);
            break;
        case 3:
            memcpy((void *)destination->buff, (void *)source->buff, size);
            break;
        }
        break;
    case 2:
        if (0) {
            destination->type = 3;
        }
        switch (((Sint8)(destination)->type)) {
        case 1: {
            Uint32 encoded;
            Sint32 pool_index;
            Uint32 fragment_index;
            encoded = source->buff;
            pool_index = (encoded & 0xff000000) >> 24;
            fragment_index = (encoded & 0x00ff0000) >> 16;
            if (0) {
                fragment_index = fragment_index + encoded;
            }
            source_address = (Uint32)(*access_memory_pools)[pool_index].base;
            source_address +=
                (*access_memory_pools)[pool_index].fragments[fragment_index].offset +
                (encoded & 0x0000ffff);
        }
            memcpy((void *)destination->buff, (void *)source_address, size);
            break;
        case 2: {
            Uint32 encoded;
            Sint32 pool_index;
            Uint32 fragment_index;
            encoded = source->buff;
            if (0) {
                encoded = encoded & 0xff000000;
            }
            pool_index = (encoded & 0xff000000) >> 24;
            fragment_index = (encoded & 0x00ff0000) >> 16;
            source_address = (Uint32)(*access_memory_pools)[pool_index].base;
            source_address +=
                (*access_memory_pools)[pool_index].fragments[fragment_index].offset +
                (encoded & 0x0000ffff);
        }
            {
                Uint32 encoded;
                Sint32 pool_index;
                Uint32 fragment_index;
                encoded = destination->buff;
                pool_index = (encoded & 0xff000000) >> 24;
                fragment_index =
                    (encoded & 0x00ff0000) >> 16;
                if (0) {
                    fragment_index = encoded * sizeof(struct memory_pool);
                }
                destination_address = (Uint32)(*access_memory_pools)[pool_index].base;
                destination_address += (*access_memory_pools)[pool_index]
                                           .fragments[fragment_index]
                                           .offset +
                                       (encoded & 0x0000ffff);
            }
            memcpy((void *)destination_address, (void *)source_address, size);
            break;
        case 3: {
            Uint32 encoded;
            Sint32 pool_index;
            Uint32 fragment_index;
            encoded = source->buff;
            pool_index = (encoded & 0xff000000) >> 24;
            fragment_index = (encoded & 0x00ff0000) >> 16;
            source_address = (Uint32)(*access_memory_pools)[pool_index].base;
            source_address +=
                (fragment_index + (*access_memory_pools)[pool_index].fragments)
                    ->offset +
                (encoded & 0x0000ffff);
        }
            memcpy((void *)destination->buff, (void *)source_address, size);
            break;
        }
        break;
    case 3:
        switch (((Sint8)(destination)->type)) {
        case 1:
            memcpy((void *)destination->buff, (void *)source->buff, size);
            break;
        case 2: {
            Uint32 encoded;
            Sint32 pool_index;
            Uint32 fragment_index;
            encoded = destination->buff;
            pool_index = (encoded & 0xff000000) >> 24;
            fragment_index = (encoded & 0x00ff0000) >> 16;
            if (0) {
                encoded = 0;
            }
            destination_address = (Uint32)(*access_memory_pools)[pool_index].base;
            destination_address +=
                (*access_memory_pools)[pool_index].fragments[fragment_index].offset +
                (encoded & 0x0000ffff);
        }
            memcpy((void *)destination_address, (void *)source->buff, size);
            break;
        case 3:
            memcpy((void *)destination->buff, (void *)source->buff, size);
            break;
        }
        break;
    }
}

void access_os_set_vptr_local(AT_Vptr *pointer, void *address)
{
    pointer->buff = (Uint32)address;
    pointer->type = 1;
}

void access_os_set_vptr_external(AT_Vptr *pointer, void *address)
{
    pointer->buff = (Uint32)address;
    pointer->type = 3;
}

void *access_os_get_vptr_local(AT_Vptr *pointer)
{
    return (void *)pointer->buff;
}

typedef struct { int value; signed char kind; } IncCommand;

void access_os_inc_vptr(IncCommand *command, int amount)
{
    switch (command->kind) {
    default:
        return;
    case 1:
        goto odd;
    case 2:
        command->value += amount;
        return;
    case 3:
    odd:
        {
            int tmp = command->value;
            tmp += amount;
            command->value = tmp;
        }
        return;
    }
end:;
}

int access_mp_free(AT_Vptr *pointer);
#define VPTR_TYPE(pointer) ((Sint8)(pointer)->type)
void access_os_sum_words(Uint32 *seed, void *address, short count);

Uint32 access_os_checksum_buffs(unsigned int seed, AT_MaxBuffs *buffs, int reverse)
{
    Uint32 total = seed;

    Sint32 has_high_byte = 0;
    Sint32 count = buffs->bufnum;
    Uint16 high_byte = 0;
    Sint32 index;
    Sint16 length;
    Uint8 *data;
    AT_Vptr *pointer;

    if (reverse == 1) {
        while (count) {
            count--;
            pointer = &buffs->buffers[count].vptr;
            if (VPTR_TYPE(pointer) == 1) {
                data = (Uint8 *)pointer->buff;
            } else if (VPTR_TYPE(pointer) == 2) {
                Uint32 encoded;
                Sint32 pool_index;
                Uint32 fragment_index;
                Uint32 address;
                Uint32 pool_address;
                Uint32 unused;

                encoded = pointer->buff;
                fragment_index = (encoded & 0x00ff0000) >> 16;
                pool_index = (encoded & 0xff000000) >> 24;
                pool_address = sizeof(struct memory_pool);
                address = (Uint32)((struct memory_pool *)(pool_address =
                    (pool_index * pool_address) + (Uint32)*access_memory_pools))->base;
                unused = pool_index ? access_os_buffer_slots->buffers.bufnum : 0;
                unused = access_os_buffer_slots->buffers.bufnum || count;
                address += ((struct memory_pool *)pool_address)->fragments[fragment_index].offset +
                    (encoded & 0x0000ffff);
                data = (Uint8 *)address;
            } else {
                data = (Uint8 *)buffs->buffers[count].vptr.buff;
            }
            length = buffs->buffers[count].len;
            if (has_high_byte) {
                high_byte |= *data;
                data++;
                total += high_byte;
                length--;
            }
            if (length & 1) {
                high_byte = (data[length - 1] << 8) & 0xff00;
                has_high_byte = 1;
                length--;
            } else {
                has_high_byte = 0;
                high_byte = 0;
            }
            length >>= 1;
            access_os_sum_words(&total, data, length);
        }
        if (has_high_byte) {
            total += high_byte;
        }
    } else {
        for (index = 0; index < count; index++) {
            pointer = &buffs->buffers[index].vptr;
            if (VPTR_TYPE(pointer) == 1) {
                data = (Uint8 *)pointer->buff;
            } else if (VPTR_TYPE(pointer) == 2) {
                Uint32 encoded;
                Sint32 pool_index;
                Uint32 fragment_index;
                Uint32 address;
                Uint32 pool_address;
                Uint32 unused;

                encoded = pointer->buff;
                fragment_index = encoded & 0x00ff0000;
                pool_index = (encoded & 0xff000000) >> 24;
                pool_address = sizeof(struct memory_pool);
                pool_address = (Uint32) & (*access_memory_pools)->base + (pool_index * pool_address);
                unused = pool_index ? access_os_buffer_slots->buffers.bufnum : 0;
                address = (Uint32)((struct memory_pool *)pool_address)->base;
                fragment_index >>= 16;
                address += ((struct memory_pool *)pool_address)->fragments[fragment_index].offset +
                    (encoded & 0x0000ffff);
                data = (Uint8 *)address;
            } else {
                data = (Uint8 *)buffs->buffers[index].vptr.buff;
            }
            length = buffs->buffers[index].len;
            if (has_high_byte) {
                high_byte |= *data;
                data++;
                total += high_byte;
                length--;
            }
            if (length & 1) {
                high_byte = (data[length - 1] << 8) & 0xff00;
                has_high_byte = 1;
                length--;
            } else {
                has_high_byte = 0;
                high_byte = 0;
            }
            length >>= 1;
            access_os_sum_words(&total, data, length);
        }
        if (has_high_byte) {
            total += high_byte;
        }
    }
    return total;
}

Sint32 access_os_free_mempool(AT_Vptr *pointer)
{
    if (pointer && VPTR_TYPE(pointer) == 2) {
        if (access_mp_free(pointer) == 0) {
            return 0;
        }
    }
    return -1;
}

void access_os_sum_words(Uint32 *seed, void *address, short count)
{
    Uint8 *data = address;
    Uint32 value = *seed;
    Sint32 index;
    for (index = 0; index < count; index++) {
        value += *data++ << 8;
        value += *data++;
    }
    *seed = value;
}
