/* @unit 0c12f304-0c12f490 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    float alpha, red, green, blue;
    char pad36[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 base_scale, velocity;
    char pad88[16];
    void *anchor;
    Vec3 model_position;
    Ang3 model_rotation;
    Vec3 scale;
} Model;
typedef struct Effect Effect;
struct Effect {
    signed char kind, player;
    short flags;
    void (*update)(Effect *);
    char pad08[8];
    Effect *owner;
    signed char state, phase;
    char pad16[5];
    signed char variant;
    short timer, duration, life;
    char pad22[6];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale, velocity, acceleration;
    char pad64[64];
    void *follow;
    char draw, blend;
    short padAA, mask;
    char padAE[18];
    int modelCount;
    Model *models[16];
};
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern int player_effect_model_banks[];
extern int effect_mirrored_anchor_part_count, effect_mirrored_anchor_frames;
extern float effect_mirrored_anchor_scales[][2];
typedef struct {
    Model *model;
    char pad[0x3938 - 4];
} PlayerAnchor;
extern PlayerAnchor player_table_node0[];
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void player_voice_play(Effect *, int);
extern void effect_update_mirrored_anchor_models(Effect *);
void effect_spawn_mirrored_anchor_models(Effect *owner, signed char variant)
{
    Effect *e;
    int i;
    Model *m;
    int *frames;
    if ((e = object_create_with_initializer(5, 0, effect_mirrored_anchor_part_count)) == 0)
        return;
    i = 0;
    frames = &effect_mirrored_anchor_frames;
    for (; i < e->modelCount; i++) {
        m = e->models[i];
        model_bank_bind_single_part(m, *frames, 5, player_effect_model_banks[owner->player]);
        m->flags = 543;
        m->alpha = 1.0f;
        m->anchor = &owner->models[0]->position;
        m->scale.x = effect_mirrored_anchor_scales[i][variant];
        m->scale.y = m->scale.z = effect_mirrored_anchor_scales[0][variant];
        m->red = m->green = m->blue = 0.0f;
    }
    e->draw = 1;
    e->mask = 31;
    e->blend = 33;
    e->player = owner->player;
    e->update = effect_update_mirrored_anchor_models;
    e->owner = owner;
    e->position = owner->position;
    e->rotation = owner->rotation;
    e->velocity.x = e->velocity.y = e->velocity.z = 0.0f;
    e->scale.x = e->scale.y = e->scale.z = 1.0f;
    matrix_extract_origin_thunk(&player_table_node0[owner->player].model->position, &e->position);
    e->timer = 0;
    player_voice_play(owner, 32);
}
