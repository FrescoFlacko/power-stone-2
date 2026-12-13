/* @unit 0c0a82f8-0c0a879c @fill 00 -extra=a=400 */
#include "ps2_render.h"

typedef struct {
    ModelPart part[30];
} ModelBank;
typedef struct {
    char pad0[0x118];
    ModelPart *model;
    char pad11C[0x468 - 0x11c];
    ModelBank banks[2];
    char padBanks[0x371a - 0x468 - 0x10e0 * 2];
    signed char form;
} ScaleActor;
int anim_channels_update_playback(ScaleActor *);
void actor_return_to_neutral(ScaleActor *);
void anim_apply_root_motion_delta(ScaleActor *);
void actor_scale_part_in_model_window(ScaleActor *, int, float, float, float);
#define PART(a) \
    ((ModelPart *)((int)&(a)->banks[(a)->form] + ((a)->form == 0 ? 0 : 4) * (int)sizeof(ModelPart)))

void actor_tick_form_part_scale(ScaleActor *actor)
{
    if (!(actor->model->scale.z < 16.0f)) {
        PART(actor)->flags = 31;
        PART(actor)->scale.z -= 0.5f;
        if (1.0f > PART(actor)->scale.z)
            PART(actor)->scale.z = 1.0f;
        PART(actor)->scale.x = PART(actor)->scale.y = PART(actor)->scale.z;
    } else if (actor->model->scale.z == 11.0f) {
        PART(actor)->flags = 31;
        PART(actor)->scale.x = PART(actor)->scale.y = PART(actor)->scale.z = 3.0f;
    } else if (!(actor->model->scale.z < 6.0f)) {
        PART(actor)->flags = 31;
        PART(actor)->scale.z += 0.2f;
        if (PART(actor)->scale.z > 3.0f)
            PART(actor)->scale.z = 3.0f;
        PART(actor)->scale.x = PART(actor)->scale.y = PART(actor)->scale.z;
    } else if (6.0f > actor->model->scale.z) {
        PART(actor)->flags = 31;
        PART(actor)->scale.x = PART(actor)->scale.y = PART(actor)->scale.z = 1.0f;
    }
    if ((unsigned char)anim_channels_update_playback(actor)) {
        actor_return_to_neutral(actor);
        return;
    }
    anim_apply_root_motion_delta(actor);
}

void actor_tick_part_fourteen_scale(ScaleActor *actor)
{
    actor_scale_part_in_model_window(actor, 14, 10.0f, 12.0f, 1.4f);
    if ((unsigned char)anim_channels_update_playback(actor)) {
        actor_return_to_neutral(actor);
        return;
    }
    anim_apply_root_motion_delta(actor);
}
