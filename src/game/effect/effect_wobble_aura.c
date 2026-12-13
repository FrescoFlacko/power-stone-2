/* @unit 0c126358-0c126618 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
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
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad144[12];
    Vec3 secondary_scale;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};

typedef struct {
    Model *models[16];
    char pad64[0x3938 - 64];
} PlayerSlots;
extern GamePlayer player_table[];
extern PlayerSlots player_table_node0[];
extern short effect_wobble_aura_part_flags[];
extern int player_effect_model_banks[], model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern void model_bank_bind_object_parts(Obj *, int, int),
    matrix_extract_origin_thunk(void *, Vec3 *), object_destroy_and_unlink(Obj *);
extern float math_sin_angle16(int);
void effect_wobble_aura_tick(Obj *);
void effect_wobble_aura_spawn(Obj *owner, int duration)
{
    int i;
    Obj *e;
    if ((e = object_create_with_initializer(
             1, 0, model_bank_get_part_count(7, player_effect_model_banks[owner->id]))) == 0)
        return;
    model_bank_bind_object_parts(e, 7, player_effect_model_banks[owner->id]);
    for (i = 0; i < e->model_count; i++)
        e->models[i]->flags = effect_wobble_aura_part_flags[i];
    e->id = owner->id;
    e->flags = 527;
    e->kind = 33;
    e->head.callback = effect_wobble_aura_tick;
    e->scale.x = (e->scale.y = (e->scale.z = 1.0f));
    e->red = (e->green = (e->blue = 1.0f));
    e->owner = owner;
    e->timer = (e->frame = duration);
    if (e->frame == 0)
        e->frame = 1;
}

void effect_wobble_aura_tick(Obj *e)
{
    if ((player_table[e->id].subphase != 0) && (player_table[e->id].subphase != 2))
        goto cancel;
    if (player_table[e->id].subphase != 2)
        if (player_table[e->id].action != 26) {
        cancel:
            e->enabled = 0;
            object_destroy_and_unlink(e);
            return;
        }
    switch (e->phase) {
    case 0:
        e->phase++;
    case 1:
        matrix_extract_origin_thunk(((char *)player_table_node0[e->id].models[0]) + 40,
                                    &e->position);
        e->rotation = e->owner->rotation;
        e->rotation.y += 16384;
        e->models[1]->rotation.y += 5461;
        e->models[0]->rotation.z += 3640;
        switch (e->subphase) {
        case 0:
            e->subphase++;
            break;
        case 1:
            e->enabled = 1;
            e->subphase++;
        case 2:
            e->timer--;
            {
                float half = .5f;
                e->models[0]->scale.z = (((float)(e->frame - e->timer)) / ((float)e->frame)) * half;
                e->models[0]->scale.z += half + (.1f * math_sin_angle16(((int)e->timer) << 14));
            }
            e->models[0]->scale.x = (e->models[0]->scale.y = e->models[0]->scale.z);
            if (!e->timer) {
                e->subphase++;
                e->timer = 10;
            }
            break;
        case 3:
            e->red -= .1f;
            if (e->red < 0.0f)
                e->red = 0.0f;
            e->green = (e->blue = e->red);
            e->timer--;
            if (!e->timer)
                e->phase++;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
