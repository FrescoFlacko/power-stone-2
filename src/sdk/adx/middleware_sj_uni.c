/* @unit 0c2c6728-0c2c6be4 @fill 00 */
/* Adapted from the Sonic Adventure 2 SDK decompilation, middleware/sj_uni.c. */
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
typedef long Sint32;
typedef Sint32 Bool;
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
    Sint32 len;
} SJCK;

typedef struct {
    struct _sj_vtbl *vtbl;
} SJ_OBJ;
typedef SJ_OBJ *SJ;

typedef struct _sj_vtbl {
    void (*QueryInterface)();
    void (*AddRef)();
    void (*Release)();

    void (*Destroy)(SJ sj);

    UUID *(*GetUuid)(SJ sj);

    void (*Reset)(SJ sj);

    void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);

    void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);

    void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);

    Sint32 (*GetNumData)(SJ sj, Sint32 id);

    Sint32 (*IsGetChunk)(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte);

    void (*EntryErrFunc)(SJ sj, void (*func)(void *obj, Sint32 ecode),
                         void *obj);
} SJ_IF;

#define SJUNI_MODE_SEPA 0
#define SJUNI_MODE_JOIN 1
void SJ_SplitChunk(SJCK *ck, Sint32 nbyte, SJCK *ck1, SJCK *ck2);

#define OBJ_MAX 64
#define LIN_MAX 4

struct sjuni_node {
    struct sjuni_node *next;
    Sint32 unk_04;
    SJCK ck;
};

struct sjuni {
    SJ_OBJ sj;
    Sint8 used;
    Sint8 mode;
    UUID *uuid;
    struct sjuni_node *work;
    Sint32 nnode;
    struct sjuni_node *pool;
    struct sjuni_node *line[LIN_MAX];

    void (*err_func)(void *obj, Sint32 ecode);
    void *err_obj;
};

extern const UUID sjuni_uuid;

long SJUNI_Lock();
void SJUNI_Unlock(struct sjuni *uni, long mask);
void SJUNI_Error(void);
void SJUNI_Destroy(SJ_OBJ *sj);
UUID * SJUNI_GetUuid(SJ_OBJ *sj);
void SJUNI_EntryErrFunc(SJ_OBJ *sj, void (*func)(void *obj, Sint32 ecode),
                        void *obj);
void SJUNI_Reset(SJ_OBJ *sj);
long SJUNI_GetNumData(SJ_OBJ *sj, long id);
void SJUNI_GetChunk(SJ_OBJ *sj, long id, long nbyte, SJCK *ck);
void SJUNI_PutChunk(SJ_OBJ *sj, long id, SJCK *ck);
void SJUNI_UngetChunk(SJ_OBJ *sj, long id, SJCK *ck);
long SJUNI_IsGetChunk(SJ_OBJ *sj, long id, long nbyte, long *rbyte);

extern SJ_IF sjuni_interface;

extern Sint32 sjuni_init_cnt;
extern struct sjuni sjuni_obj[OBJ_MAX];

long SJUNI_Lock()
{
    Sint32 mask;

    mask = get_imask();
    set_imask(IMASK_ALL);
    return mask;
}

void SJUNI_Unlock(struct sjuni *uni, long mask)
{
    set_imask(mask);
}

void SJUNI_Error(void)
{
    for (;;) {
    }
}

void SJUNI_Init(void)
{
    if (sjuni_init_cnt <= 0) {
        sjuni_init_cnt++;
        memset(sjuni_obj, 0, sizeof(sjuni_obj));
    }
}

void SJUNI_Finish(void)
{
    sjuni_init_cnt--;
    if (sjuni_init_cnt <= 0) {
        /* The original retains the count test without releasing the pool. */
    }
}

SJ_OBJ *SJUNI_Create(long mode, char *work, long wksize)
{
    struct sjuni *uni;
    Sint32 i;

    for (i = 0; i < OBJ_MAX; i++) {
        if (sjuni_obj[i].used == FALSE) {
            break;
        }
    }
    if (i == OBJ_MAX) {
        return NULL;
    }
    uni = &sjuni_obj[i];
    uni->used = TRUE;
    uni->mode = mode;
    uni->sj.vtbl = &sjuni_interface;

    uni->mode = mode;
    uni->uuid = (UUID *)&sjuni_uuid;
    uni->work = (struct sjuni_node *)work;
    uni->nnode = wksize / sizeof(struct sjuni_node);
    uni->err_func = (void (*)(void *, Sint32))SJUNI_Error;
    uni->err_obj = uni;
    SJUNI_Reset(&uni->sj);
    return &uni->sj;
}

void SJUNI_Destroy(SJ_OBJ *sj)
{
    struct sjuni *uni = (struct sjuni *)sj;

    if (uni != NULL) {
        memset(uni, 0, sizeof(struct sjuni));

        uni->used = FALSE;
    }
}

UUID * SJUNI_GetUuid(SJ_OBJ *sj)
{
    struct sjuni *uni = (struct sjuni *)sj;

    return uni->uuid;
}

void SJUNI_EntryErrFunc(SJ_OBJ *sj, void (*func)(void *obj, Sint32 ecode), void *obj)
{
    struct sjuni *uni = (struct sjuni *)sj;

    uni->err_func = func;
    uni->err_obj = obj;
}

void SJUNI_Reset(SJ_OBJ *sj)
{
    struct sjuni *uni = (struct sjuni *)sj;
    struct sjuni_node *work;
    Sint32 i;

    work = uni->work;
    uni->pool = work;
    for (i = 0; i < uni->nnode - 1; i++) {
        work[i].next = &work[i + 1];
        work[i].ck.data = NULL;
        work[i].ck.len = 0;
    }
    work[i].next = NULL;
    work[i].ck.data = NULL;
    work[i].ck.len = 0;
    for (i = 0; i < LIN_MAX; i++) {
        uni->line[i] = NULL;
    }
}

long SJUNI_GetNumData(SJ_OBJ *sj, long id)
{
    struct sjuni *uni = (struct sjuni *)sj;
    struct sjuni_node *node;
    Sint32 nbyte;

    if (id < 0 || id >= LIN_MAX) {
        if (uni->err_func != NULL) {
            uni->err_func(uni->err_obj, SJ_ERR_PRM);
        }
        return 0;
    }
    nbyte = 0;
    for (node = uni->line[id]; node != NULL; node = node->next) {
        nbyte += node->ck.len;
    }
    return nbyte;
}

void SJUNI_GetChunk(SJ_OBJ *sj, long id, long nbyte, SJCK *ck)
{
    struct sjuni *uni = (struct sjuni *)sj;
    struct sjuni_node *node;
    Sint32 mask;

    SJCK ck1;
    SJCK ck2;

    if (id < 0 || id >= LIN_MAX) {
        if (uni->err_func != NULL) {
            uni->err_func(uni->err_obj, SJ_ERR_PRM);
        }
        ck->data = NULL;
        ck->len = 0;
        return;
    }
    mask = SJUNI_Lock(uni);
    node = uni->line[id];
    if (node == NULL) {
        ck->data = NULL;
        ck->len = 0;
    } else {
        ck1 = node->ck;
        if (ck1.len <= nbyte) {
            *ck = ck1;
            uni->line[id] = node->next;
            node->next = uni->pool;
            uni->pool = node;
        } else if (uni->mode == SJUNI_MODE_JOIN) {
            SJ_SplitChunk(&ck1, nbyte, &ck1, &ck2);
            *ck = ck1;
            node->ck = ck2;
        } else {
            ck->data = NULL;
            ck->len = 0;
        }
    }
    SJUNI_Unlock(uni, mask);
}

void SJUNI_PutChunk(SJ_OBJ *sj, long id, SJCK *ck)
{
    struct sjuni *uni = (struct sjuni *)sj;
    struct sjuni_node **link;
    struct sjuni_node *last;
    struct sjuni_node *node;
    Sint32 mask;

    if (id < 0 || id >= LIN_MAX) {
        if (uni->err_func != NULL) {
            uni->err_func(uni->err_obj, SJ_ERR_PRM);
        }
        return;
    }
    if (ck->len <= 0 || ck->data == NULL) {
        return;
    }
    mask = SJUNI_Lock(uni);
    last = NULL;
    for (link = &uni->line[id]; *link != NULL; link = &(*link)->next) {
        last = *link;
    }
    if (uni->mode == SJUNI_MODE_JOIN && last != NULL &&
        last->ck.data + last->ck.len == ck->data) {
        last->ck.len += ck->len;
    } else {
        node = uni->pool;
        if (node == NULL) {
            if (uni->err_func != NULL) {
                uni->err_func(uni->err_obj, SJ_ERR_PRM);
            }
        } else {
            uni->pool = node->next;
            node->next = NULL;
            node->ck = *ck;
            *link = node;
        }
    }
    SJUNI_Unlock(uni, mask);
}

void SJUNI_UngetChunk(SJ_OBJ *sj, long id, SJCK *ck)
{
    struct sjuni *uni = (struct sjuni *)sj;
    struct sjuni_node *node;
    Sint32 mask;

    if (id < 0 || id >= LIN_MAX) {
        if (uni->err_func != NULL) {
            uni->err_func(uni->err_obj, SJ_ERR_PRM);
        }
        return;
    }
    if (ck->len <= 0 || ck->data == NULL) {
        return;
    }
    mask = SJUNI_Lock(uni);
    node = uni->line[id];
    if (uni->mode == SJUNI_MODE_JOIN && node != NULL &&
        ck->data + ck->len == node->ck.data) {
        node->ck.data = ck->data;
        node->ck.len += ck->len;
    } else {
        node = uni->pool;
        if (node == NULL) {
            if (uni->err_func != NULL) {
                uni->err_func(uni->err_obj, SJ_ERR_PRM);
            }
        } else {
            uni->pool = node->next;

            node->next = NULL;
            node->ck = *ck;
            node->next = uni->line[id];
            uni->line[id] = node;
        }
    }
    SJUNI_Unlock(uni, mask);
}

long SJUNI_IsGetChunk(SJ_OBJ *sj, long id, long nbyte, long *rbyte)
{
    struct sjuni *uni = (struct sjuni *)sj;
    struct sjuni_node *node;

    SJCK ck;

    *rbyte = 0;
    if (id < 0 || id >= LIN_MAX) {
        if (uni->err_func != NULL) {
            uni->err_func(uni->err_obj, SJ_ERR_PRM);
        }
        return FALSE;
    }
    node = uni->line[id];
    if (node == NULL) {
        return FALSE;
    }
    ck = node->ck;
    *rbyte = ck.len;

    if (uni->mode == SJUNI_MODE_JOIN) {
        if (ck.len >= nbyte) {
            return TRUE;
        }
    } else if (ck.len == nbyte) {
        return TRUE;
    }
    return FALSE;
}

long SJUNI_GetNumChunk(SJ_OBJ *sj, long id)
{
    struct sjuni *uni = (struct sjuni *)sj;
    struct sjuni_node *node;
    Sint32 num;

    for (node = uni->line[id], num = 0; node != NULL; node = node->next) {
        num++;
    }
    return num;
}

long SJUNI_GetNumChainPool(SJ_OBJ *sj)
{
    struct sjuni *uni = (struct sjuni *)sj;
    struct sjuni_node *node;
    Sint32 num;

    for (node = uni->pool, num = 0; node != NULL; node = node->next) {
        num++;
    }
    return num;
}
