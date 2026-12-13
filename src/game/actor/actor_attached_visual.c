/* @unit 0c1296c4-0c1297bc @fill EE */
#include "ps2_render.h"
typedef struct OffsetPart {
    char pad[40];
    char data;
} OffsetPart;
typedef ModelPart Part;
typedef struct Actor {
    char flags;
    signed char player, slot;
    char pad3;
    int (*update)(int, int, int, int);
    char pad8[8];
    struct Actor *owner;
    signed char phase;
    char pad15[147];
    unsigned char visible, attr;
    short padAA;
    short mask;
    char padAE[22];
    Part *p0, *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8, *p9, *p10, *p11, *p12;
} Actor;
int model_bank_get_part_count(int, int);
Actor *object_create_with_initializer(int, int, int);
int model_bank_bind_object_parts(int, int, int);
int object_destroy_and_unlink(int);
int actor_update_attached_visual(int, int, int, int);
extern int player_effect_model_banks[];
void actor_create_attached_visual(Actor *owner, int unused)
{
    Actor *p;
    Part *part;
    if ((p = object_create_with_initializer(
             5, 0, model_bank_get_part_count(17, player_effect_model_banks[owner->player]))) != 0) {
        p->update = actor_update_attached_visual;
        p->player = -1;
        p->owner = owner;
        model_bank_bind_object_parts((int)p, 17, player_effect_model_banks[owner->player]);
        p->visible = 1;
        p->mask = 15;
        p->attr = 33;
        part = p->p0;
        part->anchor = &((OffsetPart *)owner->p8)->data;
        part = p->p1;
        part->anchor = &((OffsetPart *)owner->p12)->data;
        part = p->p2;
        part->active = 0;
        part = p->p3;
        part->active = 0;
        part = p->p4;
        part->active = 0;
    }
}
int actor_update_attached_visual(int a4, int a5, int a6, int a7)
{
    switch (((Actor *)a4)->phase) {
    case 0:
        ((Actor *)a4)->p0->active = 1;
        ((Actor *)a4)->p1->active = 1;
        ++((Actor *)a4)->phase;
    case 1:
        ((Actor *)a4)->p0->active = ((Actor *)a4)->owner->visible;
        ((Actor *)a4)->p1->active = ((Actor *)a4)->owner->visible;
        break;
    default:
        return object_destroy_and_unlink(a4);
    }
}
