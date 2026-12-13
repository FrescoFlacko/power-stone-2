/*
 * ps2_actor_tables.h - records of the fighter/AI data tables that only the
 * actor units read.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files). The globals
 * are named by symbol here; their addresses are in symbols.txt.
 */
#ifndef PS2_ACTOR_TABLES_H
#define PS2_ACTOR_TABLES_H

#include "ps2_render.h"

/* actor_move_speed_table[kind][row]: one fighter's movement and jump
 * parameters, 0x60 bytes (row 0/1: normal/powered-up form). */
typedef struct ActorMoveSpeeds {
    float f00; /* +0x00 */
    float f04; /* +0x04 dash speed */
    float f08; /* +0x08 dash speed, fast row */
    float f0c; /* +0x0c */
    float jump_vy; /* +0x10 */
    float jump_speed; /* +0x14 */
    float jump_gravity; /* +0x18 */
    float walk; /* +0x1c */
    float light_vy; /* +0x20 */
    float light_gravity; /* +0x24 */
    float heavy_vy; /* +0x28 */
    float heavy_gravity; /* +0x2c */
    float f30; /* +0x30 */
    float f34; /* +0x34 */
    float run; /* +0x38 */
    float f3c; /* +0x3c */
    float speed; /* +0x40 launch/hover speed */
    float f44; /* +0x44 */
    float f48; /* +0x48 lunge velocity */
    float f4c; /* +0x4c lunge acceleration */
    short timer; /* +0x50 lunge frames */
    char pad52[2]; /* +0x52 */
    float elev_vy; /* +0x54 */
    float elev_gravity; /* +0x58 */
    float elev_speed; /* +0x5c */
} ActorMoveSpeeds; /* 96 bytes */

/* stage_control_round_player_flags: one bit per player (1 << player) set for
 * the players still in the round. Declared as a one-member struct: SHC
 * compiles the reads differently from a plain short extern. */
typedef struct RoundPlayerFlags {
    short flags; /* +0x00 */
} RoundPlayerFlags;

/* One fighter limb's model part read across player_table (stride 0x3938):
 * player_table_nodeN is the address of the limb pointer in player_table[0],
 * so element i is that limb of player i. */
typedef struct PlayerModelColumn {
    ModelPart *model; /* +0x00 */
    char pad4[0x3938 - 4]; /* +0x04 */
} PlayerModelColumn; /* 0x3938 bytes */

#endif /* PS2_ACTOR_TABLES_H */
