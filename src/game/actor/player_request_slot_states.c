/* @unit 0c03036c-0c030dd0 @fill 00 -extra=a=400 */
#include "ps2_main_state.h"
#include "ps2_menu.h"

typedef struct {
    char first;
    unsigned char a, b, c, d;
    char pad5[4];
    unsigned char number;
    char pad0a[0x20 - 0x0a];
    int field20, field24;
    char pad28[0x44 - 0x28];
    short field44;
    char pad46[0x4a - 0x46];
    signed char clock[2];
    char pad4c[0x58 - 0x4c];
    short field58;
    unsigned char pending[4];
    char pad5e[0x78 - 0x5e];
    int index;
    unsigned int active;
    signed char field80, field81, field82;
    char pad83[0x98 - 0x83];
} c0_State;

void *memset(void *, int, unsigned int);

extern c0_State player_selection_slots[4];

extern unsigned char new_entry_player_mask;

extern unsigned char requested_player_mask;

extern unsigned char last_requesting_player_bit;

extern unsigned char active_player_mask;

extern unsigned char continue_player_mask;

extern unsigned char player_request_seen_mask;

extern struct {
    char pad[0x14];
    unsigned short flags;
    char rest[18];
} request_settings[];

extern signed char game_settings_event_mode;

void round_player_clear_choices(int);

typedef unsigned char c1_u8;

typedef signed char c1_s8;

#define c1_B(p, o) (*(c1_s8 *)((c1_u8 *)(p) + (o)))

#define c1_L(p, o) (*(int *)((c1_u8 *)(p) + (o)))

void audio_play_player_sound(int, int);

typedef struct {
    char reserved[68];
    unsigned short state;
    char reserved70[4];
    unsigned char flags[2];
} c3_ObjectFlags;

typedef struct {
    signed char tag, status[4];
    char pad5[0x20 - 5];
    int state[2];
    char pad28[0x56 - 0x28];
    signed char active;
    char pad57;
    short timer;
    char pad5a[0x78 - 0x5a];
    int index, mode;
    signed char flag80, flag81;
} c4_PlayerSlot;

typedef struct {
    char pad0[32];
    unsigned int count;
    char pad24[0x78 - 0x24];
    int player;
} c5_PlayerRequest;

void player_request_slots_reset(void)
{
    int i;
    c0_State *p;
    void *(*clear)(void *, int, unsigned int) = memset;
    unsigned char *q;
    for (i = 0; i < 4; i++) {
        p = &player_selection_slots[i];
        clear(p, 0, sizeof(c0_State));
        {
            unsigned char number = (unsigned char)i;
            p->number = number;
        }
        p->index = i;
        *((int *)(&p->active)) = 0;
        q = (unsigned char *)p;
        q++;
        q[3] = 0;
        q[2] = 0;
        q[1] = 0;
        q[0] = 0;
        q = p->pending;
        q[3] = 0;
        q[2] = 0;
        q[1] = 0;
        q[0] = 0;
        *((unsigned char *)(((int)p) + 74)) = 0;
        p->clock[1] = 0;
    }
    new_entry_player_mask = 0;
    requested_player_mask = 0;
    last_requesting_player_bit = 0;
    active_player_mask = 0;
    continue_player_mask = 0;
    player_request_seen_mask = 0;
}

void player_request_slot_mark_active(c0_State *p)
{
    int zero = 0;
    unsigned char *q = (unsigned char *)p;
    p->active = 1;
    q++;
    q[3] = zero;
    q[2] = zero;
    q[1] = zero;
    q[0] = zero;
}

int player_request_pad_flag(c0_State *p)
{
    return (request_settings[p->index].flags & 0x8000) ? (1) : (0);
}

int player_request_always_available()
{
    int result = 1;
    if (!game_settings_event_mode)
        return 1;
    return result;
}

void player_request_queue_reset(c0_State *p)
{
    new_entry_player_mask |= 1 << p->index;
    requested_player_mask |= 1 << p->index;
    last_requesting_player_bit = 1 << p->index;
    continue_player_mask &= ~(1 << p->index);
    player_request_seen_mask &= ~(1 << p->index);
    p->field20 = (p->field24 = (p->field44 = (p->field80 = (p->field58 = (p->field81 = 0)))));
    p->field82 = -1;
    round_player_clear_choices(p->index);
    return;
}

typedef struct {
    signed char prefix[8], bypass, broadcast, reserved[2], rule, pad, four;
} RequestMode;
extern RequestMode game_settings;

int player_request_activate_slots(c0_State *p, int request)
{
    int i;
    int count;
    int limit;
    unsigned int step;
    int four;
    unsigned char *q;
    if (!player_request_pad_flag(p))
        goto unavailable;
    if ((!game_settings.bypass) && new_entry_player_mask)
        goto unavailable;
    four = 4;
    if (game_settings.rule == four) {
        count = 0;
        for (i = 0; i < four; ++i) {
            if (!((1 << i) & ((unsigned char)new_entry_player_mask)))
                continue;
            ++count;
        }
        if (count > 1)
            goto unavailable;
    }
    if (!game_settings.broadcast) {
        if (!player_request_always_available(p->index, request))
            goto unavailable;
        player_request_queue_reset(p);
        p->active = 2;
        q = ((unsigned char *)p) + 1;
        q[0] = (q[1] = (q[2] = (q[3] = 0)));
    } else {
        if (!player_request_always_available(p->index, request))
            goto unavailable;
        if (game_settings.four)
            limit = four;
        else
            limit = 2;
        p = player_selection_slots;
        i = 0;
        if (limit > 0) {
            step = sizeof(c0_State);
            do {
                player_request_queue_reset(p);
                p->active = 2;
                q = ((unsigned char *)p) + 1;
                q[0] = (q[1] = (q[2] = (q[3] = 0)));
                p = (c0_State *)(((char *)p) + step);
            } while ((++i) < limit);
        }
    }
    return 1;
unavailable:
    return 0;
}

extern signed char data_0c542254;
typedef struct {
    int mode;
    char rest[12];
} RequestGateRecord;

extern RequestGateRecord result_player_states[];
extern signed char clear_time_reward_flag, data_0c5429ac, player_request_countdown_reset;
extern signed char player_request_countdown_pauses[];
typedef struct {
    unsigned short buttons;
    char pad[38];
} ResultPad;
extern ResultPad result_pad_states[];

void player_request_try_start(c0_State *p)
{
    if (!data_0c542254) {
        if ((!game_settings_event_mode) && (result_player_states[p->index].mode != 2)) {
            unsigned char *status;
            int zero = 0;
            p->active = zero, status = (unsigned char *)p + 1;
            status[0] = status[1] = status[2] = status[3] = zero;
        } else {
            if (player_request_activate_slots(p, 0))
                goto play_sound;
            return;
        play_sound:
            audio_play_player_sound(0, 3);
        }
    }
}

void object_clear_request_flags(c3_ObjectFlags *e)
{
    e->state = 0;
    e->flags[0] = 0;
    e->flags[1] = 0;
    return;
}

void player_request_select_idle_mode(c4_PlayerSlot *slot)
{
    int bit;
    if ((((unsigned char)requested_player_mask) & (bit = 1 << slot->index)) ||
        (((unsigned char)active_player_mask) & bit))
        return;
    object_clear_request_flags((c3_ObjectFlags *)slot);
    if (!clear_time_reward_flag && data_0c5429ac) {
        signed char *status;
        slot->mode = 3, status = slot->status;
        status[0] = status[1] = status[2] = status[3] = 0;
    } else {
        signed char *status;
        slot->mode = 4, status = slot->status;
        status[0] = status[1] = status[2] = status[3] = 0;
    }
}
void player_request_mark_and_count(c5_PlayerRequest *request)
{
    requested_player_mask |= 1 << request->player;
    last_requesting_player_bit = 1 << request->player;
    continue_player_mask |= 1 << request->player;
    if ((request->count % 100u) < 99u)
        request->count++;
}

int player_request_accept_slot(c0_State *p, int mode_id)
{
    if (player_request_pad_flag(p)) {
        if (player_request_always_available(p->index, mode_id)) {
            unsigned char *status;
            player_request_mark_and_count((c5_PlayerRequest *)p);
            p->active = 2;
            status = 1 + ((unsigned char *)p);
            status[0] = (status[1] = (status[2] = (status[3] = 0)));
            return 1;
        }
    }
    return 0;
}

typedef struct {
    signed char tag, status0, step, status2, status3;
    char pad5[69];
    signed char seconds[1], tick;
    char pad4c[44];
    int index;
    unsigned int active;
} RequestCountdown;

void player_request_countdown_tick(RequestCountdown *p)
{
    signed char seconds = 9;
    signed char ticks;
    signed char zero;
    int inactive = 4;
    ticks = 89;
    switch (p->step) {
    case 0:
        p->seconds[0] = seconds;
        p->tick = ticks;
        p->step++;
    case 1:
        if (player_request_countdown_reset) {
            p->seconds[0] = seconds;
            p->tick = ticks;
        }

        if ((zero = 0, clear_time_reward_flag)) {
            signed char *status = &p->status0;
            p->seconds[0] = zero;
            p->tick = zero;
            p->active = inactive;
            status[0] = (status[1] = (status[2] = (*(status + 3) = zero)));
            return;
        }
        if (!data_0c542254) {
            if (player_request_countdown_pauses[p->index * (sizeof(c0_State))] == 0) {
                if ((p->tick--) <= 0) {
                    p->seconds[0]--;
                    p->tick = ticks;
                }
                if ((p->seconds[0] < 7) && (result_pad_states[p->index].buttons & 0x3cf))
                    p->tick = zero;
            }
            {
                signed char *remaining = ((signed char *)p) + 74;
                if ((remaining[0] <= 0) && (remaining[1] <= 0)) {
                    signed char *status = &p->status0;
                    p->seconds[0] = zero;
                    p->tick = zero;
                    p->active = inactive;
                    status[0] = (status[1] = (status[2] = (status[3] = zero)));
                    return;
                }
            }
            if (player_request_accept_slot((c0_State *)p, 1))
                audio_play_player_sound(0, 3);
        }
        break;
    default:
        break;
    }
}

extern MenuPad player_pad_inputs[];

typedef struct {
    short timer[1], phase;
} RequestRepeat;

typedef struct {
    char pad0[108];
    unsigned int request_buttons;
    RequestRepeat repeat;
    char pad74[4];
    int index;
} PlayerPadState;

void player_request_update_pad_repeat(PlayerPadState *p)
{
    register MenuPad *pad = player_pad_inputs;
    int repeat_limit = 15;
    p->request_buttons = pad[p->index].press0;
    if (pad[p->index].held0 & 0x3c00) {
        if (p->repeat.timer[0] < repeat_limit)
            ++p->repeat.timer[0];
    } else {
        p->repeat.timer[0] = 0;
    }
    {
        register RequestRepeat *phase = &p->repeat;
        if (!(phase->timer[0] >= repeat_limit))
            return;
        if (!(phase->phase ^= 1))
            return;
    }
    p->request_buttons = pad[p->index].held0;
}


typedef struct {
    signed char tag;
    signed char state;
    signed char step;
    signed char cursor;
    signed char letter;
    signed char rank[3];
    char pad8[2];
    short timer[2];
    char pad0e[0x20 - 0x0e];
    int field20, field24;
    char pad28[0x4a - 0x28];
    signed char clock[2];
    char pad4c[0x56 - 0x4c];
    signed char field56;
    char pad57;
    short field58;
    char pad5a[0x68 - 0x5a];
    char name[4];
    char pad6c[0x78 - 0x6c];
    int index;
    int active;
    signed char field80, field81;
    char pad82[0x98 - 0x82];
} NameSlot;

extern SceneState scene_state;

typedef CreditCountLine ScoreLine;
typedef CreditBoard ScoreBoard;
extern ScoreBoard credit_board;
extern char *credit_counter_glyph_strings[];

extern GameState game_state;

void name_entry_reset_initials(NameSlot *);
void name_entry_handle_input(NameSlot *);
void name_entry_censor_initials(NameSlot *);
void ranking_insert_entry_mode_a(NameSlot *);
void ranking_insert_entry_mode_b(NameSlot *);
int ranking_find_slot_mode_a(NameSlot *);
int ranking_count_higher_players_a(NameSlot *);
int ranking_find_slot_mode_b(NameSlot *);
int ranking_count_higher_players_b(NameSlot *);
void lobby_update_player_icon_and_name(NameSlot *);
void lobby_update_primary_ready_label(c0_State *);
void lobby_update_ready_or_wait_label(c0_State *);
void lobby_update_player_score_label(c0_State *);
void lobby_update_player_marker_label(c0_State *);
void lobby_update_secondary_ready_label(c0_State *);
void text_glyph_queue_string(int, char *);

void player_request_name_entry_tick(NameSlot *p)
{
    int screen = scene_state.stage;
    signed char *status;
    char *q, *s;
    int c;
    int i;

    if (screen == 7 || screen == 8)
        return;
    player_request_update_pad_repeat((PlayerPadState *)p);
    switch (p->step) {
    case 0:
        p->rank[0] = 0;
        p->rank[1] = p->rank[2] = 5;
        if (game_settings.rule == 0)
            p->rank[0] |=
                ((p->rank[2] = ranking_find_slot_mode_a(p) + ranking_count_higher_players_a(p)) < 5)
                    ? 1
                    : 0;
        if (game_settings.rule == 4)
            p->rank[0] |=
                ((p->rank[2] = ranking_find_slot_mode_b(p) + ranking_count_higher_players_b(p)) < 5)
                    ? 2
                    : 0;
        if (p->rank[0]) {
            p->step++;
            p->cursor = 0;
            p->letter = 0;
            p->timer[0] = 1800;
            p->timer[1] = 600;
            name_entry_reset_initials(p);
            return;
        }
        p->active = 5;
        status = &p->state;
        status[0] = status[1] = status[2] = status[3] = 0;
        break;
    case 1:
        name_entry_handle_input(p);
        lobby_update_player_icon_and_name(p);
        if (player_pad_inputs[p->index].held0)
            p->timer[1] = 600;
        if (p->timer[0])
            p->timer[0]--;
        if (p->timer[1])
            p->timer[1]--;
        if (p->timer[0] && p->timer[1])
            return;
        if (p->cursor == 0) {
            for (i = p->cursor, q = p->name + i; q < p->name + 3; q++)
                *q = 'A';
        } else if (p->cursor < 3) {
            for (i = p->cursor, q = p->name + i; q < p->name + 3; q++)
                *q = 32;
        }
        for (q = p->name, s = p->name; s < p->name + 4; q++) {
            c = *s++;
            if (c == 126 || c == 127)
                *q = 32;
        }
        name_entry_censor_initials(p);
        p->timer[0] = 240;
        p->step++;
        break;
    case 2:
        if (scene_state.frame_count & 32)
            lobby_update_player_icon_and_name(p);
        if (--p->timer[0] > 0)
            return;
        p->step++;
        break;
    case 3:
        if (p->rank[0]) {
            if (game_settings.rule == 0) {
                ranking_insert_entry_mode_a(p);
                scene_state.ranked = 1;
            }
            if (game_settings.rule == 4) {
                ranking_insert_entry_mode_b(p);
                scene_state.ranked = 2;
            }
        }
        p->active = 5;
        status = &p->state;
        status[0] = status[1] = status[2] = status[3] = 0;
        goto done;
    default:
    done:;
    }
}

void player_request_clear_slot_state(NameSlot *p)
{
    new_entry_player_mask &= ~(1 << p->index);
    continue_player_mask &= ~(1 << p->index);
    player_request_seen_mask &= ~(1 << p->index);
    p->field20 = (p->field24 = (p->field58 = (p->field80 = (p->field56 = (p->field81 = 0)))));
    round_player_clear_choices(p->index);
}

void player_request_exit_delay_tick(NameSlot *p)
{
    unsigned char *scr = &scene_state.stage;
    int screen = *scr;
    signed char *status;

    if (screen == 7)
        return;
    if (screen == 8)
        return;
    switch (p->step) {
    case 0:
        player_request_clear_slot_state(p);
        p->timer[0] = 180;
        p->step++;
        break;
    case 1:
        if (p->timer[0])
            p->timer[0]--;
        if (p->timer[0] == 0) {
            p->active = 0;
            status = &p->state;
            status[0] = status[1] = status[2] = status[3] = 0;
        }
        break;
    }
}

void player_request_slots_update(void)
{
    int i, n;
    c0_State *p;
    int rule = game_settings.rule;

    if (rule == 0)
        n = 4;
    if (rule == 4)
        n = 4;
    for (i = 0; i < n; i++) {
        p = &player_selection_slots[i];
        switch (p->active) {
        case 0:
            player_request_slot_mark_active(p);
            lobby_update_primary_ready_label(p);
            break;
        case 1:
            player_request_try_start(p);
            lobby_update_ready_or_wait_label(p);
            break;
        case 2:
            player_request_select_idle_mode((c4_PlayerSlot *)p);
            lobby_update_player_score_label(p);
            break;
        case 3:
            player_request_countdown_tick((RequestCountdown *)p);
            lobby_update_player_marker_label(p);
            break;
        case 4:
            player_request_name_entry_tick((NameSlot *)p);
            break;
        case 5:
            player_request_exit_delay_tick((NameSlot *)p);
            lobby_update_secondary_ready_label(p);
            break;
        }
    }
    game_state.clock[0] = 0;
    game_state.clock[1] = 0;
    for (i = 0; i < 4; i++) {
        if (game_state.clock[0] * 100 + game_state.clock[1] <
            player_selection_slots[i].clock[0] * 100 + player_selection_slots[i].clock[1]) {
            game_state.clock[0] = player_selection_slots[i].clock[0];
            game_state.clock[1] = player_selection_slots[i].clock[1];
        }
    }
}
