/* @unit 0c15b91c-0c15ba84 @fill 00 */
#include "ps2_stage_camera.h"
#include "ps2_math.h"
typedef struct Model Model;
typedef struct Object Object;
struct Object {
    signed char flag, id;
    char pad2[14];
    Object *owner;
    signed char state;
    char pad21[7];
    short timer, frame;
    char pad32[8];
    Vec3 position;
    char pad52[144];
    Model *model;
    char pad200[13901];
    signed char action;
    char pad14102[35];
    signed char subaction;
    char pad14138[82];
    float size;
};
typedef struct {
    Object *object;
    char pad[14644];
} Player;
extern PlayerAimTarget player_aim_targets[];
extern Player player_table_node2[];
extern unsigned int game_frame_counter;
extern int effect_model_bank;
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void vector3_normalize_in_place(Vec3 *);
extern void smoke_puff_spawn_white_single(int, Vec3 *);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Object *);

void particle_effect_tick_aim_smoke_tip(Object *e)
{
    Object *owner;
    Vec3 d, b;
    switch (e->state) {
    case 0:
        owner = e->owner;
        d = player_aim_targets[owner->id].position;
        matrix_extract_origin_thunk(&player_table_node2[e->id].object->position, &b);
        d.x -= b.x;
        d.y -= b.y;
        d.z -= b.z;
        vector3_normalize_in_place(&d);
        e->position.x = b.x + (d.x * owner->size) * 100.0f;
        e->position.z = b.z + (d.z * owner->size) * 100.0f;
        e->position.y = b.y + (d.y * owner->size) * 100.0f;
        if ((game_frame_counter & 7) == 0)
            smoke_puff_spawn_white_single(e->id, &e->position);
        if (--e->timer <= 0) {
            e->timer = 5;
            if (++e->frame > 3)
                e->frame = 0;
        }
        {
            Model *m = e->model;
            model_bank_bind_single_part(m, e->frame, 19, effect_model_bank);
        }
        if (owner->action != 32 || owner->subaction != 11)
            e->state++;
        break;
    case 1:
        object_destroy_and_unlink(e);
        break;
    }
}
