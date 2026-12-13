/* @unit 0c0d7d0c-0c0d7e24 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
extern char stage_item_hidden_wait_positions[];
extern char stage_item_hidden_wait_headings[];
typedef Vec3 Vector;
typedef struct Actor {
    char pad0[2];
    signed char kind;
    char pad3[17];
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[10];
    Vector position;
    char pad34[4];
    int angle;
    char pad3c[108];
    signed char visible;
    char pada9[125];
    signed char mode;
} Actor;
extern GameState game_state;
#define stage game_state
void object_destroy_and_unlink(Actor *);
void stage_item_hidden_wait_tick(Actor *e)
{
    int kind;
    switch (e->phase) {
    case 0:
        e->position = ((Vector *)stage_item_hidden_wait_positions)[e->kind];
        e->angle =
            (int)((float)((int *)stage_item_hidden_wait_headings)[e->kind] * 65536.0f / 360.0f);
        e->mode = 2;
        e->visible = 0;
        kind = e->kind;
        if (kind >= 2 && kind < 8)
            e->timer = 1800;
        else
            e->timer = 1;
        e->phase++;
    case 1:
        if (--e->timer == 0) {
            e->visible = 1;
            e->phase++;
        }
        break;
    case 2:
        if (stage.position_set > 0 && e->kind >= 0 && e->kind < 2) {
            e->timer = 900;
            e->phase++;
        }
        if (stage.position_set > 1 && e->kind >= 2 && e->kind < 8) {
            e->timer = 1;
            e->phase++;
        }
        break;
    default:
        if (--e->timer == 0)
            object_destroy_and_unlink(e);
    }
}
