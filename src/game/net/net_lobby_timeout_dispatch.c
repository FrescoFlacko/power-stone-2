/* @unit 0c02aca0-0c02ae40 @fill 00 */
#include "ps2_text.h"
#include "ps2_menu.h"
extern signed char net_lobby_saved_state;
extern signed char net_lobby_saved_mode;
extern signed char net_lobby_saved_phase;
extern signed char net_lobby_saved_step;
extern signed char net_lobby_state;
extern signed char net_lobby_mode;
extern signed char net_lobby_phase;
extern signed char net_lobby_step;
extern signed char net_lobby_substep;
extern short net_lobby_server_close;
extern short net_lobby_keepalive_count;
extern MenuPad player_pad_inputs[];
extern signed char net_lobby_disconnect_reason;
extern short net_lobby_timeout_frames;
extern int net_lobby_idle_timeout;
extern KeyboardState DAT_0c30ef9c;
extern void (*const net_lobby_timeout_mode_handlers[])(void);
extern void menu_dialog_open_message(int);
void net_lobby_timeout_mode_tick(void)
{
    if (!net_lobby_server_close) {
        if (net_lobby_mode && !net_lobby_disconnect_reason) {
            if (player_pad_inputs[0].held0 || DAT_0c30ef9c.code)
                net_lobby_idle_timeout = 54000;
            if (--net_lobby_idle_timeout < 0 &&
                (net_lobby_mode < 10 || (unsigned int)net_lobby_mode == 13U)) {
                net_lobby_saved_state = net_lobby_state;
                net_lobby_saved_mode = net_lobby_mode;
                net_lobby_saved_phase = net_lobby_phase;
                net_lobby_saved_step = net_lobby_step;
                net_lobby_mode = 9;
                net_lobby_phase = 0;
                net_lobby_step = 0;
                net_lobby_substep = 3;
                net_lobby_disconnect_reason = 1;
            }
        }
        if (!net_lobby_disconnect_reason) {
            if (--net_lobby_timeout_frames < 0) {
                if (net_lobby_keepalive_count <= 0) {
                    net_lobby_saved_state = net_lobby_state;
                    net_lobby_saved_mode = net_lobby_mode;
                    net_lobby_saved_phase = net_lobby_phase;
                    net_lobby_saved_step = net_lobby_step;
                    net_lobby_mode = 9;
                    net_lobby_phase = 0;
                    net_lobby_step = 0;
                    net_lobby_substep = 3;
                    net_lobby_timeout_frames = 0;
                    net_lobby_disconnect_reason = 2;
                } else {
                    net_lobby_timeout_frames = 7200;
                    net_lobby_keepalive_count = 0;
                    if (0U)
                        net_lobby_step = 4;
                }
            }
        }
    } else if (net_lobby_server_close >= 0) {
        net_lobby_saved_state = net_lobby_state;
        net_lobby_saved_mode = net_lobby_mode;
        net_lobby_saved_phase = net_lobby_phase;
        net_lobby_saved_step = net_lobby_step;
        net_lobby_mode = 9;
        net_lobby_phase = 0;
        net_lobby_step = 0;
        net_lobby_substep = 3;
        net_lobby_disconnect_reason = 2;
        net_lobby_server_close = -1;
    }
    net_lobby_timeout_mode_handlers[net_lobby_mode]();
}
void net_lobby_emit_choice_event(signed char choice)
{
    switch (choice) {
    case 0:
        break;
    case 1:
        menu_dialog_open_message(42);
        break;
    default:
        menu_dialog_open_message(17);
        break;
    }
}
