/* @unit 0c101d38-0c103fdc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
#include "ps2_menu.h"
#include "ps2_select.h"
/* Section-local types carry a _sN suffix; calls across sections use K&R declarations. */
extern int save_profile_get_status_flag();
extern int model_bank_get_part_count();

extern void configuration_sync_all_settings();
extern float math_sin_angle16(int);
void menu_element_fade_tick();
int menu_input_slot_has_flags();
extern void mode_menu_claim_player_requests();
extern int model_bank_bind_object_parts();
extern int model_bank_bind_part_origin();
extern void *object_create_with_initializer();
extern void object_destroy_and_unlink();
void selection_preview_apply_parts();
void selection_preview_tick();
void selection_slot_highlight_tick();
void selection_value_digits_tick();
typedef CharacterSelectPlayer SelPlayer;
typedef CharacterSelectPanel SelPanel;
typedef CharacterSelectState Selection;
extern Selection character_selection_state;
typedef struct {
    char pad0[3];
    unsigned char busy, mode;
} ScreenState;
typedef struct {
    char pad0[2];
    unsigned char step[4];
} ScreenPhase;
typedef struct {
    char pad0[4];
    union {
        ScreenState state;
        ScreenPhase phase;
    } u;
    char pad10[10];
    short timer[1];
    short delay[1];
    char pad24[28];
    signed char f52, f53;
} Screen;
extern Screen scene_state;
extern const signed char selection_grid_character_ids[];
extern PlayerSelectSlot player_selection_slots[];
extern unsigned char scene_state_mode8[1];
typedef Rgba Color;
typedef ModelPartMotion Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled;
    unsigned char kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};

typedef struct {
    signed char flag;
    char pad1[5];
    short mask;
    void *mesh;
    char pad12[96];
    float f108, f112, f116;
    char pad120[8];
    int uv;
    float f132, f136, f140;
} Part_s5;
typedef struct Obj_s5 Obj_s5;
struct Obj_s5 {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj_s5 *);
    char pad8[12];
    signed char state, phase;
    char pad22[6];
    short body, color, part, mode;
    char pad36[12];
    float y;
    char pad52[116];
    unsigned char visible, s169;
    char pad170[2];
    short mask;
    char pad174[6];
    float tint[3];
    char pad192[4];
    Part_s5 *parts[4];
};

/* ---- section 1: s1.c ---- */
extern ControllerPadState controller_port_inputs[];
extern const signed char selection_character_id_order[];
extern int character_selection_picked_count;

int menu_input_slot_is_active(int index)
{
    return controller_port_inputs[index].connected == 1 ? 1 : 0;
}

int menu_input_slot_has_flags(int index, int mask)
{
    ControllerPadState *row = &controller_port_inputs[index];
    if (row->pressed & mask)
        return 1;
    return 0;
}

int menu_input_adjust_wrapped_value(int index, int mask_sub, int mask_add, int *value, int step,
                                    int low, int high)
{
    int changed = 0;
    if (menu_input_slot_has_flags(index, mask_sub)) {
        *value -= step;
        if (*value < low)
            *value = high;
        changed = 1;
    }
    if (menu_input_slot_has_flags(index, mask_add)) {
        *value += step;
        if (*value > high)
            *value = low;
        changed = 1;
    }
    return changed;
}

void menu_bitmask_collect_selected_ids(mask) unsigned short mask;
{
    const signed char *table;
    unsigned int i = 0;
    character_selection_state.picked_count = 0;
    table = selection_character_id_order;
    for (; i < 16u; i++) {
        if (mask & (1 << table[i])) {
            character_selection_state.picked[character_selection_state.picked_count] = table[i];
            character_selection_state.picked_count++;
        }
    }
}

int menu_all_twelve_flags_set(unsigned short value)
{
    if (character_selection_picked_count <= 1)
        return 0;
    if ((value & 0xfff) == 0xfff)
        return 1;
    return 0;
}
/* ---- section 2: n1.c ---- */
typedef MatchSetupPad SetupPad;
typedef MatchSetup Setup;
typedef struct {
    char pad0[4];
    signed char f4;
    char pad5[3];
    signed char f8, f9;
    char pad10[2];
    signed char f12;
} MenuFlags;
extern Setup match_setup;
extern ModeRecord game_save_data;
extern MenuFlags game_settings;
extern GameState game_state;
extern signed char save_handicap_setting;
typedef struct {
    signed char present, ready, team, low, high, character, color;
} ModePreset;
extern const ModePreset selection_linked_mode_presets[][4];
extern short configuration_defaults;

void selection_scene_init_unlinked_defaults(void)
{
    int i;
    int mask;
    character_selection_state.linked = 0;
    for (i = 0; i < 4; i++) {
        match_setup.pads[i].present = 1;
        match_setup.pads[i].cpu = 1;
        match_setup.pads[i].team = 1;
        match_setup.pads[i].human = 1;
        match_setup.pads[i].low = 0;
        match_setup.pads[i].high = 3;
        match_setup.pads[i].handicap = game_save_data.team + 4;
        match_setup.pads[i].character = -1;
    }
    for (i = 0; i < 4; i++) {
        SelPanel *p = &character_selection_state.panels[i];
        p->index = 0;
        p->choice = 0;
    }
    mask = 0xfff;
    if (game_save_data.pending >= 1)
        mask = 0x8fff;
    if (game_save_data.pending >= 2)
        mask |= 0x4000;
    menu_bitmask_collect_selected_ids(mask, character_selection_state.picked);
    character_selection_state.all_flags = 1;
}

void selection_scene_init_linked_preset(void)
{
    int n = match_setup.mode;
    const ModePreset *t;
    int i;
    int mask;

    switch (n) {
    case 0:
        game_settings.f12 = 0;
        game_state.flag = 0;
        scene_state.f52 = 0;
        game_settings.f9 = 0;
        scene_state.f53 = 0;
        game_settings.f8 = 0;
        game_settings.f4 = 0;
        mode_menu_claim_player_requests(5, 0);
        break;
    case 3:
        n += match_setup.opt[0] + match_setup.opt[1] * 2;
        game_settings.f12 = 1;
        game_state.flag = 0;
        break;
    case 1:
        game_settings.f12 = 1;
        game_state.flag = 1;
        break;
    case 2:
        game_settings.f12 = 1;
        game_state.flag = 0;
        break;
    }
    t = selection_linked_mode_presets[n];
    character_selection_state.linked = 1;
    configuration_sync_all_settings((signed char)save_profile_get_status_flag());
    for (i = 0; i < 4; i++) {
        match_setup.pads[i].cpu = 0;
        match_setup.pads[i].human = 0;
        match_setup.pads[i].present = t[i].present;
        match_setup.pads[i].team = t[i].team;
        match_setup.pads[i].low = t[i].low;
        match_setup.pads[i].high = t[i].high;
        match_setup.pads[i].character = t[i].character;
        match_setup.pads[i].color = t[i].color;
        if (n == 0)
            match_setup.pads[i].handicap = 4;
        else
            match_setup.pads[i].handicap = save_handicap_setting + 4;
    }
    mask = configuration_defaults;
    menu_bitmask_collect_selected_ids(mask, character_selection_state.picked);
    character_selection_state.all_flags = menu_all_twelve_flags_set(mask);
}
/* ---- section 3: selection_transition_callback.c ---- */
void selection_transition_noop(void)
{
}
/* ---- section 4: n2.c ---- */
typedef struct {
    signed char used, choice, team, human;
} Record;
extern signed char data_0c5429cb;
extern signed char data_0c542254;
extern unsigned int screen_clear_colors[3];
#define screen_clear_colors ((int *)screen_clear_colors) /* this unit's view */
extern void selection_scene_character_pick_step(void);
extern void selection_scene_stage_pick_step(void);
extern void selection_scene_setup_stage(void);
extern void selection_scene_phase_dispatch(void);
extern void object_list_update_all(int);
extern void anim_blend_object_list_poses(int);
extern void anim_list_compose_model_channels(int);
extern void vmu_profile_probe_reset(void);
extern int menu_vmu_probe_step(void);
extern void screen_fade_out_start(int, int, int);
extern void screen_fade_in_start(int, int, int);
extern void adxt_ramp_preset_one_to_zero(int, int);
extern void adxt_ramp_preset_zero_to_one(int, int);
extern void object_pool_init(void);
extern int ranking_panel_load_entries(Record *, int);
extern void ranking_panel_assign_random_choices(void);
extern void resource_scene_bank_dispatch(int);
extern void player_set_present_mask(int);
extern void player_init_present_slots(void);
extern void selection_scene_set_subphase(int);
extern void ranking_panel_reset_session(int);
extern void camera_all_slots_reset_defaults(void);
extern void object_system_reset_all(void);
extern void ui_spawn_idle_overlay(void);
extern void audio_reset_playback_state(void);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void selection_choice_panels_spawn(void);
extern void selection_spawn_slot_highlights(void);
extern void menu_spawn_upper_status_label(void);
extern void menu_countdown_digits_spawn(void);
extern void selection_preview_pair_spawn(int);
extern void selection_preview_spawn(int);
extern void menu_scroll_banner_fade_spawn(void);
extern void selection_transition_noop(void);
extern signed char selection_grid_cells[][7];
extern signed char selection_random_pool[];
extern int selection_random_pool_count;
extern void adxt_play_track_from_index(int);
extern int mode_menu_find_pad_pressed(int);
extern void audio_play_player_sound(int, int);
extern int rand(void);
extern void *memcpy(void *, const void *, unsigned long);
extern const signed char selection_grid_cells_default[];
extern const signed char selection_random_pool_default[];
extern const signed char selection_grid_unlock_cells[][3];
extern void menu_wobble_pair_spawn(void);
extern void menu_selection_grid_spawn(void);
extern void menu_spawn_selection_cursor(int);
extern void menu_spawn_selection_panel(int);
extern void selection_value_panel_spawn(int);
extern void selection_spawn_player_choice_icon(int);
extern void mesh_shift_uv_with_wrap(void *, void *);
extern char selection_background_uv_scroll[];

void selection_scene_frame_tick(void)
{
    switch (scene_state.u.phase.step[0]) {
    case 0:
        selection_scene_setup_stage();
        break;
    }
    selection_scene_phase_dispatch();
    object_list_update_all(5);
    anim_blend_object_list_poses(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
}

void selection_scene_phase_dispatch(void)
{
    Record records[4];
    int count, i, j, k, mask;

    switch (scene_state.u.phase.step[1]) {
    case 0:
        switch (scene_state.u.phase.step[2]) {
        case 0:
            selection_scene_character_pick_step();
            break;
        case 1:
            selection_scene_stage_pick_step();
            break;
        }
        break;
    case 1:
        if (character_selection_state.linked == 0) {
            if (data_0c5429cb != 0) {
                switch (scene_state.u.phase.step[2]) {
                case 0:
                    vmu_profile_probe_reset();
                    scene_state.u.phase.step[2]++;
                case 1:
                    if ((unsigned char)menu_vmu_probe_step()) {
                        scene_state.u.phase.step[1]++;
                        scene_state.u.phase.step[2] = 0;
                    }
                    break;
                }
                return;
            }
            scene_state.u.phase.step[1]++;
        } else {
            selection_transition_noop();
            scene_state.u.phase.step[1]++;
        }
        break;
    default:
        switch (scene_state.u.phase.step[3]) {
        case 0:
            *scene_state.timer = 32;
            data_0c542254 = 1;
            screen_fade_out_start(-1, 0, 30);
            if (character_selection_state.linked == 0 || match_setup.mode != 0)
                adxt_ramp_preset_one_to_zero(30, 0);
            scene_state.u.phase.step[3]++;
        case 1:
            if (--*scene_state.timer > 0)
                break;
            scene_state.u.phase.step[3]++;
            break;
        default:
            object_pool_init();
            switch (character_selection_state.choice) {
            case 6:
            case 7:
                count = 0;
                for (i = 0; i < 4; i++) {
                    SelPanel *p = &character_selection_state.panels[i];
                    if (p->state == 2) {
                        continue;
                    } else if (p->team == count) {
                        count++;
                    }
                }
                for (j = 0; j < 4; j++) {
                    SelPanel *p = &character_selection_state.panels[j];
                    if (p->state == 2) {
                        p->state = 1;
                        p->team = count;
                        if (character_selection_state.choice == 6)
                            p->choice = 12;
                        else
                            p->choice = 13;
                        break;
                    }
                }
                character_selection_state.choice--;
                break;
            case 8:
            case 9:
            case 10:
                character_selection_state.choice--;
                break;
            }
            for (k = 0; k < 4; k++) {
                SelPanel *p = &character_selection_state.panels[k];
                if (p->state == 2) {
                    records[k].used = 0;
                    records[k].choice = 0;
                    records[k].team = 0;
                    records[k].human = 0;
                    continue;
                }
                {
                    records[k].used = 1;
                    records[k].choice = p->choice;
                    records[k].team = p->team;
                    if (p->state == 0)
                        records[k].human = 0;
                    else
                        records[k].human = 1;
                    if (p->mode == 2 && p->choice != 12 && p->choice != 13)
                        records[k].choice = -1;
                }
            }
            mask = ranking_panel_load_entries(records, character_selection_state.choice);
            ranking_panel_assign_random_choices();
            resource_scene_bank_dispatch(8);
            player_set_present_mask(mask);
            player_init_present_slots();
            selection_scene_set_subphase(5);
            if (character_selection_state.linked != 0 && match_setup.mode == 0)
                ranking_panel_reset_session(character_selection_state.choice);
            break;
        }
        break;
    }
}

void selection_scene_reset_panel_slots(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        SelPanel *p = &character_selection_state.panels[i];
        p->state = 0;
        p->team = i;
        p->mode = 0;
        player_selection_slots[i].request = 0;
        p->index = selection_grid_character_ids[i];
    }
}

void selection_scene_setup_stage(void)
{
    int n = match_setup.mode;
    const ModePreset *t;
    int i, off, mask, k;

    if (n == 3)
        n += match_setup.opt[0] + match_setup.opt[1] * 2;
    t = selection_linked_mode_presets[n];
    scene_state.u.phase.step[0]++;
    scene_state.u.phase.step[1] = 0;
    scene_state.u.phase.step[2] = 0;
    scene_state.u.phase.step[3] = 0;
    camera_all_slots_reset_defaults();
    object_system_reset_all();
    if (character_selection_state.linked == 0)
        ui_spawn_idle_overlay();
    audio_reset_playback_state();
    resource_scene_bank_dispatch(24);
    stage_light_fog_apply_scene_mode(10, 0);
    {
        int *a = screen_clear_colors;
        a[0] = a[1] = a[2] = -1;
    }
    screen_fade_in_start(-1, 0, 30);
    adxt_ramp_preset_zero_to_one(1, 0);
    selection_choice_panels_spawn();
    selection_spawn_slot_highlights();
    if (character_selection_state.linked == 0) {
        if (data_0c5429cb)
            menu_spawn_upper_status_label();
    } else {
        menu_countdown_digits_spawn();
    }
    if (character_selection_state.linked != 0) {
        character_selection_state.needed = 0;
        for (i = 0; i < 4; i++) {
            SelPanel *p = &character_selection_state.panels[i];
            p->state = match_setup.pads[i].team;
            if (p->state == 0) {
                character_selection_state.needed++;
                p->mode = 1;
                p->index = 0;
                p->choice = character_selection_state.picked[p->index];
            } else {
                p->mode = 2;
            }
            p->team = match_setup.pads[i].color;
            character_selection_state.players[i].ready = t[i].ready;
        }
        selection_preview_pair_spawn(1);
    } else {
        for (i = 0; i < 4; i++) {
            SelPanel *p;
            character_selection_state.players[i].ready = 0;
            p = &character_selection_state.panels[i];
            if (p->choice == 12 || p->choice == 13) {
                if (p->mode == 2)
                    p->index = character_selection_state.picked_count;
                else
                    p->choice = character_selection_state.picked[p->index];
                p->state = 2;
            } else if (p->mode == 2) {
                p->index = character_selection_state.picked_count;
            } else {
                if (p->index >= character_selection_state.picked_count)
                    p->index = 0;
                p->choice = character_selection_state.picked[p->index];
            }
        }
        selection_preview_pair_spawn(0);
    }
    character_selection_state.count = 0;
    character_selection_state.player = -1;
    for (i = 0; i < 4; i++) {
        character_selection_state.players[i].active = match_setup.pads[i].present;
        character_selection_state.players[i].value[0] = i;
        if (match_setup.pads[i].human)
            character_selection_state.players[i].value[1] = 0;
        else
            character_selection_state.players[i].value[1] = 2;
    }
    for (i = 0; i < 4; i++)
        selection_preview_spawn(i);
    character_selection_state.joined = 0;
    mask = 0;
    {
        int j;
        for (j = 0; j < 4; j++) {
            SelPanel *p = &character_selection_state.panels[j];
            if (p->state == 2)
                continue;
            if (p->mode == 0)
                continue;
            mask |= 1 << p->team;
        }
    }
    for (k = 0; k < 4; k++) {
        if (mask & 1)
            character_selection_state.joined = character_selection_state.joined + 1;
        mask >>= 1;
    }
    character_selection_state.timer = 1200;
    menu_scroll_banner_fade_spawn();
    *scene_state.timer = 1;
}

void selection_scene_character_pick_step(void)
{
    int i, k, r, mask, go = 0, n;
    int u;
    SetupPad *c;
    SelPanel *pan;
    const signed char *e;

    switch (scene_state.u.phase.step[3]) {
    case 0:
        scene_state.u.phase.step[3]++;
        adxt_play_track_from_index(0);
    case 1:
        if (mode_menu_find_pad_pressed(0x8000))
            *scene_state.timer = 1;
        if (--*scene_state.timer == 0) {
            scene_state.u.phase.step[3]++;
            {
                int j;
                for (j = 0; j < 4; j++) {
                    selection_value_panel_spawn(j);
                    selection_spawn_player_choice_icon(j);
                }
            }
        }
        break;
    default:
        character_selection_state.timer--;
        i = 0;
        do {
            c = &match_setup.pads[i];
            if (c->cpu == 0)
                character_selection_state.players[i].active = c->present;
            else
                character_selection_state.players[i].active = menu_input_slot_is_active(i);
            if (character_selection_state.players[i].active != 0) {
                if (character_selection_state.players[i].ready == 0) {
                    if (menu_input_adjust_wrapped_value(
                            i, 0x800, 0x400, &character_selection_state.players[i].value[0], 1,
                            match_setup.pads[i].low, match_setup.pads[i].high))
                        audio_play_player_sound(i, 5);
                    pan = &character_selection_state
                               .panels[character_selection_state.players[i].value[0]];
                    if (match_setup.pads[i].human != 0) {
                        if (pan->state == 2)
                            character_selection_state.players[i].value[1] = 0;
                        else if (menu_input_adjust_wrapped_value(
                                     i, 0x2000, 0x1000,
                                     &character_selection_state.players[i].value[1], 1, 0, 2))
                            audio_play_player_sound(i, 6);
                    }
                    switch (character_selection_state.players[i].value[1]) {
                    case 0:
                        if (menu_input_adjust_wrapped_value(i, 64, 256, &pan->state, 1, 0, 2))
                            audio_play_player_sound(i, 5);
                        break;
                    case 1:
                        if (menu_input_adjust_wrapped_value(i, 64, 256, &pan->team, 1, 0, 3))
                            audio_play_player_sound(i, 5);
                        break;
                    case 2:
                        if (character_selection_state.linked == 0) {
                            r = menu_input_adjust_wrapped_value(
                                i, 64, 256, &pan->index, 1, 0,
                                character_selection_state.picked_count);
                            pan->choice = character_selection_state.picked[pan->index];
                        } else {
                            if (character_selection_state.all_flags)
                                r = menu_input_adjust_wrapped_value(
                                    i, 0x800, 0x400, &pan->index, 1, 0,
                                    character_selection_state.picked_count);
                            else
                                r = menu_input_adjust_wrapped_value(
                                    i, 0x800, 0x400, &pan->index, 1, 0,
                                    character_selection_state.picked_count - 1);
                            pan->choice = character_selection_state.picked[pan->index];
                        }
                        if (r == 0)
                            break;
                        audio_play_player_sound(i, character_selection_state.picked_count == 1 ? 4
                                                                                               : 5);
                        if (pan->mode == 0) {
                            pan->mode = 1;
                            pan->index =
                                selection_grid_character_ids[character_selection_state.players[i]
                                                                 .value[0]];
                            pan->choice = character_selection_state.picked[pan->index];
                        } else if (pan->index == character_selection_state.picked_count) {
                            pan->mode = 2;
                        } else {
                            pan->mode = 1;
                        }
                        break;
                    }
                }
                if (character_selection_state.linked != 0 &&
                    character_selection_state.panels[i].mode != 0) {
                    if (menu_input_slot_has_flags(i, 0x8100)) {
                        if (character_selection_state.players[i].ready == 0) {
                            character_selection_state.players[i].ready = 1;
                            if (character_selection_state.count == 0)
                                character_selection_state.player = i;
                            character_selection_state.count++;
                            k = match_setup.pads[i].character;
                            if (k >= 0)
                                character_selection_state.players[k].ready = 1;
                            audio_play_player_sound(i, 2);
                        }
                    } else if (menu_input_slot_has_flags(i, 64)) {
                        if (character_selection_state.players[i].ready != 0) {
                            character_selection_state.players[i].ready = 0;
                            character_selection_state.count--;
                            k = match_setup.pads[i].character;
                            if (k >= 0)
                                character_selection_state.players[k].ready = 0;
                            audio_play_player_sound(i, 4);
                        }
                    }
                }
            }
        } while (++i < 4);
        character_selection_state.joined = 0;
        mask = 0;
        {
            int j;
            for (j = 0; j < 4; j++) {
                SelPanel *p = &character_selection_state.panels[j];
                if (p->state == 2)
                    continue;
                if (p->mode == 0)
                    continue;
                mask |= 1 << p->team;
            }
        }
        {
            int k3;
            for (k3 = 4; k3 != 0; k3--) {
                if (mask & 1)
                    character_selection_state.joined++;
                mask >>= 1;
            }
        }
        go = 0;
        if (character_selection_state.linked != 0) {
            if (character_selection_state.count >= character_selection_state.needed) {
                go = 1;
            } else if (character_selection_state.timer <= 0) {
                go = 1;
                if (character_selection_state.player == -1)
                    character_selection_state.player = rand() % 2 * 2;
            }
        } else if (character_selection_state.joined >= 2) {
            {
                int j;
                for (j = 0; j < 4; j++) {
                    SelPanel *p = &character_selection_state.panels[j];
                    if (p->state == 2)
                        continue;
                    if (p->mode == 0)
                        continue;
                    if (menu_input_slot_has_flags(j, 0x8000)) {
                        character_selection_state.player = j;
                        audio_play_player_sound(j, 3);
                        go = 1;
                        break;
                    }
                }
            }
        }
        if (go != 1)
            return;
        scene_state.u.phase.step[2] = 1;
        scene_state.u.phase.step[3] = 0;
        *scene_state.timer = 30;
        character_selection_state.cursor[0] = 0;
        character_selection_state.cursor[1] = 0;
        character_selection_state.choice = 0;
        menu_spawn_selection_panel(character_selection_state.player);
        if (character_selection_state.linked != 0) {
            for (i = 0; i < 4; i++) {
                SelPanel *p = &character_selection_state.panels[i];
                if (p->state == 2)
                    continue;
                if (p->mode == 0 || p->mode == 2) {
                    p->mode = 2;
                    p->choice =
                        selection_grid_character_ids[rand() %
                                                     character_selection_state.picked_count];
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                pan = &character_selection_state.panels[i];
                if (pan->mode == 0)
                    pan->state = 2;
                if (pan->state != 2 && pan->mode == 2) {
                    pan->mode = 2;
                    pan->choice =
                        selection_grid_character_ids[rand() %
                                                     character_selection_state.picked_count];
                }
            }
        }
        n = 0;
        for (i = 0; i < 4; i++) {
            SelPanel *p = &character_selection_state.panels[i];
            if (p->state == 2)
                continue;
            n++;
        }
        memcpy(selection_grid_cells, selection_grid_cells_default, 28);
        memcpy(selection_random_pool, selection_random_pool_default, 10);
        selection_random_pool_count = 5;
        for (u = 0; u < 6u; u++) {
            if (match_setup.pads[character_selection_state.player].handicap < u + 5)
                break;
            if (selection_grid_unlock_cells[u][0] != 0) {
                if (n > 2 || character_selection_state.linked != 0)
                    continue;
            }
            selection_grid_cells[selection_grid_unlock_cells[u][1]]
                                [selection_grid_unlock_cells[u][2]] = u + 5;
            selection_grid_cells[selection_grid_unlock_cells[u][1]][0]++;
            selection_grid_cells[0][selection_grid_unlock_cells[u][2]]++;
            selection_random_pool[selection_random_pool_count] = u + 5;
            selection_random_pool_count++;
        }
        character_selection_state.timer = 1200;
        if (match_setup.pads[character_selection_state.player].handicap >= 8)
            menu_wobble_pair_spawn();
        menu_selection_grid_spawn();
        menu_spawn_selection_cursor(character_selection_state.choice);
        break;
    }
}
void selection_scene_stage_pick_step(void)
{
    int old, now, first, last, i, done;

    switch (scene_state.u.phase.step[3]) {
    case 0:
        scene_state.u.phase.step[3]++;
        adxt_play_track_from_index(1);
    case 1:
        if (mode_menu_find_pad_pressed(0x8000))
            *scene_state.timer = 1;
        if (--*scene_state.timer != 0)
            return;
        scene_state.u.phase.step[3]++;
        scene_state.delay[0] = 0;
        break;
    default:
        character_selection_state.timer--;
        old = character_selection_state.cursor[0] * 6 + character_selection_state.cursor[1];
        for (i = 0; i < 3; i++) {
            if (selection_grid_cells[i][character_selection_state.cursor[1] + 8] >= 0) {
                first = i;
                break;
            }
        }
        for (i = first; i < 3; i++) {
            if (selection_grid_cells[i][character_selection_state.cursor[1] + 8] < 0)
                break;
            last = i;
        }
        menu_input_adjust_wrapped_value(character_selection_state.player, 0x2000, 0x1000,
                                        &character_selection_state.cursor[0], 1, first, last);
        for (i = 0; i < 6; i++) {
            if (selection_grid_cells[character_selection_state.cursor[0]][i + 8] >= 0) {
                first = i;
                break;
            }
        }
        for (i = first; i < 6; i++) {
            if (selection_grid_cells[character_selection_state.cursor[0]][i + 8] < 0)
                break;
            last = i;
        }
        menu_input_adjust_wrapped_value(character_selection_state.player, 0x800, 0x400,
                                        &character_selection_state.cursor[1], 1, first, last);
        now = character_selection_state.cursor[0] * 6 + character_selection_state.cursor[1];
        if (now != old)
            audio_play_player_sound(0, 1);
        if (character_selection_state.cursor[0] == 1 && character_selection_state.cursor[1] == 2) {
            if (now != old) {
                scene_state.delay[0] = 5;
            } else {
                if (--scene_state.delay[0] <= 0) {
                    scene_state.delay[0] = 10;
                    audio_play_player_sound(0, 6);
                }
                character_selection_state.choice =
                    selection_random_pool[rand() % selection_random_pool_count];
            }
        } else {
            character_selection_state.choice =
                selection_grid_cells[character_selection_state.cursor[0]]
                                    [character_selection_state.cursor[1] + 8];
        }
        done = 0;
        if (character_selection_state.linked == 0) {
            if (menu_input_slot_has_flags(character_selection_state.player, 0x8101))
                done = 1;
        } else {
            if (menu_input_slot_has_flags(character_selection_state.player, 0x8101))
                done = 1;
            else if (character_selection_state.timer <= 0)
                done = 1;
        }
        if (done) {
            scene_state.u.phase.step[1]++;
            scene_state.u.phase.step[2] = 0;
            scene_state.u.phase.step[3] = 0;
            audio_play_player_sound(0, 2);
        } else if (character_selection_state.linked == 0 &&
                   menu_input_slot_has_flags(character_selection_state.player, 64)) {
            scene_state.u.phase.step[2] = 0;
            scene_state.u.phase.step[3] = 0;
            *scene_state.timer = 30;
            audio_play_player_sound(character_selection_state.player, 4);
            for (i = 0; i < 4; i++)
                character_selection_state.players[i].ready = 0;
            character_selection_state.count = 0;
        }
        break;
    }
}
void selection_scene_background_scroll_tick(Obj_s5 *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->phase = 0;
        switch (o->variant) {
        case 0:
            break;
        case 1:
            o->y += 10.0f;
            break;
        }
    }
    switch (o->variant) {
    case 0:
        o->parts[0]->uv += 91;
        mesh_shift_uv_with_wrap(o->parts[0]->mesh, selection_background_uv_scroll);
        break;
    case 1: {
        ScreenState *s = &scene_state.u.state;
        if (s->busy == 0 && s->mode == 0)
            o->visible = 1;
        else
            o->visible = 0;
    } break;
    }
}
/* ---- section 5: selection_character_preview.c ---- */
typedef struct {
    int ready;
    char pad4[28];
} Entry_s5;
typedef struct {
    int body, color, part, pad12, mode;
} Choice_s5;
extern int selection_preview_pair_models[4][2];
extern int *selection_preview_part_models[5];
extern float selection_preview_player_x[4];
extern float selection_preview_path[2][4];
extern float selection_preview_part_z[4];
extern int common_model_bank;
extern Entry_s5 character_selection_player_ready[];
extern Choice_s5 character_selection_panels[];

void selection_preview_pair_spawn(int player)
{
    Obj_s5 *o;
    int i;
    for (i = 0; i < 2; i++) {
        int a =
            model_bank_get_part_count(selection_preview_pair_models[player][i], common_model_bank);
        if ((o = object_create_with_initializer(5, 0, a)) != 0) {
            model_bank_bind_object_parts(o, selection_preview_pair_models[player][i],
                                         common_model_bank);
            o->visible = 1;
            o->mask = 15;
            o->s169 = 0x80;
            o->id = -1;
            o->variant = i;
            o->callback = selection_scene_background_scroll_tick;
        }
    }
}

void selection_preview_apply_parts(Obj_s5 *o)
{
    model_bank_bind_part_origin(o->parts[1], 0, selection_preview_part_models[1][o->body],
                                common_model_bank);
    if (o->body == 2) {
        model_bank_bind_part_origin(o->parts[0], 0, selection_preview_part_models[0][4],
                                    common_model_bank);
        o->parts[2]->flag = 0;
        o->parts[3]->flag = 0;
    } else {
        model_bank_bind_part_origin(o->parts[0], 0, selection_preview_part_models[0][o->color],
                                    common_model_bank);
        model_bank_bind_part_origin(o->parts[2], 0, selection_preview_part_models[2][o->color],
                                    common_model_bank);
        o->parts[2]->flag = 1;
        if (o->mode == 0)
            model_bank_bind_part_origin(o->parts[3], 0, 130, common_model_bank);
        else if (o->mode == 2)
            model_bank_bind_part_origin(o->parts[3], 0, 131, common_model_bank);
        else
            model_bank_bind_part_origin(o->parts[3], 0, selection_preview_part_models[3][o->part],
                                        common_model_bank);
        o->parts[3]->flag = 1;
    }
}

void selection_preview_tick(Obj_s5 *o)
{
    Choice_s5 *q;
    int i;
    q = &character_selection_panels[o->id];
    switch (o->state) {
    case 0:
        o->state++;
        o->body = q->body;
        o->color = q->color;
        o->part = q->part;
        o->mode = q->mode;
        o->tint[0] = 0.5f;
        o->tint[1] = 0.5f;
        o->tint[2] = 0.5f;
        selection_preview_apply_parts(o);
    }
    switch (o->phase) {
    case 0:
        if (o->body != q->body || o->color != q->color || o->part != q->part ||
            o->mode != q->mode) {
            o->body = q->body;
            o->color = q->color;
            o->part = q->part;
            o->mode = q->mode;
            selection_preview_apply_parts(o);
        }
        if (character_selection_player_ready[o->id].ready == 1)
            o->mask |= 0x200;
        else
            o->mask &= 0xfdff;
        if (scene_state.u.phase.step[2] != 1)
            return;
        o->mask &= 0xfdff;
        o->body = q->body;
        o->color = q->color;
        o->part = q->part;
        o->mode = q->mode;
        selection_preview_apply_parts(o);
        o->parts[0]->mask = 31;
        o->parts[0]->f132 = o->parts[0]->f136 = o->parts[0]->f140 = 1.0f;
        o->parts[2]->flag = 0;
        o->phase++;
        break;
    case 1: {
        int n = 4;
        for (i = 0; i < n; i++) {
            float v = selection_preview_path[1][i] - selection_preview_path[0][i];
            v = v * (float)(30 - scene_state.timer[0]) / 30.0f;
            v += selection_preview_path[0][i];
            o->parts[i]->f112 = v;
        }
        {
            float v = 0.55f - 1.0f;
            v = v * (float)(30 - scene_state.timer[0]) / 30.0f;
            v += 1.0f;
            o->parts[0]->f136 = v;
        }
        if (scene_state.timer[0] > 0)
            return;
        o->phase++;
        break;
    }
    case 2: {
        ScreenState *s = &scene_state.u.state;
        if (s->busy != 0)
            return;
        if (s->mode != 0)
            return;
    }
        o->parts[0]->mask = 31;
        o->phase++;
        break;
    default: {
        int n = 4;
        for (i = 0; i < n; i++) {
            float v = selection_preview_path[0][i] - selection_preview_path[1][i];
            v = v * (float)(30 - scene_state.timer[0]) / 30.0f + selection_preview_path[1][i];
            o->parts[i]->f112 = v;
        }
        {
            float v = 1.0f - 0.55f;
            v = v * (float)(30 - scene_state.timer[0]) / 30.0f;
            v += 0.55f;
            o->parts[0]->f136 = v;
        }
        if (scene_state.timer[0] > 0)
            return;
        if (q->body != 2)
            o->parts[2]->flag = 1;
        o->phase = 0;
        break;
    }
    }
}

void selection_preview_spawn(int player)
{
    Obj_s5 *o;
    int i;
    int count = 4;
    if ((o = object_create_with_initializer(5, 0, count)) != 0) {
        for (i = 0; i < count; i++) {
            o->parts[i]->f108 = selection_preview_player_x[player];
            o->parts[i]->f112 = selection_preview_path[0][i];
            o->parts[i]->f116 = selection_preview_part_z[i];
        }
        o->visible = 1;
        o->mask = 15;
        o->s169 = 0x80;
        o->id = player;
        o->callback = selection_preview_tick;
    }
}
/* ---- section 6: selection_value_digits.c ---- */
extern int *selection_value_digit_models[3];

extern PlayerResultView data_0c541d20[];

void selection_value_digits_show(Obj *o)
{
    int i;
    i = o->timer / 10;
    model_bank_bind_part_origin(o->models[1], 0, selection_value_digit_models[1][i],
                                common_model_bank);
    i = o->timer % 10;
    model_bank_bind_part_origin(o->models[2], 0, selection_value_digit_models[2][i],
                                common_model_bank);
}

void selection_value_digits_tick(Obj *o)
{
    switch (o->phase) {
    case 0:
        o->phase++;
        model_bank_bind_part_origin(o->models[0], 0, selection_value_digit_models[0][0],
                                    common_model_bank);
        o->timer = data_0c541d20[o->id].value;
        selection_value_digits_show(o);
    }
    switch (o->subphase) {
    case 0:
        if ((unsigned char)*(signed char *)&scene_state_mode8 == 1) {
            o->flags |= 0x400;
            o->alpha = 1.0f;
            o->subphase++;
        }
        break;
    default:
        o->alpha -= 1.0f / 30.0f;
        if (o->alpha < 0.0f)
            object_destroy_and_unlink(o);
    }
}
/* ---- section 7: selection_menu_panel_objects.c ---- */
extern float selection_value_panel_x[][3];
extern int selection_choice_panel_modes[], selection_choice_panel_models[], common_model_bank;
extern unsigned char scene_state_mode7;
#define scene_state_mode7 ((signed char *)&scene_state_mode7) /* this unit's view */
void selection_value_panel_spawn(int player)
{
    int count = 3;
    Obj *e;
    long i;
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        for (i = 0; i < count; i++) {
            e->models[i]->position.x = selection_value_panel_x[player][i];
            e->models[i]->position.y = -164.0f;
            e->models[i]->position.z = 5.0f;
        }
        e->enabled = 1;
        e->flags = 15;
        e->kind = 128;
        e->id = player;
        e->head.callback = selection_value_digits_tick;
    }
}

void selection_choice_panel_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        switch (e->variant) {
        case 0:
            e->subphase = 0;
            e->enabled = 1;
            break;
        case 1:
            e->subphase = 2;
            e->enabled = 0;
            break;
        }
    }
    if (!(scene_state_mode7[0] == 0 || e->subphase >= 10))
        e->subphase = 10;
    switch (e->subphase) {
    case 0:
        if (scene_state_mode8[0] != selection_choice_panel_modes[e->variant]) {
            e->flags |= 0x400;
            e->alpha = 1.0f;
            e->timer = 20;
            e->subphase++;
        }
        break;
    case 1:
        e->alpha -= 0.05f;
        if (e->alpha < 0.0f) {
            e->enabled = 0;
            e->subphase++;
        }
        break;
    case 2:
        if (scene_state_mode8[0] == selection_choice_panel_modes[e->variant]) {
            e->enabled = 1;
            e->flags |= 0x400;
            e->alpha = 1.0f;
            e->timer = 20;
            e->subphase++;
        }
        break;
    case 3:
        e->alpha += 0.05f;
        if (e->alpha > 1.0f) {
            e->flags &= 0xfbff;
            e->subphase = 0;
        }
        break;
    case 10:
        e->flags |= 0x400;
        e->alpha = 1.0f;
        e->timer = 20;
        e->subphase++;
    case 11:
        e->alpha -= 0.05f;
        if (e->alpha < 0.0f) {
            e->enabled = 0;
            e->subphase++;
        }
        break;
    }
}

void selection_choice_panels_spawn(void)
{
    Obj *e;
    unsigned i;
    for (i = 0;;) {
        int count = model_bank_get_part_count(selection_choice_panel_models[i], common_model_bank);
        if ((e = object_create_with_initializer(5, 0, count)) != 0) {
            model_bank_bind_object_parts(e, selection_choice_panel_models[i], common_model_bank);
            e->flags = 15;
            e->kind = 128;
            e->id = -1;
            e->variant = i;
            e->head.callback = selection_choice_panel_tick;
        }
        if (++i >= 2)
            break;
    }
}
/* ---- section 8: selection_slot_highlight.c ---- */

void selection_slot_highlight_tick(Obj *o)
{
    switch (o->phase) {
    case 0:
        o->phase++;
        o->subphase = 0;
        o->origin = o->position;
        o->enabled = 0;
    }
    switch (o->subphase) {
    case 0:
        if (character_selection_state.joined == o->variant) {
            o->enabled = 1;
            o->flags |= 0x400;
            o->alpha = 0.0f;
            o->subphase++;
        }
        break;
    case 1:
        o->alpha += 1.0f / 30.0f;
        if (o->alpha > 1.0f) {
            o->flags &= 0xfbff;
            o->subphase++;
        }
        break;
    case 2:
        if (character_selection_state.joined != o->variant) {
            o->flags |= 0x400;
            o->alpha = 1.0f;
            o->subphase++;
        }
        break;
    default:
        o->alpha -= 1.0f / 30.0f;
        if (o->alpha < 0.0f) {
            o->enabled = 0;
            o->flags &= 0xfbff;
            o->subphase = 0;
        }
    }
}
/* ---- section 9: selection_cursor_and_choice_icons.c ---- */
extern float selection_choice_icon_x[][4], selection_choice_icon_y[][3];
extern int common_model_bank, selection_slot_highlight_models[],
    selection_player_choice_icon_models[];
void selection_spawn_slot_highlights(void)
{
    Obj *e;
    unsigned int i;
    for (i = 0; i < 3; ++i) {
        int setup =
            model_bank_get_part_count(selection_slot_highlight_models[i], common_model_bank);
        if ((e = object_create_with_initializer(5, 0, setup)) != 0) {
            model_bank_bind_object_parts(e, selection_slot_highlight_models[i], common_model_bank);
            e->flags = 15;
            e->kind = 128;
            e->id = -1;
            e->variant = (unsigned char)i + 2;
            e->head.callback = selection_slot_highlight_tick;
        }
    }
}

void selection_choice_icon_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->index = 0;
        break;
    }
    e->position.x =
        selection_choice_icon_x[e->id][character_selection_state.players[e->id].value[0]];
    e->position.y =
        selection_choice_icon_y[e->id][character_selection_state.players[e->id].value[1]];
    if (character_selection_state.players[e->id].active)
        e->enabled = 1;
    else
        e->enabled = 0;
    switch (e->subphase) {
    case 0:
        e->index += 1;
        e->models[0]->position.x = 4.0f * math_sin_angle16((unsigned)e->index << 10) +
                                   math_sin_angle16((unsigned)e->index << 11) * 3.0f;
        if (e->id & 1)
            e->models[0]->position.x = -e->models[0]->position.x;
        if (scene_state_mode8[0] == 1) {
            e->flags |= 1024;
            e->alpha = 1.0f;
            e->subphase++;
        }
        break;
    default:
        e->alpha -= .03333333507180214f;
        if (e->alpha < 0.0f)
            object_destroy_and_unlink(e);
    }
}

void selection_spawn_player_choice_icon(int player)
{
    register Obj *e;
    int setup =
        model_bank_get_part_count(selection_player_choice_icon_models[player], common_model_bank);
    if ((e = object_create_with_initializer(5, 0, setup)) != 0) {
        model_bank_bind_object_parts(e, selection_player_choice_icon_models[player],
                                     common_model_bank);
        e->enabled = 1;
        e->flags = 15;
        e->kind = 128;
        e->id = player;
        e->head.callback = selection_choice_icon_tick;
        e->position.z = 10.0f;
    }
}
/* ---- section 10: menu_element_fade.c ---- */


/* Fade a menu element in over 30 frames, hold until the menu flag clears, then fade it out and remove it. */
void menu_element_fade_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
    }
    switch (e->subphase) {
    case 0:
        e->enabled = 1;
        e->flags |= 0x400;
        e->alpha = 0.0f;
        e->subphase++;
    case 1:
        e->alpha += 1.0f / 30.0f;
        if (e->alpha > 1.0f) {
            e->flags &= 0xfbff;
            e->subphase++;
        }
        break;
    case 2:
        if ((unsigned char)*(signed char *)&scene_state_mode8 != 1) {
            e->flags |= 0x400;
            e->alpha = 1.0f;
            e->subphase++;
        }
        break;
    default:
        e->alpha -= 1.0f / 30.0f;
        if (e->alpha < 0.0f) {
            object_destroy_and_unlink(e);
        }
        break;
    }
}
/* ---- section 11: menu_selection_grid.c ---- */

typedef float Vec2_s11[2];
extern signed char selection_grid_cells[][7];
extern Vec2_s11 selection_grid_positions[3][3];
extern int selection_grid_models[], common_model_bank;

void menu_selection_grid_spawn(void)
{
    Obj *e, *created;
    int i;
    int count;
    int row;
    int col;
    const int *resources;
    count = 9;
    if ((created = object_create_with_initializer(5, 0, count)) != 0) {
        e = created;
        i = 0;
        resources = selection_grid_models;
        do {
            {
                model_bank_bind_part_origin(e->models[i], 0, resources[i], common_model_bank);
            }
            row = i / 3;
            col = i % 3;
            if (selection_grid_cells[row][col + 8] >= 0)
                e->models[i]->active = 1;
            else
                e->models[i]->active = 0;
            e->models[i]->position.x = selection_grid_positions[row][col][0];
            e->models[i]->position.y = selection_grid_positions[row][col][1];
            e->models[i]->position.z = -5.0f;
        } while ((++i) < count);
        e->enabled = 1;
        e->flags = 15;
        e->kind = 128;
        e->head.callback = menu_element_fade_tick;
    }
}

void menu_selection_cursor_tick(Obj *e)
{
    float one;
    const Selection *selection;
    const Vec2_s11(*coords)[3];
    Model **models;
    Model *first;
    Model *second;
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->subphase = 0;
        e->index = 0;
    }
    selection = &character_selection_state;
    if (selection->cursor[1] > 2)
        e->enabled = 0;
    else
        e->enabled = 1;
    coords = selection_grid_positions;
    e->position.x = coords[selection->cursor[0]][selection->cursor[1]][0];
    e->position.y = coords[selection->cursor[0]][selection->cursor[1]][1];
    e->position.x *= .9767441749572754f;
    e->position.y *= .9767441749572754f;
    switch (e->subphase) {
    case 0:
        one = 1.0f;
        ++e->index;
        e->scale.y = e->scale.x = ((math_sin_angle16(((unsigned int)e->index) << 10) * .1f) +
                                   (math_sin_angle16(((unsigned int)e->index) << 11) * .07f)) +
                                  one;
        if (((unsigned char)(*((signed char *)(&scene_state_mode8)))) == 1)
            return;
        e->models[0]->flags |= 1024;
        e->models[1]->flags |= 512;
        models = e->models;
        second = models[1];
        (first = models[0])->color.alpha = second->color.red = second->color.green =
            second->color.blue = one;
        e->subphase = e->subphase + 1;
        break;
    default:
        e->models[1]->color.blue -= .033333335f;
        models = e->models;
        second = models[1];
        (first = models[0])->color.alpha = second->color.red = second->color.green =
            second->color.blue;
        if (e->blue < 0.0f)
            object_destroy_and_unlink(e);
    }
}
