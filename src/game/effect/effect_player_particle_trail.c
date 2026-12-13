/* @unit 0c151c18-0c151f48 @fill 00 -extra=a=400 */
#include "ps2_actor.h"
#include "ps2_math.h"
#include "ps2_effect.h"
#include "ps2_render.h"
/* The object and model-part fields used by these effect handlers. */
/* Effect objects: state bytes, frame counters, and model animation data. */
/* Player storage and action projection match the neighbouring action glow. */
typedef struct {
    char pad[40];
    char transform[64];
} TrailPlayerModel;
typedef struct {
    TrailPlayerModel *model;
    char pad[0x3938 - 4];
} TrailPlayerModelSlot;
extern TrailPlayerModelSlot player_table_node4[];
extern PlayerActionColumn player_table_action[];
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define V(p, o) (*(Vec3 *)((char *)(p) + (o)))

extern void *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(char *);
extern int model_bank_bind_single_part(char *, int, int, int);
extern int effect_model_bank;
extern int model_bank_bind_part_origin(char *, int, int, int);
extern void effect_puff_spawn_at(int, char *);
extern void effect_motion_integrate(char *);
extern void effect_paired_model_fade_tick(char *);
extern int rand(void);
extern void *memset(void *, int, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void effect_debris_spawn(int, char *, Vec3 *);
extern void effect_anim_steps_reset(char *);
extern void effect_anim_steps_advance(char *);
extern void effect_integrate_velocity_accel(char *);
extern void effect_model_noop(char *, int);
extern void matrix_extract_origin_thunk(char *, void *);
extern void vector3_subtract(void *, void *, void *);
extern float vector3_normalize_and_get_length(void *);
extern void smoke_puff_spawn_white_single(int, char *);

/* manual: maintains a seven-slot rotating particle trail tied to a player's action state. */
void effect_tick_player_particle_trail(char *e);

typedef ModelPart TrailPart;

typedef struct {
    char pad0;
    signed char player;
    char pad2[2];
    void (*tick)(char *);
    char pad8[44];
    int rotate_x, rotate_y, rotate_z;
    Vec3 scale;
    char pad76[92];
    signed char visible, priority;
    char pad170[2];
    short mask;
    char pad174[22];
    TrailPart *parts[7];
} TrailObject;

void effect_spawn_player_particle_trail(signed char player)
{
    TrailObject *object;
    signed char n;
    unsigned int offset;

    if ((object = (TrailObject *)object_create_with_initializer(5, 0, 8)) == 0)
        return;
    object->player = player;
    object->tick = effect_tick_player_particle_trail;
    object->visible = 1;
    object->mask = 15;
    object->priority = 1;
    if (0U)
        object->mask = 7;
    object->rotate_x = object->rotate_y = object->rotate_z = 0;
    object->scale.x = object->scale.y = object->scale.z = 1.0f;
    n = 0;
    offset = 0;
    for (; n < 7; n++, offset += sizeof(TrailPart *)) {
        TrailPart *part = *(TrailPart **)((char *)object->parts + offset);
        model_bank_bind_single_part((char *)part, 0, 15, effect_model_bank);
        part->active = 1;
        part->flags = 5;
    }
    while (0U)
        object->rotate_x = offset;
}

void effect_tick_player_particle_trail(char *e)
{
    EffectObject *effect = (EffectObject *)e;
    struct {
        signed char countdown[8], step[8];
        signed char next, active, ending, padding;
    } *trail = (void *)((char *)effect + 1052);
    EffectPart *model;
    int i;
    if (0U) {
        trail = (void *)e;
    }
    switch (effect->phase) {
    case 0:
        effect->phase++;
        effect->frame = 8;
        memset(trail, 0, 20);
    case 1:
        model = effect->part[7];
        matrix_extract_origin_thunk(player_table_node4[effect->player].model->transform,
                                    (char *)&model->position);
        model->position.y += 40.0f;
        model->angle = (unsigned short)((short)model->angle + 0xfc00);
        if (--effect->frame == 0) {
            effect->frame = 1;
            model = effect->part[trail->next];
            if (!model->active && !trail->ending) {
                effect->frame = 8;
                model->active = 1;
                trail->step[trail->next] = 0;
                trail->countdown[trail->next] = 4;
                model_bank_bind_single_part((char *)model, 0, 15, effect_model_bank);
                matrix_extract_origin_thunk(player_table_node4[effect->player].model->transform,
                                            (char *)&model->position);
                model->position.x += (float)(rand() % 60) + -30.0f;
                model->position.y += (float)(rand() % 40) + 30.0f;
                model->position.z += (float)(rand() % 60) + -30.0f;
                trail->next = (trail->next + 1) % 6;
                trail->active++;
            }
        }

        if (0U)
            model->active = 1;
        {
            for (i = 0; i < 7; i++) {
                model = effect->part[i];
                if (model->active && --trail->countdown[i] == 0) {
                    trail->countdown[i] = 4;
                    if (++trail->step[i] > 3) {
                        model->active = 0;
                        trail->active--;
                    } else {
                        model_bank_bind_single_part((char *)model, 0, 15, effect_model_bank);
                    }
                }
            }
        }
        if (player_table_action[effect->player].action != 17 && !trail->ending) {
            trail->ending = 1;
            effect->part[7]->active = 0;
        }
        if (trail->ending && !trail->active)
            effect->phase = 2;
        break;
    case 2:
    case 3:
        object_destroy_and_unlink((char *)effect);
        break;
    }
}
