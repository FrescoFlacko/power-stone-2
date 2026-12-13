/* @unit 0c02dc0c-0c02ec70 @fill 00:EE -extra=a=400 */
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
extern char render_group_bounds_part_order[];
extern char render_draw_category_order[];
extern int render_view_clip_mode;
int matrix_scale_columns_xyz(float, float, float);
void matrix_translate_to_point(float, float, float);
int matrix_load_extension_identity(void);
int model_draw_world_submit(int);
typedef struct {
    char pad[28];
    int *handle;
} DrawSub;
typedef struct {
    char pad[16];
    DrawSub sub;
} DrawRoot;
extern int effect_model_bank;
#define effect_model_bank ((DrawRoot *)effect_model_bank) /* this unit's view */
extern int render_scene_model_handle;
extern float render_height_model_scales[];

extern void matrix_load_scalar_bank(void *matrix);
extern float matrix_invert_lu_in_place(int mode);
extern void matrix_extract_translation_vec3(void *position, float *out);
extern void matrix_transform_point_xyz(const float *source, float *dest);
extern void matrix_translate_by_vector(float *translation);
extern float matrix_rotate_xz_by_angle(int angle);
extern void matrix_scale_columns_vector(float *scale);
typedef struct {
    char prefix[196];
    char *parts[19];
} Object;

typedef ObjectPosition Part;
typedef struct {
    char reserved[27];
    signed char mode;
} PlayerModel;
typedef struct {
    char before_position[40];
    Vec3 position;
    int pitch, heading;
    char before_matrix[40];
    char matrix[64];
    char before_parts[32];
    Part *parts[19];
    char before_floor[360 - 272];
    float floor_y;
    char before_height[380 - 364];
    float height;
    char before_players[0x38f8 - 384];
    PlayerModel *players[4];
} ModelGroup;
extern void render_set_cull_radius_scale(float);
#define PART_ORDER ((const int *)((unsigned int)render_group_bounds_part_order))

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
extern void material_palette_bank_offset_apply(void *, int);
extern void model_compute_env_map_uvs(void *);
extern void render_color_scale_set_both(float, float, float);
extern void render_light_dispatch_projected_scaled(void *, float);
extern void render_light_dispatch_projected(void *);
extern void matrix_select_stack(int);
extern void render_apply_masked_light_profile(int);
extern void model_skin_joint_vertices(void *, void *);
#define B(p, o) (*(s8 *)((u8 *)(p) + (o)))
#define H(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define L(p, o) (*(int *)((u8 *)(p) + (o)))
#define F(p, o) (*(float *)((u8 *)(p) + (o)))
#define P(p, o) (*(u8 **)((u8 *)(p) + (o)))

void render_cache_model_handle(void);
void render_draw_height_scaled_model(int a4, int a5);
void render_draw_part_bounds_model(char *p);
void render_draw_group_bounds_markers(ModelGroup *group);
void render_draw_object_entry(u8 *obj, u8 *entry);
void render_draw_category_objects(void);

void render_cache_model_handle(void)
{
    DrawSub *sub = &effect_model_bank->sub;
    render_scene_model_handle = *sub->handle;
}

void render_draw_height_scaled_model(int a4, int a5)
{
    register float scale = render_height_model_scales[a5];
    float distance = (*((float *)(a4 + 0x2C))) - (*((float *)(a4 + 0x168)));
    float amount;
    if (distance < 0.0f)
        distance = 0.0f;
    else if (distance > 6000.0f)
        distance = 6000.0f;
    amount = ((6000.0f - distance) / 6000.0f) * scale;
    matrix_load_extension_identity();
    matrix_translate_to_point(*((float *)(a4 + 0x28)), *((float *)(a4 + 0x168)),
                              *((float *)(a4 + 0x30)));
    matrix_scale_columns_xyz(amount, scale, amount);
    model_draw_world_submit(render_scene_model_handle);
}

void render_draw_part_bounds_model(char *p)
{
    Vec3 screen;
    Vec3 point;
    Vec3 target;
    Vec3 centre;
    Vec3 scale;
    int angle;
    float minx;
    float minz;
    float maxx;
    register float maxz;
    float x;
    register unsigned int i;
    minx = (minz = 1000000.0f);
    maxx = (maxz = -1000000.0f);
    target = *((Vec3 *)(p + 40));
    if (!((*((float *)(((char *)p) + 380))) > 0.0f))
        target.y = *((float *)(((char *)p) + 360));
    angle = *((int *)(((char *)p) + 56));
    matrix_load_scalar_bank(p + 100);
    matrix_invert_lu_in_place(0);
    for (i = 0;;) {
        matrix_extract_translation_vec3((*((char **)(((char *)((Object *)p)->parts) + i))) + 40,
                                        (float *)(&point));
        matrix_transform_point_xyz((float *)(&point), (float *)(&screen));
        x = screen.x;
        if (x > maxx)
            maxx = x;
        if (x < minx)
            minx = x;
        x = screen.z;
        if (x > maxz)
            maxz = x;
        if (minz > x)
            minz = x;
        if ((i += 4) >= 76)
            break;
    }
    centre.x = (minx + maxx) / 2.0f;
    centre.z = (minz + maxz) / 2.0f;
    centre.y = 0.0f;
    scale.x = (maxx - centre.x) * 1.3f;
    scale.z = (maxz - centre.z) * 1.3f;
    scale.y = 1.0f;
    if (15.0f > scale.x)
        scale.x = 15.0f;
    if (15.0f > scale.z)
        scale.z = 15.0f;
    scale.x = scale.x / 100.0f;
    scale.z = scale.z / 100.0f;
    matrix_load_extension_identity();
    matrix_translate_by_vector((float *)(&target));
    matrix_rotate_xz_by_angle(angle);
    matrix_scale_columns_vector((float *)(&scale));
    matrix_translate_by_vector((float *)(&centre));
    model_draw_world_submit(render_scene_model_handle);
}

void render_draw_group_bounds_markers(ModelGroup *group)
{
    Vec3 transformed;
    Vec3 point;
    Vec3 position;
    Vec3 scale;
    float min_x;
    float min_z;
    float max_x;
    float max_z;
    float value;
    float extent_x;
    float extent_z;
    unsigned int i;
    unsigned int j;
    const int *part;
    PlayerModel **players;
    PlayerModel **player;
    int (*fn_id)(void);
    players = group->players;
    min_x = (min_z = 1000000.0f);
    max_x = (max_z = -1000000.0f);
    position = group->position;
    if (!(group->height > 0.0f))
        position.y = group->floor_y;
    j = group->heading;
    {
        void *m = group->matrix;
        matrix_load_scalar_bank(m);
    }
    matrix_invert_lu_in_place(0);
    i = 0;
    do {
        matrix_extract_translation_vec3(&group->parts[PART_ORDER[i]]->position, (float *)(&point));
        matrix_transform_point_xyz((float *)(&point), (float *)(&transformed));
        if ((value = transformed.x) > max_x)
            max_x = value;
        if (min_x > value)
            min_x = value;
        value = transformed.z;
        if (value > max_z)
            max_z = value;
        if (min_z > value)
            min_z = value;
    } while (++i < 4);
    extent_x = -min_x;
    if (max_x > extent_x)
        extent_x = max_x;
    extent_z = -min_z;
    if (max_z > extent_z)
        extent_z = max_z;
    scale.x = extent_x * 1.3f;
    scale.z = extent_z * 1.3f;
    scale.y = 4.0f;
    if (15.0f > scale.x)
        scale.x = 15.0f;
    if (15.0f > scale.z)
        scale.z = 15.0f;
    scale.x /= 100.0f;
    scale.z /= 100.0f;
    fn_id = matrix_load_extension_identity;
    fn_id();
    matrix_translate_by_vector((float *)(&position));
    {
        unsigned int h = j;
        matrix_rotate_xz_by_angle(h);
    }
    matrix_scale_columns_vector((float *)(&scale));
    if (scale.x > scale.z)
        render_set_cull_radius_scale(scale.x);
    else
        render_set_cull_radius_scale(scale.z);
    model_draw_world_submit(render_scene_model_handle);
    fn_id();
    part = PART_ORDER;
    scale.x = 2.0f;
    scale.z = 2.0f;
    scale.y = 4.0f;
    j = 0;
    player = players;
    do {
        if ((*player)->mode < 2) {
            matrix_extract_translation_vec3(&group->parts[*part]->position, (float *)(&position));
            fn_id();
            matrix_translate_by_vector((float *)(&position));
            matrix_scale_columns_vector((float *)(&scale));
            render_set_cull_radius_scale(scale.x);
            model_draw_world_submit(render_scene_model_handle);
        }
        ++j;
        ++part;
        player = player + 1;
    } while (j < 4);
}
void render_draw_object_entry(u8 *obj, u8 *entry)
{
    u16 object_flags = *((u16 *)(((u8 *)obj) + 0xac));
    u16 flags = *((u16 *)(((u8 *)entry) + 6));
    if (!(((!(*((s8 *)(((u8 *)entry) + 0)))) || (!(*((u8 **)(((u8 *)entry) + 8))))) ||
          ((*((int *)(((u8 *)(*((u8 **)(((u8 *)entry) + 8)))) + 0))) < 0))) {
        matrix_load_scalar_bank(entry + 40);
        if (object_flags & 0x4000)
            material_palette_bank_offset_apply(*((u8 **)(((u8 *)entry) + 8)),
                                               (*((s8 *)(((u8 *)obj) + 1))) * 16);
        if (flags & 0x1000)
            render_set_cull_radius_scale(*((float *)(((u8 *)entry) + 36)));
        if ((flags & 0x800) || (object_flags & 0x800))
            model_compute_env_map_uvs(*((u8 **)(((u8 *)entry) + 8)));
        if (flags & 0x200)
            render_color_scale_set_both(*((float *)(((u8 *)entry) + 24)),
                                        *((float *)(((u8 *)entry) + 28)),
                                        *((float *)(((u8 *)entry) + 32)));
        if (flags & 0x400)
            render_light_dispatch_projected_scaled(*((u8 **)(((u8 *)entry) + 8)),
                                                   *((float *)(((u8 *)entry) + 20)));
        else if (object_flags & 0x400)
            render_light_dispatch_projected_scaled(*((u8 **)(((u8 *)entry) + 8)),
                                                   *((float *)(((u8 *)obj) + 0xb0)));
        else
            render_light_dispatch_projected(*((u8 **)(((u8 *)entry) + 8)));
    }
}

typedef struct {
    s8 active, light, kind, scale_choice;
    u16 flags;
    char gap[6];
    float x, y, z;
    int entry_count;
    u8 *entries[1];
} DrawState;
typedef struct DrawObject DrawObject;
struct DrawObject {
    char prefix[12];
    DrawObject *next;
    char middle[152];
    DrawState draw;
};
extern DrawObject *object_list_heads[];

struct DrawEntry {
    char pad[12];
    int extra;
};
extern struct {
    char pad[104];
    unsigned render_flags;
} game_state;
void render_draw_category_objects(void)
{
    const int *categories = (const int *)((unsigned int)render_draw_category_order);
    register const int *category;
    register DrawObject *object;
    int i = 0;
    int j;
    matrix_select_stack(1);
    for (; categories[i] != -1; i++) {
        for (object = object_list_heads[categories[i]]; object != 0; object = object->next) {
            DrawState *draw = &object->draw;
            if (draw->active) {
                u8 **entry;
                render_apply_masked_light_profile(draw->light);
                if ((draw->flags & 0x200) != 0)
                    render_color_scale_set_both(draw->x, draw->y, draw->z);
                entry = draw->entries;
                for (j = 0; j < draw->entry_count; ++entry, ++j) {
                    register u8 *e = *entry;
                    if (((struct DrawEntry *)e)->extra)
                        if (render_view_clip_mode != 3)
                            model_skin_joint_vertices(object, e);
                    render_draw_object_entry((u8 *)object, e);
                }
                if (draw->kind) {
                    switch (draw->kind) {
                    case 1:
                        render_draw_height_scaled_model((int)object, draw->scale_choice);
                        break;
                    case 2:
                        if (!(game_state.render_flags & 1))
                            render_draw_height_scaled_model((int)object, draw->scale_choice);
                        break;
                    case 3:
                        if ((game_state.render_flags & 1) == 1)
                            render_draw_height_scaled_model((int)object, draw->scale_choice);
                        break;
                    }
                }
            }
        }
    }
}

typedef struct {
    char pad0[3];
    s8 kind;
    s8 choice;
    char pad5;
    u16 flags;
    u8 *model;
    int extra;
    char rest[144 - 16];
} BankEntry;
typedef struct {
    s8 sel[4];
    int count[2];
    int nsel1[2];
    int nsel2[2];
    int nsel3[2];
    BankEntry entries[2][30];
    BankEntry choices1[2][5];
    BankEntry choices2[2][5];
    BankEntry choices3[2][5];
} EntryBank;
typedef struct {
    s8 id, light, kind;
    char before_draw[0xa8 - 3];
    DrawState draw;
    char before_bank[0x444 - 0xa8 - sizeof(DrawState)];
    EntryBank bank;
    char before_visible[0x3714 - 0x444 - sizeof(EntryBank)];
    s8 visible;
    char before_which[5];
    s8 which;
    char rest[14648 - 0x371b];
} Player;

extern DrawObject stage_control;
extern int render_camera_index;
extern int render_world_pass_profile_ids[];
typedef struct {
    int w, h;
    float x0, y0, x1, y1;
} View;
extern View render_split_views[];
typedef struct {
    char pad0[56];
    char matrix[132];
    float a[4][3];
    float b[4][3];
    char rest[760 - 284];
} Camera;
extern Camera camera_slots[];
extern ScreenRenderState screen_render_state;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern s8 scene_state_pause_a, scene_state_pause_b, debug_pause_active, game_settings,
    render_split_view_index, debug_camera_selected;

extern void render_update_joint_constraints(void *);
extern void deform_update_player(void *);
extern void model_skin_pose_vertices(void *, void *);
extern void render_light_compose_saved_matrix(void);
extern void render_light_set_direction(float, float, float);
extern void render_projection_set_fov_y_rh(int, float, float, float);
extern void perf_profile_begin_sample(int);
extern void perf_profile_end_sample(void);
extern void actor_draw_target_line(void *);
extern void render_set_user_clip_mode(int, int);
extern void render_apply_user_clipping(int, int, int, int, int);
extern void render_refresh_background_geometry(int, int, int);
extern void render_set_material_control_bits16(int);
extern void world_sprite_flush_queue(void);
extern void screen_fade_draw(void);
void render_draw_list_eight_objects(void)
{
    register DrawObject *object = object_list_heads[8];
    matrix_select_stack(1);
    for (; object != 0; object = object->next) {
        DrawState *draw = &object->draw;
        if (draw->active) {
            u8 **entry;
            int j;
            render_apply_masked_light_profile(draw->light);
            if ((draw->flags & 0x200) != 0)
                render_color_scale_set_both(draw->x, draw->y, draw->z);
            entry = draw->entries;
            for (j = 0; j < object->draw.entry_count; ++entry, ++j) {
                register u8 *e = *entry;
                if (((struct DrawEntry *)e)->extra)
                    if (render_view_clip_mode != 3)
                        model_skin_joint_vertices(object, e);
                render_draw_object_entry((u8 *)object, e);
            }
        }
    }
}
void render_draw_list_seven_objects(void)
{
    register DrawObject *object = object_list_heads[7];
    matrix_select_stack(1);
    for (; object != 0; object = object->next) {
        DrawState *draw = &object->draw;
        if (draw->active) {
            u8 **entry;
            int j;
            render_apply_masked_light_profile(draw->light);
            if ((draw->flags & 0x200) != 0)
                render_color_scale_set_both(draw->x, draw->y, draw->z);
            entry = draw->entries;
            for (j = 0; j < object->draw.entry_count; ++entry, ++j) {
                register u8 *e = *entry;
                if (((struct DrawEntry *)e)->extra)
                    if (render_view_clip_mode != 3)
                        model_skin_joint_vertices(object, e);
                render_draw_object_entry((u8 *)object, e);
            }
        }
    }
}
void render_restore_entry_lighting(DrawState *draw, BankEntry *entry)
{
    if (entry->flags & 0x200) {
        if (draw->flags & 0x200)
            render_color_scale_set_both(draw->x, draw->y, draw->z);
        else
            render_apply_masked_light_profile(draw->light);
    }
}

void render_draw_player_character(register Player *obj)
{
    DrawState *draw = &obj->draw;
    EntryBank *bank;
    register BankEntry *entry;
    int i, j, count, which;
    if (!draw->active)
        return;
    matrix_select_stack(1);
    render_apply_masked_light_profile(draw->light);
    if (obj->kind == 12)
        render_draw_group_bounds_markers((ModelGroup *)obj);
    else if (obj->kind != 13)
        render_draw_part_bounds_model((char *)obj);
    if (draw->flags & 0x200)
        render_color_scale_set_both(draw->x, draw->y, draw->z);
    if (render_view_clip_mode != 3) {
        render_update_joint_constraints(obj);
        deform_update_player(obj);
    }
    count = draw->entry_count;
    for (i = 0; i < count; i++) {
        entry = (BankEntry *)draw->entries[i];
        if (entry->extra)
            if (render_view_clip_mode != 3)
                model_skin_pose_vertices(obj, entry);
        material_palette_bank_offset_apply(entry->model, obj->light * 16);
        render_draw_object_entry((u8 *)obj, (u8 *)entry);
        if (obj->kind == 12 || obj->kind == 13)
            render_restore_entry_lighting(draw, entry);
    }
    bank = &obj->bank;
    which = obj->which;
    count = bank->count[which];
    for (j = 0; j < count; j++) {
        entry = &bank->entries[which][j];
        if (entry->kind == 2) {
            if (entry->choice != bank->sel[1])
                continue;
        } else if (entry->kind == 3) {
            if (entry->choice != bank->sel[2])
                continue;
        } else if (entry->kind == 4) {
            if (entry->choice != bank->sel[3])
                continue;
        }
        if (entry->extra)
            if (render_view_clip_mode != 3)
                model_skin_pose_vertices(obj, entry);
        material_palette_bank_offset_apply(entry->model, obj->light * 16);
        render_draw_object_entry((u8 *)obj, (u8 *)entry);
        if (obj->kind == 12 || obj->kind == 13)
            render_restore_entry_lighting(draw, entry);
    }
    if (bank->nsel1[which] > 0) {
        if (bank->sel[1] >= bank->nsel1[which])
            bank->sel[1] = bank->nsel1[which] - 1;
        entry = &bank->choices1[which][bank->sel[1]];
        if (entry->extra)
            if (render_view_clip_mode != 3)
                model_skin_pose_vertices(obj, entry);
        material_palette_bank_offset_apply(entry->model, obj->light * 16);
        render_draw_object_entry((u8 *)obj, (u8 *)entry);
        if (obj->kind == 12 || obj->kind == 13)
            render_restore_entry_lighting(draw, entry);
    }
    if (bank->nsel2[which] > 0) {
        if (bank->sel[2] >= bank->nsel2[which])
            bank->sel[2] = bank->nsel2[which] - 1;
        entry = &bank->choices2[which][bank->sel[2]];
        if (entry->extra)
            if (render_view_clip_mode != 3)
                model_skin_pose_vertices(obj, entry);
        material_palette_bank_offset_apply(entry->model, obj->light * 16);
        render_draw_object_entry((u8 *)obj, (u8 *)entry);
    }
    if (bank->nsel3[which] > 0) {
        if (bank->sel[3] >= bank->nsel3[which])
            bank->sel[3] = bank->nsel3[which] - 1;
        entry = &bank->choices3[which][bank->sel[3]];
        if (entry->extra)
            if (render_view_clip_mode != 3)
                model_skin_pose_vertices(obj, entry);
        material_palette_bank_offset_apply(entry->model, obj->light * 16);
        render_draw_object_entry((u8 *)obj, (u8 *)entry);
    }
}
void render_draw_stage_object(void)
{
    DrawState *draw = &stage_control.draw;
    int i, count;
    u8 **entry;
    if (!draw->active)
        return;
    matrix_select_stack(1);
    render_apply_masked_light_profile(draw->light);
    if (draw->flags & 0x200)
        render_color_scale_set_both(draw->x, draw->y, draw->z);
    count = draw->entry_count;
    for (i = 0; i < count; i++) {
        u8 *e = draw->entries[i];
        if (((struct DrawEntry *)e)->extra)
            if (render_view_clip_mode != 3)
                model_skin_joint_vertices(&stage_control, e);
        render_draw_object_entry((u8 *)&stage_control, e);
    }
}
void render_setup_camera_lighting(void)
{
    Camera *camera;
    matrix_select_stack(2);
    render_light_compose_saved_matrix();
    matrix_select_stack(1);
    camera = &camera_slots[render_camera_index];
    render_light_set_direction(camera->b[1][0] - camera->a[1][0], camera->b[1][1] - camera->a[1][1],
                               camera->b[1][2] - camera->a[1][2]);
}
void render_reset_default_projection(void)
{
    matrix_select_stack(3);
    matrix_load_extension_identity();
    render_projection_set_fov_y_rh(7464, 1.3333334f, 0.3f, 12000.0f);
    matrix_select_stack(1);
}

void render_draw_world_viewport_pass(void)
{
    Player *player;
    char i;
    render_setup_camera_lighting();
    player = player_table;
    for (i = 0; i < 4; i++) {
        perf_profile_begin_sample(render_world_pass_profile_ids[i]);
        if (player->visible && player->draw.active)
            render_draw_player_character(player);
        actor_draw_target_line(player);
        player++;
        perf_profile_end_sample();
    }
    perf_profile_begin_sample(5);
    render_draw_category_objects();
    perf_profile_end_sample();
}
void render_setup_split_projection(float x, float y)
{
    matrix_select_stack(3);
    matrix_load_extension_identity();
    matrix_translate_to_point(x / 320.0f, y / 240.0f, 0.0f);
    render_projection_set_fov_y_rh(7464, 1.3333334f, 0.3f, 12000.0f);
    matrix_select_stack(2);
    matrix_load_scalar_bank(camera_slots[render_camera_index].matrix);
}

void render_execute_frame_pass(void)
{
    ScreenRenderState *state = &screen_render_state;
    View *view;
    s8 split;
    if (!state->enabled)
        state->active = 0;
    else {
        state->active = 1;
        if (state->busy)
            return;
        if (state->flash) {
            if (!scene_state_pause_a && !scene_state_pause_b && !debug_pause_active)
                state->timer--;
            switch (state->flash) {
            case 1:
                render_refresh_background_geometry(0xffc0c0c0, 0xffc0c0c0, 0xffc0c0c0);
                break;
            case 2:
                render_refresh_background_geometry(0xffff0000, 0xffff0000, 0xffff0000);
                break;
            }
            if (state->timer <= 0) {
                state->timer = 0;
                state->flash = 0;
            }
        } else {
            render_refresh_background_geometry(state->color[0], state->color[1], state->color[2]);
            if (game_settings == 2)
                render_draw_world_viewport_pass();
            else {
                if (!(split = render_split_view_index)) {
                    view = &render_split_views[split];
                    render_apply_user_clipping(0, 0, view->w, view->h, 15);
                    render_camera_index = debug_camera_selected;
                    render_view_clip_mode = 0;
                    matrix_select_stack(2);
                    matrix_load_scalar_bank(camera_slots[render_camera_index].matrix);
                    render_set_material_control_bits16(render_view_clip_mode);
                    render_draw_world_viewport_pass();
                } else {
                    render_view_clip_mode = 0;
                    render_set_user_clip_mode(15, 0);
                    view = &render_split_views[render_split_view_index];
                    render_apply_user_clipping(0, 0, view->w, view->h, 15);
                    render_view_clip_mode = 2;
                    render_camera_index = debug_camera_selected;
                    render_setup_split_projection(view->x0, view->y0);
                    render_set_material_control_bits16(render_view_clip_mode);
                    render_draw_world_viewport_pass();
                    render_set_user_clip_mode(15, render_view_clip_mode);
                    render_apply_user_clipping(0, 0, view->w, view->h, 15);
                    render_view_clip_mode = 3;
                    render_camera_index++;
                    render_camera_index &= 3;
                    render_setup_split_projection(view->x1, view->y1);
                    render_set_material_control_bits16(render_view_clip_mode);
                    render_draw_world_viewport_pass();
                    render_set_user_clip_mode(15, render_view_clip_mode);
                    render_apply_user_clipping(0, 0, view->w, view->h, 15);
                    render_view_clip_mode = 0;
                    render_camera_index = debug_camera_selected;
                    render_set_material_control_bits16(0);
                }
            }
            render_reset_default_projection();
            render_draw_list_eight_objects();
            render_draw_list_seven_objects();
            world_sprite_flush_queue();
        }
        render_color_scale_set_both(1.0f, 1.0f, 1.0f);
        screen_fade_draw();
        if (game_settings != 2)
            render_set_user_clip_mode(15, render_view_clip_mode);
        render_split_view_index = 0;
    }
}
