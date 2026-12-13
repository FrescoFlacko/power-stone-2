/* @unit 0c0cf944-0c0cfc04 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
#include "ps2_main_state.h"
#include "ps2_item.h"
/* Round item setup: run the stage's item initialiser, load its schedule, choose how many item slots the
   rules allow, prime the players' item stocks, and collect each present player's chosen items. */
typedef struct Pick {
    signed char item, player;
} Pick;
typedef struct World {
    char pad0[0x622];
    unsigned char slots;
    unsigned char slot_items[7];
    short spawned;
    char pad62c[0x6ec - 0x62c];
    short spawn_delay, spawn_gap;
    char pad6f0[0x740 - 0x6f0];
    Vec3 drop_area;
    Pick picks[20];
    int npicks, npickers, queued, queue_head;
} World;
typedef GamePlayer Player;
extern World stage_control;
extern Player player_table[4];
extern GameState game_state;
extern ItemInfo item_definitions[];
extern signed char game_mode;
extern signed char round_rule_item_level;
extern int stage_slot_queue_overflow_count;
#define ITEM_RULE round_rule_item_level
extern void *item_stage_schedules[];
#define STAGE_SCHEDULES item_stage_schedules
extern int item_round_slot_order[];
#define SLOT_ORDER item_round_slot_order
extern Vec3 item_round_drop_area;
#define DROP_AREA item_round_drop_area
extern void stage_round_sequence_stub(void);
extern void stage_layout_sequence_noop(void);
extern void stage_two_item_setup_noop(void);
extern void stage_anchor_hook_noop(void);
extern void stage_entrance_skip_round_setup(void);
extern void stage_c_idle_tick(void);
extern void stage_six_item_init_noop(void);
extern void stage_a_idle_tick(void);
extern void stage_spawn_positions_noop(void);
extern void stage_b_post_init_noop(void);
extern void stage_item_pool_init(void *);
extern void item_recent_history_reset(void);
extern int item_transfer_stage_queue(Player *);

void item_round_setup(int stage)
{
    int i, j, n, any;
    Player *pl;
    stage_slot_queue_overflow_count = 0;
    switch (stage) {
    case 0:
        stage_round_sequence_stub();
        break;
    case 1:
        stage_layout_sequence_noop();
        break;
    case 2:
        stage_two_item_setup_noop();
        break;
    case 3:
        stage_anchor_hook_noop();
        break;
    case 4:
        stage_entrance_skip_round_setup();
        break;
    case 5:
        stage_c_idle_tick();
        break;
    case 6:
        stage_six_item_init_noop();
        break;
    case 7:
        stage_a_idle_tick();
        break;
    case 8:
        stage_spawn_positions_noop();
        break;
    case 9:
        stage_b_post_init_noop();
        break;
    }
    stage_control.spawn_delay = 180;
    stage_control.spawn_gap = 60;
    stage_item_pool_init(STAGE_SCHEDULES[stage]);
    item_recent_history_reset();
    if (game_mode == 2)
        n = 7;
    else
        switch (ITEM_RULE) {
        case 0:
            n = 3;
            break;
        case 1:
            n = 5;
            break;
        default:
            n = 7;
            break;
        }
    stage_control.slots = 0;
    for (i = 0; i < n; i++) {
        stage_control.slot_items[i] = SLOT_ORDER[i - n + 7];
        stage_control.slots++;
    }
    stage_control.queued = 0;
    stage_control.queue_head = 0;
    stage_control.spawned = 0;
    if (game_mode == 2 || (game_mode != 2 && ITEM_RULE != 0)) {
        for (i = 0; i < 4; i++) {
            pl = &player_table[i];
            if (pl->present != 0) {
                if (!game_state.boss_kind)
                    item_transfer_stage_queue(pl);
                else if (i != game_state.player)
                    item_transfer_stage_queue(pl);
            }
        }
    }
    stage_control.drop_area = DROP_AREA;
    stage_control.npicks = 0;
    stage_control.npickers = 0;
    if (game_mode != 2) {
        for (i = 0; i < 4; i++) {
            if (player_table[i].present) {
                any = 0;
                for (j = 0; j < 5; j++) {
                    if (game_state.picks[i][j]) {
                        if (item_definitions[game_state.picks[i][j]].kind != 2) {
                            stage_control.picks[stage_control.npicks].item = game_state.picks[i][j];
                            stage_control.picks[stage_control.npicks].player = i;
                            any = 1;
                            stage_control.npicks++;
                        }
                    }
                }
                if (any)
                    stage_control.npickers++;
            }
        }
    }
}
