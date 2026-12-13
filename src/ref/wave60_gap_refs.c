/* Behavior references for SH-4 entries recovered from Wave 60 inventory gaps. */

extern int modem_scm_main_init(void);
extern void modem_scm_main_core(void);

extern unsigned int render_record_last_node_value(const unsigned int *record);

void render_copy_aligned_words(void *destination, const void *source, unsigned int bytes)
{
    unsigned int *output = destination;
    const unsigned int *input = source;
    unsigned int count;

    if (bytes == 0)
        return;

    if ((((unsigned int)destination | (unsigned int)source | bytes) & 7u) == 0) {
        count = bytes >> 3;
        do {
            unsigned int low = input[0];
            unsigned int high = input[1];

            output[0] = low;
            output[1] = high;
            input += 2;
            output += 2;
        } while (--count != 0);
    } else {
        count = bytes >> 2;
        do {
            *output++ = *input++;
        } while (--count != 0);
    }
}

/* MOVCA.L allocates a cache line as part of the store. */
#pragma inline_asm(cache_allocate_store)
static void cache_allocate_store(unsigned int *address, unsigned int value)
{
    MOV R5,R0
    MOVCA.L R0,@R4
}

void shinobi_cache_movcal(unsigned int *address, unsigned int value)
{
    cache_allocate_store(address, value);
}

extern void modem_scm_main_2(void);
