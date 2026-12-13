/* @unit 0c02c184-0c02c25c @fill 00 */
#include "ps2_lobby.h"
#include "ps2_types.h"
typedef struct {
    char pad0[20];
    signed char state;
    char pad15[6];
    signed char frame;
    char pad1c[6];
    short timer;
    char pad24[4];
    float x, y, z;
    char pad34[12];
    float sx, sy;
    char pad48[96];
    signed char visible;
} Object;
extern signed char net_lobby_room_page, net_lobby_room_cursor, net_lobby_phase;
extern signed char lobby_room_list_page, lobby_room_list_prev_page, lobby_room_list_locked;
extern NetLobbyRoomView data_0c309e0c[];
extern float lobby_room_page_marker_x[];
void menu_sprite_idle_color_pulse(Object *);
void lobby_room_marker_sprite_step(Object *p)
{
    if (p->state == 0) {
        p->state++;
        p->frame = 0;
        p->timer = 0;
        p->sx = 1.0f;
        p->sy = 1.0f;
        p->x = lobby_room_page_marker_x[net_lobby_room_page];
        p->y = 50.0f;
    }
    if (data_0c309e0c[net_lobby_room_cursor].active && net_lobby_phase == 4)
        p->visible = 1;
    else
        p->visible = 0;
    menu_sprite_idle_color_pulse(p);
    if (lobby_room_list_page != lobby_room_list_prev_page)
        p->x = lobby_room_page_marker_x[net_lobby_room_page];
    if (lobby_room_list_locked != 0) {
        p->frame = 0;
        p->timer = 0;
        p->sx = 1.0f;
        p->sy = 1.0f;
    }
}
