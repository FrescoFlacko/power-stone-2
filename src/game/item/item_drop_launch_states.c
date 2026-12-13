/* @unit 0c0c4444-0c0c480c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_item.h"

typedef struct {
    char pad0;
    signed char player;
    char pad2[19];
    signed char phase;
    char pad16[5];
    signed char mode;
    short timer;
    char pad1e[10];
    Vec3 pos;
    int pitch;
    int heading;
    int roll;
    Vec3 scale;
    Vec3 vel;
    Vec3 acc;
    char pad64[0xa8 - 0x64];
    unsigned char flag_a8;
    char pada9[0x12a - 0xa9];
    short slot[3];
    char pad130[0x168 - 0x130];
    float v168;
    char pad16c[0x41c - 0x16c];
    unsigned char item_id;
} ItemObj;

extern ItemInfo item_definition_anims[];

extern void smoke_puff_spawn_aged_trail(Vec3 *dst, Vec3 *src, int angle, int player);
extern void smoke_puff_spawn_rgb_single(Vec3 *pos, float a, float b, float c, float d);
extern void item_apply_type_scale(ItemObj *obj);
extern void item_enter_state(ItemObj *obj, int mode, int owner);
extern int item_apply_model_and_clear_masks(ItemObj *obj, int kind);
extern float math_cos_angle16(int angle);
extern float math_sin_angle16(int angle);
extern int item_surface_contact_kind(ItemObj *obj);
extern void vector3_add_in_place(Vec3 *a, Vec3 *b);
extern int item_check_floor_drop(ItemObj *obj);
extern int rand(void);

typedef float (*AngleFn)(int);
void item_spawn_height_trailing_smoke(ItemObj *obj)
{
    Vec3 v;

    v.x = obj->pos.x;
    v.z = obj->pos.z;
    v.y = obj->v168;
    smoke_puff_spawn_aged_trail(&v, &obj->vel, obj->timer, obj->player);
    obj->timer++;
}

void item_spawn_random_smoke_burst(ItemObj *obj, int count, int span)
{
    int i = 0;
    int half = span / 2;
    Vec3 v;

    for (; i < count; i++) {
        v.x = obj->pos.x + (float)(rand() % span - half);
        v.z = obj->pos.z + (float)(rand() % span - half);
        v.y = obj->pos.y + (float)(rand() % span - half);
        smoke_puff_spawn_rgb_single(&v, 1.0f, 1.0f, 1.0f, 1.0f);
    }
}

void item_initialize_ballistic_drop(ItemObj *obj)
{
    obj->flag_a8 = 1;
    obj->vel.x = obj->vel.z = obj->vel.y = obj->acc.x = obj->acc.z = obj->acc.y = 0.0f;
    item_apply_type_scale(obj);

    switch (obj->item_id) {
    case 195:
    case 197:
        item_enter_state(obj, 2, obj->player);
        return;
    }

    {
        float rise = 20.0f;
        switch (item_definition_anims[obj->item_id].kind) {
        case 4:
            obj->pos.y += 200.0f;
            break;
        case 5:
        case 6:
            obj->pos.y += 100.0f;
            break;
        default:
            obj->pos.y += rise;
            break;
        }

        {
            int quarter_turn = 0x4000;
            float (*const cos_angle)(int) = math_cos_angle16;
            float (*const sin_angle)(int) = math_sin_angle16;
            switch (obj->mode) {
            case 0:
            default:
                obj->vel.y = rise;
                obj->acc.y = -2.0f;
                goto done5;
            case 3:
                obj->slot[2] = (short)0;
                item_enter_state(obj, 1, obj->player);
                return;
            case 4:
                item_enter_state(obj, 2, obj->player);
                return;
            case 5:
                obj->vel.y = rise;
                obj->acc.y = -2.0f;
                obj->heading = quarter_turn;
                obj->vel.x = sin_angle(obj->heading) * 5.0f;
                obj->vel.z = cos_angle(obj->heading) * 5.0f;
                goto done5;
            case 6:
                obj->vel.y = rise;
                obj->acc.y = -2.0f;
                obj->heading = quarter_turn;
                obj->vel.x = sin_angle(obj->heading) * 13.0f;
                obj->vel.z = cos_angle(obj->heading) * 13.0f;
                goto done6;
            case 8:
                obj->vel.y = 26.0f;
                obj->acc.y = -2.0f;
                obj->heading = (int)((float)((rand() % 36) * 10) * 65536.0f / 360.0f);
                obj->vel.x = sin_angle(obj->heading) * 9.5f;
                obj->vel.z = cos_angle(obj->heading) * 9.5f;
                break;
            }
        }
    done5:
    done6:
        item_apply_model_and_clear_masks(obj, item_definition_anims[obj->item_id].kind);
        obj->slot[1] = 0;
        obj->phase = 1;
    }
}

void item_tick_ballistic_drop(ItemObj *obj)
{
    if (obj->vel.y < 0.0f) {
        if (item_surface_contact_kind(obj)) {
            item_enter_state(obj, 2, obj->player);
            return;
        }
    }
    vector3_add_in_place(&obj->pos, &obj->vel);
    vector3_add_in_place(&obj->vel, &obj->acc);
}

void item_dispatch_ballistic_drop(ItemObj *obj)
{
    if (item_check_floor_drop(obj))
        return;
    switch (obj->phase) {
    case 0:
        item_initialize_ballistic_drop(obj);
        break;
    case 1:
        item_tick_ballistic_drop(obj);
        break;
    }
}

void item_poll_drop_update_gate(ItemObj *obj)
{
    if (item_check_floor_drop(obj))
        return;
}

void item_reset_drop_slots(ItemObj *obj)
{
    item_enter_state(obj, 1, obj->player);
    obj->slot[0] = obj->slot[1] = obj->slot[2] = 0;
}
