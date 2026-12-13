/* @unit 0c0d8858-0c0d8ae4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Spawn a falling debris piece in a scattered column, then drop and orient it until it lands. */
typedef struct Model {
    char pad[0x7c];
    int roll, pitch;
} Model;
typedef struct Object {
    signed char kind, player;
    char pad2[2];
    void (*update)(struct Object *);
    char pad8[12];
    signed char phase;
    char pad15[7];
    short index;
    char pad1e[10];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale;
    Vec3 velocity, acceleration;
    char pad64[0xa8 - 0x64];
    signed char visible, mode;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Model *models[2];
} Object;
extern int common_model_bank;
extern signed char stage_area;
extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void object_destroy_and_unlink(Object *);
extern void effect_spawn_rising_smoke_column(Object *);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern int math_asin_angle16(float);
extern int math_atan_angle16(float);
extern int rand(void);
void debris_fall_orient_tick(Object *e);

void debris_spawn_column_piece(int index)
{
    Object *e;
    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(32, common_model_bank))) != 0) {
        e->update = debris_fall_orient_tick;
        e->player = -1;
        model_bank_bind_object_parts(e, 32, common_model_bank);
        e->flags = 31;
        e->mode = 33;
        e->pitch = e->spin = e->heading = 0;
        e->scale.x = e->scale.z = e->scale.y = 1.0f;
        e->index = index;
    }
}

void debris_fall_orient_tick(Object *e)
{
    int angle;
    if (stage_area > 1) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->visible = 1;
        e->position.x = 1400.0f;
        e->position.y = 4648.0f;
        e->position.z = 0.0f;
        e->position.x += 266.0f * (e->index / 6);
        e->position.z += -1200.0f + 400.0f * (rand() % 6);
        e->velocity.x = -50.0f;
        e->velocity.y = -40.0f;
        e->acceleration.y = -0.27f;
        e->models[0]->roll = 0x8000;
        e->models[1]->pitch = 0x4000;
        e->phase++;
    case 1:
        e->position.x += e->velocity.x;
        e->position.y += e->velocity.y;
        e->velocity.y += e->acceleration.y;
        e->velocity.x -= e->velocity.x / 100.0f;
        e->velocity.y -= e->velocity.y / 100.0f;
        e->models[0]->pitch = math_asin_angle16(e->velocity.y / e->velocity.x);
        angle = (unsigned short)math_atan_angle16(e->velocity.y / e->velocity.x);
        e->models[0]->pitch = angle;
        if (!(e->position.y > 0.0f)) {
            e->position.y = 0.0f;
            if (e->index % 6 == 5)
                effect_spawn_rising_smoke_column(e);
            if (rand() % 2 == 0)
                audio_send_indexed_command_pair(73, 0);
            e->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
