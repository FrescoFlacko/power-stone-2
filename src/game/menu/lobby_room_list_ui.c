/* @unit 0c02bd48-0c02c184 @fill 00 */
#include "ps2_lobby.h"
#include "ps2_math.h"
typedef struct {
    char pad0[20];
    signed char state;
    signed char phase;
    char pad16[5];
    signed char frame;
    char pad1c[6];
    short timer;
    char pad24[4];
    float x, y, z;
    char pad34[12];
    float sx, sy, sz;
    char pad4c[92];
    signed char visible;
    char pada9[3];
    unsigned short flags;
} Object;
extern unsigned char lobby_room_list_substep;
extern unsigned char lobby_room_list_state;
extern signed char data_0c30ef16, data_0c30ef17;
extern short lobby_room_list_delay;
extern signed char net_lobby_room_count, net_lobby_room_cursor, net_lobby_phase;
extern signed char lobby_room_list_page, lobby_room_list_row, lobby_room_list_prev_page,
    lobby_room_list_prev_row, lobby_room_list_locked;
extern signed char lobby_room_list_scroll;
extern NetLobbyRoomView data_0c309e0c[];
extern float lobby_highlight_sprite_positions[];
extern Vec3 lobby_room_cursor_positions[];
extern char *lobby_room_person_mark[];
extern char *lobby_room_status_marks[];
extern char lobby_room_value_format[];
extern void screen_fade_out_start(int, int, int);
extern void game_reset_flags_and_state(void);
extern void menu_sprite_idle_color_pulse(Object *);
extern signed char menu_tick_sprite_scale_pulse(Object *);
extern void font_text_set_palette(int);
extern void font_text_queue_append_string(float, float, float, char *);
extern int runtime_sprintf(char *, const char *, ...);

void lobby_fadeout_and_reset_step(void)
{
    switch (lobby_room_list_substep) {
    case 0:
        lobby_room_list_substep++;
        screen_fade_out_start(0xff000000, 0, 20);
        lobby_room_list_delay = 20;
    case 1:
        if (--lobby_room_list_delay > 0)
            return;
        lobby_room_list_state = lobby_room_list_substep = data_0c30ef16 = data_0c30ef17 = 0;
        game_reset_flags_and_state();
    }
}

void lobby_noop_callback(void)
{
}

void lobby_sprite_advance_once(Object *p)
{
    switch (p->state) {
    case 0:
        ++p->state;
        return;
    default:
        return;
    }
}

void lobby_highlight_sprite_step(Object *p)
{
    if (p->state == 0) {
        p->state++;
        p->frame = 0;
        p->timer = 0;
        p->sx = 1.0f;
        p->sy = 1.0f;
        p->sz = 1.0f;
        {
            float *pos = lobby_highlight_sprite_positions;
            p->x = pos[0];
            p->y = pos[1];
        }
    }
    if (data_0c309e0c[net_lobby_room_cursor].active && net_lobby_phase == 4)
        p->visible = 1;
    else
        p->visible = 0;
    menu_sprite_idle_color_pulse(p);
    if (lobby_room_list_page != lobby_room_list_prev_page) {
        float *pos = lobby_highlight_sprite_positions;
        p->x = pos[0];
        p->y = pos[1];
    }
    if (lobby_room_list_locked != 0) {
        p->frame = 0;
        p->timer = 0;
        p->sy = p->sx = 1.0f;
    }
}

void lobby_room_cursor_sprite_step(Object *p)
{
    if (p->state == 0) {
        p->state++;
        p->phase = 0;
        p->frame = 0;
        p->timer = 0;
        p->flags |= 16;
        p->sx = 1.5f;
        p->sy = 1.0f;
        p->sz = 1.0f;
        p->x = lobby_room_cursor_positions[net_lobby_room_cursor].x;
        p->y = lobby_room_cursor_positions[net_lobby_room_cursor].y;
        p->visible = 1;
        p->z = 3.0f;
    }
    if (p->phase == 0) {
        menu_sprite_idle_color_pulse(p);
        if (net_lobby_phase >= 4 && net_lobby_phase <= 6)
            p->visible = 1;
        else
            p->visible = 0;
        if (lobby_room_list_row != lobby_room_list_prev_row) {
            p->x = lobby_room_cursor_positions[net_lobby_room_cursor].x;
            p->y = lobby_room_cursor_positions[net_lobby_room_cursor].y;
        }
        if (lobby_room_list_locked != 0) {
            p->frame = 0;
            p->timer = 0;
            p->phase = 1;
        }
    } else if (p->phase == 1) {
        if (menu_tick_sprite_scale_pulse(p))
            p->phase = 2;
    } else if (lobby_room_list_locked == 0) {
        p->state = 0;
        p->phase = 0;
    }
}

void lobby_room_list_render_step(Object *p)
{
    char text[16];
    register signed char count;
    register unsigned char i;
    float y;
    p->visible = 0;
    if (p->state == 0)
        p->state++;
    if (net_lobby_room_count >= 10)
        count = 10;
    else
        count = net_lobby_room_count;
    for (i = 0; i < count; i++) {
        font_text_set_palette(7);
        font_text_queue_append_string(40.0f, y = 96.0f + 31.5f * (float)i, 638.0f,
                                      data_0c309e0c[lobby_room_list_scroll + i].name);
        runtime_sprintf(text, lobby_room_value_format,
                        data_0c309e0c[lobby_room_list_scroll + i].value);
        font_text_set_palette(11);
        font_text_queue_append_string(244.0f, y, 638.0f, text);
        font_text_set_palette(7);
        font_text_queue_append_string(292.0f, y, 638.0f, lobby_room_person_mark[0]);
        if (data_0c309e0c[lobby_room_list_scroll + i].active == 1) {
            font_text_set_palette(10);
            font_text_queue_append_string(330.0f, 96.0f + 31.5f * (float)i, 638.0f,
                                          lobby_room_status_marks[0]);
        } else {
            font_text_set_palette(8);
            font_text_queue_append_string(330.0f, 96.0f + 31.5f * (float)i, 638.0f,
                                          lobby_room_status_marks[1]);
        }
    }
}
