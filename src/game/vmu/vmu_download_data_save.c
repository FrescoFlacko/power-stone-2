/* @unit 0c03d210-0c03d358 @fill 00 */
#include "ps2_vmu_data.h"
typedef struct {
    char title[18], description[34];
    unsigned char icon[16];
    const unsigned char *palette, *palette2;
    unsigned short icon_count, speed;
    unsigned int animation;
    unsigned short eyecatch;
    VmuDownloadPayload *payload;
    unsigned int size;
} BackupInfo;

typedef struct {
    short year;
    unsigned char part[6];
} Date;
typedef struct {
    short year;
    unsigned char part[7];
} ClockDate;

extern VmuDownloadPayload vmu_download_payload;

extern const char vmu_download_title[], vmu_download_description[];
extern char vmu_download_file_name[];
extern const unsigned char vmu_download_info_icon[], vmu_download_icon_palette[],
    vmu_download_icon_bitmap[];
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern char *strcpy(char *, const char *);
extern int buMakeBackupFileImage(unsigned char *, BackupInfo *);
extern int syRtcGetDate(void *);
extern int buSaveFile(int, const char *, void *, int, void *, unsigned int);

void vmu_reset_download_payload(void)
{
    int i;
    for (i = 0; i < 192; i++)
        vmu_download_payload.points[i] = 0;
    for (i = 0; i < 192; i++)
        vmu_download_payload.unlocked[i] = 0;
    vmu_download_payload.total = 0;
    vmu_download_payload.rank_a = 0;
    vmu_download_payload.rank_b = 0;
    vmu_download_payload.rank_c = 1;
    vmu_download_payload.points[22] = 1;
    vmu_download_payload.points[55] = 1;
    vmu_download_payload.points[80] = 1;
}

extern unsigned char vmu_download_file_image[];
int vmu_build_download_image(void)
{
    BackupInfo info;
    memset(&info, 0, sizeof(info));
    strcpy(info.title, vmu_download_title);
    strcpy(info.description, vmu_download_description);
    memcpy(info.icon, vmu_download_info_icon, sizeof(info.icon));
    info.palette = vmu_download_icon_palette;
    info.palette2 = vmu_download_icon_bitmap;
    info.icon_count = 1;
    info.speed = 1;
    info.animation = 0;
    info.eyecatch = 0;
    info.payload = &vmu_download_payload;
    info.size = 408;
    return buMakeBackupFileImage(vmu_download_file_image, &info);
}

void vmu_save_download_file(int device)
{
    ClockDate now;
    Date saved;
    int size = vmu_build_download_image();
    syRtcGetDate(&now);
    saved.year = now.year;
    saved.part[0] = now.part[0];
    saved.part[1] = now.part[1];
    saved.part[2] = now.part[2];
    saved.part[3] = now.part[3];
    saved.part[4] = now.part[4];
    saved.part[5] = now.part[5];
    buSaveFile(device, vmu_download_file_name, vmu_download_file_image, size, &saved, 0x80000000);
}
