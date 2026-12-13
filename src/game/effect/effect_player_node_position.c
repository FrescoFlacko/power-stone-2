/* @unit 0C15877C-0C1587C4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef Vec3i Vector;
typedef struct {
    char pad[108];
    Vector pos;
} Node;
typedef struct {
    signed char type, player;
    char pad2[2];
    void (*update)(int);
    char pad8[188];
    Node *nodes[1];
} Effect;
extern Effect *object_create_with_initializer(int, int, int);
extern void effect_player_burst_emitter_tick(int);
void effect_spawn_player_node_position(signed char player, Vector *position)
{
    Effect *effect;
    if ((effect = object_create_with_initializer(5, 0, 1)) != 0) {
        effect->player = player;
        effect->update = effect_player_burst_emitter_tick;
        effect->nodes[0]->pos = *position;
    }
}
