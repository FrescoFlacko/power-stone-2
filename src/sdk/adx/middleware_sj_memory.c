/* @unit 0c2c6030-0c2c6304 @fill 00 */
/* Adapted from the Sonic Adventure 2 SDK decompilation, middleware/sj_mem.c. */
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

#define OBJ_MAX 32

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

struct sjmem {
    SJ_OBJ sj;
    Bool used;
    UUID *uuid;
    int ndata;
    int data_pos;
    char *buf;
    int bsize;

    void (*err_func)(void *obj, int ecode);
    void *err_obj;
};

extern const UUID sjmem_uuid;

int sjmem_lock_interrupts();
void SJMEM_Unlock(struct sjmem *mem, int mask);
void SJMEM_Error(void);
void SJMEM_Destroy(SJ_OBJ *sj);
UUID *SJMEM_GetUuid(SJ_OBJ *sj);
void SJMEM_EntryErrFunc(SJ_OBJ *sj, void (*func)(void *obj, int ecode),
                        void *obj);
void SJMEM_Reset(SJ_OBJ *sj);
int SJMEM_GetNumData(SJ_OBJ *sj, int id);
void SJMEM_GetChunk(SJ_OBJ *sj, int id, int nbyte, SJCK *ck);
void SJMEM_PutChunk(SJ_OBJ *sj, int id, SJCK *ck);
void SJMEM_UngetChunk(SJ_OBJ *sj, int id, SJCK *ck);
int SJMEM_IsGetChunk(SJ_OBJ *sj, int id, int nbyte, int *rbyte);

char *SJMEM_GetBufPtr(SJ_OBJ *sj);
int SJMEM_GetBufSize(SJ_OBJ *sj);

extern SJ_IF sjmem_vtbl;

extern int sjmem_init_cnt;
extern struct sjmem sjmem_obj[OBJ_MAX];

int sjmem_lock_interrupts()
{
    int mask;

    mask = get_imask();
    set_imask(IMASK_ALL);
    return mask;
}

void SJMEM_Unlock(struct sjmem *mem, int mask)
{
    set_imask(mask);
}

void SJMEM_Error(void)
{
    for (;;) {
    }
}

void SJMEM_Init(void)
{
    if (sjmem_init_cnt <= 0) {
        sjmem_init_cnt++;
        memset(sjmem_obj, 0, sizeof(sjmem_obj));
    }
}

void SJMEM_Finish(void)
{
    sjmem_init_cnt--;
    if (sjmem_init_cnt <= 0) {
        /* The original retains the count test without releasing the pool. */
    }
}

SJ_OBJ *SJMEM_Create(char *data, int bsize)
{
    struct sjmem *mem;
    int i;

    for (i = 0; i < OBJ_MAX; i++) {
        if (sjmem_obj[i].used == FALSE) {
            break;
        }
    }
    if (i == OBJ_MAX) {
        return NULL;
    }
    mem = &sjmem_obj[i];
    mem->used = TRUE;
    mem->sj.vtbl = &sjmem_vtbl;
    mem->buf = data;
    mem->bsize = bsize;
    mem->uuid = (UUID *)&sjmem_uuid;
    mem->err_func = (void (*)(void *, int))SJMEM_Error;
    mem->err_obj = mem;
    SJMEM_Reset(&mem->sj);
    return &mem->sj;
}

void SJMEM_Destroy(SJ_OBJ *sj)
{
    struct sjmem *mem = (struct sjmem *)sj;

    if (mem != NULL) {
        memset(mem, 0, sizeof(*mem));

        mem->used = FALSE;
    }
}

UUID *SJMEM_GetUuid(SJ_OBJ *sj)
{
    return ((struct sjmem *)sj)->uuid;
}

void SJMEM_EntryErrFunc(SJ_OBJ *sj, void (*func)(void *obj, int ecode), void *obj)
{
    struct sjmem *mem = (struct sjmem *)sj;

    mem->err_func = func;
    mem->err_obj = obj;
}

void SJMEM_Reset(SJ_OBJ *sj)
{
    struct sjmem *mem = (struct sjmem *)sj;

    mem->ndata = mem->bsize;
    mem->data_pos = 0;
}

int SJMEM_GetNumData(SJ_OBJ *sj, int id)
{
    struct sjmem *mem = (struct sjmem *)sj;

    if (id == SJ_LIN_DATA) {
        return mem->ndata;
    }
    if (id == SJ_LIN_FREE) {
        return 0;
    }
    if (mem->err_func != NULL) {
        mem->err_func(mem->err_obj, SJ_ERR_PRM);
    }
    return 0;
}

void SJMEM_GetChunk(SJ_OBJ *sj, int id, int nbyte, SJCK *ck)
{
    struct sjmem *mem = (struct sjmem *)sj;
    int mask;
    int ndata;

    mask = sjmem_lock_interrupts();
    if (id == SJ_LIN_FREE) {
        ck->len = 0;
        ck->data = NULL;
    } else if (id == SJ_LIN_DATA) {

        ndata = mem->ndata;
        ck->len = MIN(ndata, nbyte);
        ck->data = mem->buf + mem->data_pos;
        mem->data_pos += ck->len;
        mem->ndata -= ck->len;
    } else {
        ck->len = 0;
        ck->data = NULL;
        if (mem->err_func != NULL) {
            mem->err_func(mem->err_obj, SJ_ERR_PRM);
        }
    }
    SJMEM_Unlock(mem, mask);
}

void SJMEM_PutChunk(SJ_OBJ *sj, int id, SJCK *ck)
{
    struct sjmem *mem = (struct sjmem *)sj;
    int mask;

    mask = sjmem_lock_interrupts();

    if (id == SJ_LIN_FREE) {
    } else if (id == SJ_LIN_DATA) {
    } else {
        ck->len = 0;
        ck->data = NULL;
        if (mem->err_func != NULL) {
            mem->err_func(mem->err_obj, SJ_ERR_PRM);
        }
    }
    SJMEM_Unlock(mem, mask);
}

void SJMEM_UngetChunk(SJ_OBJ *sj, int id, SJCK *ck)
{
    struct sjmem *mem = (struct sjmem *)sj;
    int mask;

    int front;

    int start;

    mask = sjmem_lock_interrupts();
    if (id == SJ_LIN_FREE) {
        if (mem->err_func != NULL) {
            mem->err_func(mem->err_obj, SJ_ERR_PRM);
        }
    } else if (id == SJ_LIN_DATA) {
        front = mem->data_pos - ck->len;
        front = MAX(front, 0);
        mem->data_pos = front;
        mem->ndata = MIN(mem->bsize, mem->ndata + ck->len);
        start = ck->data - mem->buf;
        if (front != start && mem->err_func != NULL) {
            mem->err_func(mem->err_obj, SJ_ERR_PRM);
        }
    } else {
        ck->len = 0;
        ck->data = NULL;
        if (mem->err_func != NULL) {
            mem->err_func(mem->err_obj, SJ_ERR_PRM);
        }
    }
    SJMEM_Unlock(mem, mask);
}

int SJMEM_IsGetChunk(SJ_OBJ *sj, int id, int nbyte, int *rbyte)
{
    struct sjmem *mem = (struct sjmem *)sj;
    int mask;
    int n;

    mask = sjmem_lock_interrupts(mem);
    if (id == SJ_LIN_FREE) {
        n = 0;
    } else if (id == SJ_LIN_DATA) {
        n = MIN(mem->ndata, nbyte);
    } else {
        n = 0;
        if (mem->err_func != NULL) {
            mem->err_func(mem->err_obj, SJ_ERR_PRM);
        }
    }
    *rbyte = n;
    SJMEM_Unlock(mem, mask);
    return n == nbyte;
}

char *SJMEM_GetBufPtr(SJ_OBJ *sj)
{
    return ((struct sjmem *)sj)->buf;
}

int SJMEM_GetBufSize(SJ_OBJ *sj)
{
    return ((struct sjmem *)sj)->bsize;
}
