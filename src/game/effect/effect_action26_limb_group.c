/* @unit 0c1367e8-0c136ab4 @fill 00 -extra=a=400 */
#include "ps2_actor.h"
#include "ps2_math.h"

typedef struct Obj Obj;
struct Obj {
    signed char active;
    signed char id;
    char pad2[2];
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase;
    char pad15[2];
    signed char subphase;
    char pad18[4];
    short timer;
    short flag1e;
    char pad20[4];
    unsigned short gen;
    char pad26[0x40 - 0x26];
    Vec3 scale;
    char pad4c[0x64 - 0x4c];
    char pos64[0xa4 - 0x64];
    char *target;
    char pada8[4];
    short flags;
    char padae[0x41c - 0xae];
    unsigned int saved_gen;
};


typedef struct {
    char *ptr;
    char pad[0x3938 - 4];
} FighterPtr;

typedef struct {
    char pad0[28];
    void **handle;
} ModelSlot;

typedef struct {
    char pad0[16];
    ModelSlot slots[64];
} ModelRoot;

typedef struct {
    ModelRoot *p;
} ModelRootBox;

extern PlayerActionColumn player_table_action[];
extern FighterPtr player_table_node12[];
extern FighterPtr player_table_node8[];
extern FighterPtr player_table_node0[];
extern ModelRootBox effect_model_bank;
extern void *effect_action26_limb_child_def[];
typedef struct {
    Vec3 scale;
    char pad[0x38 - 12];
    Vec3 off1;
} EffectTable;
extern EffectTable effect_action26_limb_group_params;
extern void *effect_action26_limb_center_offset[];
extern void *effect_action26_limb_right_offset[];
extern void *effect_action26_limb_left_offset[];

extern void object_destroy_and_unlink(Obj *);
extern void render_tick_attachment_trail_mesh(Obj *);
extern Obj *object_create_with_initializer(int, int, int);
extern Obj *render_effect_allocate(signed char, void *, void *, void *, short, signed char, void *,
                                   void *);

void effect_action26_limb_child_tick(Obj *e)
{
    if (e->owner->gen != e->saved_gen) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->subphase) {
    case 0:
        e->subphase++;
        break;
    case 1:
        if (player_table_action[e->id].action != 26) {
            e->owner->flag1e = 0;
            break;
        }
        render_tick_attachment_trail_mesh(e);
        break;
    }
}

void effect_action26_limb_child_spawn(signed char id, void *pos, Obj *owner, void *model, short a8,
                                      signed char a9, void *a10, void *a11)
{
    Obj *e =
        render_effect_allocate(id, pos, model, effect_action26_limb_child_def, a8, a9, a10, a11);
    if (e != 0) {
        e->callback = effect_action26_limb_child_tick;
        e->owner = owner;
        e->saved_gen = owner->gen;
    }
}

void effect_action26_limb_trail_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        if (player_table_action[e->id].action != 26) {
            e->phase++;
            break;
        }
        if ((++e->timer) > 250) {
            e->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_action26_limb_aura_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        if (player_table_action[e->id].action != 26) {
            e->phase++;
            break;
        }
        if ((++e->timer) > 240) {
            e->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_action26_limb_group_spawn(signed char owner)
{
    register Obj *e;
    if ((e = object_create_with_initializer(5, 0, 0)) != 0) {
        e->id = owner;
        e->callback = effect_action26_limb_trail_tick;
        e->flags = 15;
        e->target = player_table_node12[e->id].ptr + 40;
        effect_action26_limb_child_spawn(e->id, e->pos64, e, *effect_model_bank.p->slots[53].handle,
                                         160, 96, effect_action26_limb_center_offset,
                                         &effect_action26_limb_group_params.off1);
        effect_action26_limb_child_spawn(e->id, e->pos64, e, *effect_model_bank.p->slots[53].handle,
                                         160, 96, effect_action26_limb_right_offset,
                                         effect_action26_limb_left_offset);
    }
    if ((e = object_create_with_initializer(5, 0, 0)) != 0) {
        e->id = owner;
        e->callback = effect_action26_limb_trail_tick;
        e->flags = 15;
        e->target = player_table_node8[e->id].ptr + 40;
        effect_action26_limb_child_spawn(e->id, e->pos64, e, *effect_model_bank.p->slots[53].handle,
                                         160, 96, effect_action26_limb_center_offset,
                                         &effect_action26_limb_group_params.off1);
        effect_action26_limb_child_spawn(e->id, e->pos64, e, *effect_model_bank.p->slots[53].handle,
                                         160, 96, effect_action26_limb_right_offset,
                                         effect_action26_limb_left_offset);
    }
    if ((e = object_create_with_initializer(5, 0, 0)) != 0) {
        e->id = owner;
        e->callback = effect_action26_limb_aura_tick;
        e->flags = 15;
        e->target = player_table_node0[e->id].ptr + 40;
        e->scale = effect_action26_limb_group_params.scale;
    }
}
