/* @unit 0c14bd7c-0c14c008 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"

extern void object_destroy_and_unlink(int);
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(int, int, int, int);
extern void matrix_extract_translation_vec3(int, int);
extern void vec3_transform_point_with_matrix(int, int);
extern void vec3_scale_components(int, float, float, float);
extern int math_atan2_angle16(float, float);
extern void vector3_add_in_place(int, int);
extern void effect_ring_grow_fade_spawn(int);
extern int player_model_banks_b[][2];

typedef struct Flame Flame;
typedef ModelPart FlameModel;
typedef struct {
    char reserved[40];
    char position[12];
} FlameHand;
struct Flame {
    signed char kind, player, variant;
    char reserved3;
    void (*callback)(Flame *);
    char reserved8[8];
    Flame *owner;
    signed char state, phase;
    char reserved22[6];
    short turn_step, frames;
    char reserved32[8];
    Vec3 position;
    int pitch;
    char reserved56[8];
    float scale_x, scale_y, scale_z;
    Vec3 velocity;
    char reserved88[12];
    Vec3 transform;
    char reserved112[52];
    char *attachment;
    signed char visible, priority;
    char reserved170[2];
    short flags;
    char reserved174[22];
    FlameModel *model;
    char reserved200[12];
    FlameHand *hand;
};

void effect_rising_flame_column_update(Flame *object);

void effect_rising_flame_column_spawn(Flame *owner)
{
    Flame *effect;
    if ((effect = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_single_part((int)effect->model, 0, 9,
                                    player_model_banks_b[owner->player][0]);
        effect->player = owner->player;
        effect->variant = 13;
        effect->flags = 15;
        effect->priority = 33;
        effect->owner = owner;
        effect->callback = effect_rising_flame_column_update;
        effect->scale_x = effect->scale_y = effect->scale_z = 1.0f;
    }
}

void effect_rising_flame_column_update(Flame *object)
{
    FlameModel *model;
    Vec3 transform;
    switch (object->state) {
    case 0:
        object->visible = 0;
        object->attachment = object->owner->hand->position;
        object->phase = 0;
        ++object->state;
    case 1:
        switch (object->phase) {
        case 0:
            object->visible = 1;
            object->pitch = -12098;
            model = object->model;
            model->flags = 31;
            model->scale.x = 0.99f;
            model->scale.y = 2.02f;
            model->scale.z = 0.99f;
            ++object->phase;
            break;
        case 1:
            object->pitch = -6466;
            model = object->model;
            model->scale.y = 2.5f;
            ++object->phase;
            break;
        case 2:
            object->pitch = -6400;
            model = object->model;
            model->scale.y = 3.44f;
            ++object->phase;
            object->frames = 4;
            object->velocity.y = (9.08f - model->scale.y) / (float)object->frames;
            object->turn_step = (short)((float)(-5774 - object->pitch) / (float)object->frames);
            break;
        case 3:
            object->pitch += object->turn_step;
            model = object->model;
            model->scale.y += object->velocity.y;
            if (--object->frames <= 0)
                ++object->phase;
            break;
        case 4:
            matrix_extract_translation_vec3((int)&object->transform, (int)&object->position);
            transform.x = transform.z = 0.0f;
            transform.y = -1.0f;
            vec3_transform_point_with_matrix((int)&transform, (int)&object->transform);
            object->pitch = math_atan2_angle16(transform.z, -transform.y);
            vec3_scale_components((int)&transform, 25.0f, 25.0f, 25.0f);
            object->velocity = transform;
            object->attachment = 0;
            effect_ring_grow_fade_spawn((int)object);
            ++object->phase;
        default:
            vector3_add_in_place((int)&object->position, (int)&object->velocity);
            model = object->model;
            model->scale.y = (object->position.y + -800.0f) / 570.0f * 11.45f;
            if (model->scale.y < 0.0f)
                object_destroy_and_unlink((int)object);
            break;
        }
        break;
    }
}
