/* @unit 0c2b4110-0c2b431c @fill 00 */
/* Adapted from the Dreamcast SDK sdk/sofdec/adx_tlk2.c excerpt in the SA2 decomp. */
typedef int Sint32;
typedef unsigned int Uint32;
struct AdxPlayer { char state[2]; char pmode; char align[5]; void *stm; int reserved; void *sjf; };
typedef struct AdxPlayer *ADXT;
typedef void *SJ;
#define NULL 0
#define ADXT_MAX_DATASIZE 0x40000000
#define ADXT_PMODE_MEM 2
#define SWAP32(w) ((((w) >> 24) & 0xff) | (((w) >> 8) & 0xff00) | (((w) << 8) & 0xff0000) | ((w) << 24))
#define ACX_COUNT 1
#define ACX_OFST(no) (((no) + 1) * 2)
extern char adxt_afs_open_error[], adxt_file_open_error[], adxt_memory_open_error[], adxt_archive_open_error[];
extern void ADXT_Stop(ADXT);
extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern int ADXF_GetFileRange(int, int, int *, int *);
extern void *ADXSTM_OpenRange(int, int, void *);
extern void *ADXSTM_OpenFname(const char *, void *);
extern void ADXERR_CallErrFunc(const char *, ...);
extern void adxt_start_stm(ADXT);
extern SJ SJMEM_Create(void *, int);
extern void adxt_start_sj(ADXT, SJ);

void ADXT_StartAfs(struct AdxPlayer *adxt, int patid, int fid)
{
    Sint32 ofst, fnsct;
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    ADXF_GetFileRange(patid, fid, &ofst, &fnsct);
    if ((adxt->stm = ADXSTM_OpenRange(ofst, fnsct, adxt->sjf)) == NULL) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc(adxt_afs_open_error, patid, fid);
    } else {
        adxt_start_stm(adxt);
    }
    ADXCRS_Unlock();
}
void adxt_start_filename(struct AdxPlayer *adxt, char *fname)
{
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    /* @hack spelling: the assignment inside the test, where a statement of
     * its own would do */
    if ((adxt->stm = ADXSTM_OpenFname(fname, adxt->sjf)) == NULL) {
        /* @bug logic: unlocks twice, as cri_adxt.h says (JSR to
         * ADXCRS_Unlock at 0x8c130c66, and JMP at 0x8c130c88) */
        ADXCRS_Unlock();
        ADXERR_CallErrFunc(adxt_file_open_error, fname);
    } else {
        adxt_start_stm(adxt);
    }
    ADXCRS_Unlock();
}

/* SHC places the sized helper directly after this wrapper. The call
 * then falls through after loading the default size. */
static void adxt_start_mem_with_size(ADXT, void *, int);
void adxt_start_memory(struct AdxPlayer *adxt, void *adxdat)
{
    adxt_start_mem_with_size(adxt, adxdat, ADXT_MAX_DATASIZE);
}
static void adxt_start_mem_with_size(struct AdxPlayer *adxt, void *adxdat, int datlen)
{
    SJ sj;

    ADXT_Stop(adxt);
    ADXCRS_Lock();
    sj = SJMEM_Create(adxdat, datlen);
    if (sj == NULL) {
        /* @bug logic: unlocks twice, as cri_adxt.h says (JSR to
         * ADXCRS_Unlock at 0x8c130cb6, and JMP at 0x8c130d1e) */
        ADXCRS_Unlock();
        ADXERR_CallErrFunc(adxt_memory_open_error);
    } else {
        adxt_start_sj(adxt, sj);
        adxt->pmode = ADXT_PMODE_MEM;
    }
    ADXCRS_Unlock();
}

void adxt_start_indexed_memory(struct AdxPlayer *adxt, void *acx, int no)
{
    /* @hack spelling: word, acx as an array of words, where a record of the
     * set's head and entries would do */
    Sint32 *word = acx;
    /* @hack spelling: top, acx as bytes in a local, where acx cast in the
     * sum would do */
    char *top = acx;
    Sint32 ofst;
    /* @hack spelling: adr, a local for the entry's address, where the sum
     * passed to SJMEM_Create would do */
    char *adr;
    SJ sj;

    ADXT_Stop(adxt);
    /* @hack spelling: no's test against the count before its test for a
     * negative, where the other order would do */
    if (no >= SWAP32(word[ACX_COUNT]) || no < 0) {
        return;
    }
    ADXCRS_Lock();
    ofst = SWAP32(word[ACX_OFST(no)]);
    adr = top + ofst;
    sj = SJMEM_Create(adr, ADXT_MAX_DATASIZE);
    if (sj == NULL) {
        /* @bug logic: unlocks twice, as cri_adxt.h says (JSR to
         * ADXCRS_Unlock at 0x8c130db8, and JMP at 0x8c130de2) */
        ADXCRS_Unlock();
        ADXERR_CallErrFunc(adxt_archive_open_error);
    } else {
        adxt_start_sj(adxt, sj);
        adxt->pmode = ADXT_PMODE_MEM;
    }
    ADXCRS_Unlock();
}
