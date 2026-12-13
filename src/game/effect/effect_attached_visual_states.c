/* @unit 0c1489f8-0c148d04 @fill 00 -extra=a=400 */
#include "ps2_effect_player.h"
#include "ps2_actor.h"
typedef struct {
    char pad[0x22];
    short player;
} ActorIndex;

typedef struct {
    char pad[0x3715];
    signed char status;
    char pad2[0x1c];
    signed char phase;
    char pad3[0x205];
} PlayerRecord;


typedef struct Actor {
    char pad0[1];
    signed char id;
    char pad2[1];
    signed char slot;
    void (*step)(struct Actor *);
    char pad8[8];
    void *owner;
    signed char state;
    signed char substate;
    char pad16[5];
    signed char busy;
    char pad1c[6];
    short player;
    char pad24[0x4];
    float x;
    float y;
    float z;
    char pad34[0xc];
    float scale_x;
    float scale_y;
    float scale_z;
    char pad4c[0x58];
    int counter;
    signed char flag;
    signed char flag2;
    char padaa[2];
    short timer;
    char padae[0x36e];
    unsigned char type;
    signed char mode;
    char pad41e[6];
    signed char param;
} Actor;

typedef struct {
    Actor *part[0xe4e];
} PlayerParts;

extern GamePlayer player_table[];
#define player_table ((PlayerRecord *)player_table) /* this unit's view */
extern PlayerAttachColumn player_table_parts[];
extern PlayerParts player_table_node0[];
extern signed char item_definition_anims[];
extern int effect_attached_owner_parts[];

extern void item_enter_state(int, int, int);
extern int item_apply_model_and_clear_masks(int, int);
extern void item_animation_flags_clear(Actor *);
extern void vec3_transform_vector_with_matrix(float *, float *);
extern void item_attach_to_player_slot(Actor *);
extern void item_held_variant_dispatch(Actor *);
extern void object_destroy_and_unlink(Actor *);
extern Actor *object_create_with_initializer(int, int, int);

int effect_owner_status_matches(int a4)
{
    PlayerRecord *player = &player_table[((ActorIndex *)a4)->player];
    int status = player->status;

    if (status == 0 || status == 3 || status == 33 || status == 5 ||
        (status == 7 && (player->phase == 1 || player->phase == 2)))
        return 1;
    return 0;
}

void effect_attached_visual_show(int a4)
{
    Actor *actor = (Actor *)a4;
    switch (actor->substate) {
    case 0:
        actor->substate++;
    case 1:
        item_enter_state((int)actor, 2, actor->id);
        item_apply_model_and_clear_masks(
            (int)actor, item_definition_anims[(unsigned short)actor->type * (unsigned short)0x34]);
        actor->scale_x = actor->scale_y = actor->scale_z = 1.0f;
        break;
    }
}

void effect_attached_visual_hide(int a4)
{
    Actor *actor = (Actor *)a4;

    switch (actor->substate) {
    case 0:
        actor->flag = 0;
        item_apply_model_and_clear_masks((int)actor, 21);
        actor->scale_x = actor->scale_y = actor->scale_z = 0.0f;
    case 1:
        if (effect_owner_status_matches((int)actor))
            item_enter_state((int)actor, 0, actor->id);
        break;
    }
}

/* Called with the effect in r4 (historical call shape); the handler reads nothing. */
void effect_attached_visual_noop()
{
}

void effect_attached_owner_step(Actor *o)
{
    Actor **owner = (Actor **)player_table_parts[o->player].data;

    switch (o->state) {
    case 0:
        o->flag = 0;
        o->type = 200;
        o->param = 4;
        item_enter_state((int)o, 0, o->id);
        item_apply_model_and_clear_masks((int)o, item_definition_anims[o->type * 52]);
        item_animation_flags_clear(o);
        o->state++;
    case 1:
        if (owner[o->slot]->busy != 0 || !effect_owner_status_matches((int)o))
            item_enter_state((int)o, 1, o->id);
        o->x = 0.0f;
        o->z = 0.0f;
        o->y = 200.0f;
        vec3_transform_vector_with_matrix(
            &o->x, &player_table_node0[o->player].part[effect_attached_owner_parts[o->slot]]->x);
        switch (o->mode) {
        case 0:
            effect_attached_visual_show((int)o);
            break;
        case 1:
            effect_attached_visual_hide((int)o);
            break;
        case 2:
            effect_attached_visual_noop(o);
            break;
        case 4:
            item_attach_to_player_slot(o);
            break;
        case 5:
            item_held_variant_dispatch(o);
            break;
        case 7:
        case 3:
        case 6:
        case 9:
        case 10:
        case 11:
            object_destroy_and_unlink(o);
            break;
        }
        break;
    }
}

void *effect_attached_visual_spawn(Actor *owner, int slot)
{
    Actor *o;

    if ((o = object_create_with_initializer(9, 0, 1)) != 0) {
        o->step = effect_attached_owner_step;
        o->id = owner->id;
        o->player = owner->id;
        o->slot = slot;
        o->timer = 15;
        o->flag2 = 0;
        o->owner = owner;
        o->counter = 0;
        o->scale_x = o->scale_y = o->scale_z = 1.0f;
        return o;
    }
    return 0;
}
