/*
 * ps2_sound.h - audio driver state and sound table records.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 * Layouts are the ones src/game/sound/audio_command_and_stream_control.c
 * (unit 0c05a40c-0c05b288) and sound_bank_resource_loader.c were matched
 * with. The globals they describe:
 *
 *   AudioState    0x0c46de94  fades, ramps, queued requests, stream
 *                             tracks, channel volume levels, bank/voice
 *   void *[]      0x0c46de80  ADX stream handles (index 0 = BGM stream)
 *   SoundGroup[]  0x0c257728, 0x0c257758  grouped effect tables
 *   SoundCommand  0x0c257504, 0x0c250d84, 0x0c253084  command scripts
 *                 (pointer tables at 0x0c2576d4, 0x0c257680, 0x0c257644)
 *   TrackEntry[]  0x0c1c32b4  BGM track number + volume per entry
 *   SoundBank[]   0x0c1c31fc  per-stage sound bank resource + volume
 *
 * SoundCommand bytes are `unsigned char` (extu.b) as matched; do not make
 * them signed.
 */
#ifndef PS2_SOUND_H
#define PS2_SOUND_H

/* Volume fade, 0x14 bytes. */
typedef struct AudioFade {
    int count; /* +0x00 frames done */
    int total; /* +0x04 frames for the whole fade */
    int from; /* +0x08 */
    int to; /* +0x0c */
    int cur; /* +0x10 */
} AudioFade;

/* Delayed volume ramp, 0x18 bytes. */
typedef struct AudioRamp {
    int count; /* +0x00 */
    int total; /* +0x04 */
    int from; /* +0x08 */
    int to; /* +0x0c */
    int cur; /* +0x10 */
    int delay; /* +0x14 */
} AudioRamp;

/* Queued sound request, 0x18 bytes. */
typedef struct SoundRequest {
    int mode; /* +0x00 */
    int delay; /* +0x04 */
    int args[4]; /* +0x08 */
} SoundRequest;

/* Stream track number and volume, 8 bytes (TrackState is the live copy). */
typedef struct TrackEntry {
    int track; /* +0x00 */
    int volume; /* +0x04 */
} TrackEntry;
typedef TrackEntry TrackState;

/* Audio driver state at 0x0c46de94, 0x314 bytes. */
typedef struct AudioState {
    AudioFade fades[16]; /* +0x000 */
    AudioRamp ramps[8]; /* +0x140 */
    SoundRequest requests[8]; /* +0x200 */
    TrackState tracks[2]; /* +0x2c0 */
    float current[2]; /* +0x2d0 stereo levels now */
    float requested[2]; /* +0x2d8 stereo levels asked for */
    float scale[8]; /* +0x2e0 per-channel volume scale */
    int master; /* +0x300 */
    int bank; /* +0x304 */
    int alternate; /* +0x308 */
    int voice; /* +0x30c */
    int debug; /* +0x310 */
} AudioState;

/* Grouped effect entry, 0x0c bytes. */
typedef struct SoundGroup {
    int id; /* +0x00 */
    int sound; /* +0x04 */
    int bank; /* +0x08 */
} SoundGroup;

/* Sound command script step, 8 bytes. */
typedef struct SoundCommand {
    unsigned char kind; /* +0x00 */
    unsigned char arg1; /* +0x01 */
    unsigned char arg2; /* +0x02 */
    unsigned char arg3; /* +0x03 */
    unsigned char channel; /* +0x04 */
    unsigned char volume; /* +0x05 */
    unsigned char pan; /* +0x06 */
    unsigned char next; /* +0x07 */
} SoundCommand;

/* Sound bank resource and its channel volume, 8 bytes. */
typedef struct SoundBank {
    int resource; /* +0x00 */
    int volume; /* +0x04 */
} SoundBank;

#endif /* PS2_SOUND_H */
