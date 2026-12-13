/* @unit 0c0d805c-0c0d843c @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Stage grid debris allocation and fade. */
typedef Vec3 EffectVector;
typedef Ang3 RotationStep;
extern int common_model_bank;
extern EffectVector stage_grid_fragment_initial_velocities[];
extern EffectVector stage_grid_fragment_acceleration[];
extern RotationStep stage_grid_fragment_rotation_steps[];

extern int model_bank_get_part_count(int, int);
extern char *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(char *object, int kind, int bank);
extern void object_destroy_and_unlink(void *);
extern void audio_send_indexed_command_pair(int, int);

/* manual: two-phase falling effect with animation completion transitions. */

/* manual: table-driven entity allocation, model setup and position copy. */
char *item_spawn_from_definition(int kind, int option, int owner, EffectVector *position,
                                 int animation);

/* manual: scene progression, angular drift, and a ballistic fade-out state. */

typedef struct FallingPiece FallingPiece;
void stage_grid_fragment_tick(FallingPiece *);

typedef struct {
    char active;
    signed char id, index, spare;
    void (*update)(FallingPiece *);
    char padding[32];
    EffectVector position;
    int pitch, yaw, roll;
    char until_kind[0xa9 - 64];
    signed char kind;
    char until_flags[2];
    short flags;
} Piece;

/* Populate the three model groups as staggered rows. */
void stage_grid_fragments_spawn(char *parent)
{
    int i, model;
    Piece *object, *src;
    float left, rise, origin;

    src = (Piece *)parent;
    left = -500.0f;
    i = 0;
    do {
        model = model_bank_get_part_count(52, common_model_bank);
        if ((object = (Piece *)object_create_with_initializer(5, 0, model)) != 0) {
            object->update = stage_grid_fragment_tick;
            object->id = -1;
            object->index = i;
            model_bank_bind_object_parts((char *)object, 52, common_model_bank);
            object->flags = 15;
            object->kind = 33;
            object->position = src->position;
            object->position.x += left + 90.0f * (float)i;
            object->pitch = object->roll = object->yaw = 0;
        }
    } while (++i < 12);
    rise = 300.0f;
    origin = -300.0f;
    i = 12;
    do {
        model = model_bank_get_part_count(53, common_model_bank);
        if ((object = (Piece *)object_create_with_initializer(5, 0, model)) != 0) {
            object->update = stage_grid_fragment_tick;
            object->id = -1;
            object->index = i;
            model_bank_bind_object_parts((char *)object, 53, common_model_bank);
            object->flags = 15;
            object->kind = 33;
            object->position = src->position;
            if (i < 15) {
                object->position.x += origin + rise * (float)(i - 12);
                object->position.z += 100.0f;
            } else {
                object->position.x += origin + rise * (float)(i - 15);
                object->position.z -= 100.0f;
            }
            object->pitch = object->roll = object->yaw = 0;
        }
    } while (++i < 18);
    i = 18;
    do {
        model = model_bank_get_part_count(54, common_model_bank);
        if ((object = (Piece *)object_create_with_initializer(5, 0, model)) != 0) {
            object->update = stage_grid_fragment_tick;
            object->id = -1;
            object->index = i;
            model_bank_bind_object_parts((char *)object, 54, common_model_bank);
            object->flags = 15;
            object->kind = 33;
            object->position = src->position;
            if (i < 21) {
                object->position.x += origin + rise * (float)(i - 18);
                object->position.z += 100.0f;
            } else {
                object->position.x += origin + rise * (float)(i - 21);
                object->position.z -= 100.0f;
            }
            object->pitch = object->roll = object->yaw = 0;
        }
    } while (++i < 24);
    audio_send_indexed_command_pair(64, 0);
}

struct FallingPiece {
    char pad[2];
    signed char index;
    char reserved[17];
    signed char phase;
    char until_timer[7];
    short timer;
    char until_position[10];
    EffectVector position;
    int angles[3];
    char until_motion[12];
    EffectVector velocity, acceleration;
    char until_enable[0xa8 - 100];
    signed char enabled;
    char until_flags[3];
    short flags;
    float opacity;
};

void stage_grid_fragment_tick(FallingPiece *piece)
{
    RotationStep *angles = stage_grid_fragment_rotation_steps;
    switch (piece->phase) {
    case 0:
        piece->enabled = 1;
        piece->velocity = (stage_grid_fragment_initial_velocities)[piece->index];
        piece->acceleration = *stage_grid_fragment_acceleration;
        ++piece->phase;
        /* fall through */
    case 1:
        piece->timer = 40;
        ++piece->phase;
        /* fall through */
    case 2:
        piece->position.x += piece->velocity.x;
        piece->velocity.x += piece->acceleration.x;
        piece->position.y += piece->velocity.y;
        piece->velocity.y += piece->acceleration.y;
        piece->angles[0] += angles[piece->index].x;
        piece->angles[1] += angles[piece->index].y;
        piece->angles[2] += angles[piece->index].z;
        if (--piece->timer == 0) {
            piece->flags = 1039;
            piece->opacity = 1.0f;
            piece->timer = 20;
            ++piece->phase;
        }
        break;
    default:
        piece->position.x += piece->velocity.x;
        piece->velocity.x += piece->acceleration.x;
        piece->position.y += piece->velocity.y;
        piece->velocity.y += piece->acceleration.y;
        piece->angles[0] += angles[piece->index].x;
        piece->angles[1] += angles[piece->index].y;
        piece->angles[2] += angles[piece->index].z;
        piece->opacity -= 0.05f;
        if (--piece->timer == 0)
            object_destroy_and_unlink(piece);
    }
}
