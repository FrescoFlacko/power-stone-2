/* @unit 0c1041f0-0c104520 @fill 00 */
#include "ps2_math.h"
#include "ps2_select.h"
typedef struct EffectModel {
    signed char active;
    char pad01[5];
    unsigned short flags;
    char pad08[12];
    float alpha;
    Vec3 color;
    char pad24[0x6c - 0x24];
    Vec3 position;
} EffectModel;
typedef struct Object {
    char field00;
    signed char id;
    char pad02[2];
    void (*update)(struct Object *);
    char pad08[0x14 - 8];
    signed char state, subphase;
    char pad16[0x28 - 0x16];
    Vec3 position;
    char pad34[0xa8 - 0x34];
    signed char enabled;
    unsigned char kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    EffectModel *models[3];
} Object;
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(EffectModel *, int, int, int);

typedef struct {
    signed char header[4];
    signed char input[5];
} MenuInputs;
extern MenuInputs scene_state;
extern CharacterSelectState character_selection_state;
extern int character_selection_linked;
#define MENU_WAIT_MODE character_selection_linked
extern int common_model_bank;

void menu_scroll_banner_fade_update(Object *e)
{
    signed char *pressed;

    switch (e->state) {
    case 0:
        ++e->state;
        e->subphase = 0;
        e->enabled = 0;
        break;
    }
    e->models[1]->position.x -= 3.0f;
    if (-480.0f > e->models[1]->position.x)
        e->models[1]->position.x += 960.0f;
    e->models[2]->position.x -= 3.0f;
    if (-480.0f > e->models[2]->position.x)
        e->models[2]->position.x += 960.0f;
    switch (e->subphase) {
    case 0: {
        int go = 0;
        if (MENU_WAIT_MODE != 0) {
            if ((pressed = scene_state.input)[3] == 0 && pressed[4] == 0)
                go = 1;
        } else {
            if ((pressed = scene_state.input)[3] == 0 && pressed[4] == 0 &&
                character_selection_state.joined > 1)
                go = 1;
        }
        if (!go)
            return;
        e->enabled = 1;
        e->models[1]->flags |= 0x400;
        e->models[2]->flags |= 0x400;
        e->models[0]->flags |= 0x200;
        e->models[1]->alpha = e->models[2]->alpha = e->models[0]->color.x = e->models[0]->color.y =
            e->models[0]->color.z = 0.0f;
        ++e->subphase;
        break;
    }
    case 1: {
        e->models[1]->alpha += 0.1f;
        if (e->models[1]->alpha > 1.0f) {
            e->models[1]->flags &= 0xfbff;
            e->models[2]->flags &= 0xfbff;
            e->models[0]->flags &= 0xfdff;
            ++e->subphase;
        }
        e->models[2]->alpha = e->models[0]->color.x = e->models[0]->color.y =
            e->models[0]->color.z = e->models[1]->alpha;
        break;
    }
    case 2: {
        int go = 0;
        if (MENU_WAIT_MODE != 0) {
            if (scene_state.input[4] != 0)
                go = 1;
        } else if (scene_state.input[4] != 0 || character_selection_state.joined <= 1)
            go = 1;
        if (!go)
            return;
        e->models[1]->flags |= 0x400;
        e->models[2]->flags |= 0x400;
        e->models[0]->flags |= 0x200;
        e->models[1]->alpha = e->models[2]->alpha = e->models[0]->color.x = e->models[0]->color.y =
            e->models[0]->color.z = 1.0f;
        ++e->subphase;
        break;
    }
    default: {
        e->models[1]->alpha -= 0.1f;
        if (e->models[1]->alpha < 0.0f) {
            e->enabled = 0;
            e->subphase = 0;
        }
        e->models[2]->alpha = e->models[0]->color.x = e->models[0]->color.y =
            e->models[0]->color.z = e->models[1]->alpha;
        break;
    }
    }
}

void menu_scroll_banner_fade_spawn(void)
{
    Object *created;
    if ((created = object_create_with_initializer(5, 0, 3)) == 0)
        return;
    model_bank_bind_part_origin(created->models[0], 0, 56, common_model_bank);
    model_bank_bind_part_origin(created->models[1], 0, 37, common_model_bank);
    model_bank_bind_part_origin(created->models[2], 0, 37, common_model_bank);
    created->models[1]->position.x += 240.0f;
    created->models[2]->position.x -= 240.0f;
    created->flags = 15;
    created->kind = 128;
    created->update = menu_scroll_banner_fade_update;
    created->id = -1;
    created->position.x = 0.0f;
    created->position.y = 0.0f;
    created->position.z = 15.0f;
}
