/* @unit 0c0389dc-0c0392bc @fill 00 */
#include "ps2_math.h"
#include "ps2_stage.h"
#include "ps2_actor.h"
#ifndef CANON_DEF_CanonAnimStep
#define CANON_DEF_CanonAnimStep
typedef struct CanonAnimStep CanonAnimStep;
struct CanonAnimStep {
    signed char frames; /* +0x00 */
    signed char anim; /* +0x01 */
    unsigned char next; /* +0x02 */
};
#endif
typedef struct CanonRender_RenderContext {
    int size; /* +0x00 */
    int saved_registers_0; /* +0x04 */
    int saved_registers_1; /* +0x08 */
} CanonRender_RenderContext;
#define SB(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define UH(p, o) (*(u16 *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
typedef struct MotionObject {
    char pad0[12];
    struct MotionObject *next;
    char pad10[0x178 - 16];
    float motion[3];
} MotionObject;


extern void matrix_load_scalar_bank(char *matrix);
extern void matrix_transform_point_xyz(char *in, float *out);
extern void matrix_load_extension_identity(void);
extern void matrix_store_current(char *matrix);
extern void matrix_set_bank_translation(float *translation);
extern void matrix_multiply_current(char *matrix);
extern void matrix_select_stack(int mode);
extern MotionObject *object_list_heads[];
extern float matrix_column_x_length(char *matrix);
extern float matrix_column_y_length(char *matrix);
extern float matrix_column_z_length(char *matrix);

void anim_object_compose_model_channels(void *object);
void anim_object_compose_inline_channels(void *object);
void anim_list_compose_model_channels(int a4);
void anim_compose_all_player_channels(void);
void anim_list_compose_inline_channels(int a4);
void anim_list_compose_moving_models(int list);
void anim_list_compose_moving_inline(int a4);
void anim_compose_scene_root_channels(void);
void anim_compose_player_attachments(int player);

typedef unsigned short u16;
#define SB(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define UH(p, o) (*(u16 *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
extern void matrix_load_scalar_bank(char *);
extern void matrix_transform_point_xyz(char *, float *);
extern void matrix_load_extension_identity(void);
extern void matrix_store_current(char *);
extern void matrix_set_bank_translation(float *);
extern void matrix_multiply_current(char *);
extern void matrix_translate_by_vector(int);
extern void matrix_rotate_xy_by_angle(int);
extern void matrix_rotate_xz_by_angle(int);
extern void matrix_rotate_x_axis(int);
extern void matrix_scale_columns_vector(int);

void anim_matrix_apply_channel_components(short a4, int a5, int a6, int a7)
{
    if ((0x1 & (short)a4) != 0) {
        matrix_translate_by_vector(a5);
    }
    if ((0x8 & (short)a4) != 0) {
        matrix_rotate_xy_by_angle(((((CanonRender_RenderContext *)(a6))->saved_registers_1)));
    }
    if ((0x4 & (short)a4) != 0) {
        matrix_rotate_xz_by_angle(((((CanonRender_RenderContext *)(a6))->saved_registers_0)));
    }
    if ((0x2 & (short)a4) != 0) {
        matrix_rotate_x_axis(((((CanonRender_RenderContext *)(a6))->size)));
    }
    if (((short)a4 & 0x10) != 0) {
        matrix_scale_columns_vector(a7);
        return;
    }
}

typedef struct {
    char before_category[3];
    signed char category, variant;
    char before_flags;
    unsigned short flags;
    char before_matrix[32];
    char matrix[64];
    char *matrix_override;
    float translation[3];
    int rotation[3];
    float scale[3];
} Channel;
typedef struct {
    char reserved;
    signed char first_selector, second_selector, third_selector;
    int counts[8];
    Channel parts[2][30];
    Channel first[2][5];
    Channel second[2][5];
    Channel third[2][5];
} AttachmentTable;
typedef struct {
    char before_translation[40];
    float translation[3];
    int rotation[3];
    float scale[3];
    char before_matrix[24];
    char matrix[64];
    char *matrix_override;
    char before_flags[4];
    unsigned short flags;
    char before_count[18];
    int channel_count;
    Channel *channels[20];
    int uses_model;
    char *models[20];
    char before_attachments[732];
    AttachmentTable attachment_table;
    float world_translation[3];
    char before_bank[6];
    signed char bank;
    char before_attached[16];
    signed char attached;
    char before_attachment_translation[188];
    float attachment_translation[3];
    char before_attachment_rotation[100];
    int attachment_rotation[3];
    char endpad[212];
} Object;
typedef struct {
    float translation[3];
    int rotation[3];
    float scale[3];
    char matrix[64];
    short flags;
} ModelChannel;
extern StageControl stage_control;
#define stage_control ((Object *)&stage_control) /* this unit's view */
extern GamePlayer player_table[];
#define player_table ((Object *)player_table) /* this unit's view */
extern signed char debug_camera_selected;
#define VIEW debug_camera_selected
extern char anim_view_matrices[];
#define VIEW_MATRICES anim_view_matrices

void anim_channel_compose_with_model_base(Object *object, Channel *channel)
{
    int view = VIEW;
    float translation[3];
    if (channel->flags & 319) {
        if (channel->matrix_override)
            matrix_load_scalar_bank(channel->matrix_override);
        else if (object->uses_model)
            matrix_load_scalar_bank(object->models[0] + 36);
        else
            matrix_load_scalar_bank(object->matrix);
        if (channel->flags & 32) {
            matrix_transform_point_xyz((char *)&channel->translation, translation);
            matrix_load_extension_identity();
            anim_matrix_apply_channel_components((short)channel->flags & -2,
                                                 (int)&channel->translation,
                                                 (int)&channel->rotation, (int)&channel->scale);
            matrix_store_current(&channel->matrix[0]);
            matrix_load_scalar_bank(VIEW_MATRICES + view * 760);
            matrix_set_bank_translation(translation);
            matrix_multiply_current(channel->matrix);
        } else {
            anim_matrix_apply_channel_components((short)channel->flags, (int)channel->translation,
                                                 (int)channel->rotation, (int)channel->scale);
        }
        matrix_store_current(channel->matrix);
    }
}

void anim_channel_compose_with_inline_base(Object *object, Channel *channel)
{
    float translation[3];
    struct {
        int view;
    } viewport;
    Object *saved;
    saved = object;
    viewport.view = VIEW;
    if (channel->flags & 319) {
        void (*load_matrix)(char *) = matrix_load_scalar_bank;
        char *base;
        if (channel->matrix_override)
            base = channel->matrix_override;
        else
            base = (*(Object **)&saved)->matrix;
        load_matrix(base);
        if (channel->flags & 32) {
            matrix_transform_point_xyz((char *)&channel->translation, translation);
            matrix_load_extension_identity();
            anim_matrix_apply_channel_components((short)channel->flags & -2,
                                                 (int)&channel->translation,
                                                 (int)&channel->rotation, (int)&channel->scale);
            matrix_store_current(&channel->matrix[0]);
            load_matrix(VIEW_MATRICES + viewport.view * 760);
            matrix_set_bank_translation(translation);
            matrix_multiply_current(channel->matrix);
        } else {
            anim_matrix_apply_channel_components((short)channel->flags, (int)channel->translation,
                                                 (int)channel->rotation, (int)channel->scale);
        }
        matrix_store_current(channel->matrix);
    }
}

void anim_object_compose_model_channels(void *ptr)
{
    Object *object = ptr;
    int view;
    register int count;
    register int i;
    register ModelChannel *channel;
    int off;
    void (*store)(char *), (*load)(char *);
    (void)&view;
    store = matrix_store_current;
    load = matrix_load_scalar_bank;
    view = VIEW;
    matrix_select_stack(1);
    if (object->flags & 319) {
        matrix_load_extension_identity();
        if (object->flags & 32) {
            anim_matrix_apply_channel_components((short)object->flags & -2,
                                                 (int)object->translation, (int)object->rotation,
                                                 (int)object->scale);
            store(object->matrix);
            load(VIEW_MATRICES + view * 760);
            matrix_set_bank_translation(object->translation);
            matrix_multiply_current(object->matrix);
        } else {
            while (0U)
                (void)object->flags;
            if (object->matrix_override)
                load(object->matrix_override);
            anim_matrix_apply_channel_components((short)object->flags, (int)object->translation,
                                                 (int)object->rotation, (int)object->scale);
        }
        store(object->matrix);
    }
    if (object->uses_model) {
        channel = (ModelChannel *)object->models[0];
        load(object->matrix);
        anim_matrix_apply_channel_components(channel->flags, (int)(channel), (int)channel->rotation,
                                             (int)channel->scale);
        store(channel->matrix);
    }
    count = object->channel_count;
    if (count > 0)
        anim_channel_compose_with_model_base(object, (Channel *)(object->channels[0]));
    for (i = 1; i < object->uses_model; i++) {
        ModelChannel *channel = (ModelChannel *)object->models[i];
        load(object->channels[0]->matrix);
        anim_matrix_apply_channel_components(channel->flags, (int)(channel), (int)channel->rotation,
                                             (int)channel->scale);
        store(channel->matrix);
    }
    for (i = 1, off = 4; i < count; i++, off += 4) {
        anim_channel_compose_with_model_base(object, *(Channel **)((char *)object->channels + off));
        if (0U)
            off = i;
    }
    if (0U) {
        store(object->matrix);
        load(object->matrix);
    }
}

void anim_object_compose_inline_channels(void *ptr)
{
    Object *object = ptr;
    int view = VIEW;
    register int count;
    register int i;
    int off;
    (void)&view;
    matrix_select_stack(1);
    if (object->flags & 319) {
        matrix_load_extension_identity();
        if (object->flags & 32) {
            anim_matrix_apply_channel_components((short)object->flags & -2,
                                                 (int)object->translation, (int)object->rotation,
                                                 (int)object->scale);
            matrix_store_current(object->matrix);
            matrix_load_scalar_bank(
                (char *)((unsigned int)VIEW_MATRICES + (unsigned int)view * 760U));
            matrix_set_bank_translation(object->translation);
            matrix_multiply_current(object->matrix);
        } else {
            while (0U)
                (void)object->flags;
            if (object->matrix_override)
                matrix_load_scalar_bank(object->matrix_override);
            anim_matrix_apply_channel_components((short)object->flags, (int)object->translation,
                                                 (int)object->rotation, (int)object->scale);
        }
        matrix_store_current(object->matrix);
    }
    count = object->channel_count;
    for (i = 0, off = 0; i < count; i++, off += 4) {
        anim_channel_compose_with_inline_base(object,
                                              *(Channel **)((char *)object->channels + off));
        if (0U)
            off = i;
    }
}

void anim_list_compose_model_channels(int list)
{
    MotionObject *p;
    for (p = object_list_heads[list]; p; p = p->next)
        anim_object_compose_model_channels((char *)p);
}

void anim_compose_all_player_channels(void)
{
    int i;
    for (i = 0; i < 4; ++i)
        anim_compose_player_attachments(i);
}

void anim_list_compose_inline_channels(int list)
{
    MotionObject *p;
    for (p = object_list_heads[list]; p; p = p->next)
        anim_object_compose_inline_channels((char *)p);
}

void anim_list_compose_moving_models(int list)
{
    MotionObject *object = object_list_heads[list];
    while (object) {
        if (object->motion[0] == 0.0f) {
            if (object->motion[1] == 0.0f) {
                if (object->motion[2] == 0.0f) {
                    object = object->next;
                    continue;
                }
            }
        }
        anim_object_compose_model_channels((char *)object);
        object = object->next;
    }
    return;
}

void anim_list_compose_moving_inline(int list)
{
    MotionObject *object = object_list_heads[list];
    while (object) {
        if (object->motion[0] == 0.0f) {
            if (object->motion[1] == 0.0f) {
                if (object->motion[2] == 0.0f) {
                    object = object->next;
                    continue;
                }
            }
        }
        anim_object_compose_inline_channels((char *)object);
        object = object->next;
    }
    return;
}

void anim_compose_scene_root_channels(void)
{
    register Object *object = stage_control;
    int count, i;
    register int off;
    matrix_select_stack(1);
    if (object->flags & 319) {
        matrix_load_extension_identity();
        if (object->matrix_override)
            matrix_load_scalar_bank(object->matrix_override);
        anim_matrix_apply_channel_components((short)object->flags, (int)object->translation,
                                             (int)object->rotation, (int)object->scale);
        matrix_store_current(object->matrix);
    }
    count = object->channel_count;
    for (i = 0, off = 0; i < count; off = off + 4, i++) {
        anim_channel_compose_with_model_base(object, *(Channel **)((char *)object->channels + off));
        if (0U)
            off = i;
    }
}

void anim_compose_player_attachments(int player)
{
    Object *object;
    ModelChannel *channel;
    AttachmentTable *channels;
    char *node;
    Channel *part;
    int count, model_count;
    Vec3 inverse;
    int bank, i;
    int off;
    void (*store)(char *), (*load)(char *);
    (void)&count;
    store = matrix_store_current;
    load = matrix_load_scalar_bank;
    object = &player_table[player];
    matrix_select_stack(1);
    if (object->flags & 319) {
        if (object->attached && object->matrix_override) {
            load(object->matrix_override);
            inverse.x = 1.0f / matrix_column_x_length(object->matrix_override);
            inverse.y = 1.0f / matrix_column_y_length(object->matrix_override);
            inverse.z = 1.0f / matrix_column_z_length(object->matrix_override);
            matrix_scale_columns_vector((int)&inverse);
            if (object->flags & 16)
                matrix_scale_columns_vector((int)object->scale);
            else
                matrix_scale_columns_vector((int)object->scale);
            matrix_translate_by_vector((int)object->attachment_translation);
            matrix_rotate_xy_by_angle(object->attachment_rotation[2]);
            matrix_rotate_xz_by_angle(object->attachment_rotation[1]);
            matrix_rotate_x_axis(object->attachment_rotation[0]);
        } else {
            while (0U)
                (void)object->flags;
            matrix_load_extension_identity();
            if (object->matrix_override)
                load(object->matrix_override);
            anim_matrix_apply_channel_components((short)object->flags, (int)object->translation,
                                                 (int)object->rotation, (int)object->scale);
        }
        store(object->matrix);
    }
    matrix_translate_by_vector((int)object->world_translation);
    if (object->uses_model) {
        channel = (ModelChannel *)object->models[0];
        load(object->matrix);
        anim_matrix_apply_channel_components(channel->flags, (int)(channel), (int)channel->rotation,
                                             (int)channel->scale);
        store(channel->matrix);
    }
    anim_channel_compose_with_model_base(object, (Channel *)(object->channels[0]));
    for (i = 1; i < object->uses_model; i++) {
        channel = (ModelChannel *)object->models[i];
        load(object->channels[0]->matrix);
        anim_matrix_apply_channel_components(channel->flags, (int)(channel), (int)channel->rotation,
                                             (int)channel->scale);
        store(channel->matrix);
    }
    model_count = object->channel_count;
    for (i = 1, off = 4; i < model_count; i++, off += 4) {
        anim_channel_compose_with_model_base(object, *(Channel **)((char *)object->channels + off));
        if (0U)
            object->channel_count = off;
    }
    channels = &object->attachment_table;
    bank = object->bank;
    anim_channel_compose_with_model_base(object, &channels->first[bank][channels->first_selector]);
    anim_channel_compose_with_model_base(object,
                                         &channels->second[bank][channels->second_selector]);
    anim_channel_compose_with_model_base(object, &channels->third[bank][channels->third_selector]);
    count = channels->counts[bank];
    for (i = 0, node = (char *)channels->parts[bank]; i < count; i++, node += sizeof(Channel)) {
        part = (Channel *)node;
        if (part->category == 2) {
            if (part->variant != channels->first_selector)
                continue;
        } else if (part->category == 3) {
            if (part->variant != channels->second_selector)
                continue;
        } else if (part->category == 4) {
            if (part->variant != channels->third_selector)
                continue;
        }
        anim_channel_compose_with_model_base(object, part);
    }
    if (0U) {
        ((Channel *)node)->rotation[0] = sizeof(Channel);
        ((Channel *)node)->rotation[0] = sizeof(Channel);
        ((Channel *)node)->rotation[0] = sizeof(Channel);
    }
    if (0U) {
        store(object->matrix);
        load(object->matrix);
    }
}
