/* @unit 0c01a2a0-0c01a3a4 @fill 00 */
typedef struct {
    char pad0[20];
    signed char state;
    char pad15[2];
    signed char action;
    char pad18[4];
    short timer;
    char pad1e[34];
    float sx, sy, sz;
    char pad4c[96];
    unsigned short flags;
} Object;
extern signed char net_lobby_confirm_active, net_lobby_confirm_choice, net_remote_entry_kind,
    net_lobby_confirm_timed_out;
short menu_buttons_pressed(int);
float math_cos_angle16(int);
void menu_sprite_release(Object *);
void net_result_banner_sprite_tick(Object *p)
{
    switch (p->state) {
    case 0:
        if (menu_buttons_pressed(0x101) && net_lobby_confirm_active) {
            if (!net_lobby_confirm_choice && net_remote_entry_kind != 3) {
                ++p->state;
                p->action = 1;
                return;
            }
        } else if (!net_lobby_confirm_timed_out)
            return;
        ++p->state;
        p->action = 0;
        p->timer = 16;
        break;
    case 1:
        if (p->action)
            break;
        if (--p->timer)
            break;
        ++p->state;
        p->flags |= 16;
        p->sz = 1.0f;
        p->sy = 1.0f;
        p->sx = 1.0f;
        p->timer = 8;
    case 2:
        --p->timer;
        p->sx = -math_cos_angle16(p->timer << 11) + 1.0f;
        if (p->timer)
            break;
        ++p->state;
    default:
        menu_sprite_release(p);
        break;
    }
}
