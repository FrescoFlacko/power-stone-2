/* @unit 0c162560-0c162770 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct Part {
    unsigned char active, pad1[5];
    short kind;
    unsigned char pad8[100];
    Vec3 offset;
    unsigned char pad120[12];
    Vec3 scale;
} Part;
typedef struct Digits Digits;
struct Digits {
    unsigned char flags;
    signed char player;
    unsigned char pad2[2];
    void (*update)(Digits *);
    unsigned char pad8[12];
    signed char phase;
    unsigned char pad21[7];
    short timer;
    unsigned char pad30[10];
    Vec3 position;
    unsigned char pad52[12];
    Vec3 scale;
    unsigned char pad76[92];
    unsigned char active, type, pad170[2];
    short mask;
    unsigned char pad174[22];
    Part *parts[4];
};
extern void object_destroy_and_unlink(Digits *);
extern Digits *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern int banner_model_bank;
extern int effect_score_digit_models[];

void effect_score_digits_tick(Digits *e)
{
    switch (e->phase) {
    case 0:
        e->position.y += 3.0f;
        if (--e->timer < 0) {
            e->timer = 6;
            e->phase++;
        }
        break;
    case 1:
        if (--e->timer < 0)
            object_destroy_and_unlink(e);
        break;
    }
}

void effect_score_digits_spawn(Vec3 *position, unsigned int value)
{
    Digits *e;
    Part *part;
    int digits[5];
    int count;
    int i;
    float x;
    if (value >= 10000)
        return;
    if (value >= 1000) {
        count = 4;
        x = 21.0f;
    } else if (value >= 100) {
        count = 3;
        x = 22.0f;
    } else if (value >= 10) {
        count = 2;
        x = 11.0f;
    } else
        count = 1;
    digits[3] = value / 1000;
    value = value % 1000;
    digits[2] = value / 100;
    value = value % 100;
    digits[1] = value / 10;
    value = value % 10;
    digits[0] = value;
    if ((e = object_create_with_initializer(5, 0, count)) == 0)
        return;
    e->player = -1;
    e->update = effect_score_digits_tick;
    e->active = 1;
    e->mask = 33;
    e->type = 33;
    e->scale.x = e->scale.y = e->scale.z = 1.0f;
    e->position = *position;
    e->position.y += 55.0f;
    e->timer = 100;
    for (i = 0; i < count; i++) {
        part = e->parts[i];
        model_bank_bind_single_part(part, 0, effect_score_digit_models[digits[i]],
                                    banner_model_bank);
        part->active = 1;
        part->kind = 48;
        part->scale.x = part->scale.y = part->scale.z = 2.2f;
        part->offset.x = x;
        x -= 22.0f;
        part->offset.y = 0.0f;
        part->offset.z = 0.0f;
    }
    e->timer = 14;
}
