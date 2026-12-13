/* @unit 0c1366b0-0c1367e8 @fill EE -extra=a=400 */
#include "ps2_math.h"

extern unsigned int game_frame_counter;
extern Vec3 smoke_puff_vertex_offsets[], smoke_puff_ring_velocities[], smoke_puff_drift_accels[];
extern signed char player_palette_variants[];
extern void vector3_add(Vec3 *, const Vec3 *, const Vec3 *);
extern void *smoke_puff_alloc_and_init_effect(int, int, int, Vec3 *, Vec3 *, Vec3 *);
extern int player_palette_apply(int);
void smoke_puff_spawn_at_position(signed char owner, Vec3 *position, signed char large)
{
    Vec3 vertices[8];
    signed char i;
    int variant = (game_frame_counter & 2) * 2;
    signed char first;
    char *effect;
    if (large)
        first = 12;
    else
        first = 0;
    for (i = 0; i < 8; i++) {
        vertices[i] = *position;
        vector3_add(&vertices[i], &vertices[i],
                    &smoke_puff_vertex_offsets[(signed char)variant + first + i]);
    }
    if ((effect = smoke_puff_alloc_and_init_effect(
             owner, 8, 2, vertices, smoke_puff_ring_velocities + ((signed char)variant),
             smoke_puff_drift_accels + (game_frame_counter & 7))) != 0) {
        struct Profile {
            float fields[4];
            float scale;
        };
        struct Profile *profile = (struct Profile *)(effect + 1052);
        profile->scale = large ? 1.2f : 1.0f;
    }
}

typedef struct {
    signed char pad0, palette;
    char pad02[0x371e - 2];
    signed char selected_palette;
} PalettePlayer;

void player_palette_select_variant(PalettePlayer *player)
{
    unsigned int variant;
    variant = game_frame_counter % 6;
    if (variant == 0)
        player->selected_palette = player->palette;
    else
        player->selected_palette = player_palette_variants[variant];
    player_palette_apply(player->palette);
}
