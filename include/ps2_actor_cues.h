/*
 * ps2_actor_cues.h - the fighter view the move sound cue selectors share.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 * ActorCueView is the view of a fighter block (GamePlayer, 0x3938 bytes,
 * include/ps2_actor.h) that the move sound/voice cue selectors read: the
 * byte at +0x3753 (-1 mutes every cue; GamePlayer leaves it as padding) and
 * the current motion id at +0x3818 (GamePlayer.motion). Five units select
 * cues with it: actor_attack_effect_cues.c, actor_animation_frame_events.c,
 * game_c095334.c, game_c098368.c and game_c09b060.c.
 */
#ifndef PS2_ACTOR_CUES_H
#define PS2_ACTOR_CUES_H

/* Fighter block as the move sound cue selectors see it, 0x381a bytes. */
typedef struct ActorCueView {
    signed char active; /* +0x0000 */
    signed char player; /* +0x0001 */
    char pad0002[0x3753 - 0x0002];
    signed char cue_mute; /* +0x3753 -1: play no move cue */
    char pad3754[0x3818 - 0x3754];
    unsigned short motion; /* +0x3818 GamePlayer.motion: move id (0x100.., 0x600..) */
} ActorCueView;

#endif /* PS2_ACTOR_CUES_H */
