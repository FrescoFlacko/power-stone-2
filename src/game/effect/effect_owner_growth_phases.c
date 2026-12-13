/* @unit 0c14e224-0c14e5b4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"


typedef struct {
    char pad0[1];
    signed char player;
    char pad2[18];
    signed char phase;
    char pad21[7];
    short timer, frame;
    char pad32[32];
    Vec3 scale;
    float growth;
    char pad80[116];
    ModelPart *parts[2];
    char pad204[94];
    short contact;
} GrowthEffect;

typedef struct {
    char pad0[280];
    ModelPart *attachment;
    char pad284[14101 - 284];
    signed char action;
    char pad14102[14648 - 14102];
} Player;

extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern float math_sin_angle16(int);
extern void actor_select_player_animation(GrowthEffect *, int);
extern void object_destroy_and_unlink(GrowthEffect *);

void effect_owner_growth_tick(GrowthEffect *effect)
{
    Player *owner = &player_table[(short)effect->player];
    ModelPart *part;

    if (--effect->timer <= 0 || owner->action != 26) {
        if (effect->phase < 4)
            effect->phase = 4;
    }
    switch (effect->phase) {
    case 0:
        if (effect->growth < 45.0f)
            effect->growth += 4.0f;
        effect->parts[0]->rotation.z += (int)(effect->growth * 65536.0f / 360.0f);
        effect->scale.z += 0.0533333346f;
        if (!(effect->scale.z < 0.8f))
            effect->scale.z = 0.8f;
        if (!((effect->scale.x += 0.0466666669f) < 0.7f)) {
            effect->scale.x = 0.7f;
            effect->parts[1]->active = 1;
            effect->frame = 0;
            effect->phase++;
        }
        effect->scale.y = effect->scale.x;
        break;
    case 1:
        effect->parts[0]->rotation.z += (int)(effect->growth * 65536.0f / 360.0f);
        effect->parts[0]->scale.x = effect->parts[0]->scale.y =
            math_sin_angle16((int)((float)(effect->timer * 8) * 65536.0f / 360.0f)) * 0.2f + 0.7f;
        effect->parts[1]->rotation.z += (int)(effect->growth / 2.0f * 65536.0f / 360.0f);
        effect->parts[1]->scale.x += 0.04375f;
        if (!(effect->parts[1]->scale.x < 0.7f))
            effect->parts[1]->scale.x = 0.7f;
        part = effect->parts[1];
        part->scale.y = part->scale.x;
        if (effect->frame == 1) {
            effect->contact = 0;
            effect->frame++;
        }
        if (!(owner->attachment->scale.z < 28.0f) && !effect->frame) {
            actor_select_player_animation(effect, 102);
            effect->frame++;
        }
        if (!(owner->attachment->scale.z < 32.0f))
            effect->phase = 4;
        break;
    case 4:
        effect->parts[0]->flags |= 0x200;
        part = effect->parts[0];
        part->red = part->green = part->blue = 1.0f;
        effect->parts[1]->flags |= 0x200;
        part = effect->parts[1];
        part->red = part->green = part->blue = 1.0f;
        effect->contact = 0;
        effect->frame = 15;
        effect->phase++;
    case 5:
        effect->parts[0]->rotation.z += 4551;
        effect->parts[0]->scale.x += 0.0200000014f;
        part = effect->parts[0];
        part->scale.y = part->scale.x;
        effect->parts[0]->red /= 1.5f;
        part = effect->parts[0];
        part->green = part->blue = part->red;

        effect->parts[1]->rotation.z += 2184;
        effect->parts[1]->scale.x += 0.0333333351f;
        part = effect->parts[1];
        part->scale.y = part->scale.x;
        effect->parts[1]->red /= 1.2f;
        part = effect->parts[1];
        part->green = part->blue = part->red;
        if (--effect->frame <= 0)
            effect->phase++;
        break;
    case 6:
        object_destroy_and_unlink(effect);
        break;
    }
}
