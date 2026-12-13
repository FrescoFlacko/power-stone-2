/* @unit 0c0392bc-0c0397a4 @fill 00 @poolalign 8 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    signed char visible;
    char pad1[5];
    unsigned short flags;
    char pad8[12];
    float alpha;
    char pad24[120];
} Element;
typedef struct {
    int reserved;
    int panel_count[2], badge_count[2], mark_count[2], icon_count[2];
    Element panels[2][30];
    Element badges[2][5];
    Element marks[2][5];
    Element icons[2][5];
} Scene;
typedef struct {
    signed char visible;
    char pad1[5];
    unsigned short flags;
    char pad8[32];
    float matrix[16];
    void *parent;
    Vec3 offset;
    struct Angles {
        int x, y, z;
    } rotation;
} JointNode;
typedef struct {
    char pad0;
    signed char player;
    signed char kind;
    char pad3[193];
    JointNode *parts[16];
    char pad260[832];
    Scene scene;
    char pad14088[18];
    signed char side;
    char pad14107[64];
    signed char frozen;
} JointActor;
typedef struct {
    signed char state;
    signed char group;
    short index;
    float length;
    float scale;
    int limit;
} JointRecord;
typedef struct {
    signed char state;
    char pad1[3];
} JointProgress;
extern JointProgress render_joint_progress[4];
extern JointRecord *render_joint_constraint_records[][2];
extern int render_joint_constraint_kind_count;
extern signed char scene_state_pause_a, scene_state_pause_b;
extern Vec3 render_joint_gravity;
extern void *memset(void *, int, unsigned int);
extern void matrix_select_stack(int mode);
extern void matrix_extract_translation_vec3(void *matrix, Vec3 *out);
extern void vector3_subtract(Vec3 *out, Vec3 *a, Vec3 *b);
extern float vector3_length(Vec3 *v);
extern void vec3_scale_components(Vec3 *v, float x, float y, float z);
extern void vector3_add(Vec3 *out, Vec3 *a, Vec3 *b);
extern void matrix_load_scalar_bank(void *matrix);
extern float matrix_invert_lu_in_place(int mode);
extern void matrix_transform_point_xyz(Vec3 *in, Vec3 *out);
extern void matrix_store_current(void *matrix);
extern int math_atan2_angle16(float x, float z);
extern float math_signed_sqrt(float squared);
extern int math_atan_angle16(float ratio);
extern void vec3_int_sub(int *out, int *a, int *b);
extern void heading_clamp_signed_bounds(int delta, int *angle, int positive, int negative);
extern void matrix_translate_by_vector(Vec3 *translation);
extern float matrix_rotate_xz_by_angle(int angle);
extern float matrix_rotate_x_axis(int angle);
extern void vec3_transform_vector_with_matrix(Vec3 *v, void *matrix);
void render_reset_joint_progress(register JointActor *actor);
void *render_get_joint_group_part(JointActor *actor, int group, int index);
void render_update_joint_constraints(JointActor *actor);

void render_reset_joint_progress(register JointActor *actor)
{
    memset(&render_joint_progress[actor->player], 0, sizeof(JointProgress));
}

void *render_get_joint_group_part(JointActor *actor, int group, int index)
{
    Scene *scene = &actor->scene;
    int side = actor->side;
    switch (group) {
    case 0:
        return actor->parts[index];
    case 1:
        return &scene->panels[side][index];
    case 2:
        return &scene->badges[side][index];
    case 3:
        return &scene->marks[side][index];
    case 4:
        return &scene->icons[side][index];
    default:
        return 0;
    }
}


void render_update_joint_constraints(register JointActor *actor)
{
    JointRecord *record;
    JointNode *node;
    float length;
    float factor;
    float horizontal;
    Vec3 current;
    Vec3 parent;
    Vec3 offset;
    float matrix[16];
    struct Angles angles;
    if (actor->kind >= render_joint_constraint_kind_count)
        return;
    record = render_joint_constraint_records[actor->kind][actor->side];
    if (!record)
        return;
    matrix_select_stack(1);
    switch (render_joint_progress[actor->player].state) {
    case 0:
        render_joint_progress[actor->player].state++;
        break;
    case 1:
        while (record->state != (-1)) {
            if (!record->state) {
                node = render_get_joint_group_part(actor, record->group, record->index);
                matrix_extract_translation_vec3(node->matrix, &current);
                matrix_extract_translation_vec3(node->parent, &parent);
                vector3_subtract(&current, &current, &parent);
                record->length = vector3_length(&current);
                record->state = 1;
            }
            record++;
        }
        render_joint_progress[actor->player].state++;
        record = render_joint_constraint_records[actor->kind][actor->side];
    case 2:
        while (record->state != (-1)) {
            node = render_get_joint_group_part(actor, record->group, record->index);
            if (((!actor->frozen) && (!scene_state_pause_a)) && (!scene_state_pause_b)) {
                matrix_extract_translation_vec3(node->matrix, &current);
                matrix_extract_translation_vec3(node->parent, &parent);
                offset = render_joint_gravity;
                vec3_scale_components(&offset, record->scale, record->scale, record->scale);
                vector3_add(&current, &current, &offset);
                matrix_load_scalar_bank(node->parent);
                matrix_invert_lu_in_place(0);
                matrix_transform_point_xyz(&current, &node->offset);
                matrix_store_current(matrix);
                length = vector3_length(&node->offset);
                if (length == 0.0f)
                    length = 0.0001f;
                factor = record->length / length;
                node->offset.x *= factor;
                node->offset.y *= factor;
                node->offset.z *= factor;
                angles = node->rotation;
                if (node->offset.z == 0.0f)
                    node->offset.z = 0.0001f;
                node->rotation.y = math_atan2_angle16(node->offset.x, node->offset.z);
                {
                    float x = node->offset.x;
                    horizontal = math_signed_sqrt(x * x + node->offset.z * node->offset.z);
                }
                if (horizontal == 0.0f)
                    horizontal = 0.0001f;
                node->rotation.x = math_atan_angle16((-node->offset.y) / horizontal);
                if (angles.x & 0x8000)
                    angles.x |= (int)0xffff0000U;
                else
                    angles.x &= 0x7fff;
                if (angles.y & 0x8000)
                    angles.y |= (int)0xffff0000U;
                else
                    angles.y &= 0x7fff;
                if (node->rotation.x & 0x8000)
                    node->rotation.x |= (int)0xffff0000U;
                else
                    node->rotation.x &= 0x7fff;
                if (node->rotation.y & 0x8000)
                    node->rotation.y |= (int)0xffff0000U;
                else
                    node->rotation.y &= 0x7fff;
                vec3_int_sub((int *)&angles, &node->rotation.x, (int *)&angles);
                heading_clamp_signed_bounds(angles.y, &node->rotation.y, record->limit,
                                            (unsigned short)(-record->limit));
                heading_clamp_signed_bounds(angles.x, &node->rotation.x, record->limit,
                                            (unsigned short)(-record->limit));
                matrix_load_scalar_bank(node->parent);
                matrix_translate_by_vector(&node->offset);
                matrix_rotate_xz_by_angle(node->rotation.y);
                matrix_rotate_x_axis(node->rotation.x);
                matrix_store_current(node->matrix);
                matrix_extract_translation_vec3(node->matrix, &current);
                offset.y = 0.0f;
                offset.x = 0.0f;
                offset.z = -(record->length * 1.0f);
                vec3_transform_vector_with_matrix(&offset, node->matrix);
                vector3_subtract(&offset, &parent, &offset);
                vector3_add(&current, &current, &offset);
                matrix_load_scalar_bank(matrix);
                matrix_transform_point_xyz(&current, &node->offset);
            }
            matrix_load_scalar_bank(node->parent);
            matrix_translate_by_vector(&node->offset);
            matrix_rotate_xz_by_angle(node->rotation.y);
            matrix_rotate_x_axis(node->rotation.x);
            matrix_store_current(node->matrix);
            node->flags &= 0xfff0;
            record++;
        }
    }
}
