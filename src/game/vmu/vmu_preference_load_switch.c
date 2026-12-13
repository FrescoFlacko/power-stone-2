/* @unit 0c03d358-0c03d5e0 @fill 00 -extra=a=400 */
#include "ps2_vmu_data.h"
#include "ps2_vmu.h"
/* Per-player preference bytes in the game state, their defaults, the preference-file load and the
   backup-device switch state machine (unmount the current device, mount the requested one, load). */
typedef struct Preference {
    unsigned char a[5];
} Preference;
typedef struct PreferenceExtra {
    unsigned char b[4];
} PreferenceExtra;
typedef struct GameState {
    char pad000[0x152];
    Preference pref[4]; /* 0x152 */
    char pad166[0x16f - 0x166];
    PreferenceExtra extra[4]; /* 0x16f */
} GameState;
extern GameState game_state;
extern BackupCard vmu_backup_devices[8];
extern VmuFileName vmu_exec_file_name;
extern char vmu_block_buffer[];
/* default preference bytes: a[0..4] then b[0..3] */
extern unsigned char vmu_pref_default_a0[];
extern unsigned char vmu_pref_default_a1[];
extern unsigned char vmu_pref_default_a2[];
extern unsigned char vmu_pref_default_a3[];
extern unsigned char vmu_pref_default_a4[];
extern unsigned char vmu_pref_default_extra0[];
extern unsigned char vmu_pref_default_extra1[];
extern unsigned char vmu_pref_default_extra2[];
extern unsigned char vmu_pref_default_extra3[];
extern unsigned int vmu_io_busy;
extern int vmu_mounted_card;
extern int vmu_requested_card;
extern signed char vmu_io_phase;
extern int vmu_switch_busy;
extern char vmu_mount_work[];

#define BUSY vmu_io_busy
#define CURRENT vmu_mounted_card
#define REQUESTED vmu_requested_card
#define PHASE vmu_io_phase
#define SWITCHING vmu_switch_busy
#define WORK vmu_mount_work
int buLoadFileEx(int, char *, char *, int, int);
int buUnmount(int);
int buMountDisk(int, void *, int);
void vmu_lcd_unpack_busy_icon(void);
void vmu_lcd_unpack_idle_icon(void);
void vmu_lcd_show_icon(int);

void vmu_player_prefs_clear(int n)
{
    game_state.pref[n].a[0] = 0;
    game_state.pref[n].a[1] = 0;
    game_state.pref[n].a[2] = 0;
    game_state.pref[n].a[3] = 0;
    game_state.pref[n].a[4] = 0;
    game_state.extra[n].b[0] = 0;
    game_state.extra[n].b[1] = 0;
    game_state.extra[n].b[2] = 0;
    game_state.extra[n].b[3] = 0;
}

void vmu_player_prefs_load_defaults(int n)
{
    game_state.pref[n].a[0] = vmu_pref_default_a0[0];
    game_state.pref[n].a[1] = vmu_pref_default_a1[0];
    game_state.pref[n].a[2] = vmu_pref_default_a2[0];
    game_state.pref[n].a[3] = vmu_pref_default_a3[0];
    game_state.pref[n].a[4] = vmu_pref_default_a4[0];
    game_state.extra[n].b[0] = vmu_pref_default_extra0[0];
    game_state.extra[n].b[1] = vmu_pref_default_extra1[0];
    game_state.extra[n].b[2] = vmu_pref_default_extra2[0];
    game_state.extra[n].b[3] = vmu_pref_default_extra3[0];
}

int vmu_preference_file_load(int port)
{
    return buLoadFileEx(port, vmu_exec_file_name.name, vmu_block_buffer, 5, 1);
}

int vmu_backup_device_switch_step(int device)
{
    int rc;
    switch (PHASE) {
    case 0:
        SWITCHING = 1;
        REQUESTED = device;
        vmu_lcd_unpack_busy_icon();
        vmu_lcd_show_icon(REQUESTED);
        PHASE = 1;
    case 1:
        if (CURRENT == REQUESTED) {
            PHASE = 3;
            break;
        }
        if (CURRENT != -1) {
            if (!BUSY) {
                rc = buUnmount(vmu_backup_devices[CURRENT].card);
                if (!rc) {
                    vmu_backup_devices[CURRENT].event = 18;
                    CURRENT = -1;
                    PHASE = 2;
                }
            }
            break;
        }
        PHASE = 2;
        break;
    case 2:
        if (!BUSY) {
            int r = REQUESTED;
            rc = buMountDisk(vmu_backup_devices[r].card, WORK,
                             (vmu_backup_devices[r].blocks << 9) + 32);
            if (!rc) {
                BUSY = 1;
                PHASE = 3;
            }
        }
        break;
    case 3:
        if (!BUSY) {
            if (CURRENT == REQUESTED) {
                rc = vmu_preference_file_load(vmu_backup_devices[CURRENT].card);
                if (!rc) {
                    BUSY = 1;
                    PHASE = 4;
                }
            } else {
                PHASE = 4;
            }
        }
        break;
    case 4:
        if (!BUSY) {
            vmu_lcd_unpack_idle_icon();
            vmu_lcd_show_icon(REQUESTED);
            PHASE = 0;
            SWITCHING = 0;
            return vmu_backup_devices[REQUESTED].status;
        }
        break;
    }
    return -1;
}
