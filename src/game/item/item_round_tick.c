/* @unit 0c0cfc04-0c0cfe24 @fill 00 */
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_stage.h"
/* Round item scheduler: run the stage's per-frame item update, raise the spawn level with the elapsed count,
   and drop the next queued item record (offset by its owner) once the spawn delay runs out. */
typedef ObjectPosition Obj;
typedef struct Drop {
    signed char attached, owner, kind, count;
    Vec3 position;
    char data[48 - 16];
} Drop;
typedef struct Level {
    short gap, threshold;
} Level;
typedef struct World {
    char pad0[0x41c];
    Obj *controllers[35];
    char pad4a8[0x59c - 0x4a8];
    Drop *drops;
    int order[30];
    int next, total;
    unsigned char busy;
    char pad621[0x62a - 0x621];
    short gap;
    char pad62c[0x6ec - 0x62c];
    short delay, delay_reset;
    char pad6f0[0x77c - 0x6f0];
    int elapsed, level;
} World;
extern StageControl stage_control;
#define stage_control (*(World *)&stage_control) /* this unit's view */
extern signed char current_stage;
extern signed char boss_battle_kind;
#define ITEM_MODE boss_battle_kind
extern Level item_round_spawn_levels[3][4];
extern void stage_round_sequence_tick(void);
extern void stage_layout_update_sequence(void);
extern void stage_tick_segment_progression(void);
extern void stage_anchor_intro_tick(void);
extern void stage_entrance_tick_resource_sequence(void);
extern void stage_c_intro_sequence_tick(void);
extern void stage_six_flow_tick(void);
extern void stage_a_intro_sequence_tick(void);
extern void stage_spawn_positions_intro_tick(void);
extern void stage_b_intro_tick(void);
extern int round_is_active_stage_three(void);
extern int stage_find_free_slot(void);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern int item_spawn_select_and_create(int, int, int, Vec3 *, int, void *);

void item_round_tick(void)
{
    World *w = &stage_control;
    Level *t;
    int level;
    long slot;
    w->busy = 0;
    switch (current_stage) {
    case 0:
        stage_round_sequence_tick();
        break;
    case 1:
        stage_layout_update_sequence();
        break;
    case 2:
        stage_tick_segment_progression();
        break;
    case 3:
        stage_anchor_intro_tick();
        break;
    case 4:
        stage_entrance_tick_resource_sequence();
        break;
    case 5:
        stage_c_intro_sequence_tick();
        break;
    case 6:
        stage_six_flow_tick();
        break;
    case 7:
        stage_a_intro_sequence_tick();
        break;
    case 8:
        stage_spawn_positions_intro_tick();
        break;
    case 9:
        stage_b_intro_tick();
        break;
    }
    if (round_is_active_stage_three()) {
        w->elapsed++;
        switch (level = w->level, ITEM_MODE) {
        case 1:
            t = &item_round_spawn_levels[1][level];
            if (0U)
                w->gap = item_round_spawn_levels[0][0].gap;
            break;
        case 2:
            t = &item_round_spawn_levels[2][level];
            break;
        default:
            t = &item_round_spawn_levels[0][level];
            break;
        }
        if (level < 3) {
            if (w->elapsed >= t->threshold)
                w->level++;
        }
        w->gap = t->gap;
    }
    if (!(round_is_active_stage_three() && (w->next < w->total)))
        return;
    w->delay--;
    if (w->delay > 0)
        return;
    slot = stage_find_free_slot();
    if (slot < 0)
        return;
    {
        Vec3 position;
        Drop *d = &w->drops[w->order[w->next]];
        position = d->position;
        if (d->attached == 1)
            vector3_add(&position, &position, &w->controllers[d->owner]->position);
        if (item_spawn_select_and_create(d->kind, d->count, 1, &position, slot, d->data)) {
            w->delay = w->delay_reset;
            w->next++;
        }
    }
}
