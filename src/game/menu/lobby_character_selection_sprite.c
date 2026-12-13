/* @unit 0c02c5f8-0c02c7dc @fill 00 */
#include "ps2_types.h"
extern signed char lobby_panel_open;
#define lobby_panel_open (*(signed char(*)[1]) & lobby_panel_open) /* this unit's view */

typedef struct {
    float x;
    struct {
        float v;
    } y, yaw;
} Placement;
extern const Placement lobby_character_select_placements[];
extern signed char net_lobby_chat_cursor;
extern float lobby_panel_y;
typedef struct {
    char pad0[20];
    signed char step;
    char pad21[6];
    signed char mode;
    char pad28[6];
    short timer;
    char pad36[4];
    float x, y, z;
    char pad52[12];
    float yaw, scale;
    char pad72[96];
    signed char visible;
    char pad169[3];
    short flags;
} SelectionSprite;
#define B(a) (*(volatile signed char *)(a))
extern signed char net_lobby_mode;
extern signed char net_lobby_phase;
extern volatile signed char lobby_panel_open_flag;
extern void menu_sprite_idle_color_pulse(void *);
extern signed char menu_tick_sprite_scale_pulse(void *);

void lobby_character_select_sprite_tick(SelectionSprite *p)
{
    const float scale = 0.6f;
    const Placement *t = lobby_character_select_placements;
    signed char *index = &net_lobby_chat_cursor;
    switch (p->step) {
    case 0:
        p->visible = 0;
        p->step++;
        p->x = t[*index].x;
        p->y = t[*index].y.v;
        p->z = 3.0f;
        p->flags |= 16;
        p->yaw = t[*index].yaw.v;
        p->scale = scale;
        p->mode = 0;
        p->timer = 0;
        /* fall through */
    case 1:
        if ((u8)lobby_panel_open_flag == 1) {
            p->visible = 1;
            p->step++;
            p->x = t[*index].x;
            p->yaw = ((const Placement *)((const char *)t + (int)*index * (int)sizeof(Placement)))
                         ->yaw.v;
        }
        break;
    default:
        return;
    case 2:
        if (net_lobby_mode == 2 && net_lobby_phase == 6) {
            p->step++;
            p->mode = 0;
            p->timer = 0;
        } else {
            menu_sprite_idle_color_pulse(p);
            p->x = t[*index].x;
            p->yaw = t[*index].yaw.v;
            break;
        }
        break;
    case 3:
        if (menu_tick_sprite_scale_pulse(p) == 0)
            break;
        {
            if (lobby_panel_open[0] == 0) {
                p->step = 0;
            } else {
                p->visible = 1;
                p->x = t[*index].x;
                p->yaw = t[*index].yaw.v;
                p->scale = scale;
                p->mode = 0;
                p->timer = 0;
                p->step = 2;
            }
        }
    }
    p->y = t[*index].y.v;
    p->y += lobby_panel_y;
}
