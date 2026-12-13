/* @unit 0c17594c-0c175a4c @fill 00 */
#include "ps2_actor.h"
#include "ps2_system.h"
extern DebugSoundTestState debug_sound_test_state;
extern int debug_sound_test_volumes[5];
extern char audio_log_entries[80];
extern int audio_log_values[10];
extern signed char current_stage;
extern unsigned char scene_state_mode8[];
extern int audio_log_ring_head;
extern int debug_sound_test_value_limits[];
extern GamePlayer player_table[4];
extern void *memset(void *, int, unsigned int);
extern void sound_load_primary_voice_banks(int, int, int, int, int);
extern int nlsnd_get_free_bank_ram(void);
extern int adxt_get_entry_option(int);
extern int adxt_get_entry_channel(int);

void debug_sound_test_initialize_state(void)
{
    int i;
    memset(&debug_sound_test_state, 0,
           sizeof(debug_sound_test_state.menu) + sizeof(debug_sound_test_state.status));
    sound_load_primary_voice_banks(0, 0, 0, 0, 0);
    current_stage = 0;
    audio_log_ring_head = 0;
    memset(audio_log_entries, 0, sizeof(audio_log_entries));
    memset(audio_log_values, 0, sizeof(audio_log_values));
    debug_sound_test_state.status = nlsnd_get_free_bank_ram();
    debug_sound_test_value_limits[0] = 155;
    debug_sound_test_state.menu[0].vals[11] =
        adxt_get_entry_option(debug_sound_test_state.menu[0].vals[10]);
    debug_sound_test_state.menu[0].saved[11] =
        adxt_get_entry_channel(debug_sound_test_state.menu[0].vals[10]);
    for (i = 0; i < 4; i++) {
        player_table[i].present = 1;
    }
    for (i = 0; i < 5; i++) {
        debug_sound_test_volumes[i] = 127;
    }
    scene_state_mode8[0]++;
}
