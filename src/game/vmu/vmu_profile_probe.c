/* @unit 0c0460fc-0c04644c @fill 00 -extra=a=400 */
#include "ps2_vmu_data.h"
#include "ps2_main_state.h"
typedef unsigned char U8;
typedef struct {
    U8 pad0[8];
    U8 keys[2][7][2];
    U8 pad36[40];
    U8 unlocked[143];
    U8 pad219[231];
    U8 option0;
    U8 option1;
} Options;
extern Options game_save_data;
extern VmuProfileRecord vmu_profile_records[2];
extern GameState game_state;
extern unsigned char vmu_profile_probe_phase;
extern struct {
    signed char value;
} vmu_profile_scan_done;
extern unsigned char vmu_profile_probe_results[2];
extern void vmu_reset_gameplay_save_data(void);
extern void vmu_player_prefs_clear(int);
extern void vmu_profile_record_reset(int);
extern int vmu_save_slot_mask(void);
extern int vmu_net_slot_mask(void);
extern int vmu_load_game_data_step(int);
extern int vmu_backup_device_switch_step(int);
extern void vmu_player_prefs_load_defaults(int);

void vmu_profile_record_pack(void)
{
    int i, j, k;
    vmu_profile_records[0].header[0] = game_save_data.option0;
    vmu_profile_records[0].header[1] = game_save_data.option1;
    for (i = 0; i < 143; i++) {
        if (game_save_data.unlocked[i])
            vmu_profile_records[0].words[i / 32] |= (1 << i);
    }
    for (i = 0; i < 2; i++)
        for (j = 0; j < 7; j++)
            for (k = 0; k < 2; k++)
                vmu_profile_records[0].controls[i].keys[j][k] = game_save_data.keys[i][j][k];
    for (i = 0; i < 2; i++)
        for (j = 0; j < 5; j++)
            vmu_profile_records[0].controls[i].option[j] = game_state.picks[i][j];
    for (i = 0; i < 2; i++)
        for (j = 0; j < 4; j++)
            vmu_profile_records[0].controls[i].setting[j] = game_state.selection[i][j];
}

void vmu_profile_probe_init(void)
{
    vmu_profile_probe_phase = 0;
    vmu_profile_scan_done.value = 0;
    vmu_profile_probe_results[0] = 0;
    vmu_profile_probe_results[1] = 0;
    vmu_reset_gameplay_save_data();
    vmu_player_prefs_clear(0);
    vmu_player_prefs_clear(1);
    vmu_profile_record_reset(0);
}

int vmu_profile_probe_step(unsigned char *out)
{
    int result;
    switch (vmu_profile_probe_phase) {
    case 0:
        if ((result = vmu_save_slot_mask()) != -1) {
            if (result & 1) {
                ++vmu_profile_probe_phase;
            } else {
                ++vmu_profile_probe_phase;
                ++vmu_profile_probe_phase;
                break;
            }
        } else {
            break;
        }
    case 1:
        if (vmu_load_game_data_step(0) == -1)
            break;
        ++vmu_profile_probe_phase;
        break;
    case 2:
        if ((result = vmu_net_slot_mask()) == -1)
            break;
        if (result & 1) {
            ++vmu_profile_probe_phase;
        } else {
            ++vmu_profile_probe_phase;
            ++vmu_profile_probe_phase;
            break;
        }
    case 3:
        if ((result = vmu_backup_device_switch_step(0)) != -1) {
            if (result == 0) {
                vmu_player_prefs_load_defaults(0);
                vmu_profile_probe_results[0] = 1;
                ++vmu_profile_probe_phase;
                ++vmu_profile_probe_phase;
            }
            ++vmu_profile_probe_phase;
        }
        break;
    case 4:
        if ((result = vmu_net_slot_mask()) != -1) {
            if (result & 2) {
                ++vmu_profile_probe_phase;
            } else {
                ++vmu_profile_probe_phase;
                ++vmu_profile_probe_phase;
                break;
            }
        } else {
            break;
        }
    case 5:
        if ((result = vmu_backup_device_switch_step(1)) == -1)
            break;
        if (result == 0) {
            vmu_player_prefs_load_defaults(0);
            vmu_profile_probe_results[0] = 2;
        }
        ++vmu_profile_probe_phase;
        break;
    case 6:
        if ((result = vmu_net_slot_mask()) == -1)
            break;
        if (result & 4) {
            ++vmu_profile_probe_phase;
        } else {
            ++vmu_profile_probe_phase;
            ++vmu_profile_probe_phase;
            break;
        }
    case 7:
        if ((result = vmu_backup_device_switch_step(2)) == -1)
            break;
        if (result == 0) {
            vmu_player_prefs_load_defaults(1);
            vmu_profile_probe_results[1] = 1;
            ++vmu_profile_probe_phase;
            ++vmu_profile_probe_phase;
        }
        ++vmu_profile_probe_phase;
        break;
    case 8:
        if ((result = vmu_net_slot_mask()) != -1) {
            if (result & 8) {
                ++vmu_profile_probe_phase;
            } else {
                ++vmu_profile_probe_phase;
                ++vmu_profile_probe_phase;
                break;
            }
        } else {
            break;
        }
    case 9:
        if ((result = vmu_backup_device_switch_step(3)) == -1)
            break;
        if (result == 0) {
            vmu_player_prefs_load_defaults(1);
            vmu_profile_probe_results[1] = 2;
        }
        ++vmu_profile_probe_phase;
        break;
    default:
        vmu_profile_record_pack();
        out[0] = vmu_profile_probe_results[0];
        out[1] = vmu_profile_probe_results[1];
        vmu_profile_scan_done.value = 1;
        break;
    }
    return vmu_profile_scan_done.value;
}

void vmu_profile_probe_reset(void)
{
    vmu_profile_probe_phase = 0;
    vmu_profile_scan_done.value = 0;
    vmu_player_prefs_clear(0);
    vmu_player_prefs_clear(1);
    vmu_player_prefs_clear(2);
    vmu_player_prefs_clear(3);
}
