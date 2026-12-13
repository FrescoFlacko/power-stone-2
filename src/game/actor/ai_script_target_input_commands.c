/* @unit 0c0c1d6c-0c0c212c @fill 00 -extra=a=400 */
#include "ps2_actor.h"

typedef GamePlayer Actor;
extern AiPlayerRecord ai_player_records[];
extern unsigned char ai_current_player;
extern short ai_script_step_done;
extern short *ai_script_cursor;
#define RECORD ai_player_records[(unsigned short)ai_current_player]
#define TARGET ((Actor *)RECORD.target)
#define DONE ai_script_step_done
int actor_predict_target_heading(Actor *);
int actor_get_cached_target_heading(Actor *);
int actor_heading_direction_mask(int);
int ai_target_relative_heading(Actor *);
void ai_substate_clear(void);
int math_atan_angle16(float);

void ai_script_step_timed_target_input(Actor *o)
{
    int angle = actor_predict_target_heading(o);
    short toward, away, duration;
    if ((unsigned short)(angle - (short)RECORD.heading + 0x1000) < 0x2000)
        angle = RECORD.heading;
    else
        RECORD.heading = angle;
    toward = actor_heading_direction_mask(angle);
    away = actor_heading_direction_mask(angle + 0x8000);
    duration = *ai_script_cursor++;
    if (!RECORD.target)
        goto complete;
    if (TARGET->active == 0) {
        if (!TARGET->present)
            goto complete;
    } else {
        if (!TARGET->update || !TARGET->visible)
            goto complete;
    }
    switch (RECORD.state) {
    case 0:
        DONE = 0;
        if (!duration)
            duration = 1;
        if (duration > 0) {
            RECORD.duration = duration;
            RECORD.side = 1;
        } else {
            RECORD.duration = -duration;
            RECORD.side = 0;
        }
        RECORD.state++;
    case 1:
        DONE = 0;
        if (RECORD.side)
            o->held_buttons |= toward;
        else
            o->held_buttons |= away;
        if (--RECORD.duration == 0)
            RECORD.state++;
        break;
    case 2:
    complete:
        DONE = 1;
        ai_substate_clear();
        RECORD.script = (int)ai_script_cursor;
        break;
    }
}

void ai_script_wait_target_heading_gate(Actor *o)
{
    register AiPlayerRecord *tab;
    unsigned char *idx;
    short *done;
    done = &ai_script_step_done;
    idx = &ai_current_player;
    tab = ai_player_records;
    switch (tab[(unsigned short)*idx].state) {
    case 0:
        *done = 0;
        tab[(unsigned short)*idx].duration = 10;
        tab[(unsigned short)*idx].state++;
        break;
    case 1:
        *done = 0;
        if (--tab[(unsigned short)*idx].duration == 0 || ai_target_relative_heading(o) >= 0x2000)
            tab[(unsigned short)*idx].state++;
        break;
    case 2:
        *done = 1;
        ai_substate_clear();
        tab[(unsigned short)*idx].script = (int)ai_script_cursor;
        break;
    }
}

void ai_script_steer_cached_heading(Actor *o)
{
    register int toward;
    int heading;
    register int facing = actor_predict_target_heading(o);
    short mask;
    toward = actor_get_cached_target_heading(o);
    if (facing - toward > 0) {
        if (facing - toward <= 0x4000) {
            mask = actor_heading_direction_mask(toward + 0x5555);
            goto apply_adjusted;
        }
        goto use_f;
    } else {
        if (toward - facing <= 0x4000)
            goto adjust;
    use_f:
        heading = facing;
        goto direction;
    adjust:
        heading = toward - 0x5555;
    direction:
        mask = actor_heading_direction_mask(heading);
        o->held_buttons |= mask;
        goto next_command;
    }
apply_adjusted:
    o->held_buttons |= mask;
next_command:
    DONE = 1;
    ai_substate_clear();
    RECORD.script = (int)ai_script_cursor;
}

int ai_waypoint_biased_relative_heading(Actor *p)
{
    float dx = RECORD.tx - p->position.x;
    float dz = RECORD.tz - p->position.z;
    int angle;
    if (dx == 0.0f)
        dx = 1e-6f;
    angle = math_atan_angle16((-dz) / dx);
    if (dx < 0.0f)
        angle += 0x8000;
    angle += 0x5000;
    {
        unsigned short turn = (angle - p->heading) + 0x1000;
        return turn;
    }
}

int actor_get_low_heading_word(Actor *p)
{
    unsigned short angle = p->heading;
    return angle;
}
