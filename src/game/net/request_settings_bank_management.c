/* @unit 0c02fd44-0c02fe7c @fill 00 -extra=a=400 */
typedef struct {
    int w[10];
} Block;
typedef struct {
    int head;
    Block block;
    char rest[352 - 44];
} Slot;
typedef struct {
    char pad[152];
    Slot slot[2];
    int tail;
} Bank;
extern Bank request_settings_front_banks[];
extern Bank request_settings_back_banks[];
extern Block request_settings_saved_slots[];
extern Block request_settings[];
#define front request_settings_front_banks
#define back request_settings_back_banks
#define saved request_settings_saved_slots

int request_settings_rotate_banks(void)
{
    int i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            request_settings[i * 2 + j] = back[i].slot[j].block;
            back[i].slot[j].block = front[i].slot[j].block;
            front[i].slot[j].block = saved[i * 2 + j];
        }
    }
    return 1;
}

void request_settings_apply_bank_rotation(void)
{
    int result = request_settings_rotate_banks();
    (void)result;
}

int request_settings_clear_banks(void)
{
    Bank *p;
    int j;
    unsigned int k;
    unsigned int stride;
    {
        unsigned int base = (unsigned int)front;
        unsigned int address;
        j = 0;
        address = 152;
        address = address + base;
        stride = sizeof(Bank);
        for (; j < 2; j++, address += sizeof(Slot)) {
            char *q = (char *)address;
            for (k = 0; k < stride;) {
                ++k;
                *q++ = 0;
            }
        }
    }
    {
        Bank *head = back;
        for (p = head; p < head + 2; p = (Bank *)((unsigned char *)p + stride)) {
            for (j = 0; j < 2; j++) {
                char *q = (char *)p->slot + j * sizeof(Slot);
                for (k = 0; k < stride; k++)
                    *q++ = 0;
            }
        }
    }
    return 0;
}

void request_settings_bank_noop(void)
{
}

int request_settings_zero_query_a(void)
{
    return 0x0;
}

int request_settings_zero_query_b(void)
{
    return 0x0;
}

int request_settings_default_query(void)
{
    return 0x0;
}
