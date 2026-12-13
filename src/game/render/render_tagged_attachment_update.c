/* @unit 0c15a350-0c15a404 @fill 00 -extra=a=400 */
#include "ps2_actor.h"
typedef struct Model {
    char pad[0x82];
    unsigned char id;
} Model;
typedef struct Player {
    char pad[0x15];
    signed char phase;
    char pad16[0x118 - 0x16];
    Model *model;
    char pad11c[0x3715 - 0x11c];
    signed char action;
    char pad3716[0x3938 - 0x3716];
} Player;
typedef struct Actor {
    /* tagged */
    char pad;
    signed char player;
    char pad2[0x1e - 2];
    short timer;
    short model_id;
} Actor;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
#define players player_table
struct Actor;
extern void object_destroy_and_unlink(struct Actor *);
extern void render_tick_attachment_trail_mesh(struct Actor *);
#define PLAYER(e) ((Player *)(player_table + (short)(e)->player * (short)0x3938))

void render_update_tagged_attachment(Actor *e)
{
    register Player *roster = players;
    Player *p = &roster[e->player];
    int action;
    int phase = roster[e->player].phase;
    if (phase != 0 && phase != 2) {
        object_destroy_and_unlink(e);
        return;
    }
    if (roster[e->player].phase != 2) {
        if ((action = roster[e->player].action) != 7 && action != 26 && action != 12 &&
            action != 19 && action != 20) {
            object_destroy_and_unlink(e);
            return;
        }
    }
    if (e->model_id != p->model->id) {
        if (e->timer > 8) {
            e->timer = 8;
            e->model_id = p->model->id;
        }
    }
    render_tick_attachment_trail_mesh(e);
}
