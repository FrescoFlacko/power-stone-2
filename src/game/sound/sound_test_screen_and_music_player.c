/* @unit 0c0fd0e8-0c0fe108 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPartRgba Model;
typedef struct {
    signed char state, choice, previous, count, repeat, random;
} MusicMenu;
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
    Vec3 base;
    int counter[1];
    char pad5c[0xa8 - 0x5c];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Rgba colour;
    int model_count;
    Model *models[16];
    char pad104[0x41c - 0x104];
    MusicMenu menu;
};
typedef struct {
    int stream_id;
    int sprite_id;
} TrackEntry;

extern int common_model_bank;
extern Vec3 sound_test_clock_digit_positions[6];
extern Vec3 sound_test_turntable_base_position[], sound_test_turntable_arm_position[];
extern Ang3 sound_test_turntable_rotation[];
extern int sound_test_turntable_wobble_speed[], sound_test_turntable_spin_speed[];
extern float sound_test_turntable_wobble_degrees[];
extern Rgba sound_test_color_clear, sound_test_color_white;
extern TrackEntry sound_test_tracks[];

extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void ui_object_apply_perspective_scale(Obj *);
extern int adxt_stream_get_time_real(int);
extern float math_sin_angle16(int);
extern int menu_cursor_step_h_wrap_bank0(int, int);
extern void sound_test_init_track_order(int);
extern void sound_test_shuffle_track_order(int, int);
extern int sound_test_find_next_track(int, int);
extern void adxt_play_track_from_entry(int, int);
extern void adxt_stop_entry_channel(int);
extern void adxt_stream_resume_channel(int);
extern void adxt_stream_pause_channel(int);
extern int adxt_stream_is_completed(int);
extern int mode_menu_find_pad_pressed(int);
extern int mode_menu_any_pad_held(int);
extern void interp_float4_linear(Rgba *, Rgba *, Rgba *, int, int, int);

extern Vec3 sound_test_selection_digit_positions[4];
extern Vec3 sound_test_cursor_slot_positions[];
extern Rgba sound_test_cursor_colors[2];
extern int sound_test_cursor_blink_frames[2];
extern int sound_test_cursor_label_max_index[];
extern int sound_test_cursor_label_models[];
extern int menu_backdrop_model_bank;
extern void sound_test_bank_menu_update(Obj *);
extern int menu_cursor_step_v_wrap_bank0(int, int);
extern void audio_play_player_sound(int, int);
extern void option_menu_enter_main(void);
void sound_test_selection_draw_digits(Obj *e, int v, int which);
void sound_test_track_menu_create(Obj *owner);
void sound_test_selection_digits_tick(Obj *e);

void sound_test_track_menu_create(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 1, 20)) != 0) {
        o->id = -1;
        o->callback = sound_test_bank_menu_update;
        o->owner = owner;
    }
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

void sound_test_selection_draw_digits(Obj *e, int value, int which)
{
    int v = value;
    int div = 10, lead = 0, n, d;
    Model *p;
    if (which == 0) {
        DIGITS_BODY(e->models[n - 1], sound_test_selection_digit_positions[n - 1])
    } else {
        DIGITS_BODY((e->models + 2)[n - 1], (sound_test_selection_digit_positions + 2)[n - 1])
    }
}

void sound_test_selection_digits_tick(Obj *e)
{
    signed char *menu = &e->owner->menu.state;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
    case 1:
        if (e->owner->enabled == 1) {
            e->enabled = 1;
        } else {
            e->enabled = 0;
        }
        sound_test_selection_draw_digits(e, menu[3], 0);
        sound_test_selection_draw_digits(e, menu[1] + 1, 1);
        break;
    }
}

void *sound_test_visualizer_create(Obj *owner);
void sound_test_clock_draw_digits(Obj *e, int value, int which);
void sound_test_clock_tick(Obj *e);
void *sound_test_clock_create(Obj *owner);
void sound_test_turntable_tick(Obj *e);
void sound_test_turntable_create(Obj *owner);
void sound_test_music_player_tick(Obj *e);
void sound_test_music_player_create(Obj *owner);

void *sound_test_visualizer_create(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 0, 4)) != 0) {
        o->id = -1;
        o->callback = sound_test_selection_digits_tick;
        o->owner = owner;
        return o;
    }
    return 0;
}

#undef DIGITS_BODY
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

void sound_test_clock_draw_digits(Obj *e, int value, int which)
{
    int v = value;
    int div = 10, lead = 0, n, d;
    Model *p;
    switch (which) {
    case 0:
        DIGITS_BODY(e->models[n - 1], sound_test_clock_digit_positions[n - 1])
        break;
    case 1:
        DIGITS_BODY((e->models + 2)[n - 1], (sound_test_clock_digit_positions + 2)[n - 1])
        break;
    case 2:
        DIGITS_BODY(e->models[n + 4 - 1], sound_test_clock_digit_positions[n + 4 - 1])
        break;
    }
}

void sound_test_clock_tick(Obj *e)
{
    int timer, seconds, minutes, hundredths;
    MusicMenu *parent = &e->owner->menu;
    int *cnt;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
        cnt = e->counter;
        *cnt = 0;
    case 1:
        if (e->owner->enabled == 1)
            e->enabled = 1;
        else
            e->enabled = 0;
        cnt = e->counter;
        if (parent->state == 1)
            (*cnt)++;
        else
            *cnt = 0;
        timer = adxt_stream_get_time_real(1);
        seconds = timer / 100;
        timer = timer % 100;
        minutes = (seconds / 60) % 60;
        seconds = seconds % 60;
        sound_test_clock_draw_digits(e, timer, 0);
        sound_test_clock_draw_digits(e, seconds, 1);
        sound_test_clock_draw_digits(e, minutes, 2);
        break;
    }
}

void *sound_test_clock_create(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 0, 6)) != 0) {
        o->id = -1;
        o->callback = sound_test_clock_tick;
        o->owner = owner;
        return o;
    }
    return 0;
}

void sound_test_turntable_tick(Obj *e)
{
    MusicMenu *parent = &e->owner->menu;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->base = sound_test_turntable_base_position[0];
        e->rotation = sound_test_turntable_rotation[0];
        model_bank_bind_part_origin(e->models[0], 0, 26, common_model_bank);
        model_bank_bind_part_origin(e->models[1], 0, 27, common_model_bank);
        e->models[1]->flags |= 1024;
        e->frame = 0;
    case 1:
        e->models[1]->position = sound_test_turntable_arm_position[0];
        if (e->owner->enabled == 1)
            e->enabled = 1;
        else
            e->enabled = 0;
        e->position = e->base;
        ui_object_apply_perspective_scale(e);
        switch (e->subphase) {
        case 0:
            if (parent->state == 1)
                e->subphase++;
            break;
        case 1:
            if (!parent->state)
                e->subphase = 3;
            else if (e->frame < 32) {
                e->frame += 4;
                if (e->frame >= 32) {
                    e->frame = 32;
                    e->subphase++;
                }
            }
            break;
        case 2:
            if (!parent->state)
                e->subphase = 3;
            break;
        case 3:
            if (parent->state == 1)
                e->subphase = 1;
            else if (e->frame > 0) {
                e->frame--;
                if (e->frame <= 0) {
                    e->frame = 0;
                    e->subphase = 0;
                }
            }
            break;
        }
        if (e->subphase) {
            e->models[0]->rotation.y +=
                (float)sound_test_turntable_spin_speed[0] * ((float)e->frame / 32.0f);
            e->models[1]->rotation.y =
                (int)((sound_test_turntable_wobble_degrees[0] * math_sin_angle16(e->timer)) *
                          65536.0f / 360.0f +
                      0.5f) &
                0xffff;
            e->timer += (float)sound_test_turntable_wobble_speed[0] * ((float)e->frame / 32.0f);
            e->models[1]->color.alpha = (float)e->frame / 32.0f;
        } else {
            e->models[1]->color.alpha = 0.0f;
        }
        break;
    }
}

void sound_test_turntable_create(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 0, 2)) != 0) {
        o->id = -1;
        o->callback = sound_test_turntable_tick;
        o->owner = owner;
    }
}

void sound_test_music_player_tick(Obj *e)
{
    MusicMenu *menu = &e->menu;
    int i, choice, next;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->position.z = 2.0f;
        ui_object_apply_perspective_scale(e);
        menu->repeat = 0;
        model_bank_bind_single_part(e->models[0], 0, 1, common_model_bank);
        i = 0;
        while (1) {
            if (sound_test_tracks[i].stream_id == -1 && sound_test_tracks[i].sprite_id == -1)
                break;
            menu->count++;
            i++;
        }
        sound_test_turntable_create(e);
        sound_test_visualizer_create(e);
        sound_test_clock_create(e);
    case 1:
        if (!e->owner->timer) {
            choice = menu_cursor_step_h_wrap_bank0(menu->choice, menu->count - 1);
            if (choice != menu->choice) {
                sound_test_init_track_order(menu->count);
                if (menu->random == 1)
                    sound_test_shuffle_track_order(menu->count, choice);
                switch (menu->state) {
                case 0:
                    menu->choice = choice;
                    break;
                case 1:
                    menu->state = 1;
                    menu->choice = choice;
                    adxt_play_track_from_entry(sound_test_tracks[menu->choice].stream_id,
                                               menu->repeat);
                    break;
                case 2:
                    menu->choice = choice;
                    menu->state = 2;
                    adxt_stream_resume_channel(1);
                    adxt_stop_entry_channel(117);
                    adxt_play_track_from_entry(sound_test_tracks[menu->choice].stream_id,
                                               menu->repeat);
                    adxt_stream_pause_channel(1);
                    break;
                }
            }
            if (mode_menu_find_pad_pressed(256)) {
                switch (menu->state) {
                case 0:
                    menu->state = 1;
                    menu->choice = choice;
                    sound_test_init_track_order(menu->count);
                    if (menu->random == 1)
                        sound_test_shuffle_track_order(menu->count, menu->choice);
                    adxt_play_track_from_entry(sound_test_tracks[menu->choice].stream_id,
                                               menu->repeat);
                    break;
                case 1:
                    menu->state = 2;
                    adxt_stream_pause_channel(1);
                    break;
                case 2:
                    menu->state = 1;
                    adxt_stream_resume_channel(1);
                    break;
                }
            }
            if (adxt_stream_is_completed(1)) {
                if (menu->repeat) {
                    menu->state = 1;
                    adxt_play_track_from_entry(sound_test_tracks[menu->choice].stream_id,
                                               menu->repeat);
                } else {
                    if (menu->random == 1) {
                        next = sound_test_find_next_track(menu->count, menu->choice);
                        if (next == -1) {
                            menu->state = 0;
                            adxt_stream_resume_channel(1);
                            adxt_stop_entry_channel(117);
                        } else {
                            menu->choice = next;
                            adxt_play_track_from_entry(sound_test_tracks[menu->choice].stream_id,
                                                       menu->repeat);
                        }
                    } else {
                        if (menu->choice < menu->count - 1) {
                            menu->choice++;
                            adxt_play_track_from_entry(sound_test_tracks[menu->choice].stream_id,
                                                       menu->repeat);
                        } else {
                            menu->state = 0;
                            menu->choice = 0;
                            adxt_stream_resume_channel(1);
                            adxt_stop_entry_channel(117);
                        }
                    }
                }
            }
            if (mode_menu_find_pad_pressed(64)) {
                adxt_stream_resume_channel(1);
                menu->state = 0;
                adxt_stop_entry_channel(117);
            }
            if (mode_menu_find_pad_pressed(512))
                menu->repeat = 1 - menu->repeat;
            if (mode_menu_find_pad_pressed(128)) {
                menu->random = 1 - menu->random;
                if (menu->random) {
                    sound_test_init_track_order(menu->count);
                    sound_test_shuffle_track_order(menu->count, menu->choice);
                }
            }
            e->enabled = 1;
            if (mode_menu_any_pad_held(2048))
                model_bank_bind_single_part(e->models[5], 0, 28, common_model_bank);
            else
                model_bank_bind_single_part(e->models[5], 0, 32, common_model_bank);
            if (mode_menu_any_pad_held(256))
                model_bank_bind_single_part(e->models[6], 0, 29, common_model_bank);
            else
                model_bank_bind_single_part(e->models[6], 0, 33, common_model_bank);
            if (mode_menu_any_pad_held(64))
                model_bank_bind_single_part(e->models[7], 0, 30, common_model_bank);
            else
                model_bank_bind_single_part(e->models[7], 0, 34, common_model_bank);
            if (mode_menu_any_pad_held(1024))
                model_bank_bind_single_part(e->models[8], 0, 31, common_model_bank);
            else
                model_bank_bind_single_part(e->models[8], 0, 35, common_model_bank);
            if (menu->repeat)
                model_bank_bind_single_part(e->models[9], 0, 38, common_model_bank);
            else
                model_bank_bind_single_part(e->models[9], 0, 36, common_model_bank);
            if (menu->random)
                model_bank_bind_single_part(e->models[10], 0, 39, common_model_bank);
            else
                model_bank_bind_single_part(e->models[10], 0, 37, common_model_bank);
            if (sound_test_tracks[menu->choice].sprite_id != -1) {
                model_bank_bind_single_part(
                    e->models[11], 0, sound_test_tracks[menu->choice].sprite_id, common_model_bank);
                e->models[11]->active = 1;
                e->models[11]->flags |= 1024;
                interp_float4_linear(&e->models[11]->color, &sound_test_color_white,
                                     &sound_test_color_clear, e->delay, 10, 0);
                if (!e->delay) {
                    if (sound_test_tracks[menu->previous].sprite_id != -1) {
                        model_bank_bind_single_part(e->models[11], 0,
                                                    sound_test_tracks[menu->previous].sprite_id,
                                                    common_model_bank);
                    }
                    e->models[11]->flags |= 1024;
                    interp_float4_linear(&e->models[11]->color, &sound_test_color_clear,
                                         &sound_test_color_white, e->delay, 10, 0);
                }
            } else {
                e->models[11]->active = 0;
            }
            if (menu->previous != menu->choice) {
                if (++e->delay > 10) {
                    e->delay = 0;
                    menu->previous = menu->choice;
                }
            }
        } else {
            e->enabled = 0;
        }
        break;
    }
}

void sound_test_music_player_create(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 1, 20)) != 0) {
        o->id = -1;
        o->callback = sound_test_music_player_tick;
        o->owner = owner;
    }
}

void sound_test_cursor_label_tick(Obj *e)
{
    void (*fade)(Rgba *, Rgba *, Rgba *, int, int, int);
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->position.z = 2.0f;
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->models[0], 0, 0, common_model_bank);
        model_bank_bind_single_part(e->models[3], 0, 3, common_model_bank);
        model_bank_bind_single_part(e->models[1], 0, 0, menu_backdrop_model_bank);
        e->models[3]->flags = 1567;
    case 1:
        e->models[3]->position = sound_test_cursor_slot_positions[e->owner->timer];
        fade = interp_float4_linear;
        if (e->index < sound_test_cursor_blink_frames[0]) {
            fade(&e->models[3]->color, &sound_test_cursor_colors[0], &sound_test_cursor_colors[1],
                 e->index, sound_test_cursor_blink_frames[0], 0);
        } else {
            fade(&e->models[3]->color, &sound_test_cursor_colors[1], &sound_test_cursor_colors[0],
                 e->index, sound_test_cursor_blink_frames[1], sound_test_cursor_blink_frames[0]);
        }
        if (++e->index > sound_test_cursor_label_max_index[0])
            e->index = 0;
        model_bank_bind_single_part(
            e->models[2], 0, sound_test_cursor_label_models[e->owner->timer], common_model_bank);
        e->models[2]->flags |= 1024;
        fade(&e->models[2]->color, &sound_test_color_white, &sound_test_color_clear, e->delay, 10,
             0);
        if (!e->delay) {
            model_bank_bind_single_part(e->models[2], 0, sound_test_cursor_label_models[e->frame],
                                        common_model_bank);
            e->models[2]->flags |= 1024;
            fade(&e->models[2]->color, &sound_test_color_clear, &sound_test_color_white, e->delay,
                 10, 0);
        }
        if (e->frame != e->owner->timer) {
            if (++e->delay > 10) {
                e->delay = 0;
                e->frame = e->owner->timer;
            }
        }
        break;
    }
}

void sound_test_cursor_label_create(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 1, 20)) != 0) {
        o->id = -1;
        o->callback = sound_test_cursor_label_tick;
        o->owner = owner;
    }
}

void sound_test_root_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        sound_test_music_player_create(e);
        sound_test_track_menu_create(e);
        sound_test_cursor_label_create(e);
    case 1:
        e->timer = menu_cursor_step_v_wrap_bank0(e->timer, 2);
        if (mode_menu_find_pad_pressed(257) && e->timer == 2) {
            audio_play_player_sound(0, 3);
            adxt_stream_resume_channel(1);
            adxt_stop_entry_channel(117);
            option_menu_enter_main();
        }
        break;
    }
}

Obj *sound_test_root_create(void)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 0, 0)) != 0) {
        o->id = -1;
        o->callback = sound_test_root_tick;
        sound_test_root_tick(o);
        return o;
    }
    return 0;
}
