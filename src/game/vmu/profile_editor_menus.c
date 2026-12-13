/* @unit 0c011ce8-0c013b9c @fill 00 -extra=a=400 */
typedef struct {
    unsigned char step[3];
    unsigned char kind;
    signed char f4, result, pad6, col, row, pad9, page, edit;
    char pad12[10];
    short timer;
    signed char f24, prompt, choice;
    unsigned char confirm;
    signed char answer;
} Menu;
typedef struct {
    Menu *owner;
    char pad4;
    signed char col, row;
    unsigned char page;
    unsigned char edit;
} SpriteLink;
typedef struct Sprite Sprite;
struct Sprite {
    char pad0[20];
    signed char phase;
    char pad21[6];
    signed char pulse;
    char pad28[6];
    short tick;
    char pad36[4];
    float x, y, z;
    char pad52[12];
    float sx, sy, sz;
    char pad76[92];
    signed char enabled;
    char pad169[3];
    short flags;
    char pad174[6];
    float red, green, blue;
    char pad192[860];
    SpriteLink link;
};
typedef struct {
    char text[31];
    signed char last, terminator;
} SaveText;

extern float profile_editor_grid_positions[][2][2];
extern float profile_editor_button_cursor_x[];
extern float backup_editor_row_cursor_y[];
extern unsigned char keyboard_last_key;
extern int profile_editor_number;
extern int backup_editor_number;
extern char profile_editor_line_buffer[];
extern const char profile_editor_number_format[], profile_editor_number2_format[],
    profile_editor_number8_format[], profile_editor_yen_text[];
extern const char profile_editor_wish_yes_text[], profile_editor_wish_no_text[];
extern signed char profile_editor_text_prepared;
extern char profile_editor_name_text[];
extern char profile_editor_telephone_text[];
extern char profile_editor_mail_address_text[];
extern char data_0c30ae76[];
extern char profile_editor_address_text[];
extern char data_0c30af7a[];
extern char profile_editor_monthly_limit_text[];
extern signed char profile_editor_wish_flag;
extern char net_profile_name[];
extern char net_profile_telephone[];
extern char net_profile_mail_address[];
extern int net_money_monthly_limit;
extern signed char data_0c309ac6[];
extern signed char data_0c30a3f0;
extern unsigned char data_0c309b86[64];
#define data_0c309b86 ((char *)data_0c309b86) /* this unit's view */
extern signed char net_profile_wish_flag;
extern char net_profile_postal_address[], profile_editor_postal_code_text[];
extern SaveText data_0c30aeb6;

extern signed char menu_tick_sprite_scale_pulse(void *);
extern Sprite *menu_sprite_spawn_with_callback(int, void (*)(Sprite *));
extern void menu_sprite_release(void *);
extern void menu_spawn_diagonal_sprites(void);
extern int menu_adjust_keyboard_value(void *, int, int);
extern short menu_buttons_pressed(int);
extern void audio_play_player_sound(int, int);
extern void screen_fade_in_start(int, int, int);
extern void screen_fade_out_start(int, int, int);
extern void text_entry_session_open(int, int, void *, int, int);
extern int text_entry_session_tick(void);
extern int menu_dialog_open_message(int);
extern void menu_dialog_open_with_cursor(int, void *);
extern void menu_dialog_request_close(unsigned char);
extern int menu_adjust_value_with_sound(unsigned char *, unsigned char, unsigned char);
extern void font_text_set_palette(int);
extern void font_text_queue_append_string(float, float, float, const char *);
extern float math_pow(float, float);
extern float math_sin_angle16(int);
extern void *memset(void *, int, unsigned int);
extern char *strcpy(char *, const char *);
extern int strlen(const char *);
extern int runtime_sprintf(char *, const char *, ...);
extern void menu_actor_sync_index_visibility(Sprite *);
extern void menu_actor_tick_other_rows(Sprite *);
extern void menu_actor_tick_row_four(Sprite *);
void profile_editor_grid_cursor_tick(Sprite *);
void profile_editor_button_cursor_tick(Sprite *);
void backup_editor_row_cursor_tick(Sprite *);
void backup_editor_confirm_cursor_tick(Sprite *);
void profile_editor_prompt_window_tick(Sprite *);
void profile_editor_prompt_choice_tick(Sprite *);
void menu_sprite_idle_color_pulse(Sprite *);
void profile_editor_draw_fields(signed char);
int text_parse_decimal_number(const char *);
void save_metadata_text_prepare(void);
void save_metadata_text_commit(void);
int profile_editor_required_fields_set(void);
void text_copy_bounded_multibyte(char *, const char *, int);

void profile_editor_grid_cursor_tick(Sprite *o)
{
    SpriteLink *link = &o->link;
    Menu *m = link->owner;

    switch (o->phase) {
    case 0:
        o->phase++;
        link->col = m->col;
        link->row = m->row;
        o->x = profile_editor_grid_positions[link->row][link->col][0];
        o->y = profile_editor_grid_positions[link->row][link->col][1];
    }
    if (m->page == link->page) {
        if (m->row == 4)
            o->enabled = 0;
        else
            o->enabled = 1;
        if (o->enabled != 1)
            return;
        if (link->col != m->col) {
            link->col = m->col;
            o->x = profile_editor_grid_positions[link->row][link->col][0];
            o->y = profile_editor_grid_positions[link->row][link->col][1];
        }
        if (link->row != m->row) {
            link->row = m->row;
            if (link->row != 4) {
                o->x = profile_editor_grid_positions[link->row][link->col][0];
                o->y = profile_editor_grid_positions[link->row][link->col][1];
            }
        }
        if (m->edit == 1) {
            if (m->edit != link->edit) {
                link->edit = m->edit;
                o->pulse = 0;
                o->tick = 0;
            }
            if (menu_tick_sprite_scale_pulse(o)) {
                m->edit = 2;
                link->edit = 0;
                o->pulse = 0;
                o->sx = 1.0f;
                o->sy = 1.0f;
            }
        } else if (m->edit == 0) {
            menu_sprite_idle_color_pulse(o);
        }
    } else {
        o->enabled = 0;
    }
}

void profile_editor_button_cursor_tick(Sprite *o)
{
    SpriteLink *link = &o->link;
    Menu *m = link->owner;

    switch (o->phase) {
    case 0:
        o->phase++;
        link->col = m->col;
        link->row = m->row;
        o->x = profile_editor_button_cursor_x[link->col];
        o->y = -190.0f;
        if (link->row != 4)
            o->enabled = 0;
    }
    if (m->page == link->page) {
        if (m->row == 4)
            o->enabled = 1;
        else
            o->enabled = 0;
        if (o->enabled != 1)
            return;
        if (link->col != m->col) {
            link->col = m->col;
            o->x = profile_editor_button_cursor_x[link->col];
        }
        if (m->edit == 1) {
            if (m->edit != link->edit) {
                link->edit = m->edit;
                o->pulse = 0;
                o->tick = 0;
            }
            if (menu_tick_sprite_scale_pulse(o)) {
                m->edit = 2;
                link->edit = 0;
                o->pulse = 0;
                o->tick = 0;
                o->sx = 1.0f;
                o->sy = 1.0f;
            }
        } else if (m->edit == 0) {
            menu_sprite_idle_color_pulse(o);
        }
    } else {
        o->enabled = 0;
    }
}

void backup_editor_row_cursor_tick(Sprite *o)
{
    SpriteLink *link = &o->link;
    Menu *m = link->owner;

    switch (o->phase) {
    case 0:
        o->phase++;
        link->row = m->row;
        o->x = -120.0f;
        o->y = backup_editor_row_cursor_y[link->row];
        link->edit = 0;
    }
    if (m->page == link->page) {
        if (m->row == 3)
            o->enabled = 0;
        else
            o->enabled = 1;
        if (o->enabled != 1)
            return;
        if (link->row != m->row) {
            link->row = m->row;
            if (link->row != 3)
                o->y = backup_editor_row_cursor_y[link->row];
        }
        if (m->edit == 1) {
            if (m->edit != link->edit) {
                link->edit = m->edit;
                o->pulse = 0;
                o->tick = 0;
            }
            if (menu_tick_sprite_scale_pulse(o)) {
                m->edit = 2;
                link->edit = 0;
                o->pulse = 0;
                o->sx = 1.0f;
                o->sy = 1.0f;
            }
        } else if (m->edit == 0) {
            menu_sprite_idle_color_pulse(o);
        }
    } else {
        o->enabled = 0;
    }
}

void backup_editor_confirm_cursor_tick(Sprite *o)
{
    SpriteLink *link = &o->link;
    Menu *m = link->owner;

    switch (o->phase) {
    case 0:
        o->phase++;
        link->row = m->row;
        o->x = 140.0f;
        o->y = -190.0f;
        link->edit = 0;
        if (link->row != 3)
            o->enabled = 0;
    }
    if (m->page == link->page && m->row == 3) {
        o->enabled = 1;
        if (m->edit == 1) {
            if (m->edit != link->edit) {
                link->edit = m->edit;
                o->pulse = 0;
                o->tick = 0;
            }
            if (menu_tick_sprite_scale_pulse(o)) {
                m->edit = 2;
                link->edit = 0;
                o->pulse = 0;
                o->sx = 1.0f;
                o->sy = 1.0f;
            }
        } else if (m->edit == 0) {
            menu_sprite_idle_color_pulse(o);
        }
        return;
    }
    o->enabled = 0;
}

void profile_editor_prompt_window_tick(Sprite *o)
{
    SpriteLink *link = &o->link;
    Menu *m = link->owner;
    Sprite *child;

    switch (o->phase) {
    case 0:
        o->sx = 0.1f;
        o->sy = 0.1f;
        o->sz = 1.0f;
        o->flags |= 16;
        o->phase++;
    case 1:
        o->sx += 0.1f;
        o->sy += 0.1f;
        if (!(1.0f > o->sx)) {
            o->phase++;
            m->prompt = 2;
            child = menu_sprite_spawn_with_callback(21, profile_editor_prompt_choice_tick);
            link = &child->link;
            link->owner = m;
        }
        break;
    case 2:
        if (m->prompt == 4)
            o->phase++;
        break;
    case 3:
        o->sx -= 0.1f;
        o->sy -= 0.1f;
        if (!(o->sx > 0.1f)) {
            menu_sprite_release(o);
            m->prompt = 5;
        }
        break;
    }
}

void profile_editor_prompt_choice_tick(Sprite *o)
{
    SpriteLink *link = &o->link;
    Menu *m = link->owner;

    switch (o->phase) {
    case 0:
        o->phase++;
        o->x = 150.0f;
        o->z = 3.0f;
        o->flags |= 16;
        {
            float s = 0.7f;
            o->sx = s;
        }
        o->sy = 1.0f;
    case 1:
        o->y = !m->choice ? -60.0f : -130.0f;
        if (m->prompt == 3) {
            o->pulse = 0;
            o->tick = 0;
            o->phase++;
        } else if (m->prompt == -1) {
            o->phase = 3;
        } else {
            menu_sprite_idle_color_pulse(o);
        }
        break;
    case 2:
        if (menu_tick_sprite_scale_pulse(o))
            o->phase++;
        break;
    case 3:
        menu_sprite_release(o);
        m->prompt = 4;
        break;
    }
}

int profile_editor_menu_update(Menu *m)
{
    Sprite *s;
    Menu *state = m;
    SpriteLink *link;
    SpriteLink *link1;
    int r;

    switch (state->step[0]) {
    case 0:
        save_metadata_text_prepare();
        menu_spawn_diagonal_sprites();
        s = menu_sprite_spawn_with_callback(14, menu_actor_sync_index_visibility);
        link = &s->link;
        link->owner = state;
        link->page = 0;
        s = menu_sprite_spawn_with_callback(20, menu_actor_tick_other_rows);
        link1 = &s->link;
        link1->owner = state;
        link1->page = 0;
        s = menu_sprite_spawn_with_callback(21, menu_actor_tick_row_four);
        link = &s->link;
        link->owner = state;
        link->page = 0;
        s = menu_sprite_spawn_with_callback(15, menu_actor_sync_index_visibility);
        link = &s->link;
        link->owner = state;
        link->page = 1;
        s = menu_sprite_spawn_with_callback(20, profile_editor_grid_cursor_tick);
        link = &s->link;
        link->owner = state;
        link->page = 1;
        s = menu_sprite_spawn_with_callback(21, profile_editor_button_cursor_tick);
        link = &s->link;
        link->owner = state;
        link->page = 1;
        state->prompt = 0;
        state->result = 0;
        state->col = 0;
        state->row = 0;
        state->f4 = 0;
        state->page = 0;
        state->edit = 0;
        state->step[0]++;
        screen_fade_in_start(0xff000000, 0, 20);
        state->timer = 20;
        goto done;
    case 1:
        if (--state->timer < 0)
            state->step[0]++;
        goto draw0;
    case 4:
        if (--state->timer < 0)
            state->step[0]++;
        goto draw1;
    case 2:
        switch (state->edit) {
        case 0:
            menu_adjust_keyboard_value(&state->row, 4, 0);
            if (menu_buttons_pressed(0x101) || keyboard_last_key == 40) {
                state->edit = 1;
                audio_play_player_sound(0, 3);
            }
            break;
        case 2:
            switch (state->row) {
            case 0:
                state->edit = 0;
                state->step[2] = state->step[0];
                state->kind = 0;
                state->step[0] = 40;
                text_entry_session_open(0, 0, &profile_editor_name_text, 16, 3);
                text_entry_session_tick();
                goto check_title_buttons;
            case 1:
                state->edit = 0;
                state->step[2] = state->step[0];
                state->kind = 1;
                state->step[0] = 40;
                text_entry_session_open(0, 0, &profile_editor_telephone_text, 11, 4);
                text_entry_session_tick();
                break;
            case 2:
                state->edit = 0;
                state->step[2] = state->step[0];
                state->kind = 2;
                state->step[0] = 40;
                text_entry_session_open(0, 0, &profile_editor_mail_address_text, 127, 1);
                text_entry_session_tick();
                goto check_title_buttons;
            case 3:
                state->edit = 0;
                state->step[2] = state->step[0];
                state->kind = 9;
                state->step[0] = 40;
                profile_editor_number = 0;
                profile_editor_number =
                    text_parse_decimal_number(profile_editor_monthly_limit_text);
                memset(profile_editor_monthly_limit_text, 0, 10);
                runtime_sprintf(profile_editor_monthly_limit_text, profile_editor_number_format,
                                profile_editor_number);
                text_entry_session_open(0, 0, &profile_editor_monthly_limit_text, 8, 4);
                text_entry_session_tick();
                break;
            case 4:
                if (profile_editor_required_fields_set() == 1) {
                    state->step[0] = 3;
                    state->timer = 15;
                    screen_fade_out_start(0xff000000, 0, 15);
                } else {
                    state->step[0] = 50;
                    state->timer = 180;
                    menu_dialog_open_message(1);
                }
            }
            break;
        }
    check_title_buttons:
        if (menu_buttons_pressed(64)) {
            audio_play_player_sound(0, 4);
            state->step[0] = 99;
            state->timer = 20;
            screen_fade_out_start(0xff000000, 0, 20);
        }
        goto draw0;
    case 3:
        if (--state->timer < 0) {
            state->col = 0;
            state->row = 0;
            state->page = 1;
            state->edit = 0;
            state->step[0]++;
            screen_fade_in_start(0xff000000, 0, 15);
            state->timer = 15;
        }
        goto draw0;
    case 5:
        switch (state->edit) {
        case 0:
            menu_adjust_keyboard_value(&state->col, 1, 1);
            menu_adjust_keyboard_value(&state->row, 4, 0);
            if (menu_buttons_pressed(0x101) || keyboard_last_key == 40) {
                audio_play_player_sound(0, 3);
                state->edit = 1;
            }
            break;
        case 2:
            switch (state->row * 2 + state->col) {
            case 0:
                state->edit = 0;
                state->step[2] = state->step[0];
                state->kind = 3;
                state->step[0] = 40;
                text_entry_session_open(0, 0, &data_0c30ae76, 62, 0);
                text_entry_session_tick();
                break;
            case 1:
                state->edit = 0;
                state->step[2] = state->step[0];
                state->kind = 4;
                state->step[0] = 40;
                profile_editor_number = 0;
                profile_editor_number = text_parse_decimal_number(data_0c30af7a);
                memset(data_0c30af7a, 0, 4);
                runtime_sprintf(data_0c30af7a, profile_editor_number_format, profile_editor_number);
                text_entry_session_open(0, 0, &data_0c30af7a, 2, 4);
                text_entry_session_tick();
                break;
            case 2:
            case 3:
                state->edit = 0;
                state->step[2] = state->step[0];
                state->kind = 5;
                state->step[0] = 40;
                text_entry_session_open(0, 0, &profile_editor_postal_code_text, 8, 4);
                text_entry_session_tick();
                break;
            case 4:
            case 5:
                state->edit = 0;
                state->step[2] = state->step[0];
                state->kind = 7;
                state->step[0] = 40;
                text_entry_session_open(0, 0, &profile_editor_address_text, 110, 0);
                text_entry_session_tick();
                break;
            case 6:
                state->edit = 0;
                state->step[2] = state->step[0];
                state->kind = 8;
                state->step[0] = 40;
                text_entry_session_open(0, 0, &data_0c30aeb6, 32, 0);
                text_entry_session_tick();
                break;
            case 7:
                state->edit = 0;
                state->prompt = 1;
                state->step[2] = state->step[0];
                state->step[1] = 0;
                state->choice = 0;
                state->step[0] = 20;
                break;
            case 8:
                state->step[0] = 7;
                state->timer = 15;
                screen_fade_out_start(0xff000000, 0, 15);
                break;
            case 9:
                state->step[0] = 60;
                state->confirm = 0;
                state->timer = 600;
                menu_dialog_open_with_cursor(47, &state->confirm);
            }
            break;
        }
        if (menu_buttons_pressed(64)) {
            audio_play_player_sound(0, 4);
            state->step[0] = 7;
            state->timer = 15;
            screen_fade_out_start(0xff000000, 0, 15);
        }
        goto draw1;
    case 60:
        if (--state->timer <= 0 || menu_buttons_pressed(64) ||
            (menu_buttons_pressed(0x101) && state->confirm == 1)) {
            state->step[0] = 5;
            state->col = 0;
            state->row = 0;
            state->edit = 0;
            menu_dialog_request_close(47);
            audio_play_player_sound(0, 4);
            goto confirmed;
        }
        if (menu_buttons_pressed(0x101)) {
            state->timer = 20;
            screen_fade_out_start(0xff000000, 0, 20);
            state->step[0] = 61;
            menu_dialog_request_close(47);
            audio_play_player_sound(0, 3);
        confirmed:
            profile_editor_draw_fields(1);
            goto done;
        } else
            menu_adjust_value_with_sound(&state->confirm, 1, 2);
        goto draw1;
    case 61:
        if (--state->timer < 0) {
            state->page = 2;
            state->result = 1;
            state->step[0] = 0;
            save_metadata_text_commit();
        }
        goto draw1;
    case 7:
        if (--state->timer < 0) {
            state->col = 0;
            state->row = 0;
            state->page = 0;
            state->edit = 0;
            state->step[0]++;
            screen_fade_in_start(0xff000000, 0, 15);
            state->timer = 15;
        }
        goto draw1;
    case 8:
        if (--state->timer < 0)
            state->step[0] = 2;
        goto draw0;
    case 20:
        switch (state->step[1]) {
        case 0:
            s = menu_sprite_spawn_with_callback(22, profile_editor_prompt_window_tick);
            link = &s->link;
            link->owner = state;
            state->step[1]++;
            if (!profile_editor_wish_flag)
                state->choice = 0;
            else
                state->choice = 1;
            break;
        case 1:
            if (state->prompt == 2)
                state->step[1]++;
            break;
        case 2:
            menu_adjust_keyboard_value(&state->choice, 1, 2);
            if (menu_buttons_pressed(0x101) || keyboard_last_key == 40) {
                state->step[1]++;
                state->prompt = 3;
                state->answer = state->prompt;
                audio_play_player_sound(0, 3);
                goto accepted;
            }
            if (menu_buttons_pressed(64) || keyboard_last_key == 41) {
                state->step[1]++;
                state->prompt = -1;
                state->answer = state->prompt;
                audio_play_player_sound(0, 4);
                goto draw1;
            } else
                break;
        case 3:
            if (state->prompt >= 5) {
                state->step[0] = state->step[2];
                state->step[1] = 0;
                if (state->answer != -1) {
                    if (!state->choice)
                        profile_editor_wish_flag = 0;
                    else
                        profile_editor_wish_flag = 1;
                }
            }
            break;
        }
        goto draw1;
    case 40:
        r = text_entry_session_tick();
        if (r == 1) {
            switch (state->kind) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                profile_editor_number = 0;
                profile_editor_number = text_parse_decimal_number(data_0c30af7a);
                memset(data_0c30af7a, 0, 4);
                runtime_sprintf(data_0c30af7a, profile_editor_number2_format,
                                profile_editor_number);
                break;
            case 5:
            case 6:
            case 7:
            case 8:
                break;
            case 9:
                profile_editor_number = 0;
                profile_editor_number =
                    text_parse_decimal_number(profile_editor_monthly_limit_text);
                memset(profile_editor_monthly_limit_text, 0, 10);
                runtime_sprintf(profile_editor_monthly_limit_text, profile_editor_number8_format,
                                profile_editor_number);
                break;
            }
            state->step[0] = state->step[2];
        } else if (r == -1) {
            state->step[0] = state->step[2];
        }
        if (state->step[2] != 2)
            goto draw1;
        goto draw0;
    accepted:
        goto confirmed;
    case 50:
        if (--state->timer <= 0 || menu_buttons_pressed(0x141) || keyboard_last_key == 40)
            goto close_notice;
        switch (keyboard_last_key) {
        case 41:
        close_notice:
            state->step[0] = 51;
            state->f24 = 1;
            menu_dialog_request_close(1);
            break;
        default:
            break;
        }
        goto draw0;
    case 51:
        state->step[0] = 2;
        state->row = 0;
        state->edit = 0;
        goto draw0;
    case 99:
        if (--state->timer < 0) {
            state->step[0]++;
            state->page = 2;
            state->result = 2;
            goto done;
        }
        if (state->page)
            goto draw1;
        goto draw0;
    default:
        goto done;
    }
draw0:
    profile_editor_draw_fields(0);
    goto done;
draw1:
    profile_editor_draw_fields(1);
done:
    return state->result;
}

void menu_sprite_idle_color_pulse(Sprite *o)
{
    switch (o->pulse) {
    case 0:
        o->flags |= 0x200;
        o->blue = 0.5f;
        o->green = 0.5f;
        o->red = 0.5f;
        o->tick = 0;
        o->pulse++;
    }
    o->tick++;
    o->red = o->green = o->blue = 0.5f + 0.5f * math_sin_angle16(o->tick << 8 << 2 << 1);
}

int backup_editor_menu_update(Menu *m)
{
    Sprite *s;
    SpriteLink *link;
    int r;
    int sound;

    switch (m->step[0]) {
    case 0:
        save_metadata_text_prepare();
        menu_spawn_diagonal_sprites();
        s = menu_sprite_spawn_with_callback(17, menu_actor_sync_index_visibility);
        link = &s->link;
        link->owner = m;
        link->page = 0;
        s = menu_sprite_spawn_with_callback(20, backup_editor_row_cursor_tick);
        link = &s->link;
        link->owner = m;
        link->page = 0;
        s = menu_sprite_spawn_with_callback(21, backup_editor_confirm_cursor_tick);
        link = &s->link;
        link->owner = m;
        link->page = 0;
        s = menu_sprite_spawn_with_callback(18, menu_actor_sync_index_visibility);
        link = &s->link;
        link->owner = m;
        link->page = 1;
        s = menu_sprite_spawn_with_callback(20, profile_editor_grid_cursor_tick);
        link = &s->link;
        link->owner = m;
        link->page = 1;
        s = menu_sprite_spawn_with_callback(21, profile_editor_button_cursor_tick);
        link = &s->link;
        link->owner = m;
        link->page = 1;
        m->prompt = 0;
        m->result = 0;
        m->col = 0;
        m->row = 0;
        m->f4 = 0;
        m->page = 0;
        m->edit = 0;
        m->step[0]++;
        screen_fade_in_start(0xff000000, 0, 20);
        m->timer = 20;
        goto done;
    case 1:
        if (--m->timer < 0)
            m->step[0]++;
        goto draw0;
    case 4:
        if (--m->timer < 0) {
            ++m->step[0];
            goto draw1;
        }
        goto draw1;
    case 2:
        menu_adjust_keyboard_value(&m->row, 3, 0);
        switch (m->edit) {
        case 0:
            if (menu_buttons_pressed(0x101) || keyboard_last_key == 40) {
                audio_play_player_sound(0, 3);
                m->edit = 1;
            }
            break;
        case 2:
            switch (m->row) {
            case 0:
                m->edit = 0;
                m->step[2] = m->step[0];
                m->kind = 1;
                m->step[0] = 40;
                text_entry_session_open(0, 0, &profile_editor_telephone_text, 11, 4);
                goto first_opened;
            case 1:
                m->edit = 0;
                m->step[2] = m->step[0];
                m->kind = 2;
                m->step[0] = 40;
                text_entry_session_open(0, 0, &profile_editor_mail_address_text, 127, 1);
                goto tick_field;
            case 2:
                m->edit = 0;
                m->step[2] = m->step[0];
                m->kind = 9;
                m->step[0] = 40;
                backup_editor_number = 0;
                backup_editor_number = text_parse_decimal_number(profile_editor_monthly_limit_text);
                memset(profile_editor_monthly_limit_text, 0, 10);
                runtime_sprintf(profile_editor_monthly_limit_text, profile_editor_number_format,
                                backup_editor_number);
                text_entry_session_open(0, 0, &profile_editor_monthly_limit_text, 8, 4);
            tick_field:
                text_entry_session_tick();
                break;
            case 3:
                if (profile_editor_required_fields_set() == 1) {
                    m->step[0] = 3;
                    m->timer = 15;
                    screen_fade_out_start(0xff000000, 0, 15);
                } else {
                    m->step[0] = 50;
                    m->timer = 180;
                    menu_dialog_open_message(1);
                }
                break;
            }
            break;
        }
        if (!menu_buttons_pressed(64))
            goto draw0;
        audio_play_player_sound(0, 4);
        m->step[0] = 99;
        m->timer = 20;
        screen_fade_out_start(0xff000000, 0, 20);
        goto draw0;
    first_opened:
        goto tick_field;
    case 3:
        if (--m->timer < 0) {
            m->col = 0;
            m->row = 0;
            m->page = 1;
            m->edit = 0;
            m->step[0]++;
            screen_fade_in_start(0xff000000, 0, 15);
            m->timer = 15;
        }
        goto draw0;
    case 5:
        switch (m->edit) {
        case 0:
            menu_adjust_keyboard_value(&m->col, 1, 1);
            menu_adjust_keyboard_value(&m->row, 4, 0);
            if (menu_buttons_pressed(0x101) || keyboard_last_key == 40) {
                audio_play_player_sound(0, 3);
                m->edit = 1;
            }
            break;
        case 2:
            switch (m->row * 2 + m->col) {
            case 0:
                m->edit = 0;
                m->step[2] = m->step[0];
                m->kind = 3;
                m->step[0] = 40;
                text_entry_session_open(0, 0, &data_0c30ae76, 62, 0);
                goto tick_detail;
            case 1:
                m->edit = 0;
                m->step[2] = m->step[0];
                m->kind = 4;
                m->step[0] = 40;
                backup_editor_number = 0;
                backup_editor_number = text_parse_decimal_number(data_0c30af7a);
                memset(data_0c30af7a, 0, 4);
                runtime_sprintf(data_0c30af7a, profile_editor_number_format, backup_editor_number);
                text_entry_session_open(0, 0, &data_0c30af7a, 2, 4);
                text_entry_session_tick();
                break;
            case 2:
            case 3:
                m->edit = 0;
                m->step[2] = m->step[0];
                m->kind = 5;
                m->step[0] = 40;
                text_entry_session_open(0, 0, &profile_editor_postal_code_text, 8, 4);
                goto tick_detail;
            case 4:
            case 5:
                m->edit = 0;
                m->step[2] = m->step[0];
                m->kind = 7;
                m->step[0] = 40;
                text_entry_session_open(0, 0, &profile_editor_address_text, 110, 0);
                text_entry_session_tick();
                break;
            case 6:
                m->edit = 0;
                m->step[2] = m->step[0];
                m->kind = 8;
                m->step[0] = 40;
                text_entry_session_open(0, 0, &data_0c30aeb6, 32, 0);
            tick_detail:
                text_entry_session_tick();
                break;
            case 7:
                m->edit = 0;
                m->prompt = 1;
                m->step[2] = m->step[0];
                m->step[1] = 0;
                m->choice = 0;
                m->step[0] = 20;
                break;
            case 8:
                m->step[0] = 7;
                m->timer = 15;
                screen_fade_out_start(0xff000000, 0, 15);
                break;
            case 9:
                m->step[0] = 60;
                m->confirm = 0;
                m->timer = 600;
                menu_dialog_open_with_cursor(47, &m->confirm);
                break;
            }
            break;
        }
        if (!menu_buttons_pressed(64))
            goto draw1;
        audio_play_player_sound(0, 4);
        m->step[0] = 7;
        m->timer = 15;
        screen_fade_out_start(0xff000000, 0, 15);
        goto draw1;
    case 60:
        if (--m->timer <= 0 || menu_buttons_pressed(64) ||
            (menu_buttons_pressed(0x101) && m->confirm == 1)) {
            m->step[0] = 5;
            m->col = 0;
            m->row = 0;
            m->edit = 0;
            menu_dialog_request_close(47);
            sound = 4;
        } else if (menu_buttons_pressed(0x101)) {
            m->timer = 20;
            screen_fade_out_start(0xff000000, 0, 20);
            m->step[0] = 61;
            menu_dialog_request_close(47);
            sound = 3;
        } else
            goto adjust;
        audio_play_player_sound(0, sound);
        goto draw1;
    adjust:
        menu_adjust_value_with_sound(&m->confirm, 1, 2);
        goto draw1;
    case 61:
        if (--m->timer < 0) {
            m->page = 2;
            m->result = 1;
            m->step[0] = 0;
            save_metadata_text_commit();
        }
        goto draw1;
    case 7:
        if (--m->timer < 0) {
            m->col = 0;
            m->row = 0;
            m->page = 0;
            m->edit = 0;
            m->step[0]++;
            screen_fade_in_start(0xff000000, 0, 15);
            m->timer = 15;
        }
        goto draw1;
    case 8:
        if (--m->timer < 0)
            m->step[0] = 2;
        goto draw0;
    case 20:
        switch (m->step[1]) {
        case 0:
            s = menu_sprite_spawn_with_callback(22, profile_editor_prompt_window_tick);
            link = &s->link;
            link->owner = m;
            m->step[1]++;
            if (!profile_editor_wish_flag)
                m->choice = 0;
            else
                m->choice = 1;
            break;
        case 1:
            if (m->prompt == 2)
                m->step[1]++;
            break;
        case 2:
            menu_adjust_keyboard_value(&m->choice, 1, 2);
            if (menu_buttons_pressed(0x101) || keyboard_last_key == 40) {
                m->step[1]++;
                m->prompt = 3;
                m->answer = m->prompt;
                audio_play_player_sound(0, 3);
            } else if (menu_buttons_pressed(64) || keyboard_last_key == 41) {
                m->step[1]++;
                m->prompt = -1;
                m->answer = m->prompt;
                audio_play_player_sound(0, 3);
            }
            break;
        case 3:
            if (m->prompt >= 5) {
                m->step[0] = m->step[2];
                m->step[1] = 0;
                if (m->answer != -1) {
                    if (!m->choice)
                        profile_editor_wish_flag = 0;
                    else
                        profile_editor_wish_flag = 1;
                }
            }
            break;
        }
        goto draw1;
    case 40:
        r = text_entry_session_tick();
        if (r == 1) {
            switch (m->kind) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                backup_editor_number = 0;
                backup_editor_number = text_parse_decimal_number(data_0c30af7a);
                memset(data_0c30af7a, 0, 4);
                runtime_sprintf(data_0c30af7a, profile_editor_number2_format, backup_editor_number);
                break;
            case 5:
            case 6:
            case 7:
            case 8:
                break;
            case 9:
                backup_editor_number = 0;
                backup_editor_number = text_parse_decimal_number(profile_editor_monthly_limit_text);
                memset(profile_editor_monthly_limit_text, 0, 10);
                runtime_sprintf(profile_editor_monthly_limit_text, profile_editor_number8_format,
                                backup_editor_number);
                break;
            }
            m->step[0] = m->step[2];
        } else if (r == -1) {
            m->step[0] = m->step[2];
        }
        if (m->step[2] != 2)
            goto draw1;
        goto draw0;
    case 50:
        if (--m->timer <= 0 || menu_buttons_pressed(0x141) || keyboard_last_key == 40) {
            m->step[0] = 51;
            m->f24 = 1;
            menu_dialog_request_close(1);
        } else {
            switch (keyboard_last_key) {
            case 41:
                m->step[0] = 51;
                m->f24 = 1;
                menu_dialog_request_close(1);
                break;
            default:
                break;
            }
        }
        goto draw0;
    case 51:
        m->step[0] = 2;
        m->row = 0;
        m->edit = 0;
        goto draw0;
    case 99:
        if (--m->timer < 0) {
            m->step[0]++;
            m->page = 2;
            m->result = 2;
            goto done;
        }
        if (m->page)
            goto draw1;
        goto draw0;
    default:
        goto done;
    }
draw0:
    profile_editor_draw_fields(0);
    goto done;
draw1:
    profile_editor_draw_fields(1);
done:
    return m->result;
}

void profile_editor_draw_fields(signed char page)
{
    char *text;
    float x, y;

    font_text_set_palette(0);
    if (page == 0) {
        x = 164.0f;
        font_text_queue_append_string(x, 124.0f, 638.0f, profile_editor_name_text);
        font_text_queue_append_string(x, 204.0f, 638.0f, profile_editor_telephone_text);
        y = 284.0f;
        if (strlen(profile_editor_mail_address_text) >= 26) {
            text_copy_bounded_multibyte(profile_editor_line_buffer,
                                        profile_editor_mail_address_text, 26);
            text = profile_editor_line_buffer;
        } else {
            text = profile_editor_mail_address_text;
        }
        font_text_queue_append_string(x, y, 638.0f, text);
        font_text_queue_append_string(248.0f, 364.0f, 638.0f, profile_editor_monthly_limit_text);
        font_text_queue_append_string(350.0f, 364.0f, 638.0f, profile_editor_yen_text);
    } else {
        y = 123.0f;
        if (strlen((x = 52.0f, data_0c30ae76)) >= 24) {
            text_copy_bounded_multibyte(profile_editor_line_buffer, data_0c30ae76, 24);
            text = profile_editor_line_buffer;
        } else {
            text = data_0c30ae76;
        }
        font_text_queue_append_string(x, y, 638.0f, text);
        font_text_queue_append_string(406.0f, y, 638.0f, data_0c30af7a);
        font_text_queue_append_string(76.0f, 203.0f, 638.0f, profile_editor_postal_code_text);
        y = 283.0f;
        if (strlen(profile_editor_address_text) >= 45) {
            text_copy_bounded_multibyte(profile_editor_line_buffer, profile_editor_address_text,
                                        45);
            text = profile_editor_line_buffer;
        } else {
            text = profile_editor_address_text;
        }
        font_text_queue_append_string(x, y, 638.0f, text);
        if (strlen((y = 363.0f, data_0c30aeb6.text)) >= 16) {
            text_copy_bounded_multibyte(profile_editor_line_buffer, data_0c30aeb6.text, 16);
            text = profile_editor_line_buffer;
        } else {
            text = data_0c30aeb6.text;
        }
        font_text_queue_append_string(x, y, 638.0f, text);
        if (!profile_editor_wish_flag)
            font_text_queue_append_string(292.0f, y, 638.0f, profile_editor_wish_yes_text);
        else
            font_text_queue_append_string(292.0f, y, 638.0f, profile_editor_wish_no_text);
    }
}

int text_parse_decimal_number(const char *text)
{
    const char *s;
    const char *p;
    /*
     * SHCMDL Release08 adds 65535 to the weights of these five live locals.
     * With the recovered references their unqualified weights are 4, 5, 20,
     * 7 and 6. Since priority subtracts the mean interfering weight, none of
     * those unqualified nodes can exceed priority 20 on this graph. With the
     * bias the priorities are 43689, 41704, 39337, 41706 and 41705, yielding
     * the ROM's R14, R11, R10, R13 and R12 respectively. Without it digit
     * takes R14 ahead of length.
     */
    register int length;
    register int i;
    register int digit;
    register int place;
    register int value;
    length = strlen(s = text);
    p = s + length - 1;
    for (i = 0, value = 0, place = 0; i < length; ++i) {
        digit = *p--;
        if (digit & 128)
            goto fail;
        if (digit == ',')
            continue;
        if (digit == ' ')
            digit = '0';
        else {
            if (digit < '0')
                goto fail;
            if (digit > '9')
                goto fail;
        }
        digit -= '0';
        if (place)
            digit *= (int)math_pow(10.0f, (float)place);
        value = value + digit;
        ++place;
    }
    return value;
fail:
    return -1;
}

void save_metadata_text_prepare(void)
{
    SaveText *description;
    char *prefix;
    int i;
    if (profile_editor_text_prepared)
        return;
    memset(profile_editor_name_text, 0, 18);
    memset(profile_editor_telephone_text, 0, 128);
    memset(profile_editor_mail_address_text, 0, 128);
    memset(data_0c30ae76, 0, 64);
    memset(description = &data_0c30aeb6, 0, 64);
    memset(prefix = profile_editor_postal_code_text, 0, 10);
    memset(profile_editor_address_text, 0, 112);
    memset(data_0c30af7a, 0, 4);
    memset(profile_editor_monthly_limit_text, 0, 10);
    {
        const signed char clear = 0;
        profile_editor_wish_flag = clear;
        strcpy(profile_editor_name_text, net_profile_name);
        strcpy(profile_editor_telephone_text, net_profile_telephone);
        strcpy(profile_editor_mail_address_text, net_profile_mail_address);
        runtime_sprintf(profile_editor_monthly_limit_text, profile_editor_number8_format,
                        net_money_monthly_limit);
        strcpy(data_0c30ae76, data_0c309ac6);
        runtime_sprintf(data_0c30af7a, profile_editor_number2_format, (int)data_0c30a3f0);
        for (i = 0; i < 7; i++) {
            if (net_profile_postal_address[i] != ' ') {
                prefix[i] = net_profile_postal_address[i];
            } else {
                break;
            }
        }
        prefix[i] = clear;
        strcpy(profile_editor_address_text, net_profile_postal_address + 10);
        strcpy(description->text, data_0c309b86);
        description->terminator = clear;
        if (description->last & 128)
            description->last = clear;
        profile_editor_wish_flag = net_profile_wish_flag;
        profile_editor_text_prepared = 1;
    }
}

void save_metadata_text_commit(void)
{
    int i, count;

    memset(net_profile_name, 0, 18);
    memset(net_profile_telephone, 0, 128);
    memset(net_profile_mail_address, 0, 128);
    memset(data_0c309ac6, 0, 64);
    memset(net_profile_postal_address, 0, 128);
    memset(data_0c309b86, 0, 64);
    net_profile_wish_flag = 0;
    net_money_monthly_limit = 0;
    data_0c30a3f0 = 0;
    strcpy(net_profile_name, profile_editor_name_text);
    strcpy(net_profile_telephone, profile_editor_telephone_text);
    strcpy(net_profile_mail_address, profile_editor_mail_address_text);
    net_money_monthly_limit = text_parse_decimal_number(profile_editor_monthly_limit_text);
    strcpy(data_0c309ac6, data_0c30ae76);
    data_0c30a3f0 = text_parse_decimal_number(data_0c30af7a);
    for (count = 0, i = 0; i < 8; ++i) {
        if (profile_editor_postal_code_text[i] >= '0' &&
            profile_editor_postal_code_text[i] <= '9') {
            net_profile_postal_address[count] = profile_editor_postal_code_text[i];
            count++;
            if (count >= 7)
                break;
        }
    }
    do {
        net_profile_postal_address[count++] = ' ';
    } while (count < 10);
    strcpy(net_profile_postal_address + 10, profile_editor_address_text);
    strcpy(data_0c309b86, data_0c30aeb6.text);
    net_profile_wish_flag = profile_editor_wish_flag;
}

int profile_editor_required_fields_set(void)
{
    if (profile_editor_name_text[0] != 0 && profile_editor_telephone_text[0] != 0 &&
        profile_editor_mail_address_text[0] != 0)
        return 1;
    return 0;
}

int text_is_single_byte_code(int code)
{
    if ((((unsigned char)code) >= 0x80) && (0x9f >= ((unsigned char)code)))
        return 0;
    if ((((unsigned char)code) >= 0xe0) && (0xff >= ((unsigned char)code)))
        return 0;
    return 1;
}

void text_copy_bounded_multibyte(char *dst, const char *src, int limit)
{
    int i = 0;
    do {
        if (text_is_single_byte_code(*src) == 0) {
            if ((i + 1) >= limit)
                break;
            dst[i++] = *(src++);
        }
        if ((dst[i] = *src++, ++i) >= limit)
            break;
    } while (1);
    dst[i] = 0;
}
