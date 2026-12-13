/* @unit 0c0c212c-0c0c224c @fill 00 -extra=a=400 */
#include "ps2_main_state.h"
#include "ps2_item.h"
#include "ps2_actor.h"
extern char item_definition_hold_classes[];
typedef struct {
    char pad0;
    signed char group;
    char pad2[42];
    float y;
    char pad30[1004];
    unsigned char kind;
    char pad41d[3];
    short timer;
    signed char flag422;
    char pad423[2];
    signed char flag425;
    short flag426;
} Actor;
typedef struct {
    signed char flag;
    char pad[51];
} Attr;
extern GamePlayer player_table[];
extern ItemInfo item_definitions[];
extern float stage_fall_out_y;
extern GameState game_state;
void item_animation_flags_clear(Actor *e)
{
    e->flag422 = 0;
    e->flag425 = 0;
    e->flag426 = 0;
}
int item_animation_type_two_complete(Actor *e)
{
    if (((Attr *)item_definition_hold_classes)[e->kind].flag == 2) {
        if (--e->timer <= 0) {
            e->timer = 0;
            return 1;
        }
    }
    return 0;
}
int item_animation_type_one_complete(Actor *e)
{
    GamePlayer *player = &player_table[e->group];
    int kind;
    if ((game_state.stage == 0 && game_state.position_set == 1) || game_state.phase < 2)
        return 0;
    if ((kind = e->kind) == 70 || kind == 71 || kind == 72) {
        if (item_definitions[e->kind].hold_class == 1) {
            if (--e->timer <= 0) {
                e->timer = 0;
                if (player->action == 7)
                    return 0;
                return 1;
            }
        }
    } else {
        if (item_definitions[e->kind].hold_class == 1) {
            if (--e->timer <= 0) {
                e->timer = 0;
                return 1;
            }
        }
    }
    return 0;
}
int item_below_stage_height(Actor *e)
{
    return e->y < stage_fall_out_y ? 1 : 0;
}
