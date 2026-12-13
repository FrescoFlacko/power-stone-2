/* @unit 0c2f1c8c-0c2f1ea8 @fill 00 */
extern unsigned int adxpd_error_flag;

typedef struct {
    int occupied, index, mode, state;
    int counter, channels, input, count, left, right;
    char history[8];
    short coefficients[2];
} AdxpdSlot;

extern void *memset(void *, int, unsigned int);
extern void ADX_GetCoefficient(int, int, short *, short *);
#define slots ((AdxpdSlot *)0x0c8d9eec)

void adxpd_clear_decoder_slots(void)
{
    memset(slots, 0, sizeof(AdxpdSlot) * 8);
}

AdxpdSlot *ADXPD_Create(void)
{
    register int i;
    register int capacity = 8;
    AdxpdSlot *slot;
    for (i = 0; i < capacity; i++) {
        if (!slots[i].occupied)
            break;
    }
    if (i == 8)
        return 0;
    slot = &slots[i];
    memset(slot, 0, sizeof(*slot));
    slot->occupied = 1;
    slot->index = i;
    slot->mode = 0;
    slot->state = 0;
    ADX_GetCoefficient(500, 44100, &slot->coefficients[0], &slot->coefficients[1]);
    memset(slot->history, 0, sizeof(slot->history));
    return slot;
}

void ADXPD_SetCoef(AdxpdSlot *slot, int rate, int cutoff)
{
    ADX_GetCoefficient(cutoff, rate, &slot->coefficients[0], &slot->coefficients[1]);
}

void ADXPD_Destroy(AdxpdSlot *slot)
{
    if (slot != 0) {
        slot->occupied = 0;
        memset(slot, 0, sizeof(*slot));
    }
}

void ADXPD_SetMode(int a4, int a5)
{
    *(unsigned int *)((a4 + 0x8)) = a5;
}

int ADXPD_GetStat(int a4)
{
    return (*(int *)((a4 + 0xC)));
}

#define I(p,o) (*(int *)((char *)(p)+(o)))
int ADXPD_EntryMono(void *decoder, int input, int count, int left)
{
    if (!I(decoder,12)) {
    I(decoder,20)=1; I(decoder,24)=input; I(decoder,28)=count;
    I(decoder,32)=left; I(decoder,36)=0;
    return 1;
    } else return 0;
}

#define I(p,o) (*(int *)((char *)(p)+(o)))
int ADXPD_EntrySte(void *decoder, int input, int count, int left, int right)
{
    if (!I(decoder,12)) {
    I(decoder,20)=2; I(decoder,24)=input; I(decoder,28)=count;
    I(decoder,32)=left; I(decoder,36)=right;
    return 1;
    } else return 0;
}

typedef struct { int a,b,c,active,counter; } Decoder;
void ADXPD_Start(Decoder *p)
{
    if (p->active==0) { p->counter=0; p->active=1; }
}

void ADXPD_Stop(AdxpdSlot *slot)
{
    slot->state = 0;
    memset(slot->history, 0, sizeof(slot->history));
}

#define Decoder AdxpdResetDecoder
typedef struct { char pad[12]; int state; } Decoder;
void ADXPD_Reset(Decoder *p) { if(p->state==3) p->state=0; }
#undef Decoder

int ADXPD_GetNumBlk(int a4)
{
    return (*(int *)((a4 + 0x10)));
}

void adxpd_error(void)
{
    adxpd_error_flag = 1;
}

extern int ADX_DecodeMonoFloat(unsigned char *, int, short *, short *, short, short);
extern int ADX_DecodeSteFloat(unsigned char *, int, short *, short *, short *, short *, short, short);

void ADXPD_ExecHndl(AdxpdSlot *slot)
{
    if (slot->state == 1)
        slot->state = 2;
    if (slot->state == 2) {
        if (slot->channels == 1) {
            slot->counter = ADX_DecodeMonoFloat((unsigned char *)slot->input, slot->count,
                                               (short *)slot->left, (short *)slot->history,
                                               slot->coefficients[0], slot->coefficients[1]);
        } else {
            if ((slot->counter = ADX_DecodeSteFloat((unsigned char *)slot->input, slot->count,
                                                 (short *)slot->left, (short *)slot->history,
                                                 (short *)slot->right, (short *)&slot->history[4],
                                                 slot->coefficients[0], slot->coefficients[1])) % 2 == 1)
                adxpd_error();
        }
        slot->state = 3;
    }
}

extern AdxpdSlot adxpd_decoder_slots[8];

void ADXPD_ExecServer(void)
{
    register AdxpdSlot *cur = adxpd_decoder_slots;
    register AdxpdSlot *slot = cur;
    register AdxpdSlot *end = (AdxpdSlot *)(sizeof(AdxpdSlot[8]) + (unsigned int)cur);
    do {
        cur = slot;
        if (cur->occupied == 1)
            ADXPD_ExecHndl(cur);
        slot++;
    } while (slot < end);
}
