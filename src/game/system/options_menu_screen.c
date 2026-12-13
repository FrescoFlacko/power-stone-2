/* @unit 0c0fa5dc-0c0fb96c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
typedef struct {
    int v[4];
} Col4;

typedef struct {
    signed char active;
    char reserved1[5];
    short attributes;
    char reserved8[12];
    Col4 tint;
    char reserved36[72];
    Vec3 position;
    char reserved120[24];
    Vec3 reference;
} DisplayModel;

typedef struct Scene Scene;
struct Scene {
    char reserved0;
    signed char copy;
    char reserved2[2];
    void (*handler)(Scene *);
    char reserved8[8];
    Scene *owner;
    signed char phase;
    signed char sub;
    signed char flash0, flash1;
    char reserved24[4];
    short cursor;
    short shown;
    short counter0, counter1;
    char reserved36[12];
    float depth;
    char reserved52[116];
    unsigned char material, mode;
    char reserved170[2];
    short ticks;
    char reserved174[2];
    Col4 tint;
    char reserved192[4];
    struct {
        DisplayModel *p[20];
    } grp;
};

typedef struct {
    char reserved0[4];
    unsigned char mode[7];
    char reserved11[9];
    short timer[2];
} ModeState;

typedef struct {
    signed char language, sound;
    char reserved2[3];
    signed char green, blue;
    char reserved7[25];
} SystemConfig;

typedef struct {
    signed char opt0, opt1, opt2, opt3, opt4, opt5, opt6, opt7;
    int reserved8[14];
    signed char extras[7];
    char reserved71[1557];
} SaveConfig;


extern int model_bank_bind_single_part(DisplayModel *, int, int, int);
extern int mode_menu_find_pad_pressed(int);
extern int mode_menu_any_pad_held(int);
extern void ui_object_apply_perspective_scale(Scene *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void interp_float4_linear(Col4 *, Col4 *, Col4 *, int, int, int);
extern Scene *object_create_with_initializer(int, int, int);
extern int menu_cursor_step_v_wrap_bank0(int, int);
extern int menu_cursor_step_h_wrap_range(int, int, int);
extern void audio_play_player_sound(int, int);
extern Scene *key_config_menu_create(void);
extern int key_config_has_unsaved_changes(void);
extern void key_config_reset_all_defaults(void);
extern void key_config_load_from_save(void);
extern void key_config_commit_to_save(void);
extern void option_menu_reset_defaults(void);
extern void option_menu_save_settings(void);
extern void object_system_reset_all(void);
extern void camera_all_slots_reset_defaults(void);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void screen_fade_in_start(int, int, int);
extern void screen_fade_out_start(int, int, int);
extern void resource_scene_bank_dispatch(int);
extern void ui_spawn_idle_overlay(void);
extern void vmu_menu_reset_state_for_screen(int);
extern void vmu_menu_screen_update(void);
extern void mode_menu_set_ready_and_step(void);
extern void object_pool_init(void);
extern void object_list_update_all(int);
extern void anim_list_compose_model_channels(int);
extern int syCfgSetSoundMode(int);
extern void audio_set_master_attenuation(int);
extern void audio_set_stereo_volumes(int, int);
extern void audio_restore_requested_stereo_volume(void);

extern Col4 options_menu_tint_white;
extern Vec3 stage_model_offsets[2];
extern const Vec3 stage_model_offset_defaults[2];
extern int options_menu_defaults[8];
extern signed char options_menu_values[8];
extern int menu_model_bank;
extern int menu_backdrop_model_bank;
extern int options_menu_arrow_models[][2];
extern Col4 options_screen_arrow_colors[2];
extern Vec3 options_menu_arrow_origin;
extern Vec3 options_menu_arrow_offsets[];
extern Col4 options_menu_tint_clear;
extern int options_menu_value_ranges[][2];
extern Col4 options_menu_tint_colors[4];
extern int options_menu_row_label_models_other_lang[];
extern int options_menu_row_label_models[];

extern short options_menu_exit_wait;
extern SystemConfig game_settings;
extern SaveConfig game_save_data;
extern signed char option_menu_unlocked_rows;
extern int option_settings_defaults[];
extern ModeState scene_state;
extern ScreenRenderState screen_render_state;
extern SystemConfig game_settings_backup;
extern SaveConfig game_save_data_backup;

void options_menu_arrows_tick(Scene *p);
void options_menu_apply_stereo_volumes(int a, int b);

void stage_model_offset_reset_defaults(void)
{
    int i;
    for (i = 0; i < 2; i++) {
        stage_model_offsets[i] = stage_model_offset_defaults[i];
    }
}

void stage_model_offset_update_scene(Scene *scene)
{
    DisplayModel *model;
    int i;

    switch (scene->phase) {
    case 0:
        scene->phase++;
        scene->material = 1;
        scene->ticks = 31;
        scene->mode = 33;
        scene->depth = 2.0f;
        ui_object_apply_perspective_scale(scene);
        model_bank_bind_single_part(scene->grp.p[0], 0, 96, menu_model_bank);
        model_bank_bind_single_part(scene->grp.p[10], 0, 0, menu_backdrop_model_bank);
        model_bank_bind_single_part(scene->grp.p[1], 0, 97, menu_model_bank);
        model = scene->grp.p[1];
        model->attributes |= 0x600;
        model->tint = options_menu_tint_white;
        model->reference = model->position;
        vector3_add(&model->position, &model->reference, &stage_model_offsets[0]);
        model_bank_bind_single_part(scene->grp.p[2], 0, 98, menu_model_bank);
        model = scene->grp.p[2];
        model->reference = model->position;
        vector3_add(&model->position, &model->reference, &stage_model_offsets[1]);
        model_bank_bind_single_part(scene->grp.p[3], 0, 99, menu_model_bank);
        model = scene->grp.p[3];
        model->reference = model->position;
        vector3_add(&model->position, &model->reference, &stage_model_offsets[0]);
        model_bank_bind_single_part(scene->grp.p[4], 0, 100, menu_model_bank);
        model = scene->grp.p[4];
        model->reference = model->position;
        vector3_add(&model->position, &model->reference, &stage_model_offsets[0]);
        model_bank_bind_single_part(scene->grp.p[5], 0, 101, menu_model_bank);
        model = scene->grp.p[5];
        model->reference = model->position;
        vector3_add(&model->position, &model->reference, &stage_model_offsets[0]);
        model_bank_bind_single_part(scene->grp.p[6], 0, 102, menu_model_bank);
        model = scene->grp.p[6];
        model->reference = model->position;
        vector3_add(&model->position, &model->reference, &stage_model_offsets[0]);
    case 1:
        if (mode_menu_any_pad_held(0x100)) {
            if (mode_menu_any_pad_held(0x2000))
                stage_model_offsets[1].y += 1.0f;
            if (mode_menu_any_pad_held(0x1000))
                stage_model_offsets[1].y -= 1.0f;
            if (mode_menu_any_pad_held(0x800))
                stage_model_offsets[1].x -= 1.0f;
            if (mode_menu_any_pad_held(0x400))
                stage_model_offsets[1].x += 1.0f;
        } else {
            if (mode_menu_any_pad_held(0x2000))
                stage_model_offsets[0].y += 1.0f;
            if (mode_menu_any_pad_held(0x1000))
                stage_model_offsets[0].y -= 1.0f;
            if (mode_menu_any_pad_held(0x800))
                stage_model_offsets[0].x -= 1.0f;
            if (mode_menu_any_pad_held(0x400))
                stage_model_offsets[0].x += 1.0f;
        }
        for (i = 0; i < 4; i++) {
            model = scene->grp.p[i + 3];
            vector3_add(&model->position, &model->reference, &stage_model_offsets[0]);
        }
        model = scene->grp.p[1];
        vector3_add(&model->position, &model->reference, &stage_model_offsets[0]);
        model = scene->grp.p[2];
        vector3_add(&model->position, &model->reference, &stage_model_offsets[1]);
        if (mode_menu_find_pad_pressed(0x8000)) {
            stage_model_offset_reset_defaults();
        }
        break;
    case 99:
        break;
    }
}

void stage_display_settings_copy_params(void)
{
    options_menu_values[0] = options_menu_defaults[0];
    options_menu_values[1] = options_menu_defaults[1];
    options_menu_values[2] = options_menu_defaults[2];
    options_menu_values[3] = options_menu_defaults[3];
    options_menu_values[5] = options_menu_defaults[5];
    options_menu_values[6] = options_menu_defaults[6];
    options_menu_values[7] = options_menu_defaults[7];
}

void options_menu_reset_gameplay_defaults(void)
{
    options_menu_values[0] = options_menu_defaults[0];
    options_menu_values[1] = options_menu_defaults[1];
    options_menu_values[2] = options_menu_defaults[2];
    options_menu_values[3] = options_menu_defaults[3];
    options_menu_values[7] = options_menu_defaults[7];
}

void options_menu_arrows_tick(Scene *p)
{
    Col4 c;

    switch (p->phase) {
    case 0:
        p->phase++;
        p->material = 1;
        p->ticks = 31;
        p->mode = 33;
        p->depth = 2.0f;
        ui_object_apply_perspective_scale(p);
        model_bank_bind_single_part(p->grp.p[0], 0, options_menu_arrow_models[p->owner->cursor][0],
                                    menu_model_bank);
        model_bank_bind_single_part(p->grp.p[1], 0, options_menu_arrow_models[p->owner->cursor][1],
                                    menu_model_bank);
        p->grp.p[0]->attributes |= 0x600;
        p->grp.p[1]->attributes |= 0x600;
    case 1:
        if (p->owner->phase == 99)
            break;
        if (p->owner->phase == 1)
            p->material = 1;
        else
            p->material = 0;
        if (p->owner->cursor == 10 || p->owner->cursor == 9 || p->owner->cursor == 8) {
            p->grp.p[0]->active = 0;
            p->grp.p[1]->active = 0;
        } else {
            model_bank_bind_single_part(
                p->grp.p[0], 0, options_menu_arrow_models[p->owner->cursor][0], menu_model_bank);
            model_bank_bind_single_part(
                p->grp.p[1], 0, options_menu_arrow_models[p->owner->cursor][1], menu_model_bank);
            p->grp.p[0]->active = 1;
            p->grp.p[1]->active = 1;
            vector3_add(&p->grp.p[0]->position, &options_menu_arrow_origin,
                        &options_menu_arrow_offsets[p->owner->cursor]);
            vector3_add(&p->grp.p[1]->position, &options_menu_arrow_origin,
                        &options_menu_arrow_offsets[p->owner->cursor]);
        }
        if (p->cursor > 25) {
            interp_float4_linear(&p->grp.p[0]->tint, &options_screen_arrow_colors[1],
                                 &options_screen_arrow_colors[0], p->cursor, 50, 25);
            interp_float4_linear(&p->grp.p[1]->tint, &options_screen_arrow_colors[1],
                                 &options_screen_arrow_colors[0], p->cursor, 50, 25);
        } else {
            interp_float4_linear(&p->grp.p[0]->tint, &options_screen_arrow_colors[0],
                                 &options_screen_arrow_colors[1], p->cursor, 25, 0);
            interp_float4_linear(&p->grp.p[1]->tint, &options_screen_arrow_colors[0],
                                 &options_screen_arrow_colors[1], p->cursor, 25, 0);
        }
        if (++p->cursor > 50)
            p->cursor = 0;

        if (mode_menu_find_pad_pressed(0x400) && p->flash0 == 0) {
            p->flash0++;
            p->grp.p[2]->tint = p->grp.p[0]->tint;
            p->counter0 = 0;
        }
        switch (p->flash0) {
        case 0:
            break;
        case 1:
            p->grp.p[0]->tint = options_menu_tint_white;
            if (++p->counter0 > 8)
                p->flash0 = 0;
            break;
        case 2:
            p->grp.p[0]->tint = options_menu_tint_white;
            if (++p->counter0 > 4) {
                p->flash0++;
                p->counter0 = 0;
            }
            break;
        case 3:
            interp_float4_linear(&c, &options_screen_arrow_colors[0],
                                 &options_screen_arrow_colors[1], p->cursor, 25, 0);
            interp_float4_linear(&p->grp.p[0]->tint, &c, &options_menu_tint_white, p->counter0, 5,
                                 0);
            if (++p->counter0 > 5) {
                p->flash0 = 0;
                p->counter0 = 0;
            }
            break;
        }

        if (mode_menu_find_pad_pressed(0x800) && p->flash1 == 0) {
            p->flash1++;
            p->grp.p[3]->tint = p->grp.p[1]->tint;
            p->counter1 = 0;
        }
        switch (p->flash1) {
        case 0:
            break;
        case 1:
            p->grp.p[1]->tint = options_menu_tint_white;
            if (++p->counter1 > 8)
                p->flash1 = 0;
            break;
        case 2:
            p->grp.p[1]->tint = options_menu_tint_white;
            if (++p->counter1 > 4) {
                p->flash1++;
                p->counter1 = 0;
            }
            break;
        case 3:
            interp_float4_linear(&c, &options_screen_arrow_colors[0],
                                 &options_screen_arrow_colors[1], p->cursor, 25, 0);
            interp_float4_linear(&p->grp.p[1]->tint, &c, &options_menu_tint_white, p->counter0, 5,
                                 0);
            if (++p->counter1 > 5) {
                p->flash1 = 0;
                p->counter1 = 0;
            }
            break;
        }
        break;
    case 99:
        break;
    }
}

void options_menu_arrows_create(Scene *owner)
{
    Scene *o;

    if ((o = object_create_with_initializer(8, 0, 4)) != 0) {
        o->copy = -1;
        o->handler = options_menu_arrows_tick;
        o->owner = owner;
        options_menu_arrows_tick(o);
    }
}

void options_menu_page_tick(Scene *p)
{
    int old;
    int before;
    int changed;
    int i;
    DisplayModel *q;

    switch (p->phase) {
    case 0:
        p->phase++;
        p->material = 1;
        p->ticks = 31;
        p->mode = 33;
        p->tint = options_menu_tint_white;
        p->depth = 2.0f;
        ui_object_apply_perspective_scale(p);
        if (game_settings.language != 0 && game_settings.language != 1)
            model_bank_bind_single_part(p->grp.p[0], 0, 16, menu_model_bank);
        else
            model_bank_bind_single_part(p->grp.p[0], 0, 0, menu_model_bank);
        p->grp.p[0]->attributes |= 0x400;
        p->grp.p[0]->tint = options_menu_tint_white;
        model_bank_bind_single_part(p->grp.p[2], 0, 1, menu_model_bank);
        p->grp.p[2]->attributes |= 0x400;
        p->grp.p[2]->tint = options_menu_tint_white;
        model_bank_bind_single_part(p->grp.p[5], 0, 0, menu_backdrop_model_bank);
        p->grp.p[5]->attributes |= 0x200;
        p->grp.p[5]->tint = options_menu_tint_white;
        model_bank_bind_single_part(p->grp.p[19], 0, 49, menu_model_bank);
        p->grp.p[19]->attributes = 543;
        p->grp.p[19]->tint = options_menu_tint_colors[1];
        options_menu_arrows_create(p);
    case 1:
        old = p->cursor;
        p->cursor = menu_cursor_step_v_wrap_bank0(p->cursor, 10);
        changed = old != p->cursor ? 1 : 0;
        q = p->grp.p[19];
        vector3_add(&q->position, &options_menu_arrow_origin,
                    &options_menu_arrow_offsets[p->cursor]);
        before = options_menu_values[p->cursor];
        if (p->cursor < 8) {
            options_menu_values[p->cursor] = menu_cursor_step_h_wrap_range(
                options_menu_values[p->cursor], options_menu_value_ranges[p->cursor][0],
                options_menu_value_ranges[p->cursor][1]);
        }
        changed = before != options_menu_values[p->cursor] ? 1 : 0;
        if (p->counter1 < 25)
            interp_float4_linear(&p->grp.p[19]->tint, &options_menu_tint_colors[0],
                                 &options_menu_tint_colors[1], p->counter1, 25, 0);
        else
            interp_float4_linear(&p->grp.p[19]->tint, &options_menu_tint_colors[1],
                                 &options_menu_tint_colors[0], p->counter1, 50, 25);
        if (++p->counter1 > 50)
            p->counter1 = 0;

        switch (p->sub) {
        case 0:
            if (game_settings.language != 0 && game_settings.language != 1) {
                model_bank_bind_single_part(p->grp.p[3], 0,
                                            options_menu_row_label_models_other_lang[p->cursor],
                                            menu_model_bank);
                model_bank_bind_single_part(p->grp.p[4], 0,
                                            options_menu_row_label_models_other_lang[p->shown],
                                            menu_model_bank);
            } else {
                model_bank_bind_single_part(
                    p->grp.p[3], 0, options_menu_row_label_models[p->cursor], menu_model_bank);
                model_bank_bind_single_part(p->grp.p[4], 0, options_menu_row_label_models[p->shown],
                                            menu_model_bank);
            }
            p->grp.p[3]->attributes |= 0x400;
            p->grp.p[4]->attributes |= 0x400;
            interp_float4_linear(&p->grp.p[3]->tint, &options_menu_tint_white,
                                 &options_menu_tint_clear, p->counter0, 10, 0);
            interp_float4_linear(&p->grp.p[4]->tint, &options_menu_tint_clear,
                                 &options_menu_tint_white, p->counter0, 10, 0);
            if (p->shown != p->cursor) {
                if (++p->counter0 > 10) {
                    p->counter0 = 0;
                    p->shown = p->cursor;
                }
            }
        }

        for (i = 0; i < 20; i++) {
            if (i == 3 || i == 4 || i == 19 || i == 18)
                continue;
            p->grp.p[i]->attributes |= 0x200;
            p->grp.p[i]->tint = options_menu_tint_white;
        }

        q = p->grp.p[10];
        model_bank_bind_single_part(q, 0, options_menu_values[0] + 32, menu_model_bank);
        q->position = options_menu_arrow_offsets[0];
        q->tint = options_menu_defaults[0] != options_menu_values[0] ? options_menu_tint_colors[2]
                                                                     : options_menu_tint_colors[3];
        q = p->grp.p[11];
        model_bank_bind_single_part(q, 0, options_menu_values[1] ? 48 : 47, menu_model_bank);
        q->position = options_menu_arrow_offsets[1];
        q->tint = options_menu_defaults[1] != options_menu_values[1] ? options_menu_tint_colors[2]
                                                                     : options_menu_tint_colors[3];
        q = p->grp.p[12];
        model_bank_bind_single_part(q, 0, options_menu_values[2] + 32, menu_model_bank);
        q->position = options_menu_arrow_offsets[2];
        q->tint = options_menu_defaults[2] != options_menu_values[2] ? options_menu_tint_colors[2]
                                                                     : options_menu_tint_colors[3];
        q = p->grp.p[13];
        model_bank_bind_single_part(q, 0, options_menu_values[3] ? 48 : 47, menu_model_bank);
        q->position = options_menu_arrow_offsets[3];
        q->tint = options_menu_defaults[3] != options_menu_values[3] ? options_menu_tint_colors[2]
                                                                     : options_menu_tint_colors[3];
        q = p->grp.p[14];
        model_bank_bind_single_part(q, 0, options_menu_values[4] ? 4 : 3, menu_model_bank);
        q->tint = options_menu_tint_colors[3];
        q = p->grp.p[15];
        model_bank_bind_single_part(q, 0, options_menu_values[5] + 32, menu_model_bank);
        q->position = options_menu_arrow_offsets[5];
        q->tint = options_menu_defaults[5] != options_menu_values[5] ? options_menu_tint_colors[2]
                                                                     : options_menu_tint_colors[3];
        if (p->cursor == 5 && changed)
            options_menu_apply_stereo_volumes(options_menu_values[5], options_menu_values[6]);
        q = p->grp.p[16];
        model_bank_bind_single_part(q, 0, options_menu_values[6] + 32, menu_model_bank);
        q->position = options_menu_arrow_offsets[6];
        q->tint = options_menu_defaults[6] != options_menu_values[6] ? options_menu_tint_colors[2]
                                                                     : options_menu_tint_colors[3];
        if (p->cursor == 6 && changed)
            options_menu_apply_stereo_volumes(options_menu_values[5], options_menu_values[6]);
        q = p->grp.p[17];
        model_bank_bind_single_part(q, 0, options_menu_values[7] ? 48 : 47, menu_model_bank);
        q->position = options_menu_arrow_offsets[7];
        q->tint = options_menu_defaults[7] != options_menu_values[7] ? options_menu_tint_colors[2]
                                                                     : options_menu_tint_colors[3];

        if (mode_menu_find_pad_pressed(0x101) && p->cursor == 8) {
            audio_play_player_sound(0, 3);
            p->phase++;
            p->sub = 0;
            return;
        }
        if (mode_menu_find_pad_pressed(0x101) && p->cursor == 9) {
            audio_play_player_sound(0, 3);
            stage_display_settings_copy_params();
            options_menu_apply_stereo_volumes(options_menu_values[5], options_menu_values[6]);
            return;
        }
        if (mode_menu_find_pad_pressed(0x101) && p->cursor == 10) {
            audio_play_player_sound(0, 3);
            p->phase = 99;
            options_menu_exit_wait = 1;
        } else if (mode_menu_find_pad_pressed(0x40)) {
            if (p->cursor == 10) {
                audio_play_player_sound(0, 4);
                p->phase = 99;
                options_menu_exit_wait = 1;
            } else {
                audio_play_player_sound(0, 6);
                p->cursor = 10;
            }
        }
        break;
    case 2:
        if (p->cursor == 8) {
            switch (p->sub) {
            case 0:
                p->sub++;
                p->material = 0;
                p->owner = key_config_menu_create();
                p->owner->sub = 1;
                break;
            case 1:
                if (p->owner->sub == 0) {
                    p->sub++;
                    p->owner->phase = 99;
                    p->material = 1;
                }
                break;
            case 2:
                p->phase = 1;
                p->sub = 0;
                break;
            }
        }
        break;
    case 80:
        break;
    case 99:
        if (options_menu_exit_wait == 0)
            p->phase = 80;
        break;
    }
}

void options_menu_page_create(void)
{
    Scene *o;

    if ((o = object_create_with_initializer(8, 0, 20)) != 0) {
        o->copy = -1;
        o->handler = options_menu_page_tick;
    }
}

void options_menu_load_from_save(void)
{
    options_menu_values[0] = game_save_data.opt0;
    options_menu_values[1] = game_save_data.opt1;
    options_menu_values[2] = game_save_data.opt2;
    options_menu_values[3] = game_save_data.opt3;
    options_menu_values[4] = game_save_data.opt4;
    options_menu_values[5] = game_save_data.opt5;
    options_menu_values[6] = game_save_data.opt6;
    options_menu_values[7] = game_save_data.opt7;
}

void options_menu_commit_to_save(void)
{
    game_save_data.opt0 = options_menu_values[0];
    game_save_data.opt1 = options_menu_values[1];
    game_save_data.opt2 = options_menu_values[2];
    game_save_data.opt3 = options_menu_values[3];
    game_save_data.opt5 = options_menu_values[5];
    game_save_data.opt6 = options_menu_values[6];
    game_save_data.opt7 = options_menu_values[7];
    game_settings.green = game_save_data.opt0;
    game_settings.blue = game_save_data.opt2;
    options_menu_apply_stereo_volumes(game_save_data.opt5, game_save_data.opt6);
}

void options_menu_apply_sound_mode(int mode);

void options_menu_commit_sound_mode(void)
{
    game_settings.sound = game_save_data.opt4 = options_menu_values[4];
    options_menu_apply_sound_mode(game_settings.sound);
}

int options_menu_has_unsaved_changes(void)
{
    if (options_menu_values[0] != game_save_data.opt0)
        return 1;
    if (options_menu_values[1] != game_save_data.opt1)
        return 1;
    if (options_menu_values[2] != game_save_data.opt2)
        return 1;
    if (options_menu_values[3] != game_save_data.opt3)
        return 1;
    if (options_menu_values[5] != game_save_data.opt5)
        return 1;
    if (options_menu_values[6] != game_save_data.opt6)
        return 1;
    if (options_menu_values[7] != game_save_data.opt7)
        return 1;
    if (key_config_has_unsaved_changes() == 1)
        return 1;
    return 0;
}

int options_menu_has_sound_mode_change(void)
{
    if (options_menu_values[4] != game_save_data.opt4)
        return 1;
    return 0;
}

void options_menu_reset_all_and_save(void)
{
    stage_display_settings_copy_params();
    option_menu_reset_defaults();
    options_menu_commit_to_save();
    option_menu_save_settings();
    key_config_reset_all_defaults();
    option_menu_unlocked_rows = 1;
}

void options_menu_reset_gameplay_and_save(void)
{
    options_menu_reset_gameplay_defaults();
    option_menu_reset_defaults();
    options_menu_commit_to_save();
    option_menu_save_settings();
    key_config_reset_all_defaults();
    option_menu_unlocked_rows = 1;
}

int options_menu_is_default_config(void)
{
    SaveConfig *c = &game_save_data;
    if (c->opt0 != options_menu_defaults[0])
        return 0;
    if (c->opt1 != options_menu_defaults[1])
        return 0;
    if (c->opt2 != options_menu_defaults[2])
        return 0;
    if (c->extras[2] != option_settings_defaults[2])
        return 0;
    if (c->extras[3] != option_settings_defaults[3])
        return 0;
    if (c->extras[4] != option_settings_defaults[4])
        return 0;
    return 1;
}

void options_menu_scene_tick(void)
{
    switch (scene_state.mode[3]) {
    case 0:
        scene_state.mode[3]++;
        object_system_reset_all();
        camera_all_slots_reset_defaults();
        stage_light_fog_apply_scene_mode(3, 0);
        screen_render_state.color[0] = 0xff004000;
        screen_render_state.color[1] = 0xff004000;
        screen_render_state.color[2] = 0xff004000;
        screen_fade_in_start(-1, 0, 30);
        resource_scene_bank_dispatch(25);
        scene_state.mode[4] = 0;
        scene_state.timer[0] = 0;
        ui_spawn_idle_overlay();
        options_menu_load_from_save();
        key_config_load_from_save();
        options_menu_page_create();
    case 1:
        if (scene_state.timer[0] == 1) {
            if (options_menu_has_unsaved_changes()) {
                if (options_menu_has_sound_mode_change())
                    options_menu_commit_sound_mode();
                scene_state.mode[3]++;
                scene_state.mode[4] = 0;
            } else {
                if (options_menu_has_sound_mode_change())
                    options_menu_commit_sound_mode();
                scene_state.mode[3] = 3;
                scene_state.mode[4] = 0;
                scene_state.timer[0] = 0;
            }
        }
        break;
    case 2:
        switch (scene_state.mode[4]) {
        case 0:
            scene_state.timer[0] = 0;
            vmu_menu_reset_state_for_screen(1);
            scene_state.mode[4]++;
            options_menu_commit_to_save();
            key_config_commit_to_save();
        }
        vmu_menu_screen_update();
        return;
    default:
        switch (scene_state.mode[4]) {
        default:
            break;
        case 0:
            scene_state.mode[4]++;
            scene_state.timer[1] = 12;
            screen_fade_out_start(-1, 0, 10);
        }
        if (--scene_state.timer[1] <= 0) {
            mode_menu_set_ready_and_step();
            object_pool_init();
        }
        break;
    }
    object_list_update_all(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
    object_list_update_all(7);
    anim_list_compose_model_channels(7);
}

void options_menu_apply_sound_mode(int mode)
{
    if (mode == 0)
        syCfgSetSoundMode(1);
    else
        syCfgSetSoundMode(0);
    audio_set_master_attenuation(mode);
}

void options_menu_apply_stereo_volumes(a, b) int a, b;
{
    audio_set_stereo_volumes((a + 2) * 8, b * 6 + 44);
    audio_restore_requested_stereo_volume();
}

int options_menu_backup_configs(void)
{
    game_settings_backup = game_settings;
    game_save_data_backup = game_save_data;
    return 1;
}

int options_menu_restore_configs(void)
{
    game_settings = game_settings_backup;
    game_save_data = game_save_data_backup;
    return 1;
}
