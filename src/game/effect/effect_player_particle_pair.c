/* @unit 0c160dac-0c161128 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef struct {
    char pad0;
    signed char index;
    char pad2[38];
    Vec3 position;
    char pad52[308];
    float ground;
    char pad364[13737];
    signed char action;
    char pad14102[118];
    float height;
} Player;
typedef ModelPart Part;
typedef struct Obj Obj;
struct Obj {
    char pad0;
    signed char player, kind;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Player *owner;
    signed char state;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[92];
    signed char visible, priority;
    char pad170[2];
    short mask;
    char pad174[22];
    Part *parts[8];
};
extern unsigned int game_frame_counter;
extern signed char stage_layout_switching;
extern int effect_model_bank;
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void effect_spawn_scattered_frame_puff(Vec3 *);
extern Obj *object_create_with_initializer(int, int, int);
extern int rand(void);
void effect_player_particle_emitter_tick(Obj *obj);
void effect_player_ground_marker_tick(Obj *obj);
void effect_spawn_player_particle_pair(Player *owner, int kind);

void effect_player_particle_emitter_tick(Obj *obj)
{
    Player *owner = obj->owner;
    Vec3 v;
    if ((game_frame_counter % 5) == 0) {
        v = obj->position;
        v.y += (float)(rand() % 100);
        v.x += (float)((rand() % 160) - 80);
        v.z += (float)((rand() % 160) - 80);
        effect_spawn_scattered_frame_puff(&v);
    }
    if ((stage_layout_switching != 0) || (owner->action == 23)) {
        object_destroy_and_unlink(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->scale.x += 0.1f;
        obj->scale.z = obj->scale.x;
        if (obj->scale.x < 1.0f)
            break;
        obj->scale.z = 1.0f;
        obj->scale.x = 1.0f;
        obj->timer = 60;
        ++obj->state;
        break;
    case 1:
        if ((--obj->timer) > 0)
            break;
        ++obj->state;
        break;
    case 2:
        obj->scale.x -= 0.1f;
        obj->scale.z = obj->scale.x;
        if (!(obj->scale.x > 0.0f)) {
            obj->scale.x = (obj->scale.z = 0.0f);
            ++obj->state;
        }
        break;
    case 3:
        object_destroy_and_unlink(obj);
        break;
    }
}

void effect_player_ground_marker_tick(Obj *obj)
{
    Player *owner = obj->owner;
    if ((stage_layout_switching != 0) || (owner->action == 23)) {
        object_destroy_and_unlink(obj);
        return;
    }
    obj->position.x = owner->position.x;
    obj->position.z = owner->position.z;
    obj->position.y = owner->ground + 5.0f;
    switch (obj->state) {
    case 0:
        if ((++obj->timer) > 180)
            obj->state++;
        break;
    case 1:
        object_destroy_and_unlink(obj);
        break;
    }
}

void effect_spawn_player_particle_pair(Player *owner, int kind)
{
    Obj *obj;
    Part *e;
    int n;
    int i, offset;
    signed char enabled;
    float zero_scale;
    switch ((zero_scale = 0.0f, enabled = 1, kind)) {
    case 0:
        n = model_bank_get_part_count(22, effect_model_bank);
        if (n < 0)
            return;
        if ((obj = object_create_with_initializer(5, 0, n)) == 0)
            return;
        model_bank_bind_object_parts(obj, 22, effect_model_bank);
        obj->player = owner->index;
        obj->kind = kind;
        obj->callback = effect_player_particle_emitter_tick;
        obj->visible = enabled;
        obj->mask = 31;
        obj->priority = 33;
        obj->owner = owner;
        obj->scale.z = zero_scale;
        obj->scale.x = zero_scale;
        obj->scale.y = owner->height;
        obj->position.x = owner->position.x;
        obj->position.y = owner->position.y + 5.0f;
        obj->position.z = owner->position.z;
        obj->timer = 0;
        for (i = 0, offset = 0; i < n; ++i, offset += sizeof(*obj->parts)) {
            e = *(Part **)((char *)&obj->parts + offset);
            e->active = enabled;
            e->flags = 15;
            e->scale.x = e->scale.y = e->scale.z = 1.0f;
        }
        break;
    case 1:
        if ((obj = object_create_with_initializer(5, 0, 1)) == 0)
            return;
        obj->player = owner->index;
        obj->kind = kind;
        obj->callback = effect_player_ground_marker_tick;
        obj->visible = enabled;
        obj->mask = 31;
        obj->priority = 33;
        obj->owner = owner;
        obj->scale.x = obj->scale.y = obj->scale.z = owner->height;
        obj->position.x = owner->position.x;
        obj->position.y = owner->position.y + 5.0f;
        obj->position.z = owner->position.z;
        obj->timer = 0;
        e = obj->parts[0];
        model_bank_bind_single_part(e, 0, 22, effect_model_bank);
        e->active = enabled;
        e->flags = 15;
        e->scale.z = 1.0f;
        e->scale.y = 1.0f;
        e->scale.x = 1.0f;
        e->position.z = zero_scale;
        e->position.y = zero_scale;
        e->position.x = zero_scale;
        break;
    }
}
