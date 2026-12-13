/* @unit 0c02c25c-0c02c324 @fill 00 */
#include "ps2_lobby.h"
#include "ps2_math.h"
typedef struct Actor {
    char pad0[20];
    signed char phase;
    char pad21[6];
    signed char flag;
    short timer;
    char pad30[4];
    short angle;
    char pad36[4];
    Vec3 position;
    Vec3 rotation;
    float sx, sy, sz;
    char pad4c[92];
    signed char visible;
} Actor;
extern signed char net_lobby_room_page_max;
extern float lobby_room_page_marker_x[];
extern signed char net_lobby_room_cursor;
extern NetLobbyRoomView data_0c309e0c[];
extern signed char net_lobby_phase;
extern signed char lobby_room_list_locked;
extern void menu_sprite_idle_color_pulse(Actor *);

void menu_tick_timed_actor(Actor *actor)
{
    if (actor->timer <= net_lobby_room_page_max) {
        if (!actor->phase) {
            actor->phase++;
            actor->flag = 0;
            actor->angle = 0;
            actor->sx = 1.0f;
            actor->sy = 1.0f;
            actor->position.x = lobby_room_page_marker_x[actor->timer];
            actor->position.y = 25.0f;
            actor->visible = 1;
        }
        if (data_0c309e0c[net_lobby_room_cursor].active && net_lobby_phase == 4)
            actor->visible = 1;
        else
            actor->visible = 0;
        menu_sprite_idle_color_pulse(actor);
        if (lobby_room_list_locked) {
            actor->flag = 0;
            actor->angle = 0;
            actor->sx = 1.0f;
            actor->sy = 1.0f;
        }
    } else {
        actor->visible = 0;
    }
}
