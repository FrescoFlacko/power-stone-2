/* @unit 0c151494-0c15173c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_camera.h"
typedef struct {
    float shrink;
    signed char live, timer, frame, wait, index, hidden;
} Animation;
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    float alpha, red, green, blue;
    char pad24[72];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad144[12];
    Animation animation;
} Model;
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
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[13887];
    unsigned char subtype;
    char pad14148[230];
    short valid;
};

typedef ObjectPosition Body;
typedef struct {
    Body *models[16];
    char pad64[0x3938 - 64];
} PlayerSlots;
extern CameraSlot camera_slots[];
extern PlayerSlots player_table_node0[];
extern signed char effect_random_scale_model_nodes[], effect_random_scale_wait_even[],
    effect_random_scale_wait_odd[];
extern int game_frame_counter, effect_model_bank;
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern float vector3_normalize_and_get_length(Vec3 *);
extern void smoke_puff_spawn_white_single(int, Vec3 *);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
void effect_random_scale_models_tick(Obj *e)
{
    Obj *owner = e->owner;
    Vec3 delta;
    int i;
    unsigned offset;
    if (!(((owner->valid != 0) && (owner->subtype == 64)) && (owner->enabled != 0)))
        e->phase = 2;
    else {
        for (i = 0; i < 5; i++) {
            matrix_extract_origin_thunk(&player_table_node0[e->owner->id]
                                             .models[effect_random_scale_model_nodes[i]]
                                             ->position,
                                        &e->models[i]->position);
            vector3_subtract(&delta, &e->models[i]->position, &camera_slots[0].look[1]);
            vector3_normalize_and_get_length(&delta);
            delta.x *= 30.0f;
            delta.y *= 30.0f;
            delta.z *= 30.0f;
            vector3_subtract(&e->models[i]->position, &e->models[i]->position, &delta);
        }
        if ((game_frame_counter & 15) == 0) {
            smoke_puff_spawn_white_single(e->owner->id, &e->models[e->index]->position);
            e->index = (e->index + 1) % 5;
        }
    }
    if ((e->owner->valid == 0) && (e->frame == 0))
        e->frame = 1;
    switch (e->phase) {
    case 0:
        i = 0;
        for (offset = 0; offset < 20; i++, offset += 4) {
            Model *m = *(Model **)((char *)e->models + offset);
            Animation *a = &(*(Model **)((char *)e->models + offset))->animation;
            if (a->live) {
                if ((--a->timer) == 0) {
                    a->timer = 2;
                    a->frame = (a->frame + 1) % 4;
                    model_bank_bind_part_origin(m, a->frame, 19, effect_model_bank);
                }
                if (e->frame) {
                    if (!a->hidden) {
                        if ((--a->wait) == 0) {
                            a->wait = effect_random_scale_wait_even[2 * a->index];
                            a->hidden++;
                            m->active = 0;
                            m->scale.x -= a->shrink;
                            m->scale.y -= a->shrink;
                            m->scale.z -= a->shrink;
                        }
                    } else {
                        if ((--a->wait) == 0) {
                            a->wait = effect_random_scale_wait_odd[2 * a->index];
                            a->index++;
                            a->hidden = 0;
                            m->active = 1;
                            if (!(4.0f > ((float)a->index))) {
                                a->live = 0;
                                e->delay--;
                                m->active = 0;
                            }
                        }
                    }
                }
            }
        }
        if (!e->delay)
            e->phase++;
        break;
    case 1:
    case 2:
        e->phase++;
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}
