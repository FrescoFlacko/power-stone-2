/* @unit 0c125edc-0c126194 @fill 00 -extra=a=400 */
#include "ps2_effect_task.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef EffectTaskObject Obj;


typedef struct {
    Model *models[16];
    char pad64[0x3938 - 64];
} PlayerSlots;
typedef struct {
    float height;
    char pad4[0x3938 - 4];
} PlayerHeight;
extern PlayerSlots player_table_node0[];
extern PlayerHeight player_table_ground[];
extern int player_effect_model_banks[];
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern void model_bank_bind_object_parts(Obj *, int, int),
    matrix_extract_origin_thunk(void *, Vec3 *), object_destroy_and_unlink(Obj *);
void effect_tick_landing_spin_column(Obj *);
void effect_spawn_landing_spin_column(Obj *owner)
{
    int i;
    Obj *e;
    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(5, player_effect_model_banks[owner->id]))) == 0)
        return;
    model_bank_bind_object_parts(e, 5, player_effect_model_banks[owner->id]);
    for (i = 0; i < e->model_count; i++) {
        Model *m = e->models[i];
        m->flags = 543;
        m->red = m->green = m->blue = 1.0f;
    }
    e->id = owner->id;
    e->head.callback = effect_tick_landing_spin_column;
    e->flags = 31;
    e->kind = 33;
    e->scale.x = e->scale.y = e->scale.z = 1.0f;
    e->index = 0;
}
void effect_tick_landing_spin_column(Obj *e)
{
    Model *part;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->timer = 4;
        matrix_extract_origin_thunk((char *)player_table_node0[e->id].models[0] + 40, &e->position);
        e->position.y = player_table_ground[e->id].height;
    case 1:
        part = e->models[2];
        part->rotation.y += 5461;
        part->scale.x += .1f;
        part->scale.z += .1f;
        part = e->models[0];
        part->rotation.y -= 3640;
        part->scale.x += .05f;
        part->scale.z += .05f;
        part = e->models[1];
        part->rotation.y += 1820;
        part->scale.x += .06f;
        part->scale.z += .06f;
        switch (e->subphase) {
        case 0:
            part = e->models[0];
            part->scale.y += 1.0f;
            if (part->scale.y > 3.0f)
                e->subphase++;
            e->models[1]->scale.y = e->models[0]->scale.y;
            part = e->models[2];
            part->scale.y += .3f;
            if (part->scale.y > 1.0f)
                part->scale.y = 1.0f;
            break;
        case 1:
            part = e->models[0];
            part->scale.y -= .2f;
            if (!(part->scale.y > 0.0f)) {
                part->scale.y = 0.0f;
                e->phase++;
            }
            e->models[1]->scale.y = part->scale.y;
            if (part->scale.y < 1.0f) {
                part = e->models[0];
                part->red -= .1f;
                if (part->red < 0.0f)
                    part->red = 0.0f;
                part->green = part->blue = part->red;
                part = e->models[1];
                part->red -= .1f;
                if (part->red < 0.0f)
                    part->red = 0.0f;
                part->green = part->blue = part->red;
                part = e->models[2];
                part->red -= .1f;
                if (part->red < 0.0f)
                    part->red = 0.0f;
                part->green = part->blue = part->red;
            }
            break;
        }
        break;
    case 2:
        object_destroy_and_unlink(e);
        break;
    }
}
