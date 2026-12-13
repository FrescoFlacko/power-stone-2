/* @unit 0c10491c-0c1055e8 @fill 00 -extra=a=400 */
#include "ps2_menu.h"

extern int menu_input_repeat_timers[2][4][9][2];
extern int menu_input_repeat_fired[2][4];
extern int menu_input_repeat_buttons[9];
extern MenuPad player_pad_inputs[4];

extern int menu_input_slot_is_active(int);
extern int ui_text_box_get_state(void);
extern int mode_menu_find_pad_pressed(int);
extern void audio_play_player_sound(int, int);

void menu_input_repeat_update(void)
{
    int i, j, k;

    for (i = 0; i < 4; i++) {
        menu_input_repeat_fired[0][i] = 0;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 9; j++) {
            if (player_pad_inputs[i].press0 & menu_input_repeat_buttons[j]) {
                menu_input_repeat_timers[0][i][j][0] = 0;
                menu_input_repeat_timers[0][i][j][1] = 0;
            }
            if (player_pad_inputs[i].rel0 & menu_input_repeat_buttons[j]) {
                menu_input_repeat_timers[0][i][j][0] = 0;
                menu_input_repeat_timers[0][i][j][1] = 0;
            }
            if (menu_input_slot_is_active(i) == 0) {
                menu_input_repeat_fired[0][i] = 0;
                menu_input_repeat_fired[1][i] = 0;
                for (k = 0; k < 9; k++) {
                    menu_input_repeat_timers[0][i][k][0] = 0;
                    menu_input_repeat_timers[0][i][k][1] = 0;
                    menu_input_repeat_timers[1][i][k][0] = 0;
                    menu_input_repeat_timers[1][i][k][1] = 0;
                }
            }
            if (player_pad_inputs[i].held0 & menu_input_repeat_buttons[j]) {
                if (menu_input_repeat_timers[0][i][j][0] < 20)
                    menu_input_repeat_timers[0][i][j][0]++;
            }
            if (menu_input_repeat_timers[0][i][j][0] == 20) {
                if (menu_input_repeat_timers[0][i][j][1] < 5)
                    menu_input_repeat_timers[0][i][j][1]++;
            }
            if (menu_input_repeat_timers[0][i][j][1] >= 5) {
                menu_input_repeat_fired[0][i] |= menu_input_repeat_buttons[j];
                menu_input_repeat_timers[0][i][j][1] = 0;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        menu_input_repeat_fired[1][i] = 0;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 9; j++) {
            if (player_pad_inputs[i].press1 & menu_input_repeat_buttons[j]) {
                menu_input_repeat_timers[1][i][j][0] = 0;
                menu_input_repeat_timers[1][i][j][1] = 0;
            }
            if (player_pad_inputs[i].rel1 & menu_input_repeat_buttons[j]) {
                menu_input_repeat_timers[1][i][j][0] = 0;
                menu_input_repeat_timers[1][i][j][1] = 0;
            }
            if (player_pad_inputs[i].held1 & menu_input_repeat_buttons[j]) {
                if (menu_input_repeat_timers[1][i][j][0] < 20)
                    menu_input_repeat_timers[1][i][j][0]++;
            }
            if (menu_input_repeat_timers[1][i][j][0] == 20) {
                if (menu_input_repeat_timers[1][i][j][1] < 5)
                    menu_input_repeat_timers[1][i][j][1]++;
            }
            if (menu_input_repeat_timers[1][i][j][1] >= 5) {
                menu_input_repeat_fired[1][i] |= menu_input_repeat_buttons[j];
                menu_input_repeat_timers[1][i][j][1] = 0;
            }
        }
    }
}

int menu_check_player_input_repeat(int mask, int player)
{
    if (player_pad_inputs[player].press0 & mask)
        return 1;
    if (menu_input_repeat_fired[0][player] & mask)
        return 1;
    return 0;
}

int menu_input_any_bank1_or_repeat(int mask)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (player_pad_inputs[i].press1 & mask)
            return 1;
    }
    for (i = 0; i < 4; i++) {
        if (menu_input_repeat_fired[1][i] & mask)
            return 1;
    }
    return 0;
}

int menu_input_any_bank0_or_repeat(int mask)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (player_pad_inputs[i].kind == 2) {
            if (mask & 8)
                mask |= 0x80;
            if (mask & 4)
                mask |= 2;
        }
        if (player_pad_inputs[i].press0 & mask)
            return 1;
    }
    for (i = 0; i < 4; i++) {
        if (player_pad_inputs[i].kind == 2) {
            if (mask & 8)
                mask |= 0x80;
            if (mask & 4)
                mask |= 2;
        }
        if (menu_input_repeat_fired[0][i] & mask)
            return 1;
    }
    return 0;
}

int menu_input_any_alt_press(int mask)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (player_pad_inputs[i].alt_press & mask)
            return 1;
    }
    return 0;
}

int menu_input_confirm_pressed(void)
{
    if (ui_text_box_get_state() < 0 && mode_menu_find_pad_pressed(0x101)) {
        audio_play_player_sound(0, 3);
        return 1;
    }
    return 0;
}

int menu_input_cancel_pressed(void)
{
    if (ui_text_box_get_state() < 0 && mode_menu_find_pad_pressed(0x40)) {
        audio_play_player_sound(0, 4);
        return 1;
    }
    return 0;
}

int menu_input_cancel_or_back_pressed(int a, int b)
{
    if (ui_text_box_get_state() < 0 && mode_menu_find_pad_pressed(0x40)) {
        if (a == b)
            audio_play_player_sound(0, 4);
        else
            audio_play_player_sound(0, 6);
        return 1;
    }
    return 0;
}

int menu_input_player_press0(signed char player, int mask)
{
    if (player_pad_inputs[player].press0 & mask)
        return 1;
    return 0;
}

int menu_input_any_press1(int mask)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (player_pad_inputs[i].press1 & mask)
            return 1;
    }
    return 0;
}

int menu_cursor_step_v_clamp_bank0(int value, int limit)
{
    if (menu_input_any_bank0_or_repeat(0x2000)) {
        value--;
        if (value < 0)
            value = 0;
        else
            audio_play_player_sound(0, 6);
    }
    if (menu_input_any_bank0_or_repeat(0x1000)) {
        value++;
        if (value > limit)
            value = limit;
        else
            audio_play_player_sound(0, 6);
    }
    return value;
}

int menu_cursor_step_v_clamp_bank1(int value, int limit)
{
    if (menu_input_any_bank1_or_repeat(0x2000)) {
        value--;
        if (value < 0)
            value = 0;
        else
            audio_play_player_sound(0, 6);
    }
    if (menu_input_any_bank1_or_repeat(0x1000)) {
        value++;
        if (value > limit)
            value = limit;
        else
            audio_play_player_sound(0, 6);
    }
    return value;
}

int menu_cursor_step_h_clamp_bank0(int value, int limit)
{
    if (menu_input_any_bank0_or_repeat(0x800)) {
        value--;
        if (value < 0)
            value = 0;
        else
            audio_play_player_sound(0, 5);
    }
    if (menu_input_any_bank0_or_repeat(0x400)) {
        value++;
        if (value > limit)
            value = limit;
        else
            audio_play_player_sound(0, 5);
    }
    return value;
}

int menu_cursor_step_h_wrap_bank0(int value, int limit)
{
    if (menu_input_any_bank0_or_repeat(0x800)) {
        value--;
        if (value < 0)
            value = limit;
        audio_play_player_sound(0, 5);
    }
    if (menu_input_any_bank0_or_repeat(0x400)) {
        value++;
        if (value > limit)
            value = 0;
        audio_play_player_sound(0, 5);
    }
    return value;
}

int menu_cursor_step_h_clamp_bank1(int value, int limit)
{
    if (menu_input_any_bank1_or_repeat(0x800)) {
        value--;
        if (value < 0)
            value = 0;
        else
            audio_play_player_sound(0, 5);
    }
    if (menu_input_any_bank1_or_repeat(0x400)) {
        value++;
        if (value > limit)
            value = limit;
        else
            audio_play_player_sound(0, 5);
    }
    return value;
}

int menu_cursor_step_h_wrap_bank1(int value, int limit)
{
    if (menu_input_any_bank1_or_repeat(0x800)) {
        value--;
        if (value < 0)
            value = limit;
        audio_play_player_sound(0, 5);
    }
    if (menu_input_any_bank1_or_repeat(0x400)) {
        value++;
        if (value > limit)
            value = 0;
        audio_play_player_sound(0, 5);
    }
    return value;
}

int menu_cursor_h_wrap_rev_bank0(int value, int limit)
{
    if (menu_input_any_bank0_or_repeat(0x400)) {
        value--;
        if (value < 0)
            value = limit;
        audio_play_player_sound(0, 5);
    }
    if (menu_input_any_bank0_or_repeat(0x800)) {
        value++;
        if (value > limit)
            value = 0;
        audio_play_player_sound(0, 5);
    }
    return value;
}

int menu_cursor_step_h_wrap_press1(int value, int limit)
{
    if (menu_input_any_press1(0x800)) {
        value--;
        if (value < 0)
            value = limit;
        audio_play_player_sound(0, 5);
    }
    if (menu_input_any_press1(0x400)) {
        value++;
        if (value > limit)
            value = 0;
        audio_play_player_sound(0, 5);
    }
    return value;
}

int menu_cursor_step_h_wrap_range(int value, int lo, int hi)
{
    if (menu_input_any_bank0_or_repeat(0x800)) {
        value--;
        if (value < lo)
            value = hi;
        audio_play_player_sound(0, 5);
    }
    if (menu_input_any_bank0_or_repeat(0x400)) {
        value++;
        if (value > hi)
            value = lo;
        audio_play_player_sound(0, 5);
    }
    return value;
}

int menu_cursor_step_h_clamp_range(int value, int lo, int hi)
{
    if (menu_input_any_bank0_or_repeat(0x800)) {
        if (value > lo) {
            value--;
            audio_play_player_sound(0, 5);
        }
    }
    if (menu_input_any_bank0_or_repeat(0x400)) {
        if (value < hi) {
            value++;
            audio_play_player_sound(0, 5);
        }
    }
    return value;
}

int menu_cursor_v_inv_clamp_range(int value, int lo, int hi)
{
    if (menu_input_any_bank0_or_repeat(0x1000)) {
        if (value > lo) {
            value--;
            audio_play_player_sound(0, 5);
        }
    }
    if (menu_input_any_bank0_or_repeat(0x2000)) {
        if (value < hi) {
            value++;
            audio_play_player_sound(0, 5);
        }
    }
    return value;
}

int menu_cursor_step_h_page10_range(int value, int lo, int hi)
{
    if (menu_input_any_bank0_or_repeat(0x800)) {
        if (value > lo) {
            value--;
            audio_play_player_sound(0, 5);
        }
    }
    if (menu_input_any_bank0_or_repeat(0x400)) {
        if (value < hi) {
            value++;
            audio_play_player_sound(0, 5);
        }
    }
    if (menu_input_any_bank0_or_repeat(8)) {
        if (value > lo) {
            value -= 10;
            audio_play_player_sound(0, 5);
            if (value < lo)
                value = lo;
        }
    }
    if (menu_input_any_bank0_or_repeat(4)) {
        if (value < hi) {
            value += 10;
            audio_play_player_sound(0, 5);
            if (value > hi)
                value = hi;
        }
    }
    return value;
}

int menu_cursor_step_v_page5_range(int value, int lo, int hi)
{
    if (menu_input_any_bank0_or_repeat(0x2000)) {
        if (value > lo) {
            value--;
            audio_play_player_sound(0, 5);
        }
    }
    if (menu_input_any_bank0_or_repeat(0x1000)) {
        if (value < hi) {
            value++;
            audio_play_player_sound(0, 5);
        }
    }
    if (menu_input_any_bank0_or_repeat(8)) {
        if (value > lo) {
            value -= 5;
            audio_play_player_sound(0, 5);
            if (value < lo)
                value = lo;
        }
    }
    if (menu_input_any_bank0_or_repeat(4)) {
        if (value < hi) {
            value += 5;
            audio_play_player_sound(0, 5);
            if (value > hi)
                value = hi;
        }
    }
    return value;
}

int menu_cursor_v_inv_page10_range(int value, int lo, int hi)
{
    if (menu_input_any_bank0_or_repeat(0x1000)) {
        if (value > lo) {
            value--;
            audio_play_player_sound(0, 5);
        }
    }
    if (menu_input_any_bank0_or_repeat(0x2000)) {
        if (value < hi) {
            value++;
            audio_play_player_sound(0, 5);
        }
    }
    if (menu_input_any_bank0_or_repeat(8)) {
        if (value > lo) {
            value -= 10;
            audio_play_player_sound(0, 5);
            if (value < lo)
                value = lo;
        }
    }
    if (menu_input_any_bank0_or_repeat(4)) {
        if (value < hi) {
            value += 10;
            audio_play_player_sound(0, 5);
            if (value > hi)
                value = hi;
        }
    }
    return value;
}

int menu_cursor_step_v_wrap_bank0(int value, int limit)
{
    if (menu_input_any_bank0_or_repeat(0x2000)) {
        value--;
        if (value < 0)
            value = limit;
        audio_play_player_sound(0, 6);
    }
    if (menu_input_any_bank0_or_repeat(0x1000)) {
        value++;
        if (value > limit)
            value = 0;
        audio_play_player_sound(0, 6);
    }
    return value;
}

int menu_cursor_step_v_wrap_bank1(int value, int limit)
{
    if (menu_input_any_bank1_or_repeat(0x2000)) {
        value--;
        if (value < 0)
            value = limit;
        audio_play_player_sound(0, 6);
    }
    if (menu_input_any_bank1_or_repeat(0x1000)) {
        value++;
        if (value > limit)
            value = 0;
        audio_play_player_sound(0, 6);
    }
    return value;
}

int menu_cursor_player_step_v_clamp(signed char player, int value, int limit)
{
    if (menu_input_player_press0(player, 0x2000)) {
        value--;
        if (value < 0)
            value = 0;
        else
            audio_play_player_sound(0, 6);
    }
    if (menu_input_player_press0(player, 0x1000)) {
        value++;
        if (value > limit)
            value = limit;
        else
            audio_play_player_sound(0, 6);
    }
    return value;
}

int menu_cursor_player_step_v_wrap(signed char player, int value, int limit)
{
    if (menu_input_player_press0(player, 0x2000)) {
        value--;
        if (value < 0)
            value = limit;
        audio_play_player_sound(0, 6);
    }
    if (menu_input_player_press0(player, 0x1000)) {
        value++;
        if (value > limit)
            value = 0;
        audio_play_player_sound(0, 6);
    }
    return value;
}

int menu_cursor_player_step_h_clamp(signed char player, int value, int limit)
{
    if (menu_input_player_press0(player, 0x800)) {
        value--;
        if (value < 0)
            value = 0;
        else
            audio_play_player_sound(0, 5);
    }
    if (menu_input_player_press0(player, 0x400)) {
        value++;
        if (value > limit)
            value = limit;
        else
            audio_play_player_sound(0, 5);
    }
    return value;
}

int menu_cursor_player_step_h_wrap(signed char player, int value, int limit)
{
    if (menu_input_player_press0(player, 0x800)) {
        value--;
        if (value < 0)
            value = limit;
        audio_play_player_sound(0, 5);
    }
    if (menu_input_player_press0(player, 0x400)) {
        value++;
        if (value > limit)
            value = 0;
        audio_play_player_sound(0, 5);
    }
    return value;
}

int menu_input_player_confirm_pressed(int player)
{
    if (menu_input_player_press0(player, 0x101)) {
        audio_play_player_sound(0, 3);
        return 1;
    }
    return 0;
}

int menu_input_player_cancel_pressed(int player)
{
    if (menu_input_player_press0(player, 0x40)) {
        audio_play_player_sound(0, 4);
        return 1;
    }
    return 0;
}
