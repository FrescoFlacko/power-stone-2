/* @unit 0c0f25d8-0c0f2628 @fill 00 */
typedef struct {
    char padding0[20];
    signed char state;
    char padding21[147];
    signed char active;
    char padding169[124];
    signed char phase;
    char padding294[8];
    short timer;
} Effect;
extern signed char stage_area;
int stage_six_prop_phase17_trigger(Effect *effect)
{
    switch (effect->state) {
    case 0:
        ++effect->state;
        effect->active = 1;
        effect->timer = 0;
    case 1:
        if (effect->phase == 16) {
            if (stage_area > 0) {
                effect->phase = 17;
                effect->timer = -17;
            }
        }
    }
}
