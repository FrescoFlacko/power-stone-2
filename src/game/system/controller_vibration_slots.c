/* @unit 0c07bc8c-0c07c4b0 @data 0c1c5da0-0c1c5da8 @fill 00:EE -extra=a=400 */
#include "ps2_actor.h"
#include "ps2_system.h"
/* Controller vibration: per-player pattern slots, port routing and timers. */


typedef struct VibPattern {
    unsigned char power;
    unsigned char freq;
    unsigned char inc;
    char pad3;
    short time;
} VibPattern;

typedef struct VibConfig {
    char pad0[12];
    signed char enabled[2];
} VibConfig;

extern GamePlayer player_table[4];
extern VibSlot vib_player_slots[4];
extern VibConfig vib_player_configs[];
extern unsigned char scene_state_mode1[];
extern int vib_player_ports[4][2];
extern int vib_actor_port_table[4][2];
extern VibPattern vib_patterns[];

extern int *pdGetPeripheralInfo(int);
extern int pdVibSetStopTime(int, unsigned char *, unsigned char *, int);
extern int pdVibStart(int, void *, int);
extern int pdVibMxStop(int);
extern int save_profile_get_status_flag(void);
extern int round_is_active_stage_three(void);
extern int collision_body_rising(GamePlayer *);

int vib_actor_suppressed(GamePlayer *a)
{
    if (a->busy || !a->present ||
        ((VibConfig *)((char *)&vib_player_configs[a->player] + (a->port_mode == 2 ? 1 : 0)))
                ->enabled[0] == 0) {
        return 1;
    }
    return 0;
}

int vib_actor_select_port(GamePlayer *a)
{
    int n = 0;
    char pl;
    int *i1;
    int *i2;

    if (scene_state_mode1[0] == 2) {
        if (!(a->vib_flag0 & 2)) {
            n++;
            if (!(a->vib_flag1 & 2)) {
                return 99;
            }
        }
        return vib_player_ports[a->player][n];
    }
    pl = a->player;
    if (!pl || pl == 2) {
        i1 = pdGetPeripheralInfo(1);
        i2 = pdGetPeripheralInfo(2);
    } else {
        i1 = pdGetPeripheralInfo(7);
        i2 = pdGetPeripheralInfo(8);
    }
    if (*i1 & 0x100) {
        a->vib_flag0 |= 2;
    }
    if (*i2 & 0x100) {
        a->vib_flag1 |= 2;
    }
    if (!(a->vib_flag0 & 2)) {
        n++;
        if (a->vib_flag1 & 2) {
        } else {
            return 99;
        }
    }
    if ((signed char)save_profile_get_status_flag() == 0) {
        pl = a->player;
        if (!pl || pl == 1) {
            return vib_actor_port_table[a->player][n];
        }
    } else {
        if (a->player == 2 || a->player == 3) {
            return vib_actor_port_table[a->player][n];
        }
    }
    return 99;
}

void vib_actor_start_pattern(GamePlayer *a, int pattern)
{
    unsigned char unit[1] = {1};
    unsigned char time[1] = {3};
    unsigned int port;
    VibPattern *p;

    if (vib_actor_suppressed(a) != 0) {
        return;
    }
    if (round_is_active_stage_three() == 0) {
        return;
    }
    if (a->busy != 0) {
        return;
    }
    if ((port = vib_actor_select_port(a)) == 99) {
        return;
    }
    vib_player_slots[a->player].unit[0] = 1;
    vib_player_slots[a->player].unit[1] = vib_patterns[pattern].power;
    vib_player_slots[a->player].unit[2] = vib_patterns[pattern].freq;
    vib_player_slots[a->player].unit[3] = vib_patterns[pattern].inc;
    vib_player_slots[a->player].unit[4] = 0;
    time[0] = vib_patterns[pattern].time > 255 ? 255 : vib_patterns[pattern].time;
    pdVibSetStopTime(port, unit, time, 1);
    vib_player_slots[a->player].start = 2;
    vib_player_slots[a->player].stop = vib_patterns[pattern].time;
}

void vib_actor_start_pattern_ungated(GamePlayer *a, int pattern)
{
    unsigned char unit[1] = {1};
    unsigned char time[1] = {3};
    unsigned int port;
    VibPattern *p;

    if (vib_actor_suppressed(a) != 0) {
        return;
    }
    if (a->busy != 0) {
        return;
    }
    if ((port = vib_actor_select_port(a)) == 99) {
        return;
    }
    vib_player_slots[a->player].unit[0] = 1;
    vib_player_slots[a->player].unit[1] = vib_patterns[pattern].power;
    vib_player_slots[a->player].unit[2] = vib_patterns[pattern].freq;
    vib_player_slots[a->player].unit[3] = vib_patterns[pattern].inc;
    vib_player_slots[a->player].unit[4] = 0;
    time[0] = vib_patterns[pattern].time > 255 ? 255 : vib_patterns[pattern].time;
    pdVibSetStopTime(port, unit, time, 1);
    vib_player_slots[a->player].start = 2;
    vib_player_slots[a->player].stop = vib_patterns[pattern].time;
}

void vib_actor_start_custom(GamePlayer *a, char power, char freq, unsigned char stop)
{
    unsigned char unit[1] = {1};
    unsigned char time[1] = {3};
    unsigned int port;

    if (vib_actor_suppressed(a) != 0) {
        return;
    }
    if (a->busy != 0) {
        return;
    }
    if ((port = vib_actor_select_port(a)) == 99) {
        return;
    }
    vib_player_slots[a->player].unit[0] = 1;
    vib_player_slots[a->player].unit[1] = 1;
    vib_player_slots[a->player].unit[2] = power;
    vib_player_slots[a->player].unit[3] = freq;
    vib_player_slots[a->player].unit[4] = 0;
    time[0] = 255;
    pdVibSetStopTime(port, unit, time, 1);
    vib_player_slots[a->player].start = 2;
    vib_player_slots[a->player].stop = stop;
}

void vib_actor_start_secondary_port(GamePlayer *a)
{
    unsigned char unit[1] = {1};
    unsigned char time[1] = {3};
    unsigned int port;

    port = vib_player_ports[a->player][1];
    vib_player_slots[a->player].unit[0] = 1;
    time[0] = 255;
    pdVibSetStopTime(port, unit, time, 1);
    vib_player_slots[a->player].start = 2;
}

void vib_players_start_pattern(int pattern)
{
    int i;

    for (i = 0; i < 4; i++) {
        vib_actor_start_pattern(&player_table[i], pattern);
    }
}

void vib_players_start_pattern_ungated(int pattern)
{
    int i;

    for (i = 0; i < 4; i++) {
        vib_actor_start_pattern_ungated(&player_table[i], pattern);
    }
}

void vib_players_start_pattern_filtered(int pattern)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (collision_body_rising(&player_table[i]) != 0) {
            vib_actor_start_pattern(&player_table[i], pattern);
        }
    }
}

void vib_slots_clear_timers(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        vib_player_slots[i].stop = 0;
        vib_player_slots[i].start = 0;
    }
}

void vib_players_tick_timers(void)
{
    int i;
    GamePlayer *a;
    int port;

    for (i = 0; i < 4; i++) {
        a = &player_table[i];
        port = vib_actor_select_port(a);
        if (port == 99) {
            continue;
        }
        if (vib_actor_suppressed(a) == 0) {
            if (vib_player_slots[a->player].start != 0) {
                if (--vib_player_slots[a->player].start == 0) {
                    pdVibStart(port, vib_player_slots[a->player].unit, 1);
                }
            }
            if (vib_player_slots[a->player].stop != 0) {
                if (--vib_player_slots[a->player].stop == 0) {
                    pdVibMxStop(port);
                }
            }
        } else {
            if (vib_player_slots[a->player].stop != 0) {
                if (--vib_player_slots[a->player].stop == 0) {
                    pdVibMxStop(port);
                }
            }
        }
    }
}

void vib_actor_tick_secondary_port(GamePlayer *a)
{
    int port;

    port = vib_player_ports[a->player][1];
    if (vib_player_slots[a->player].start != 0) {
        if (--vib_player_slots[a->player].start == 0) {
            pdVibStart(port, vib_player_slots[a->player].unit, 1);
        }
    }
    if (vib_player_slots[a->player].stop != 0) {
        if (--vib_player_slots[a->player].stop == 0) {
            pdVibMxStop(port);
        }
    }
}

void vib_actor_stop(GamePlayer *a)
{
    int port;
    VibSlot *s;

    s = &vib_player_slots[a->player];
    s->start = s->stop = 0;
    if ((port = vib_actor_select_port(a)) == 99) {
        return;
    }
    pdVibMxStop(port);
}

void vib_stop_all_ports(void)
{
    pdVibMxStop(1);
    pdVibMxStop(2);
    pdVibMxStop(7);
    pdVibMxStop(8);
    pdVibMxStop(13);
    pdVibMxStop(14);
    pdVibMxStop(19);
    pdVibMxStop(20);
}

int vib_players_any_port(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (vib_actor_select_port(&player_table[i]) != 99) {
            return 1;
        }
    }
    return 0;
}
