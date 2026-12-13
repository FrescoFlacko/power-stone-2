/* @unit 0c090e0c-0c091084 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
extern unsigned char actor_move6_effect_cues[];
typedef ModelBlend Node;
typedef struct Actor Actor;
struct Actor {
    char pad_0[1];
    signed char player; /* 0x01 */
    char pad_2[19];
    signed char substep; /* 0x15 */
    signed char phase; /* 0x16 */
    signed char step; /* 0x17 */
    char pad_18[4];
    short timer; /* 0x1c */
    short timer2; /* 0x1e */
    short field_20; /* 0x20 */
    short field_22; /* 0x22 */
    char pad_24[4];
    Vec3 position; /* 0x28 */
    char pad_34[4];
    int heading; /* 0x38 */
    char pad_3c[16];
    Vec3 velocity; /* 0x4c */
    Vec3 acceleration; /* 0x58 */
    char pad_64[0x118 - 0x64];
    Node *nodes[2]; /* 0x118 */
    char pad_120[0x131 - 0x120];
    signed char pending; /* 0x131 */
    char pad_132[0x17c - 0x132];
    float field_17c; /* 0x17c */
    char pad_180[0x446 - 0x180];
    signed char flag_446; /* 0x446 */
    signed char flag_447; /* 0x447 */
    char pad_448[0x371a - 0x448];
    signed char airborne; /* 0x371a */
    char pad_371b[0x3728 - 0x371b];
    signed char field_3728; /* 0x3728 */
    char pad_3729;
    signed char field_372a; /* 0x372a */
    char pad_372b[0x3746 - 0x372b];
    signed char field_3746; /* 0x3746 */
    char pad_3747[0x374b - 0x3747];
    signed char active; /* 0x374b */
    char pad_374c[0x375a - 0x374c];
    signed char mode_375a; /* 0x375a */
    char pad_375b[0x380c - 0x375b];
    Vec3 goal; /* 0x380c */
};
typedef struct {
    char pad[0x8c];
    int *value;
} Resource;
extern Resource *player_effect_model_banks[];
extern char game_effect_0c1c5f68[], game_effect_0c1c5f74[], game_effect_0c1c5f80[],
    game_effect_0c1c5f8c[];
extern unsigned char anim_channels_update_playback(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void actor_return_to_neutral(Actor *);
extern void effect_move6_parts_spawn(Actor *);
extern void actor_move_cue_apply_flags(Actor *, unsigned char *, int, short *);
extern char game_effect_0c1c5fc8[], game_effect_0c1c5fd4[], game_effect_0c1c5fe0[],
    game_effect_0c1c5fec[];
extern void render_spawn_colored_attachment_effect(signed char, signed char, signed char,
                                                   signed char, short, signed char, char *, char *);
extern void render_spawn_model_attachment_effect(signed char, signed char, signed char, int, short,
                                                 signed char, char *, char *);

void actor_move6_effect_start(Actor *a)
{
    if (a->step == 0) {
        actor_set_animation_pair(a, a->player, 6, 0, a->player, 6, 0);
        if (!a->airborne)
            render_spawn_colored_attachment_effect(a->player, 1, 5, 1, 62, 82, game_effect_0c1c5f68,
                                                   game_effect_0c1c5f74);
        else
            render_spawn_model_attachment_effect(a->player, 1, 5,
                                                 *player_effect_model_banks[a->player]->value, 62,
                                                 82, game_effect_0c1c5f80, game_effect_0c1c5f8c);
    } else {
        effect_move6_parts_spawn(a);
        actor_set_animation_pair(a, a->player, 6, 1, a->player, 6, 1);
        a->flag_446 = 2;
        a->flag_447 = 3;
        a->field_20 = 0;
        a->field_22 = 0;
    }
    a->nodes[0]->blend9c =
        (a->nodes[0]->blenda0 = (a->nodes[1]->blend9c = (a->nodes[1]->blenda0 = 1.0f)));
    a->nodes[0]->blend94 =
        (a->nodes[1]->blend94 = (a->nodes[0]->blend98 = (a->nodes[1]->blend98 = 1.0f)));
    a->substep++;
}

void actor_move6_finish(Actor *a)
{
    if (!anim_channels_update_playback(a))
        return;
    actor_return_to_neutral(a);
}

void actor_move6_effect_frame_tick(Actor *a)
{
    a->field_20++;
    actor_move_cue_apply_flags(a, actor_move6_effect_cues + a->field_22 * 3, a->field_20,
                               &a->field_22);
    if (a->field_20 == 37) {
        if (!a->airborne)
            render_spawn_colored_attachment_effect(a->player, 1, 12, 1, 28, 66,
                                                   game_effect_0c1c5fc8, game_effect_0c1c5fd4);
        else
            render_spawn_model_attachment_effect(a->player, 1, 11,
                                                 *player_effect_model_banks[a->player]->value, 28,
                                                 66, game_effect_0c1c5fe0, game_effect_0c1c5fec);
    }
    if (!anim_channels_update_playback(a))
        return;
    actor_return_to_neutral(a);
}

void actor_move6_dispatch(Actor *a)
{
    switch (a->substep) {
    case 0:
        actor_move6_effect_start(a);
    case 1:
        if (a->step == 0)
            actor_move6_finish(a);
        else
            actor_move6_effect_frame_tick(a);
    }
}
