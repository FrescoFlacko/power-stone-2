/* @unit 0c131556-0c131644 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Vec3 Vec;
typedef ModelPart Part;
typedef struct Effect {
    char pad00;
    signed char player;
    char pad02[2];
    void (*tick)(struct Effect *);
    char pad08[12];
    signed char init;
    signed char phase;
    char pad16[6];
    short elapsed;
    short timer;
    char pad20[8];
    Vec position;
    Vec motion;
    Vec scale;
    char pad4c[88];
    int mode;
    char visible;
    char render_flags;
    char padaa[2];
    short render_mode;
    char padae[2];
    float opacity;
    char padb4[16];
    Part *parts[10];
} Effect;

extern Effect *object_create_with_initializer(int, int, int);
extern void effect_ten_part_burst_tick(Effect *);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern int player_effect_model_banks[];
extern const Vec effect_ten_part_burst_motion;
extern const Vec effect_ten_part_burst_scale;

void effect_spawn_ten_part_burst(const Vec *position, signed char player)
{
    Effect *effect;
    unsigned int i;
    Part *part;

    if ((effect = object_create_with_initializer(5, 0, 10)) != 0) {
        effect->visible = 1;
        effect->player = player;
        effect->render_mode = 0x405;
        effect->render_flags = 33;
        effect->init = 0;
        effect->phase = 0;
        effect->elapsed = 0;
        effect->timer = 0;
        effect->opacity = 1.0f;
        effect->position = *position;
        effect->motion = effect_ten_part_burst_motion;
        effect->scale = effect_ten_part_burst_scale;
        effect->mode = 0;
        effect->tick = effect_ten_part_burst_tick;
        i = 0;
        for (;;) {
            part = *(Part **)((char *)&effect->parts[0] + i);
            model_bank_bind_single_part(part, 0, 0, player_effect_model_banks[player]);
            part->active = 1;
            part->flags = 7;
            i += 4;
            if (i >= 40)
                break;
        }
    }
}
