/* @unit 0c03733c-0c037498 @fill EE */
#include "ps2_render_model.h"
typedef ModelBankWords Tri;
typedef ModelBankLink Link;
typedef ModelBankRecord Rec;
typedef ModelBankEntry Entry;
typedef struct Bank {
    char pad[16];
    Entry entries[1];
} Bank;
typedef struct Model {
    char pad0[8];
    Tri pos;
    char pad20[20];
    char mark;
    char pad41[63];
    char *link;
    Tri from36;
    Tri from48;
} Model;
typedef struct Obj {
    char pad0[40];
    Tri at40;
    Tri at52;
    char pad64[132];
    struct {
        Model *slots[16];
    } models;
} Obj;
typedef struct Host {
    char pad0[8];
    int first;
    int zero_a;
    int zero_b;
    char pad20[84];
    char *link;
    Tri from36;
    Tri from48;
} Host;

int model_bank_bind_object_parts(Obj *obj, int index, Bank *bank)
{
    register Entry *e;
    int n;
    register Rec *rec;
    register int i;
    register unsigned offset;
    register Model *m;
    register Rec *record;
    const Link *connection, *c2;
    int flag, link;

    e = &bank->entries[index];
    n = e->count;
    rec = e->records;
    i = 0;
    offset = 0;
    for (; i < n; i++, offset = offset + 4) {
        record = rec;
        m = *(Model **)((char *)&obj->models.slots[0] + offset);
        m->pos.a = record->pos.a;
        m->pos.b = record->pos.b;
        m->pos.c = record->pos.c;
        c2 = &record->connection;
        connection = c2;
        flag = connection->flag;
        link = connection->index;
        if (flag < 0)
            m->link = 0;
        else
            m->link = &obj->models.slots[link]->mark;
        m->from36 = record->from36;
        m->from48 = record->from48;
        rec = rec + 1;
    }
    {
        Entry *ep1 = e;
        Entry *ep2 = e;
        obj->at40 = ep1->head;
        obj->at52 = ep2->next;
    }
    return 0;
}

int model_bank_update_object_bounds(Obj *obj, int index, Bank *bank)
{
    register Entry *e = &bank->entries[index];
    int n = e->count;
    int i = 0;
    Rec *recs = e->records;
    for (; i < n; i++) {
        Model *m = obj->models.slots[i];
        Rec *r = &recs[i];
        m->from36 = r->from36;
        m->from48 = r->from48;
    }
    return 0;
}

int model_bank_bind_single_part(Host *obj, int rec_i, int model_i, Bank *bank)
{
    Entry *e = &bank->entries[model_i];
    Rec *rec = &e->records[rec_i];

    obj->first = rec->pos.a;
    obj->zero_a = 0;
    obj->zero_b = 0;
    obj->link = 0;
    obj->from36 = rec->from36;
    obj->from48 = rec->from48;
    return 0;
}
