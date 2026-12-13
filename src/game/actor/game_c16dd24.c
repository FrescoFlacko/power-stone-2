/* @unit 0c16dd24-0c16de9c @fill 00 */
#include "ps2_math.h"
typedef Ang3 Angles;
typedef struct {
    int w[4];
} FourWords;
typedef struct Model {
    char pad0[6];
    short attr;
    char pad8[28];
    float size;
} Model;
typedef struct {
    signed char tick;
    char pad;
    short timer;
} Timing;
typedef struct Object Object;
struct Object {
    signed char flags, id, kind, pad3;
    void (*update)(Object *);
    char pad8[8];
    Object *parent;
    char pad20[20];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    char pad76[92];
    signed char visible, drawmode, mode, divisor;
    short attr, pad174;
    FourWords color;
    char pad192[4];
    Model *models[1];
    char pad200[852];
    Timing timing;
    char pad1056[13049];
    signed char palette;
};
extern int aux_model_bank;
extern FourWords object_follower_palette_colors[];
extern signed char stage_area;
extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern int model_attach_subpart_pool_a(Object *, int);
extern void collision_body_config_set(Object *, int, int, int, int, int, int, int);
extern void actor_select_default_animation(Object *, int);
extern void object_player_follower_tick(Object *);
void object_player_follower_spawn(Object *parent, int variant)
{
    int count = model_bank_get_part_count(81, aux_model_bank);
    Object *p;
    int i;
    if ((p = object_create_with_initializer(2, 0, count)) == 0)
        return;
    model_bank_bind_object_parts(p, 81, aux_model_bank);
    model_attach_subpart_pool_a(p, 1);
    p->id = parent->id;
    p->update = object_player_follower_tick;
    p->kind = variant;
    p->position = parent->position;
    p->rotation = parent->rotation;
    p->visible = 1;
    p->attr = 543;
    p->drawmode = 33;
    p->parent = parent;
    p->color = object_follower_palette_colors[parent->palette];
    p->mode = 1;
    if (p->kind == 0) {
        p->scale.x = p->scale.y = p->scale.z = 1.0f;
        p->divisor = 4;
    } else {
        p->scale.x = p->scale.y = p->scale.z = 0.5f;
        p->divisor = 2;
    }
    collision_body_config_set(p, 3, 59, 0, 64, 0, 0, 240);
    for (i = 0; i < count; i++) {
        p->models[i]->attr |= 4096;
        p->models[i]->size = p->scale.x;
    }
    actor_select_default_animation(p, 120);
    {
        Timing *timing = &p->timing;
        timing->tick = stage_area;
        timing->timer = 180;
    }
}
