/*
 * ps2_effect_player.h - single-field views of the fighter table that the
 * effect units index by player.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 * The fighter blocks are GamePlayer records of PLAYER_BLOCK_SIZE (0x3938)
 * bytes (ps2_actor.h, player_table at 0x0c532498). Effects that only need
 * one field declare a symbol at that field's address and index it with the
 * block stride, so each view below is 0x3938 bytes with the field first.
 */
#ifndef PS2_EFFECT_PLAYER_H
#define PS2_EFFECT_PLAYER_H

#include "ps2_render.h"

/* player_table_node1 (0x0c532560 = player_table + 0xc8): GamePlayer models[1]. */
typedef struct PlayerMotionModelColumn {
    ModelPartMotion *model; /* +0x0000 the fighter's second model part (its body) */
    char pad0004[0x3938 - 0x0004]; /* +0x0004 rest of the fighter block */
} PlayerMotionModelColumn;

/*
 * player_table_parts (0x0c535d90 = player_table + 0x38f8): the table of
 * attached objects at the end of each fighter block (indexed by an
 * attachment slot). Units take the address and cast it to their own
 * pointer view.
 */
typedef struct PlayerAttachColumn {
    char data[0x3938]; /* +0x0000 attachment pointers from GamePlayer +0x38f8 */
} PlayerAttachColumn;

#endif /* PS2_EFFECT_PLAYER_H */
