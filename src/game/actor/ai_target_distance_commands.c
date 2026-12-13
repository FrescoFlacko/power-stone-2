/* @unit 0c0c1a10-0c0c1c34 @fill 00 */
#include "ps2_actor.h"

extern unsigned char ai_current_player;
extern char ai_player_records[];
extern short ai_script_step_done;
extern short *ai_script_cursor;
extern char ai_player_saved_script_cursors[];
extern int actor_get_cached_target_heading(GamePlayer *);
extern int ai_target_point_planar_distance(GamePlayer *);
extern unsigned short actor_heading_direction_mask(int);
extern void ai_substate_clear(void);

#define RECORD                               \
    (*(AiPlayerRecord *)(ai_player_records + \
                         (unsigned short)ai_current_player * (unsigned short)612))

void ai_command_hold_target_distance(GamePlayer *actor)
{
    int angle = actor_get_cached_target_heading(actor);
    unsigned short toward, away;
    short target, distance;

    if ((unsigned short)(angle - (short)RECORD.heading + 4096) < 8192) {
        angle = RECORD.heading;
    } else {
        RECORD.heading = angle;
    }
    toward = actor_heading_direction_mask(angle);
    away = actor_heading_direction_mask(angle + 32768);
    target = *ai_script_cursor++;
    distance = ai_target_point_planar_distance(actor);
    switch (RECORD.state) {
    case 0:
        ai_script_step_done = 0;
        if (actor->action == 21) {
            RECORD.state = 4;
            goto fine_adjust;
        }
        RECORD.duration = 1;
        ++RECORD.state;
        /* fall through */
    case 1:
        ai_script_step_done = 0;
        if (--RECORD.duration != 0)
            break;
        goto advance;
    case 2:
        ai_script_step_done = 0;
        if (target < distance - 20)
            actor->held_buttons |= toward;
        if (target > distance + 20)
            actor->held_buttons |= away;
        goto advance;
    case 3:
        ai_script_step_done = 0;
        ++RECORD.state;
        break;
    case 4:
    fine_adjust:
        ai_script_step_done = 0;
        if (target < distance - 20) {
            actor->held_buttons |= toward;
            return;
        }
        if (target > distance + 20) {
            actor->held_buttons |= away;
            return;
        }
        if (target < distance - 10)
            actor->held_buttons |= toward;
        if (target > distance + 10)
            actor->held_buttons |= away;
    advance:
        if (0U)
            actor->held_buttons = toward;
        ++RECORD.state;
        break;
    case 5:
        ai_script_step_done = 1;
        ai_substate_clear();
        RECORD.script = (int)ai_script_cursor;
        break;
    }
}

void ai_command_noop(void)
{
}

void ai_command_finish_save_resume(void)
{
    ai_script_step_done = 1;
    ai_substate_clear();
    *(short **)(ai_player_saved_script_cursors +
                (unsigned short)ai_current_player * (unsigned short)612) = ai_script_cursor;
}
