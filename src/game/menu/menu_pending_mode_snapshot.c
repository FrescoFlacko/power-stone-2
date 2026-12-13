/* @unit 0c021f28-0c022050 @fill 00 -extra=a=400 */
extern int menu_buttons_pressed(int mask);
extern int screen_fade_out_active(void);
extern void menu_spawn_choice_panel_marker(void);

extern int net_match_phase;
extern signed char net_lobby_menu_ready;
extern signed char text_entry_session_active;
extern signed char net_lobby_challenge_accept;
extern signed char menu_choice_panel_active;
extern short menu_choice_panel_result;
extern signed char net_lobby_state;
extern signed char net_lobby_mode;
extern signed char net_lobby_phase;
extern signed char net_lobby_step;
extern signed char net_lobby_substep;
extern signed char net_lobby_saved_state;
extern signed char net_lobby_saved_mode;
extern signed char net_lobby_saved_phase;
extern signed char net_lobby_saved_step;

/* Gate a pending menu request, then snapshot the four mode bytes. */
int menu_apply_pending_mode(void)
{
    short *pending;
    signed char gate;
    register int result;

    pending = &menu_choice_panel_result;
    if (!(net_match_phase || !net_lobby_menu_ready || text_entry_session_active ||
          !net_lobby_challenge_accept || screen_fade_out_active() || menu_choice_panel_active ||
          *pending || !(short)menu_buttons_pressed(0x200)))
        menu_spawn_choice_panel_marker();
    gate = menu_choice_panel_active;
    result = gate;
    if (!gate && menu_choice_panel_result) {
        if (*pending == 3) {
            result = 1;
            net_lobby_saved_state = net_lobby_state;
            net_lobby_saved_mode = net_lobby_mode;
            net_lobby_saved_phase = net_lobby_phase;
            net_lobby_saved_step = net_lobby_step;
            net_lobby_mode = 9;
            net_lobby_phase = 0;
            net_lobby_step = 0;
            net_lobby_substep = 0;
        }
        if (*pending == 1) {
            result = 1;
            net_lobby_saved_state = net_lobby_state;
            net_lobby_saved_mode = net_lobby_mode;
            net_lobby_saved_phase = net_lobby_phase;
            net_lobby_saved_step = net_lobby_step;
            net_lobby_mode = 9;
            net_lobby_phase = 1;
            net_lobby_step = 0;
            net_lobby_substep = 0;
        }
    }
    return result;
}
