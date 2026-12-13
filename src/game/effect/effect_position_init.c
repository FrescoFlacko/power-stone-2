/* @unit 0c0f2960-0c0f29a8 @fill 00 */
#include "ps2_math.h"
typedef Vec3i Position;
typedef struct {
    Position position;
    int reserved;
} PositionEntry;
typedef struct {
    char pad0[2];
    signed char id;
    char pad3[17];
    signed char phase;
    char pad15[19];
    Position position;
    char pad34[0x74];
    signed char enabled;
} Effect;
extern PositionEntry effect_initial_positions[];
void stage_prop_place_initial_position(int object)
{
    Effect *e = (Effect *)object;
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->enabled = 1;
        e->position = effect_initial_positions[e->id].position;
        break;
    case 1:
        break;
    }
}
