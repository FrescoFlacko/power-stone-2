/*
 * ps2_vmu_data.h - VMU file names and the download payload, as only the VMU
 * units see them.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files). The globals
 * are named by symbol here; their addresses are in symbols.txt.
 */
#ifndef PS2_VMU_DATA_H
#define PS2_VMU_DATA_H

/* vmu_exec_file_name: the VMU mini-game executable's file name, 16 bytes. */
typedef struct VmuFileName {
    char name[16]; /* +0x00 */
} VmuFileName;

/* vmu_download_payload: the progress block saved with the download file,
 * 0x195 bytes. The save path (vmu_download_data_save.c) only clears it;
 * the reader (vmu_download_file_ops.c) needs the signed bytes. The upload
 * buffer starts 1920 bytes before it. */
typedef struct VmuDownloadPayload {
    signed char points[192]; /* +0x000 also: settings */
    signed char unlocked[192]; /* +0x0c0 also: mirror (a copy of points) */
    int total; /* +0x180 also: checksum */
    char pad184[0x192 - 0x184]; /* +0x184 */
    signed char rank_a; /* +0x192 also: state */
    signed char rank_b; /* +0x193 also: dirty */
    signed char rank_c; /* +0x194 also: enabled */
} VmuDownloadPayload;

/* One player's controller settings in a profile record, 23 bytes. */
typedef struct VmuControls {
    unsigned char keys[7][2]; /* +0x00 button map */
    unsigned char setting[4]; /* +0x0e */
    unsigned char option[5]; /* +0x12 */
} VmuControls;

/* vmu_profile_records[2]: the per-port profile records, 0x44 bytes. */
typedef struct VmuProfileRecord {
    unsigned char header[2]; /* +0x00 */
    unsigned char pad2[2]; /* +0x02 */
    unsigned int words[4]; /* +0x04 unlock bits */
    VmuControls controls[2]; /* +0x14 */
    unsigned char pad66[2]; /* +0x42 */
} VmuProfileRecord;

#endif /* PS2_VMU_DATA_H */
