/* @unit 0c0e1fa4-0c0e2194 @fill 00 */
#include "ps2_math.h"

typedef struct {
    char pad0[8];
    int stream;
    char pad0c[0x60];
    Vec3 position;
} Part;

typedef struct Effect Effect;
struct Effect {
    char tag;
    signed char owner_index;
    char pad02[2];
    void (*update)(Effect *);
    char pad08[8];
    Effect *parent;
    signed char phase, parent_phase;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vec3 position;
    char pad34[0x74];
    char visible, layer;
    char padaa[2];
    short flags;
    char padae[0x16];
    Part *part;
};

extern const Vec3 effect_model_stream_origin;
extern const Vec3 effect_model_stream_zero_vector;
extern signed char stage_area;
extern int common_model_bank;
extern int mesh_stream_begin_edit(int, int);
extern int mesh_stream_next_record(void);
extern int mesh_stream_read_first_vector(Vec3 *);
extern int mesh_stream_write_first_vector(const Vec3 *);
extern void vector3_subtract(Vec3 *, const Vec3 *, const Vec3 *);
extern float vector3_length(const Vec3 *);
extern void object_destroy_and_unlink(Effect *);
extern int model_bank_get_part_count(int, int);
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Part *, int, int, int);

void effect_tick_model_stream_follow(Effect *effect)
{
    Part *part = effect->part;
    int stream;
    Vec3 position;
    Vec3 tmp;
    if (stage_area != 2) {
        object_destroy_and_unlink(effect);
        return;
    }
    switch (effect->phase) {
    case 0:
        effect->phase++;
        effect->visible = 1;
        effect->position = effect_model_stream_origin;
        effect->timer = 0;
        part->position = effect_model_stream_zero_vector;
        mesh_stream_begin_edit((stream = part->stream), part->stream);
        while (!mesh_stream_next_record())
            mesh_stream_write_first_vector(&effect_model_stream_zero_vector);
    case 1:
        position = effect->parent->part->position;
        vector3_subtract(&position, &position, &effect_model_stream_origin);
        effect->timer++;
        if ((effect->timer & 1) != 0) {
            mesh_stream_begin_edit((stream = part->stream), part->stream);
            while (!mesh_stream_next_record()) {
                mesh_stream_next_record();
                mesh_stream_read_first_vector(&tmp);
                mesh_stream_write_first_vector(&position);
                position = tmp;
            }
            if (effect->parent->parent_phase >= 3) {
                vector3_subtract(&tmp, &effect->parent->part->position,
                                 &effect_model_stream_origin);
                vector3_subtract(&tmp, &position, &tmp);
                if (vector3_length(&tmp) < 0.01f) {
                    object_destroy_and_unlink(effect);
                    return;
                }
            }
        } else {
            mesh_stream_begin_edit((stream = part->stream), part->stream);
            mesh_stream_next_record();
            mesh_stream_next_record();
            mesh_stream_write_first_vector(&position);
        }
        break;
    }
}

void effect_spawn_model_stream_follower(Effect *parent)
{
    Effect *effect;
    model_bank_get_part_count(0x77, common_model_bank);
    if ((effect = object_create_with_initializer(5, 0, 1)) != 0) {
        Part *part = effect->part;
        model_bank_bind_single_part(part, 0, 0x77, common_model_bank);
        effect->update = effect_tick_model_stream_follow;
        effect->owner_index = -1;
        effect->flags = 15;
        effect->layer = 33;
        effect->parent = parent;
    }
}
