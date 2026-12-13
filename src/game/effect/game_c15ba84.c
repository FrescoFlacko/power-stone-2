/* @unit 0c15ba84-0c15bc68 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Ang3 Angles;
typedef ModelPart Model;
typedef struct Object Object;
struct Object {
    char first;
    signed char id, subtype;
    char pad0;
    void (*update)(Object *);
    char pad1[8];
    Object *parent;
    signed char state;
    char pad2[7];
    short timer;
    char pad3[10];
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    float pad4, acceleration;
    char pad5[68];
    Object *link;
    signed char visible;
    char pad6[27];
    Model *models[16];
    char pad7[100];
    float ground;
    char pad8[13737];
    signed char action;
    char pad9[35];
    signed char action_detail;
};
extern int effect_model_bank;
extern unsigned char particle_flipbook_fade_frames[];
int model_bank_bind_part_origin(Model *, int, int, int);
void object_destroy_and_unlink(Object *);
void matrix_extract_translation_vec3(Object *, Vec3 *);
void vec3_transform_point_with_matrix(Vec3 *, Object *);
void particle_effect_tick_flipbook_fade(Object *e)
{
    Model *part;
    switch (e->state) {
    case 0:
        part = e->models[0];
        model_bank_bind_part_origin(part, particle_flipbook_fade_frames[e->timer], 42,
                                    effect_model_bank);
        if (e->timer >= 6) {
            part->red -= 0.2f;
            part->green -= 0.2f;
            part->blue -= 0.2f;
        }
        if (++e->timer >= 10)
            ++e->state;
        break;
    case 1:
        object_destroy_and_unlink(e);
        break;
    }
}
void particle_effect_tick_detached_pop_blink(Object *e)
{
    Object *owner;
    Vec3 d;
    switch (e->state) {
    case 0:
        owner = e->parent;
        if (owner->action == 22) {
            object_destroy_and_unlink(e);
            break;
        }
        if (owner->action == 32 && owner->action_detail == 33)
            break;
        matrix_extract_translation_vec3(e->link, &e->position);
        vec3_transform_point_with_matrix(&d, e->link);
        e->position.x += d.x;
        e->position.y += d.y;
        e->position.z += d.z;
        e->link = 0;
        e->velocity.y = 25.0f;
        e->acceleration = -2.0f;
        e->timer = 60;
        ++e->state;
        break;
    case 1:
        owner = e->parent;
        if (owner->ground + 20.0f > e->position.y || --e->timer == 0) {
            e->timer = 30;
            ++e->state;
        } else {
            e->position.y += e->velocity.y;
            e->velocity.y += e->acceleration;
            e->rotation.x += 910;
            e->rotation.y += 1820;
        }
        break;
    case 2:
        e->visible = e->timer % 2;
        if (--e->timer <= 0)
            object_destroy_and_unlink(e);
        break;
    }
}
