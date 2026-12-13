/* @unit 0c175a4c-0c1769cc @data 0c20485c-0c205884 @fill 00 -extra=a=400 */
#include "ps2_fixed_addr.h"
#include "ps2_menu.h"
#include "ps2_system.h"

typedef DebugSoundLogEntry SoundLogEntry;
typedef DebugSoundTestMenu DebugMenu;
typedef DebugSoundTestState SoundTest;


typedef struct {
    int mode, fixed, min, max, id;
    const char *name;
} SoundDesc;

typedef struct {
    signed char x, y;
    const char *text;
} Label;

typedef struct {
    Label *labels;
    int count;
} LabelGroup;

static const char label_text_inst[8];
static const char label_text_system[8];
static const char label_text_comon_se[12];
static const char label_text_stage_se[12];
static const char label_text_player[8];
static const char label_text_ics_port[12];
static const char label_text_data[12];
static const char label_text_port[12];
static const char label_text_stream[8];
static const char label_text_vol[8];
static const char label_text_stage[8];
static const char label_text_pl_1[8];
static const char label_text_pl_2[8];
static const char label_text_pl_3[8];
static const char label_text_pl_4[8];
static const char label_text_mode[8];
static const char label_text_load_pack[12];
static const char label_text_1p_lever_select_code[32];
static const char label_text_1p_shot_1_2_3_4_request_by_player_id[44];
static const char label_text_1p_shot_2_4_not_altnative_request_on_stage_se[56];
static const char label_text_2p_lever_select_pack[32];
static const char label_text_2p_shot_2_sound_all_stop[36];
static const char command_name_all_sound_off[16];
static const char command_name_all_song_off[16];
static const char command_name_all_se_off[12];
static const char command_name_all_ics_off[12];
static const char command_name_stereo_sw[12];
static const char command_name_mono_sw[8];
static const char command_name_port_sound_off[16];
static const char command_name_port_song_off[16];
static const char command_name_port_se_off[12];
static const char command_name_total_volume[16];
static const char command_name_song_pause[12];
static const char command_name_song_continue[16];
static const char command_name_song_volume[12];
static const char command_name_song_volume_bias[20];
static const char command_name_song_transpose[16];
static const char command_name_fade_in[8];
static const char command_name_fade_out[12];
static const char command_name_se_volume[12];
static const char command_name_se_volume_bias[16];
static const char command_name_hard_volume[12];

static const Label sound_menu_labels[12] = {
    {6, 8, label_text_inst},      {6, 10, label_text_system}, {6, 12, label_text_comon_se},
    {6, 14, label_text_stage_se}, {6, 16, label_text_player}, {6, 18, label_text_ics_port},
    {6, 20, label_text_data},     {6, 22, label_text_system}, {6, 24, label_text_port},
    {6, 26, label_text_data},     {6, 28, label_text_stream}, {6, 30, label_text_vol}};

static const Label request_menu_labels[7] = {
    {40, 8, label_text_stage},     {40, 10, label_text_pl_1}, {40, 12, label_text_pl_2},
    {40, 14, label_text_pl_3},     {40, 16, label_text_pl_4}, {40, 18, label_text_mode},
    {40, 20, label_text_load_pack}};

const LabelGroup sound_test_menu_groups[2] = {{sound_menu_labels, 12}, {request_menu_labels, 7}};
const int sound_test_menu_group_count = 2;

static const Label sound_help_labels[5] = {
    {10, 52, label_text_1p_lever_select_code},
    {10, 53, label_text_1p_shot_1_2_3_4_request_by_player_id},
    {10, 54, label_text_1p_shot_2_4_not_altnative_request_on_stage_se},
    {10, 56, label_text_2p_lever_select_pack},
    {10, 57, label_text_2p_shot_2_sound_all_stop}};

const LabelGroup sound_test_help_groups[1] = {{sound_help_labels, 5}};
const int sound_test_help_group_count = 1;

const SoundDesc sound_test_commands[20] = {{-1, -1, 0, 0, 0x100a0, command_name_all_sound_off},
                                           {-1, -1, 0, 0, 0x200a0, command_name_all_song_off},
                                           {-1, -1, 0, 0, 0x300a0, command_name_all_se_off},
                                           {-1, -1, 0, 0, 0x400a0, command_name_all_ics_off},
                                           {-1, -1, 0, 0, 0x800a0, command_name_stereo_sw},
                                           {-1, -1, 0, 0, 0x900a0, command_name_mono_sw},
                                           {0, -1, 0, 0, 0x1100a0, command_name_port_sound_off},
                                           {0, -1, 0, 0, 0x1200a0, command_name_port_song_off},
                                           {0, -1, 0, 0, 0x1300a0, command_name_port_se_off},
                                           {-1, 0, 0, 127, 0x1a0, command_name_total_volume},
                                           {0, -1, 0, 0, 0x2a0, command_name_song_pause},
                                           {0, -1, 0, 0, 0x3a0, command_name_song_continue},
                                           {1, 0, 0, 127, 0x4a0, command_name_song_volume},
                                           {1, 0, -63, 63, 0x5a0, command_name_song_volume_bias},
                                           {1, 0, -64, 63, 0x7a0, command_name_song_transpose},
                                           {0, 0, 0, 127, 0x9a0, command_name_fade_in},
                                           {0, 0, 0, 127, 0xaa0, command_name_fade_out},
                                           {1, 0, 0, 127, 0x10a0, command_name_se_volume},
                                           {1, 0, -63, 63, 0x11a0, command_name_se_volume_bias},
                                           {-1, 0, 0, 15, 0x1ba0, command_name_hard_volume}};

extern int audio_log_ring_head;
extern int audio_log_values[10];
extern SoundLogEntry audio_last_request_entry;
extern int audio_last_request_value;
extern SoundTest debug_sound_test_state;
extern char audio_log_entries[80];
#define audio_log_entries ((SoundLogEntry *)audio_log_entries) /* this unit's view */
extern ControllerPadState controller_port_inputs[12];
extern int debug_sound_test_step;
extern int debug_sound_test_volumes[5];
extern int debug_sound_test_requests[12][3];
extern int debug_sound_test_cursor_limits[7][3];
extern const char *debug_sound_test_stream_names[], *debug_sound_test_bank_names[],
    *debug_sound_test_voice_names[], *debug_sound_test_mode_names[];
extern unsigned char scene_state_mode8[];
extern signed char current_stage;

extern void debug_text_set_cursor(int, int);
extern void debug_text_draw_string(const char *);
extern int debug_text_printf(const char *, ...);
extern void debug_text_set_char_size(int, int);
extern void debug_text_set_color(int);
extern void adxt_play_indexed_secondary_track(int);
extern void audio_play_player_sound(int, int);
extern void audio_play_grouped_effect(int, int, int);
extern int audio_get_banked_sound_channel(int);
extern int nlsnd_send_track_command(int, unsigned int, int, int);
extern void audio_play_banked_sound(int, int);
extern void audio_play_alternating_bank_sound(int, int);
extern int audio_get_mode_sound_channel(int, int);
extern int audio_get_sound_group_id(int);
extern void audio_play_mode_sound_set(int, int, int, int);
extern int nlsnd_send_stream_command(int, int, int);
extern int nlsnd_send_port_command(int, int, int);
extern void adxt_play_track_from_entry(int, int);
extern void adxt_stream_set_channel_volume(int, int);
extern int adxt_get_entry_option(int);
extern int adxt_get_entry_channel(int);
extern void audio_reset_playback_state(void);
extern void sound_load_primary_voice_banks(int, int, int, int, int);
extern void sound_load_alternate_voice_banks(int, int, int, int, int);
extern int sound_test_play_fixed_resource(void);
extern int sound_test_play_indexed_resource(int);
extern int nlsnd_get_free_bank_ram(void);
extern void debug_sound_test_initialize_state(void);

void debug_sound_test_draw_screen(void);
void debug_sound_test_update_cursor(int index, int count, int *table);
void debug_sound_test_handle_request(void);
void debug_sound_test_handle_bank(void);
void debug_sound_test_tick(void);

void audio_debug_draw_sound_log(void)
{
    int i, j;
    int detail_row;
    int target_row;
    unsigned int channel_row;

    debug_text_set_cursor(8, 37);
    debug_text_draw_string("-------|------|-------|---|---|---|-------|-------|--------");
    debug_text_set_cursor(8, 38);
    debug_text_draw_string("Number | Port | Area  |Bnk|No |Mid| Vol   | Pan   | Next\0\0\0");
    debug_text_set_cursor(8, 39);
    debug_text_draw_string("-------|------|-------|---|---|---|-------|-------|--------");

    j = audio_log_ring_head;
    i = 0;
    channel_row = 40;
    detail_row = channel_row;
    target_row = channel_row;
    for (; i < 10; ++j, ++i, ++detail_row, ++channel_row, ++target_row) {
        SoundLogEntry *entry;
        int row;

        if (j >= 10)
            j = 0;
        /* audio_log_entries: a fixed address on the Dreamcast build; the symbol (or a copy
           between the row counters) swaps the detail_row / target_row spill slots. */
        entry = &PS2_FIXED_ARRAY(SoundLogEntry *, audio_log_entries, 0x0c476028)[j];
        row = i;
        debug_text_set_cursor(8, row += 40);
        debug_text_printf("[%02X] : \0\0", audio_log_values[j]);
        debug_text_set_cursor(16, row);
        if (entry->source == 255)
            debug_text_draw_string("BLANK\0\0");
        else
            debug_text_printf("%02X\0\0\0", entry->source);
        debug_text_set_cursor(23, row);
        if (entry->command == 168)
            debug_text_draw_string("AREA_A\0");
        else if (entry->command == 169)
            debug_text_draw_string("AREA_B\0");
        else if (entry->command == 170)
            debug_text_draw_string("AREA_C\0");
        else if (entry->command == 171)
            debug_text_draw_string("AREA_D\0");
        else if (entry->command == 128)
            debug_text_draw_string("ICS");
        else
            debug_text_printf("%02X\0\0\0", entry->command);

        debug_text_set_cursor(31, detail_row);
        debug_text_printf("%d\0", entry->value_a);
        debug_text_set_cursor(35, detail_row);
        debug_text_printf("%d\0", entry->value_b);
        debug_text_set_cursor(39, detail_row);
        debug_text_printf("%d\0", entry->value_c);

        debug_text_set_cursor(43, detail_row);
        if (entry->target_a == 255)
            debug_text_draw_string("NO_USE\0");
        else if ((unsigned short)(entry->target_a & 128))
            debug_text_draw_string("TABLE\0\0");
        else
            debug_text_printf("%02X\0\0\0", entry->target_a);
        debug_text_set_cursor(51, target_row);
        if (entry->target_b == 255)
            debug_text_draw_string("NO_USE\0");
        else if (entry->target_b == 254)
            debug_text_draw_string("CHAR\0\0\0");
        else if (entry->target_b & 128)
            debug_text_draw_string("TABLE\0\0");
        else
            debug_text_printf("%02X\0\0\0", entry->target_b);
        debug_text_set_cursor(59, channel_row);
        if (entry->channel == 255)
            debug_text_draw_string("END");
        else
            debug_text_printf("%02X\0\0\0", entry->channel);
    }
}

void debug_sound_test_draw_screen(void)
{
    int group, i, highlight, offset;
    DebugMenu *m;
    LabelGroup *tab;
    int j, k;
    LabelGroup *g;
    float scale_x, scale_y;
    float half_x, half_y;

    debug_text_set_char_size(16, 16);
    debug_text_set_color(0xff5fff5f);
    debug_text_set_cursor(8, 1);
    {
        const char *s = "S O U N D   T E S T";
        debug_text_draw_string(s);
    }
    debug_text_set_cursor(5, 3);
    debug_text_set_color(0xffffff1f);
    debug_text_draw_string("REQUEST");
    debug_text_set_cursor(20, 3);
    debug_text_draw_string("CHAR SELECT");
    debug_text_set_cursor(23, 28);
    debug_text_set_color(0xff1fffff);
    debug_text_printf("FREE:%06x\0\0", debug_sound_test_state.status);
    scale_x = 1.0f;
    scale_y = 1.0f;
    debug_text_set_char_size(8, 8);
    for (k = 0; k < sound_test_help_group_count; k++) {
        debug_text_set_color(-1);
        g = &sound_test_help_groups[k];
        for (j = 0; j < sound_test_help_groups[k].count; j++) {
            debug_text_set_cursor((int)((float)g->labels[j].x * scale_x),
                                  (int)((float)g->labels[j].y * scale_y));
            debug_text_draw_string(g->labels[j].text);
        }
    }
    highlight = 0;
    half_x = 0.5f, half_y = 0.5f;
    debug_text_set_char_size(16, 16);
    for (group = 0; group < sound_test_menu_group_count; group++) {
        debug_text_set_color(-1);
        m = &debug_sound_test_state.menu[group];
        if (group == 0)
            offset = 18;
        else
            offset = 12;
        i = 0;
        tab = &sound_test_menu_groups[group];
        for (; i < tab->count; i++) {
            if (i == m->sel) {
                highlight = 1;
                debug_text_set_color(0xffff3f1f);
            }
            debug_text_set_cursor((int)((float)(int)tab->labels[i].x * half_x),
                                  (int)((float)tab->labels[i].y * half_y));
            debug_text_draw_string(tab->labels[i].text);
            debug_text_set_cursor((int)((float)(offset + tab->labels[i].x) * half_x),
                                  (int)((float)tab->labels[i].y * half_y));
            if (group == 0) {
                switch (i) {
                case 5:
                    debug_text_printf("%d\0", (unsigned char)m->vals[i]);
                    break;
                case 6:
                    debug_text_printf("%d\0", (unsigned char)m->vals[i]);
                    break;
                case 7:
                    debug_text_draw_string(sound_test_commands[m->vals[i]].name);
                    break;
                case 8:
                    if (m->vals[i] == 8)
                        debug_text_draw_string("ALL_PORT\0\0\0");
                    else if (m->vals[i] == -1)
                        debug_text_draw_string("NO USE\0");
                    else
                        debug_text_printf("PORT %d", (unsigned char)m->vals[i]);
                    break;
                case 9:
                    if (m->vals[i] <= -9999)
                        debug_text_draw_string("NO USE\0");
                    else
                        debug_text_printf("%d\0", m->vals[i]);
                    break;
                case 10:
                    debug_text_draw_string(debug_sound_test_stream_names[m->vals[i]]);
                    break;
                case 11:
                    debug_text_printf("%d\0", m->vals[i]);
                    break;
                default:
                    debug_text_printf("%02X\0\0\0", (unsigned char)m->vals[i]);
                    break;
                }
            } else {
                if (m->vals[i] != m->saved[i]) {
                    if (highlight)
                        debug_text_set_color(0xffffff1f);
                    else
                        debug_text_set_color(0xff1fff1f);
                    highlight = 1;
                }
                switch (i) {
                case 0:
                    debug_text_printf("%s(%03d)\0\0\0", debug_sound_test_bank_names[m->vals[i]],
                                      debug_sound_test_volumes[0]);
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                    debug_text_printf("%s(%03d)\0\0\0", debug_sound_test_voice_names[m->vals[i]],
                                      debug_sound_test_volumes[i]);
                    break;
                case 5:
                    debug_text_draw_string(debug_sound_test_mode_names[m->vals[i]]);
                    break;
                }
            }
            if (highlight) {
                debug_text_set_color(-1);
                highlight = 0;
            }
        }
    }
    debug_text_set_char_size(8, 8);
    audio_debug_draw_sound_log();
}

void debug_sound_test_update_cursor(int index, int count, int *table)
{
    DebugMenu *m = &debug_sound_test_state.menu[index];
    int step = debug_sound_test_step;

    if (m->repeat & 0x800) {
        m->vals[m->sel] -= step;
        {
            signed char s = m->sel;
            if (m->vals[s] < table[s * 3 + 1]) {
                if (table[m->sel * 3]) {
                    signed char s = m->sel;
                    m->vals[s] = (table += s * 3, table[2]);
                } else {
                    signed char s = m->sel;
                    m->vals[s] = (table += s * 3, table[1]);
                }
            }
        }
    } else if (m->repeat & 0x400) {
        m->vals[m->sel] += step;
        {
            signed char s = m->sel;
            if (m->vals[s] > table[s * 3 + 2]) {
                if (table[m->sel * 3]) {
                    signed char s = m->sel;
                    m->vals[s] = (table += s * 3, table[1]);
                } else {
                    signed char s = m->sel;
                    m->vals[s] = (table += s * 3, table[2]);
                }
            }
        }
    } else if (controller_port_inputs[index].pressed & 0x2000) {
        m->sel--;
        if (m->sel < 0)
            m->sel = count - 1;
    } else if (controller_port_inputs[index].pressed & 0x1000) {
        m->sel++;
        if (m->sel >= count)
            m->sel = 0;
    }
}

void debug_sound_test_handle_request(void)
{
    static const int button_masks[4] = {0x200, 0x100, 0x80, 0x40};
    DebugMenu *m = &debug_sound_test_state.menu[0];
    int i;
    int value;

    debug_sound_test_update_cursor(0, 12, debug_sound_test_requests[0]);
    if (sound_test_commands[m->vals[7]].fixed == 0) {
        debug_sound_test_requests[9][1] = sound_test_commands[m->vals[7]].min;
        debug_sound_test_requests[9][2] = sound_test_commands[m->vals[7]].max;
    } else {
        debug_sound_test_requests[9][1] = -9999;
        debug_sound_test_requests[9][2] = -9999;
    }
    if (m->vals[9] > debug_sound_test_requests[9][2])
        m->vals[9] = debug_sound_test_requests[9][2];
    if (m->vals[9] < debug_sound_test_requests[9][1])
        m->vals[9] = debug_sound_test_requests[9][1];
    if (sound_test_commands[m->vals[7]].mode == 0) {
        debug_sound_test_requests[8][1] = 0;
        debug_sound_test_requests[8][2] = 7;
    } else if (sound_test_commands[m->vals[7]].mode == 1) {
        debug_sound_test_requests[8][1] = 0;
        debug_sound_test_requests[8][2] = 8;
    } else {
        debug_sound_test_requests[8][1] = -1;
        debug_sound_test_requests[8][2] = -1;
    }
    if (m->vals[8] > debug_sound_test_requests[8][2])
        m->vals[8] = debug_sound_test_requests[8][2];
    if (m->vals[8] < debug_sound_test_requests[8][1])
        m->vals[8] = debug_sound_test_requests[8][1];
    if (m->vals[10] != m->saved[10]) {
        m->vals[11] = adxt_get_entry_option(m->vals[10]);
        m->saved[11] = adxt_get_entry_channel(m->vals[10]);
    }
    m->saved[10] = m->vals[10];
    value = m->vals[m->sel];
    for (i = 0; i < sizeof(button_masks) / sizeof(button_masks[0]); i++) {
        if (controller_port_inputs[10].pressed & button_masks[i]) {
            switch (m->sel) {
            case 0:
                adxt_play_indexed_secondary_track(value);
                audio_log_entries[audio_log_ring_head] = audio_last_request_entry;
                audio_log_values[audio_log_ring_head] = audio_last_request_value;
                audio_log_ring_head++;
                if (audio_log_ring_head >= 10)
                    audio_log_ring_head = 0;
                break;
            case 1:
                audio_play_player_sound(i, value);
                audio_log_entries[audio_log_ring_head] = audio_last_request_entry;
                audio_log_values[audio_log_ring_head] = audio_last_request_value;
                audio_log_ring_head++;
                if (audio_log_ring_head >= 10)
                    audio_log_ring_head = 0;
                break;
            case 2:
                audio_play_grouped_effect(value, i, 0);
                audio_log_entries[audio_log_ring_head] = audio_last_request_entry;
                audio_log_values[audio_log_ring_head] = audio_last_request_value;
                audio_log_ring_head++;
                if (audio_log_ring_head >= 10)
                    audio_log_ring_head = 0;
                break;
            case 3:
                nlsnd_send_track_command(7, audio_get_banked_sound_channel(value), 10160,
                                         debug_sound_test_volumes[0]);
                if (i == 1 || i == 3)
                    audio_play_banked_sound(value, 0);
                else
                    audio_play_alternating_bank_sound(value, 0);
                audio_log_entries[audio_log_ring_head] = audio_last_request_entry;
                audio_log_values[audio_log_ring_head] = audio_last_request_value;
                audio_log_ring_head++;
                if (audio_log_ring_head >= 10)
                    audio_log_ring_head = 0;
                break;
            case 4: {
                DebugMenu *bank = &debug_sound_test_state.menu[1];

                if (bank->vals[5] == 2) {
                    nlsnd_send_track_command(3, audio_get_mode_sound_channel(16, value), 10160,
                                             debug_sound_test_volumes[i + 1]);
                    audio_play_mode_sound_set(value, 0, 16, 0);
                } else {
                    nlsnd_send_track_command(
                        audio_get_sound_group_id(i) + 3,
                        audio_get_mode_sound_channel(bank->saved[i + 1], value), 10160,
                        debug_sound_test_volumes[i + 1]);
                    audio_play_mode_sound_set(value, i, debug_sound_test_state.menu[1].saved[i + 1],
                                              0);
                }
                audio_log_entries[audio_log_ring_head] = audio_last_request_entry;
                audio_log_values[audio_log_ring_head] = audio_last_request_value;
                audio_log_ring_head++;
                if (audio_log_ring_head >= 10)
                    audio_log_ring_head = 0;
                break;
            }
            case 5:
                nlsnd_send_stream_command(m->vals[5], 166, m->vals[6]);
                break;
            case 7:
            case 8:
                nlsnd_send_port_command(m->vals[8], (int)sound_test_commands[m->vals[7]].id,
                                        m->vals[9]);
                break;
            case 10:
                adxt_play_track_from_entry(m->vals[10], 0);
                break;
            }
        }
        if (controller_port_inputs[10].held & button_masks[i]) {
            switch (m->sel) {
            case 6:
                nlsnd_send_stream_command(m->vals[5], 166, m->vals[6]);
                break;
            case 9:
                nlsnd_send_port_command(m->vals[8], (int)sound_test_commands[m->vals[7]].id,
                                        m->vals[9]);
                break;
            case 11:
                adxt_stream_set_channel_volume(m->saved[11], m->vals[11]);
                break;
            }
        }
    }
}

void debug_sound_test_handle_bank(void)
{
    DebugMenu *m = &debug_sound_test_state.menu[1];
    unsigned int i;

    if (controller_port_inputs[11].held & 0x200) {
        if (m->sel == 6 && (controller_port_inputs[11].pressed & 0x200)) {
            audio_reset_playback_state();
            if (m->vals[5] == 0) {
                int *v = m->vals;
                sound_load_primary_voice_banks(v[0], v[1], v[2], v[3], v[4]);
            } else if (m->vals[5] == 1) {
                int *v = m->vals;
                sound_load_alternate_voice_banks(v[0], v[1], v[2], v[3], v[4]);
            } else if (m->vals[5] == 2)
                sound_test_play_fixed_resource();
            else if (m->vals[5] == 3)
                sound_test_play_indexed_resource(m->vals[1]);
            else
                sound_load_primary_voice_banks(12, -1, -1, -1, -1);
            current_stage = m->vals[0];
            for (i = 0; i < 7; i++)
                m->saved[i] = m->vals[i];
            debug_sound_test_state.status = nlsnd_get_free_bank_ram();
        } else {
            if (m->repeat & 0x800) {
                debug_sound_test_volumes[m->sel] -= debug_sound_test_step;
                if (debug_sound_test_volumes[m->sel] < 0)
                    debug_sound_test_volumes[m->sel] += 127;
            } else if (m->repeat & 0x400) {
                debug_sound_test_volumes[m->sel] += debug_sound_test_step;
                if (debug_sound_test_volumes[m->sel] > 127)
                    debug_sound_test_volumes[m->sel] -= 127;
            }
        }
    } else {
        debug_sound_test_update_cursor(1, 7, debug_sound_test_cursor_limits[0]);
    }
    if (controller_port_inputs[11].pressed & 0x100)
        audio_reset_playback_state();
}

void debug_sound_test_tick(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        debug_sound_test_state.menu[i].repeat = 0;
        if (controller_port_inputs[i].held != debug_sound_test_state.menu[i].last) {
            debug_sound_test_state.menu[i].repeat = controller_port_inputs[i].held;
            debug_sound_test_state.menu[i].hold = 0;
            debug_sound_test_state.menu[i].count = 0;
        } else if (debug_sound_test_state.menu[i].hold > 20) {
            debug_sound_test_state.menu[i].count++;
            if (debug_sound_test_state.menu[i].count > 2) {
                debug_sound_test_state.menu[i].count = 0;
                debug_sound_test_state.menu[i].repeat = controller_port_inputs[i].held;
            }
        } else {
            debug_sound_test_state.menu[i].hold++;
        }
        debug_sound_test_state.menu[i].last = controller_port_inputs[i].held;
    }
    if (controller_port_inputs[1].held & 0x80)
        debug_sound_test_step = 5;
    else
        debug_sound_test_step = 1;
    debug_sound_test_handle_request();
    debug_sound_test_handle_bank();
    debug_sound_test_draw_screen();
}

void debug_sound_test_dispatch(void)
{
    switch (scene_state_mode8[0]) {
    case 0:
        debug_sound_test_initialize_state();
        break;
    case 1:
        debug_sound_test_tick();
        break;
    }
}

static const char label_text_inst[8] = "INST";
static const char label_text_system[8] = "SYSTEM";
static const char label_text_comon_se[12] = "COMON SE";
static const char label_text_stage_se[12] = "STAGE SE";
static const char label_text_player[8] = "PLAYER";
static const char label_text_ics_port[12] = "ICS PORT";
static const char label_text_data[12] = "  # DATA";
static const char label_text_port[12] = "  # PORT";
static const char label_text_stream[8] = "STREAM";
static const char label_text_vol[8] = "  # VOL";
static const char label_text_stage[8] = "STAGE:";
static const char label_text_pl_1[8] = "PL 1 :";
static const char label_text_pl_2[8] = "PL 2 :";
static const char label_text_pl_3[8] = "PL 3 :";
static const char label_text_pl_4[8] = "PL 4 :";
static const char label_text_mode[8] = "MODE :";
static const char label_text_load_pack[12] = "LOAD PACK";
static const char label_text_1p_lever_select_code[32] = "1P LEVER        = SELECT CODE";
static const char label_text_1p_shot_1_2_3_4_request_by_player_id[44] =
    "1P SHOT 1,2,3,4 = REQUEST( BY PLAYER ID)";
static const char label_text_1p_shot_2_4_not_altnative_request_on_stage_se[56] =
    "1P SHOT 2,4     = NOT ALTNATIVE REQUEST ( ON STAGE SE )";
static const char label_text_2p_lever_select_pack[32] = "2P LEVER        = SELECT PACK";
static const char label_text_2p_shot_2_sound_all_stop[36] = "2P SHOT 2       = SOUND ALL STOP";
static const char character_name_fokker[8] = "FOKKER";
static const char character_name_ryouma[8] = "RYOUMA";
static const char character_name_wantan[8] = "WANTAN";
static const char character_name_jack[8] = "JACK  ";
static const char character_name_gunrok[8] = "GUNROK";
static const char character_name_garuda[8] = "GARUDA";
static const char character_name_ayame[8] = "AYAME ";
static const char character_name_rouage[8] = "ROUAGE";
static const char character_name_pito[8] = "PITO  ";
static const char character_name_gurman[8] = "GURMAN";
static const char character_name_julia[8] = "JULIA ";
static const char character_name_kid[8] = "KID   ";
static const char character_name_boss_1[8] = "BOSS 1";
static const char character_name_boss_2[8] = "BOSS 2";
static const char character_name_meru[8] = "MERU  ";
static const char character_name_papa[8] = "PAPA  ";
static const char character_name_hikuu[8] = "HIKUU ";
static const char character_name_edo[8] = "EDO   ";
static const char character_name_jones[8] = "JONES ";
static const char character_name_sensui[8] = "SENSUI";
static const char character_name_alien[8] = "ALIEN ";
static const char character_name_dummy0[8] = "DUMMY0";
static const char character_name_dummy1[8] = "DUMMY1";
static const char character_name_dummy2[8] = "DUMMY2";
static const char stage_mode_name_select[8] = "SELECT";
static const char stage_mode_name_open[8] = "OPEN  ";
static const char stage_mode_name_normal[8] = "NORMAL";
static const char stage_mode_name_boss[8] = "BOSS  ";
static const char stage_mode_name_shop[8] = "SHOP  ";
static const char stage_mode_name_musium[8] = "MUSIUM";
static const char stage_mode_name_network[8] = "NETWORK";
static const char stream_name_staf_roll_str[16] = "STAF_ROLL.STR";
static const char stream_name_st00_0_str[12] = "ST00_0.STR";
static const char stream_name_st00_1_str[12] = "ST00_1.STR";
static const char stream_name_st00_2_str[12] = "ST00_2.STR";
static const char stream_name_st01_0_str[12] = "ST01_0.STR";
static const char stream_name_st01_1_str[12] = "ST01_1.STR";
static const char stream_name_st01_2_str[12] = "ST01_2.STR";
static const char stream_name_st02_0_str[12] = "ST02_0.STR";
static const char stream_name_st02_1_str[12] = "ST02_1.STR";
static const char stream_name_st02_2_str[12] = "ST02_2.STR";
static const char stream_name_st03_0_str[12] = "ST03_0.STR";
static const char stream_name_st03_1_str[12] = "ST03_1.STR";
static const char stream_name_st03_2_str[12] = "ST03_2.STR";
static const char stream_name_st04_0_str[12] = "ST04_0.STR";
static const char stream_name_st04_1_str[12] = "ST04_1.STR";
static const char stream_name_st04_2_str[12] = "ST04_2.STR";
static const char stream_name_st05_0_str[12] = "ST05_0.STR";
static const char stream_name_st05_1_str[12] = "ST05_1.STR";
static const char stream_name_st06_0_str[12] = "ST06_0.STR";
static const char stream_name_st06_1_str[12] = "ST06_1.STR";
static const char stream_name_open_e_str[12] = "OPEN_E.STR";
static const char stream_name_open_j_str[12] = "OPEN_J.STR";
static const char stream_name_capcom_str[12] = "CAPCOM.STR";
static const char stream_name_open_musium[16] = "OPEN(MUSIUM)";
static const char stream_name_item_shop0[12] = "ITEM SHOP0";
static const char stream_name_item_shop1[12] = "ITEM SHOP1";
static const char stream_name_sudden_death_0[16] = "SUDDEN DEATH 0";
static const char stream_name_sudden_death_1[16] = "SUDDEN DEATH 1";
static const char stream_name_book[8] = "BOOK";
static const char stream_name_adventure[12] = "ADVENTURE";
static const char stream_name_net[4] = "NET";
static const char shop_voice_name_shop_meru_01[16] = "SHOP MERU_01";
static const char shop_voice_name_shop_meru_02_1[16] = "SHOP MERU_02_1";
static const char shop_voice_name_shop_meru_02_2[16] = "SHOP MERU_02_2";
static const char shop_voice_name_shop_meru_03_1[16] = "SHOP MERU_03_1";
static const char shop_voice_name_shop_meru_03_2[16] = "SHOP MERU_03_2";
static const char shop_voice_name_shop_meru_04[16] = "SHOP MERU_04";
static const char shop_voice_name_shop_meru_05[16] = "SHOP MERU_05";
static const char shop_voice_name_shop_meru_06[16] = "SHOP MERU_06";
static const char shop_voice_name_shop_meru_07[16] = "SHOP MERU_07";
static const char shop_voice_name_shop_meru_08[16] = "SHOP MERU_08";
static const char shop_voice_name_shop_meru_09[16] = "SHOP MERU_09";
static const char shop_voice_name_shop_meru_10[16] = "SHOP MERU_10";
static const char shop_voice_name_shop_meru_11[16] = "SHOP MERU_11";
static const char shop_voice_name_shop_meru_12[16] = "SHOP MERU_12";
static const char shop_voice_name_shop_meru_13[16] = "SHOP MERU_13";
static const char shop_voice_name_shop_meru_14[16] = "SHOP MERU_14";
static const char shop_voice_name_shop_meru_15[16] = "SHOP MERU_15";
static const char shop_voice_name_shop_meru_16_1[16] = "SHOP MERU_16_1";
static const char shop_voice_name_shop_meru_16_2[16] = "SHOP MERU_16_2";
static const char shop_voice_name_shop_meru_17[16] = "SHOP MERU_17";
static const char shop_voice_name_shop_meru_18[16] = "SHOP MERU_18";
static const char shop_voice_name_shop_meru_19[16] = "SHOP MERU_19";
static const char shop_voice_name_shop_meru_20[16] = "SHOP MERU_20";
static const char shop_voice_name_shop_meru_21_1_1[20] = "SHOP MERU_21_1_1";
static const char shop_voice_name_shop_meru_21_1_2[20] = "SHOP MERU_21_1_2";
static const char shop_voice_name_shop_meru_21_2[16] = "SHOP MERU_21_2";
static const char shop_voice_name_shop_meru_22_1[16] = "SHOP MERU_22_1";
static const char shop_voice_name_shop_meru_22_2[16] = "SHOP MERU_22_2";
static const char shop_voice_name_shop_meru_23[16] = "SHOP MERU_23";
static const char shop_voice_name_shop_meru_24[16] = "SHOP MERU_24";
static const char shop_voice_name_shop_meru_25[16] = "SHOP MERU_25";
static const char shop_voice_name_shop_meru_26[16] = "SHOP MERU_26";
static const char shop_voice_name_shop_meru_27_1[16] = "SHOP MERU_27_1";
static const char shop_voice_name_shop_meru_27_2[16] = "SHOP MERU_27_2";
static const char shop_voice_name_shop_meru_28[16] = "SHOP MERU_28";
static const char shop_voice_name_shop_meru_29[16] = "SHOP MERU_29";
static const char shop_voice_name_shop_meru_30[16] = "SHOP MERU_30";
static const char shop_voice_name_shop_meru_31[16] = "SHOP MERU_31";
static const char shop_voice_name_shop_meru_32_1[16] = "SHOP MERU_32_1";
static const char shop_voice_name_shop_meru_32_2[16] = "SHOP MERU_32_2";
static const char shop_voice_name_shop_meru_33_1[16] = "SHOP MERU_33_1";
static const char shop_voice_name_shop_meru_33_2[16] = "SHOP MERU_33_2";
static const char shop_voice_name_shop_meru_34[16] = "SHOP MERU_34";
static const char shop_voice_name_shop_meru_35_1[16] = "SHOP MERU_35_1";
static const char shop_voice_name_shop_meru_35_2[16] = "SHOP MERU_35_2";
static const char shop_voice_name_shop_meru_36[16] = "SHOP MERU_36";
static const char shop_voice_name_shop_meru_37[16] = "SHOP MERU_37";
static const char shop_voice_name_shop_meru_38[16] = "SHOP MERU_38";
static const char shop_voice_name_shop_meru_39[16] = "SHOP MERU_39";
static const char shop_voice_name_shop_meru_40[16] = "SHOP MERU_40";
static const char shop_voice_name_shop_meru_41_1[16] = "SHOP MERU_41_1";
static const char shop_voice_name_shop_meru_41_2[16] = "SHOP MERU_41_2";
static const char shop_voice_name_shop_meru_42[16] = "SHOP MERU_42";
static const char shop_voice_name_shop_meru_43_1[16] = "SHOP MERU_43_1";
static const char shop_voice_name_shop_meru_43_2[16] = "SHOP MERU_43_2";
static const char shop_voice_name_shop_meru_44[16] = "SHOP MERU_44";
static const char shop_voice_name_shop_meru_45[16] = "SHOP MERU_45";
static const char shop_voice_name_shop_papa_01[16] = "SHOP PAPA_01";
static const char shop_voice_name_shop_papa_02_1[16] = "SHOP PAPA_02_1";
static const char shop_voice_name_shop_papa_02_2[16] = "SHOP PAPA_02_2";
static const char shop_voice_name_shop_papa_03[16] = "SHOP PAPA_03";
static const char shop_voice_name_shop_papa_04_1[16] = "SHOP PAPA_04_1";
static const char shop_voice_name_shop_papa_04_2[16] = "SHOP PAPA_04_2";
static const char shop_voice_name_shop_papa_05_1[16] = "SHOP PAPA_05_1";
static const char shop_voice_name_shop_papa_05_2[16] = "SHOP PAPA_05_2";
static const char shop_voice_name_shop_papa_06[16] = "SHOP PAPA_06";
static const char shop_voice_name_shop_papa_07_1[16] = "SHOP PAPA_07_1";
static const char shop_voice_name_shop_papa_07_2[16] = "SHOP PAPA_07_2";
static const char shop_voice_name_shop_papa_08[16] = "SHOP PAPA_08";
static const char shop_voice_name_shop_papa_09[16] = "SHOP PAPA_09";
static const char shop_voice_name_shop_papa_10_1[16] = "SHOP PAPA_10_1";
static const char shop_voice_name_shop_papa_10_2[16] = "SHOP PAPA_10_2";
static const char shop_voice_name_shop_papa_11[16] = "SHOP PAPA_11";
static const char shop_voice_name_shop_papa_12_1[16] = "SHOP PAPA_12_1";
static const char shop_voice_name_shop_papa_12_2[16] = "SHOP PAPA_12_2";
static const char shop_voice_name_shop_papa_13_1[16] = "SHOP PAPA_13_1";
static const char shop_voice_name_shop_papa_13_2[16] = "SHOP PAPA_13_2";
static const char shop_voice_name_shop_papa_14_1[16] = "SHOP PAPA_14_1";
static const char shop_voice_name_shop_papa_14_2[16] = "SHOP PAPA_14_2";
static const char shop_voice_name_shop_papa_15_1[16] = "SHOP PAPA_15_1";
static const char shop_voice_name_shop_papa_15_2[16] = "SHOP PAPA_15_2";
static const char shop_voice_name_shop_papa_16[16] = "SHOP PAPA_16";
static const char shop_voice_name_shop_papa_17[16] = "SHOP PAPA_17";
static const char shop_voice_name_shop_papa_18_1[16] = "SHOP PAPA_18_1";
static const char shop_voice_name_shop_papa_18_2[16] = "SHOP PAPA_18_2";
static const char shop_voice_name_shop_papa_19[16] = "SHOP PAPA_19";
static const char bgm_name_mp_bgm_00[12] = "MP BGM_00";
static const char bgm_name_mp_bgm_01[12] = "MP BGM_01";
static const char bgm_name_mp_bgm_02[12] = "MP BGM_02";
static const char bgm_name_mp_bgm_03[12] = "MP BGM_03";
static const char bgm_name_mp_bgm_04[12] = "MP BGM_04";
static const char bgm_name_mp_bgm_05[12] = "MP BGM_05";
static const char bgm_name_mp_bgm_06[12] = "MP BGM_06";
static const char bgm_name_mp_bgm_07[12] = "MP BGM_07";
static const char bgm_name_mp_bgm_08[12] = "MP BGM_08";
static const char bgm_name_mp_bgm_09[12] = "MP BGM_09";
static const char bgm_name_mp_bgm_0a[12] = "MP BGM_0a";
static const char bgm_name_mp_bgm_0b[12] = "MP BGM_0b";
static const char bgm_name_mp_bgm_0c[12] = "MP BGM_0c";
static const char bgm_name_mp_bgm_0d[12] = "MP BGM_0d";
static const char bgm_name_mp_bgm_0e[12] = "MP BGM_0e";
static const char bgm_name_mp_bgm_0f[12] = "MP BGM_0f";
static const char bgm_name_mp_bgm_10[12] = "MP BGM_10";
static const char bgm_name_mp_bgm_11[12] = "MP BGM_11";
static const char bgm_name_mp_bgm_12[12] = "MP BGM_12";
static const char bgm_name_mp_bgm_13[12] = "MP BGM_13";
static const char bgm_name_mp_bgm_14[12] = "MP BGM_14";
static const char bgm_name_mp_bgm_15[12] = "MP BGM_15";
static const char bgm_name_mp_bgm_16[12] = "MP BGM_16";
static const char bgm_name_mp_bgm_17[12] = "MP BGM_17";
static const char bgm_name_mp_bgm_18[12] = "MP BGM_18";
static const char bgm_name_mp_bgm_19[12] = "MP BGM_19";
static const char bgm_name_mp_bgm_1a[12] = "MP BGM_1a";
static const char bgm_name_mp_bgm_1b[12] = "MP BGM_1b";
static const char bgm_name_mp_bgm_1c[12] = "MP BGM_1c";
static const char bgm_name_mp_bgm_1d[12] = "MP BGM_1d";
static const char bgm_name_mp_bgm_1e[12] = "MP BGM_1e";
static const char bgm_name_mp_bgm_1f[12] = "MP BGM_1f";
static const char bgm_name_mp_bgm_20[12] = "MP BGM_20";
static const char bgm_name_mp_bgm_21[12] = "MP BGM_21";
static const char bgm_name_mp_bgm_22[12] = "MP BGM_22";
static const char bgm_name_mp_bgm_23[12] = "MP BGM_23";
static const char bgm_name_mp_bgm_24[12] = "MP BGM_24";
static const char bgm_name_mp_bgm_25[12] = "MP BGM_25";
static const char bgm_name_mp_bgm_26[12] = "MP BGM_26";
static const char command_name_all_sound_off[16] = "ALL_SOUND_OFF";
static const char command_name_all_song_off[16] = "ALL_SONG_OFF";
static const char command_name_all_se_off[12] = "ALL_SE_OFF";
static const char command_name_all_ics_off[12] = "ALL_ICS_OFF";
static const char command_name_stereo_sw[12] = "STEREO_SW";
static const char command_name_mono_sw[8] = "MONO_SW";
static const char command_name_port_sound_off[16] = "PORT_SOUND_OFF";
static const char command_name_port_song_off[16] = "PORT_SONG_OFF";
static const char command_name_port_se_off[12] = "PORT_SE_OFF";
static const char command_name_total_volume[16] = "TOTAL_VOLUME";
static const char command_name_song_pause[12] = "SONG_PAUSE";
static const char command_name_song_continue[16] = "SONG_CONTINUE";
static const char command_name_song_volume[12] = "SONG_VOLUME";
static const char command_name_song_volume_bias[20] = "SONG_VOLUME_BIAS";
static const char command_name_song_transpose[16] = "SONG_TRANSPOSE";
static const char command_name_fade_in[8] = "FADE_IN";
static const char command_name_fade_out[12] = "FADE_OUT";
static const char command_name_se_volume[12] = "SE_VOLUME";
static const char command_name_se_volume_bias[16] = "SE_VOLUME_BIAS";
static const char command_name_hard_volume[12] = "HARD_VOLUME";
