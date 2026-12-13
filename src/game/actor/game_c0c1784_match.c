/* @unit 0c0c1784-0c0c18dc @fill 00 */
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
/* manual: typed duration and side records with the original script advance and input branches. */
void ai_script_step_timed_strafe(Object *o)
{
    short duration, a;
    int angle, b;
    duration = *ai_script_cursor++;
    switch (ai_player_records[ai_current_player].state) {
    case 0:
        ai_script_step_done = 0;
        ai_player_records[ai_current_player].side = rand() % 2;
        ai_player_records[ai_current_player].duration = duration;
        ai_player_records[ai_current_player].state++;
    case 1:
        ai_script_step_done = 0;
        angle = actor_predict_target_heading(o);
        a = actor_heading_direction_mask(angle + 0x4000);
        b = actor_heading_direction_mask(angle + 0xc000);
        if (ai_player_records[ai_current_player].side)
            o->input |= a;
        else
            o->input |= b;
        if (--ai_player_records[ai_current_player].duration == 0)
            ai_player_records[ai_current_player].state++;
        break;
    case 2:
        ai_script_step_done = 1;
        ai_substate_clear();
        ai_player_records[ai_current_player].script = (int)ai_script_cursor;
        break;
    }
}
