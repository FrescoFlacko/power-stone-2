/* @unit 0c011974-0c011ad0 @fill 00 */
#include "ps2_types.h"
#include "ps2_net.h"
typedef struct {
    char p0[3];
    unsigned char state;
} Menu;
extern int debug_lobby_scene_bank, debug_lobby_room_index;
extern signed char net_lobby_phase, net_lobby_step, net_lobby_room_cursor;
extern signed char net_lobby_room_page_max, net_lobby_room_count;
extern NetLobbyRoom net_lobby_rooms[];
extern unsigned char debug_lobby_room_kinds[];
extern short debug_lobby_room_values[];
extern char *debug_lobby_room_names[];
extern const char debug_lobby_state_format[], debug_lobby_phase_format[], debug_lobby_step_format[],
    debug_lobby_cursor_format[];
void debug_text_set_cursor(int, int);
int debug_text_printf(const char *, ...);
void resource_scene_bank_dispatch(int);
void lobby_room_list_init(void);
void lobby_room_list_dispatch(void);
char *strcpy(char *, const char *);
void debug_lobby_room_list_tick(Menu *object)
{
    Menu *p = object;
    debug_text_set_cursor(3, 9);
    debug_text_printf(debug_lobby_state_format, p->state);
    debug_text_set_cursor(3, 10);
    debug_text_printf(debug_lobby_phase_format, net_lobby_phase);
    debug_text_set_cursor(3, 11);
    debug_text_printf(debug_lobby_step_format, net_lobby_step);
    debug_text_set_cursor(3, 12);
    debug_text_printf(debug_lobby_cursor_format, net_lobby_room_cursor);
    switch (p->state) {
    case 0:
        debug_lobby_scene_bank = 32;
        resource_scene_bank_dispatch(32);
        p->state++;
        net_lobby_phase = 0;
        lobby_room_list_init();
        lobby_room_list_dispatch();
        net_lobby_room_page_max = 2;
        net_lobby_room_count = 6;
        for (debug_lobby_room_index = 0; debug_lobby_room_index < net_lobby_room_count + 1;
             debug_lobby_room_index++) {
            net_lobby_rooms[debug_lobby_room_index].status =
                debug_lobby_room_kinds[debug_lobby_room_index];
            net_lobby_rooms[debug_lobby_room_index].value =
                debug_lobby_room_values[debug_lobby_room_index];
            strcpy(net_lobby_rooms[debug_lobby_room_index].name,
                   debug_lobby_room_names[debug_lobby_room_index]);
        }
        break;
    case 1:
        break;
    }
}
