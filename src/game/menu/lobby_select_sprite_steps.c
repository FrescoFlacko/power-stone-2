/* @unit 0c02c324-0c02c5f8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    signed char pad0[20];
    signed char phase; /* 0x14 */
    signed char pad15[6];
    signed char timer; /* 0x1b */
    signed char pad1c[6];
    short count; /* 0x22 */
    signed char pad24[4];
    float x; /* 0x28 */
    float y; /* 0x2c */
    signed char pad30[16];
    float scale_x; /* 0x40 */
    float scale_y; /* 0x44 */
    signed char pad48[96];
    signed char visible; /* 0xa8 */
} Object;


extern void menu_spawn_diagonal_sprites(void);
extern char *menu_sprite_spawn_with_callback(int kind, void (*step)(Object *));
extern void play_time_overlay_spawn(void);
extern void menu_sprite_idle_color_pulse(Object *object);
extern short menu_buttons_pressed(int mask);
extern signed char menu_tick_sprite_scale_pulse(Object *object);
extern void lobby_character_select_sprite_tick(Object *p);
extern Vec3 lobby_cursor_positions[];
extern signed char net_lobby_room_cursor;
extern float lobby_panel_y;
extern signed char net_lobby_mode;
extern signed char net_lobby_phase;
extern signed char net_lobby_substep;
extern signed char menu_choice_panel_active;
extern short menu_message_log_open;
extern signed char lobby_panel_open;
extern short net_menu_countdown[];
extern signed char menu_dialog_open;

void lobby_sprite_phase_start(Object *p);
void lobby_cursor_sprite_step(Object *p);
void lobby_panel_slide_step(Object *p);

void lobby_select_sprites_spawn(void)
{
    menu_spawn_diagonal_sprites();
    menu_sprite_spawn_with_callback(17, lobby_sprite_phase_start);
    menu_sprite_spawn_with_callback(26, lobby_cursor_sprite_step);
    menu_sprite_spawn_with_callback(54, lobby_panel_slide_step);
    menu_sprite_spawn_with_callback(26, lobby_character_select_sprite_tick);
    play_time_overlay_spawn();
    lobby_panel_open = 0;
}

void lobby_sprite_phase_start(Object *p)
{
    switch (p->phase) {
    case 0:
        ++p->phase;
    }
}

void lobby_cursor_sprite_step(Object *p)
{
    signed char mode;

    switch (p->phase) {
    case 0:
        p->phase++;
        p->timer = 0;
        p->count = 0;
        p->scale_x = 1.0f;
        p->scale_y = 1.0f;
    case 1:
        menu_sprite_idle_color_pulse(p);
        p->x = lobby_cursor_positions[net_lobby_room_cursor].x;
        p->y = lobby_cursor_positions[net_lobby_room_cursor].y;
        if (net_lobby_substep || menu_message_log_open || !menu_buttons_pressed(0x101))
            return;
        if (((mode = net_lobby_mode) == 2 && net_lobby_phase == 6 && net_menu_countdown[0] == 20) ||
            (mode == 2 && net_lobby_phase == 8) ||
            (mode == 3 && net_lobby_phase == 0 && lobby_panel_open == 0)) {
            if (menu_choice_panel_active == 0 && menu_dialog_open == 0) {
                p->phase++;
                p->timer = 0;
                p->count = 0;
            }
        }
        break;
    case 2:
        if (menu_tick_sprite_scale_pulse(p) != 0) {
            p->phase++;
            p->scale_x = 1.0f;
            p->scale_y = 1.0f;
            p->timer = 0;
            p->count = 0;
        }
        break;
    case 3:
        if (((mode = net_lobby_mode) == 2 && net_lobby_phase == 6) || mode == 3) {
            p->phase = 0;
            p->visible = 1;
        }
        menu_sprite_idle_color_pulse(p);
        return;
    }
}

void lobby_panel_slide_step(Object *p)
{
    switch (p->phase) {
    case 0:
        p->visible = 0;
        ++p->phase;
        p->y = -180.0f;
    case 1:
        if (net_lobby_mode == 3) {
            p->visible = 1;
            ++p->phase;
        }
        break;
    case 2:
        p->y += 6.0f;
        if (!(p->y < 0.0f)) {
            p->y = 0.0f;
            lobby_panel_open = 1;
            ++p->phase;
        }
    case 3:
        if (net_lobby_mode == 2 && net_lobby_phase == 6) {
            p->phase = 4;
            lobby_panel_open = 0;
        }
        break;
    case 4:
        p->y -= 6.0f;
        if (!(p->y > -180.0f)) {
            p->y = -180.0f;
            lobby_panel_open = 0;
            p->phase = 0;
        }
        if (net_lobby_mode == 3) {
            p->visible = 1;
            p->phase = 2;
        }
    }
    lobby_panel_y = p->y;
}
