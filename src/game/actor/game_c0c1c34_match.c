/* @unit 0c0c1c34-0c0c1d6c @fill 00 */
#include "ps2_actor.h"
typedef AiPlayerRecord Record;
typedef struct {
    char pad[1068];
    short input;
} Object;
extern Record ai_player_records[];
extern unsigned char ai_current_player;
extern short ai_script_step_done;
extern short *ai_script_cursor;
int actor_predict_target_heading(Object *);
int actor_heading_direction_mask(int);
int rand(void);
void ai_substate_clear(void);
/* manual: typed script records, separate state cases and original input branches. */
void ai_script_step_double_tap_strafe(Object *o)
{
    unsigned char *index = &ai_current_player;
    int angle = actor_predict_target_heading(o);
    short right = actor_heading_direction_mask(angle + 0x4000);
    short left = actor_heading_direction_mask(angle - 0x4000);
    switch (ai_player_records[*index].state) {
    case 0:
        ai_script_step_done = 0;
        ai_player_records[*index].side = rand() % 2;
        ai_player_records[*index].state++;
    case 1:
        ai_script_step_done = 0;
        if (ai_player_records[*index].side)
            o->input |= right;
        else
            o->input |= left;
        ai_player_records[*index].state++;
        break;
    case 2:
        ai_script_step_done = 0;
        ai_player_records[*index].state++;
        break;
    case 3:
        ai_script_step_done = 0;
        if (ai_player_records[*index].side)
            o->input |= right;
        else
            o->input |= left;
        ai_player_records[*index].state++;
        break;
    case 4:
        ai_script_step_done = 1;
        ai_substate_clear();
        ai_player_records[*index].script = (int)ai_script_cursor;
        break;
    }
}
