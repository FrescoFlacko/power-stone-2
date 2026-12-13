/* @unit 0c141ab0-0c141cbc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ColorArgb Color4;
typedef ModelPart Model;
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
    short extra;
    char pad26[2];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Color4 color;
    int model_count;
    Model *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};


extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int), player_effect_model_banks[];
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern float math_sin_angle16(int), effect_spinning_panel_scales[];
extern Vec3 effect_spinning_panel_positions[];
extern Color4 effect_spinning_panel_colors[];
typedef struct {
    signed char enabled;
    char pad[0x3938 - 1];
} PlayerEnabled;
extern PlayerEnabled player_table_enabled[];
void effect_update_spinning_panel(Obj *);
void effect_spawn_spinning_panels(Obj *owner, void *anchor)
{
    Obj *e;
    int i;
    float scale;
    for (i = 0; i < 4; i++) {
        int count = model_bank_get_part_count(5, player_effect_model_banks[owner->id]);
        if ((e = object_create_with_initializer(5, 0, count)) != 0) {
            model_bank_bind_object_parts(e, 5, player_effect_model_banks[owner->id]);
            e->flags = 543;
            e->kind = owner->kind;
            e->head.callback = effect_update_spinning_panel;
            e->id = owner->id;
            e->variant = i;
            e->owner = owner;
            e->index = owner->extra;
            e->attachment = anchor;
            e->rotation.x = 1820;
            e->scale.x = e->scale.y = effect_spinning_panel_scales[i];
            e->scale.z = 0.0f;
            e->position = effect_spinning_panel_positions[i];
            e->color = effect_spinning_panel_colors[e->id];
        }
    }
}
void effect_update_spinning_panel(Obj *e)
{
    float k;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->enabled = 1;
        e->timer = 0;
    case 1:
        if (!player_table_enabled[e->id].enabled) {
            object_destroy_and_unlink(e);
            return;
        }
        e->models[0]->rotation.z += 9102;
        k = .1f;
        switch (e->subphase) {
        case 0:
            e->scale.z += k;
            if (!(e->scale.z < effect_spinning_panel_scales[e->variant]))
                e->subphase++;
            break;
        case 1:
            e->timer++;
            e->scale.z = math_sin_angle16(e->timer << 14) * .4f + 1.0f;
            if (e->owner->phase > 1)
                e->subphase++;
            break;
        case 2:
            e->scale.x -= k;
            e->scale.y -= k;
            if (!(e->scale.x > 0.0f))
                object_destroy_and_unlink(e);
            break;
        }
        break;
    }
}
