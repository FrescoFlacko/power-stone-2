/* @unit 0c0678a4-0c068170 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
/* Controller input: map seven buttons of the saved snapshot into the four input
 * masks, and the per-frame input update for all four players. */
typedef struct {
    unsigned short bits;
} ButtonMask;
typedef struct {
    int id;
    signed char form, b5, b6;
    char pad7[7];
    short h0e;
    ButtonMask masks[4];
    char pad18[16];
} InputState;
typedef struct {
    char pad0[2];
    signed char state;
    char pad3[17];
    signed char mode;
    char pad15[19];
    Vec3 position;
    char pad34[300];
    float f160;
    char pad164[696];
    InputState input;
    char pad444[13008];
    signed char active;
    char pad3715[11];
    signed char held;
    char pad3721[43];
    signed char actions;
    char pad374d[15];
    signed char suppress;
    char pad375d[384];
    signed char counters[3];
    char pad38e0[88];
} Player;

extern Player player_table[];
extern ModeRecord game_save_data;
extern unsigned int player_input_button_masks[2][7];
extern int player_input_action_bits[];
extern signed char player_input_remap_action_bits[];
extern GameState game_state;
extern InputState player_pad_inputs[];
extern unsigned int game_frame_counter;
extern signed char player_input_order_permutations[][4];
extern signed char player_frame_update_counts[4];
extern Vec3 player_input_frame_positions[4];
extern void round_records_reset(void);
extern int round_mode_is_mode1_sub6(void);
extern void ai_player_tick(Player *);
extern void round_request_queue_clear(void);
extern void actor_update_frame(Player *);
extern void actor_frame_update(Player *);
extern int rand(void);

void player_input_remap_buttons(int number)
{
    InputState saved;
    int form, button;
    saved = player_table[number].input;
    player_table[number].input.masks[0].bits &= 0xfc33;
    player_table[number].input.masks[1].bits &= 0xfc33;
    player_table[number].input.masks[2].bits &= 0xfc33;
    player_table[number].input.masks[3].bits &= 0xfc33;
    player_table[number].actions = 0;
    if (player_table[number].input.form != 2)
        form = 0;
    else
        form = 1;
    for (button = 0; button < 7; button++) {
        if (saved.masks[0].bits & player_input_button_masks[form][button])
            player_table[number].input.masks[0].bits |=
                player_input_action_bits[game_save_data.controls[number][button][form]];
        if (saved.masks[1].bits & player_input_button_masks[form][button])
            player_table[number].input.masks[1].bits |=
                player_input_action_bits[game_save_data.controls[number][button][form]];
        if (saved.masks[2].bits & player_input_button_masks[form][button]) {
            player_table[number].input.masks[2].bits |=
                player_input_action_bits[game_save_data.controls[number][button][form]];
            player_table[number].actions |=
                player_input_remap_action_bits[game_save_data.controls[number][button][form]];
        }
        if (saved.masks[3].bits & player_input_button_masks[form][button])
            player_table[number].input.masks[3].bits |=
                player_input_action_bits[game_save_data.controls[number][button][form]];
    }
}

#define CLEAR(n)                             \
    player_table[n].input.masks[3].bits = 0; \
    player_table[n].input.masks[2].bits = 0; \
    player_table[n].input.masks[1].bits = 0; \
    player_table[n].input.masks[0].bits = 0; \
    player_table[n].actions = 0
#define DIRECTIONS(n, k)                          \
    if (player_table[n].input.masks[k].bits & 2)  \
        player_table[n].input.masks[k].bits |= 8; \
    if (player_table[n].input.masks[k].bits & 1)  \
    player_table[n].input.masks[k].bits |= 4
#define EXPAND(n)                                 \
    player_table[n].input = player_pad_inputs[n]; \
    DIRECTIONS(n, 0);                             \
    DIRECTIONS(n, 1);                             \
    DIRECTIONS(n, 2);                             \
    DIRECTIONS(n, 3)
#define KEEP(n, keep)                            \
    player_table[n].input.masks[0].bits &= keep; \
    player_table[n].input.masks[1].bits &= keep; \
    player_table[n].input.masks[2].bits &= keep; \
    player_table[n].input.masks[3].bits &= keep; \
    player_table[n].actions = 0
#define TICK(n, k)                               \
    if (player_table[n].counters[k] > 0) {       \
        if (++player_table[n].counters[k] > 100) \
            player_table[n].counters[k] = 0;     \
    }

void player_input_frame_update(void)
{
    int number, i, start, order;
    unsigned int updated = 0;
    signed char *perm;
    for (number = 0; number < 4; number++) {
        switch (game_state.phase) {
        case 0:
            if (player_table[number].state != 12 && player_table[number].state != 13)
                round_records_reset();
            player_table[number].input.id = player_pad_inputs[number].id;
            player_table[number].input.form = player_pad_inputs[number].form;
            player_table[number].input.b5 = player_pad_inputs[number].b5;
            player_table[number].input.b6 = player_pad_inputs[number].b6;
            CLEAR(number);
            player_table[number].input.h0e = 0;
            break;
        case 1:
            if (player_table[number].held) {
                if (player_table[number].state != 12 && player_table[number].state != 13 &&
                    !round_mode_is_mode1_sub6()) {
                    if (player_table[number].active)
                        ai_player_tick(&player_table[number]);
                } else {
                    CLEAR(number);
                }
            } else {
                EXPAND(number);
                player_input_remap_buttons(number);
            }
            KEEP(number, 0x3d00);
            break;
        case 2:
            if (player_table[number].f160 != 0.0f) {
                if (player_table[number].held) {
                    if (player_table[number].state != 12 && player_table[number].state != 13 &&
                        !round_mode_is_mode1_sub6()) {
                        if (player_table[number].active)
                            ai_player_tick(&player_table[number]);
                    } else {
                        CLEAR(number);
                    }
                } else {
                    EXPAND(number);
                    player_input_remap_buttons(number);
                }
            } else {
                CLEAR(number);
                player_table[number].input.h0e = 0;
            }
            break;
        }
        if (player_table[number].suppress) {
            KEEP(number, 0x3c00);
            player_table[number].suppress--;
        }
        TICK(number, 0)
        TICK(number, 1)
        TICK(number, 2)
        if (player_table[number].input.masks[2].bits & 0x200)
            player_table[number].counters[0] = 1;
        if (player_table[number].input.masks[2].bits & 0x80)
            player_table[number].counters[1] = 1;
        if (player_table[number].input.masks[2].bits & 0x100)
            player_table[number].counters[2] = 1;
    }
    round_request_queue_clear();
    perm = player_input_order_permutations[game_frame_counter % 6];
    start = rand() % 4;
    for (i = 0; i < 4; i++) {
        if (player_table[perm[start]].active)
            actor_update_frame(&player_table[perm[start]]);
        start = (start + 1) & 3;
    }
    perm = player_input_order_permutations[game_frame_counter % 6];
    start = rand() % 4;
    player_frame_update_counts[0] = player_frame_update_counts[1] = player_frame_update_counts[2] =
        player_frame_update_counts[3] = 0;
    for (i = 0; i < 4; i++) {
        Player *p;
        order = perm[start];
        p = &player_table[order];
        if (p->active && p->mode != 3) {
            actor_frame_update(p);
            updated |= 1 << order;
            player_frame_update_counts[order]++;
        }
        start = (start + 1) & 3;
    }
    for (number = 0; number < 4; number++) {
        if (!(updated & 1 << number) || player_table[number].mode == 3) {
            if (!player_frame_update_counts[number]) {
                Player *p = &player_table[number];
                if (p->active)
                    actor_frame_update(p);
            }
        }
    }
    for (number = 0; number < 4; number++)
        player_input_frame_positions[number] = player_table[number].position;
}
