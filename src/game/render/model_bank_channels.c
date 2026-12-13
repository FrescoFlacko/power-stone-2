/* @unit 0c037498-0c03783c @fill 00 -extra=a=400 */
#include "ps2_render_model.h"
typedef ModelBankWords Tri;
typedef ModelBankLink Link;
typedef ModelBankRecord Rec;
typedef ModelBankEntry Entry;
typedef struct Bank {
    int reserved[2];
    char *dictionary;
    int count;
    Entry entries[1];
} Bank;
typedef struct Model {
    char pad0[3];
    char group;
    char index;
    char pad5[3];
    Tri pos;
    char pad20[20];
    char mark;
    char pad41[63];
    char *link;
    Tri from36;
    Tri from48;
    char pad132[12];
} Model;
typedef struct Channels {
    int pad;
    int n1[2];
    int n2[2];
    int n3[2];
    int n4[2];
    Model g1[2][30];
    Model g2[2][5];
    Model g3[2][5];
    Model g4[2][5];
} Channels;
typedef struct Obj {
    char pad0[40];
    Tri at40;
    Tri at52;
    char pad64[132];
    struct {
        Model *slots[16];
    } models;
    char pad260[832];
    Channels channels;
} Obj;
typedef struct Host {
    char pad0[8];
    int first;
    int zero_a;
    int zero_b;
} Host;

int model_bank_bind_part_origin(Host *obj, int rec_i, int model_i, Bank *bank)
{
    Entry *e = &bank->entries[model_i];
    Rec *rec = &e->records[rec_i];

    obj->first = rec->pos.a;
    obj->zero_a = 0;
    obj->zero_b = 0;
    return 0;
}

int model_bank_refresh_object_bounds(Obj *obj, int index, Bank *bank)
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

char *model_channel_resolve_link(Obj *obj, Channels *ch, int bank, int *ref)
{
    char *p;

    switch (ref[0]) {
    case 0:
        p = &obj->models.slots[ref[1]]->mark;
        break;
    case 1:
        p = &ch->g1[bank][ref[1]].mark;
        break;
    case 2:
        p = &ch->g2[bank][ref[1]].mark;
        break;
    case 3:
        p = &ch->g3[bank][ref[1]].mark;
        break;
    case 4:
        p = &ch->g4[bank][ref[1]].mark;
        break;
    default:
        p = 0;
        break;
    }
    return p;
}

void model_channels_resolve_aliases(Obj *obj, int bank, Bank *source)
{
    Channels *ch = &obj->channels;
    Entry *section = &source->entries[1];
    int count = section->count;
    int i;

    for (i = 0; i < count; i++) {
        Rec *r = &section->records[i];

        for (;;) {
            if (r->connection.flag == 1) {
                r = &section->records[r->connection.index];
                continue;
            }
            ch->g1[bank][i].group = r->connection.flag;
            ch->g1[bank][i].index = r->connection.index;
            break;
        }
    }
}

int model_channels_bind_from_bank(Obj *obj, int bank, Bank *source)
{
    int reference[2];
    Channels *ch = &obj->channels;
    int group;

    for (group = 1; group < 5; group++) {
        Entry *section = &source->entries[group];
        int count = section->count;
        Model *first;
        int i;

        switch (group) {
        case 1:
            first = ch->g1[bank];
            ch->n1[bank] = count;
            break;
        case 2:
            first = ch->g2[bank];
            ch->n2[bank] = count;
            break;
        case 3:
            first = ch->g3[bank];
            ch->n3[bank] = count;
            break;
        case 4:
            first = ch->g4[bank];
            ch->n4[bank] = count;
            break;
        }
        for (i = 0; i < count; i++) {
            Model *channel = &first[i];
            Rec *entry = &section->records[i];

            channel->pos.a = entry->pos.a;
            channel->pos.b = entry->pos.b;
            channel->pos.c = entry->pos.c;
            reference[0] = entry->connection.flag;
            reference[1] = entry->connection.index;
            channel->link = model_channel_resolve_link(obj, ch, bank, reference);
            channel->from36 = entry->from36;
            channel->from48 = entry->from48;
        }
        if (group == 1)
            model_channels_resolve_aliases(obj, bank, source);
    }
    return 0;
}

void model_bank_relocate(Bank *file)
{
    int group, index;
    Entry *section;

    file->dictionary += (int)file;
    for (group = 0; group < file->count; group++) {
        section = &file->entries[group];
        section->records = (Rec *)((char *)section->records + (int)file);
        for (index = 0; index < section->count; index++) {
            if (section->records[index].pos.a)
                section->records[index].pos.a = section->records[index].pos.a + (int)file;
            if (section->records[index].pos.b)
                section->records[index].pos.b = section->records[index].pos.b + (int)file;
            if (section->records[index].pos.c)
                section->records[index].pos.c = section->records[index].pos.c + (int)file;
        }
    }
}
