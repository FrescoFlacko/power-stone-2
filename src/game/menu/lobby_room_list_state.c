/* @unit 0c02bad0-0c02bd48 @fill 00 -extra=a=400 */
extern signed char net_lobby_connection_state, lobby_room_list_previous_lock,
    lobby_room_list_last_row, lobby_room_list_pending_row;
extern signed char lobby_room_list_transfer_a, lobby_room_list_transfer_b, menu_dialog_open;
extern void (*const lobby_room_list_state_handlers[])(void);
#define LOBBY_CONNECTION_STATE net_lobby_connection_state
#define LOBBY_PREVIOUS_LOCK lobby_room_list_previous_lock
#define LOBBY_LAST_ROW lobby_room_list_last_row
#define LOBBY_PENDING_ROW lobby_room_list_pending_row
#define LOBBY_TRANSFER_A lobby_room_list_transfer_a
#define LOBBY_TRANSFER_B lobby_room_list_transfer_b
#define LOBBY_LOCKED menu_dialog_open
extern unsigned char lobby_room_list_state, lobby_room_list_substep;
extern signed char data_0c30ef16;
extern signed char data_0c30ef17;
extern short lobby_room_list_delay;
extern signed char lobby_room_list_page, lobby_room_list_row, lobby_room_list_prev_page,
    lobby_room_list_prev_row;
extern signed char lobby_room_list_locked, lobby_room_list_scroll;
extern signed char net_lobby_room_cursor, net_lobby_room_page, menu_choice_panel_active,
    net_lobby_phase;
void game_reset_flags_and_state(void);
void menu_spawn_diagonal_sprites(void);
typedef struct LobbySprite {
    char prefix[28];
    short row;
} LobbySprite;
typedef void (*SpriteUpdate)(void *);
LobbySprite *menu_sprite_spawn_with_callback(short, SpriteUpdate);
void lobby_sprite_advance_once(void *);
void lobby_room_list_render_step(void *);
void lobby_highlight_sprite_step(void *);
void lobby_room_cursor_sprite_step(void *);
void lobby_room_marker_sprite_step(void *);
extern char menu_tick_timed_actor;
void play_time_overlay_spawn(void);
void screen_fade_in_start(unsigned, int, int);

void lobby_room_list_init(void)
{
    lobby_room_list_state = 0;
    lobby_room_list_substep = 0;
    data_0c30ef16 = 0;
    data_0c30ef17 = 0;
    game_reset_flags_and_state();
}

void lobby_room_list_dispatch(void)
{
    lobby_room_list_state_handlers[lobby_room_list_state]();
}

void lobby_room_list_setup_step(void)
{
    LobbySprite *task;
    switch (lobby_room_list_substep) {
    case 0:
        menu_spawn_diagonal_sprites();
        menu_sprite_spawn_with_callback(16, lobby_sprite_advance_once);
        menu_sprite_spawn_with_callback(0, lobby_room_list_render_step);
        play_time_overlay_spawn();
        lobby_room_list_substep++;
        lobby_room_list_page = lobby_room_list_prev_page = net_lobby_room_page;
        lobby_room_list_row = lobby_room_list_prev_row = LOBBY_PENDING_ROW = net_lobby_room_cursor;
        lobby_room_list_scroll = lobby_room_list_locked = LOBBY_PREVIOUS_LOCK = 0;
        LOBBY_LAST_ROW = 9;
        screen_fade_in_start(0xff000000, 0, 20);
        lobby_room_list_delay = 20;
    case 1:
        if (--lobby_room_list_delay > 0)
            break;
        menu_sprite_spawn_with_callback(26, lobby_highlight_sprite_step);
        menu_sprite_spawn_with_callback(27, lobby_room_cursor_sprite_step);
        menu_sprite_spawn_with_callback(61, lobby_room_marker_sprite_step);
        task = menu_sprite_spawn_with_callback(60, (SpriteUpdate)&menu_tick_timed_actor);
        task->row = 0;
        task = menu_sprite_spawn_with_callback(60, (SpriteUpdate)&menu_tick_timed_actor);
        task->row = 1;
        task = menu_sprite_spawn_with_callback(60, (SpriteUpdate)&menu_tick_timed_actor);
        task->row = 2;
        task = menu_sprite_spawn_with_callback(60, (SpriteUpdate)&menu_tick_timed_actor);
        task->row = 3;
        task = menu_sprite_spawn_with_callback(60, (SpriteUpdate)&menu_tick_timed_actor);
        task->row = 4;
        lobby_room_list_state++;
        lobby_room_list_substep = 0;
        break;
    }
}

void lobby_room_list_tick(void)
{
    LOBBY_PREVIOUS_LOCK = lobby_room_list_locked;
    switch (lobby_room_list_substep) {
    case 0:
        lobby_room_list_prev_page = lobby_room_list_page;
        lobby_room_list_prev_row = lobby_room_list_row;
        lobby_room_list_page = net_lobby_room_page;
        lobby_room_list_row = net_lobby_room_cursor;
        if (lobby_room_list_row != lobby_room_list_prev_row) {
            if (lobby_room_list_row < lobby_room_list_prev_row) {
                if (lobby_room_list_row < lobby_room_list_scroll) {
                    lobby_room_list_scroll = lobby_room_list_row;
                    LOBBY_LAST_ROW--;
                }
            } else if (lobby_room_list_row > LOBBY_LAST_ROW) {
                LOBBY_LAST_ROW = lobby_room_list_row;
                lobby_room_list_scroll++;
            }
        }
        if (menu_choice_panel_active == 0 && LOBBY_LOCKED == 0) {
            if (net_lobby_phase > 4) {
                switch (LOBBY_CONNECTION_STATE) {
                case 1:
                    LOBBY_TRANSFER_A = 1;
                    lobby_room_list_substep = 1;
                    break;
                case 2:
                    LOBBY_TRANSFER_B = 1;
                    lobby_room_list_substep = 1;
                    break;
                default:
                    lobby_room_list_substep = 16;
                    break;
                }
            }
        }
        break;
    case 1:
        if (!LOBBY_CONNECTION_STATE) {
            lobby_room_list_substep = 0;
            LOBBY_TRANSFER_B = 0;
            LOBBY_TRANSFER_A = 0;
        }
        break;
    case 16:
        lobby_room_list_locked = 1;
        if (net_lobby_phase == 4) {
            lobby_room_list_substep = 0;
            lobby_room_list_locked = 0;
        }
        break;
    }
}
