/* @unit 0c03a6c4-0c03c9ac @fill 00 -extra=a=400 */
#include "ps2_vmu_data.h"
#include "ps2_vmu.h"
#include "ps2_fixed_addr.h"
#include "ps2_main_state.h"
extern unsigned char vmu_lcd_image[];
extern unsigned char vmu_lcd_idle_icon[];
extern unsigned char vmu_lcd_busy_icon[];
extern int vmu_lcd_ports[];
int pdVmsLcdIsReady(int);
int peripheral_lcd_get_direction(int);
int pdVmsLcdWrite(int, unsigned char *, int);
extern BackupCard vmu_backup_devices[];
extern unsigned int vmu_io_busy;
extern int vmu_mounted_card;
extern char vmu_backup_file_name[];
extern VmuFileName vmu_exec_file_name;
extern char vmu_net_file_name[];
extern char vmu_found_exec_file_name[];
extern char vmu_upload_file_name[];
extern char vmu_download_file_name[];
extern unsigned char vmu_backup_file_image[];
extern char vmu_block_buffer[];
extern signed char vmu_io_phase;
extern signed char data_0c3c9fd0;
extern signed char data_0c3c9fd1;
extern signed char data_0c3c9fd2;
extern signed char data_0c3c9fd3;
extern signed char data_0c3c9fd4;

extern unsigned int vmu_switch_busy;
int buIsExistFile(int, char *);
int buFindExecFile(int, char *);
int buGetDiskFree(int, int);
int buSetCompleteCallback(int (*)(int, int, int, int));
int buInit(int, int, int, void (*)(void));
int buExit(void);
void *memset(void *, int, unsigned int);

void vmu_lcd_unpack_idle_icon(void)
{
    unsigned char *source = vmu_lcd_idle_icon;
    unsigned char *dest = vmu_lcd_image;
    int i, bit;
    for (i = 0; i < 192; i++) {
        unsigned char bits = *source++;
        for (bit = 7; bit > -1; --bit) {
            if ((bits >> bit) & 1)
                *dest = 8;
            else
                *dest = 0;
            ++dest;
        }
    }
}

void vmu_lcd_unpack_busy_icon(void)
{
    unsigned char *source = vmu_lcd_busy_icon;
    unsigned char *dest = vmu_lcd_image;
    int i, bit;
    for (i = 0; i < 192; i++) {
        unsigned char bits = *source++;
        for (bit = 7; bit > -1; --bit) {
            if ((bits >> bit) & 1)
                *dest = 8;
            else
                *dest = 0;
            ++dest;
        }
    }
}

void vmu_lcd_show_icon(int device)
{
    if (pdVmsLcdIsReady(vmu_lcd_ports[device]) == 0)
        return;
    if (peripheral_lcd_get_direction(vmu_lcd_ports[device]) == 1)
        pdVmsLcdWrite(vmu_lcd_ports[device], vmu_lcd_image, 3);
    else
        pdVmsLcdWrite(vmu_lcd_ports[device], vmu_lcd_image, 0);
}

#define CARD_WORDS(n) ((int *)((char *)vmu_backup_devices + (n)*52))

int vmu_backup_complete_callback(int card, int event, int status, int argument)
{
    switch (event) {
    case 18:
        vmu_backup_devices[card].card = card;
        vmu_backup_devices[card].event = event;
        vmu_backup_devices[card].status = 0xffff0000;
        vmu_backup_devices[card].blocks = status;
        vmu_backup_devices[card].argument = argument;
        vmu_backup_devices[card].files[0] = 0;
        vmu_backup_devices[card].files[1] = 0;
        vmu_backup_devices[card].files[2] = 0;
        vmu_backup_devices[card].file_20 = 0;
        vmu_backup_devices[card].file_24 = 0;
        vmu_backup_devices[card].file_28 = 0;
        vmu_backup_devices[card].free_user = 0;
        vmu_backup_devices[card].free_all = 0;
        break;
    case 1:
        vmu_backup_devices[card].event = event;
        vmu_backup_devices[card].status = status;
        if (status == 0) {
            switch (buIsExistFile(card, vmu_backup_file_name)) {
            case 0:
                CARD_WORDS(card)[5] = 2;
                break;
            case -251:
                CARD_WORDS(card)[5] = 1;
            }
            switch (buFindExecFile(card, vmu_found_exec_file_name)) {
            case 0:
                switch (buIsExistFile(card, vmu_exec_file_name.name)) {
                case 0:
                    CARD_WORDS(card)[6] = 2;
                    CARD_WORDS(card)[7] = 1;
                    break;
                case -251:
                    CARD_WORDS(card)[6] = 1;
                    CARD_WORDS(card)[7] = 2;
                    break;
                }
                break;
            case -251:
                CARD_WORDS(card)[6] = 1;
                CARD_WORDS(card)[7] = 1;
            }
            switch (buIsExistFile(card, vmu_net_file_name)) {
            case 0:
                CARD_WORDS(card)[8] = 2;
                break;
            case -251:
                CARD_WORDS(card)[8] = 1;
            }
            switch (buIsExistFile(card, vmu_upload_file_name)) {
            case 0:
                CARD_WORDS(card)[9] = 2;
                break;
            case -251:
                CARD_WORDS(card)[9] = 1;
            }
            switch (buIsExistFile(card, vmu_download_file_name)) {
            case 0:
                CARD_WORDS(card)[10] = 2;
                break;
            case -251:
                CARD_WORDS(card)[10] = 1;
                break;
            }
            CARD_WORDS(card)[11] = buGetDiskFree(card, 0);
            CARD_WORDS(card)[12] = buGetDiskFree(card, 1);
            vmu_mounted_card = card;
            vmu_lcd_show_icon(card);
        }
        vmu_io_busy = 0;
        break;
    case 2:
        vmu_backup_devices[card].event = event;
        vmu_backup_devices[card].status = -255;
        vmu_backup_devices[card].files[0] = 0;
        vmu_backup_devices[card].files[1] = 0;
        vmu_backup_devices[card].files[2] = 0;
        vmu_backup_devices[card].file_20 = 0;
        vmu_backup_devices[card].file_24 = 0;
        vmu_backup_devices[card].file_28 = 0;
        vmu_backup_devices[card].free_user = 0;
        vmu_backup_devices[card].free_all = 0;
        if (vmu_mounted_card == card) {
            vmu_mounted_card = -1;
            vmu_io_busy = 0;
        }
        break;
    case 11:
        vmu_backup_devices[card].status = status;
        vmu_io_busy = 0;
        break;
    case 12:
        vmu_backup_devices[card].status = status;
        if (status == 0) {
            switch (buIsExistFile(card, vmu_backup_file_name)) {
            case 0:
                CARD_WORDS(card)[5] = 2;
                break;
            case -251:
                CARD_WORDS(card)[5] = 1;
            }
            switch (buIsExistFile(card, vmu_net_file_name)) {
            case 0:
                CARD_WORDS(card)[8] = 2;
                break;
            case -251:
                CARD_WORDS(card)[8] = 1;
            }
            switch (buIsExistFile(card, vmu_upload_file_name)) {
            case 0:
                CARD_WORDS(card)[9] = 2;
                break;
            case -251:
                CARD_WORDS(card)[9] = 1;
            }
            switch (buIsExistFile(card, vmu_download_file_name)) {
            case 0:
                CARD_WORDS(card)[10] = 2;
                break;
            case -251:
                CARD_WORDS(card)[10] = 1;
                break;
            }
            CARD_WORDS(card)[11] = buGetDiskFree(card, 0);
            CARD_WORDS(card)[12] = buGetDiskFree(card, 1);
        }
        vmu_io_busy = 0;
        break;
    case 9:
        vmu_backup_devices[card].status = status;
        if (status == 0) {
            CARD_WORDS(card)[11] = buGetDiskFree(card, 0);
            CARD_WORDS(card)[12] = buGetDiskFree(card, 1);
        }
        vmu_io_busy = 0;
        break;
    case 13:
        vmu_backup_devices[card].status = status;
        if (status == 0) {
            switch (buFindExecFile(card, vmu_found_exec_file_name)) {
            case 0:
                switch (buIsExistFile(card, vmu_exec_file_name.name)) {
                case 0:
                    CARD_WORDS(card)[6] = 2;
                    CARD_WORDS(card)[7] = 1;
                    break;
                case -251:
                    CARD_WORDS(card)[6] = 1;
                    CARD_WORDS(card)[7] = 2;
                    break;
                }
                break;
            case -251:
                CARD_WORDS(card)[6] = 1;
                CARD_WORDS(card)[7] = 1;
                break;
            }
            CARD_WORDS(card)[11] = buGetDiskFree(card, 0);
            CARD_WORDS(card)[12] = buGetDiskFree(card, 1);
        }
        vmu_io_busy = 0;
        break;
    case 14:
        vmu_backup_devices[card].status = status;
        vmu_io_busy = 0;
        break;
    case 20:
        vmu_backup_devices[card].status = status;
        vmu_io_busy = 0;
        break;
    case 7:
        vmu_backup_devices[card].status = status;
        if (status == 0) {
            switch (buIsExistFile(card, vmu_upload_file_name)) {
            case 0:
                CARD_WORDS(card)[9] = 2;
                break;
            case -251:
                CARD_WORDS(card)[9] = 1;
            }
            switch (buIsExistFile(card, vmu_download_file_name)) {
            case 0:
                CARD_WORDS(card)[10] = 2;
                break;
            case -251:
                CARD_WORDS(card)[10] = 1;
                break;
            }
            CARD_WORDS(card)[11] = buGetDiskFree(card, 0);
            CARD_WORDS(card)[12] = buGetDiskFree(card, 1);
        }
        vmu_io_busy = 0;
        break;
    default:
        break;
    }
    return 0;
}

void vmu_register_complete_callback(void)
{
    buSetCompleteCallback(vmu_backup_complete_callback);
}

void vmu_backup_system_init(void)
{
    int i;
    memset(vmu_backup_file_image, 0, 2560);
    memset(vmu_block_buffer, 0, 512);
    vmu_lcd_unpack_idle_icon();
    vmu_io_phase = 0;
    data_0c3c9fd0 = 0;
    data_0c3c9fd1 = 0;
    data_0c3c9fd2 = 0;
    data_0c3c9fd3 = 0;
    data_0c3c9fd4 = 0;
    vmu_mounted_card = -1;
    vmu_switch_busy = 0;
    vmu_io_busy = 0;
    for (i = 0; i < 8; i++) {
        vmu_backup_devices[i].event = 2;
        vmu_backup_devices[i].status = 0xffff0000;
        vmu_backup_devices[i].blocks = 122;
        vmu_backup_devices[i].files[0] = 0;
        vmu_backup_devices[i].files[1] = 0;
        vmu_backup_devices[i].files[2] = 0;
        vmu_backup_devices[i].free_user = 0;
        vmu_backup_devices[i].free_all = 0;
    }
    buInit(122, 255, 0, vmu_register_complete_callback);
}

void vmu_backup_system_exit(void)
{
    buExit();
}

typedef unsigned char u8;
extern SaveRecord vmu_save_record;
extern GameSave game_save_data;
extern GameState game_state;
typedef struct {
    signed char slot, a1;
    char pad2[3];
    signed char a5, a6;
    char pad7[3];
    signed char a10;
} SessionCfg;
extern SessionCfg game_settings;
extern char vmu_mount_work[1];
extern char vmu_backup_title_jp[], vmu_backup_description_jp[], vmu_backup_info_icon_jp[],
    vmu_backup_title_en[];
extern char vmu_backup_description_en[], vmu_backup_info_icon_en[], vmu_backup_icon_palette[],
    vmu_backup_icon_bitmap[];
int buUnmount(int);
int buMountDisk(int, void *, int);
int syRtcGetDate(void *);
int options_menu_reset_all_and_save(void);
int ranking_initialize_defaults(void);
int options_menu_reset_gameplay_and_save(void);
char *strcpy(char *, const char *);
void *memcpy(void *, const void *, unsigned int);
int buMakeBackupFileImage(int, int);
int buSaveFile(int, const char *, void *, int, void *, int);

void vmu_mount_pending_slot(void)
{
    int i, ret;
    if (vmu_io_busy == 0 && vmu_switch_busy == 0) {
        for (i = 0; i < 8; i++) {
            if (vmu_backup_devices[i].event == 18 &&
                vmu_backup_devices[i].status == (int)0xffff0000) {
                if (vmu_mounted_card != -1) {
                    ret = buUnmount(vmu_backup_devices[vmu_mounted_card].card);
                    if (ret == 0) {
                        vmu_backup_devices[vmu_mounted_card].event = 18;
                        vmu_mounted_card = -1;
                        return;
                    }
                } else {
                    ret = buMountDisk(vmu_backup_devices[i].card, &vmu_mount_work[0],
                                      (vmu_backup_devices[i].blocks << 9) + 32);
                    if (ret == 0) {
                        vmu_io_busy = 1;
                        return;
                    }
                }
            }
        }
    }
}

int vmu_ready_slot_mask(void)
{
    int i, mask;
    for (i = 0; i < 8; i++) {
        if (vmu_backup_devices[i].event == 18 && vmu_backup_devices[i].status == (int)0xffff0000)
            return -1;
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (vmu_backup_devices[i].event == 18 || vmu_backup_devices[i].event == 1) {
            if (vmu_backup_devices[i].status != (int)0xffff0000) {
                mask |= (1 << i);
            }
        }
    }
    return mask;
}

int vmu_save_slot_mask(void)
{
    int i, mask;
    for (i = 0; i < 8; i++) {
        if (vmu_backup_devices[i].event == 18 && vmu_backup_devices[i].status == (int)0xffff0000)
            return -1;
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (vmu_backup_devices[i].event == 18 || vmu_backup_devices[i].event == 1) {
            if (vmu_backup_devices[i].files[0] == 2) {
                mask |= (1 << i);
            }
        }
    }
    return mask;
}

int vmu_net_slot_mask(void)
{
    int i, mask;
    for (i = 0; i < 8; i++) {
        if (vmu_backup_devices[i].event == 18 && vmu_backup_devices[i].status == (int)0xffff0000)
            return -1;
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (vmu_backup_devices[i].event == 18 || vmu_backup_devices[i].event == 1) {
            if (vmu_backup_devices[i].files[1] == 2) {
                mask |= (1 << i);
            }
        }
    }
    return mask;
}

int vmu_slot_flag28_mask(void)
{
    int i, mask;
    for (i = 0; i < 8; i++) {
        if (vmu_backup_devices[i].event == 18 && vmu_backup_devices[i].status == (int)0xffff0000)
            return -1;
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (vmu_backup_devices[i].event == 18 || vmu_backup_devices[i].event == 1) {
            if (vmu_backup_devices[i].files[2] == 2) {
                mask |= (1 << i);
            }
        }
    }
    return mask;
}

int vmu_slot_flag32_mask(void)
{
    int i, mask;
    for (i = 0; i < 8; i++) {
        if (vmu_backup_devices[i].event == 18 && vmu_backup_devices[i].status == (int)0xffff0000)
            return -1;
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (vmu_backup_devices[i].event == 18 || vmu_backup_devices[i].event == 1) {
            if (vmu_backup_devices[i].file_20 == 2) {
                mask |= (1 << i);
            }
        }
    }
    return mask;
}

int vmu_slot_flag36_mask(void)
{
    int i, mask;
    for (i = 0; i < 8; i++) {
        if (vmu_backup_devices[i].event == 18 && vmu_backup_devices[i].status == (int)0xffff0000)
            return -1;
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (vmu_backup_devices[i].event == 18 || vmu_backup_devices[i].event == 1) {
            if (vmu_backup_devices[i].file_24 == 2) {
                mask |= (1 << i);
            }
        }
    }
    return mask;
}

int vmu_slot_flag40_mask(void)
{
    int i, mask;
    for (i = 0; i < 8; i++) {
        if (vmu_backup_devices[i].event == 18 && vmu_backup_devices[i].status == (int)0xffff0000)
            return -1;
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (vmu_backup_devices[i].event == 18 || vmu_backup_devices[i].event == 1) {
            if (vmu_backup_devices[i].file_28 == 2) {
                mask |= (1 << i);
            }
        }
    }
    return mask;
}

int vmu_five_free_blocks_mask(void)
{
    BackupCard *device;
    int index, mask;
    for (index = 0; index < 8; index++) {
        if (vmu_backup_devices[index].event == 18 && vmu_backup_devices[index].status == -65536)
            return -1;
    }
    mask = 0;
    for (index = 0; index < 8; ++index) {
        if ((device = &vmu_backup_devices[index])->event == 18 || device->event == 1) {
            if (vmu_backup_devices[index].free_user >= 5)
                mask |= 1 << index;
        }
    }
    return mask;
}

int vmu_ready_save_capacity_mask(void)
{
    BackupCard *device;
    int index, mask;
    for (index = 0; index < 8; index++) {
        if (vmu_backup_devices[index].event == 18 && vmu_backup_devices[index].status == -65536)
            return -1;
    }
    mask = 0;
    for (index = 0; index < 8; ++index) {
        if ((device = &vmu_backup_devices[index])->event == 18 || device->event == 1) {
            if (vmu_backup_devices[index].files[2] == 1) {
                if (vmu_backup_devices[index].files[0] == 2) {
                    if (vmu_backup_devices[index].free_user >= 128)
                        mask |= 1 << index;
                } else {
                    if (vmu_backup_devices[index].free_user >= 133)
                        mask |= 1 << index;
                }
            }
        }
    }
    return mask;
}

int vmu_six_free_blocks_mask(void)
{
    BackupCard *device;
    int index, mask;
    for (index = 0; index < 8; index++) {
        if (vmu_backup_devices[index].event == 18 && vmu_backup_devices[index].status == -65536)
            return -1;
    }
    mask = 0;
    for (index = 0; index < 8; ++index) {
        if ((device = &vmu_backup_devices[index])->event == 18 || device->event == 1) {
            if (vmu_backup_devices[index].free_user >= 6)
                mask |= 1 << index;
        }
    }
    return mask;
}

int vmu_ready_slots_min5_blocks_mask(void)
{
    BackupCard *device;
    int index, mask;
    for (index = 0; index < 8; index++) {
        if (vmu_backup_devices[index].event == 18 && vmu_backup_devices[index].status == -65536)
            return -1;
    }
    mask = 0;
    for (index = 0; index < 8; ++index) {
        if ((device = &vmu_backup_devices[index])->event == 18 || device->event == 1) {
            if (vmu_backup_devices[index].free_user >= 5)
                mask |= 1 << index;
        }
    }
    return mask;
}

int vmu_ready_slots_min3_blocks_mask(void)
{
    BackupCard *device;
    int index, mask;
    for (index = 0; index < 8; index++) {
        if (vmu_backup_devices[index].event == 18 && vmu_backup_devices[index].status == -65536)
            return -1;
    }
    mask = 0;
    for (index = 0; index < 8; ++index) {
        if ((device = &vmu_backup_devices[index])->event == 18 || device->event == 1) {
            if (vmu_backup_devices[index].free_user >= 3)
                mask |= 1 << index;
        }
    }
    return mask;
}

void vmu_unused_stub_0(void)
{
}
void vmu_unused_stub_1(void)
{
}
void vmu_unused_stub_2(void)
{
}

void vmu_reset_all_save_data(void)
{
    options_menu_reset_all_and_save();
    ranking_initialize_defaults();
}

void vmu_reset_gameplay_save_data(void)
{
    options_menu_reset_gameplay_and_save();
    ranking_initialize_defaults();
}

void vmu_save_record_capture(void)
{
    SaveRecord *record = &vmu_save_record;
    int i, j;
    if (!record->date.year) {
        SaveDate date;
        syRtcGetDate(&date);
        record->date = date;
    }
    record->game = game_save_data;
    for (i = 0; i < 5; i++)
        record->marks_a[i] = game_state.badges_a[i];
    for (i = 0; i < 5; i++)
        record->scores_a[i] = game_state.scores_a[i];
    for (i = 0; i < 5; i++)
        record->flags_a[i] = game_state.flags_a[i];
    for (i = 0; i < 5; i++)
        for (j = 0; j < 4; j++)
            record->names_a[i][j] = game_state.initials_a[i][j];
    for (i = 0; i < 5; i++)
        record->marks_b[i] = game_state.badges_b[i];
    for (i = 0; i < 5; i++)
        record->scores_b[i] = game_state.scores_b[i];
    for (i = 0; i < 5; i++)
        record->flags_b[i] = game_state.flags_b[i];
    for (i = 0; i < 5; i++)
        for (j = 0; j < 4; j++)
            record->names_b[i][j] = game_state.initials_b[i][j];
}

typedef struct {
    char title[18];
    char description[34];
    unsigned char icon[16];
    unsigned int palette;
    unsigned int palette2;
    unsigned short icon_count;
    unsigned short speed;
    unsigned int animation;
    unsigned short eyecatch;
    unsigned int data;
    unsigned int data_size;
} BackupInfo;

int vmu_build_backup_image(void)
{
    BackupInfo info;

    memset(&info, 0, sizeof(info));
    if (game_settings.slot == 0) {
        strcpy(info.title, (const char *)vmu_backup_title_jp);
        strcpy(info.description, (const char *)vmu_backup_description_jp);
        memcpy(info.icon, (const void *)vmu_backup_info_icon_jp, 16);
    } else {
        strcpy(info.title, (const char *)vmu_backup_title_en);
        strcpy(info.description, (const char *)vmu_backup_description_en);
        memcpy(info.icon, (const void *)vmu_backup_info_icon_en, 16);
    }
    info.palette = ((unsigned int)vmu_backup_icon_palette);
    info.palette2 = ((unsigned int)vmu_backup_icon_bitmap);
    info.icon_count = 1;
    info.speed = 1;
    info.animation = 0;
    info.eyecatch = 0;
    info.data = (unsigned int)&vmu_save_record;
    info.data_size = 0x6D0;
    return buMakeBackupFileImage((int)vmu_backup_file_image, (int)&info);
}

int vmu_save_backup_file(int a4)
{
    struct Date {
        short year;
        unsigned char part[6];
    };
    struct ClockDate {
        short year;
        unsigned char part[7];
    } now;
    struct Date saved;
    int size;
    size = vmu_build_backup_image();
    syRtcGetDate(&now);
    saved.year = now.year;
    saved.part[0] = now.part[0];
    saved.part[1] = now.part[1];
    saved.part[2] = now.part[2];
    saved.part[3] = now.part[3];
    saved.part[4] = now.part[4];
    saved.part[5] = now.part[5];
    return buSaveFile(a4, (const char *)vmu_backup_file_name, vmu_backup_file_image, size, &saved,
                      0x80000000);
}


extern int vmu_requested_card;
extern void vmu_save_record_capture(void);
extern int vmu_save_backup_file(int);

int vmu_save_game_data_step(int card)
{
    int result;
    switch (vmu_io_phase) {
    case 0:
        vmu_switch_busy = 1;
        vmu_requested_card = card;
        vmu_lcd_unpack_busy_icon();
        vmu_lcd_show_icon(vmu_requested_card);
        vmu_io_phase = 1;
    case 1:
        if (vmu_mounted_card == vmu_requested_card) {
            vmu_io_phase = 3;
            break;
        }
        if (vmu_mounted_card != -1) {
            if (vmu_io_busy != 0)
                break;
            result = buUnmount(vmu_backup_devices[vmu_mounted_card].card);
            if (result == 0) {
                vmu_backup_devices[vmu_mounted_card].event = 18;
                vmu_mounted_card = -1;
                vmu_io_phase = 2;
            } else
                return -1;
        } else
            vmu_io_phase = 2;
        break;
    case 2:
        if (vmu_io_busy != 0)
            break;
        result = buMountDisk(vmu_backup_devices[vmu_requested_card].card, vmu_mount_work,
                             (vmu_backup_devices[vmu_requested_card].blocks << 9) + 32);
        if (result != 0)
            return -1;
        vmu_io_busy = 1;
        vmu_io_phase = 3;
        break;
    case 3:
        if (vmu_io_busy == 0) {
            if (vmu_mounted_card == vmu_requested_card) {
                vmu_save_record_capture();
                switch (vmu_save_backup_file(vmu_backup_devices[vmu_mounted_card].card)) {
                case 0:
                    vmu_io_busy = 1;
                    break;
                case -1:
                    return -1;
                default:
                    return -1;
                }
            }
            vmu_io_phase = 4;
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
        return -1;
    }
    return -1;
}

void vmu_save_record_apply(void)
{
    /* vmu_save_record: a fixed address on the Dreamcast build; the symbol moves the
       pool word and recolours this function (vmu_save_record_capture uses the symbol). */
    SaveRecord *record = PS2_FIXED_ADDR(SaveRecord *, vmu_save_record, 0x0c3c9fd8);
    int i, j;
    u8 selection = game_save_data.b[4];
    game_save_data = record->game;
    game_save_data.b[4] = selection;
    for (i = 0; i < 5; i++)
        game_state.badges_a[i] = record->marks_a[i];
    for (i = 0; i < 5; i++)
        game_state.scores_a[i] = record->scores_a[i];
    for (i = 0; i < 5; i++)
        game_state.flags_a[i] = record->flags_a[i];
    for (i = 0; i < 5; i++)
        for (j = 0; j < 4; j++)
            game_state.initials_a[i][j] = record->names_a[i][j];
    for (i = 0; i < 5; i++)
        game_state.badges_b[i] = record->marks_b[i];
    for (i = 0; i < 5; i++)
        game_state.scores_b[i] = record->scores_b[i];
    for (i = 0; i < 5; i++)
        game_state.flags_b[i] = record->flags_b[i];
    for (i = 0; i < 5; i++)
        for (j = 0; j < 4; j++)
            game_state.initials_b[i][j] = record->names_b[i][j];
    game_settings.a1 = game_save_data.b[4];
    game_settings.a5 = game_save_data.b[0];
    game_settings.a6 = game_save_data.b[2];
    game_settings.a10 = game_save_data.b[450];
}

typedef struct {
    int words[608];
} Image2432;
extern Image2432 vmu_extra_image_profile;
extern Image2432 save_profile_buffer;
extern unsigned char vmu_defrag_work[];
extern unsigned char vmu_minigame_image_a[], vmu_minigame_image_b[], vmu_minigame_image_c[];
extern char vmu_net_file_title[], vmu_net_file_description[], vmu_net_file_info_icon[],
    vmu_net_file_icon_palette[], vmu_net_file_icon_bitmap[];
int buAnalyzeBackupFileImage(BackupInfo *, void *);
int buGetFileSize(int, char *);
int buLoadFile(int, char *, void *, int);
int buDefragDisk(int, void *);
int buSaveExecFile(int, char *, void *, int, void *, unsigned int);
int buLoadFileEx(int, char *, void *, int, int);
int buRewriteExecFile(int, char *, void *, int, int);

typedef struct {
    unsigned short year;
    unsigned char month, day, hour, minute, second, weekday;
} ExecDate;
int vmu_unpack_backup_save_record(void)
{
    BackupInfo info;
    int result;
    int i, size;
    unsigned char *src, *dst;
    if ((result = buAnalyzeBackupFileImage(&info, vmu_backup_file_image)) == 0) {
        dst = (unsigned char *)&vmu_save_record;
        src = (unsigned char *)info.data;
        size = info.data_size;
        for (i = 0; i < size; i++)
            *dst++ = *src++;
    }
    return result;
}

int vmu_load_backup_save_file(int card)
{
    int size, result;
    result = (size = buGetFileSize(card, vmu_backup_file_name)) >= 0
                 ? buLoadFile(card, vmu_backup_file_name, vmu_backup_file_image, size)
                 : size;
    return result;
}

int vmu_load_game_data_step(int card)
{
    int result;
    switch (vmu_io_phase) {
    case 0:
        vmu_switch_busy = 1;
        vmu_requested_card = card;
        vmu_lcd_unpack_busy_icon();
        vmu_lcd_show_icon(vmu_requested_card);
        vmu_io_phase = 1;
    case 1:
        if (vmu_mounted_card == vmu_requested_card) {
            vmu_io_phase = 3;
            break;
        }
        if (vmu_mounted_card != -1) {
            if (vmu_io_busy != 0)
                break;
            result = buUnmount(vmu_backup_devices[vmu_mounted_card].card);
            if (result == 0) {
                vmu_backup_devices[vmu_mounted_card].event = 18;
                vmu_mounted_card = -1;
                vmu_io_phase = 2;
            } else
                return -1;
        } else
            vmu_io_phase = 2;
        break;
    case 2:
        if (vmu_io_busy != 0)
            break;
        result = buMountDisk(vmu_backup_devices[vmu_requested_card].card, vmu_mount_work,
                             (vmu_backup_devices[vmu_requested_card].blocks << 9) + 32);
        if (result != 0)
            return -1;
        vmu_io_busy = 1;
        vmu_io_phase = 3;
        break;
    case 3:
        if (vmu_io_busy == 0) {
            if (vmu_mounted_card == vmu_requested_card) {
                switch (vmu_load_backup_save_file(vmu_backup_devices[vmu_mounted_card].card)) {
                case 0:
                    vmu_io_busy = 1;
                    vmu_io_phase = 4;
                    break;
                case -1:
                    return -1;
                default:
                    vmu_io_phase = 4;
                    break;
                }
            } else
                vmu_io_phase = 4;
        }
        break;
    case 4:
        if (vmu_io_busy != 0)
            break;
        result = vmu_backup_devices[vmu_requested_card].status;
        if (result == 0) {
            if ((result = vmu_unpack_backup_save_record()) == 0) {
                vmu_save_record_apply();
                vmu_lcd_unpack_idle_icon();
                vmu_lcd_show_icon(vmu_requested_card);
                vmu_io_phase = 0;
                vmu_switch_busy = 0;
            } else {
                vmu_reset_all_save_data();
                vmu_lcd_unpack_idle_icon();
                vmu_lcd_show_icon(vmu_requested_card);
                vmu_io_phase = 0;
                vmu_switch_busy = 0;
            }
        } else {
            vmu_reset_all_save_data();
            vmu_lcd_unpack_idle_icon();
            vmu_lcd_show_icon(vmu_requested_card);
            vmu_io_phase = 0;
            vmu_switch_busy = 0;
        }
        return result;
    }
    return -1;
}

int vmu_defrag_slot_disk(int card)
{
    int result;
    result = buDefragDisk(card, vmu_defrag_work);
    return result;
}

void vmu_minigame_pack_save_block(void)
{
    u8 *p;
    int i, j, k, n, value, at;
    memset(vmu_block_buffer, 0, 4);
    at = 112;
    k = 1;
    p = (u8 *)&vmu_block_buffer;
    for (n = 122; n != 0; n--)
        p[at++] = game_save_data.s.items[k++];
    ((u8 *)&vmu_block_buffer)[at++] = 0;
    for (i = 0; i < 5; i++)
        ((u8 *)&vmu_block_buffer)[at++] = game_save_data.t.timers[i];
    for (i = 0; i < 4; i++)
        ((u8 *)&vmu_block_buffer)[at++] = game_save_data.t.stats[i];
    for (n = 12; n != 0; n--)
        ((u8 *)&vmu_block_buffer)[at++] = 0;
    for (k = 129, n = 22; n != 0; n--)
        ((u8 *)&vmu_block_buffer)[at++] = game_save_data.s.items[k++];
    for (n = 10; n != 0; n--)
        ((u8 *)&vmu_block_buffer)[at++] = 0;
    for (k = 151, n = 9; n != 0; n--)
        ((u8 *)&vmu_block_buffer)[at++] = game_save_data.s.items[k++];
    for (n = 7; n != 0; n--)
        ((u8 *)&vmu_block_buffer)[at++] = 0;
    for (k = 161, n = 10; n != 0; n--)
        ((u8 *)&vmu_block_buffer)[at++] = game_save_data.s.items[k++];
    for (n = 6; n != 0; n--)
        ((u8 *)&vmu_block_buffer)[at++] = 0;
    for (k = 171, n = 13; n != 0; n--)
        ((u8 *)&vmu_block_buffer)[at++] = game_save_data.s.items[k++];
    for (n = 3; n != 0; n--)
        ((u8 *)&vmu_block_buffer)[at++] = 0;
    for (i = 0; i < 8; i++) {
        value = game_save_data.t.counter;
        for (j = i; j < 7; j++)
            value = value / 10;
        value = value % 10;
        ((u8 *)&vmu_block_buffer)[at++] = value;
    }
}

void vmu_minigame_unpack_save_block(void)
{
    int i, j, k, n, at;
    unsigned int value;
    u8 *p;
    k = 1;
    at = 112;
    p = (u8 *)&vmu_block_buffer;
    for (n = 122; n != 0; n--)
        game_save_data.s.items[k++] = p[at++];
    for (at++, i = 0; i < 5; i++)
        game_save_data.t.timers[i] = ((u8 *)&vmu_block_buffer)[at++];
    for (i = 0; i < 4; i++)
        game_save_data.t.stats[i] = ((u8 *)&vmu_block_buffer)[at++];
    for (n = 12; n != 0; n--)
        at++;
    for (k = 129, n = 22; n != 0; n--)
        game_save_data.s.items[k++] = ((u8 *)&vmu_block_buffer)[at++];
    for (n = 10; n != 0; n--)
        at++;
    for (k = 151, n = 9; n != 0; n--)
        game_save_data.s.items[k++] = ((u8 *)&vmu_block_buffer)[at++];
    for (n = 7; n != 0; n--)
        at++;
    for (k = 161, p = (u8 *)&vmu_block_buffer, n = 10; n != 0; n--)
        game_save_data.s.items[k++] = p[at++];
    for (n = 6; n != 0; n--)
        at++;
    for (k = 171, n = 13; n != 0; n--)
        game_save_data.s.items[k++] = ((u8 *)&vmu_block_buffer)[at++];
    for (n = 3; n != 0; n--)
        at++;
    game_save_data.t.counter = 0;
    for (i = 0; i < 8; i++) {
        value = ((u8 *)&vmu_block_buffer)[at++];
        for (j = i; j < 7; j++)
            value = value * 10;
        game_save_data.t.counter += value;
    }
}

int vmu_save_exec_file_for_slot(int card)
{
    SaveDate now;
    ExecDate stamp;
    int i;
    for (i = 0; i < 512u; i++) {
        switch (game_settings.slot) {
        case 0:
            ((u8 *)&vmu_minigame_image_a)[0xa00 + i] = ((u8 *)&vmu_block_buffer)[i];
            break;
        case 1:
            ((u8 *)&vmu_minigame_image_b)[0xa00 + i] = ((u8 *)&vmu_block_buffer)[i];
            break;
        default:
            ((u8 *)&vmu_minigame_image_c)[0xa00 + i] = ((u8 *)&vmu_block_buffer)[i];
            break;
        }
    }
    syRtcGetDate(&now);
    stamp.year = now.year;
    stamp.month = now.month;
    stamp.day = now.day;
    stamp.hour = now.hour;
    stamp.minute = now.minute;
    stamp.second = now.second;
    stamp.weekday = now.weekday;
    switch (game_settings.slot) {
    case 0:
        return buSaveExecFile(card, vmu_exec_file_name.name, (u8 *)&vmu_minigame_image_a, 128,
                              &stamp, 0x800000ff);
        break;
    case 1:
        return buSaveExecFile(card, vmu_exec_file_name.name, (u8 *)&vmu_minigame_image_b, 128,
                              &stamp, 0x800000ff);
        break;
    default:
        return buSaveExecFile(card, vmu_exec_file_name.name, (u8 *)&vmu_minigame_image_c, 128,
                              &stamp, 0x800000ff);
        break;
    }
}

int vmu_install_minigame_step(int card)
{
    int result;
    switch (vmu_io_phase) {
    case 0:
        vmu_switch_busy = 1;
        vmu_requested_card = card;
        vmu_lcd_unpack_busy_icon();
        vmu_lcd_show_icon(vmu_requested_card);
        vmu_io_phase = 1;
    case 1:
        if (vmu_mounted_card == vmu_requested_card) {
            vmu_io_phase = 3;
            break;
        }
        if (vmu_mounted_card != -1) {
            if (vmu_io_busy != 0)
                break;
            result = buUnmount(vmu_backup_devices[vmu_mounted_card].card);
            if (result == 0) {
                vmu_backup_devices[vmu_mounted_card].event = 18;
                vmu_mounted_card = -1;
                vmu_io_phase = 2;
            } else
                return -1;
        } else
            vmu_io_phase = 2;
        break;
    case 2:
        if (vmu_io_busy != 0)
            break;
        result = buMountDisk(vmu_backup_devices[vmu_requested_card].card, vmu_mount_work,
                             (vmu_backup_devices[vmu_requested_card].blocks << 9) + 32);
        if (result != 0)
            return -1;
        vmu_io_busy = 1;
        vmu_io_phase = 3;
        break;
    case 3:
        if (vmu_io_busy == 0) {
            if (vmu_mounted_card == vmu_requested_card) {
                if (vmu_backup_devices[vmu_mounted_card].free_user >= 128 &&
                    vmu_backup_devices[vmu_mounted_card].free_all < 128) {
                    switch (vmu_defrag_slot_disk(vmu_backup_devices[vmu_mounted_card].card)) {
                    case 0:
                        vmu_io_busy = 1;
                        break;
                    case -1:
                        return -1;
                        break;
                    default:
                        return -1;
                    }
                }
            }
            vmu_io_phase = 4;
        }
        break;
    case 4:
        if (vmu_io_busy == 0) {
            if (vmu_mounted_card == vmu_requested_card) {
                vmu_minigame_pack_save_block();
                switch (vmu_save_exec_file_for_slot(vmu_backup_devices[vmu_mounted_card].card)) {
                case 0:
                    vmu_io_busy = 1;
                    break;
                case -1:
                    return -1;
                default:
                    return -1;
                }
            }
            vmu_io_phase = 5;
        }
        break;
    case 5:
        if (vmu_io_busy == 0) {
            vmu_lcd_unpack_idle_icon();
            vmu_lcd_show_icon(vmu_requested_card);
            vmu_io_phase = 0;
            vmu_switch_busy = 0;
            return vmu_backup_devices[vmu_requested_card].status;
        }
        return -1;
    }
    return -1;
}

int vmu_load_minigame_block(int card)
{
    return buLoadFileEx(card, vmu_exec_file_name.name, vmu_block_buffer, 5, 1);
}

int vmu_load_minigame_step(int card)
{
    int result;
    switch (vmu_io_phase) {
    case 0:
        vmu_switch_busy = 1;
        vmu_requested_card = card;
        vmu_lcd_unpack_busy_icon();
        vmu_lcd_show_icon(vmu_requested_card);
        vmu_io_phase = 1;
    case 1:
        if (vmu_mounted_card == vmu_requested_card) {
            vmu_io_phase = 3;
            break;
        }
        if (vmu_mounted_card != -1) {
            if (vmu_io_busy != 0)
                break;
            result = buUnmount(vmu_backup_devices[vmu_mounted_card].card);
            if (result == 0) {
                vmu_backup_devices[vmu_mounted_card].event = 18;
                vmu_mounted_card = -1;
                vmu_io_phase = 2;
            } else
                return -1;
        } else
            vmu_io_phase = 2;
        break;
    case 2:
        if (vmu_io_busy != 0)
            break;
        result = buMountDisk(vmu_backup_devices[vmu_requested_card].card, vmu_mount_work,
                             (vmu_backup_devices[vmu_requested_card].blocks << 9) + 32);
        if (result != 0)
            return -1;
        vmu_io_busy = 1;
        vmu_io_phase = 3;
        break;
    case 3:
        if (vmu_io_busy != 0)
            return -1;
        if (vmu_mounted_card == vmu_requested_card) {
            switch (vmu_load_minigame_block(vmu_backup_devices[vmu_mounted_card].card)) {
            case 0:
                vmu_io_busy = 1;
                break;
            case -1:
                return -1;
            default:
                return -1;
            }
        }
        vmu_io_phase = 4;
        break;
    case 4:
        if (vmu_io_busy == 0) {
            vmu_minigame_unpack_save_block();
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

int vmu_rewrite_minigame_block(int card)
{
    return buRewriteExecFile(card, vmu_exec_file_name.name, vmu_block_buffer, 5, 1);
}

int vmu_update_minigame_step(int card)
{
    int result;
    switch (vmu_io_phase) {
    case 0:
        vmu_switch_busy = 1;
        vmu_requested_card = card;
        vmu_lcd_unpack_busy_icon();
        vmu_lcd_show_icon(vmu_requested_card);
        vmu_io_phase = 1;
    case 1:
        if (vmu_mounted_card == vmu_requested_card) {
            vmu_io_phase = 3;
            break;
        }
        if (vmu_mounted_card != -1) {
            if (vmu_io_busy != 0)
                break;
            result = buUnmount(vmu_backup_devices[vmu_mounted_card].card);
            if (result == 0) {
                vmu_backup_devices[vmu_mounted_card].event = 18;
                vmu_mounted_card = -1;
                vmu_io_phase = 2;
            } else
                return -1;
        } else
            vmu_io_phase = 2;
        break;
    case 2:
        if (vmu_io_busy != 0)
            break;
        result = buMountDisk(vmu_backup_devices[vmu_requested_card].card, vmu_mount_work,
                             (vmu_backup_devices[vmu_requested_card].blocks << 9) + 32);
        if (result != 0)
            return -1;
        vmu_io_busy = 1;
        vmu_io_phase = 3;
        break;
    case 3:
        if (vmu_io_busy == 0) {
            if (vmu_mounted_card == vmu_requested_card) {
                vmu_minigame_pack_save_block();
                switch (vmu_rewrite_minigame_block(vmu_backup_devices[vmu_mounted_card].card)) {
                case 0:
                    vmu_io_busy = 1;
                    break;
                case -1:
                    return -1;
                default:
                    return -1;
                }
            }
            vmu_io_phase = 4;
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
        return -1;
    }
    return -1;
}

void vmu_extra_image_capture(void)
{
    vmu_extra_image_profile = save_profile_buffer;
}

int vmu_extra_image_build_backup(void)
{
    BackupInfo info;
    memset(&info, 0, sizeof(info));
    strcpy(info.title, vmu_net_file_title);
    strcpy(info.description, vmu_net_file_description);
    memcpy(info.icon, vmu_net_file_info_icon, 16);
    info.palette = (unsigned int)vmu_net_file_icon_palette;
    info.palette2 = (unsigned int)vmu_net_file_icon_bitmap;
    info.icon_count = 1;
    info.speed = 1;
    info.animation = 0;
    info.eyecatch = 0;
    info.data = (unsigned int)&vmu_extra_image_profile;
    info.data_size = 2432;
    return buMakeBackupFileImage((int)vmu_backup_file_image, (int)&info);
}

int vmu_extra_image_save_file(int a4)
{
    struct Date {
        short year;
        unsigned char part[6];
    };
    struct ClockDate {
        short year;
        unsigned char part[7];
    } now;
    struct Date saved;
    int size;
    size = vmu_extra_image_build_backup();
    syRtcGetDate(&now);
    saved.year = now.year;
    saved.part[0] = now.part[0];
    saved.part[1] = now.part[1];
    saved.part[2] = now.part[2];
    saved.part[3] = now.part[3];
    saved.part[4] = now.part[4];
    saved.part[5] = now.part[5];
    return buSaveFile(a4, vmu_net_file_name, vmu_backup_file_image, size, &saved, 0x800000ff);
}

int vmu_save_extra_image_step(int card)
{
    int result;
    switch (vmu_io_phase) {
    case 0:
        vmu_switch_busy = 1;
        vmu_requested_card = card;
        vmu_lcd_unpack_busy_icon();
        vmu_lcd_show_icon(vmu_requested_card);
        vmu_io_phase = 1;
    case 1:
        if (vmu_mounted_card == vmu_requested_card) {
            vmu_io_phase = 3;
            break;
        }
        if (vmu_mounted_card != -1) {
            if (vmu_io_busy != 0)
                break;
            result = buUnmount(vmu_backup_devices[vmu_mounted_card].card);
            if (result == 0) {
                vmu_backup_devices[vmu_mounted_card].event = 18;
                vmu_mounted_card = -1;
                vmu_io_phase = 2;
            } else
                return -1;
        } else
            vmu_io_phase = 2;
        break;
    case 2:
        if (vmu_io_busy != 0)
            break;
        result = buMountDisk(vmu_backup_devices[vmu_requested_card].card, vmu_mount_work,
                             (vmu_backup_devices[vmu_requested_card].blocks << 9) + 32);
        if (result != 0)
            return -1;
        vmu_io_busy = 1;
        vmu_io_phase = 3;
        break;
    case 3:
        if (vmu_io_busy == 0) {
            if (vmu_mounted_card == vmu_requested_card) {
                vmu_extra_image_capture();
                switch (vmu_extra_image_save_file(vmu_backup_devices[vmu_mounted_card].card)) {
                case 0:
                    vmu_io_busy = 1;
                    break;
                case -1:
                    return -1;
                default:
                    return -1;
                }
            }
            vmu_io_phase = 4;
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
        return -1;
    }
    return -1;
}

void vmu_extra_image_apply(void)
{
    save_profile_buffer = vmu_extra_image_profile;
}

int vmu_extra_image_unpack(void)
{
    BackupInfo info;
    int result;
    int i, size;
    unsigned char *src, *dst;
    if ((result = buAnalyzeBackupFileImage(&info, vmu_backup_file_image)) == 0) {
        dst = (unsigned char *)&vmu_extra_image_profile;
        src = (unsigned char *)info.data;
        size = info.data_size;
        for (i = 0; i < size; i++)
            *dst++ = *src++;
    }
    return result;
}

int vmu_extra_image_load_file(int card)
{
    int size, result;
    result = (size = buGetFileSize(card, vmu_net_file_name)) >= 0
                 ? buLoadFile(card, vmu_net_file_name, vmu_backup_file_image, size)
                 : size;
    return result;
}

int vmu_load_extra_image_step(int card)
{
    int result;
    switch (vmu_io_phase) {
    case 0:
        vmu_switch_busy = 1;
        vmu_requested_card = card;
        vmu_lcd_unpack_busy_icon();
        vmu_lcd_show_icon(vmu_requested_card);
        vmu_io_phase = 1;
    case 1:
        if (vmu_mounted_card == vmu_requested_card) {
            vmu_io_phase = 3;
            break;
        }
        if (vmu_mounted_card != -1) {
            if (vmu_io_busy != 0)
                break;
            result = buUnmount(vmu_backup_devices[vmu_mounted_card].card);
            if (result == 0) {
                vmu_backup_devices[vmu_mounted_card].event = 18;
                vmu_mounted_card = -1;
                vmu_io_phase = 2;
            } else
                return -1;
        } else
            vmu_io_phase = 2;
        break;
    case 2:
        if (vmu_io_busy != 0)
            break;
        result = buMountDisk(vmu_backup_devices[vmu_requested_card].card, vmu_mount_work,
                             (vmu_backup_devices[vmu_requested_card].blocks << 9) + 32);
        if (result != 0)
            return -1;
        vmu_io_busy = 1;
        vmu_io_phase = 3;
        break;
    case 3:
        if (vmu_io_busy == 0) {
            if (vmu_mounted_card == vmu_requested_card) {
                switch (vmu_extra_image_load_file(vmu_backup_devices[vmu_mounted_card].card)) {
                case 0:
                    vmu_io_busy = 1;
                    vmu_io_phase = 4;
                    break;
                case -1:
                    return -1;
                default:
                    vmu_io_phase = 4;
                    break;
                }
            } else
                vmu_io_phase = 4;
        }
        break;
    case 4:
        if (vmu_io_busy != 0)
            break;
        result = vmu_backup_devices[vmu_requested_card].status;
        if (result == 0) {
            if ((result = vmu_extra_image_unpack()) == 0) {
                vmu_extra_image_apply();
                vmu_lcd_unpack_idle_icon();
                vmu_lcd_show_icon(vmu_requested_card);
                vmu_io_phase = 0;
                vmu_switch_busy = 0;
                return result;
            } else {
                vmu_reset_all_save_data();
                vmu_lcd_unpack_idle_icon();
                vmu_lcd_show_icon(vmu_requested_card);
                vmu_io_phase = 0;
                vmu_switch_busy = 0;
                return result;
            }
        } else {
            vmu_reset_all_save_data();
            vmu_lcd_unpack_idle_icon();
            vmu_lcd_show_icon(vmu_requested_card);
            vmu_io_phase = 0;
            vmu_switch_busy = 0;
            return result;
        }
    }
    return -1;
}
