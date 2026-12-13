/* @unit 0c059d30-0c05a0b8 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef ModelBlend Model;

extern GamePlayer player_table[];
extern int player_sfx_map[];
extern int player_voice_alt_form_map[];
extern int player_env_cue_sounds_bank0[];
extern int player_env_cue_sounds_bank1[];
extern int player_env_cue_sounds[];
extern int player_env_cue_sounds_bank3[];
extern void audio_play_grouped_effect(int, int, Vec3 *);
extern void audio_play_mode_sound_set(int, int, int, int);
extern void audio_play_alternating_bank_sound(int, Vec3 *);

void player_sfx_play(int, int);
void player_voice_play(GamePlayer *, int);

void player_audio_trigger_round_cues(void)
{
    int i;
    for (i = 0; i < 4; ++i) {
        GamePlayer *p;
        player_sfx_play(i, 77);
        p = &player_table[i];
        if (p->present) {
            if (p->kind == 10)
                player_voice_play(p, 33);
            if (player_table[i].kind == 11)
                player_voice_play(p, 38);
            if (player_table[i].kind == 8)
                player_voice_play(p, 34);
            if (player_table[i].kind == 2)
                player_voice_play(p, 34);
        }
    }
}

void player_sfx_play_mapped(int player, int sound)
{
    player &= 3;
    audio_play_grouped_effect(player_sfx_map[sound], player, &player_table[player].position);
}

void player_sfx_play_mapped_at(int player, int sound, Vec3 *position)
{
    player &= 3;
    audio_play_grouped_effect(player_sfx_map[sound], player, position);
}

void player_sfx_play(int player, int sound)
{
    audio_play_grouped_effect(sound, player, &player_table[player].position);
}

void player_sfx_play_at(int player, int sound, Vec3 *position)
{
    audio_play_grouped_effect(sound, player, position);
}

void player_sfx_play_on_model_level(GamePlayer *p, int level, int sound)
{
    if ((int)((Model *)p->model)->frame == level)
        player_sfx_play(p->player, sound);
}

void player_voice_play(GamePlayer *p, int voice)
{
    if (p->kind == 10 && p->form && voice < 24)
        voice = player_voice_alt_form_map[voice];
    audio_play_mode_sound_set(voice, p->player, p->kind, (int)&p->position);
}

void player_voice_play_at(GamePlayer *p, int voice, Vec3 *position)
{
    if (p->kind == 10 && p->form && voice < 24)
        voice = player_voice_alt_form_map[voice];
    audio_play_mode_sound_set(voice, p->player, p->kind, (int)position);
}

void player_voice_play_on_model_level(GamePlayer *p, int level, int voice)
{
    if ((int)((Model *)p->model)->frame == level)
        player_voice_play(p, voice);
}

void player_sfx_play_footstep_variant(int player, int quiet)
{
    if (quiet == 0)
        player_sfx_play(player, 13);
    else
        player_sfx_play(player, 15);
}

void player_audio_play_ko_and_voice(int player)
{
    player_sfx_play(player, 15);
    player_voice_play(&player_table[player], 0);
}

void player_env_cue_play_bank0(int player, int cue)
{
    if (cue > 7)
        return;
    if (player_env_cue_sounds_bank0[cue] < 0)
        return;
    audio_play_alternating_bank_sound(player_env_cue_sounds_bank0[cue],
                                      &player_table[player].position);
}

void player_env_cue_play_bank1(int player, int cue)
{
    if (cue > 7)
        return;
    if (player_env_cue_sounds_bank1[cue] < 0)
        return;
    audio_play_alternating_bank_sound(player_env_cue_sounds_bank1[cue],
                                      &player_table[player].position);
}

void player_env_cue_play_bank2(int player, int cue, int alternate)
{
    GamePlayer *p;
    if (cue > 7)
        return;
    if (player_env_cue_sounds[cue] < 0)
        return;
    p = &player_table[player];
    if (alternate == 0) {
        audio_play_alternating_bank_sound(player_env_cue_sounds[cue], &p->position);
    } else {
        audio_play_alternating_bank_sound(player_env_cue_sounds[cue] + 1, &p->position);
    }
}

void player_env_cue_play_bank3(int player, int cue)
{
    if (cue > 7)
        return;
    if (player_env_cue_sounds_bank3[cue] < 0)
        return;
    audio_play_alternating_bank_sound(player_env_cue_sounds_bank3[cue],
                                      &player_table[player].position);
}

void player_env_cue_play_fixed5(int player)
{
    audio_play_alternating_bank_sound(5, &player_table[player].position);
}

void player_voice_play_all_24(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        player_voice_play(&player_table[i], 24);
    }
}

void audio_sfx_play_system_offset(signed char sound)
{
    audio_play_grouped_effect(sound + 128, 0, 0);
}

void audio_voice_play_announcer(int sound, int channel)
{
    audio_play_mode_sound_set(sound, 0, 16, channel);
}
