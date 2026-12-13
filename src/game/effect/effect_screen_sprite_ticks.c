/* @unit 0c15da24-0c15dd90 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    float x, y;
    char pad8[12];
} Lane;
typedef struct {
    char pad0[2];
    signed char variant;
    char pad3[17];
    signed char state, phase;
    char pad22[6];
    short timer, frame, life, spin;
    char pad36[4];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[92];
    signed char visible;
} Obj;
extern Lane effect_screen_sprite_bob_lanes[];
extern float math_sin_angle16(int);
extern void object_destroy_and_unlink(Obj *);

void effect_screen_sprite_stretch_tick(Obj *o)
{
    float value;
    switch (o->state) {
    case 0:
        o->state++;
        o->phase = 0;
        o->visible = 1;
        o->life += 900;
        /* fall through */
    case 1:
        o->life--;
        switch (o->phase) {
        case 0:
            if (--o->timer <= 0) {
                o->phase++;
                o->timer = 20;
                o->scale.y = 0.003125f;
            }
            break;
        case 1:
            o->timer--;
            value = math_sin_angle16((int)((float)o->timer / 20.0f * 16384.0f)) * 1.0f;
            o->scale.x = (1.0f - value) / 320.0f;
            if (o->timer <= 0) {
                o->phase++;
                o->timer = 60;
                o->frame = 0;
            }
            break;
        case 2:
            o->timer--;
            o->frame++;
            value = (float)o->timer / 60.0f * math_sin_angle16((int)o->frame << 13) * 0.2f;
            o->scale.x = (value + 1.0f) / 320.0f;
            if (o->timer <= 0)
                o->phase++;
            break;
        case 3:
            if (o->life <= 0)
                o->state++;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

/* manual: animate variant-specific vertical bobbing and scale phases before timed cleanup. */
void effect_screen_sprite_bob_tick(Obj *o)
{
    float divisor, value;
    switch (o->state) {
    case 0:
        o->state++;
        o->phase = 0;
        if (o->variant == 3)
            o->visible = 0;
        else
            o->visible = 1;
        o->spin = 0;
        o->life += 900;
        /* fall through */
    case 1:
        if (o->variant == 1)
            divisor = 426.666656f;
        else
            divisor = 320.0f;
        switch (o->variant) {
        case 0:
            o->spin++;
            o->position.y = math_sin_angle16((int)o->spin << 9) * 40.0f / divisor;
            break;
        case 2:
        case 3:
            o->spin++;
            o->position.y = effect_screen_sprite_bob_lanes[o->variant - 1].x +
                            math_sin_angle16((int)o->spin << 9) * 15.0f / divisor;
            break;
        }
        o->life--;
        switch (o->phase) {
        case 0:
            if (--o->timer <= 0) {
                o->phase++;
                o->timer = 20;
                o->scale.x = 1.0f / divisor;
            }
            break;
        case 1:
            o->timer--;
            value = math_sin_angle16((int)((float)o->timer / 20.0f * 16384.0f)) * 1.0f;
            o->scale.y = (1.0f - value) / divisor;
            if (o->timer <= 0) {
                o->phase++;
                o->timer = 60;
                o->frame = 0;
            }
            break;
        case 2:
            o->timer--;
            o->frame++;
            value = (float)o->timer / 60.0f * math_sin_angle16((int)o->frame << 13) * 0.2f;
            o->scale.y = (value + 1.0f) / divisor;
            if (o->timer <= 0) {
                if (o->variant == 3)
                    o->visible = 1;
                o->phase++;
            }
            break;
        case 3:
            if (o->life <= 0)
                o->state++;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}
