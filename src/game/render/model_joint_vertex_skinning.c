/* @unit 0c02f874-0c02fd44 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Skinning: joint-group vector transform (model_skin_joint_vertices / model_skin_pose_vertices) and the pose-set joint matrix selector (model_get_pose_joint_matrix). */
typedef struct Joint {
    char pad00[8];
    int *vertices; /* 0x08: transformed position/normal words; bit 0 of the first marks it done */
    int *groups; /* 0x0c: per-joint source vectors */
    int *blends; /* 0x10: weighted vertices */
    char pad14[40 - 0x14];
    float matrix[4][4]; /* 0x28 */
    char pad68[144 - 104];
} Joint;
typedef struct Poses {
    char pad00[0x24];
    Joint rest[2][30];
    Joint set2[2][5];
    Joint set3[2][5];
    Joint set4[2][5];
} Poses;
typedef struct Model {
    char pad000[0xa8];
    signed char visible;
    char pad0a9[0xc4 - 0xa9];
    Joint *joint[(0x444 - 0xc4) / 4];
    Poses poses; /* 0x444 */
    char pad3708[0x371a - 0x3708];
    signed char mode; /* 0x371a */
} Model;
extern void matrix_load_scalar_bank(void *);
extern Vec3 model_skin_positions[], model_skin_normals[];
#define POSITIONS model_skin_positions
#define NORMALS model_skin_normals
extern float matrix_invert_lu_in_place(int);
extern void matrix_transform_point_xyz(void *, void *);
extern void matrix_transform_direction(void *, void *);
extern float vector3_normalize_and_get_length(void *);
extern void *model_get_pose_joint_matrix(Model *, int, int, int);

/* Skin a model: transform each joint group's source vectors by its matrix, then blend the weighted vertices
   in the node's space and store them, marked, in its vertex buffer. */
void model_skin_joint_vertices(Model *model, Joint *node)
{
    Vec3 *posout, *normout;
    Joint **joints;
    Vec3 position, normal, transformed_position, transformed_normal;
    int *stream;
    int groups, group, n, i, count, dest, a, b;
    float wa, wb;

    if (!model->visible)
        return;
    stream = node->groups;
    joints = model->joint;
    posout = POSITIONS;
    groups = *stream++;
    normout = NORMALS;
    for (group = 0; group < groups; ++group) {
        n = *stream;
        stream++;
        stream++;
        {
            void *m = joints[*stream++]->matrix;
            matrix_load_scalar_bank(m);
        }
        for (i = 0; i < n; i++) {
            matrix_transform_point_xyz((Vec3 *)stream, posout);
            matrix_transform_direction((Vec3 *)stream + 1, normout);
            stream += 6;
            posout++;
            normout++;
        }
    }
    matrix_load_scalar_bank(node->matrix);
    matrix_invert_lu_in_place(0);
    stream = node->blends;
    count = *stream++;
    for (i = 0; i < count; i++) {
        dest = *stream;
        stream++;
        wa = *(float *)stream++;
        wb = *(float *)stream++;
        if (wa == 0.0f) {
            stream++;
            position = POSITIONS[*stream];
            normal = NORMALS[*stream];
            stream++;
        } else if (wb == 0.0f) {
            position = POSITIONS[*stream];
            normal = NORMALS[*stream++];
            stream++;
        } else {
            const Vec3 *pa, *pb;
            a = *stream;
            stream++;
            b = *stream++;
            pa = &POSITIONS[a];
            pb = &POSITIONS[b];
            position.x = pa->x * wa + pb->x * wb;
            position.y = pa->y * wa + pb->y * wb;
            position.z = pa->z * wa + pb->z * wb;
            pb = &NORMALS[b];
            pa = &NORMALS[a];
            normal.x = pa->x * wa + pb->x * wb;
            normal.y = pa->y * wa + pb->y * wb;
            normal.z = pa->z * wa + pb->z * wb;
        }
        matrix_transform_point_xyz(&position, &transformed_position);
        matrix_transform_direction(&normal, &transformed_normal);
        vector3_normalize_and_get_length(&transformed_normal);
        *(Vec3 *)&node->vertices[dest] = transformed_position;
        *(Vec3 *)&node->vertices[dest + 3] = transformed_normal;
        node->vertices[dest] |= 1;
    }
}

/* The matrix of joint `joint` in pose set `set` (0: the model's own joints, 1-4: the stored pose tables, per mode);
   none for another set. */
void *model_get_pose_joint_matrix(Model *model, int mode, int set, int joint)
{
    Poses *poses = &model->poses;
    float(*m)[4];

    switch (set) {
    case 0:
        m = model->joint[joint]->matrix;
        break;
    case 1:
        m = poses->rest[mode][joint].matrix;
        break;
    case 2:
        m = poses->set2[mode][joint].matrix;
        break;
    case 3:
        m = poses->set3[mode][joint].matrix;
        break;
    case 4:
        m = poses->set4[mode][joint].matrix;
        break;
    default:
        m = 0;
        break;
    }
    return m;
}

/* The same skinning from the joints of the model's current pose set, without renormalizing the normals. */
void model_skin_pose_vertices(Model *model, Joint *node)
{
    Vec3 *posout, *normout;
    Vec3 position, normal, transformed_position, transformed_normal;
    int *stream;
    int groups, group, n, i, count, dest, a, b;
    int set, joint;
    float wa, wb;
    int mode = model->mode;
    if (model->visible == 0)
        return;
    stream = node->groups;
    posout = POSITIONS;
    normout = NORMALS;
    groups = *stream;
    stream++;
    for (group = 0; group < groups; ++group) {
        {
            int nn = *stream++;
            n = nn;
        }
        set = *stream++;
        joint = *stream++;
        matrix_load_scalar_bank(model_get_pose_joint_matrix(model, mode, set, joint));
        {
            int j;
            for (j = 0; j < n; j = j + 1) {
                matrix_transform_point_xyz((Vec3 *)stream, posout);
                matrix_transform_direction((Vec3 *)stream + 1, normout);
                stream += 6;
                posout++;
                normout++;
            }
        }
    }
    matrix_load_scalar_bank(node->matrix);
    matrix_invert_lu_in_place(0);
    stream = node->blends;
    count = *stream++;
    for (i = 0; i < count; i++) {
        dest = *stream;
        stream = stream + 1;
        wa = *(float *)stream++;
        wb = *(float *)stream++;
        if (wa == 0.0f) {
            stream++;
            position = POSITIONS[*stream];
            normal = NORMALS[*stream];
            stream++;
        } else if (wb == 0.0f) {
            position = POSITIONS[*stream];
            normal = NORMALS[*stream++];
            stream++;
        } else {
            const Vec3 *pa, *pb;
            a = *stream;
            stream = stream + 1;
            b = *stream;
            stream = stream + 1;
            pa = &POSITIONS[a];
            pb = &POSITIONS[b];
            position.x = pa->x * wa + pb->x * wb;
            position.y = pa->y * wa + pb->y * wb;
            position.z = pa->z * wa + pb->z * wb;
            pb = &NORMALS[b];
            pa = &NORMALS[a];
            normal.x = pa->x * wa + pb->x * wb;
            normal.y = pa->y * wa + pb->y * wb;
            normal.z = pa->z * wa + pb->z * wb;
        }
        matrix_transform_point_xyz(&position, &transformed_position);
        matrix_transform_direction(&normal, &transformed_normal);
        *(Vec3 *)&node->vertices[dest] = transformed_position;
        *(Vec3 *)&node->vertices[dest + 3] = transformed_normal;
        node->vertices[dest] |= 1;
    }
}
