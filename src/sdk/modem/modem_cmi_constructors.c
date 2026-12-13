/* @unit 0c2d8cfc-0c2d8dbc @fill 00 @shc 5.0r26 -extra=a=400 */
#define NULL ((void *)0)
#define TRUE (1)

struct Md {
    union {
        unsigned char byte;
        struct {
            unsigned char lcr : 1;
            unsigned char mcr : 1;
            unsigned char cmd : 1;
            unsigned char prio_sent : 1;
            unsigned char cchar : 1;
            unsigned char : 1;
            unsigned char tx : 1;
            unsigned char rx : 1;
        } bits;
    } value;
    unsigned char *ref;
};

struct cmi_mode {
    union {
        unsigned char byte;
        struct {
            unsigned char : 3;
            unsigned char int_off : 1;
            unsigned char unk_bit3 : 1;
            unsigned char hold_out : 1;
            unsigned char command : 1;
            unsigned char hold_in : 1;
        } bits;
    } value;
    unsigned char *ref;
};

struct SCC_Status {
    union {
        unsigned char byte;
        struct {
            unsigned char : 1;
            unsigned char idle : 1;
            unsigned char : 6;
        } bits;
    } value;
    unsigned char *ref;
};

#pragma inline(Md_ct, cmi_mode_ct)
static struct Md *Md_ct(struct Md *md)
{
    md->ref = &md->value.byte;
    *md->ref = 0;
    return md;
}

static struct cmi_mode *cmi_mode_ct(struct cmi_mode *mode)
{
    mode->ref = &mode->value.byte;
    *mode->ref = 0;
    return mode;
}

struct cmi_cchar {
    union {
        struct {
            unsigned char ch;
            unsigned char flags;
        } bytes;
        struct {
            unsigned short end : 1;
            unsigned short reject : 1;
            unsigned short : 6;
            unsigned short ch : 8;
        } bits;
    } value;
    unsigned char *ref_0;
    unsigned char *ref_1;
};

union cmi_lcr {
    unsigned char byte;
    struct {
        unsigned char : 2;
        unsigned char parity : 3;
        unsigned char : 3;
    } bits;
};

struct Buffer_Descriptor_Pointer {
    unsigned char rx_index;
    unsigned char tx_index;
    unsigned short rx_count;
    unsigned short unk_4;
    unsigned char unk_6;
    unsigned char unk_7;
};

struct com_memory;

struct CommonMemoryInformation {
    unsigned short unk_0;
    unsigned char unk_2;
    unsigned char unk_3;
    struct com_memory *mem;
    unsigned long mrblr;
    struct cmi_cchar cchar[3];
    struct cmi_mode mode;
    struct Md md_mask;
    union cmi_lcr lcr;
    unsigned char cchar_on;
    struct Buffer_Descriptor_Pointer descriptor;
    struct Buffer_Descriptor_Pointer *bd;
    struct SCC_Status status;
    unsigned char flush_out;
    unsigned char flush_in;
};

void modem_com_memory_interrupt(void);
void modem_bd_pointer_init(struct Buffer_Descriptor_Pointer *bd);

#pragma inline(cmi_cchar_init)
static struct cmi_cchar *cmi_cchar_init(struct cmi_cchar *cchar)
{
    cchar->ref_0 = &cchar->value.bytes.ch;
    cchar->ref_1 = cchar->ref_0;
    cchar->ref_1++;
    return cchar;
}

#pragma inline(cmi_status_init)
static void cmi_status_init(struct SCC_Status *status)
{
    status->ref = &status->value.byte;
}

extern struct CommonMemoryInformation *modem_cmi_construct(struct CommonMemoryInformation *cmi)
{
    cmi_cchar_init(&cmi->cchar[0]);
    cmi_cchar_init(&cmi->cchar[1]);
    cmi_cchar_init(&cmi->cchar[2]);
    cmi_mode_ct(&cmi->mode);
    Md_ct(&cmi->md_mask);
    modem_bd_pointer_init(&cmi->descriptor);
    cmi_status_init(&cmi->status);
    cmi->bd = &cmi->descriptor;
    cmi->unk_0 = 0;
    cmi->unk_2 = 0;
    cmi->unk_3 = 0;
    cmi->mem = NULL;
    *cmi->mode.ref = 0;
    cmi->cchar_on = 0;
    cmi->mode.value.bits.command = 1;
    cmi->lcr.byte = 0;
    cmi->flush_out = 0;
    cmi->flush_in = 0;
    return cmi;
}

void modem_cmi_destruct(void)
{
}

int modem_cmi_send_int_to_device(void)
{
    modem_com_memory_interrupt();
    return TRUE;
}

void modem_bd_pointer_init(struct Buffer_Descriptor_Pointer *bd)
{
    bd->rx_count = 0;
    bd->unk_4 = 0;
    bd->unk_6 = 0;
    bd->unk_7 = 0;
    bd->rx_index = 0;
    bd->tx_index = 0;
}

void modem_bd_pointer_init_tx(struct Buffer_Descriptor_Pointer *bd)
{
    bd->unk_4 = 0;
    bd->unk_7 = 0;
    bd->tx_index = 0;
}
