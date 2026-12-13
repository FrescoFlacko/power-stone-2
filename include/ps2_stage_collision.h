/*
 * ps2_stage_collision.h - collision bucket records shared by the stage
 * collision units.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 * The collision pass sorts the shapes of the frame into four quadrant
 * groups of up to 200 entries: collision_group_entries (floor and push
 * shapes, sorted by top), collision_primary_groups (attack shapes) and
 * collision_secondary_groups (hurt shapes), with per-group counts.
 * collision_stage_cached_entries keeps the static stage shapes per stage
 * slot (3 slots x 4 groups x 100 entries) and is copied into
 * collision_group_entries each frame.
 */
#ifndef PS2_STAGE_COLLISION_H
#define PS2_STAGE_COLLISION_H

/* One shape in a collision group, 12 bytes. */
typedef struct CollisionGroupEntry {
    void *
        object; /* +0x00 owning object (fighter, item, prop), or null for stage shapes; also: body */
    void *shape; /* +0x04 the shape (a CollisionShape in ps2_stage.h) */
    float top; /* +0x08 top of the shape (floor groups are sorted by it); also: pad8 */
} CollisionGroupEntry;

#endif /* PS2_STAGE_COLLISION_H */
