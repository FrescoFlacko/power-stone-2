/* @unit 0c018e44-0c01a024 @fill 00 -extra=a=400 */
#include "ps2_math.h"

typedef struct MenuSprite {
    signed char tag, player, kind, variant;
    int callback;
    char pad8[8];
    void *owner;
    signed char phase, subphase, state, mode;
    signed char option1, option2, option3;
    signed char pulse_phase;
    short frame, timer, counter, pulse_timer;
    char pad24[4];
    Vec3 position;
    int rotation_x, rotation_y, rotation_z;
    Vec3 scale, velocity, acceleration;
    char pad64[68];
    signed char visible, priority;
    char padAA[2];
    unsigned short flags;
    char padAE[2];
    float opacity;
    Vec3 color;
} MenuSprite;

typedef struct {
    unsigned short palette;
    char pad2[2];
    float x, y;
    const char *text;
    short last;
    char pad12[2];
} MenuTextLine;

typedef struct {
    unsigned int flags;
    char pad4[4];
    char name[356];
    char alt_name[32];
} MenuProfile;

typedef struct {
    unsigned char phase, step;
    char pad2[2];
    signed char timer;
    char pad5[3];
    unsigned char command, acks, choice;
} MenuConfirm;

extern MenuSprite *menu_sprite_spawn_with_callback(int id, void (*callback)(MenuSprite *));
extern void menu_sprite_release(MenuSprite *object);
extern short menu_buttons_pressed(int mask);
extern signed char menu_tick_sprite_scale_pulse(MenuSprite *object);
extern void menu_sprite_idle_color_pulse(MenuSprite *object);
extern void menu_spawn_diagonal_sprites(void);
extern int menu_adjust_value_with_sound(unsigned char *value, unsigned char limit,
                                        unsigned char mode);
extern void audio_play_player_sound(int bank, int sound);
extern void screen_fade_in_start(int, int, int);
extern void screen_fade_out_start(unsigned int, unsigned int, int);
extern float math_sin_angle16(int angle);
extern float math_cos_angle16(int angle);
extern void font_text_set_palette(int palette);
extern void font_text_queue_append_string(float x, float y, float z, const char *text);
extern void font_ascii_to_sjis_string(const char *source, char *destination);
extern unsigned int strlen(const char *);
extern char *strcpy(char *, const char *);

extern void menu_choice_panel_tick(MenuSprite *p);
extern void menu_choice_marker_tick(MenuSprite *p);

extern signed char menu_choice_panel_active;
extern short menu_choice_panel_result;
extern signed char menu_dialog_close_request;
extern signed char menu_dialog_open;
extern signed char net_boot_profile_owner;
extern int data_0c5426ec;
extern char *network_user_record;
#define network_user_record ((MenuProfile *)network_user_record) /* this unit's view */
extern char net_profile_code[], network_link_host_suffix[], net_entered_peer_id[], net_peer_id[],
    net_peer_name[];
extern MenuTextLine *menu_dialog_text_lines[];
extern const float menu_dialog_vertical_cursor_y[], menu_dialog_horizontal_cursor_x[],
    menu_confirm_cursor_y_mode4[], menu_confirm_cursor_y_mode5[];
extern const char menu_dialog_ellipsis[], menu_dialog_san_suffix[], menu_dialog_none_text[],
    menu_dialog_a1_label[], menu_dialog_a2_label[];
extern const char menu_dialog_b1_label[], menu_dialog_b2_label[];

void menu_dialog_window_tick(MenuSprite *p);
void menu_dialog_vertical_cursor_tick(MenuSprite *p);
void menu_dialog_horizontal_frame_tick(MenuSprite *p);
void menu_dialog_horizontal_cursor_tick(MenuSprite *p);
void menu_confirm_sprite_tick(MenuSprite *p);

void menu_spawn_choice_panel_marker(void)
{
    MenuSprite *panel;
    MenuSprite *marker;

    menu_choice_panel_active = -1;
    menu_choice_panel_result = 0;
    panel = menu_sprite_spawn_with_callback(11, menu_choice_panel_tick);
    marker = menu_sprite_spawn_with_callback(27, menu_choice_marker_tick);
    marker->owner = panel;
}

void menu_dialog_open_message(signed char id)
{
    MenuSprite *o;

    menu_dialog_close_request = -1;
    menu_dialog_open = 1;
    o = menu_sprite_spawn_with_callback(8, menu_dialog_window_tick);
    o->variant = id;
}

void menu_dialog_open_with_cursor(unsigned char id, unsigned char *cursor)
{
    MenuSprite *o;

    menu_dialog_close_request = -1;
    menu_dialog_open = 1;
    o = menu_sprite_spawn_with_callback(8, menu_dialog_window_tick);
    o->variant = id;
    switch (id) {
    case 28:
    case 33:
    case 59:
    case 32:
    case 61:
    case 63:
    case 78:
        o = menu_sprite_spawn_with_callback(26, menu_dialog_vertical_cursor_tick);
        break;
    default:
        o = menu_sprite_spawn_with_callback(21, menu_dialog_vertical_cursor_tick);
        break;
    }
    o->variant = id;
    o->owner = cursor;
}

void menu_dialog_open_horizontal_prompt(unsigned char *cursor)
{
    MenuSprite *o;

    menu_dialog_close_request = -1;
    menu_dialog_open = 1;
    o = menu_sprite_spawn_with_callback(55, menu_dialog_horizontal_frame_tick);
    o->owner = cursor;
    o = menu_sprite_spawn_with_callback(27, menu_dialog_horizontal_cursor_tick);
    o->owner = cursor;
}

void menu_dialog_open_three_options(signed char id, signed char a, signed char b, signed char c)
{
    MenuSprite *o;

    menu_dialog_close_request = -1;
    menu_dialog_open = 1;
    o = menu_sprite_spawn_with_callback(8, menu_dialog_window_tick);
    o->variant = id;
    o->option1 = a;
    o->option2 = b;
    o->option3 = c;
}

void menu_dialog_open_owner_cursor(signed char id, unsigned char *cursor, void *owner)
{
    MenuSprite *o;

    menu_dialog_close_request = -1;
    menu_dialog_open = 1;
    o = menu_sprite_spawn_with_callback(8, menu_dialog_window_tick);
    o->variant = id;
    o->owner = owner;
    o = menu_sprite_spawn_with_callback(26, menu_dialog_vertical_cursor_tick);
    o->variant = id;
    o->owner = cursor;
}

void menu_dialog_request_close(signed char id)
{
    menu_dialog_close_request = id;
}

void menu_dialog_window_tick(MenuSprite *p)
{
    MenuTextLine *line;
    MenuProfile *profile;
    struct {
        char head[8];
        char body[1];
    } * source;
    unsigned char n;
    float x;
    char converted[80];
    char name[40];

    switch (p->phase) {
    case 0:
        p->phase++;
        p->position.z = 2.0f;
        p->flags |= 0x410;
        p->scale.x = p->scale.y = 0.02f;
        p->scale.z = 1.0f;
        p->opacity = 0.9f;
        p->frame = 16;
    case 1:
        p->frame--;
        p->scale.x = math_cos_angle16(p->frame * 1024);
        if (p->frame)
            break;
        p->phase++;
        p->frame = 16;
    case 2:
        p->frame--;
        p->scale.y = math_cos_angle16(p->frame * 1024);
        if (p->frame)
            break;
        p->phase++;
        p->flags &= ~0x10;
    case 3:
        if (menu_dialog_close_request == p->variant) {
            p->phase = 4;
            p->subphase = 0;
        }
        p->frame++;
        {
            int a = p->frame * 1024;
            p->opacity = 0.9f + 0.05f * math_sin_angle16(a);
        }
        line = menu_dialog_text_lines[p->variant];
        while (!line->last) {
            font_text_set_palette(line->palette);
            font_text_queue_append_string(line->x, line->y, 2.0f, line->text);
            line++;
        }
        font_text_set_palette(line->palette);
        font_text_queue_append_string(line->x, line->y, 2.0f, line->text);
        switch (p->variant) {
        case 23:
            line++;
            font_ascii_to_sjis_string(net_profile_code, (char *)(unsigned char *)converted);
            font_text_set_palette(line->palette);
            font_text_queue_append_string(line->x, line->y, 2.0f,
                                          (char *)(unsigned char *)converted);
            break;
        case 24:
            strcpy(name, network_link_host_suffix);
            font_ascii_to_sjis_string(name, (char *)(unsigned char *)converted);
            n = strlen(name);
            font_text_set_palette(6);
            font_text_queue_append_string(320 - n * 24 / 2, 180.0f, 2.0f,
                                          (char *)(unsigned char *)converted);
            break;
        case 26:
        case 67:
            font_ascii_to_sjis_string(net_entered_peer_id, (char *)(unsigned char *)converted);
            font_text_set_palette(3);
            font_text_queue_append_string(248.0f, 156.0f, 2.0f, (char *)(unsigned char *)converted);
            break;
        case 55:
            profile = network_user_record;
            if (!(profile->flags & 1))
                strcpy(converted, profile->name);
            else
                strcpy(converted, profile->alt_name);
            n = strlen(converted);
            if (n <= 20) {
                font_text_set_palette(7);
                font_text_queue_append_string(262.0f, 228.0f, 2.0f, converted);
            } else {
                converted[20] = 0;
                font_text_set_palette(7);
                font_text_queue_append_string(262.0f, 228.0f, 2.0f, converted);
                font_text_queue_append_string(502.0f, 228.0f, 2.0f, menu_dialog_ellipsis);
            }
            break;
        case 60:
            line++;
            source = p->owner;
            font_ascii_to_sjis_string(source->head, (char *)(unsigned char *)converted);
            font_text_set_palette(line->palette);
            font_text_queue_append_string(line->x + 168.0f, line->y, 2.0f,
                                          (char *)(unsigned char *)converted);
            n = strlen(source->body);
            if (n % 2)
                n++;
            font_text_set_palette(3);
            font_text_queue_append_string((float)(320 - n * 24 / 2 / 2) + -24.0f, 180.0f, 2.0f,
                                          source->body);
            font_text_set_palette(7);
            font_text_queue_append_string((n / 2 - 1) * 24 + (float)(320 - n * 24 / 2 / 2), 180.0f,
                                          2.0f, menu_dialog_san_suffix);
            break;
        case 32:
        case 22:
            line++;
            font_ascii_to_sjis_string(net_peer_id, (char *)(unsigned char *)converted);
            font_text_set_palette(line->palette);
            font_text_queue_append_string(line->x + 168.0f, line->y, 2.0f,
                                          (char *)(unsigned char *)converted);
            n = strlen(net_peer_name);
            if (n % 2)
                n++;
            font_text_set_palette(3);
            font_text_queue_append_string((float)(320 - n * 24 / 2 / 2) + -24.0f, 180.0f, 2.0f,
                                          net_peer_name);
            font_text_set_palette(7);
            font_text_queue_append_string((n / 2 - 1) * 24 + (float)(320 - n * 24 / 2 / 2), 180.0f,
                                          2.0f, menu_dialog_san_suffix);
            break;
        case 21:
            line++;
            font_ascii_to_sjis_string(net_peer_id, (char *)(unsigned char *)converted);
            font_text_set_palette(line->palette);
            font_text_queue_append_string(line->x + 168.0f, line->y, 2.0f,
                                          (char *)(unsigned char *)converted);
            n = strlen(net_peer_name);
            if (n % 2)
                n++;
            font_text_set_palette(3);
            x = (float)(320 - n * 24 / 2 / 2);
            font_text_queue_append_string(x + -24.0f, line->y + 72.0f, 2.0f, net_peer_name);
            font_text_set_palette(7);
            font_text_queue_append_string((n / 2 - 1) * 24 + x, line->y + 72.0f, 2.0f,
                                          menu_dialog_san_suffix);
            break;
        case 70:
            font_text_set_palette(3);
            switch (p->option1) {
            case 0:
                font_text_queue_append_string(416.0f, 204.0f, 2.0f, menu_dialog_none_text);
                break;
            default:
                font_text_queue_append_string(416.0f, 204.0f, 2.0f, menu_dialog_a1_label);
                break;
            }
            switch (p->option2) {
            case 0:
                font_text_queue_append_string(416.0f, 228.0f, 2.0f, menu_dialog_none_text);
                break;
            case 1:
                font_text_queue_append_string(416.0f, 228.0f, 2.0f, menu_dialog_a1_label);
                break;
            default:
                font_text_queue_append_string(416.0f, 228.0f, 2.0f, menu_dialog_a2_label);
                break;
            }
            switch (p->option3) {
            case 0:
                font_text_queue_append_string(416.0f, 252.0f, 2.0f, menu_dialog_none_text);
                break;
            case 1:
                font_text_queue_append_string(416.0f, 252.0f, 2.0f, menu_dialog_b1_label);
                break;
            default:
                font_text_queue_append_string(416.0f, 252.0f, 2.0f, menu_dialog_b2_label);
                break;
            }
            return;
        case 28:
            line++;
            font_text_set_palette(data_0c5426ec ? 7 : 19);
            font_text_queue_append_string(line->x, line->y, 2.0f, line->text);
            break;
        }
        break;
    case 4:
        switch (p->subphase) {
        case 0:
            p->subphase++;
            p->flags &= ~0x400;
            p->flags |= 0x10;
            p->scale.x = p->scale.y = 1.0f;
            p->frame = 12;
        case 1:
            p->frame--;
            p->scale.x = 1.0f + 0.7f * math_cos_angle16(p->frame * 1365);
            p->scale.y = 1.0f - math_cos_angle16(p->frame * 1365);
            if (p->frame)
                break;
            p->visible = 0;
            p->subphase++;
            if (menu_dialog_close_request != -1)
                menu_dialog_open = 0;
            menu_sprite_release(p);
            break;
        }
        break;
    }
}

void menu_dialog_vertical_cursor_tick(MenuSprite *p)
{
    const unsigned char *choice = p->owner;

    switch (p->phase) {
    case 0:
        p->phase++;
        p->visible = 0;
        p->flags |= 0x210;
        p->color.x = p->color.y = p->color.z = 0.2f;
        p->scale.x = 1.0f;
        p->scale.y = 0.7f;
        p->scale.z = 1.0f;
        p->position.x = 0.0f;
        p->position.y = menu_dialog_vertical_cursor_y[*choice];
        p->position.z = 7.0f;
        p->frame = 32;
        break;
    case 1:
        if (--p->frame)
            break;
        p->phase++;
        p->visible = 1;
        break;
    case 2:
        p->position.y = menu_dialog_vertical_cursor_y[*choice];
        p->color.x = p->color.y = p->color.z = 0.2f + 0.2f * math_sin_angle16(++p->frame * 2048);
        if (menu_buttons_pressed(0x101)) {
            p->phase++;
            p->pulse_phase = 0;
            p->pulse_timer = 0;
        }
        if (menu_dialog_close_request == p->variant)
            menu_sprite_release(p);
        break;
    case 3:
        if (menu_tick_sprite_scale_pulse(p))
            p->phase++;
        break;
    }
}

void menu_dialog_horizontal_frame_tick(MenuSprite *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        p->visible = 0;
        p->position.x = 0.0f;
        p->position.y = 0.0f;
        p->position.z = 7.0f;
        p->frame = 32;
    case 1:
        if (--p->frame)
            break;
        p->phase++;
        p->visible = 1;
    case 2:
        if (menu_dialog_close_request == 12)
            menu_sprite_release(p);
        break;
    }
}

void menu_dialog_horizontal_cursor_tick(MenuSprite *p)
{
    const unsigned char *choice = p->owner;

    switch (p->phase) {
    case 0:
        p->phase++;
        p->visible = 0;
        p->flags |= 0x10;
        p->scale.x = 1.3f;
        p->scale.y = 1.0f;
        p->scale.z = 1.0f;
        p->position.x = menu_dialog_horizontal_cursor_x[*choice];
        p->position.y = -130.0f;
        p->position.z = 7.0f;
        p->frame = 32;
    case 1:
        if (--p->frame)
            break;
        p->phase++;
        p->visible = 1;
    case 2:
        if (menu_dialog_close_request == 12) {
            menu_sprite_release(p);
            return;
        }
        p->position.x = menu_dialog_horizontal_cursor_x[*choice];
        menu_sprite_idle_color_pulse(p);
        if (menu_buttons_pressed(0x440) && !p->option3)
            return;
        if (menu_buttons_pressed(0x101) && *choice) {
            p->phase++;
            p->pulse_phase = 0;
            p->pulse_timer = 0;
        }
        break;
    case 3:
        if (menu_tick_sprite_scale_pulse(p))
            menu_sprite_release(p);
        break;
    }
    p->option3 = *choice;
}

void menu_spawn_primary_confirm_sprites(unsigned char *cursor)
{
    MenuSprite *o;

    o = menu_sprite_spawn_with_callback(13, menu_confirm_sprite_tick);
    o->variant = 3;
    o = menu_sprite_spawn_with_callback(21, menu_confirm_sprite_tick);
    o->variant = 4;
    o->owner = cursor;
    switch (net_boot_profile_owner) {
    case 0:
        o = menu_sprite_spawn_with_callback(24, menu_confirm_sprite_tick);
        o->variant = 3;
        o->position.x = 0.0f;
        o->position.y = -84.0f;
    case 2:
        o = menu_sprite_spawn_with_callback(24, menu_confirm_sprite_tick);
        o->variant = 3;
        o->position.x = 0.0f;
        o->position.y = -34.0f;
        break;
    }
    menu_spawn_diagonal_sprites();
}

void menu_spawn_secondary_confirm_sprites(unsigned char *cursor)
{
    MenuSprite *o;

    o = menu_sprite_spawn_with_callback(16, menu_confirm_sprite_tick);
    o->variant = 3;
    o = menu_sprite_spawn_with_callback(21, menu_confirm_sprite_tick);
    o->variant = 5;
    o->owner = cursor;
    menu_spawn_diagonal_sprites();
}

int menu_confirm_flow_tick(MenuConfirm *m)
{
    MenuSprite *o;

    switch (m->phase) {
    case 0:
        if (!m->step) {
            m->step++;
            screen_fade_in_start(-1, 0, 20);
            m->timer = 20;
            menu_spawn_diagonal_sprites();
        }
        if (--m->timer)
            break;
        m->phase++;
        m->step = 0;
        break;
    case 1:
        switch (m->step) {
        case 0:
            m->step++;
            m->choice = 1;
            o = menu_sprite_spawn_with_callback(11, menu_confirm_sprite_tick);
            o->variant = 0;
            o->owner = m;
            o = menu_sprite_spawn_with_callback(12, menu_confirm_sprite_tick);
            o->variant = 1;
            o->owner = m;
            o = menu_sprite_spawn_with_callback(21, menu_confirm_sprite_tick);
            o->variant = 2;
            o->owner = m;
            m->command = 1;
            m->acks = 0;
            break;
        case 1:
            if (m->acks == 3) {
                m->step++;
                m->command = 0;
            }
            break;
        case 2:
            if (menu_buttons_pressed(0x1000)) {
                m->step++;
                m->command = 2;
                m->acks = 0;
                audio_play_player_sound(0, 6);
            } else if (menu_buttons_pressed(0x40)) {
                m->phase++;
                m->acks = 1;
                m->choice = 1;
                audio_play_player_sound(0, 4);
            }
            break;
        case 3:
            if (m->acks == 3) {
                m->step++;
                m->command = 0;
            }
            break;
        case 4:
            if (menu_buttons_pressed(0x2000)) {
                m->step = 1;
                m->command = 3;
                m->acks = 0;
                audio_play_player_sound(0, 6);
            } else if (menu_buttons_pressed(0x40)) {
                m->phase++;
                m->acks = 1;
                m->choice = 1;
                audio_play_player_sound(0, 4);
            } else if (menu_buttons_pressed(0x101)) {
                m->phase++;
                m->command = 4;
                m->acks = 0;
                audio_play_player_sound(0, 3);
            } else {
                menu_adjust_value_with_sound(&m->choice, 1, 3);
            }
            break;
        }
        break;
    case 2:
        if (!m->acks)
            break;
        m->phase++;
        m->step = 0;
    case 3:
        switch (m->step) {
        case 0:
            m->step++;
            if (!m->choice) {
                screen_fade_out_start(0xff000000, 0, 20);
            } else {
                screen_fade_out_start(-1, 0, 20);
            }
            m->timer = 20;
        case 1:
            if (--m->timer)
                break;
            m->step++;
        case 2:
            return m->choice + 1;
        }
        break;
    }
    return 0;
}

void menu_confirm_sprite_tick(MenuSprite *p)
{
    MenuConfirm *menu = p->owner;

    switch (p->variant) {
    case 0:
        switch (p->phase) {
        case 0:
            p->phase++;
            p->position.y = -400.0f;
            p->position.z = 0.0f;
            break;
        case 1:
            switch (p->subphase) {
            case 0:
                if (!menu->command)
                    break;
                p->subphase++;
                break;
            case 1:
                switch (menu->command) {
                case 1:
                    p->subphase++;
                    p->velocity.y = 10.0f;
                    p->velocity.x = 0.0f;
                    break;
                case 2:
                    p->subphase += 2;
                    p->visible = 0;
                    menu->acks++;
                    break;
                case 3:
                    p->subphase += 2;
                    p->visible = 1;
                    menu->acks++;
                    break;
                default:
                    p->subphase += 2;
                    break;
                }
                break;
            case 2:
                p->position.y += p->velocity.y;
                if (p->position.y < p->velocity.x)
                    break;
                p->position.y = p->velocity.x;
                p->subphase++;
                menu->acks++;
                break;
            case 3:
                if (menu->command)
                    break;
                p->subphase = 0;
                break;
            }
            break;
        }
        break;
    case 1:
        switch (p->phase) {
        case 0:
            p->phase++;
            p->visible = 0;
            p->position.y = 0.0f;
            p->position.z = 0.0f;
            break;
        case 1:
            switch (p->subphase) {
            case 0:
                if (!menu->command)
                    break;
                p->subphase++;
                break;
            case 1:
                p->subphase++;
                if (menu->command == 4)
                    break;
                menu->acks++;
                if (menu->command == 2)
                    p->visible = 1;
                if (menu->command == 3)
                    p->visible = 0;
                break;
            case 2:
                if (!menu->command)
                    p->subphase = 0;
                break;
            }
            break;
        }
        break;
    case 2:
        p->position.x = !menu->choice ? -128.0f : 128.0f;
        switch (p->phase) {
        case 0:
            p->phase++;
            p->visible = 0;
            p->position.y = -176.0f;
            p->position.z = 3.0f;
            break;
        case 1:
            menu_sprite_idle_color_pulse(p);
            switch (p->subphase) {
            case 0:
                if (!menu->command)
                    break;
                p->subphase++;
                break;
            case 1:
                p->subphase++;
                menu->acks++;
                if (menu->command == 2) {
                    p->visible = 1;
                } else if (menu->command == 3) {
                    p->visible = 0;
                } else if (menu->command == 4) {
                    p->phase++;
                    p->pulse_phase = 0;
                    menu->acks = 0;
                    p->pulse_timer = 0;
                    p->visible = 1;
                }
                break;
            case 2:
                if (!menu->command)
                    p->subphase = 0;
                return;
            }
            break;
        case 2:
            menu->acks = menu_tick_sprite_scale_pulse(p);
            break;
        }
        break;
    case 3:
        if (!p->phase) {
            p->phase++;
            p->visible = 1;
        }
        break;
    case 4: {
        const unsigned char *cursor = p->owner;
        switch (p->phase) {
        case 0:
            p->phase++;
            p->visible = 1;
            p->frame = 20;
        case 1:
            p->position.y = menu_confirm_cursor_y_mode4[*cursor];
            menu_sprite_idle_color_pulse(p);
            if (--p->frame)
                break;
            p->phase++;
            break;
        case 2:
            p->position.y = menu_confirm_cursor_y_mode4[*cursor];
            menu_sprite_idle_color_pulse(p);
            if (menu_buttons_pressed(0x101) && !menu_dialog_open) {
                p->phase++;
                p->pulse_phase = 0;
                p->pulse_timer = 0;
            }
            break;
        case 3:
            if (menu_tick_sprite_scale_pulse(p))
                p->phase++;
            break;
        }
        break;
    }
    case 5: {
        const unsigned char *cursor = p->owner;
        switch (p->phase) {
        case 0:
            p->phase++;
            p->visible = 1;
            p->frame = 20;
        case 1:
            p->position.y = menu_confirm_cursor_y_mode5[*cursor];
            menu_sprite_idle_color_pulse(p);
            if (--p->frame)
                break;
            p->phase++;
            break;
        case 2:
            p->position.y = menu_confirm_cursor_y_mode5[*cursor];
            menu_sprite_idle_color_pulse(p);
            if (menu_buttons_pressed(0x101)) {
                p->phase++;
                p->pulse_phase = 0;
                p->pulse_timer = 0;
            }
            break;
        case 3:
            if (menu_tick_sprite_scale_pulse(p))
                p->phase++;
            break;
        }
        break;
    }
    }
}
