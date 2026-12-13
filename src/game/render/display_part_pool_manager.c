/* @unit 0c03f608-0c03f9fc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render_model.h"
/* Display-part pools: three fixed pools of parts (168-byte, 2108-byte and 144-byte) with free stacks; reset a part to
   the template defaults, take/return parts and attach a run of parts to an object's child table. */
typedef PooledModelPart Part;
typedef struct Part168 {
    Part part;
    char pad90[168 - 144];
} Part168;
typedef struct Part2108 {
    Part part;
    char pad90[2108 - 144];
} Part2108;
typedef PartPoolOwner Object;

extern const Vec3 part_pool_template_vector;
extern const float part_pool_template_scale;
extern const short part_pool_template_frames;
extern const signed char part_pool_template_kind;
#define TMPL_POS part_pool_template_vector
#define TMPL_SCALE part_pool_template_scale
#define TMPL_FRAMES part_pool_template_frames
#define TMPL_KIND part_pool_template_kind

extern Part *part_pool_d_free_list[];
extern int part_pool_d_free_count;
#define FREE_D part_pool_d_free_list
#define COUNT_D part_pool_d_free_count

#define NPOOL_A 128
#define NPOOL_B 32
#define NPOOL_C 80
extern Part168 part_pool_a_parts[NPOOL_A];
extern Part *part_pool_a_free_list[NPOOL_A];
extern int part_pool_a_free_count;
extern Part2108 part_pool_b_parts[NPOOL_B];
extern Part *part_pool_b_free_list[NPOOL_B];
extern int part_pool_b_free_count;
extern Part part_pool_c_parts[NPOOL_C];
#define POOL_A part_pool_a_parts
#define FREE_A part_pool_a_free_list
#define COUNT_A part_pool_a_free_count
#define POOL_B part_pool_b_parts
#define FREE_B part_pool_b_free_list
#define COUNT_B part_pool_b_free_count
#define POOL_C part_pool_c_parts
extern Part *model_part_pool_free_list[];
extern int model_part_pool_free_count;
#define FREE_C model_part_pool_free_list
#define COUNT_C model_part_pool_free_count

void *memset(void *, int, unsigned int);

#define PART_DEFAULTS(p)       \
    (p)->kind = TMPL_KIND;     \
    (p)->frames = TMPL_FRAMES; \
    (p)->scale = TMPL_SCALE;   \
    (p)->pos = TMPL_POS

void part_pool_d_release(Part *p)
{
    memset(p, 0, sizeof(Part));
    FREE_D[COUNT_D++] = p;
    PART_DEFAULTS(p);
}

void part_pool_a_init(void)
{
    Part168 *p;
    int i;
    for (i = 0; i < NPOOL_A; i++) {
        p = &POOL_A[i];
        memset(p, 0, sizeof(Part168));
        PART_DEFAULTS(&p->part);
        FREE_A[i] = &p->part;
    }
    COUNT_A = NPOOL_A;
}

void part_pool_a_alloc(Part **out)
{
    if (COUNT_A)
        *out = FREE_A[--COUNT_A];
    else
        *out = 0;
}

int object_attach_pool_a_parts(Object *o, int n)
{
    int first = o->nchild;
    int i = first;
    int end = first;
    end += n;
    for (; i < end; i++) {
        part_pool_a_alloc(&o->tbl.child[i]);
        if (!o->tbl.child[i])
            return 0;
        o->tbl.child[i]->pool = 1;
        o->nchild++;
    }
    return 1;
}

void part_pool_a_release(Part *p)
{
    memset(p, 0, sizeof(Part168));
    FREE_A[COUNT_A++] = p;
    PART_DEFAULTS(p);
}

void part_pool_b_init(void)
{
    Part2108 *p;
    int i;
    for (i = 0; i < NPOOL_B; i++) {
        p = &POOL_B[i];
        memset(p, 0, sizeof(Part2108));
        PART_DEFAULTS(&p->part);
        FREE_B[i] = &p->part;
    }
    COUNT_B = NPOOL_B;
}

void part_pool_b_alloc(Part **out)
{
    if (COUNT_B)
        *out = FREE_B[--COUNT_B];
    else
        *out = 0;
}

int object_attach_pool_b_parts(Object *o, int n)
{
    int first = o->nchild;
    int i = first;
    int end = first;
    end += n;
    for (; i < end; i++) {
        part_pool_b_alloc(&o->tbl.child[i]);
        if (!o->tbl.child[i])
            return 0;
        o->tbl.child[i]->pool = 2;
        o->nchild++;
    }
    return 1;
}

void part_pool_b_release(Part *p)
{
    memset(p, 0, sizeof(Part2108));
    FREE_B[COUNT_B++] = p;
    PART_DEFAULTS(p);
}

void part_pool_c_init(void)
{
    Part *p;
    int i;
    for (i = 0; i < NPOOL_C; i++) {
        p = &POOL_C[i];
        memset(p, 0, sizeof(Part));
        PART_DEFAULTS(p);
        FREE_C[i] = p;
    }
    COUNT_C = NPOOL_C;
}
