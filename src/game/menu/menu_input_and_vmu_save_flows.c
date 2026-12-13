/* @unit 0c01c5ac-0c01ea00 @fill 00 -extra=a=400 */
#include "ps2_text.h"
#include "ps2_types.h"
#include "ps2_math.h"
#include "ps2_net.h"
typedef Vec2 Point;
typedef struct Object {
    char pad00;
    signed char id, flags, index;
    void (*update)(struct Object *);
    char pad08[12];
    signed char state;
    char pad21[7];
    short timer;
    char pad30[10];
    Point position;
    char pad48[28];
    Point velocity;
    char pad84[84];
    signed char enabled;
    unsigned char render_flags;
    short pad170;
    short mode;
} Object;

typedef struct {
    short pad00[8];
    unsigned short held;
    short pad18;
    unsigned short pressed;
    short pad22[9];
} RequestSettings;

typedef struct {
    int font;
    float size;
    int pad08;
} TextStyle;


extern Point menu_diagonal_sprite_positions[];
extern int common_model_bank;
extern RequestSettings request_settings[];

extern KeyboardState DAT_0c30ef9c;
extern unsigned char DAT_0c30efa4[];
extern short menu_adjust_repeat_delay, menu_adjust_silent_repeat_delay,
    menu_adjust_player_repeat_delay, menu_adjust_keyboard_repeat_delay;
extern TextStyle menu_text_styles[];

#define menu_event (DAT_0c30ef9c.event)

extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void object_destroy_and_unlink(Object *);
extern void audio_play_player_sound(int, int);
extern int vsprintf(char *, const char *, char *);
extern void debug_text_set_color(int);
extern void debug_text_set_char_size(int, int);
extern void debug_text_set_cursor(int, int);
extern void debug_text_draw_string(char *);
extern unsigned char *pdKbdGetData(int);

short menu_buttons_pressed(int mask);
short menu_buttons_held(int mask);
short menu_player_buttons_pressed(unsigned char player, int mask);
short menu_player_buttons_held(unsigned char player, int mask);
void menu_sprite_idle_tick(void);
void menu_sprite_diagonal_tick(Object *object);
Object *menu_sprite_spawn_with_callback(short tag, void (*callback)(Object *));

extern const short result_rank_icon_glyphs[][2];
extern void menu_glyph_sprite_noop(Object *);
extern float math_cos_angle16(int), math_sin_angle16(int);

void menu_spawn_glyph_pair(signed char index, float x, register float y)
{
    short *tag;
    Object *sprite;
    if (index > 36)
        index = 36;
    sprite = menu_sprite_spawn_with_callback(*(tag = (short *)(result_rank_icon_glyphs + index)),
                                             menu_glyph_sprite_noop);
    sprite->position.x = x;
    sprite->position.y = y;
    if (tag[1]) {
        sprite = menu_sprite_spawn_with_callback(
            *(tag = (short *)(result_rank_icon_glyphs + index) + 1), menu_glyph_sprite_noop);
        x += 40.0f;
        sprite->position.x = x;
        y += (*tag == 41 ? 10.0f : -10.0f);
        sprite->position.y = y;
    }
}

typedef struct {
    char pad00[27];
    signed char phase;
    char pad1c[6];
    short timer;
    char pad24[28];
    float scale_x, scale_y, scale_z;
    char pad4c[92];
    signed char enabled;
    char padA9[3];
    short flags;
    char padAE[6];
    float light_r, light_g, light_b;
} MenuPulseSprite;

int menu_tick_sprite_scale_pulse(MenuPulseSprite *sprite)
{
    float one = 1.0f;
    switch (sprite->phase) {
    case 0:
        ++sprite->phase;
        sprite->flags |= 0x210;
        sprite->light_b = one;
        sprite->light_g = one;
        sprite->light_r = one;
        sprite->scale_z = one;
        sprite->scale_y = one;
        sprite->scale_x = one;
        sprite->timer = 16;
        break;
    case 1:
        --sprite->timer;
        sprite->scale_x = math_cos_angle16(sprite->timer * 1024) * 3.0f + one;
        sprite->scale_y = math_cos_angle16(sprite->timer * 1024) * one + one;
        sprite->light_r = sprite->light_g = sprite->light_b =
            math_sin_angle16(sprite->timer * 1024);
        if (sprite->timer != 0)
            break;
    disable:
        sprite->phase = sprite->phase + 1;
        sprite->enabled = 0;
    default:
        return 1;
    }
    return 0;
}

int menu_adjust_value_with_sound(unsigned char *value, unsigned char limit, unsigned char mode)
{
    int keys[2];

    if (mode == 2 | mode == 0) {
        keys[0] = 0x2000;
        keys[1] = 0x1000;
    } else {
        keys[0] = 0x800;
        keys[1] = 0x400;
    }
    if (menu_buttons_pressed(keys[0])) {
        menu_adjust_repeat_delay = 20;
        goto decrease;
    }
    if (menu_buttons_pressed(keys[1])) {
        menu_adjust_repeat_delay = 20;
        goto increase;
    }
    if (menu_adjust_repeat_delay) {
        menu_adjust_repeat_delay--;
        return 0;
    }
    if (menu_buttons_held(keys[0])) {
        menu_adjust_repeat_delay = 10;
        goto decrease;
    }
    if (menu_buttons_held(keys[1])) {
        menu_adjust_repeat_delay = 10;
        goto increase;
    }
    return 0;
increase:
    if (mode < 2) {
        if (*value == limit)
            *value = 0;
        else
            ++*value;
    } else if (*value == limit)
        return 0;
    else
        ++*value;
    if (mode & 1)
        audio_play_player_sound(0, 5);
    else
        audio_play_player_sound(0, 6);
    return 1;
decrease:
    if (mode < 2) {
        if (!*value)
            *value = limit;
        else
            --*value;
    } else if (!*value)
        return 0;
    else
        --*value;
    if (mode & 1)
        audio_play_player_sound(0, 5);
    else
        audio_play_player_sound(0, 6);
    return 1;
}


int menu_adjust_value_silently(unsigned char *value, unsigned char limit, unsigned char mode)
{
    int keys[2];

    if (mode == 2 | mode == 0) {
        keys[0] = 0x2000;
        keys[1] = 0x1000;
    } else {
        keys[0] = 0x800;
        keys[1] = 0x400;
    }
    if (menu_buttons_pressed(keys[0])) {
        menu_adjust_silent_repeat_delay = 20;
        goto decrease;
    }
    if (menu_buttons_pressed(keys[1])) {
        menu_adjust_silent_repeat_delay = 20;
        goto increase;
    }
    if (menu_adjust_silent_repeat_delay) {
        menu_adjust_silent_repeat_delay--;
        return 0;
    }
    if (menu_buttons_held(keys[0])) {
        menu_adjust_silent_repeat_delay = 10;
        goto decrease;
    }
    if (menu_buttons_held(keys[1])) {
        menu_adjust_silent_repeat_delay = 10;
        goto increase;
    }
    return 0;
increase:
    if (mode < 2) {
        if (*value == limit)
            *value = 0;
        else
            ++*value;
    } else if (*value == limit)
        return 0;
    else
        ++*value;
    return 1;
decrease:
    if (mode < 2) {
        if (!*value)
            *value = limit;
        else
            --*value;
    } else if (!*value)
        return 0;
    else
        --*value;
    return 1;
}


int menu_adjust_player_value(unsigned char player, unsigned char *value, unsigned char limit,
                             unsigned char mode)
{
    int keys[2];

    if (mode == 2 | mode == 0) {
        keys[0] = 0x2000;
        keys[1] = 0x1000;
    } else {
        keys[0] = 0x800;
        keys[1] = 0x400;
    }
    if (menu_player_buttons_pressed(player, keys[0])) {
        menu_adjust_player_repeat_delay = 20;
        goto decrease;
    }
    if (menu_player_buttons_pressed(player, keys[1])) {
        menu_adjust_player_repeat_delay = 20;
        goto increase;
    }
    if (menu_adjust_player_repeat_delay) {
        menu_adjust_player_repeat_delay--;
        return 0;
    }
    if (menu_player_buttons_held(player, keys[0])) {
        menu_adjust_player_repeat_delay = 10;
        goto decrease;
    }
    if (menu_player_buttons_held(player, keys[1])) {
        menu_adjust_player_repeat_delay = 10;
        goto increase;
    }
    return 0;
increase:
    if (mode < 2) {
        if (*value == limit)
            *value = 0;
        else
            ++*value;
    } else if (*value == limit)
        return 0;
    else
        ++*value;
    if (mode & 1)
        audio_play_player_sound(player, 5);
    else
        audio_play_player_sound(player, 6);
    return 1;
decrease:
    if (mode < 2) {
        if (!*value)
            *value = limit;
        else
            --*value;
    } else if (!*value)
        return 0;
    else
        --*value;
    if (mode & 1)
        audio_play_player_sound(player, 5);
    else
        audio_play_player_sound(player, 6);
    return 1;
}


int menu_adjust_keyboard_value(unsigned char *value, unsigned char limit, unsigned char mode)
{
    int keys[4];

    if (mode == 2 | mode == 0) {
        keys[0] = 0x2000;
        keys[1] = 0x1000;
        keys[2] = 82;
        keys[3] = 81;
    } else {
        keys[0] = 0x800;
        keys[1] = 0x400;
        keys[2] = 80;
        keys[3] = 79;
    }
    if (menu_buttons_pressed(keys[0]) || menu_event == keys[2]) {
        menu_adjust_keyboard_repeat_delay = 20;
        goto decrease;
    }
    if (menu_buttons_pressed(keys[1]) || menu_event == keys[3]) {
        menu_adjust_keyboard_repeat_delay = 20;
        goto increase;
    }
    if (menu_adjust_keyboard_repeat_delay) {
        menu_adjust_keyboard_repeat_delay--;
        return 0;
    }
    if (menu_buttons_held(keys[0]) || DAT_0c30ef9c.code == keys[2]) {
        menu_adjust_keyboard_repeat_delay = 10;
        goto decrease;
    }
    if (menu_buttons_held(keys[1]) || DAT_0c30ef9c.code == keys[3]) {
        menu_adjust_keyboard_repeat_delay = 10;
        goto increase;
    }
    return 0;
increase:
    if (mode < 2) {
        if (*value == limit)
            *value = 0;
        else
            ++*value;
    } else if (*value == limit)
        return 0;
    else
        ++*value;
    if (mode & 1)
        audio_play_player_sound(0, 5);
    else
        audio_play_player_sound(0, 6);
    return 1;
decrease:
    if (mode < 2) {
        if (!*value)
            *value = limit;
        else
            --*value;
    } else if (!*value)
        return 0;
    else
        --*value;
    if (mode & 1)
        audio_play_player_sound(0, 5);
    else
        audio_play_player_sound(0, 6);
    return 1;
}


void menu_spawn_diagonal_sprites(void)
{
    unsigned char i;
    Object *sprite;

    if (!DAT_0c30efa4[0]) {
        DAT_0c30efa4[0] = 1;
        menu_sprite_spawn_with_callback(9, (void (*)(Object *))menu_sprite_idle_tick);
        for (i = 0; i < 16; i++) {
            sprite = menu_sprite_spawn_with_callback(10, menu_sprite_diagonal_tick);
            sprite->index = i;
        }
    }
}

void menu_sprite_idle_tick(void)
{
}

void menu_sprite_diagonal_tick(Object *object)
{
    if (!object->state) {
        ++object->state;
        object->position.x = menu_diagonal_sprite_positions[object->index].x;
        object->position.y = menu_diagonal_sprite_positions[object->index].y;
        object->timer = 240;
        object->velocity.x = 250.0f / (float)object->timer;
        object->velocity.y = 90.0f / (float)object->timer;
    }
    object->position.x += object->velocity.x;
    object->position.y += object->velocity.y;
    if (--object->timer == 0)
        object->state = 0;
}

Object *menu_sprite_spawn_with_callback(short tag, void (*callback)(Object *))
{
    int model_key;
    short count = model_bank_get_part_count((model_key = tag), common_model_bank);
    Object *object;

    if ((object = object_create_with_initializer(5, 0, count)) != 0) {
        model_bank_bind_object_parts(object, model_key, common_model_bank);
        object->enabled = 1;
        object->mode = 15;
        object->render_flags = 128;
        object->id = -1;
        object->flags = tag;
        object->update = callback;
    }
    return object;
}

void menu_sprite_release(Object *object)
{
    object_destroy_and_unlink(object);
}

int menu_input_confirm_requested(void)
{
    if ((request_settings[0].pressed & 257) || menu_event == 40)
        return 1;
    return 0;
}

int menu_input_cancel_requested(void)
{
    if ((request_settings[0].pressed & 64) || menu_event == 41)
        return 1;
    return 0;
}

short menu_buttons_pressed(int mask)
{
    if (request_settings[0].pressed & mask)
        return 1;
    return 0;
}

short menu_buttons_held(int mask)
{
    if (request_settings[0].held & mask)
        return 1;
    return 0;
}

int menu_buttons_equal_held(int buttons)
{
    if (request_settings[0].held == buttons)
        return 1;
    return 0;
}

short menu_player_buttons_pressed(unsigned char player, int mask)
{
    if (request_settings[player].pressed & mask)
        return 1;
    return 0;
}

short menu_player_buttons_held(unsigned char player, int mask)
{
    if (request_settings[player].held & mask)
        return 1;
    return 0;
}

void menu_draw_formatted_text(unsigned char x, unsigned char y, unsigned char style,
                              const char *format, ...)
{
    char buffer[64];
    /* SHC passes the last named parameter on the stack. */
    char *args =
        (unsigned int)((char *)&format + 4) % 4u ? (char *)&format + 8 : (char *)&format + 4;
    TextStyle *entry;
    char *end = buffer;

    end += vsprintf(buffer, format, args);
    *end = 0;
    entry = &menu_text_styles[style];
    debug_text_set_color(entry->font);
    debug_text_set_char_size((int)entry->size, (int)entry->size);
    debug_text_set_cursor(x, y);
    debug_text_draw_string(buffer);
}

void menu_keyboard_poll(void)
{
    unsigned char *data;
    unsigned char code;

    DAT_0c30ef9c.previous_code = DAT_0c30ef9c.code;
    DAT_0c30ef9c.previous_raw = DAT_0c30ef9c.raw;
    DAT_0c30ef9c.raw = 0;
    DAT_0c30ef9c.code = 0;
    DAT_0c30ef9c.event = 0;
    data = pdKbdGetData(18);
    if (data) {
        DAT_0c30ef9c.raw = data[0];
        DAT_0c30ef9c.code = data[2];
        if ((code = DAT_0c30ef9c.code) != 0 && code != DAT_0c30ef9c.previous_code)
            DAT_0c30ef9c.event = DAT_0c30ef9c.code;
        DAT_0c30ef9c.edge = ~DAT_0c30ef9c.previous_raw & DAT_0c30ef9c.raw;
    }
}
typedef struct {
    u8 name[18];
    u8 tag[8];
} SavedEntry;
typedef struct {
    u8 tag[8];
    u8 name[18];
} ProfileEntry;
typedef struct {
    u8 first[128];
    u8 second[128];
    u8 head[10];
    u8 tail[118];
    u8 slots_a[64];
    u8 slots_b[64];
    int values[3];
    SavedEntry entries[50];
    u8 label[18];
    u8 code[8];
    u8 short_id[6];
    u8 title[14];
    u8 flag_b, flag_a, mode;
} SaveProfile;
extern SaveProfile save_profile_buffer;
extern char net_profile_telephone[];
extern char net_profile_mail_address[];
extern u8 net_profile_postal_address[128];
extern u8 data_0c309b86[64];
extern signed char data_0c309ac6[];
extern int net_money_monthly_usage, data_0c309bd8, net_money_monthly_limit;
extern ProfileEntry save_profile_entries[50];
extern char net_profile_code[];
extern char net_profile_name[];
extern u8 net_console_id[6];
extern signed char net_profile_title[];
extern signed char net_profile_wish_flag, data_0c30a3f0, data_0c309e08;
void save_profile_unpack_buffer(void);

void save_profile_unpack_buffer(void)
{
    int i, j;
    for (i = 0; i < 128; i++) {
        net_profile_telephone[i] = save_profile_buffer.first[i];
        net_profile_mail_address[i] = save_profile_buffer.second[i];
    }
    for (i = 0; i < 10; i++)
        net_profile_postal_address[i] = save_profile_buffer.head[i];
    for (i = 0; i < 118; i++)
        net_profile_postal_address[10 + i] = save_profile_buffer.tail[i];
    for (i = 0; i < 64; i++)
        data_0c309b86[i] = save_profile_buffer.slots_a[i];
    for (i = 0; i < 64; i++)
        data_0c309ac6[i] = save_profile_buffer.slots_b[i];
    net_money_monthly_usage = save_profile_buffer.values[0];
    data_0c309bd8 = save_profile_buffer.values[1];
    net_money_monthly_limit = save_profile_buffer.values[2];
    for (i = 0; i < 50; i++) {
        for (j = 0; j < 18; j++)
            save_profile_entries[i].name[j] = save_profile_buffer.entries[i].name[j];
        for (j = 0; j < 8; j++)
            save_profile_entries[i].tag[j] = save_profile_buffer.entries[i].tag[j];
    }
    for (i = 0; i < 8; i++)
        net_profile_code[i] = save_profile_buffer.code[i];
    for (i = 0; i < 18; i++)
        net_profile_name[i] = save_profile_buffer.label[i];
    for (i = 0; i < 6; i++)
        net_console_id[i] = save_profile_buffer.short_id[i];
    for (i = 0; i < 14; i++)
        net_profile_title[i] = save_profile_buffer.title[i];
    net_profile_wish_flag = save_profile_buffer.flag_a;
    data_0c30a3f0 = save_profile_buffer.flag_b;
    data_0c309e08 = save_profile_buffer.mode;
}

extern SaveProfile save_profile_shadow;
extern int vmu_save_flow_state, vmu_save_flow_substep, vmu_save_flow_choice, vmu_save_flow_menu_id,
    vmu_save_flow_saved, vmu_save_flow_retry;
extern signed char vmu_slot_disconnected, vmu_disconnect_poll_enabled;
typedef struct {
    char pad[8];
    short countdown[1];
} MenuTiming;
extern NetMenuTimers net_menu_timers;
#define net_menu_timers (*(MenuTiming *)&net_menu_timers) /* this unit's view */
extern signed char menu_dialog_open;
extern void *memcpy(void *, const void *, unsigned int);
extern int vmu_ready_slot_mask(void);
extern int vmu_slot_flag32_mask(void);
extern int vmu_six_free_blocks_mask(void);
extern int vmu_load_extra_image_step(int);
extern int vmu_save_extra_image_step(int);
extern void menu_dialog_open_message(int);
extern void menu_dialog_open_with_cursor(int, unsigned char *);
extern void menu_dialog_request_close(unsigned char);
extern void screen_fade_out_start(unsigned int, unsigned int, int);
extern int object_system_reset_all(void);
void game_reset_flags_and_state(void);
#define STATE vmu_save_flow_state
#define SUB vmu_save_flow_substep
#define CHOICE vmu_save_flow_choice
#define MENU vmu_save_flow_menu_id
#define RETRY vmu_save_flow_retry
#define TIMER net_menu_timers.countdown[0]
extern unsigned char data_0c30ab2e[], vmu_profile_records[], save_profile_records_transfer[];
extern NetReceiveBuffer net_receive_buffer;
extern signed char net_local_player_index;
#define SAVED vmu_save_flow_saved
extern short net_menu_countdown[1];

void save_profile_pack_buffer(void)
{
    int i, j;
    for (i = 0; i < 128; i++) {
        save_profile_buffer.first[i] = net_profile_telephone[i];
        save_profile_buffer.second[i] = net_profile_mail_address[i];
    }
    for (i = 0; i < 10; i++)
        save_profile_buffer.head[i] = net_profile_postal_address[i];
    for (i = 0; i < 118; i++)
        save_profile_buffer.tail[i] = net_profile_postal_address[10 + i];
    for (i = 0; i < 64; i++)
        save_profile_buffer.slots_a[i] = data_0c309b86[i];
    for (i = 0; i < 64; i++)
        save_profile_buffer.slots_b[i] = data_0c309ac6[i];
    save_profile_buffer.values[0] = net_money_monthly_usage;
    save_profile_buffer.values[1] = data_0c309bd8;
    save_profile_buffer.values[2] = net_money_monthly_limit;
    for (i = 0; i < 50; i++) {
        for (j = 0; j < 18; j++)
            save_profile_buffer.entries[i].name[j] = save_profile_entries[i].name[j];
        for (j = 0; j < 8; j++)
            save_profile_buffer.entries[i].tag[j] = save_profile_entries[i].tag[j];
    }
    for (i = 0; i < 8; i++)
        save_profile_buffer.code[i] = net_profile_code[i];
    for (i = 0; i < 18; i++)
        save_profile_buffer.label[i] = net_profile_name[i];
    for (i = 0; i < 6; i++)
        save_profile_buffer.short_id[i] = net_console_id[i];
    for (i = 0; i < 14; i++)
        save_profile_buffer.title[i] = net_profile_title[i];
    save_profile_buffer.flag_a = net_profile_wish_flag;
    save_profile_buffer.flag_b = data_0c30a3f0;
    save_profile_buffer.mode = data_0c309e08;
}

void save_profile_backup_to_shadow(void)
{
    memcpy(&save_profile_shadow, &save_profile_buffer, sizeof(SaveProfile));
}

void save_profile_restore_from_shadow(void)
{
    memcpy(&save_profile_buffer, &save_profile_shadow, sizeof(SaveProfile));
}

void vmu_save_flow_reset_state(void)
{
    STATE = 0;
    SUB = 0;
    CHOICE = 0;
    MENU = 34;
    SAVED = 0;
}

int vmu_save_flow_auto_update(void)
{
    int result, i;

    switch (STATE) {
    case 0:
        if (vmu_slot_disconnected == 0)
            STATE = 3;
        else
            STATE = 1;
        RETRY = 0;
        MENU = 34;
        break;
    case 1:
        if ((result = vmu_ready_slot_mask()) < 0)
            break;
        if (!(result & 1)) {
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
            SUB = 0;
            break;
        }
        if ((result = vmu_slot_flag32_mask()) < 0)
            break;
        else if (!(result & 1)) {
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
            SUB = 0;
            break;
        }
        STATE = 2;
        SUB = 0;
        break;
    case 2:
        if ((result = vmu_load_extra_image_step(0)) == 0) {
            for (i = 0; i < 8; i++) {
                if (net_profile_code[i] != save_profile_buffer.code[i]) {
                    if (RETRY == 0)
                        STATE = 99;
                    else
                        STATE = 100;
                    SUB = 0;
                    return 0;
                }
            }
            STATE = 3;
            save_profile_pack_buffer();
            break;
        }
        if (result == -1)
            break;
        if (RETRY == 0)
            STATE = 99;
        else
            STATE = 100;
        SUB = 0;
        break;
    case 3:
        if ((result = vmu_save_extra_image_step(0)) == 0) {
            STATE = 4;
            SUB = 0;
            vmu_slot_disconnected = 0;
            break;
        }
        if (result == -1)
            break;
        else {
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
            SUB = 0;
        }
        break;
    case 4:
        switch (SUB) {
        case 0:
            menu_dialog_request_close(MENU);
            net_menu_timers.countdown[0] = 12;
            SUB++;
            break;
        case 1:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            menu_dialog_open_message(50);
            MENU = 50;
            net_menu_timers.countdown[0] = 332;
            SUB++;
            break;
        case 2:
            if (--net_menu_timers.countdown[0] > 0 && !menu_buttons_pressed(257))
                break;
            net_menu_timers.countdown[0] = 20;
            screen_fade_out_start(0xff000000, 0, 20);
            SUB++;
            break;
        case 3:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            game_reset_flags_and_state();
            return 1;
        }
        break;
    case 99:
        switch (SUB) {
        case 0:
            menu_dialog_request_close(MENU);
            net_menu_timers.countdown[0] = 12;
            SUB++;
            CHOICE = 1;
            break;
        case 1:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            menu_dialog_open_message(62);
            MENU = 62;
            net_menu_timers.countdown[0] = 32;
            SUB++;
            break;
        case 2:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            SUB++;
            break;
        case 3:
            if (!menu_buttons_pressed(257))
                break;
            audio_play_player_sound(0, 3);
            RETRY = 1;
            SUB++;
            menu_dialog_request_close(MENU);
            net_menu_timers.countdown[0] = 12;
            break;
        case 4:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            STATE = 1;
            SUB = CHOICE = 0;
            break;
        }
        break;
    case 100:
        switch (SUB) {
        case 0:
            menu_dialog_request_close(MENU);
            net_menu_timers.countdown[0] = 12;
            SUB++;
            CHOICE = 1;
            break;
        case 1:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            menu_dialog_open_with_cursor(65, (unsigned char *)&CHOICE);
            MENU = 65;
            net_menu_timers.countdown[0] = 32;
            SUB++;
            break;
        case 2:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            SUB++;
            break;
        case 3:
            menu_adjust_value_with_sound((unsigned char *)&CHOICE, 1, 2);
            if (!menu_buttons_pressed(257))
                break;
            audio_play_player_sound(0, 3);
            net_menu_timers.countdown[0] = 16;
            SUB++;
            break;
        case 4:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            if (CHOICE == 0) {
                screen_fade_out_start(-1, 0, 20);
                net_menu_timers.countdown[0] = 20;
            } else {
                menu_dialog_request_close(MENU);
                net_menu_timers.countdown[0] = 12;
            }
            SUB++;
            break;
        case 5:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            if (CHOICE == 0)
                return -3;
            menu_dialog_open_message(34);
            MENU = 34;
            net_menu_timers.countdown[0] = 152;
            SUB++;
            break;
        case 6:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            STATE = 1;
            CHOICE = 0;
            SUB = 0;
            RETRY = 1;
            break;
        }
        break;
    }
    return 0;
}

int vmu_load_flow_startup_check(void)
{
    int result, i;

    switch (STATE) {
    case 0:
        switch (SUB) {
        case 0:
            menu_dialog_open_with_cursor(27, (unsigned char *)&CHOICE);
            MENU = 27;
            net_menu_timers.countdown[0] = 32;
            SUB++;
            break;
        case 1:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            SUB++;
            CHOICE = 0;
        case 2:
            menu_adjust_value_with_sound((unsigned char *)&CHOICE, 1, 2);
            if (!menu_buttons_pressed(257))
                break;
            audio_play_player_sound(0, 3);
            net_menu_timers.countdown[0] = 16;
            SUB++;
            break;
        case 3:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            if (CHOICE == 0) {
                STATE = 1;
                SUB = 0;
            } else
                return -3;
            break;
        }
        break;
    case 1:
        if (vmu_slot_disconnected == 0)
            return 1;
        STATE = 2;
        break;
    case 2:
        if ((result = vmu_ready_slot_mask()) < 0)
            break;
        if (!(result & 1)) {
            STATE = 99;
            SUB = 0;
            break;
        }
        if ((result = vmu_slot_flag32_mask()) < 0)
            break;
        else if (!(result & 1)) {
            STATE = 99;
            SUB = 0;
            break;
        }
        STATE = 3;
        break;
    case 3:
        if ((result = vmu_load_extra_image_step(0)) == 0) {
            for (i = 0; i < 8; i++) {
                if (net_profile_code[i] != save_profile_buffer.code[i]) {
                    STATE = 99;
                    SUB = 0;
                    return 0;
                }
            }
            return 1;
        }
        if (result == -1)
            break;
        else {
            STATE = 99;
            SUB = 0;
        }
        break;
    case 99:
        switch (SUB) {
        case 0:
            menu_dialog_request_close(MENU);
            net_menu_timers.countdown[0] = 12;
            SUB++;
        case 1:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            CHOICE = 1;
            menu_dialog_open_with_cursor(64, (unsigned char *)&CHOICE);
            MENU = 64;
            net_menu_timers.countdown[0] = 32;
            SUB++;
        case 2:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            SUB++;
        case 3:
            menu_adjust_value_with_sound((unsigned char *)&CHOICE, 1, 2);
            if (!menu_buttons_pressed(257))
                break;
            audio_play_player_sound(0, 3);
            net_menu_timers.countdown[0] = 16;
            SUB++;
            break;
        case 4:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            if (CHOICE == 0)
                return -4;
            STATE = 2;
            SUB = 0;
            break;
        }
        break;
    }
    return 0;
}

int vmu_save_flow_overwrite_update(void)
{
    int result;

    switch (STATE) {
    case 0:
        switch (SUB) {
        case 0:
            net_menu_timers.countdown[0] = 152;
            SUB++;
        case 1:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            MENU = 34;
            STATE = 1;
            SUB = 0;
            RETRY = 0;
            break;
        }
        break;
    case 1:
        if ((result = vmu_ready_slot_mask()) < 0)
            break;
        if (!(result & 1)) {
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
            SUB = 0;
            break;
        } else if ((result = vmu_slot_flag32_mask()) < 0)
            break;
        else if (!(result & 1)) {
            if ((result = vmu_six_free_blocks_mask()) < 0)
                break;
            else if (result & 1) {
                STATE = 2;
                break;
            }
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
            SUB = 0;
            break;
        } else if (SAVED == 0) {
            STATE = 3;
            SUB = 0;
            break;
        }
        STATE = 2;
        break;
    case 2:
        if ((result = vmu_save_extra_image_step(0)) == 0) {
            STATE = 4;
            SUB = 0;
            vmu_slot_disconnected = 0;
            vmu_disconnect_poll_enabled = 1;
            break;
        }
        if (result == -1)
            break;
        else {
            SUB = 0;
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
        }
        break;
    case 3:
        switch (SUB) {
        case 0:
            menu_dialog_request_close(MENU);
            net_menu_timers.countdown[0] = 12;
            SUB++;
            CHOICE = 1;
            break;
        case 1:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            menu_dialog_open_with_cursor(61, (unsigned char *)&CHOICE);
            MENU = 61;
            net_menu_timers.countdown[0] = 32;
            SUB++;
            break;
        case 2:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            SUB++;
            break;
        case 3:
            menu_adjust_value_with_sound((unsigned char *)&CHOICE, 1, 2);
            if (!menu_buttons_pressed(257))
                break;
            audio_play_player_sound(0, 3);
            net_menu_timers.countdown[0] = 16;
            SUB++;
            break;
        case 4:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            menu_dialog_request_close(MENU);
            net_menu_timers.countdown[0] = 12;
            SUB++;
            break;
        case 5:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            if (CHOICE) {
                STATE = 100;
                SUB = CHOICE = 0;
            } else {
                menu_dialog_open_message(34);
                MENU = 34;
                SUB++;
                net_menu_timers.countdown[0] = 152;
            }
            break;
        case 6:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            SAVED = 1;
            STATE = 1;
            SUB = CHOICE = 0;
            break;
        }
        break;
    case 4:
        switch (SUB) {
        case 0:
            menu_dialog_request_close(MENU);
            net_menu_timers.countdown[0] = 12;
            SUB++;
            break;
        case 1:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            menu_dialog_open_message(50);
            MENU = 50;
            net_menu_timers.countdown[0] = 332;
            SUB++;
            break;
        case 2:
            if (--net_menu_timers.countdown[0] > 0 && !menu_buttons_pressed(257))
                break;
            net_menu_timers.countdown[0] = 20;
            screen_fade_out_start(0xff000000, 0, 20);
            SUB++;
            break;
        case 3:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            game_reset_flags_and_state();
            return 1;
        }
        break;
    case 99:
        switch (SUB) {
        case 0:
            menu_dialog_request_close(MENU);
            net_menu_timers.countdown[0] = 12;
            SUB++;
            break;
        case 1:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            menu_dialog_open_message(62);
            MENU = 62;
            net_menu_timers.countdown[0] = 32;
            SUB++;
            break;
        case 2:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            SUB++;
            break;
        case 3: {
            int mask = 257;
            if (!menu_buttons_pressed(mask))
                break;
        }
            RETRY = 1;
            audio_play_player_sound(0, 3);
            SUB++;
            menu_dialog_request_close(MENU);
            net_menu_timers.countdown[0] = 12;
            break;
        case 4:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            menu_dialog_open_message(34);
            MENU = 34;
            net_menu_timers.countdown[0] = 152;
            SUB++;
            break;
        case 5:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            STATE = 1;
            SUB = CHOICE = 0;
            break;
        }
        break;
    case 100:
        switch (SUB) {
        case 0:
            menu_dialog_request_close(MENU);
            net_menu_timers.countdown[0] = 12;
            SUB++;
            CHOICE = 1;
            break;
        case 1:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            menu_dialog_open_with_cursor(63, (unsigned char *)&CHOICE);
            MENU = 63;
            net_menu_timers.countdown[0] = 32;
            SUB++;
            break;
        case 2:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            SUB++;
            break;
        case 3:
            menu_adjust_value_with_sound((unsigned char *)&CHOICE, 1, 2);
            if (!menu_buttons_pressed(257))
                break;
            audio_play_player_sound(0, 3);
            net_menu_timers.countdown[0] = 16;
            SUB++;
            break;
        case 4:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            if (CHOICE == 0) {
                screen_fade_out_start(0xff000000, 0, 20);
                net_menu_timers.countdown[0] = 20;
            } else {
                menu_dialog_request_close(MENU);
                net_menu_timers.countdown[0] = 12;
            }
            SUB++;
            break;
        case 5:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            if (CHOICE == 0)
                return -3;
            menu_dialog_open_message(34);
            MENU = 34;
            net_menu_timers.countdown[0] = 152;
            SUB++;
            break;
        case 6:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            STATE = 1;
            SUB = CHOICE = 0;
            RETRY = 1;
            break;
        }
        break;
    }
    return 0;
}

int vmu_save_flow_verify_update(void)
{
    int result, i;

    switch (STATE) {
    case 0:
        switch (SUB) {
        case 0:
            net_menu_timers.countdown[0] = 152;
            SUB++;
        case 1:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            MENU = 34;
            SUB = 0;
            data_0c309e08 = 0;
            save_profile_buffer.mode = 0;
            RETRY = 0;
            STATE = 1;
            break;
        }
        break;
    case 1:
        if ((result = vmu_ready_slot_mask()) < 0)
            break;
        if (!(result & 1)) {
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
            SUB = 0;
        } else if ((result = vmu_slot_flag32_mask()) < 0)
            break;
        else if (!(result & 1)) {
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
            SUB = 0;
        } else {
            STATE = 2;
            SUB = 0;
        }
        break;
    case 2:
        if ((result = vmu_load_extra_image_step(0)) == 0) {
            for (i = 0; i < 8; i++) {
                if (net_profile_code[i] != save_profile_buffer.code[i]) {
                    if (RETRY == 0)
                        STATE = 99;
                    else
                        STATE = 100;
                    SUB = 0;
                    return 0;
                }
            }
            STATE = 3;
            SUB = 0;
            save_profile_pack_buffer();
            break;
        } else if (result == -1)
            break;
        else {
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
            SUB = 0;
        }
        break;
    case 3:
        if ((result = vmu_save_extra_image_step(0)) == 0) {
            STATE = 4;
            SUB = 0;
            vmu_slot_disconnected = 0;
            break;
        }
        if (result == -1)
            break;
        else {
            SUB = 0;
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
        }
        break;
    case 4:
        switch (SUB) {
        case 0:
            menu_dialog_request_close(MENU);
            net_menu_timers.countdown[0] = 12;
            SUB++;
            break;
        case 1:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            menu_dialog_open_message(50);
            MENU = 50;
            net_menu_timers.countdown[0] = 332;
            SUB++;
            break;
        case 2:
            if (--net_menu_timers.countdown[0] > 0 && !menu_buttons_pressed(257))
                break;
            net_menu_timers.countdown[0] = 20;
            screen_fade_out_start(0xff000000, 0, 20);
            SUB++;
            break;
        case 3:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            game_reset_flags_and_state();
            return 1;
        }
        break;
    case 99:
        switch (SUB) {
        case 0:
            menu_dialog_request_close(MENU);
            net_menu_timers.countdown[0] = 12;
            SUB++;
            break;
        case 1:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            menu_dialog_open_message(62);
            MENU = 62;
            net_menu_timers.countdown[0] = 32;
            SUB++;
            break;
        case 2:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            SUB++;
            break;
        case 3:
            if (!menu_buttons_pressed(257))
                break;
            audio_play_player_sound(0, 3);
            RETRY = 1;
            SUB++;
            menu_dialog_request_close(MENU);
            net_menu_timers.countdown[0] = 12;
            break;
        case 4:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            menu_dialog_open_message(34);
            MENU = 34;
            net_menu_timers.countdown[0] = 152;
            SUB++;
            break;
        case 5:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            STATE = 1;
            SUB = CHOICE = 0;
            break;
        }
        break;
    case 100:
        switch (SUB) {
        case 0:
            menu_dialog_request_close(MENU);
            net_menu_timers.countdown[0] = 12;
            SUB++;
            CHOICE = 1;
            break;
        case 1:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            menu_dialog_open_with_cursor(63, (unsigned char *)&CHOICE);
            MENU = 63;
            net_menu_timers.countdown[0] = 32;
            SUB++;
            break;
        case 2:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            SUB++;
            break;
        case 3:
            menu_adjust_value_with_sound((unsigned char *)&CHOICE, 1, 2);
            if (!menu_buttons_pressed(257))
                break;
            audio_play_player_sound(0, 3);
            net_menu_timers.countdown[0] = 16;
            SUB++;
            break;
        case 4:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            if (CHOICE == 0) {
                screen_fade_out_start(0xff000000, 0, 20);
                net_menu_timers.countdown[0] = 20;
            } else {
                menu_dialog_request_close(MENU);
                net_menu_timers.countdown[0] = 12;
            }
            SUB++;
            break;
        case 5:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            if (CHOICE == 0)
                return -3;
            menu_dialog_open_message(34);
            MENU = 34;
            net_menu_timers.countdown[0] = 152;
            SUB++;
            break;
        case 6:
            if (--net_menu_timers.countdown[0] > 0)
                break;
            STATE = 1;
            CHOICE = 0;
            SUB = 0;
            RETRY = 1;
            break;
        }
        break;
    }
    return 0;
}

int vmu_save_flow_load_update(void)
{
    int result, i;

    switch (STATE) {
    case 0:
        data_0c309e08 = 1;
        save_profile_buffer.mode = 1;
        if (vmu_slot_disconnected == 0)
            STATE = 3;
        else
            STATE = 1;
        MENU = -1;
        RETRY = 0;
        break;
    case 1:
        if ((result = vmu_ready_slot_mask()) < 0)
            break;
        if (!(result & 1)) {
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
            SUB = 0;
            break;
        }
        if ((result = vmu_slot_flag32_mask()) < 0)
            break;
        else if (!(result & 1)) {
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
            SUB = 0;
            break;
        }
        STATE = 2;
        SUB = 0;
        break;
    case 2:
        if ((result = vmu_load_extra_image_step(0)) == 0) {
            for (i = 0; i < 8; i++) {
                if (net_profile_code[i] != save_profile_buffer.code[i]) {
                    if (RETRY == 0)
                        STATE = 99;
                    else
                        STATE = 100;
                    SUB = 0;
                    return 0;
                }
            }
            STATE = 3;
            SUB = 0;
            save_profile_pack_buffer();
            break;
        } else if (result == -1)
            break;
        else {
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
            SUB = 0;
        }
        break;
    case 3:
        if ((result = vmu_save_extra_image_step(0)) == 0) {
            vmu_slot_disconnected = 0;
            STATE = 4;
            data_0c309e08 = 0;
            save_profile_buffer.mode = 0;
            break;
        }
        if (result == -1)
            break;
        else {
            SUB = 0;
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
        }
        break;
    case 4:
        switch (SUB) {
        case 0:
            SUB++;
            menu_dialog_request_close(MENU);
            net_menu_countdown[0] = 12;
            break;
        case 1:
            if (--net_menu_countdown[0] > 0)
                break;
            return 1;
        }
        break;
    case 99:
        switch (SUB) {
        case 0:
            menu_dialog_open_message(62);
            MENU = 62;
            net_menu_countdown[0] = 32;
            SUB++;
            break;
        case 1:
            if (--net_menu_countdown[0] > 0)
                break;
            SUB++;
            break;
        case 2:
            if (!menu_buttons_pressed(257))
                break;
            audio_play_player_sound(0, 3);
            RETRY = 1;
            SUB++;
            menu_dialog_request_close(MENU);
            net_menu_countdown[0] = 12;
            break;
        case 3:
            if (--net_menu_countdown[0] > 0)
                break;
            STATE = 1;
            SUB = CHOICE = 0;
            break;
        }
        break;
    case 100:
        switch (SUB) {
        case 0:
            menu_dialog_open_with_cursor(63, (unsigned char *)&CHOICE);
            MENU = 63;
            net_menu_countdown[0] = 32;
            SUB++;
            CHOICE = 1;
            break;
        case 1:
            if (--net_menu_countdown[0] > 0)
                break;
            SUB++;
            break;
        case 2:
            menu_adjust_value_with_sound((unsigned char *)&CHOICE, 1, 2);
            if (!menu_buttons_pressed(257))
                break;
            audio_play_player_sound(0, 3);
            net_menu_countdown[0] = 16;
            SUB++;
            break;
        case 3:
            if (--net_menu_countdown[0] > 0)
                break;
            if (CHOICE == 0) {
                screen_fade_out_start(0xff000000, 0, 20);
                net_menu_countdown[0] = 20;
            } else {
                menu_dialog_request_close(MENU);
                net_menu_countdown[0] = 12;
            }
            SUB++;
            break;
        case 4:
            if (--net_menu_countdown[0] > 0)
                break;
            if (CHOICE == 0)
                return -3;
            STATE = 1;
            CHOICE = 0;
            SUB = 0;
            RETRY = 1;
            break;
        }
        break;
    }
    return 0;
}

int vmu_save_flow_reload_update(void)
{
    int result, i;

    switch (STATE) {
    case 0:
        MENU = -1;
        RETRY = 0;
        STATE = 1;
        if (vmu_slot_disconnected == 0)
            STATE = 3;
        else
            STATE = 1;
        break;
    case 1:
        if ((result = vmu_ready_slot_mask()) < 0)
            break;
        if (!(result & 1)) {
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
            SUB = 0;
            break;
        }
        if ((result = vmu_slot_flag32_mask()) < 0)
            break;
        else if (!(result & 1)) {
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
            SUB = 0;
            break;
        }
        STATE = 2;
        SUB = 0;
        break;
    case 2:
        if ((result = vmu_load_extra_image_step(0)) == 0) {
            for (i = 0; i < 8; i++) {
                if (net_profile_code[i] != save_profile_buffer.code[i]) {
                    if (RETRY == 0)
                        STATE = 99;
                    else
                        STATE = 100;
                    SUB = 0;
                    return 0;
                }
            }
            STATE = 3;
            SUB = 0;
            save_profile_pack_buffer();
            break;
        } else if (result == -1)
            break;
        else {
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
            SUB = 0;
        }
        break;
    case 3:
        if ((result = vmu_save_extra_image_step(0)) == 0) {
            STATE = 4;
            SUB = 0;
            vmu_slot_disconnected = 0;
            break;
        }
        if (result == -1)
            break;
        else {
            SUB = 0;
            if (RETRY == 0)
                STATE = 99;
            else
                STATE = 100;
        }
        break;
    case 4:
        switch (SUB) {
        case 0:
            if (MENU > 0) {
                menu_dialog_request_close(MENU);
                net_menu_countdown[0] = 12;
            } else
                net_menu_countdown[0] = 0;
            SUB++;
            break;
        case 1:
            if (--net_menu_countdown[0] > 0)
                break;
            return 1;
        }
        break;
    case 99:
        switch (SUB) {
        case 0:
            menu_dialog_open_message(62);
            MENU = 62;
            net_menu_countdown[0] = 32;
            SUB++;
            break;
        case 1:
            if (--net_menu_countdown[0] > 0)
                break;
            SUB++;
            break;
        case 2:
            if (!menu_buttons_pressed(257))
                break;
            audio_play_player_sound(0, 3);
            RETRY = 1;
            SUB++;
            menu_dialog_request_close(MENU);
            net_menu_countdown[0] = 12;
            break;
        case 3:
            if (--net_menu_countdown[0] > 0)
                break;
            STATE = 1;
            SUB = CHOICE = 0;
            break;
        }
        break;
    case 100:
        switch (SUB) {
        case 0:
            if (MENU > 0) {
                menu_dialog_request_close(MENU);
                net_menu_countdown[0] = 12;
            } else
                net_menu_countdown[0] = 0;
            SUB++;
            CHOICE = 1;
            break;
        case 1:
            if (--net_menu_countdown[0] > 0)
                break;
            menu_dialog_open_with_cursor(63, (unsigned char *)&CHOICE);
            MENU = 63;
            net_menu_countdown[0] = 32;
            SUB++;
            break;
        case 2:
            if (--net_menu_countdown[0] > 0)
                break;
            SUB++;
            break;
        case 3:
            menu_adjust_value_with_sound((unsigned char *)&CHOICE, 1, 2);
            if (!menu_buttons_pressed(257))
                break;
            audio_play_player_sound(0, 3);
            net_menu_countdown[0] = 16;
            SUB++;
            break;
        case 4:
            if (--net_menu_countdown[0] > 0)
                break;
            if (CHOICE == 0) {
                screen_fade_out_start(-1, 0, 20);
                net_menu_countdown[0] = 20;
                SUB++;
            } else {
                STATE = 1;
                SUB = CHOICE = 0;
                RETRY = 1;
            }
            break;
        case 5:
            if (--net_menu_countdown[0] > 0)
                break;
            return -3;
        }
        break;
    }
    return 0;
}

void vmu_poll_slot_disconnect(void)
{
    int mask;
    if ((mask = vmu_ready_slot_mask()) >= 0) {
        if (!(mask & 1))
            vmu_slot_disconnected = 1;
    }
}

void save_profile_copy_records_in(void)
{
    memcpy(data_0c30ab2e, vmu_profile_records, 68);
}

void save_profile_copy_records_out(void)
{
    memcpy(save_profile_records_transfer, net_receive_buffer.bytes, 68);
}

int save_profile_get_status_flag(void)
{
    return net_local_player_index;
}

void game_reset_flags_and_state(void)
{
    menu_dialog_open = 0;
    DAT_0c30efa4[0] = 0;
    object_system_reset_all();
}
