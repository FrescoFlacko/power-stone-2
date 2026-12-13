/*
 * ps2_vmu.h - VMU (backup memory card) state, save image and the
 * SAVE/LOAD menu state.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files). Uses
 * plain `unsigned char` rather than ps2_types.h's u8 because the merged
 * VMU unit declares its own section-local u8.
 *
 * Globals described here (layouts as matched in src/game/vmu/):
 *
 *   BackupCard[8]  0x0c3c9e10  one record per VMU port/slot
 *                  (vmu_backup_and_minigame_io.c; other views name
 *                  +0x00 port/handle, +0x04 status, +0x08 result:
 *                  vmu_payload_device_ops.c, vmu_download_file_ops.c,
 *                  vmu_preference_load_switch.c)
 *   SaveRecord     0x0c3c9fd8  the save file image: date, GameSave,
 *                  two 5-entry score tables
 *   GameSave       game_save_data, 1628 bytes (the first 452 bytes are
 *                  ModeRecord in include/ps2_main_state.h)
 *   VmuMenuState   0x0c472b24  VMU SAVE/LOAD menu (0x80 bytes, cleared
 *                  with memset(.., 0, 0x80)); vmu_menu_label_objects.c
 *                  names +0x04 mode (= seq[1]), +0x78 label, +0x7c focus
 *   vmu_slot_state 0x0c40f820  unsigned char[4], one state per port
 *                  (>= 2: card present; read by the HUD VMU indicators)
 */
#ifndef PS2_VMU_H
#define PS2_VMU_H

/* One VMU slot, 0x34 bytes. */
typedef struct BackupCard {
    int card; /* +0x00 port/handle */
    int event; /* +0x04 */
    int status; /* +0x08 */
    int blocks; /* +0x0c 512-byte blocks */
    int argument; /* +0x10 */
    int files[3]; /* +0x14 */
    int file_20; /* +0x20 */
    int file_24; /* +0x24 */
    int file_28; /* +0x28 */
    int free_user; /* +0x2c */
    int free_all; /* +0x30 */
} BackupCard;

/* VMU SAVE/LOAD menu state, 0x80 bytes. */
typedef struct VmuMenuState {
    int seq[4]; /* +0x00 init, mode, phase, action */
    char pad10[24];
    int locked; /* +0x28 */
    int screen; /* +0x2c */
    int selection; /* +0x30 */
    int profile; /* +0x34 */
    int port_mask; /* +0x38 */
    int ready_mask; /* +0x3c */
    int free5_mask; /* +0x40 */
    int save_mask; /* +0x44 */
    int net_mask; /* +0x48 */
    int capacity_mask; /* +0x4c */
    int flag28_mask; /* +0x50 */
    int flag40_mask; /* +0x54 */
    int flag32_mask; /* +0x58 */
    int flag36_mask; /* +0x5c */
    int free6_mask; /* +0x60 */
    int min5_mask; /* +0x64 */
    int target; /* +0x68 */
    int group; /* +0x6c */
    int slot; /* +0x70 */
    int setting; /* +0x74 */
    int previous; /* +0x78 */
    int message; /* +0x7c */
} VmuMenuState;

/* Save timestamp, 10 bytes (as the BIOS RTC returns it). */
typedef struct SaveDate {
    unsigned short year; /* +0x00 */
    unsigned char month; /* +0x02 */
    unsigned char day; /* +0x03 */
    unsigned char hour; /* +0x04 */
    unsigned char minute; /* +0x05 */
    unsigned char second; /* +0x06 */
    unsigned char weekday; /* +0x07 */
    unsigned char moon_age; /* +0x08 */
} SaveDate;

/* Game save block (game_save_data), 1628 bytes. */
typedef union GameSave {
    unsigned char b[1628];
    int words[407];
    struct {
        unsigned char pad76[76];
        unsigned char items[1552]; /* +0x04c item collection flags */
    } s;
    struct {
        unsigned char pad440[440];
        int counter; /* +0x1b8 */
        unsigned char pad444[1048];
        unsigned char stats[4]; /* +0x5d0 */
        unsigned char timers[5]; /* +0x5d4 */
    } t;
} GameSave;

/* VMU save file image at 0x0c3c9fd8, 0x6d0 bytes. */
typedef struct SaveRecord {
    SaveDate date; /* +0x000 */
    char pad0a[2];
    GameSave game; /* +0x00c */
    int scores_a[5]; /* +0x668 */
    unsigned char names_a[5][4]; /* +0x67c */
    unsigned char flags_a[5]; /* +0x690 */
    unsigned char marks_a[5]; /* +0x695 */
    char pad69a[2];
    int scores_b[5]; /* +0x69c */
    unsigned char names_b[5][4]; /* +0x6b0 */
    unsigned char flags_b[5]; /* +0x6c4 */
    unsigned char marks_b[5]; /* +0x6c9 */
} SaveRecord;

#endif /* PS2_VMU_H */
