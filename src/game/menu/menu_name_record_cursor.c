/* @unit 0c014500-0c0147d4 @fill 00 -extra=a=400 */
#include "ps2_menu.h"
#include "ps2_text.h"
#include "ps2_math.h"

typedef NameEntryRecord NameRecord;

extern NameRecord name_entry_records[];
extern const Vec4 name_entry_choice_cursor_positions[];
extern signed char name_entry_choice;
extern signed char name_entry_state;
extern signed char name_entry_scroll;
extern char net_entered_peer_id[];
extern char net_profile_comment[];

extern void font_text_set_palette(int);
extern void font_ascii_to_sjis_string(const char *, char *);
extern void font_text_queue_append_string(float, float, float, char *);
extern char *strncpy(char *, const char *, unsigned int);
extern char *strcpy(char *, const char *);
extern unsigned int strlen(const char *);
extern int menu_tick_sprite_scale_pulse(MenuCursorSprite *sprite);
extern float math_sin_angle16(int angle);

void menu_name_record_cursor_update(MenuCursorSprite *sprite)
{
    char buffer[32];
    int i;

    if (sprite->variant == 0) {
        font_text_set_palette(0);
        font_ascii_to_sjis_string(net_entered_peer_id, buffer);
        font_text_queue_append_string(118.0f, 210.0f, 638.0f, buffer);
        font_text_set_palette(0);
        strncpy(buffer, net_profile_comment, 24);
        buffer[24] = 0;
        font_text_queue_append_string(46.0f, 301.0f, 638.0f, buffer);
        if ((int)strlen(net_profile_comment) > 24) {
            strcpy(buffer, net_profile_comment + 24);
            font_text_queue_append_string(46.0f, 331.0f, 638.0f, buffer);
        }
        font_text_set_palette(0);
        for (i = 0; i < 3; i++) {
            font_text_queue_append_string(380.0f, (float)i * 59.0f + 212.0f, 638.0f,
                                          name_entry_records[name_entry_scroll + i].name);
            font_text_queue_append_string(412.0f, (float)i * 59.0f + 236.0f, 638.0f,
                                          name_entry_records[name_entry_scroll + i].comment);
        }
    }
    sprite->visible =
        (float)sprite->variant == name_entry_choice_cursor_positions[name_entry_choice].z ? 1 : 0;
    sprite->x = ((const float *)name_entry_choice_cursor_positions)[name_entry_choice * 4];
    sprite->y = name_entry_choice_cursor_positions[name_entry_choice].y;
    if (sprite->step < 3 && name_entry_state && name_entry_choice == 2 ||
        sprite->step < 3 && name_entry_state && name_entry_choice == 3) {
        sprite->step = 3;
        sprite->transition = 0;
        sprite->transition_timer = 0;
    }
    switch (sprite->step) {
    case 0:
        sprite->x = -154.0f;
        sprite->flags |= 0x200;
        sprite->red = sprite->green = sprite->blue = 0.5f;
        sprite->phase = 0;
        ++sprite->step;
        /* fall through */
    case 1:
        ++sprite->phase;
        sprite->alpha = 0.5f + 0.5f * math_sin_angle16((int)sprite->phase * 2048);
        if (--sprite->delay <= 0) {
            sprite->flags &= 0xfbff;
            sprite->delay = 60;
            ++sprite->step;
        }
        break;
    case 2:
        ++sprite->phase;
        sprite->red = sprite->green = sprite->blue =
            0.5f + 0.5f * math_sin_angle16((int)sprite->phase * 2048);
        break;
    case 3:
        if ((signed char)menu_tick_sprite_scale_pulse(sprite))
            ++sprite->state;
        break;
    }
}
