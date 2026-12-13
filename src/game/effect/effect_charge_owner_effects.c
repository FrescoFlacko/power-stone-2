/* @unit 0c123f20-0c124c04 @fill 00 -extra=a=400 */
#include "ps2_effect_tables.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef Ang3 Angles;
typedef ModelPart Model;
typedef struct {
    char pad0[56];
    int angle;
    char pad3c[16];
    float radius, rise_speed, radius_limit;
    char pad58[108];
    Model *model;
} Effect;
extern int rand(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
void effect_init_random_orbit_particle(Effect *e)
{
    Model *m = e->model;
    m->flags = 543;
    m->anchor = (char *)e + 100;
    e->radius = 20.0f + 10.0f * (float)(rand() % 10);
    e->radius_limit = e->radius + 10.0f * (float)(rand() % 10) + 1.0f;
    e->rise_speed = (float)(rand() % 8) + 3.5f;
    e->angle = (int)((float)(rand() % 20 + 15) * 65536.0f / 360.0f);
    m->position.x = math_sin_angle16(e->angle) * e->radius;
    m->position.z = math_cos_angle16(e->angle) * e->radius;
    m->position.y = 10.0f + 10.0f * (float)(rand() % 10);
    m->scale.x = m->scale.y = m->scale.z = e->radius / 100.0f + 1.0f;
    m->rotation.y = (int)((float)(360 / (rand() % 36 + 1)) * 65536.0f / 360.0f);
    m->green = m->blue = m->red = 0.01f;
}

/* Owner-held effect ticks: an orbiting spark that grows then flies off, a spinning four-part halo, a rising
   ten-spark spiral, and a keyframed swelling glow, each ending once the owner leaves its charge action. */
typedef struct Part {
    signed char visible;
    char pad1[0x18 - 1];
    float a, b, c;
    char pad24[0x6c - 0x24];
    Vec3 offset;
    char pad78[4];
    int yaw;
    char pad80[4];
    Vec3 scale;
} Part;
typedef struct Owner {
    char pad0[0x15];
    signed char step;
    char pad16[0x28 - 0x16];
    Vec3 position;
    char pad34[0x3715 - 0x34];
    signed char action;
    char pad3716[0x375a - 0x3716];
    signed char stance;
} Owner;
typedef struct ChargeEffect {
    signed char active, player, variant;
    char pad3[0x10 - 3];
    Owner *owner;
    signed char phase, step;
    char pad16[0x1c - 0x16];
    short timer, key;
    char pad20[0x28 - 0x20];
    Vec3 position;
    char pad34[4];
    int heading;
    char pad3c[0x4c - 0x3c];
    float radius, rise, limit;
    char pad58[0xc4 - 0x58];
    Part *parts[10];
} ChargeEffect;
/* part pointer at byte offset off of the part table */
#define PART_AT(e, off) (*(Part **)((char *)(e)->parts + (off)))

extern EffectScaleKey effect_charge_glow_keys_kind0[];
extern EffectScaleKey effect_charge_glow_keys_kind1[];
extern EffectScaleKey effect_charge_glow_keys_kind2[];
extern void object_destroy_and_unlink(ChargeEffect *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int rand(void);

void effect_charge_orbit_spark_update(ChargeEffect *e)
{
    Part *part = e->parts[0];
    float step = 5.0f;
    int full_turn = 65536;

    switch (e->step) {
    case 0:
        part->offset.y += e->rise;
        part->yaw += e->heading;
        part->offset.x = math_cos_angle16(-part->yaw + full_turn) * e->radius;
        part->offset.z = math_sin_angle16(-part->yaw + full_turn) * e->radius;
        if (e->radius > e->limit)
            e->radius += step;
        if (part->a < 1.0f) {
            part->a += ((float)(rand() % 10) + 1.0f) / 30.0f;
            if (part->a > 1.0f)
                part->a = 1.0f;
            part->b = part->c = part->a;
        }
        if (--e->timer == 0 || e->owner->action != 26 ||
            (e->owner->stance != 1 && e->owner->stance != 4) || e->owner->step > 2) {
            e->step++;
            e->timer = 25;
        }
        break;
    case 1:
        part->offset.y += e->rise;
        part->yaw += e->heading;
        e->radius += (float)(rand() % 3) + step;
        part->offset.x = math_cos_angle16(-part->yaw + full_turn) * e->radius;
        part->offset.z = math_sin_angle16(-part->yaw + full_turn) * e->radius;
        if (part->a > 0.0f) {
            if ((part->a -= 0.04f) < 0.0f)
                part->a = 0.0f;
            part->b = part->c = part->a;
        }
        if (--e->timer == 0)
            e->step++;
        break;
    case 2:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_charge_halo_update(ChargeEffect *e)
{
    unsigned int i;
    Owner *p;
    switch (e->step) {
    case 0:
        e->heading = (unsigned short)(e->heading + 1456);
        if (--e->timer == 0 || e->owner->step > 2) {
            for (i = 0; (i < 16) ? 1 : 0; i += 4) {
                PART_AT(e, i)->b = PART_AT(e, i)->c = PART_AT(e, i)->a = 1.0f;
            }
            e->timer = 20;
        } else {
            p = e->owner;
            if (p->action == 26 && (p->stance == 1 || p->stance == 4) && p->step <= 2)
                break;
        }
        e->step++;
        break;
    case 1:
        for (i = 0; (i < 16) ? 1 : 0; i += 4) {
            PART_AT(e, i)->a *= 0.9f;
            PART_AT(e, i)->b = PART_AT(e, i)->c = PART_AT(e, i)->a;
        }
        e->heading = (unsigned short)(e->heading + 1456);
        if (--e->timer == 0)
            e->step++;
        break;
    case 2:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_charge_spiral_update(ChargeEffect *e)
{
    unsigned int i;
    Part *p;
    switch (e->step) {
    case 0:
        i = 0;
        do {
            p = *(Part **)((char *)e->parts + i);
            p->yaw += (int)(p->b * 65536.0f / 360.0f);
            p->offset.y += p->c;
            p->offset.x = math_sin_angle16(p->yaw) * p->a;
            p->offset.z = math_cos_angle16(p->yaw) * p->a;
            if (p->offset.y > e->position.y + 400.0f)
                p->offset.y = e->position.y;
            i = i + 4;
        } while (i < 40 ? 1 : 0);
        if (--e->timer == 0 || e->owner->action != 26 ||
            (e->owner->stance != 1 && e->owner->stance != 4) || e->owner->step > 2) {
            e->step++;
            e->timer = 60;
        }
        break;
    case 1:
        i = 0;
        do {
            p = *(Part **)((char *)e->parts + i);
            if (p->visible) {
                if (rand() % 10 == 0)
                    p->visible = 0;
                p->yaw += (int)(p->b * 65536.0f / 360.0f);
                p->offset.y += p->c;
                p->a += (float)(rand() % 3) + 3.0f;
                p->offset.x = math_sin_angle16(p->yaw) * p->a;
                p->offset.z = math_cos_angle16(p->yaw) * p->a;
            }
            i = i + 4;
        } while (i < 40 ? 1 : 0);
        if (--e->timer == 0)
            e->step = e->step + 1;
        break;
    case 2:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_charge_glow_update(ChargeEffect *e)
{
    Part *part;
    EffectScaleKey *k;
    float distance;
    switch (e->step) {
    case 0:
        if (e->timer > 180 || e->owner->action != 26 ||
            (e->owner->stance != 1 && e->owner->stance != 4) || e->owner->step > 2) {
            e->step++;
            break;
        }
        e->position = e->owner->position;
        e->position.y += 250.0f;
        e->heading += 3640;
        switch (e->variant) {
        case 0:
            k = &effect_charge_glow_keys_kind0[e->key];
            break;
        case 1:
            k = &effect_charge_glow_keys_kind1[e->key];
            break;
        case 2:
            k = &effect_charge_glow_keys_kind2[e->key];
            break;
        }
        if (e->timer >= k->frame) {
            k++;
            e->key++;
        }
        if (k->frame != 999) {
            part = e->parts[0];
            distance = (float)k->frame - (float)e->timer;
            if (distance) {
                part->scale.x += (k->scale.x - part->scale.x) / (float)(k->frame - e->timer);
                part->scale.y += (k->scale.y - part->scale.y) / (float)(k->frame - e->timer);
                part->scale.z += (k->scale.z - part->scale.z) / (float)(k->frame - e->timer);
            } else {
                part->scale.x += k->scale.x;
                part->scale.y += k->scale.y;
                part->scale.z += k->scale.z;
            }
        }
        e->timer++;
        break;
    case 1:
        e->heading += 3640;
        part = e->parts[0];
        part->b = part->c = (part->a -= 0.03f);
        if (!(part->a > 0.0f))
            e->step++;
        break;
    case 2:
        object_destroy_and_unlink(e);
        break;
    }
}

typedef struct CanonModel CanonModel;
struct CanonModel {
    signed char active;
    char pad01[5];
    short flags;
    char pad08[0x18 - 8];
    float red, green, blue;
    char pad24[0x6c - 0x24];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
};
typedef struct CanonEffect CanonEffect;
struct CanonEffect {
    signed char active, player, variant;
    char pad03[1];
    void (*update)(ChargeEffect *);
    char pad08[8];
    CanonEffect *owner;
    signed char phase;
    char pad15[7];
    short timer, frame;
    char pad20[8];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char visible, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    CanonModel *models[16];
};
typedef struct {
    Vec3 scale;
    int yaw;
    float lift;
} HaloRow;
extern const HaloRow effect_charge_halo_rows[];
extern int player_effect_model_banks[];
extern CanonEffect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(CanonModel *, int, int, int);

#define CHARGE_HEADER(e, parent, handler, mask) \
    (e)->player = (parent)->player;             \
    (e)->update = (handler);                    \
    (e)->visible = 1;                           \
    (e)->flags = (mask);                        \
    (e)->kind = 33

void effect_spawn_charge_by_kind(CanonEffect *parent, signed char kind)
{
    CanonEffect *e;
    CanonModel *p;
    const HaloRow *row;
    int n;
    unsigned int slot;
    signed char saved = kind;
    (void)&saved;
    (void)&slot;
    switch (slot = saved) {
    case 0:
        for (n = 8; n; n--) {
            if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
                model_bank_bind_single_part(e->models[0], rand() % 3, 5,
                                            player_effect_model_banks[parent->player]);
                CHARGE_HEADER(e, parent, effect_charge_orbit_spark_update, 15);
                e->scale.x = 1.0f;
                e->scale.y = 1.0f;
                e->scale.z = 1.0f;
                e->position = parent->position;
                e->rotation = parent->rotation;
                effect_init_random_orbit_particle((Effect *)e);
                e->owner = parent;
                e->timer = 300;
            }
        }
        break;
    case 1:
        if ((e = object_create_with_initializer(5, 0, 4)) == 0)
            break;
        CHARGE_HEADER(e, parent, effect_charge_halo_update, 31);
        e->position = parent->position;
        e->rotation = parent->rotation;
        e->scale.z = 1.0f;
        e->scale.y = 1.0f;
        e->scale.x = 1.0f;
        for (row = effect_charge_halo_rows, slot = 0; slot < 16;) {
            p = *(CanonModel **)((char *)e->models + slot);
            model_bank_bind_single_part(p, 0, 6, player_effect_model_banks[parent->player]);
            p->active = 1;
            p->flags = 543;
            p->position.x = p->position.z = 0.0f;
            p->position.y = row->lift;
            p->scale = row->scale;
            p->rotation.y = row->yaw;
            p->green = p->blue = p->red = 1.0f;
            ++row;
            slot += 4;
        }
        goto finish;
    case 2:
        if ((e = object_create_with_initializer(5, 0, 10)) == 0)
            break;
        CHARGE_HEADER(e, parent, effect_charge_spiral_update, 15);
        e->position = parent->position;
        e->rotation = parent->rotation;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        slot = 0;
        for (; slot < 40;) {
            p = *(CanonModel **)((char *)e->models + slot);
            model_bank_bind_single_part(p, rand() % 3 + 1, 6,
                                        player_effect_model_banks[parent->player]);
            p->active = 1;
            p->flags = 543;
            p->red = 50.0f + 10.0f * (float)(rand() % 20);
            p->rotation.y = (int)((float)(5 * (rand() % 72)) * 65536.0f / 360.0f);
            p->position.x = math_sin_angle16(p->rotation.y) * p->red;
            p->position.z = math_cos_angle16(p->rotation.y) * p->red;
            p->position.y = (float)(rand() % 20) * 10.0f;
            p->scale.x = p->scale.y = p->scale.z = 2.0f;
            p->green = (float)(rand() % 5 + 5);
            p->blue = (float)(rand() % 8) + 0.5f;
            slot += 4;
        }
    finish:
        e->phase = saved;
        e->owner = parent;
        e->timer = 300;
        break;
    case 3:
    case 4:
    case 5:
        if ((e = object_create_with_initializer(5, 0, 1)) == 0)
            break;
        CHARGE_HEADER(e, parent, effect_charge_glow_update, 15);
        e->position = parent->position;
        e->position.y += 250.0f;
        e->rotation = parent->rotation;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        p = e->models[0];
        switch (slot) {
        case 3:
            e->variant = 0;
            model_bank_bind_single_part(p, 0, 7, player_effect_model_banks[parent->player]);
            break;
        case 4:
            e->variant = 1;
            model_bank_bind_single_part(p, 1, 7, player_effect_model_banks[parent->player]);
            break;
        case 5:
            e->variant = 2;
            model_bank_bind_single_part(p, 2, 7, player_effect_model_banks[parent->player]);
            break;
        }
        p->active = 1;
        p->flags = 543;
        p->green = p->blue = p->red = 1.0f;
        p->scale.x = p->scale.y = p->scale.z = 0.0f;
        e->frame = e->timer = 0;
        e->owner = parent;
        break;
    }
}
