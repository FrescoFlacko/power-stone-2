/* @unit 0c04644c-0c04666c @fill 00 */
extern int vmu_net_slot_mask(void);
extern int vmu_backup_device_switch_step(int);
extern void vmu_player_prefs_load_defaults(int);
#define scan_step (*step)
extern unsigned char vmu_profile_probe_phase[1];
#define scan_done vmu_profile_scan_done.value
extern struct ScanStatus {
    signed char value;
} vmu_profile_scan_done;

int menu_vmu_probe_step(void)
{
    int result;
    unsigned char *step = vmu_profile_probe_phase;
    void (*initialize)(int);
    int (*probe)(int);
    switch (initialize = vmu_player_prefs_load_defaults, probe = vmu_backup_device_switch_step,
            scan_step) {
    case 0:
        if ((result = vmu_net_slot_mask()) != -1)
            goto mask_first;
        break;
    mask_first:
        if (result & 1) {
            ++scan_step;
        } else {
            ++scan_step;
            ++scan_step;
            break;
        }
    case 1:
        if ((result = probe(0)) == -1)
            return scan_done;
        if (!result)
            initialize(0);
        ++scan_step;
        ++scan_step;
        ++scan_step;
        break;
    case 2:
        if ((result = vmu_net_slot_mask()) == -1)
            break;
        if (result & 2) {
            ++scan_step;
        } else {
            ++scan_step;
            ++scan_step;
            break;
        }
    case 3:
        if ((result = probe(1)) == -1)
            break;
        if (result == 0)
            initialize(0);
        ++scan_step;
        break;
    case 4:
        if ((result = vmu_net_slot_mask()) == -1)
            break;
        if (result & 4) {
            ++scan_step;
        } else {
            ++scan_step;
            ++scan_step;
            break;
        }
    case 5:
        if ((result = probe(2)) == -1)
            break;
        if (result == 0)
            initialize(1);
        ++scan_step;
        ++scan_step;
        ++scan_step;
        break;
    case 6:
        if ((result = vmu_net_slot_mask()) == -1)
            break;
        if (result & 8) {
            ++scan_step;
        } else {
            ++scan_step;
            ++scan_step;
            break;
        }
    case 7:
        if ((result = probe(3)) == -1)
            break;
        if (result == 0)
            initialize(1);
        ++scan_step;
        break;
    case 8:
        if ((result = vmu_net_slot_mask()) == -1)
            break;
        if (result & 16) {
            ++scan_step;
        } else {
            ++scan_step;
            ++scan_step;
            break;
        }
    case 9:
        if ((result = probe(4)) == -1)
            break;
        if (result == 0)
            initialize(2);
        ++scan_step;
        ++scan_step;
        ++scan_step;
        break;
    case 10:
        if ((result = vmu_net_slot_mask()) == -1)
            break;
        if (result & 32) {
            ++scan_step;
        } else {
            ++scan_step;
            ++scan_step;
            break;
        }
    case 11:
        if ((result = probe(5)) == -1)
            break;
        if (result == 0)
            initialize(2);
        ++scan_step;
        break;
    case 12:
        if ((result = vmu_net_slot_mask()) == -1)
            break;
        if (result & 64) {
            ++scan_step;
        } else {
            ++scan_step;
            ++scan_step;
            break;
        }
    case 13:
        if ((result = probe(6)) == -1)
            break;
        if (result == 0)
            initialize(3);
        ++scan_step;
        ++scan_step;
        ++scan_step;
        break;
    case 14:
        if ((result = vmu_net_slot_mask()) == -1)
            break;
        if (result & 128) {
            ++scan_step;
            goto last_slot;
        }
        ++scan_step;
        ++scan_step;
        break;
    case 15:
    last_slot:
        if ((result = probe(7)) != -1)
            goto update_last;
        break;
    update_last:
        if (result != 0) {
            ++scan_step;
            break;
        }
        initialize(3);
        ++scan_step;
        break;
    default:
        scan_done = 1;
        break;
    }
    if (0U)
        probe(0);
    return scan_done;
}
