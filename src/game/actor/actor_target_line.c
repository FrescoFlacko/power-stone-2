/* @unit 0c07bb70-0c07bc8c @fill 00:EE */
#include "ps2_math.h"
#include "ps2_fixed_addr.h"
#include "ps2_main_state.h"
#define B(a) (*(signed char *)(a))
#define W(a) (*(int *)(a))
#define F(a) (*(float *)(a))
typedef struct {
    char pad[4];
    signed char phase;
} GamePhase;
typedef struct {
    signed char tag, player;
    char pad2[0x28 - 2];
    Vec3 position;
    char pad34[0xa8 - 0x34];
    signed char enabled;
    char padA9[0x160 - 0xa9];
    float health;
    char pad164[0x3714 - 0x164];
    signed char active;
    char pad3715[8];
    signed char kind;
    char pad371e[0x377c - 0x371e];
    int target;
    char pad3780[0x380c - 0x3780];
    Vec3 destination;
} Actor;
void matrix_load_extension_identity(void);
void render_set_line_width(float);
void render_draw_line_list0_second(Vec3 *, Vec3 *, int);
extern SceneState scene_state;
extern GameState game_state;
extern signed char round_rule_target_lines;
extern signed char game_mode;
extern signed char game_dispatch_mode_0c5421fa[];
extern int actor_target_line_colors[];
void actor_draw_target_line(int object)
{
    Actor *actor = (Actor *)object;
    int target;
    Vec3 start;
    Vec3 end;
    if (scene_state.state == 1)
        return;
    if (game_state.boss_kind && (actor->player == game_state.player))
        return;
    if (((!round_rule_target_lines) ||
         ((*PS2_FIXED_ADDR(signed char *, game_mode, 0x0c5429b4)) == 2)) ||
        (((GamePhase *)((char *)PS2_FIXED_ADDR(signed char *, game_mode, 0x0c5429b4) - 4))->phase ==
         3))
        return;
    if ((scene_state.stage != 5) || ((game_dispatch_mode_0c5421fa[-1] == 3) ? (0) : (1)))
        return;
    if ((!actor->active) || (!actor->enabled))
        return;
    if (!(actor->health > 0.0f))
        return;
    target = actor->target;
    if (!((!target) || (((int)actor) == target))) {
        matrix_load_extension_identity();
        render_set_line_width(3.0f);
        start = actor->position;
        start.y += (actor->kind != 4) ? (100.0f) : (10.0f);
        end = actor->destination;
        render_draw_line_list0_second(&start, &end, actor_target_line_colors[actor->player]);
    }
}
