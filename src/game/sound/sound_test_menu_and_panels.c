/* @unit 0c0fc90c-0c0fd0e8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"

typedef ModelPartRgba Model;
typedef struct {
    signed char selected_track, previous_track, track_count, track;
    char pad4;
    signed char selected_bank, previous_bank;
} SoundTestMenu;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, accel;
    char pad64[0xa8 - 0x64];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Rgba colour;
    int model_count;
    Model *models[16];
    char pad104[0x41c - 0x104];
    SoundTestMenu menu;
};
extern int common_model_bank;
extern Vec3 sound_test_playback_digit_positions[4];
extern signed char sound_test_track_order[];
extern int rand(void);
extern int model_bank_bind_single_part(Model *, int, int, int);

void sound_test_init_track_order(int count)
{
    int i;
    for (i = 0; i < count; i++)
        sound_test_track_order[i] = i;
}

void sound_test_shuffle_track_order(int count, int first)
{
    int pass, i, choice;
    signed char value;

    sound_test_track_order[first] = 0;
    sound_test_track_order[0] = first;
    for (pass = 0; pass < 10; ++pass) {
        for (i = 1; i < count; ++i) {
            choice = rand() % count;
            if (choice != 0 && choice != i) {
                value = sound_test_track_order[choice];
                sound_test_track_order[choice] = sound_test_track_order[i];
                sound_test_track_order[i] = value;
            }
        }
    }
}

int sound_test_find_next_track(int count, int wanted)
{
    int i = 0;
    signed char *current = sound_test_track_order;
    signed char *next = current;
    ++next;

    if (--count > 0) {
        do {
            if (*current == wanted)
                return *next;
            ++next;
            ++current;
        } while (++i < count);
    }
    return -1;
}

/* Draw a two-digit number into model slots 0-1 (which 0) or 2-3 (which 1). */
#define DIGITS_BODY(m_expr, p_expr)                                          \
    for (n = 2; n > 0; n--) {                                                \
        d = v / div;                                                         \
        v = v % div;                                                         \
        div /= 10;                                                           \
        model_bank_bind_single_part((m_expr), 0, d + 40, common_model_bank); \
        p = (m_expr);                                                        \
        p->position = (p_expr);                                              \
        if (d == 0) {                                                        \
            if (lead == 1)                                                   \
                p->active = 1;                                               \
            else if (n == 1)                                                 \
                p->active = 1;                                               \
            else                                                             \
                p->active = 1;                                               \
        } else {                                                             \
            lead = 1;                                                        \
            p->active = 1;                                                   \
        }                                                                    \
    }

void sound_test_playback_draw_digits(Obj *e, int value, int which)
{
    int v = value;
    int div = 10, lead = 0, n, d;
    Model *p;
    if (which == 0) {
        DIGITS_BODY(e->models[n - 1], sound_test_playback_digit_positions[n - 1])
    } else {
        DIGITS_BODY((e->models + 2)[n - 1], (sound_test_playback_digit_positions + 2)[n - 1])
    }
}


extern void *object_create_with_initializer(int, int, int);
extern void ui_object_apply_perspective_scale(Obj *);
extern const int sound_test_bank_order[], sound_test_bank_label_models[],
    sound_test_bank_sublabel_models[];

void sound_test_track_digits_update(Obj *e)
{
    SoundTestMenu *menu = &e->owner->menu;
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
        /* fall through */
    case 1:
        if (e->owner->enabled == 1)
            e->enabled = 1;
        else
            e->enabled = 0;
        sound_test_playback_draw_digits(e, menu->track_count, 0);
        sound_test_playback_draw_digits(e, menu->selected_track + 1, 1);
        break;
    }
}

void *sound_test_track_digits_spawn(Obj *owner)
{
    Obj *e;
    if ((e = object_create_with_initializer(8, 0, 4)) != 0) {
        e->id = -1;
        e->callback = sound_test_track_digits_update;
        e->owner = owner;
        return e;
    }
    return 0;
}

void sound_test_bank_labels_update(Obj *e)
{
    SoundTestMenu *menu = &e->owner->menu;
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->position.z = 2.0f;
        ui_object_apply_perspective_scale(e);
        /* fall through */
    case 1:
        if (sound_test_bank_label_models[sound_test_bank_order[menu->selected_bank]] != -1) {
            e->models[0]->active = 1;
            model_bank_bind_single_part(
                e->models[0], 0,
                sound_test_bank_label_models[sound_test_bank_order[menu->selected_bank]],
                common_model_bank);
        } else {
            e->models[0]->active = 0;
        }
        if (sound_test_bank_sublabel_models[sound_test_bank_order[menu->selected_bank]] != -1) {
            e->models[1]->active = 1;
            model_bank_bind_single_part(
                e->models[1], 0,
                sound_test_bank_sublabel_models[sound_test_bank_order[menu->selected_bank]],
                common_model_bank);
        } else {
            e->models[1]->active = 0;
        }
        if (e->owner->enabled == 1)
            e->enabled = 1;
        else
            e->enabled = 0;
        break;
    }
}

void sound_test_bank_labels_spawn(Obj *owner)
{
    Obj *e;
    if ((e = object_create_with_initializer(8, 0, 2)) != 0) {
        e->id = -1;
        e->callback = sound_test_bank_labels_update;
        e->owner = owner;
    }
}

typedef struct {
    int a, b;
} SoundEntry;
extern SoundEntry sound_test_track_table[][48];
extern Rgba sound_test_color_clear, sound_test_color_white;
extern void interp_float4_linear(Rgba *, Rgba *, Rgba *, int, int, int);
extern signed char hidden_character_unlock_level;
extern int mode_menu_find_pad_pressed(int);
extern int menu_cursor_step_h_wrap_bank0(int, int);
extern int sound_test_play_indexed_resource(int);
extern void audio_play_mode_sound_set(int, int, int, int);
extern void audio_reset_upper_driver_channels(void);
extern int mode_menu_any_pad_held(int);

void sound_test_refresh_track_count(Obj *e)
{
    SoundTestMenu *s = &e->menu;
    int i, bank;
    SoundEntry *row;
    i = 0;
    bank = sound_test_bank_order[s->selected_bank];
    s->track_count = 0;
    row = sound_test_track_table[bank];
    for (;;) {
        SoundEntry *entry = &row[i];
        if (entry->a == -1 && entry->b == -1)
            break;
        s->track_count++;
        i++;
    }
    if (0U) {
        s->track_count = i;
    }
    if (s->selected_track >= s->track_count)
        s->selected_track = s->track_count - 1;
}

void sound_test_bank_menu_update(Obj *e)
{
    SoundTestMenu *s = &e->menu;
    int limit, page;
    SoundEntry *row;
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->position.z = 2.0f;
        ui_object_apply_perspective_scale(e);
        s->selected_bank = 0;
        s->previous_bank = 99;
        model_bank_bind_single_part(e->models[0], 0, 2, common_model_bank);
        model_bank_bind_single_part(e->models[10], 0, 21, common_model_bank);
        model_bank_bind_single_part(e->models[11], 0, 22, common_model_bank);
        sound_test_bank_labels_spawn(e);
        sound_test_track_digits_spawn(e);
        sound_test_refresh_track_count(e);
        /* fall through */
    case 1:
        if (e->owner->timer != 1) {
            goto hide;
        }
        limit = hidden_character_unlock_level + 13;
        if (mode_menu_find_pad_pressed(0x200)) {
            --s->selected_bank;
            if (s->selected_bank < 0)
                s->selected_bank = limit;
            sound_test_refresh_track_count(e);
        } else if (mode_menu_find_pad_pressed(0x80)) {
            ++s->selected_bank;
            if (s->selected_bank > limit)
                s->selected_bank = 0;
            sound_test_refresh_track_count(e);
        }
        if (0U) {
            s->selected_bank = limit;
            s->selected_bank = limit;
        }
        if (0U) {
            s->selected_bank = limit;
            s->selected_bank = limit;
        }
        page = sound_test_bank_order[s->selected_bank];
        if (mode_menu_find_pad_pressed(0xc00)) {
            s->selected_track =
                menu_cursor_step_h_wrap_bank0(s->selected_track, s->track_count - 1);
        } else if (mode_menu_find_pad_pressed(0x100)) {
            if (s->previous_bank != s->selected_bank) {
                s->previous_bank = s->selected_bank;
                sound_test_play_indexed_resource(page);
            }
            audio_play_mode_sound_set(sound_test_track_table[page][s->selected_track].a, 0, page,
                                      0);
        } else if (mode_menu_find_pad_pressed(0x40)) {
            audio_reset_upper_driver_channels();
        }
        e->enabled = 1;
        if (mode_menu_any_pad_held(0x800))
            model_bank_bind_single_part(e->models[5], 0, 28, common_model_bank);
        else
            model_bank_bind_single_part(e->models[5], 0, 32, common_model_bank);
        if (mode_menu_any_pad_held(0x100))
            model_bank_bind_single_part(e->models[6], 0, 29, common_model_bank);
        else
            model_bank_bind_single_part(e->models[6], 0, 33, common_model_bank);
        if (mode_menu_any_pad_held(0x40))
            model_bank_bind_single_part(e->models[7], 0, 30, common_model_bank);
        else
            model_bank_bind_single_part(e->models[7], 0, 34, common_model_bank);
        if (mode_menu_any_pad_held(0x400))
            model_bank_bind_single_part(e->models[8], 0, 31, common_model_bank);
        else
            model_bank_bind_single_part(e->models[8], 0, 35, common_model_bank);
        row = (SoundEntry *)((char *)sound_test_track_table +
                             page * (int)sizeof(sound_test_track_table[0]));
        (void)&row;
        if (row[s->selected_track].b != -1) {
            model_bank_bind_single_part(e->models[12], 0, row[s->selected_track].b,
                                        common_model_bank);
            e->models[12]->active = 1;
            e->models[12]->flags |= 0x400;
            interp_float4_linear(&e->models[12]->color, &sound_test_color_white,
                                 &sound_test_color_clear, e->delay, 10, 0);
            if (e->delay == 0) {
                row = (SoundEntry *)((char *)sound_test_track_table +
                                     page * (int)sizeof(sound_test_track_table[0]));
                (void)&row;
                if (row[s->previous_track].b != -1)
                    model_bank_bind_single_part(e->models[12], 0, row[s->previous_track].b,
                                                common_model_bank);
                e->models[12]->flags |= 0x400;
                interp_float4_linear(&e->models[12]->color, &sound_test_color_clear,
                                     &sound_test_color_white, e->delay, 10, 0);
            }
        } else {
            e->models[12]->active = 0;
        }
        if (s->previous_track != s->selected_track) {
            if (++e->delay > 10) {
                e->delay = 0;
                s->previous_track = s->selected_track;
            }
        }
        if (0U)
            model_bank_bind_single_part(e->models[12], 0, 0, 1);
        break;
    hide:
        e->enabled = 0;
        break;
    }
}
