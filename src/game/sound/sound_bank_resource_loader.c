/* @unit 0c05a0b8-0c05a344 @fill 00 */
#include "ps2_sound.h"
#include "ps2_fixed_addr.h"
typedef SoundBank Bank;
/* resource_scratch_memory: a fixed address on the Dreamcast build. With the symbol, SHC
   CSEs the address across the calls in sound_init_banks_and_streams (stack spill) and
   recolours the loader loop in sound_load_voice_and_stage_banks. */
extern unsigned int resource_scratch_memory;
#define SOUND_RAM PS2_FIXED_ADDR(char *, resource_scratch_memory, 0x0cb00000)
extern char audio_aica_driver_image[];
extern char adxt_stream_buffer[];
extern void *adxt_stream_handles[];
#define adxt_stream_handles ((int *)adxt_stream_handles) /* this unit's view */
extern int adxt_stream_handles_second[];
extern signed char sound_voice_slot_offset_flags[];
extern Bank sound_stage_banks[];
extern int sound_primary_voice_banks[];
extern int sound_alternate_voice_banks[];
extern int nlsnd_init_driver(char *, int);
extern int nlsnd_pack_unload_sync(int);
extern int resource_load_asset_to_scratch_b(int);
extern int nlsnd_pack_load_sync(char *, int);
extern void audio_play_player_sound(int, int);
extern void audio_set_debug_mode(int);
extern int audio_get_debug_mode(void);
extern int nlsnd_stream_configure_channels(int, int, int);
extern int adxt_create_stream_handle(int, char *, int);
extern void audio_set_stereo_volumes(int, int);
extern void audio_set_channel_volume_scale(int, int);
extern void audio_refresh_driver_and_stream_levels(void);
extern void audio_stop_driver_and_clear_fades(void);
extern void audio_select_sound_bank(int);
void sound_reset_dynamic_voice_banks(void);
void sound_load_voice_and_stage_banks(int *resources, int bank, int a, int b, int c, int d);

void sound_init_banks_and_streams(void)
{
    register int i;
    char *buf;
    int size;
    nlsnd_init_driver(audio_aica_driver_image, 0);
    for (i = 0; i < 8; i++)
        nlsnd_pack_unload_sync(i);
    resource_load_asset_to_scratch_b(0x53);
    nlsnd_pack_load_sync(SOUND_RAM, 1);
    audio_play_player_sound(0, 0x20);
    resource_load_asset_to_scratch_b(0x51);
    nlsnd_pack_load_sync(SOUND_RAM, 2);
    audio_set_debug_mode(1);
    nlsnd_stream_configure_channels(1, 1, 0);
    size = 0x2d0c4;
    adxt_stream_handles[0] = adxt_create_stream_handle(1, buf = adxt_stream_buffer, size);
    adxt_stream_handles_second[0] = adxt_create_stream_handle(2, (char *)((int)buf + size), size);
    audio_set_stereo_volumes(0x7f, 0x7f);
    audio_set_channel_volume_scale(0, 0x7f);
    audio_set_channel_volume_scale(1, 0x7f);
    audio_set_channel_volume_scale(2, 0x7f);
    for (i = 3; i < 7; i++)
        audio_set_channel_volume_scale(i, 0x7c);
    audio_set_channel_volume_scale(7, 0x7c);
    audio_refresh_driver_and_stream_levels();
}

void sound_reset_dynamic_voice_banks(void)
{
    nlsnd_pack_unload_sync(7);
    nlsnd_pack_unload_sync(6);
    nlsnd_pack_unload_sync(5);
    nlsnd_pack_unload_sync(4);
    nlsnd_pack_unload_sync(3);
    if (audio_get_debug_mode() == 0) {
        resource_load_asset_to_scratch_b(0x51);
        nlsnd_pack_load_sync(SOUND_RAM, 2);
        audio_set_debug_mode(1);
        audio_set_channel_volume_scale(2, 0x7f);
        audio_refresh_driver_and_stream_levels();
    }
}

void sound_load_voice_and_stage_banks(int *resources, int bank, int a, int b, int c, int d)
{
    int indices[4], i;
    unsigned int resource;
    int (*load_voice)(char *, int);
    int (*load_res)(int);
    audio_stop_driver_and_clear_fades();
    sound_reset_dynamic_voice_banks();
    indices[0] = a;
    indices[1] = b;
    indices[2] = c;
    indices[3] = d;
    load_voice = nlsnd_pack_load_sync;
    load_res = resource_load_asset_to_scratch_b;
    for (i = 0; i < 4; i++) {
        if (indices[i] < 0)
            continue;
        resource = resources[indices[i]];
        if (sound_voice_slot_offset_flags[indices[i]])
            resource += i;
        load_res(resource);
        load_voice(SOUND_RAM, i + 3);
    }
    if (bank >= 0) {
        audio_select_sound_bank(bank);
        load_res(sound_stage_banks[bank].resource);
        load_voice(SOUND_RAM, 7);
    }
    for (i = 3; i < 7; i++)
        audio_set_channel_volume_scale(i, 124);
    if (bank >= 0)
        audio_set_channel_volume_scale(7, sound_stage_banks[bank].volume);
    audio_refresh_driver_and_stream_levels();
}

void sound_load_primary_voice_banks(unsigned int bank, unsigned int a, unsigned int b,
                                    unsigned int c, unsigned int d)
{
    int *table = sound_primary_voice_banks;
    sound_load_voice_and_stage_banks(table, bank, a, b, c, d);
}

void sound_load_alternate_voice_banks(unsigned int bank, unsigned int a, unsigned int b,
                                      unsigned int c, unsigned int d)
{
    int *table = sound_alternate_voice_banks;
    sound_load_voice_and_stage_banks(table, bank, a, b, c, d);
}
