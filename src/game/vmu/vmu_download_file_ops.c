/* @unit 0c03cd64-0c03d210 @fill 00 -extra=a=400 */
#include "ps2_vmu_data.h"
#include "ps2_vmu.h"
typedef struct {
    char pad_00[76];
    unsigned char points[192];
    char pad_10c[0x1b8 - 0x10c];
    int total;
    char pad_1bc[6];
    signed char rank_a, rank_b, rank_c;
    char pad_1c5[3];
    unsigned int flags[192];
} SaveProgress;


extern VmuDownloadPayload vmu_download_payload;
extern SaveProgress game_save_data;
extern signed char hidden_character_unlock_level;
extern unsigned char vmu_backup_file_image[];
extern char vmu_download_file_name[];
extern char vmu_mount_work[];
extern BackupCard vmu_backup_devices[];
extern unsigned int vmu_io_busy;
extern int vmu_mounted_card;
extern int vmu_requested_card;
extern signed char vmu_io_phase;
extern int vmu_switch_busy;

extern int buAnalyzeBackupFileImage(void *, void *);
extern int buGetFileSize(int, const void *);
extern int buLoadFile(int, const void *, void *, int);
extern int buDeleteFile(int, const void *);
extern int buUnmount(int);
extern int buMountDisk(int, void *, unsigned int);
extern void vmu_lcd_unpack_busy_icon(void);
extern void vmu_lcd_unpack_idle_icon(void);
extern void vmu_lcd_show_icon(int);
extern void vmu_reset_all_save_data(void);

void vmu_merge_download_progress(void)
{
    int i, value;
    for (i = 0; i < 192; ++i) {
        {
            int b = vmu_download_payload.points[i];
            int a = game_save_data.points[i];
            value = b + a;
        }
        if (value < 0)
            value = 0;
        if (value > 99)
            value = 99;
        game_save_data.points[i] = value;
    }
    for (i = 0; i < 192; ++i) {
        if (vmu_download_payload.unlocked[i])
            game_save_data.flags[i] |= 0x800;
    }
    {
        int d = vmu_download_payload.total;
        value = game_save_data.total;
        value += d;
    }
    if (value < 0)
        value = 0;
    if (value > 99999900)
        value = 99999900;
    game_save_data.total = value;

    {
        int rank = vmu_download_payload.rank_a;
        value = game_save_data.rank_a;
        if (value < rank)
            value = rank;
    }
    game_save_data.rank_a = value;
    hidden_character_unlock_level = value;
    {
        int rank = vmu_download_payload.rank_b;
        value = game_save_data.rank_b;
        if (value < rank)
            value = rank;
    }
    game_save_data.rank_b = value;
    {
        int rank = vmu_download_payload.rank_c;
        value = game_save_data.rank_c;
        if (value < rank)
            value = rank;
    }
    game_save_data.rank_c = value;
}

int vmu_extract_download_payload(void)
{
    struct {
        char pad[88];
        signed char *payload;
        int count;
    } info;
    int status;
    int i;
    signed char *input, *output;

    if ((status = buAnalyzeBackupFileImage(&info, vmu_backup_file_image)) == 0) {
        int count;
        input = info.payload;
        count = info.count;
        output = (signed char *)&vmu_download_payload;
        for (i = 0; i < count; ++i)
            *output++ = *input++;
    }
    return status;
}

int vmu_download_file_load(int port)
{
    int size, result;
    result = ((size = buGetFileSize(port, vmu_download_file_name)) >= 0)
                 ? buLoadFile(port, vmu_download_file_name, vmu_backup_file_image, size)
                 : size;
    return result;
}

int vmu_download_file_import_step(int device)
{
    int result;
    BackupCard *devs;
    switch (vmu_io_phase) {
    case 0:
        vmu_switch_busy = 1;
        vmu_requested_card = device;
        vmu_lcd_unpack_busy_icon();
        vmu_lcd_show_icon(vmu_requested_card);
        vmu_io_phase = 1;
    case 1:
        if (vmu_mounted_card == vmu_requested_card) {
            vmu_io_phase = 3;
        } else if (vmu_mounted_card != -1) {
            if (vmu_io_busy == 0) {
                result = buUnmount(vmu_backup_devices[vmu_mounted_card].card);
                if (result == 0) {
                    vmu_backup_devices[vmu_mounted_card].event = 18;
                    vmu_mounted_card = -1;
                    vmu_io_phase = 2;
                }
            }
        } else {
            vmu_io_phase = 2;
        }
        break;
    case 2:
        devs = vmu_backup_devices;
        if (vmu_io_busy == 0) {
            result = buMountDisk(devs[vmu_requested_card].card, vmu_mount_work,
                                 ((unsigned int)devs[vmu_requested_card].blocks << 9) + 32);
            if (result == 0) {
                vmu_io_busy = 1;
                vmu_io_phase = 3;
            }
        }
        break;
    case 3:
        devs = vmu_backup_devices;
        if (vmu_io_busy == 0) {
            if (vmu_mounted_card == vmu_requested_card) {
                result = vmu_download_file_load(devs[vmu_mounted_card].card);
                if (0U) {
                    devs[0].card = result + vmu_mounted_card;
                }
                switch (result) {
                case 0:
                    vmu_io_busy = 1;
                    vmu_io_phase = 4;
                    break;
                case -251:
                    vmu_io_phase = 4;
                    break;
                case -253:
                    vmu_io_phase = 4;
                    break;
                case -255:
                    vmu_io_phase = 4;
                    break;
                }
            } else {
                vmu_io_phase = 4;
            }
        }
        break;
    case 4:
        devs = vmu_backup_devices;
        if (vmu_io_busy == 0) {
            if (devs[vmu_requested_card].status == 0) {
                if (0U) {
                    vmu_download_payload.total = 0;
                }
                result = vmu_extract_download_payload();
                if (result == 0)
                    vmu_merge_download_progress();
                else
                    vmu_reset_all_save_data();
                vmu_lcd_unpack_idle_icon();
                vmu_lcd_show_icon(vmu_requested_card);
                vmu_io_phase = 0;
                vmu_switch_busy = 0;
                return result;
            }
            while (0U) {
            }
            vmu_reset_all_save_data();
            vmu_lcd_unpack_idle_icon();
            vmu_lcd_show_icon(vmu_requested_card);
            vmu_io_phase = 0;
            vmu_switch_busy = 0;
            return vmu_backup_devices[vmu_requested_card].status;
        }
        break;
    }
    return -1;
}

int vmu_download_file_delete(int port)
{
    return buDeleteFile(port, vmu_download_file_name);
}


int vmu_download_file_delete_step(int device)
{
    int result;
    switch (vmu_io_phase) {
    case 0:
        vmu_switch_busy = 1;
        vmu_requested_card = device;
        vmu_lcd_unpack_busy_icon();
        vmu_lcd_show_icon(vmu_requested_card);
        vmu_io_phase = 1;
    case 1:
        if (vmu_mounted_card == vmu_requested_card) {
            vmu_io_phase = 3;
        } else if (vmu_mounted_card != -1) {
            if (vmu_io_busy == 0) {
                result = buUnmount(vmu_backup_devices[vmu_mounted_card].card);
                if (result == 0) {
                    vmu_backup_devices[vmu_mounted_card].event = 18;
                    vmu_mounted_card = -1;
                    vmu_io_phase = 2;
                }
            }
        } else {
            vmu_io_phase = 2;
        }
        break;
    case 2:
        if (vmu_io_busy == 0) {
            result = buMountDisk(
                vmu_backup_devices[vmu_requested_card].card, vmu_mount_work,
                ((unsigned int)vmu_backup_devices[vmu_requested_card].blocks << 9) + 32);
            if (result == 0) {
                vmu_io_busy = 1;
                vmu_io_phase = 3;
            }
        }
        break;
    case 3:
        if (vmu_io_busy == 0) {
            if (vmu_mounted_card == vmu_requested_card) {
                switch (vmu_download_file_delete(vmu_backup_devices[vmu_mounted_card].card)) {
                case 0:
                    vmu_io_busy = 1;
                    vmu_io_phase = 4;
                    break;
                }
            } else {
                vmu_io_phase = 4;
            }
        }
        break;
    case 4:
        if (vmu_io_busy == 0) {
            vmu_lcd_unpack_idle_icon();
            vmu_lcd_show_icon(vmu_requested_card);
            vmu_io_phase = 0;
            vmu_switch_busy = 0;
            return vmu_backup_devices[vmu_requested_card].status;
        }
        break;
    }
    return -1;
}
