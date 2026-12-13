/* @unit 0c1524d4-0c152d18 @fill 00 -extra=a=400 */
#include "ps2_math.h"

typedef Vec3 tu0_Vec3;

typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    float alpha, red, green, blue;
    float power;
    char pad28[92];
    tu0_Vec3 scale;
    char pad90[4];
    float range;
} Model;

typedef Ang3 Angles;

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
    char pad16[4];
    signed char flag;
    char pad1b;
    short timer, frame, delay, index;
    short config;
    char pad26[2];
    tu0_Vec3 position;
    Angles rotation;
    tu0_Vec3 scale;
    char pad4c[32];
    tu0_Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha;
    char padb4[16];
    Model *models[16];
    char pad104[100];
    float height;
    char pad16c[688];
    float profile_height;
};

typedef Vec3 tu1_Vec3;

typedef struct {
    signed char enabled;
    char pad1[5];
    short flags;
    char pad8[16];
    tu1_Vec3 color;
    float power;
    char pad28[92];
    tu1_Vec3 scale;
    float increment, life;
} EnvelopePart;

typedef struct {
    char pad0[176];
    float alpha;
} EffectOwner;

typedef struct {
    char pad0[16];
    EffectOwner *owner;
    char pad14[176];
    EnvelopePart *models[16];
} OwnerEffect;

typedef struct {
    char pad0[4];
    signed char index, timer;
} EnvelopeEmitter;

#define B(p, o) (*(signed char *)((char *)(p) + (o)))

#define W(p, o) (*(short *)((char *)(p) + (o)))

#define F(p, o) (*(float *)((char *)(p) + (o)))

#define RESOURCE effect_model_bank

extern Obj *object_create_with_initializer(int, int, int);

extern void effect_tick_raised_owner_marker(Obj *), effect_tick_owner_bright_sparks(Obj *);

extern int model_bank_bind_single_part(Model *, int, int, int);

extern int effect_model_bank;

extern int model_bank_bind_part_origin(EnvelopePart *, int, int, int);

void effect_spawn_raised_owner_marker(Obj *owner);

void effect_spawn_owner_bright_models(Obj *owner);

/* 0c1528f8, 0c152974 and 0c1529aa pass the emitter in r5.
   The callee's original body only consumes r4; keep both facts. */
void effect_tick_owner_part_envelopes();

void effect_spawn_owner_envelope_part(OwnerEffect *effect, EnvelopeEmitter *emitter);

void effect_restart_owner_envelope_emitter(OwnerEffect *a4);

typedef struct EnvelopeActor EnvelopeActor;
void effect_tick_owner_marker_transition(EnvelopeActor *fields);

void effect_spawn_raised_owner_marker(Obj *owner)
{
    Obj *e;
    signed char i;
    unsigned offset;
    if ((e = object_create_with_initializer(5, 1, 10)) != 0) {
        e->id = -1;
        e->head.callback = effect_tick_raised_owner_marker;
        e->enabled = 1;
        e->flags = 15;
        e->kind = 1;
        e->rotation.x = (e->rotation.y = (e->rotation.z = 0));
        e->scale.x = (e->scale.y = (e->scale.z = 1.0f));
        e->position.x = owner->position.x;
        e->position.z = owner->position.z;
        e->profile_height = (e->position.y = owner->height);
        e->position.y += 500.0f;
        e->alpha = 1.0f;
        e->owner = owner;
        e->index = owner->config;
        e->flag = 0;
        i = 0, offset = 0;
        while (i < 10) {
            (*((Model **)(((char *)e->models) + offset)))->active = 0;
            i++, offset += 4;
        }
    }
}

void effect_spawn_owner_bright_models(Obj *owner)
{
    Obj *e;
    signed char i;
    unsigned offset;
    if ((e = object_create_with_initializer(5, 1, 10)) != 0) {
        e->id = -1;
        e->head.callback = effect_tick_owner_bright_sparks;
        e->enabled = 1;
        e->flags = 33;
        e->kind = 1;
        e->rotation.x = (e->rotation.y = (e->rotation.z = 0));
        e->scale.x = (e->scale.y = (e->scale.z = 1.0f));
        e->position = owner->position;
        e->owner = owner;
        i = 0;
        for (offset = 0; i < 10; i++, offset += 4) {
            Model *m = *((Model **)(((char *)e->models) + offset));
            model_bank_bind_single_part(m, 2, 35, effect_model_bank);
            m->active = 0;
            m->flags = 17;
            m->red = 1.0f;
            m->green = 1.0f;
            m->blue = 1.0f;
            m->power = 2.0f;
        }
    }
}

void effect_tick_owner_part_envelopes(effect) OwnerEffect *effect;
{
    EnvelopePart *part;
    unsigned offset;

    for (offset = 0; offset < 16; offset += 4) {
        unsigned int base = (unsigned int)&effect->models;
        part = ((EnvelopePart **)(base + offset))[6];
        if (part->enabled) {
            part->scale.x += part->increment;
            part->scale.y += part->increment;
            part->scale.z += part->increment;
            if (!(1.0f > part->scale.x)) {
                part->color.x = part->life / 8.0f;
                part->color.y = part->life / 8.0f;
                part->color.z = part->life / 8.0f;
                if (--part->life == 0.0f)
                    part->enabled = 0;
            }
            if (part->color.x > effect->owner->alpha) {
                part->color.x = effect->owner->alpha;
                part->color.y = effect->owner->alpha;
                part->color.z = effect->owner->alpha;
            }
        }
    }
}

void effect_spawn_owner_envelope_part(OwnerEffect *effect, EnvelopeEmitter *emitter)
{
    EnvelopePart *part;

    if (--emitter->timer == 0) {
        part = ((EnvelopePart **)((unsigned int)&effect->models +
                                  (unsigned int)(emitter->index * 4)))[6];
        if (!part->enabled) {
            emitter->timer = 15;
            model_bank_bind_part_origin(part, 1, 35, effect_model_bank);
            part->enabled = 1;
            part->scale.x = (part->scale.y = (part->scale.z = 0.0f));
            part->flags = 17;
            part->color.x = 1;
            part->color.y = 1;
            part->color.z = 1;
            part->increment = 0.05f;
            part->life = 8.0f;
            part->power = 1.0f + 1.0f;
            emitter->index = (emitter->index + 1) % 4;
        } else {
            emitter->timer = 1;
        }
    }
}

void effect_restart_owner_envelope_emitter(OwnerEffect *a4)
{
    EnvelopeEmitter *emitter = (EnvelopeEmitter *)((char *)a4 + 0x41c);
    emitter->index = 0;
    emitter->timer = 1;
    effect_spawn_owner_envelope_part(a4, emitter);
}

typedef union {
    float ground_y;
    EnvelopeEmitter emitter;
} EnvelopeScratch;

struct EnvelopeActor {
    char pad_0[16];
    EffectOwner *owner;
    signed char phase;
    signed char subphase;
    signed char sequence;
    char pad_17[5];
    short timer;
    char pad_1e[14];
    float position_y;
    char pad_30[32];
    float velocity_y;
    char pad_54[8];
    float acceleration_y;
    char pad_60[80];
    float opacity;
    char pad_b4[16];
    Model *model;
    char pad_c8[32];
    Model *glow;
    char pad_ec[816];
    EnvelopeScratch scratch;
};

void effect_tick_owner_marker_transition(EnvelopeActor *fields)
{
    Model *part;
    EnvelopeScratch *scratch = &fields->scratch;
    switch (fields->subphase) {
    case 0:
        part = fields->glow;
        switch (fields->sequence) {
        case 0:
            ++fields->sequence;
            fields->velocity_y = -30.0f;
            fields->acceleration_y = -1.0f;
            model_bank_bind_single_part(part, 0, 35, RESOURCE);
            part->active = 1;
            part->flags = 17;
        case 1:
            fields->position_y += fields->velocity_y;
            fields->velocity_y += fields->acceleration_y;
            if (!(fields->position_y > scratch->ground_y)) {
                ++fields->sequence;
                fields->position_y = scratch->ground_y;
            }
            break;
        case 2:
            part->scale.y -= 0.1f;
            if (!(part->scale.y > 0.0f)) {
                ++fields->subphase;
                fields->sequence = 0;
                fields->timer = 60;
                effect_spawn_owner_bright_models((Obj *)fields);
                part->active = 0;
                effect_restart_owner_envelope_emitter((OwnerEffect *)fields);
            }
            break;
        }
        break;
    case 1:
        effect_spawn_owner_envelope_part((OwnerEffect *)fields, &scratch->emitter);
        effect_tick_owner_part_envelopes((OwnerEffect *)fields, &scratch->emitter);
        if (--fields->timer == 0) {
            ++fields->subphase;
            fields->sequence = 0;
            part = fields->model;
            model_bank_bind_single_part(part, 3, 35, RESOURCE);
            part->active = 1;
            part->scale.y = 1.0f;
            part->scale.z = 0.2f;
            part->scale.x = 0.2f;
            part->flags = 17;
            part->red = fields->owner->alpha;
            part->green = fields->owner->alpha;
            part->blue = fields->owner->alpha;
            part->range = 20.0f;
            part->power = 6.0f;
        }
        break;
    case 2:
        effect_spawn_owner_envelope_part((OwnerEffect *)fields, &scratch->emitter);
        effect_tick_owner_part_envelopes((OwnerEffect *)fields, &scratch->emitter);
        part = fields->model;
        part->scale.x += 0.2f;
        part->scale.z += 0.2f;
        if (!(part->scale.x < 4.0f))
            ++fields->subphase;
        break;
    case 3:
        effect_spawn_owner_envelope_part((OwnerEffect *)fields, &scratch->emitter);
        effect_tick_owner_part_envelopes((OwnerEffect *)fields, &scratch->emitter);
        part = fields->model;
        part->scale.x += 0.1f;
        part->scale.z += 0.1f;
        part->red = fields->owner->alpha;
        part->green = fields->owner->alpha;
        part->blue = fields->owner->alpha;
        if (!((fields->opacity -= 0.05f) > 0.0f))
            fields->phase = 2;
        break;
    }
}

typedef struct Spark {
    signed char active;
    char pad1[19];
    float alpha, red, green, blue;
    char pad24[72];
    tu0_Vec3 position;
    char pad78[4];
    int angle;
    char pad80[4];
    tu0_Vec3 scale;
    tu0_Vec3 velocity;
    char pad9c[4];
    int gravity;
} Spark;

#define UB(p, o) (*(unsigned char *)((char *)(p) + (o)))
typedef struct {
    char pad[0x41c];
    unsigned char kind;
} Kinded;

extern void object_destroy_and_unlink(Obj *);
extern int rand(void);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern tu0_Vec3 effect_owner_sparks_zero_position;

void effect_tick_raised_owner_marker(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
    case 1:
        effect_tick_owner_marker_transition((EnvelopeActor *)e);
        if (e->flag) {
            if (e->index != e->owner->config)
                e->phase = 2;
        } else {
            if (e->index == e->owner->config) {
                if (e->owner->owner) {
                    if (((Kinded *)e->owner->owner)->kind == 193) {
                        e->index = e->owner->owner->config;
                        e->owner = e->owner->owner;
                        e->flag++;
                    }
                }
            } else
                e->phase = 2;
        }
        break;
    case 2:
        e->phase++;
        break;
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_tick_owner_bright_sparks(Obj *e)
{
    Spark *p;
    unsigned int offset;
    float speed, scale;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 1;
        e->frame = 0;
    case 1:
        if (--e->timer == 0) {
            e->timer = 1;
            p = (Spark *)e->models[e->frame];
            if (!p->active) {
                p->active = 1;
                p->alpha = 1.0f;
                p->position = effect_owner_sparks_zero_position;
                p->angle = (rand() % 32) << 11;
                scale = (float)(rand() % 16 + 5) / 10.0f;
                p->scale.x = p->scale.y = p->scale.z = scale;
                p->velocity.y = (float)(rand() % 10) + 14.0f;
                p->gravity = -1;
                speed = (float)(rand() % 6 + 2);
                p->velocity.x = math_cos_angle16(-p->angle + 0x14000) * speed;
                p->velocity.z = math_sin_angle16(-p->angle + 0x14000) * speed;
                e->timer = 6;
                e->frame = (e->frame + 1) % 10;
            }
        }
        for (offset = 0; offset < 40; offset += 4) {
            p = *(Spark **)((char *)e->models + offset);
            if (0U)
                speed = offset;
            if (p->active) {
                p->position.x += p->velocity.x;
                p->position.z += p->velocity.z;
                p->position.y += p->velocity.y;
                p->velocity.y += (float)p->gravity;
                p->red = e->owner->alpha;
                p->green = e->owner->alpha;
                p->blue = e->owner->alpha;
                if (p->position.y < 0.0f)
                    p->active = 0;
            }
        }
        if (e->owner->phase >= 2)
            e->phase++;
        break;
    case 2:
        e->phase++;
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}
