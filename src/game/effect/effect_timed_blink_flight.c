/* @unit 0c16c484-0c16c730 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    signed char flag;
    char pad1[23];
    Vec3 scale;
    char pad36[84];
    int angle;
} Part;
typedef struct {
    signed char active, id, variant;
    char pad3[17];
    signed char state;
    char pad21[7];
    short timer, blink, frame;
    char pad34[6];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    Vec3 velocity;
    char pad88[196 - 88];
    Part *parts[2];
    Part *blink_part;
    Part *other_parts[5];
} Obj;
extern signed char current_stage;
extern signed char stage_layout_switching;
extern int effect_model_bank;
extern int rand(void);
extern void audio_play_default_positioned_effect(int, Vec3 *);
extern void audio_play_default_effect(int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern int model_bank_bind_part_origin(Part *, int, int, int);
extern void object_destroy_and_unlink(Obj *);

void effect_update_timed_blink_flight(Obj *o)
{
    Part *q;
    float x, y, z;
    if (!current_stage && stage_layout_switching)
        o->state = 4;
    switch (o->state) {
    case 0:
        o->position.y += 2000.0f;
        o->position.z += (float)((rand() % 200) * 10) - 2000.0f;
        o->timer = o->variant * 20 + rand() % 20 + 1;
        {
            Part *first = o->parts[0];
            first->angle = (short)-5461;
        }
        o->parts[1]->scale.z = o->parts[1]->scale.y = o->parts[1]->scale.x = 0.0f;
        o->state++;
        break;
    case 1:
        if (--o->timer)
            break;
        o->velocity.y = -20.0f;
        o->velocity.z = 10.0f;
        {
            short duration = 100;
            o->timer = duration;
            o->blink = 3;
        }
        o->frame = 1;
        o->state++;
        audio_play_default_positioned_effect(101, &o->position);
        break;
    case 2:
        q = o->parts[1];
        q->scale.x += 0.01f;
        q->scale.y += 0.01f;
        q->scale.z += 0.01f;
        if (!--o->blink) {
            o->blink = 3;
            switch (o->frame) {
            case 1:
                o->frame = 2;
                q = o->blink_part;
                model_bank_bind_single_part(q, o->frame, 84, effect_model_bank);
                break;
            case 2:
                o->frame = 3;
                q = o->blink_part;
                model_bank_bind_single_part(q, o->frame, 84, effect_model_bank);
                break;
            case 3:
                o->frame = 4;
                q = o->blink_part;
                model_bank_bind_single_part(q, o->frame, 84, effect_model_bank);
                break;
            case 4:
                o->frame = 1;
                q = o->blink_part;
                model_bank_bind_single_part(q, o->frame, 84, effect_model_bank);
                break;
            }
        }
        o->position.x += o->velocity.x;
        o->position.y += o->velocity.y;
        o->position.z += o->velocity.z;
        if (--o->timer)
            break;
        q = o->parts[0];
        x = o->position.x;
        y = o->position.y;
        z = o->position.z;
        model_bank_bind_part_origin(q, 0, 32, effect_model_bank);
        o->position.x = x;
        o->position.y = y;
        o->position.z = z;
        q->flag = 1;
        o->scale.z = o->scale.y = o->scale.x = 0.0f;
        audio_play_default_effect(209);
        o->timer = 20;
        o->state++;
        break;
    case 3:
        o->scale.x += 0.05f;
        o->scale.y += 0.05f;
        o->scale.z += 0.05f;
        if (!--o->timer)
            o->state++;
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}
