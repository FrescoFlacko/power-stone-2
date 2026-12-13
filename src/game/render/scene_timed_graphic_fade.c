/* @unit 0c04f420-0c04f5a4 @fill 00 */
#include "ps2_math.h"

typedef struct {
    char flag;
    char pad01[5];
    short mask;
    char pad08[0x64];
    float x, y, z;
} ScenePart;

typedef struct {
    char tag;
    signed char player;
    char pad02[2];
    void (*update)(void *);
    char pad08[0xc];
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[10];
    float x, y, z;
    char pad34[0xc];
    float scale_x, scale_y, scale_z;
    char pad4c[0x5c];
    char visible, layer;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha;
    char padb4[0x10];
    ScenePart *part;
} SceneEffect;

extern void scene_timed_graphic_tint_tick(void *);
extern int model_bank_get_part_count(int, int);
extern SceneEffect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(SceneEffect *, int, int);
extern int model_bank_bind_single_part(ScenePart *, int, int, int);
extern void object_destroy_and_unlink(SceneEffect *);
extern int common_model_bank;
extern Vec3 route_map_place_positions[9];
#define route_map_place_positions ((float *)route_map_place_positions) /* this unit's view */

void scene_timed_graphic_spawn(void)
{
    SceneEffect *effect;
    ScenePart *part;

    if ((effect = object_create_with_initializer(
             8, 0, model_bank_get_part_count(1, common_model_bank))) != 0) {
        effect->player = -1;
        effect->update = scene_timed_graphic_tint_tick;
        model_bank_bind_object_parts(effect, 1, common_model_bank);
        effect->x /= 64.0f;
        effect->y /= 64.0f;
        effect->z = -10.0f;
        effect->scale_x = effect->scale_y = 0.015625f;
        effect->scale_z = 1.56249996e-07f;
        effect->flags = 0x21f;
        effect->layer = 33;
        part = effect->part;
        model_bank_bind_single_part(part, 0, 1, common_model_bank);
        part->flag = 1;
        part->mask = 31;
        part->x = route_map_place_positions[0];
        part->y = route_map_place_positions[1];
        part = effect->part;
        part->z = 20000.0f;
    }
}

void scene_timed_alpha_fade(SceneEffect *effect)
{
    float change = 0.05f;
    switch (effect->phase) {
    case 0:
        effect->visible = 1;
        effect->alpha = 0.0f;
        effect->timer = 180;
        effect->phase++;
    case 1:
        if (--effect->timer == 0) {
            effect->timer = 20;
            effect->phase++;
        }
        break;
    case 2:
        effect->alpha += change;
        if (--effect->timer == 0) {
            effect->timer = 120;
            effect->phase++;
        }
        break;
    case 3:
        if (--effect->timer == 0) {
            effect->timer = 20;
            effect->phase++;
        }
        break;
    case 4:
        effect->alpha -= change;
        if (--effect->timer == 0) {
            effect->timer = 60;
            effect->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(effect);
        break;
    }
}
