/* @unit 0c104650-0c10489c @fill 00 -extra=a=400 */
#include "ps2_menu.h"
#include "ps2_math.h"
#include "ps2_main_state.h"
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    unsigned char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    UiModel *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};

extern SceneState scene_state;
extern Vec2 menu_wobble_pair_positions[2];
extern int menu_wobble_pair_angles[], common_model_bank, character_selection_timer;
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern void model_bank_bind_object_parts(Obj *, int, int),
    model_bank_bind_part_origin(UiModel *, int, int, int), object_destroy_and_unlink(Obj *),
    menu_wobble_fade_tick(Obj *);
void menu_countdown_digits_tick(Obj *);
void menu_wobble_pair_spawn(void)
{
    Obj *e;
    Vec2 *point;
    Vec2 *end;
    int *angle;
    const int model_group = 132;
    int count = model_bank_get_part_count(model_group, common_model_bank);
    angle = menu_wobble_pair_angles;
    {
        Vec2 *const begin = menu_wobble_pair_positions;
        point = begin;
        end = begin + 2;
    }
    do {
        if ((e = object_create_with_initializer(5, 0, count)) != 0) {
            model_bank_bind_object_parts(e, model_group, common_model_bank);
            e->enabled = 1;
            e->flags = 31;
            e->kind = 128;
            e->head.callback = menu_wobble_fade_tick;
            e->id = -1;
            e->position.x = point->x;
            {
                const Vec2 *row = point;
                e->position.y = row->y;
            }
            e->rotation.z = *angle;
        }
        point++;
        angle++;
    } while (point < end);
}

void menu_countdown_digits_tick(Obj *e)
{
    int seconds;
    int digit;
    switch (e->phase) {
    case 0: {
        e->phase++;
        e->subphase = 0;
        e->enabled = 1;
    } break;
    }
    if (scene_state.page != 0) {
        object_destroy_and_unlink(e);
        return;
    }
    if (scene_state.substate < 2)
        e->enabled = 0;
    else
        e->enabled = 1;
    seconds = character_selection_timer / 60;
    digit = seconds / 10;
    if (digit > 0) {
        model_bank_bind_part_origin(e->models[1], 0, digit + 144, common_model_bank);
        e->models[1]->active = 1;
    } else
        e->models[1]->active = 0;
    digit = seconds % 10;
    model_bank_bind_part_origin(e->models[0], 0, digit + 144, common_model_bank);
    e->models[0]->active = 1;
}

void menu_countdown_digits_spawn(void)
{
    Obj *e;
    if (!((e = object_create_with_initializer(5, 0, 3)) != 0))
        return;
    e->enabled = 0;
    e->models[0]->position.x = -190.0f;
    e->models[1]->position.x = -230.0f;
    e->models[0]->position.y = e->models[1]->position.y = 180.0f;
    model_bank_bind_part_origin(e->models[2], 0, 137, common_model_bank);
    e->flags = 15;
    e->kind = 128;
    e->head.callback = menu_countdown_digits_tick;
    e->id = -1;
    e->position.x = 0.0f;
    e->position.y = 0.0f;
    e->position.z = 15.0f;
}
