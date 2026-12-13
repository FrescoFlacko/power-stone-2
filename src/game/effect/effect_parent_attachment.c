/* @unit 0c12df3c-0c12e04c @fill EE -extra=a=400 */
#include "ps2_math.h"
typedef struct Model {
    signed char active;
    char pad1[5];
    short mode;
    char pad8[16];
    float scale_x, scale_y, scale_z;
    char pad24[0x68 - 0x24];
    Vec3 *attachment;
    float attachment_y;
    char pad70[0x84 - 0x70];
    float offset_x, offset_y, offset_z;
} Model;
typedef struct Effect {
    signed char tag, player, kind, pad3;
    void (*update)(struct Effect *);
    char pad8[8];
    struct Effect *owner;
    signed char phase;
    char pad15[7];
    short timer, duration;
    char pad20[8];
    Vec3 position, rotation;
    float scale_x, scale_y, scale_z;
    float velocity_x, velocity_y, velocity_z;
    char pad58[0xa8 - 0x58];
    signed char visible, flags;
    short padaa, attributes;
    char padae[0xc4 - 0xae];
    Model *model;
    char padc8[0xf4 - 0xc8];
    struct Effect *anchor;
} Effect;
typedef struct {
    Effect *actor;
    char rest[14648 - 4];
} PlayerSlot;
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void effect_owner_spin_flash_tick(Effect *);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern int player_effect_model_banks[];

extern PlayerSlot player_table_node12[];

void effect_spawn_parent_attachment(Effect *parent)
{
    Effect *e;
    Model *model;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        model = e->model;
        model_bank_bind_single_part(model, 2, 0, player_effect_model_banks[parent->player]);
        model->mode = 543;
        e->visible = 1;
        e->attributes = 31;
        e->flags = 33;
        e->player = parent->player;
        e->update = effect_owner_spin_flash_tick;
        e->position = parent->position;
        e->rotation = parent->rotation;
        e->velocity_z = 0.0f;
        e->velocity_y = 0.0f;
        e->velocity_x = 0.0f;
        e->scale_z = 1.0f;
        e->scale_y = 1.0f;
        e->scale_x = 1.0f;
        matrix_extract_origin_thunk(&player_table_node12[parent->player].actor->position,
                                    &e->position);
        model->offset_z = 1.0f;
        model->offset_y = 1.0f;
        model->offset_x = 1.0f;
        model->attachment = &parent->anchor->position;
        model->attachment_y = model->attachment_y + 0.0f;
        model->scale_z = 0.0f;
        model->scale_y = 0.0f;
        model->scale_x = 0.0f;
        e->owner = parent;
        e->phase = 0;
        e->duration = 0;
    }
}
