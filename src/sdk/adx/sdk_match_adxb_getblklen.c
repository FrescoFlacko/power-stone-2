/* @unit 0c2dbc74-0c2dbdc0 @fill 00 */
typedef struct {
    int unk0;
    int stat;
    int adxpd;
    char unkc;
    signed char bps;
    signed char nch;
    signed char blklen;
    int blksmpl;
    int sfreq;
    int totalnumsmpl;
    short cof;
    short unk1e;
    int lpinsnsmpl;
    short numloop;
    short unk26;
    int lpstartpos;
    int lpstartofst;
    int lpendpos;
    int lpendofst;
    int unk38;
    int pcmbuf;
    char unk40[16];
    int data;
    int nblk;
    char unk58[44];
    int unk84;
    int getwrfunc;
    int getwrobj;
    int addwrfunc;
    int addwrobj;
    int unk98;
    int unk9c;
    int unka0;
    int decdtlen;
    short format;
    short subfmt;
} ADXB_OBJ;
typedef ADXB_OBJ *ADXB;

extern void ADXPD_Stop(int adxpd);
extern void ADXPD_Reset(int adxpd);

void ADXB_EntryGetWrFunc(ADXB_OBJ *adxb, int func, int obj)
{
    adxb->getwrfunc = func;
    adxb->getwrobj = obj;
}

void ADXB_EntryAddWrFunc(ADXB_OBJ *adxb, int func, int obj)
{
    adxb->addwrfunc = func;
    adxb->addwrobj = obj;
}

int ADXB_GetPcmBuf(ADXB_OBJ *adxb)
{
    return adxb->pcmbuf;
}

int ADXB_GetFormat(ADXB_OBJ *adxb)
{
    return adxb->format;
}

int ADXB_GetSfreq(ADXB_OBJ *adxb)
{
    return adxb->sfreq;
}

int ADXB_GetNumChan(ADXB_OBJ *adxb)
{
    return adxb->nch;
}

int ADXB_GetOutBps(ADXB_OBJ *adxb)
{
    if (adxb->format != 0) {
        if (adxb->format == 2) {
            if (adxb->subfmt == 2) return 4;
            if (adxb->subfmt == 1) return 8;
        } else if (adxb->format == 1 && adxb->subfmt == 2) {
            return 4;
        }
    }
    return 16;
}

int ADXB_GetBlkSmpl(ADXB_OBJ *adxb)
{
    return adxb->blksmpl;
}

int ADXB_GetBlkLen(ADXB_OBJ *adxb)
{
    return adxb->blklen;
}

int ADXB_GetTotalNumSmpl(ADXB_OBJ *adxb)
{
    return adxb->totalnumsmpl;
}

int ADXB_GetCof(ADXB_OBJ *adxb)
{
    return adxb->cof;
}

int ADXB_GetLpInsNsmpl(ADXB_OBJ *adxb)
{
    return adxb->lpinsnsmpl;
}

int ADXB_GetNumLoop(ADXB_OBJ *adxb)
{
    return adxb->numloop;
}

int ADXB_GetLpStartPos(ADXB_OBJ *adxb)
{
    return adxb->lpstartpos;
}

int ADXB_GetLpStartOfst(ADXB_OBJ *adxb)
{
    return adxb->lpstartofst;
}

int ADXB_GetLpEndPos(ADXB_OBJ *adxb)
{
    return adxb->lpendpos;
}

int ADXB_GetLpEndOfst(ADXB_OBJ *adxb)
{
    return adxb->lpendofst;
}

int ADXB_GetStat(ADXB_OBJ *adxb)
{
    return adxb->stat;
}

void ADXB_EntryData(ADXB_OBJ *adxb, int data, int len)
{
    if (adxb->format == 0) {
        adxb->data = data;
        adxb->nblk = len / adxb->blklen;
    } else {
        adxb->data = data;
        adxb->nblk = len / (adxb->bps / 8 * adxb->nch);
    }
    adxb->unk84 = 0;
    adxb->unka0 = 0;
    adxb->decdtlen = 0;
}

void ADXB_Start(ADXB_OBJ *adxb)
{
    if (adxb->stat == 0) {
        adxb->stat = 1;
    }
}

void ADXB_Stop(ADXB_OBJ *adxb)
{
    ADXPD_Stop(adxb->adxpd);
    adxb->stat = 0;
}

void ADXB_Reset(ADXB_OBJ *adxb)
{
    if (adxb->stat == 3) {
        ADXPD_Reset(adxb->adxpd);
        adxb->unk9c = 0;
        adxb->stat = 0;
    }
}

int ADXB_GetDecDtLen(ADXB_OBJ *adxb)
{
    return adxb->decdtlen;
}
