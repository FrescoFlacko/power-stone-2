/* @unit 0c12f490-0c12f69c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Owner {
    signed char active, id;
    char pad2[25];
    signed char command;
    char pad28[14101 - 28];
    signed char action;
} Owner;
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
    Owner *owner;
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
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};


extern int player_effect_model_banks[], effect_mirrored_anchor_update_frames;
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
void effect_update_mirrored_anchor_models(Obj *e)
{
    Model *m;
    float ratio;
    int *frame;
    int action = e->owner->action;
    if (action == 26 || action == 33 || action == 20) {
    } else
        e->phase = -1;
    switch (e->phase) {
    case 0:
        switch (e->subphase) {
        case 0: {
            int turn = 970;
            ratio = (float)e->timer / 15.0f;
            m = e->models[0];
            m->rotation.y -= turn;
            m->red = ratio;
            m->green = ratio;
            m->blue = ratio;
            m = e->models[1];
            m->rotation.y += turn;
            m->red = ratio;
            m->green = ratio;
            m->blue = ratio;
            if (!(1.0f > ratio)) {
                m = e->models[0];
                m->red = m->green = m->blue = 1.0f;
                m->rotation.y += 10922;
                model_bank_bind_part_origin(m, *(frame = &effect_mirrored_anchor_update_frames), 5,
                                            player_effect_model_banks[e->id]);
                m = e->models[1];
                m->red = m->green = m->blue = 1.0f;
                m->rotation.y -= 10922;
                model_bank_bind_part_origin(m, *frame, 5, player_effect_model_banks[e->id]);
                e->subphase++;
            }
            e->timer++;
            break;
        }
        case 1:
            if (e->owner->command == 1) {
                e->models[0]->rotation.z += 3640;
                e->models[1]->rotation.z -= 3640;
                e->subphase++;
            }
            break;
        case 2:
            if (e->owner->command == 2) {
                e->timer = e->frame = 4;
                e->subphase++;
            } else if (e->owner->command == 3) {
                e->timer = e->frame = 20;
                e->subphase++;
            }
            break;
        case 3:
            ratio = (float)e->timer / (float)e->frame;
            m = e->models[0];
            m->red = ratio;
            m->green = ratio;
            m->blue = ratio;
            m = e->models[1];
            m->red = ratio;
            m->green = ratio;
            m->blue = ratio;
            if (!(ratio > 0.0f)) {
                m = e->models[0];
                m->red = m->green = m->blue = 0.0f;
                m = e->models[1];
                m->red = m->green = m->blue = 0.0f;
                e->phase++;
            }
            e->timer--;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
