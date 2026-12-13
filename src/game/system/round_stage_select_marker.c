/* @unit 0c04434c-0c0449c4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart SelectionPart;
typedef struct {
    signed char active;
    unsigned char _pad_01[23];
    Vec3 scale;
} SelectionEffect;
typedef struct SelectionObject {
    unsigned char _pad_00[2];
    signed char kind;
    unsigned char _pad_03[17];
    signed char phase;
    unsigned char _pad_15[7];
    short timer;
    unsigned char _pad_1e[10];
    Vec3 position;
    Ang3 rotation;
    unsigned char _pad_40[104];
    signed char visible;
    unsigned char _pad_a9[27];
    SelectionPart *parts[2];
    SelectionEffect *effect;
} SelectionObject;
typedef struct {
    char pad[2];
    signed char character;
    char tail[14645];
} SelectionPlayer;
extern SelectionPlayer player_table[];
extern SelectionPlayer player_table_entry1[];
extern SelectionPlayer player_table_entry2[];
extern SelectionPlayer player_table_entry3[];
extern SelectionObject *select_portrait_card_slots[];
extern SelectionObject *selection_object_slots[];
extern unsigned char scene_state_mode4[];
extern unsigned char requested_player_mask;
extern unsigned char active_player_mask;
extern signed char select_portrait_effect_mask;
extern void object_destroy_and_unlink(void *);
#define TARGET(e, players, objects) ((objects)[(players)[(e)->kind].character])
#define selection_target(e) TARGET(e, player_table, select_portrait_card_slots)

void select_portrait_marker_states(SelectionObject *p)
{
    int bit;
    switch (p->phase) {
    case 0:
        selection_object_slots[p->kind] = p;
        if (p->kind == 14 || p->kind == 15)
            p->visible = 0;
        goto advance;
    case 1:
        if (scene_state_mode4[1] != 2)
            return;
        if (scene_state_mode4[2] != 2)
            return;
        goto advance;
    case 2:
        bit = 1;
        if (((active_player_mask & bit) && player_table[0].character == p->kind) ||
            ((active_player_mask & 2) && player_table_entry1[0].character == p->kind) ||
            ((active_player_mask & 4) && player_table_entry2[0].character == p->kind) ||
            ((active_player_mask & 8) && player_table_entry3[0].character == p->kind))
            goto found;
        if (p->kind == 0 && (((active_player_mask & bit) && player_table[0].character == 15) ||
                             ((active_player_mask & 2) && player_table_entry1[0].character == 15) ||
                             ((active_player_mask & 4) && player_table_entry2[0].character == 15) ||
                             ((active_player_mask & 8) && player_table_entry3[0].character == 15)))
            goto found;
        if (p->kind == 1 &&
            (((active_player_mask & bit) && player_table[0].character == 14) ||
             ((active_player_mask & 2) && player_table_entry1[0].character == 14) ||
             ((active_player_mask & 4) && player_table_entry2[0].character == 14) ||
             ((active_player_mask & 8) && player_table_entry3[0].character == 14))) {
        found:
            p->timer = 30;
            goto advance;
        }
        return;
    case 3:
        p->parts[0]->rotation.y += -728;
        if (--p->timer)
            return;
    advance:
        p->phase++;
        break;
    default:
        object_destroy_and_unlink(p);
        return;
    case 4:
        return;
    }
}

void select_portrait_follow_states(register SelectionObject *e)
{
    SelectionEffect *r;
    SelectionObject **firstObjects;
    SelectionPlayer *firstPlayers;
    switch (firstObjects = select_portrait_card_slots, firstPlayers = player_table, e->phase) {
    case 0:
        e->visible = 0;
        e->phase++;
        break;
    case 1:
        if (requested_player_mask & (1 << e->kind))
            e->phase++;
        if (active_player_mask & (1 << e->kind))
            e->phase = 8;
        break;
    case 2:
        if (TARGET(e, firstPlayers, firstObjects)->visible) {
            e->position = TARGET(e, firstPlayers, firstObjects)->position;
            e->rotation = selection_target(e)->rotation;
            e->parts[0]->position = selection_target(e)->parts[0]->position;
            e->parts[0]->rotation.x = 5461;
            e->parts[0]->rotation = selection_target(e)->parts[0]->rotation;
            e->visible = 1;
            e->phase++;
        }
        break;
    case 3:
        e->position = TARGET(e, firstPlayers, firstObjects)->position;
        e->rotation = selection_target(e)->rotation;
        e->parts[0]->position = selection_target(e)->parts[0]->position;
        e->parts[0]->rotation = selection_target(e)->parts[0]->rotation;
        if (select_portrait_effect_mask & (1 << e->kind)) {
            r = selection_target(e)->effect;
            r->scale.x = 1.0f;
            r->scale.y = 1.0f;
            r->scale.z = 1.0f;
            r->active = 1;
            e->timer = 20;
            e->phase++;
        }
        break;
    case 4:
        e->position = TARGET(e, firstPlayers, firstObjects)->position;
        e->rotation = selection_target(e)->rotation;
        e->parts[0]->position = selection_target(e)->parts[0]->position;
        e->parts[0]->rotation = selection_target(e)->parts[0]->rotation;
        r = selection_target(e)->effect;
        if (r->scale.x > 0.0f) {
            r->scale.x -= 0.05f;
            r->scale.y -= 0.05f;
            r->scale.z -= 0.05f;
            if (r->scale.x < 0.0f) {
                r->scale.x = 0.0f;
                r->scale.y = 0.0f;
                r->scale.z = 0.0f;
                r->active = 0;
            }
        }
        if (--e->timer == 0) {
            e->timer = 20;
            e->phase++;
        }
        break;
    case 5:
        e->position = TARGET(e, firstPlayers, firstObjects)->position;
        e->rotation = selection_target(e)->rotation;
        e->parts[0]->position = selection_target(e)->parts[0]->position;
        e->parts[0]->rotation = selection_target(e)->parts[0]->rotation;
        if (--e->timer == 0)
            e->phase++;
        break;
    case 6:
        e->position = TARGET(e, firstPlayers, firstObjects)->position;
        e->rotation = selection_target(e)->rotation;
        e->parts[0]->position = selection_target(e)->parts[0]->position;
        e->parts[0]->rotation = selection_target(e)->parts[0]->rotation;
        if (!selection_target(e)->visible)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    case 8:
        if (TARGET(e, firstPlayers, firstObjects)->visible) {
            e->position = TARGET(e, firstPlayers, firstObjects)->position;
            e->rotation = selection_target(e)->rotation;
            e->parts[0]->position = selection_target(e)->parts[0]->position;
            e->parts[0]->rotation = selection_target(e)->parts[0]->rotation;
            e->visible = 1;
            e->phase++;
        }
        break;
    case 9:
        e->position = TARGET(e, firstPlayers, firstObjects)->position;
        e->rotation = selection_target(e)->rotation;
        e->parts[0]->position = selection_target(e)->parts[0]->position;
        e->parts[0]->rotation = selection_target(e)->parts[0]->rotation;
        if (!selection_target(e)->visible)
            e->phase++;
        break;
    }
}
