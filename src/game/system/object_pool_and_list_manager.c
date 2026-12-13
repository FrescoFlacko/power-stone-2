/* @unit 0c03eee0-0c03f444 @fill 00 -extra=a=400 */
#include "ps2_stage.h"
/* Game object lists: a 200-node pool of 0x430-byte objects, ten doubly linked lists (head/tail tables), a free list
   chained through prev, and the four 0x3938-byte player blocks, which are objects of list 0. */
typedef struct Object Object;
struct Object {
    signed char list; /* list the object is on */
    signed char kind; /* index into the release table */
    signed char slot; /* kept across a player reset */
    char pad3;
    void (*update)(Object *);
    Object *prev; /* also the free-list link */
    Object *next;
    Object *pair; /* the partner player block */
    char pad14[0x24 - 0x14];
    short serial;
    char pad26[0xc0 - 0x26];
    int nchild;
    Object *child[(0x114 - 0xc4) / 4];
    int nlink;
    void *link[(0x430 - 0x118) / 4]; /* link table; runs to the end of the pool node */
};
typedef struct Player {
    Object obj;
    char pad430[0x3720 - 0x430];
    signed char keep; /* kept across a player reset */
    char pad3721[0x3938 - 0x3721];
} Player;

extern Player player_table[4];
extern Object object_pool[200];
extern Object *object_list_heads[10];
extern Object *object_list_tails[10];
extern Object *object_pool_free_head;
extern int object_pool_free_count;
extern short object_serial_counter;
extern void (*object_part_pool_release_handlers[])(Object *);
extern StageControl stage_control;
#define stage_control ((unsigned char *)&stage_control) /* this unit's view */

void *memset(void *, int, unsigned int);
void deform_reset_player_records(void);
void part_pool_c_init(void);
void model_subpart_pool_b_init(void);
void model_part_owner_append(Player *, int);
void model_attach_subpart_pool_b(Player *, int);
void part_pool_d_init(void);
void model_subpart_pool_a_init(void);
void part_pool_a_init(void);
void part_pool_b_init(void);
void model_subpart_pool_a_release(void *);
void player_link_present_list(void);
void object_pool_init(void);
void object_aux_buffer_clear(void);
void object_pool_free(Object *o);

void player_object_blocks_reset(void)
{
    struct {
        signed char slot;
        signed char keep;
    } saved[4];
    int i;
    int z = 0;
    deform_reset_player_records();
    part_pool_c_init();
    model_subpart_pool_b_init();
    for (i = 0; i < 4; i++) {
        saved[i].slot = player_table[i].obj.slot;
        saved[i].keep = player_table[i].keep;
    }
    memset(&player_table[0], 0, sizeof(Player));
    memset(&player_table[1], 0, sizeof(Player));
    memset(&player_table[2], 0, sizeof(Player));
    memset(&player_table[3], 0, sizeof(Player));
    object_list_heads[0] = &player_table[0].obj;
    player_table[0].obj.prev = (Object *)z;
    player_table[0].obj.next = &player_table[1].obj;
    player_table[1].obj.prev = &player_table[0].obj;
    player_table[1].obj.next = &player_table[2].obj;
    player_table[2].obj.prev = &player_table[1].obj;
    player_table[2].obj.next = &player_table[3].obj;
    player_table[3].obj.prev = &player_table[2].obj;
    player_table[3].obj.next = (Object *)z;
    player_table[0].obj.kind = z;
    player_table[1].obj.kind = 1;
    player_table[2].obj.kind = 2;
    player_table[3].obj.kind = 3;
    player_table[0].obj.pair = &player_table[1].obj;
    player_table[1].obj.pair = &player_table[0].obj;
    player_table[2].obj.pair = &player_table[3].obj;
    player_table[3].obj.pair = &player_table[2].obj;
    player_table[0].obj.list = player_table[1].obj.list = player_table[2].obj.list =
        player_table[3].obj.list = 0;
    player_table[0].obj.serial = 1;
    player_table[1].obj.serial = 2;
    player_table[2].obj.serial = 3;
    player_table[3].obj.serial = 4;
    for (i = 0; i < 4; i++) {
        player_table[i].obj.slot = saved[i].slot;
        player_table[i].keep = saved[i].keep;
        model_part_owner_append(&player_table[i], 19);
        model_attach_subpart_pool_b(&player_table[i], 2);
    }
}

void object_aux_buffer_clear(void)
{
    memset(stage_control, 0, 0x784);
}

void object_system_reset_all(void)
{
    object_pool_init();
    object_aux_buffer_clear();
    player_object_blocks_reset();
}

Object *object_pool_alloc(void)
{
    Object *o = object_pool_free_head;
    if (0 == o)
        return 0;
    object_pool_free_head = o->prev;
    object_serial_counter += 8;
    o->serial = object_serial_counter;
    (object_pool_free_count)--;
    return o;
}

void object_pool_free(Object *o)
{
    Object *next = o->next;
    memset(o, 0, sizeof(Object));
    o->next = next;
    o->prev = object_pool_free_head;
    object_pool_free_head = o;
    object_serial_counter += 8;
    o->serial = object_serial_counter;
    (object_pool_free_count)++;
}

void object_pool_init(void)
{
    Object *o;
    int i;
    part_pool_d_init();
    model_subpart_pool_a_init();
    part_pool_a_init();
    part_pool_b_init();
    object_pool_free_head = object_pool;
    for (i = 0; i < 200; i++) {
        memset(&object_pool[i], 0, sizeof(Object));
        if (i + 1 != 200)
            object_pool[i].prev = &object_pool[i + 1];
    }
    for (i = 0; i < 10; i++) {
        object_list_heads[i] = 0;
        object_list_tails[i] = 0;
    }
    object_pool_free_count = 200;
    player_link_present_list();
}

void object_lists_clear_all(void)
{
    Object *o;
    register Object *next;
    register short i;
    for (i = 0; i < 10; i++) {
        for (o = object_list_heads[i]; o; o = next) {
            next = o->next;
            object_pool_free(o);
        }
        object_list_heads[i] = 0;
        object_list_tails[i] = 0;
    }
}

void object_list_clear(int list)
{
    register Object *o;
    register Object *next;
    for (o = object_list_heads[list]; o; o = next) {
        next = o->next;
        object_pool_free(o);
    }
    object_list_heads[list] = 0;
    object_list_tails[list] = 0;
}

void object_lists_clear_except(int keep)
{
    Object *o;
    register Object *next;
    register short i;
    for (i = 0; i < 10; i++) {
        if (i != keep) {
            for (o = object_list_heads[i]; o; o = next) {
                next = o->next;
                object_pool_free(o);
            }
            object_list_heads[i] = 0;
            object_list_tails[i] = 0;
        }
    }
}

Object *object_list_insert_end(int list, int where)
{
    register Object *o;
    register Object *old;
    if ((o = object_pool_alloc()) == 0)
        return 0;
    o->list = list;
    switch (where) {
    case 0:
        old = object_list_heads[list];
        o->next = old;
        object_list_heads[list] = o;
        o->prev = 0;
        if (old == 0)
            object_list_tails[list] = o;
        else
            old->prev = o;
        break;
    case 1:
        old = object_list_tails[list];
        o->prev = old;
        object_list_tails[list] = o;
        o->next = 0;
        if (old == 0)
            object_list_heads[list] = o;
        else
            old->next = o;
        break;
    }
    return o;
}

Object *object_list_insert_relative(int list, Object *at, int where)
{
    register Object *o;
    register Object *n;
    if ((o = object_pool_alloc()) == 0)
        return 0;
    o->list = list;
    switch (where) {
    case 0:
        n = at->prev;
        if (n == 0)
            object_list_heads[list] = o;
        else
            n->next = o;
        o->prev = n;
        o->next = at;
        at->prev = o;
        break;
    case 1:
        n = at->next;
        if (n == 0)
            object_list_tails[list] = o;
        else
            n->prev = o;
        o->next = n;
        o->prev = at;
        at->next = o;
        break;
    }
    return o;
}

void object_destroy_and_unlink(Object *o_arg)
{
    register int i;
    register Object *o = o_arg;
    register int off;
    register Object *c;
    register void (**tbl)(Object *) = object_part_pool_release_handlers;
    register void (*rel)(void *);
    for (i = 0; i < o->nchild; i++) {
        off = i << 2;
        c = *(Object **)((char *)o->child + off);
        tbl[c->kind](c);
        *(Object **)((char *)o->child + off) = 0;
    }
    rel = model_subpart_pool_a_release;
    for (i = 0; i < o->nlink; i++) {
        off = i << 2;
        rel(*(void **)((char *)o->link + off));
        *(void **)((char *)o->link + off) = 0;
    }
    if (o->prev == 0) {
        Object *next = o->next;
        object_list_heads[o->list] = next;
        if (next == 0) {
            object_list_tails[o->list] = 0;
            if (0U) {
                object_list_tails[0] = (Object *)(i + 0);
                object_list_tails[1] = (Object *)(i + 1);
                object_list_tails[2] = (Object *)(i + 2);
                object_list_tails[3] = (Object *)(i + 3);
                object_list_tails[4] = (Object *)(i + 4);
                object_list_tails[5] = (Object *)(i + 5);
                object_list_tails[6] = (Object *)(i + 6);
                object_list_tails[7] = (Object *)(i + 7);
                object_list_tails[8] = (Object *)(i + 8);
                object_list_tails[9] = (Object *)(i + 9);
            }
        } else
            next->prev = 0;
    } else if (o->next == 0) {
        Object *prev = o->prev;
        object_list_tails[o->list] = prev;
        prev->next = 0;
    } else {
        Object *p = o->prev;
        p->next = o->next;
        p = o->next;
        p->prev = o->prev;
    }
    object_pool_free(o);
}
void object_list_update_all(int list)
{
    Object *o;
    for (o = object_list_heads[list]; o; o = o->next)
        o->update(o);
}

void object_list_noop(void)
{
}
