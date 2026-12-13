/* @unit 0c021eb4-0c021f28 @fill 00 */
extern int request_state;
extern struct {
    short pad[10];
    short value;
} request_settings[];
int menu_buttons_pressed(int a4);
int pad_confirm_pressed(void);
int pad_confirm_pressed_alt(void);
int menu_buttons_pressed(int);
int menu_adjust_value_with_sound(int, int, int);
int menu_cycle_selection_with_sound(int a4, int a5, int a6);
int pad_confirm_pressed(void)
{
    return (short)(menu_buttons_pressed(0x101));
}

int pad_cancel_pressed(void)
{
    return (short)(menu_buttons_pressed(0x40));
}

int pad_confirm_pressed_alt(void)
{
    return (short)(menu_buttons_pressed(0x101));
}

int pad_cancel_pressed_alt(void)
{
    return (short)(menu_buttons_pressed(0x40));
}

int menu_cycle_selection_with_sound(int a4, int a5, int a6)
{
    request_state = a5;
    menu_adjust_value_with_sound((int)&request_state, a6, 0);
    return request_state;
}
int request_settings_first_value(void)
{
    return request_settings[0].value;
}
