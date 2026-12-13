/* @unit 0c2c6304-0c2c6728 @fill 00 */
/* Adapted from the Sonic Adventure 2 SDK decompilation, middleware/sj_rbf.c. */
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
#define get_imask() _builtin_get_imask()
#define set_imask(n) _builtin_set_imask(n)
#define IMASK_ALL 15
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned long Uint32;
typedef int Bool;
#define FALSE 0
#define TRUE 1
#define NULL ((void *)0)
extern void *memset(void *buf, int val, unsigned int size);
extern void *memcpy(void *dst, const void *src, unsigned int size);

#define SJ_LIN_FREE 0
#define SJ_LIN_DATA 1

#define SJ_ERR_PRM (-3)

typedef struct _UUID {
    Uint32 Data1;
    Uint16 Data2;
    Uint16 Data3;
    Uint8 Data4[8];
} UUID;

typedef struct {
    char *data;
    int len;
} SJCK;

typedef struct {
    struct _sj_vtbl *vtbl;
} SJ_OBJ;
typedef SJ_OBJ *SJ;

typedef struct _sj_vtbl {
    void (*QueryInterface)();
    void (*AddRef)();
    void (*Release)();

    void (*Destroy)(SJ_OBJ *sj);

    UUID *(*GetUuid)(SJ_OBJ *sj);

    void (*Reset)(SJ_OBJ *sj);

    void (*GetChunk)(SJ_OBJ *sj, int id, int nbyte, SJCK *ck);

    void (*UngetChunk)(SJ_OBJ *sj, int id, SJCK *ck);

    void (*PutChunk)(SJ_OBJ *sj, int id, SJCK *ck);

    int (*GetNumData)(SJ_OBJ *sj, int id);

    int (*IsGetChunk)(SJ_OBJ *sj, int id, int nbyte, int *rbyte);

    void (*EntryErrFunc)(SJ_OBJ *sj, void (*func)(void *obj, int ecode),
                         void *obj);
} SJ_IF;

#define OBJ_MAX 64

#define MIN(a, b) (((a) < (b)) ? (a) : (b))

struct sjrbf {
    SJ_OBJ sj;
    Bool used;
    UUID *uuid;
    int ndata;
    int nfree;
    int free_pos;
    int data_pos;
    char *buf;
    int bsize;
    int xsize;

    void (*err_func)(void *obj, int ecode);
    void *err_obj;
};

extern const UUID sjrbf_uuid;

int SJRBF_Lock(void);
void SJRBF_Unlock(struct sjrbf *rbf, int mask);
void SJRBF_Error(void);
void SJRBF_Destroy(SJ_OBJ *sj);
UUID *SJRBF_GetUuid(SJ_OBJ *sj);
void SJRBF_EntryErrFunc(SJ_OBJ *sj, void (*func)(void *obj, int ecode),
                        void *obj);
void SJRBF_Reset(SJ_OBJ *sj);
int SJRBF_GetNumData(SJ_OBJ *sj, int id);
void SJRBF_GetChunk(SJ_OBJ *sj, int id, int nbyte, SJCK *ck);
void SJRBF_PutChunk(SJ_OBJ *sj, int id, SJCK *ck);
void SJRBF_UngetChunk(SJ_OBJ *sj, int id, SJCK *ck);
int SJRBF_IsGetChunk(SJ_OBJ *sj, int id, int nbyte, int *rbyte);

extern SJ_IF sjrbf_vtbl;

extern int sjrbf_init_cnt;
extern struct sjrbf sjrbf_obj[OBJ_MAX];

int SJRBF_Lock(void)
{
    int mask;

    mask = get_imask();
    set_imask(IMASK_ALL);
    return mask;
}

void SJRBF_Unlock(struct sjrbf *rbf, int mask)
{
    set_imask(mask);
}

void SJRBF_Error(void)
{
    for (;;) {
    }
}

void SJRBF_Init(void)
{
    if (sjrbf_init_cnt <= 0) {
        sjrbf_init_cnt++;
        memset(sjrbf_obj, 0, sizeof(sjrbf_obj));
    }
}

void SJRBF_Finish(void)
{
    sjrbf_init_cnt--;
    if (sjrbf_init_cnt <= 0) {
        /* The original retains the count test without releasing the pool. */
    }
}

SJ_OBJ *SJRBF_Create(char *buf, int bsize, int xsize)
{
    struct sjrbf *rbf;
    int i;

    for (i = 0; i < OBJ_MAX; i++) {
        if (sjrbf_obj[i].used == FALSE) {
            break;
        }
    }
    if (i == OBJ_MAX) {
        return NULL;
    }
    rbf = &sjrbf_obj[i];
    rbf->used = TRUE;
    rbf->sj.vtbl = &sjrbf_vtbl;
    rbf->buf = buf;
    rbf->bsize = bsize;
    rbf->xsize = xsize;
    rbf->uuid = (UUID *)&sjrbf_uuid;
    rbf->err_func = (void (*)(void *, int))SJRBF_Error;
    rbf->err_obj = rbf;
    SJRBF_Reset(&rbf->sj);
    return &rbf->sj;
}

void SJRBF_Destroy(SJ_OBJ *sj)
{
    struct sjrbf *rbf = (struct sjrbf *)sj;

    if (rbf != NULL) {
        memset(rbf, 0, sizeof(struct sjrbf));

        rbf->used = FALSE;
    }
}

UUID *SJRBF_GetUuid(SJ_OBJ *sj)
{
    struct sjrbf *rbf = (struct sjrbf *)sj;

    return rbf->uuid;
}

void SJRBF_EntryErrFunc(SJ_OBJ *sj, void (*func)(void *obj, int ecode), void *obj)
{
    struct sjrbf *rbf = (struct sjrbf *)sj;

    rbf->err_func = func;
    rbf->err_obj = obj;
}

void SJRBF_Reset(SJ_OBJ *sj)
{
    struct sjrbf *rbf = (struct sjrbf *)sj;

    rbf->ndata = 0;
    rbf->nfree = rbf->bsize;
    rbf->free_pos = 0;
    rbf->data_pos = 0;
}

int SJRBF_GetNumData(SJ_OBJ *sj, int id)
{
    struct sjrbf *rbf = (struct sjrbf *)sj;

    if (id == SJ_LIN_DATA) {
        return rbf->ndata;
    }
    if (id == SJ_LIN_FREE) {
        return rbf->nfree;
    }
    if (rbf->err_func != NULL) {
        rbf->err_func(rbf->err_obj, SJ_ERR_PRM);
    }
    return 0;
}

void SJRBF_GetChunk(SJ_OBJ *sj, int id, int nbyte, SJCK *ck)
{
    struct sjrbf *rbf = (struct sjrbf *)sj;
    int mask;

    mask = SJRBF_Lock();

    if (id == SJ_LIN_FREE) {

        ck->len = MIN(rbf->nfree, rbf->bsize - rbf->free_pos + rbf->xsize);
        ck->len = MIN(ck->len, nbyte);
        ck->data = rbf->buf + rbf->free_pos;
        rbf->free_pos = (rbf->free_pos + ck->len) % rbf->bsize;
        rbf->nfree -= ck->len;
    } else if (id == SJ_LIN_DATA) {

        ck->len = MIN(rbf->ndata, rbf->bsize - rbf->data_pos + rbf->xsize);
        ck->len = MIN(ck->len, nbyte);
        ck->data = rbf->buf + rbf->data_pos;
        rbf->data_pos = (rbf->data_pos + ck->len) % rbf->bsize;
        rbf->ndata -= ck->len;
    } else {
        ck->len = 0;
        ck->data = NULL;
        if (rbf->err_func != NULL) {
            rbf->err_func(rbf->err_obj, SJ_ERR_PRM);
        }
    }
    SJRBF_Unlock(rbf, mask);
}

void SJRBF_PutChunk(SJ_OBJ *sj, int id, SJCK *ck)
{
    struct sjrbf *rbf = (struct sjrbf *)sj;
    int mask;
    int start;
    int end;
    int len;

    mask = SJRBF_Lock();
    if (id == SJ_LIN_DATA) {
        rbf->ndata += ck->len;
        start = ck->data - rbf->buf;

        if (start < rbf->xsize) {
            len = MIN(ck->len, rbf->xsize - start);
            memcpy(&rbf->buf[rbf->bsize + start], ck->data, len);
        }

        end = ck->data - rbf->buf + ck->len;

        if (end > rbf->bsize) {
            len = MIN(ck->len, end - rbf->bsize);

            memcpy(rbf->buf, &rbf->buf[end - len], len);
        }
    } else if (id == SJ_LIN_FREE) {
        rbf->nfree += ck->len;
    } else {
        ck->len = 0;
        ck->data = NULL;
        if (rbf->err_func != NULL) {
            rbf->err_func(rbf->err_obj, SJ_ERR_PRM);
        }
    }
    SJRBF_Unlock(rbf, mask);
}

void SJRBF_UngetChunk(SJ_OBJ *sj, int id, SJCK *ck)
{
    struct sjrbf *rbf = (struct sjrbf *)sj;
    int mask;

    int front;

    int start;

    mask = SJRBF_Lock();
    if (id == SJ_LIN_FREE) {
        front = (rbf->free_pos + rbf->bsize - ck->len) % rbf->bsize;
        start = (ck->data - rbf->buf) % rbf->bsize;
        if (front == start) {
            rbf->free_pos = front;
            rbf->nfree += ck->len;
        } else if (rbf->err_func != NULL) {
            rbf->err_func(rbf->err_obj, SJ_ERR_PRM);
        }
    } else if (id == SJ_LIN_DATA) {
        front = (rbf->data_pos + rbf->bsize - ck->len) % rbf->bsize;
        start = (ck->data - rbf->buf) % rbf->bsize;
        if (front == start) {
            rbf->data_pos = front;
            rbf->ndata += ck->len;
        } else if (rbf->err_func != NULL) {
            rbf->err_func(rbf->err_obj, SJ_ERR_PRM);
        }
    } else {
        ck->len = 0;
        ck->data = NULL;
        if (rbf->err_func != NULL) {
            rbf->err_func(rbf->err_obj, SJ_ERR_PRM);
        }
    }
    SJRBF_Unlock(rbf, mask);
}

int SJRBF_IsGetChunk(SJ_OBJ *sj, int id, int nbyte, int *rbyte)
{
    struct sjrbf *rbf = (struct sjrbf *)sj;
    int mask;
    int len;

    mask = SJRBF_Lock();
    if (id == SJ_LIN_FREE) {
        len = MIN(rbf->nfree, rbf->bsize - rbf->free_pos + rbf->xsize);
        len = MIN(len, nbyte);
    } else if (id == SJ_LIN_DATA) {
        len = MIN(rbf->ndata, rbf->bsize - rbf->data_pos + rbf->xsize);
        len = MIN(len, nbyte);
    } else {
        len = 0;
        if (rbf->err_func != NULL) {
            rbf->err_func(rbf->err_obj, SJ_ERR_PRM);
        }
    }
    *rbyte = len;
    SJRBF_Unlock(rbf, mask);
    return len == nbyte;
}

char *SJRBF_GetBufPtr(SJ_OBJ *sj)
{
    struct sjrbf *rbf = (struct sjrbf *)sj;

    return rbf->buf;
}

int SJRBF_GetBufSize(SJ_OBJ *sj)
{
    struct sjrbf *rbf = (struct sjrbf *)sj;

    return rbf->bsize;
}

int SJRBF_GetXtrSize(SJ_OBJ *sj)
{
    struct sjrbf *rbf = (struct sjrbf *)sj;

    return rbf->xsize;
}
