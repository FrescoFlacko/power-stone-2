/* @unit 0c05a40c-0c05b288 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_sound.h"
#include "ps2_main_state.h"
extern char audio_debug_master_volume_format[];
extern char audio_debug_current_volume_format[];

extern AudioState audio_state;
extern void *adxt_stream_handles[];

typedef struct {
    signed char mode, b1, b2, b3;
} GameMode;

extern GameMode game_settings;
extern SceneState scene_state;
extern SoundGroup audio_sound_groups[];
extern int audio_volume_curve[];
extern int audio_pan_table[];
extern SoundGroup data_0c257758[];
extern SoundCommand audio_player_sound_commands[];
extern SoundCommand audio_effect_commands[];
extern SoundCommand *audio_mode_sound_sets_alt[];
extern SoundCommand *audio_mode_sound_sets[];
extern SoundCommand *audio_bank_commands[];
extern int adxt_error_stop_count;
extern TrackEntry adxt_secondary_tracks[];
extern SoundCommand audio_effect_channel_commands[];
extern unsigned int adxt_ramp_presets[];
extern const char *gdrom_file_names[];

void debug_text_set_cursor(int, int);
int debug_text_printf(int, ...);
int adxt_play_track_from_index(int);
int adxt_play_track_from_entry(int, int);
int nlsnd_send_stream_command(int, int, int);
int nlsnd_send_port_command(unsigned int, int, int);
int nlsnd_send_track_command(int, int, int, int);
int nlsnd_enqueue_command(int);
void matrix_select_stack(int);
void matrix_load_extension_identity(void);
void render_setup_compose_matrices(void);
void matrix_project_current_point(char *, Vec3 *);
int adxt_get_error_code(void *);
void ADXT_ClearErrCode(void *);
void ADXT_Stop(void *);
int ADXT_GetStat(void *);
extern void adxt_start_filename(void *, void *);
extern void ADXT_SetOutVol(void *, int);
extern void ADXT_SetLpFlg(void *, int);
extern int ADXT_GetLpCnt(void *);
extern int ADXT_GetTimeReal(void *);
extern int ADXT_IsCompleted(void *);
extern void ADXT_Pause(void *, int);

void audio_tick_sound_fades(void);
void audio_tick_volume_ramps(void);
void audio_clear_sound_fades(void);
void audio_cancel_volume_ramps(void);
void audio_cancel_delayed_track_mode(int);
void audio_execute_sound_command(SoundCommand *, unsigned int, unsigned int, char *);
void audio_set_scaled_sample_volume(int, int);
void audio_set_scaled_left_volume(int, int);
void audio_reset_upper_driver_channels(void);
void adxt_stop_secondary_cancel_mode_one(void);
void audio_stop_driver_and_clear_fades(void);
void adxt_stop_streams_cancel_mode_zero(void);
void adxt_stop_active_stream(int);
void ufGetUserState(int);
void audio_set_scaled_right_volume(int, int);
void audio_refresh_driver_and_stream_levels(void);
void adxt_stream_play_track(int, int, int, int);
void adxt_stream_set_channel_volume(int, int);
void audio_tick_delayed_track_requests(void);
void audio_volume_fade_init(AudioRamp *, int, int, int, int);
void adxt_init_secondary_volume_ramp(unsigned int, unsigned int, unsigned int, unsigned int);
void audio_play_command_entry(SoundCommand *, unsigned int, unsigned int, char *);
void audio_play_player_sound(int, int);

void audio_set_debug_mode(int a4)
{
    audio_state.debug = a4;
}

int audio_get_debug_mode(void)
{
    return audio_state.debug;
}

void audio_set_stereo_volumes(int left, int right)
{
    audio_state.requested[0] = audio_state.current[0] = (float)left / 128.0f;
    audio_state.requested[1] = audio_state.current[1] = (float)right / 128.0f;
}

void audio_draw_stereo_volume_debug(void)
{
    debug_text_set_cursor(0xA, 0x28);
    debug_text_printf((unsigned int)audio_debug_master_volume_format,
                      (int)(audio_state.requested[0] * 128.0f),
                      (int)(audio_state.requested[1] * 128.0f));
    debug_text_set_cursor(0xA, 0x29);
    debug_text_printf((unsigned int)audio_debug_current_volume_format,
                      (int)(audio_state.current[0] * 128.0f),
                      (int)(audio_state.current[1] * 128.0f));
}

void audio_set_channel_volume_scale(int a4, int a5)
{
    audio_state.scale[a4] = ((float)a5 / 127.0f);
}

void audio_tick_delayed_track_requests(void)
{
    int i;
    SoundRequest *request;

    for (i = 0; i < 8; i++) {
        request = &audio_state.requests[i];
        if (request->delay > 0) {
            request->delay--;
            if (request->delay == 0) {
                switch (request->mode) {
                case 0:
                    adxt_play_track_from_entry(request->args[0], request->args[1]);
                    break;
                case 1:
                    adxt_play_track_from_index(request->args[0]);
                    break;
                }
            }
        }
    }
}

void audio_schedule_delayed_track(int mode, int delay, int *args, int count)
{
    int i;

    audio_state.requests[mode].mode = mode;
    audio_state.requests[mode].delay = delay;
    for (i = 0; i < count; i++)
        audio_state.requests[mode].args[i] = args[i];
}

void audio_cancel_delayed_track_mode(int mode)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (audio_state.requests[i].mode == mode)
            audio_state.requests[i].delay = 0;
    }
}

void audio_tick_sound_fades(void)
{
    int i;
    AudioFade *fade;
    float t;
    int v;

    for (i = 0; i < 16; i++) {
        fade = &audio_state.fades[i];
        if (fade->count > 0) {
            fade->count--;
            t = (float)(fade->total - fade->count);
            if (t == 0.0f)
                t = 1.0f;
            if ((float)fade->total == 0.0f)
                fade->total = 1;
            t /= (float)fade->total;
            t = (float)(fade->to - fade->from) * t;
            t += (float)fade->from;
            fade->cur = v = (int)t;
            nlsnd_send_stream_command(i, 0xA6, v);
        }
    }
}

void audio_clear_sound_fades(void)
{
    int i;
    AudioFade *fade;
    for (i = 0; i < 16; i++) {
        fade = &audio_state.fades[i];
        fade->count = 0;
        fade->cur = 0;
    }
}

void audio_tick_volume_ramps(void)
{
    int i;
    AudioRamp *ramp;
    float t;
    int v;

    for (i = 0; i < 8; i++) {
        ramp = &audio_state.ramps[i];
        if (ramp->count > 0) {
            if (ramp->delay > 0) {
                ramp->delay--;
            } else {
                ramp->count--;
                t = (float)(ramp->total - ramp->count);
                if (t == 0.0f)
                    t = 1.0f;
                if ((float)ramp->total == 0.0f)
                    ramp->total = 1;
                t /= (float)ramp->total;
                t = (float)(ramp->to - ramp->from) * t;
                t += (float)ramp->from;
                ramp->cur = v = (int)t;
                if (i < 2) {
                    if (ramp->count == 0 && ramp->to == 0)
                        goto mute;
                    if (t > 0.0f) {
                        t += (float)(127 - audio_state.tracks[i].volume);
                        ADXT_SetOutVol(adxt_stream_handles[i],
                                       (int)((float)audio_state.master +
                                             128.0f * audio_state.current[(1 - i) & 1] + t +
                                             -255.0f));
                        ramp->cur = (int)t;
                    } else {
                    mute:
                        ADXT_SetOutVol(adxt_stream_handles[i], -960);
                        ramp->cur = 0;
                    }
                } else {
                    audio_set_scaled_left_volume(i, v);
                }
            }
        }
    }
}

void audio_cancel_volume_ramps(void)
{
    int i;

    for (i = 0; i < 8; i++)
        audio_state.ramps[i].count = 0;
}

void audio_tick_fades_and_requests(void)
{
    audio_tick_sound_fades();
    audio_tick_volume_ramps();
    audio_tick_delayed_track_requests();
}

void audio_execute_sound_command(SoundCommand *commands, unsigned int index, unsigned int group,
                                 char *position)
{
    SoundCommand *cmd;
    int b, c;
    int id, sound;
    unsigned int slot;
    Vec3 point;

    cmd = &commands[index];
    if (cmd->kind != 255) {
        index = cmd->channel;
        b = cmd->volume;
        c = cmd->pan;
        if (0U)
            cmd->arg3 = (int)commands;
        if (0U)
            cmd->arg3 = b;
        if (0U)
            cmd->arg3 = 0x2AB0;
        if (0U)
            cmd->arg3 = id;
        if (cmd->arg1 == 128) {
            c = cmd->channel;
            b = cmd->pan;
            index = (cmd->arg2 << 8) + cmd->arg3;
            nlsnd_send_stream_command(c, 165, index);
            nlsnd_send_stream_command(c, 166, b);
            audio_set_scaled_sample_volume(c, 127);
            if (0U)
                cmd->arg3 = id;
            if (0U)
                cmd->arg3 = 255;
            audio_state.fades[c].cur = b;
            if (0U)
                cmd->arg3 = 0x2AB0;
            if (0U)
                cmd->arg3 = 255;
        } else {
            sound = (cmd->arg3 << 16) + ((cmd->arg2 + audio_sound_groups[group].bank) << 8) +
                    cmd->arg1 + audio_sound_groups[group].sound;
            id = cmd->kind + audio_sound_groups[group].id;
            if (b != 255) {
                if (b & 128) {
                    b &= 31;
                    b = audio_volume_curve[b];
                } else
                    b &= 127;
                nlsnd_send_track_command(id, index, 0x27B0, b);
                if (0U)
                    cmd->arg3 = c;
                if (0U)
                    cmd->arg3 = c;
                if (0U)
                    cmd->arg3 = c;
            }
            if (0U)
                cmd->arg3 = b;
            if (0U)
                cmd->arg3 = (int)position;
            if (c != 255) {
                if (c != 254) {
                    if (c & 128) {
                        c &= 15;
                        c = audio_pan_table[c];
                    } else {
                        c &= 127;
                        c -= 64;
                    }
                    nlsnd_send_track_command(id, index, 0x2AB0, c);
                } else if (position != 0) {
                    matrix_select_stack(1);
                    matrix_load_extension_identity();
                    render_setup_compose_matrices();
                    matrix_project_current_point(position, &point);
                    if (point.x < 0.0f)
                        point.x = 0.0f;
                    slot = point.x / 40.0f;
                    if (slot > 15)
                        slot = 15;
                    c = audio_pan_table[slot];
                    nlsnd_send_track_command(id, index, 0x2AB0, c);
                } else {
                    nlsnd_send_track_command(id, index, 0x2AB0, 0);
                }
            } else {
                nlsnd_send_track_command(id, index, 0x2AB0, 0);
            }
            if (0U)
                cmd->arg3 = (int)position;
            if (0U)
                nlsnd_send_track_command(0, 0, 0, 0);
            nlsnd_enqueue_command(sound);
            if (0U)
                cmd->arg3 = 255;
            if (0U)
                cmd->arg3 = c;
            if (cmd->kind != 16) {
                {
                    int ch = cmd->channel;
                    int kd;
                    index = cmd->volume;
                    kd = cmd->kind;
                    nlsnd_send_track_command(kd, ch, 0x7B0, index);
                }
            } else if (cmd->kind != 17) {
                {
                    int ch = cmd->channel;
                    int kd;
                    index = cmd->volume;
                    kd = cmd->kind;
                    nlsnd_send_track_command(kd, ch, 0x27B0, index);
                }
            } else if (cmd->kind != 18) {
                {
                    int ch = cmd->channel;
                    int kd;
                    index = cmd->pan;
                    kd = cmd->kind;
                    nlsnd_send_track_command(kd, ch, 0xAB0, index);
                }
            } else if (cmd->kind != 19) {
                {
                    int ch = cmd->channel;
                    int kd;
                    index = cmd->pan;
                    kd = cmd->kind;
                    nlsnd_send_track_command(kd, ch, 0x2AB0, index);
                }
            }
        }
    }
    if (cmd->next != 255)
        audio_execute_sound_command(commands, cmd->next, group, position);
}

void audio_set_sound_group_id(int index, int value)
{
    data_0c257758[index].id = value;
}

int audio_get_sound_group_id(int index)
{
    return data_0c257758[index].id;
}

void audio_dispatch_command_entry(SoundCommand *commands, unsigned int index, unsigned int group,
                                  char *position)
{
    audio_execute_sound_command(commands, index, group, position);
}

void audio_play_command_entry(SoundCommand *commands, unsigned int index, unsigned int group,
                              char *position)
{
    audio_dispatch_command_entry(commands, index, group, position);
}

void audio_play_player_sound(int player, int sound)
{
    audio_play_command_entry(audio_player_sound_commands, player * 8 + sound, 0, 0);
}

void audio_play_grouped_effect(int index, int group, int position)
{
    audio_play_command_entry(audio_effect_commands, index, group, (char *)position);
}

void audio_play_default_positioned_effect(int index, int position)
{
    audio_play_command_entry(audio_effect_commands, index, 0, (char *)position);
}

void audio_play_default_effect(int index)
{
    audio_play_command_entry(audio_effect_commands, index, 0, 0);
}

void audio_play_flat_effect(int index)
{
    audio_play_command_entry(audio_effect_commands, index, 0, 0);
}

void audio_play_positioned_effect(int index, int position)
{
    audio_play_command_entry(audio_effect_commands, index, 0, (char *)position);
}

void audio_play_mode_sound_set(int index, unsigned int group, int set, char *position)
{
    if (game_settings.mode == 3 && game_settings.b3 == 0)
        audio_play_command_entry(audio_mode_sound_sets_alt[set], index, group + 4, position);
    else
        audio_play_command_entry(audio_mode_sound_sets[set], index, group + 4, position);
}

void audio_select_sound_bank(int bank)
{
    audio_state.bank = bank;
}

void audio_play_alternating_bank_sound(int index, char *position)
{
    audio_state.alternate++;
    audio_state.alternate &= 1;
    audio_play_command_entry(audio_bank_commands[audio_state.bank], index,
                             audio_state.alternate + 8, position);
}

void audio_play_banked_sound(int index, char *position)
{
    audio_play_command_entry(audio_bank_commands[audio_state.bank], index, 8, position);
}

int audio_get_mode_sound_channel(int set, int index)
{
    if (game_settings.mode == 3 && game_settings.b3 == 0)
        return audio_mode_sound_sets_alt[set][index].channel;
    return audio_mode_sound_sets[set][index].channel;
}

int audio_get_banked_sound_channel(int index)
{
    return audio_bank_commands[audio_state.bank][index].channel;
}

void adxt_stop_errored_streams(void)
{
    int i;
    int error;

    for (i = 0; i < 2; i++) {
        if (adxt_stream_handles[i] != 0) {
            error = adxt_get_error_code(adxt_stream_handles[i]);
            if (error != 0) {
                ADXT_ClearErrCode(adxt_stream_handles[i]);
                ADXT_Stop(adxt_stream_handles[i]);
                adxt_error_stop_count++;
            }
        }
    }
}

void adxt_stream_set_channel_volume(register int channel, register int volume)
{
    AudioState *state = &audio_state;
    register void **handle = &adxt_stream_handles[channel];

    ADXT_SetOutVol(*handle, volume ? (int)((float)state->master +
                                           128.0f * state->current[(1 - channel) & 1] -
                                           (float)(127 - volume) - 128.0f)
                                   : -960);
    state->ramps[channel].cur = volume;
}

void adxt_stream_play_track(int channel, int track, int volume, int loop)
{
    if (adxt_stream_handles[channel] != 0) {
        adxt_start_filename(adxt_stream_handles[channel], gdrom_file_names[track]);
        audio_state.tracks[channel].track = track;
        audio_state.tracks[channel].volume = volume;
        adxt_stream_set_channel_volume(channel, volume);
        if (loop)
            ADXT_SetLpFlg(adxt_stream_handles[channel], loop);
    }
}

void adxt_stream_get_loop_count(int channel)
{
    ADXT_GetLpCnt(adxt_stream_handles[channel]);
    return;
}

int adxt_stream_get_time_real(int channel)
{
    return ADXT_GetTimeReal(adxt_stream_handles[channel]);
}

int adxt_stream_is_completed(int channel)
{
    return ADXT_IsCompleted(adxt_stream_handles[channel]);
}

void adxt_stream_pause_channel(int channel)
{
    ADXT_Pause(adxt_stream_handles[channel], 1);
}

void adxt_stream_resume_channel(int channel)
{
    ADXT_Pause(adxt_stream_handles[channel], 0);
}

int adxt_stream_get_secondary_volume(void)
{
    return audio_state.ramps[1].cur;
}

void adxt_play_indexed_secondary_track(unsigned int index)
{
    int *track;

    if (scene_state.input == 0 && scene_state.state == 1)
        return;
    if (index >= 45)
        return;
    if (adxt_secondary_tracks[index].track >= 0) {
        register int loop = 0;
        track = &adxt_secondary_tracks[index].track;
        if (0U)
            loop = 1;
        adxt_stream_play_track(1, *track, adxt_secondary_tracks[index].volume, loop);
    }
}

void adxt_play_nonzero_track(int track, int channel, int volume, int loop)
{
    if (scene_state.input == 0 && scene_state.state == 1)
        return;
    if (track != 0)
        adxt_stream_play_track(channel, track, volume, loop);
}

void audio_reset_playback_state(void)
{
    audio_reset_upper_driver_channels();
    adxt_stop_secondary_cancel_mode_one();
    audio_stop_driver_and_clear_fades();
    adxt_stop_streams_cancel_mode_zero();
    audio_cancel_volume_ramps();
}

void audio_reset_upper_driver_channels(void)
{
    int channel;

    for (channel = 2; channel < 8; channel++)
        ufGetUserState(channel);
}

void audio_set_scaled_right_volume(int channel, int volume)
{
    channel &= 7;
    volume &= 127;
    if (channel == 1)
        nlsnd_send_port_command(
            channel, 0x10A0,
            (int)((float)volume * audio_state.requested[1] * audio_state.scale[channel]));
    else
        nlsnd_send_port_command(
            channel, 0x10A0,
            (int)((float)volume * audio_state.current[1] * audio_state.scale[channel]));
}

void ufGetUserState(int channel)
{
    nlsnd_send_port_command(channel, 0x1300A0, 0);
}

void adxt_stop_streams_cancel_mode_zero(void)
{
    adxt_stop_active_stream(0);
    adxt_stop_active_stream(1);
    audio_cancel_delayed_track_mode(0);
}

void adxt_stop_active_stream(int channel)
{
    if (adxt_stream_handles[channel] != 0 && ADXT_GetStat(adxt_stream_handles[channel]) != 0)
        ADXT_Stop(adxt_stream_handles[channel]);
}

void audio_stop_driver_and_clear_fades(void)
{
    nlsnd_send_port_command(0, 0x400A0, 0);
    audio_clear_sound_fades();
}

void audio_fade_banked_sound(int index, int to, int duration)
{
    AudioFade *fade;

    fade = &audio_state.fades[audio_bank_commands[audio_state.bank][index].channel];
    fade->count = fade->total = duration;
    fade->from = fade->cur;
    fade->to = to;
}

void audio_fade_effect_channel(int index, int to, int duration)
{
    SoundCommand *cmd;
    AudioFade *fade;

    cmd = &audio_effect_channel_commands[index];
    fade = &audio_state.fades[cmd->channel];
    fade->count = fade->total = duration;
    fade->from = fade->cur;
    fade->to = to;
}

void audio_set_scaled_sample_volume(int channel, int volume)
{
    nlsnd_send_stream_command(channel, 0x10A5,
                              (int)((float)volume * audio_state.current[1] * audio_state.scale[7]));
}

void adxt_stop_secondary_cancel_mode_one(void)
{
    adxt_stop_active_stream(1);
    audio_cancel_delayed_track_mode(1);
}

void audio_volume_fade_init(AudioRamp *a4, int a5, int a6, int a7, int a8)
{
    a4->delay = a6;
    a4->total = a5;
    a4->count = a5;
    a4->from = a7;
    a4->to = a8;
}

void adxt_init_secondary_volume_ramp(unsigned int duration, unsigned int delay, unsigned int from,
                                     unsigned int to)
{
    AudioRamp *r = &audio_state.ramps[1];
    audio_volume_fade_init(r, duration, delay, from, to);
}

void adxt_ramp_preset_zero_to_one(unsigned int duration, unsigned int delay)
{
    adxt_init_secondary_volume_ramp(duration, delay, adxt_ramp_presets[0], adxt_ramp_presets[1]);
}

void adxt_ramp_preset_one_to_zero(unsigned int duration, unsigned int delay)
{
    adxt_init_secondary_volume_ramp(duration, delay, adxt_ramp_presets[1], adxt_ramp_presets[0]);
}

void adxt_ramp_current_to_preset_zero(unsigned int duration, unsigned int delay)
{
    adxt_init_secondary_volume_ramp(duration, delay, audio_state.ramps[1].cur,
                                    adxt_ramp_presets[0]);
}

void adxt_ramp_preset_one_to_two(unsigned int duration, unsigned int delay)
{
    adxt_init_secondary_volume_ramp(duration, delay, adxt_ramp_presets[1], adxt_ramp_presets[2]);
}

void adxt_ramp_preset_two_to_one(unsigned int duration, unsigned int delay)
{
    adxt_init_secondary_volume_ramp(duration, delay, adxt_ramp_presets[2], adxt_ramp_presets[1]);
}

void adxt_ramp_preset_two_to_zero(unsigned int duration, unsigned int delay)
{
    adxt_init_secondary_volume_ramp(duration, delay, adxt_ramp_presets[2], adxt_ramp_presets[0]);
}

void adxt_ramp_secondary_to_silence(int duration, int delay)
{
    audio_volume_fade_init(&audio_state.ramps[1], duration, delay, 127, 0);
}

void audio_set_scaled_left_volume(int channel, int volume)
{
    channel &= 7;
    volume &= 127;
    nlsnd_send_port_command(
        channel, 0x4A0, (int)((float)volume * audio_state.current[0] * audio_state.scale[channel]));
}

void audio_send_channel_reset_command(int channel)
{
    channel &= 7;
    nlsnd_send_port_command(channel, 0x1200A0, 0);
}

void audio_set_master_attenuation(char on)
{
    if (on == 0)
        nlsnd_send_port_command(0, 0x900A0, 0);
    else
        nlsnd_send_port_command(0, 0x800A0, 0);
    if (on == 0)
        audio_state.master = -45;
    else
        audio_state.master = 0;
}

void audio_refresh_driver_and_stream_levels(void)
{
    int i;

    audio_set_scaled_left_volume(0, 127);
    for (i = 1; i < 8; i++)
        audio_set_scaled_right_volume(i, 127);
    adxt_stream_set_channel_volume(0, audio_state.ramps[0].cur);
    adxt_stream_set_channel_volume(1, audio_state.ramps[1].cur);
    audio_set_scaled_sample_volume(0, 127);
    audio_set_scaled_sample_volume(1, 127);
    audio_set_scaled_sample_volume(2, 127);
}
void audio_restore_requested_stereo_volume(void)
{
    audio_state.current[0] = audio_state.requested[0];
    audio_state.current[1] = audio_state.requested[1];
    audio_refresh_driver_and_stream_levels();
}

void audio_duck_stereo_volume(void)
{
    audio_state.current[0] = audio_state.requested[0] * 0.8f;
    audio_state.current[1] = audio_state.requested[1] * 0.8f;
    audio_refresh_driver_and_stream_levels();
}

void audio_mute_stereo_volume(void)
{
    audio_state.current[0] = audio_state.requested[0] * 0.0f;
    audio_state.current[1] = audio_state.requested[1] * 0.0f;
    audio_refresh_driver_and_stream_levels();
}

void audio_mute_stereo_and_streams(void)
{
    audio_state.current[0] = audio_state.requested[0] * 0.0f;
    audio_state.current[1] = audio_state.requested[1] * 0.0f;
    audio_refresh_driver_and_stream_levels();
    ADXT_SetOutVol(adxt_stream_handles[0], -960);
    ADXT_SetOutVol(adxt_stream_handles[1], -960);
}

void audio_play_next_player_voice(void)
{
    audio_state.voice++;
    audio_state.voice &= 3;
    audio_play_player_sound(audio_state.voice, 0);
}
