/* @unit 0c0c18dc-0c0c1a10 @fill 00 */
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
extern int actor_get_cached_target_heading(Object *);
extern int ai_target_point_planar_distance(Object *);

void ai_command_seek_target_range(Object *player)
{
    register Record *commands;
    register int heading = actor_get_cached_target_heading(player);
    Record *record = &(commands = ai_player_records)[ai_current_player];
    short toward, away;
    short target;
    int distance;
    if ((unsigned short)(heading - (*(short *)&record->heading) + 0x1000) < 0x2000)
        heading = record->heading;
    else
        record->heading = heading;
    {
        short mask = actor_heading_direction_mask(heading);
        toward = mask;
    }
    away = actor_heading_direction_mask(heading + 0x8000);
    target = *ai_script_cursor++;
    distance = ai_target_point_planar_distance(player);
    {
        short stop = 0;
        switch (commands[ai_current_player].state) {
        case 0:
            ai_script_step_done = stop;
            ++commands[ai_current_player].state;
            /* fall through */
        case 1:
            ai_script_step_done = stop;
            {
                int measured = (short)distance;
                register int wanted = target;
                if (wanted < measured - 20) {
                    player->input |= toward;
                    return;
                } else if (wanted > measured + 20) {
                    short *buttons;
                    *(buttons = &player->input) |= away;
                    goto done;
                } else
                    ++commands[ai_current_player].state;
            }
            break;
        case 2:
            ai_script_step_done = 1;
            ai_substate_clear();
            commands[ai_current_player].script = (int)ai_script_cursor;
            break;
        }
    }
done:
    return;
}
