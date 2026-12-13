/* @unit 0c05c5f0-0c05d1a0 @fill 00 -extra=a=400 */
#include "ps2_main_state.h"
#include "ps2_menu.h"
#include "ps2_actor.h"
extern unsigned char scene_state_mode4[];
extern signed char scene_audio_enabled;
extern signed char game_settings_audio_duck;
extern signed char game_mode;
extern GamePlayer player_table[];
typedef struct {
    unsigned char v;
} Byte542237;
extern Byte542237 current_stage;
extern char result_text_buffer[];
extern signed char game_settings_event_mode;
extern int data_0c542408;
extern int result_player_states;
extern int data_0c54240c;
extern int data_0c5423cc;
extern signed char data_0c5423c4[];
typedef struct CanonSave_BackupInfo {
    signed char title[18]; /* +0x00 */
} CanonSave_BackupInfo;
#ifndef CANON_DEF_CanonAnimStep
#define CANON_DEF_CanonAnimStep
typedef struct CanonAnimStep CanonAnimStep;
struct CanonAnimStep {
    signed char frames; /* +0x00 */
    signed char anim; /* +0x01 */
    unsigned char next; /* +0x02 */
};
#endif
typedef struct CanonActor {
    unsigned char _l3p0[0x2];
    unsigned char kind; /* +0x02 */
    unsigned char _l3p1[0x3711];
    unsigned char active_3714; /* +0x3714 */
    unsigned char _l3p2[0x4];
    unsigned char team; /* +0x3719 */
    unsigned char _l3p3[0x6];
    unsigned char busy; /* +0x3720 */
} CanonActor;
typedef struct CanonMenu_Menu {
    unsigned char _l3p0[0x4];
    CanonAnimStep mode; /* +0x04 */
    unsigned char _l3p1[0x1];
    unsigned char row; /* +0x08 */
} CanonMenu_Menu;
typedef struct AutoS_FUN_0c05cdc0_p {
    unsigned char _p0[5];
    unsigned char f_5;
    unsigned char _p1[1];
    unsigned char f_7;
    unsigned char _p2[12];
    short f_14;
    unsigned char _p3[326];
    int f_15c;
} AutoS_FUN_0c05cdc0_p;
typedef struct AutoS_FUN_0c05cba4_mode {
    unsigned char _p0[5];
    unsigned char f_5;
    unsigned char f_6;
    unsigned char f_7;
    unsigned char _p1[10];
    short f_12;
    unsigned char _p2[328];
    int f_15c;
} AutoS_FUN_0c05cba4_mode;
typedef struct AutoS_FUN_0c05ca80_mode {
    unsigned char _p0[5];
    unsigned char f_5;
    unsigned char f_6;
    unsigned char f_7;
    unsigned char f_8;
    unsigned char _p1[11];
    short f_14;
    unsigned char _p2[326];
    int f_15c;
} AutoS_FUN_0c05ca80_mode;
extern const int attract_demo_character_ids[];
extern char mode_text_entries[];
extern const char mode_page_number_format[];
extern void (*const mode_flow_phase_handlers[])(void);
extern char mode_record_label_rows_single_a[];
extern char mode_record_label_rows_single_b[];
extern char mode_record_label_rows_multi_a[];
extern char mode_record_label_rows_multi_b[];
extern char mode_record_label_rows_four_a[];
extern char mode_record_label_rows_four_b[];
typedef struct {
    float x, y, z, scale, spacing, width, height;
} GlyphLayout;
typedef struct {
    signed char text[23];
} ModeText;
extern const GlyphLayout attract_demo_url_layout;
extern const ModeText attract_demo_url_text;
void text_glyph_queue_string(GlyphLayout *, int);
void object_system_reset_all(void);
int audio_restore_requested_stereo_volume(void);
int audio_duck_stereo_volume(void);
int audio_mute_stereo_volume(void);
int runtime_sprintf(char *, const char *, ...);
int audio_play_player_sound(int, int);
void scene_fade_start(int);
#define B(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define SB(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
int audio_reset_playback_state(void);
void resource_scene_bank_dispatch(int);
void *memset(void *, int, unsigned int);
void screen_fade_out_start(int, int, int);
void screen_fade_in_start(int, signed char, signed char);
void audio_play_default_effect(int);
void glow_start_stage_sequence(void);
void glow_load_stage_model_set(void);
void object_list_update_all(int);
void anim_blend_object_list_poses(int);
int anim_list_compose_model_channels(int);
void camera_all_slots_reset_defaults(void);
int stage_light_fog_apply_scene_mode(int, int);
void adxt_play_track_from_entry(int, int);
void menu_spawn_eight_model_layers(void);
#define B_8(p, o) (*(signed char *)((char *)(p) + (o)))
#define U(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
extern int rand(void);
extern void player_init_present_slots(void);
extern void difficulty_rank_reset_base(void);
extern void round_stage_main_dispatch(void);
extern void effect_screen_bars_create(int);
void credit_counter_queue_glyph_row(const char *, int);
typedef struct {
    char prefix[20];
    unsigned short flags;
    char tail[18];
} InputRecord;
extern MenuPad player_pad_inputs[];
#define player_pad_inputs ((InputRecord *)player_pad_inputs) /* this unit's view */
typedef struct {
    volatile signed char mode, state, phase;
} Mode;
typedef struct {
    char pad[4];
    Mode mode;
} Control;
void mode_state_save_restore(void);
void mode_records_display_phase(void);
void mode_prompt_text_draw(void);
void mode_record_entries_text_draw(void);
void mode_record_entries_label_draw(void);
int input_any_start_pressed(void);
int mode_start_press_return(void);

typedef struct {
    char pad0[4];
    char flag4;
    signed char phase, step, flag7, flag8;
    char pad9[9];
    short timer;
    char pad20[0x161 - 20];
    signed char mode;
    char pad162[0x2a6 - 0x162];
    signed char override_mode;
} Flow;
extern SceneState scene_state;
#define scene_state ((Flow *)&scene_state) /* this unit's view */

typedef struct {
    unsigned int value;
    unsigned int f4;
    unsigned int f8;
    unsigned int f12;
} RecordEntry;

typedef struct {
    char pad0[40];
    RecordEntry entries[4];
    char pad68[108 - 104];
    int f108;
    int f112;
} RecordTable;
extern CreditBoard credit_board;
#define credit_board ((RecordTable *)&credit_board) /* this unit's view */

void mode_text_queue_at_cell(float x, float z, int text)
{
    float scale = 16.0f;
    GlyphLayout layout;
    GlyphLayout *dst = &layout;
    int hold = text;
    z *= scale;
    dst->x = x * scale;
    dst->y = 12.0f;
    dst->z = z;
    dst->scale = scale;
    dst->spacing = 0.0f;
    dst->width = dst->height = 1.0f;
    text_glyph_queue_string(dst, hold);
}

void mode_flow_enter_set_volume(void)
{
    (*(signed char *)scene_state_mode4)++;
    object_system_reset_all();
    if (scene_audio_enabled) {
        if (game_settings_audio_duck)
            audio_duck_stereo_volume();
        else
            audio_restore_requested_stereo_volume();
    } else {
        audio_mute_stereo_volume();
    }
}

void mode_flow_phase_tick(void)
{
    Flow *flow = scene_state;
    signed char *phase = &flow->phase;
    signed char *base;
    unsigned int state;
    signed char *flags;
    if ((unsigned char)*phase == 99)
        mode_records_display_phase();
    else
        mode_flow_phase_handlers[(unsigned char)*phase]();
    base = (signed char *)flow + 4;
    if (((state = (unsigned char)base[1]) == 99 && base[2] && (unsigned char)base[4] > 1) ||
        (state == 3 && base[2] && (unsigned char)base[4] > 1)) {
        mode_start_press_return();
        return;
    }
    if ((state = (unsigned char)flow->phase) == 99 || state == 3) {
        mode_start_press_return();
        return;
    }
    if (input_any_start_pressed()) {
        flow->phase = 99;
        flags = &flow->flag4;
        flags[2] = flags[3] = flags[4] = 0U;
        audio_play_player_sound(0, 0);
    }
}

void mode_flow_fade_out_start(void)
{
    scene_fade_start(4);
    audio_play_player_sound(0, 3);
}

void mode_flow_dispatch(void)
{
    switch ((unsigned char)*(signed char *)(scene_state_mode4)) {
    case 0:
        mode_flow_enter_set_volume();
    case 1:
        mode_flow_phase_tick();
        return;
    default:
        mode_flow_fade_out_start();
        return;
    }
}


typedef struct {
    char prefix[111];
    unsigned char first_flags[10];
    unsigned char first_colors[10][4];
    char to_first_values[3];
    int first_values[10];
    unsigned char second_flags[10];
    unsigned char second_colors[10][4];
    char to_second_values[2];
    int second_values[10];
    char to_saved_flags[92];
    unsigned char first_saved_flags[10];
    unsigned char second_saved_flags[10];
    char tail[12];
} InputReadyState;

extern GameState game_state;
#define game_state (*(InputReadyState *)&game_state) /* this unit's view */
extern void *memset(void *, int, unsigned int);

void mode_state_save_restore(void)
{
    unsigned char first_flags[10];
    unsigned char first_colors[10][4];
    int first_values[10];
    unsigned char first_saved_flags[10];
    unsigned char second_flags[10];
    unsigned char second_colors[10][4];
    int second_values[10];
    unsigned char second_saved_flags[10];
    int i;

    for (i = 0; i < 10; ++i) {
        first_flags[i] = game_state.first_flags[i];
        first_colors[i][0] = game_state.first_colors[i][0];
        first_colors[i][1] = game_state.first_colors[i][1];
        first_colors[i][2] = game_state.first_colors[i][2];
        first_values[i] = game_state.first_values[i];
        first_saved_flags[i] = game_state.first_saved_flags[i];
        second_flags[i] = game_state.second_flags[i];
        second_colors[i][0] = game_state.second_colors[i][0];
        second_colors[i][1] = game_state.second_colors[i][1];
        second_colors[i][2] = game_state.second_colors[i][2];
        second_values[i] = game_state.second_values[i];
        second_saved_flags[i] = game_state.second_saved_flags[i];
    }
    memset(&game_state, 0, 420);
    for (i = 0; i < 10; ++i) {
        game_state.first_flags[i] = first_flags[i];
        game_state.first_colors[i][0] = first_colors[i][0];
        game_state.first_colors[i][1] = first_colors[i][1];
        game_state.first_colors[i][2] = first_colors[i][2];
        game_state.first_values[i] = first_values[i];
        game_state.first_saved_flags[i] = first_saved_flags[i];
        game_state.second_flags[i] = second_flags[i];
        game_state.second_colors[i][0] = second_colors[i][0];
        game_state.second_colors[i][1] = second_colors[i][1];
        game_state.second_colors[i][2] = second_colors[i][2];
        game_state.second_values[i] = second_values[i];
        game_state.second_saved_flags[i] = second_saved_flags[i];
    }
}


extern unsigned int screen_clear_colors[3];

void mode_reset_and_select_phase(void)
{
    Flow *flow = scene_state;
    signed char *flags;
    int zero = 0;
    signed char mode;
    flow->phase = 1;
    flags = (signed char *)flow + 4;
    flags[4] = zero;
    flags[3] = zero;
    flags[2] = zero;
    audio_reset_playback_state();
    screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = zero;
    object_system_reset_all();
    camera_all_slots_reset_defaults();
    mode_state_save_restore();
    flags = &flow->phase;
    if (flow->override_mode)
        *flags = 99;
    else {
        mode = flow->mode;
        if (mode) {
            if (mode == 1)
                *flags = 5;
            else
                *flags = 10;
        }
    }
    flow->override_mode = zero;
    flow->mode = zero;
}

void mode_tick_transition_countdown(void)
{
    Flow *flow = scene_state;
    signed char *step = &flow->step;
    switch ((unsigned char)*step) {
    case 0:
        ++*step;
        flow->timer = 300;
        screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0;
        object_system_reset_all();
        resource_scene_bank_dispatch(3);
        stage_light_fog_apply_scene_mode(3, 0);
        camera_all_slots_reset_defaults();
        audio_reset_playback_state();
        adxt_play_track_from_entry(22, 0);
        screen_fade_in_start(-1, 0, 30);
        menu_spawn_eight_model_layers();
        break;
    }
    if (flow->timer == 33)
        screen_fade_out_start(-1, 0, 30);
    if (--flow->timer == 0) {
        flow->phase++;
        flow->step = 0;
    }
    goto update_lists;
update_lists:
    object_list_update_all(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
}

void mode_stage_glow_intro_phase(void)
{
    char *mode = (char *)scene_state;
    unsigned char *step = &((AutoS_FUN_0c05ca80_mode *)mode)->f_6;
    switch (*step) {
    case 0:
        ++*step;
        (((AutoS_FUN_0c05ca80_mode *)(mode))->f_7) = 0;
        (((AutoS_FUN_0c05ca80_mode *)(mode))->f_8) = 0;
        object_system_reset_all();
        resource_scene_bank_dispatch(2);
        screen_fade_in_start(-1, 0, 30);
    case 1:
        glow_start_stage_sequence();
        switch ((((AutoS_FUN_0c05ca80_mode *)(mode))->f_8)) {
        case 0:
            (((AutoS_FUN_0c05ca80_mode *)(mode))->f_8)++;
            (((AutoS_FUN_0c05ca80_mode *)(mode))->f_14) = 180;
        case 1:
            if (--(((AutoS_FUN_0c05ca80_mode *)(mode))->f_14) <= 0) {
                (((AutoS_FUN_0c05ca80_mode *)(mode))->f_8)++;
                (((AutoS_FUN_0c05ca80_mode *)(mode))->f_14) = 300;
            }
            break;
        case 2:
            if ((((AutoS_FUN_0c05ca80_mode *)(mode))->f_15c) & 16)
                mode_prompt_text_draw();
            glow_load_stage_model_set();
            if (--(((AutoS_FUN_0c05ca80_mode *)(mode))->f_14) <= 0) {
                (((AutoS_FUN_0c05ca80_mode *)(mode))->f_8)++;
                (((AutoS_FUN_0c05ca80_mode *)(mode))->f_14) = 33;
                screen_fade_out_start(-1, 0, 30);
            }
            break;
        case 3:
            if (--(((AutoS_FUN_0c05ca80_mode *)(mode))->f_14) <= 0) {
                (((AutoS_FUN_0c05ca80_mode *)(mode))->f_5)++;
                (((AutoS_FUN_0c05ca80_mode *)(mode))->f_6) = 0;
                (((AutoS_FUN_0c05ca80_mode *)(mode))->f_7) = 0;
            }
            break;
        }
    }
    goto update;
update:
    object_list_update_all(5);
    anim_blend_object_list_poses(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
}

void attract_demo_setup_phase(void)
{
    char *mode, *player;
    int chosen = 0, bit;
    int i, character;
    GlyphLayout layout;
    ModeText text;
    unsigned char *phase;
    short *timer;
    layout = attract_demo_url_layout;
    text = attract_demo_url_text;
    mode = (char *)scene_state;
    phase = &((AutoS_FUN_0c05cba4_mode *)mode)->f_6;
    switch (*phase) {
    case 0:
        ++*phase;
        (((AutoS_FUN_0c05cba4_mode *)(mode))->f_7) = 0;
        (((AutoS_FUN_0c05cba4_mode *)(mode))->f_12) = 33;
        screen_fade_in_start(-1, 0, 30);
        object_system_reset_all();
        game_mode = 0;
        for (i = 0;;) {
            player = (char *)(player_table) + i * 14648;
            (((CanonActor *)(player))->active_3714) = 1;
            (((CanonActor *)(player))->busy) = 1;
            (((CanonActor *)(player))->team) = i;
            do {
                character = rand() % 12;
                if (attract_demo_character_ids[character] == -1)
                    character = 0;
            } while ((bit = 1 << character) & chosen);
            chosen |= bit;
            ((CanonActor *)((char *)player_table + i * 14648))->kind = character;
            if (++i >= 4)
                break;
        }
        current_stage.v = rand() % 5;
        U(&game_state, 0) = 0;
        resource_scene_bank_dispatch(8);
        resource_scene_bank_dispatch(16);
        player_init_present_slots();
        difficulty_rank_reset_base();
        break;
    }
    goto demo_step;
demo_step:
    round_stage_main_dispatch();
    timer = &((AutoS_FUN_0c05cba4_mode *)mode)->f_12;
    switch ((((AutoS_FUN_0c05cba4_mode *)(mode))->f_7)) {
    case 0:
        if (--*timer <= 0) {
            (((AutoS_FUN_0c05cba4_mode *)(mode))->f_7)++;
            (((AutoS_FUN_0c05cba4_mode *)(mode))->f_12) = 1200;
        }
        break;
    case 1:
        text_glyph_queue_string(&layout, (int)&text);
        if ((((AutoS_FUN_0c05cba4_mode *)(mode))->f_15c) & 16)
            mode_prompt_text_draw();
        if (--(((AutoS_FUN_0c05cba4_mode *)(mode))->f_12) <= 0) {
            (((AutoS_FUN_0c05cba4_mode *)(mode))->f_7)++;
            effect_screen_bars_create(0);
            (((AutoS_FUN_0c05cba4_mode *)(mode))->f_12) = 900;
        }
        break;
    case 2:
        if (--*timer <= 0) {
            (((AutoS_FUN_0c05cba4_mode *)(mode))->f_7)++;
            (((AutoS_FUN_0c05cba4_mode *)(mode))->f_12) = 1800;
        }
        break;
    case 3:
        text_glyph_queue_string(&layout, (int)text.text);
        if ((((AutoS_FUN_0c05cba4_mode *)(mode))->f_15c) & 16)
            mode_prompt_text_draw();
        if (--(((AutoS_FUN_0c05cba4_mode *)(mode))->f_12) <= 0) {
            (((AutoS_FUN_0c05cba4_mode *)(mode))->f_7)++;
            screen_fade_out_start(-1, 0, 30);
            (((AutoS_FUN_0c05cba4_mode *)(mode))->f_12) = 33;
        }
        break;
    default:
        if (--*timer <= 0) {
            (((AutoS_FUN_0c05cba4_mode *)(mode))->f_5)++;
            (((AutoS_FUN_0c05cba4_mode *)(mode))->f_6) = 0;
        }
    }
}

void mode_records_display_phase(void)
{
    int p = (int)scene_state;
    unsigned char *step = &((CanonMenu_Menu *)p)->mode.next;
    switch (*step) {
    case 0:
        ++*step;
        (((AutoS_FUN_0c05cdc0_p *)(p))->f_7) = 0;
        (((CanonMenu_Menu *)(p))->row) = 0;
        audio_reset_playback_state();
        screen_fade_out_start(-1, 0, 2);
        object_system_reset_all();
        break;
    case 1:
    case 2:
    case 3:
        ++*step;
        break;
    case 4:
        ++*step;
        resource_scene_bank_dispatch(20);
        screen_fade_in_start(-1, 0, 30);
        audio_play_default_effect(141);
        /* fall through */
    default:
        glow_start_stage_sequence();
        switch ((((CanonMenu_Menu *)(p))->row)) {
        case 0:
            (((CanonMenu_Menu *)(p))->row) = (((CanonSave_BackupInfo *)(p))->title[8]) + 1;
            (((AutoS_FUN_0c05cdc0_p *)(p))->f_14) = 180;
            /* fall through */
        case 1:
            if (--(((AutoS_FUN_0c05cdc0_p *)(p))->f_14) <= 0) {
                (((CanonMenu_Menu *)(p))->row) = (((CanonSave_BackupInfo *)(p))->title[8]) + 1;
                (((AutoS_FUN_0c05cdc0_p *)(p))->f_14) = 300;
            }
            break;
        case 2:
            if ((((AutoS_FUN_0c05cdc0_p *)(p))->f_15c) & 32)
                mode_record_entries_text_draw();
            mode_record_entries_label_draw();
            glow_load_stage_model_set();
            if (--(((AutoS_FUN_0c05cdc0_p *)(p))->f_14) <= 0) {
                (((CanonMenu_Menu *)(p))->row) = (((CanonSave_BackupInfo *)(p))->title[8]) + 1;
                (((AutoS_FUN_0c05cdc0_p *)(p))->f_14) = 33;
                screen_fade_out_start(-1, 0, 30);
            }
            break;
        case 3:
            if (--(((AutoS_FUN_0c05cdc0_p *)(p))->f_14) <= 0) {
                (((AutoS_FUN_0c05cdc0_p *)(p))->f_5) = 0;
                (((CanonMenu_Menu *)(p))->mode.next) = 0;
                (((AutoS_FUN_0c05cdc0_p *)(p))->f_7) = 0;
            }
            break;
        }
    }
    goto update;
update:
    object_list_update_all(5);
    anim_blend_object_list_poses(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
}

int mode_text_page_count(void)
{
    return 0x1;
}

void mode_page_number_draw(void)
{
    int t0;

    t0 = mode_text_page_count();
    if ((int)t0 > (int)0x1) {
        runtime_sprintf(result_text_buffer, mode_page_number_format, (int)t0);
        mode_text_queue_at_cell(15.0f, 23.0f, (int)result_text_buffer);
    }
}

void mode_text_entry_draw(int a4)
{
    mode_page_number_draw();
    mode_text_queue_at_cell(
        (*(float *)(((((a4 << 2) << 2) + ((unsigned int)mode_text_entries)) + 0x0))),
        (*(float *)(((((a4 << 2) << 2) + ((unsigned int)mode_text_entries)) + 0x4))),
        (*(int *)(((((a4 << 2) << 2) + ((unsigned int)mode_text_entries)) + 0xC))));
}

void mode_prompt_text_draw(void)
{
    mode_text_entry_draw(game_settings_event_mode ? 0 : 1);
    return;
}

void mode_record_entries_text_draw(void)
{
    RecordTable *table;
    unsigned int i;
    int offset;
    int index;
    if (!game_settings_event_mode) {
        table = credit_board;
        if (table->f108 == 0) {
            switch (table->entries[0].f12) {
            case 0:
                index = 2;
                break;
            case 1:
                index = 3;
                break;
            case 2:
                index = 4;
                break;
            default:
                return;
            }
            mode_text_entry_draw(index);
        } else {
            for (i = 0; i <= (unsigned int)table->f112; ++i) {
                offset = i * 3;
                switch (table->entries[i].f12) {
                case 0:
                    mode_text_entry_draw((table->f112 == 3 ? 11 : 5) + offset);
                    break;
                case 1:
                    mode_text_entry_draw((table->f112 == 3 ? 12 : 6) + offset);
                    break;
                case 2:
                    mode_text_entry_draw((table->f112 == 3 ? 13 : 7) + offset);
                    break;
                default:
                    break;
                }
                continue;
            }
        }
    } else {
        mode_text_entry_draw(0);
        return;
    }
}

void mode_record_entries_label_draw(void)
{
    RecordTable *table;
    unsigned int i;
    int last;
    if (!game_settings_event_mode) {
        table = credit_board;
        if (table->f108 == 0) {
            if (table->entries[0].f8 == 1)
                credit_counter_queue_glyph_row(mode_record_label_rows_single_a, 0);
            else
                credit_counter_queue_glyph_row(mode_record_label_rows_single_b, 0);
        } else {
            for (i = 0; i <= (unsigned int)table->f112; ++i) {
                last = table->f112;
                if (table->entries[i].f8 == 1) {
                    if (last == 3)
                        credit_counter_queue_glyph_row(mode_record_label_rows_four_a, i);
                    else
                        credit_counter_queue_glyph_row(mode_record_label_rows_multi_a, i);
                } else {
                    if (last == 3)
                        credit_counter_queue_glyph_row(mode_record_label_rows_four_b, i);
                    else
                        credit_counter_queue_glyph_row(mode_record_label_rows_multi_b, i);
                }
            }
        }
    }
}

int input_any_start_pressed(void)
{
    InputRecord *p;
    for (p = player_pad_inputs; p < player_pad_inputs + 4; ++p) {
        if (p->flags & 0x8000)
            return 1;
    }
    return 0;
}

int mode_start_press_return(void)
{
    if (input_any_start_pressed()) {
        Control *c = (Control *)scene_state;
        Mode *m = (Mode *)c;
        c->mode.mode = 2;
        m = (Mode *)((char *)m + 4);
        m->phase = 0;
        m->state = 0;
        return 1;
    }
    return 0;
}
