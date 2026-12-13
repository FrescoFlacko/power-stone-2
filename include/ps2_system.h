/*
 * ps2_system.h - controller vibration, debug sound test and profiler
 * blocks that only src/game/system units declare.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files). Phase 6
 * (p6-render-system): one canonical type per global for globals that only
 * src/game/render and src/game/system units declare.
 *
 *   address       global                   type
 *   0x0c1bf888    perf_meter_model         PerfMeterModel
 *                 perf_profile_samples[]   PerfSample
 *   0x0c471a9c    vib_player_slots[4]      VibSlot
 *   0x0c475f28    debug_sound_test_state   DebugSoundTestState
 *   0x0ca00000    extended_ram_region_base ExtendedRamRegion
 */
#ifndef PS2_SYSTEM_H
#define PS2_SYSTEM_H

/*
 * Extended RAM at 0x0ca00000 (1 MiB), used two ways. resource_memory_pools_init carves the four
 * 256 KiB per-player animation banks from it (player_anim_banks[i] = base + i * 0x40000). For
 * resource_scene_bank_dispatch commands 31 to 33, resource_load_ending_asset_bank loads the code
 * module ASKLIBS.BIN (asset 438) here instead; its first word is the entry point that
 * text_entry_dispatch_init_slot calls (the words at +0x18..+0x5c are asklibs_entry_18..5c).
 *
 * The two units declare it differently, and each spelling is the only one tried that keeps its SHC
 * output: resource_pools_and_scene_banks.c an incomplete array (extended_ram_region_base[]: as one
 * union or struct object, or as a function-pointer scalar, its literal pools move), and
 * text_entry_keyboard_and_overlays.c one object (reading the word through the array, a cast or a
 * pointer swaps r2 and r3 in text_entry_dispatch_init_slot). A second name for the address would
 * end the type conflict, but changes that unit's relocation symbol, which must stay as it is
 * for the unit to rebuild the original bytes.
 */
typedef union ExtendedRamRegion {
    int (*asklibs_entry_00)(void); /* +0x00 while ASKLIBS.BIN is loaded */
    unsigned char player_anim_bank[4][0x40000]; /* in battle */
} ExtendedRamRegion;

/*
 * Per-player vibration request (12 bytes). unit[] is the 5-byte Puru Puru
 * condition block handed to pdVibStart (enable, power, frequency,
 * increment, 0); start counts frames down to the pdVibStart call and stop
 * to the stop call. The debug preview page reads unit[1..3] (as unsigned,
 * signed and unsigned bytes) and stop.
 */
typedef struct VibSlot {
    short start; /* +0x00 frames until pdVibStart */
    short stop; /* +0x02 frames until the stop request */
    unsigned char unit[5]; /* +0x04 pdVibStart condition block */
    char pad9[3];
} VibSlot;

/* Profiler bar colour (16 bytes; perf_meter_model.color, perf_meter_colors[]). */
typedef struct PerfMeterColor {
    unsigned int words[4];
} PerfMeterColor;

/* Vertex of the profiler bar model (32 bytes): x doubles as a flag word. */
typedef struct PerfMeterVertex {
    union {
        float x;
        unsigned int flags;
    } pos; /* +0x00 */
    float y; /* +0x04 */
    float z; /* +0x08 perf_profile_reset sets it to -1 */
    unsigned char pad0c[20];
} PerfMeterVertex;

/*
 * Profiler bar model (perf_meter_model, a polygon model in the data
 * section, 0xf0 bytes): material header, one colour, four vertices.
 * debug_perf_meter.c draws the bars through it; perf_profile_timer.c loads
 * its material and resets the vertex depths.
 */
typedef struct PerfMeterModel {
    unsigned char header[68]; /* +0x00 */
    PerfMeterColor color; /* +0x44 */
    unsigned char pad54[28];
    PerfMeterVertex vertices[4]; /* +0x70 */
} PerfMeterModel;

/*
 * Profiler sample (perf_profile_samples[32], 12 bytes): TMU0 stopwatch at
 * the begin and end of a section and the caller's tag.
 */
typedef struct PerfSample {
    int first; /* +0x00 stopwatch at begin */
    int mid; /* +0x04 stopwatch at end */
    int last; /* +0x08 tag */
} PerfSample;

/*
 * One page of the debug sound test (116 bytes): selected row, the row
 * values and their saved copies, and the pad auto-repeat state.
 */
typedef struct DebugSoundTestMenu {
    signed char sel; /* +0x00 also: cursor */
    int vals[12]; /* +0x04 also: values[0..11] */
    int saved[12]; /* +0x34 also: values[12..22], channel (saved[11]) */
    int repeat; /* +0x64 */
    int last; /* +0x68 */
    int hold; /* +0x6c */
    int count; /* +0x70 */
} DebugSoundTestMenu;

/* A logged sound request (8 bytes). */
typedef struct DebugSoundLogEntry {
    unsigned char source, command, value_a, value_b, value_c;
    unsigned char target_a, target_b, channel;
} DebugSoundLogEntry;

/*
 * Debug sound test state (376 bytes): two menu pages, free sound RAM,
 * volumes and the last ten requests. debug_sound_test_initialize_state
 * clears menu[] and status only.
 */
typedef struct DebugSoundTestState {
    DebugSoundTestMenu menu[2]; /* +0x00 */
    int status; /* +0xe8 free sound bank RAM */
    int volume[5]; /* +0xec */
    DebugSoundLogEntry log[10]; /* +0x100 */
    int log_time[10]; /* +0x150 */
} DebugSoundTestState;

#endif /* PS2_SYSTEM_H */
