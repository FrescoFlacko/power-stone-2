/* @unit 0c148494-0c148990 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Player-attached effect states: the state setter and its per-state handlers, the holder/beam handlers and the
   attachment update that dispatches them. */
void effect_attachment_set_state(int, int, int);
typedef Vec3 UnitVec3;

typedef struct {
    char pad0;
    signed char member1;
    signed char field2, field3;
    char pad04[0x10];
    signed char state;
    signed char field15;
    unsigned char field16, field17;
    char pad18[4];
    short timer;
    char pad1e[4];
    short target;
    char pad24[4];
    UnitVec3 position;
    char pad34[0x30];
    UnitVec3 anchor;
    char pad70[0x34];
    unsigned int fielda4;
    char pada8[2];
    unsigned char fieldaa;
    char padab[0x12c - 0xab];
    short exclude[2];
    char pad130[0x41c - 0x130];
    unsigned char field41c;
    signed char field41d;
    char pad41e[2];
    short field420;
    char pad422[3];
    signed char field425;
} UnitActor;

typedef struct {
    char pad00[0x28];
    UnitVec3 position;
    char pad34[0x36fa];
    unsigned char field372e;
    char pad372f[0x209];
} GlobalActor;

typedef struct {
    char pad[0x15];
    signed char flag;
} GateTarget;
typedef struct {
    char pad[0x1c];
    GateTarget *target;
    char rest[0x3918];
} GateSlot;

void effect_attachment_set_state(int a4, int a5, int a6)
{
    ((UnitActor *)a4)->field15 = 0x0;
    ((UnitActor *)a4)->field16 = 0x0;
    ((UnitActor *)a4)->field17 = 0x0;
    ((UnitActor *)a4)->field41d = a5;
    if (((unsigned char)(((UnitActor *)a4)->field41c)) == 0xC4) {
        if ((((UnitActor *)a4)->field41d) == 6) {
            ((UnitActor *)a4)->field41d = 0x2;
        }
        ((UnitActor *)a4)->member1 = a6;
        return;
    }
    switch ((signed char)a5) {
    case 4:
        ((UnitActor *)a4)->member1 = a6;
    case 5:
        ((UnitActor *)a4)->fieldaa = 0;
        break;
    case 6:
        ((GlobalActor *)0xC532498)[((UnitActor *)a4)->member1].field372e = 1;
        ((UnitActor *)a4)->fielda4 = 0;
        ((UnitActor *)a4)->position =
            ((GlobalActor *)0xC532498)[((UnitActor *)a4)->member1].position;
        ((UnitActor *)a4)->position.y += 180.0f;
        ((UnitActor *)a4)->field425++;
        break;
    case 7:
    case 8:
        ((UnitActor *)a4)->member1 = a6;
        break;
    }
}

void effect_attachment_enter_state_one(int a4)
{
    effect_attachment_set_state(a4, 1, ((UnitActor *)a4)->member1);
}

void effect_attachment_wait_for_flag(int a4)
{
    signed char player = *(signed char *)0xC542363;
    GateSlot *slot = &((GateSlot *)0xC535D90)[player];
    if (slot->target->flag == 5) {
        effect_attachment_set_state(a4, 2, ((UnitActor *)a4)->member1);
    }
}

int item_apply_model_and_clear_masks(int, int);
int round_mode_is_mode1_sub3_ev99(void);
extern signed char item_definition_anims[];
typedef struct {
    char pad0[0x38];
    int heading;
    char pad3c[0x964 - 0x3c];
    int turn;
    char pad968[0x9a0 - 0x968];
    char anchor[0x3714 - 0x9a0];
    signed char ready;
    signed char action;
    char pad3716[0x3721 - 0x3716];
    signed char stage;
    char pad3722[0x376c - 0x3722];
    int holder;
    char rest[0x3938 - 0x3770];
} PlayerSlot;

void effect_attachment_wait_gate_open(int a4)
{
    GateSlot *slot = &((GateSlot *)0xC535D90)[*(signed char *)0xC542363];
    switch (((UnitActor *)a4)->field15) {
    case 0:
        effect_attachment_set_state(a4, 2, ((UnitActor *)a4)->member1);
        item_apply_model_and_clear_masks(a4,
                                         item_definition_anims[((UnitActor *)a4)->field41c * 0x34]);
        ((UnitActor *)a4)->exclude[0] = 0;
        ((UnitActor *)a4)->field15++;
        break;
    case 1:
        if (slot->target->flag == 3 || slot->target->flag == 2) {
            effect_attachment_set_state(a4, 1, ((UnitActor *)a4)->member1);
        }
        break;
    }
}

void effect_attachment_claim_holder(int a4)
{
    PlayerSlot *players = (PlayerSlot *)0xC532498;
    PlayerSlot *g = &players[((UnitActor *)a4)->member1];
    if (g->stage == *(signed char *)(a4 + 0x41C)) {
        switch (g->action) {
        case 18:
            if (round_mode_is_mode1_sub3_ev99() == 0)
                goto hold;
        }
    }
    effect_attachment_set_state(a4, 2, ((UnitActor *)a4)->member1);
    return;
hold:
    g->holder = a4;
}

extern void matrix_extract_translation_vec3(UnitVec3 *, UnitVec3 *);
extern void vec3_transform_point_with_matrix(UnitVec3 *, UnitVec3 *);
extern void vec3_scale_components(UnitVec3 *, float, float, float);
extern void vector3_add(UnitVec3 *, UnitVec3 *, UnitVec3 *);
extern void effect_delayed_beam_spawn_attack8(int, int, UnitVec3 *, UnitVec3 *, float);
extern void player_voice_play_at(PlayerSlot *, int, UnitVec3 *);
extern void item_animation_flags_clear(UnitActor *);
extern void object_destroy_and_unlink(UnitActor *);

void effect_attachment_hold_turn(UnitActor *p)
{
    PlayerSlot *g = &((PlayerSlot *)0xC532498)[p->member1];
    PlayerSlot *t = &((PlayerSlot *)0xC532498)[p->target];
    if (g->stage == *(signed char *)&p->field41c) {
        switch (g->action) {
        case 18:
            if (round_mode_is_mode1_sub3_ev99() == 0)
                goto hold;
        }
    }
    effect_attachment_set_state((int)p, 2, p->member1);
    return;
hold:
    switch (p->field15) {
    case 0:
        effect_attachment_set_state((int)p, 5, p->member1);
        item_apply_model_and_clear_masks((int)p, 21);
        p->exclude[1] &= ~(1 << p->member1);
        p->exclude[0] = 0;
        p->field15++;
        break;
    case 1:
        t->turn = t->heading - g->heading;
        break;
    }
    g->holder = (int)p;
}

void effect_attachment_launch_beam(UnitActor *p)
{
    PlayerSlot *g = &((PlayerSlot *)0xC532498)[p->member1];
    PlayerSlot *t = &((PlayerSlot *)0xC532498)[p->target];
    UnitVec3 origin, b, a;
    if (round_mode_is_mode1_sub3_ev99()) {
        effect_attachment_set_state((int)p, 2, p->member1);
        return;
    }
    t->turn = t->heading - g->heading;
    switch (p->field15) {
    case 0:
        matrix_extract_translation_vec3(&p->anchor, &origin);
        b.x = 0.0f;
        b.y = 1000.0f;
        b.z = -1500.0f;
        vec3_transform_point_with_matrix(&b, &p->anchor);
        a = b;
        vec3_scale_components(&a, 1.01f, 1.01f, 1.01f);
        vector3_add(&b, &b, &origin);
        vector3_add(&a, &a, &origin);
        effect_delayed_beam_spawn_attack8(p->member1, p->target, &b, &a, 1.0f);
        player_voice_play_at(t, 42, &origin);
        p->timer = 30;
        p->field15++;
        break;
    default:
        if (--p->timer <= 0)
            effect_attachment_set_state((int)p, 5, p->member1);
        break;
    }
    g->holder = (int)p;
}

void effect_attachment_update(UnitActor *p)
{
    PlayerSlot *t = &((PlayerSlot *)0xC532498)[p->target];
    switch (p->state) {
    case 0:
        if (!t->ready)
            return;
        p->state++;
        p->fielda4 = (unsigned int)t->anchor;
        p->field41c = 0xc4;
        p->field2 = 4;
        p->field3 = 4;
        effect_attachment_set_state((int)p, 0, p->member1);
        p->field420 = 30;
        item_apply_model_and_clear_masks((int)p, 21);
        p->exclude[0] = 0;
        item_animation_flags_clear(p);
    case 1:
        switch (p->field41d) {
        case 0:
            effect_attachment_enter_state_one((int)p);
            break;
        case 1:
            effect_attachment_wait_for_flag((int)p);
            break;
        case 2:
            effect_attachment_wait_gate_open((int)p);
            break;
        case 4:
            effect_attachment_claim_holder((int)p);
            break;
        case 3:
        case 5:
            effect_attachment_hold_turn(p);
            break;
        case 7:
            effect_attachment_launch_beam(p);
            break;
        case 6:
        case 9:
        case 10:
        case 11:
            object_destroy_and_unlink(p);
            break;
        }
    }
}
