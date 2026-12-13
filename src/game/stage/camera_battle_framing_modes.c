/* @unit 0c05283e-0c053ccc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_stage.h"
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
typedef struct {
    char pad0[16];
    unsigned short held;
    char pad18[80 - 18];
} Pad;
extern Pad player_pad_inputs[];
extern Vec3 camera_default_mode_offset_200, camera_default_mode_offset_248;
extern char camera_default_mode_min_offset[], camera_default_mode_max_offset[],
    camera_framing_limits_request[], camera_offset_limits_request[];
extern Vec3 camera_frustum_ray_left[], camera_frustum_ray_right[], camera_frustum_ray_top[],
    camera_frustum_ray_bottom[];
extern int camera_frustum_bound_limits[][3][2];
extern void stage_camera_heading_follow_tick(char *);
extern void stage_camera_mode_preset_pan_tick(char *);
extern void stage_camera_preset_pan_tick(char *);
extern void stage_camera_player_showcase_tick(char *);
extern void stage_camera_two_phase_preset_tick(char *);
extern void camera_aim_bounds_dispatch(char *);
extern void stage_camera_actor_reference_tick(char *);
extern void stage_camera_stage_entry_dispatch(char *);
extern void camera_slot_set_timer(int, int);
extern void matrix_extract_origin_thunk(char *, Vec3 *);
extern void matrix_push_and_load(int);
extern void matrix_load_extension_identity(void);
extern void matrix_rotate_xz_by_angle(int);
extern void matrix_rotate_x_axis(int);
extern void matrix_store_current(float *);
extern float matrix_invert_lu_in_place(float *);
extern void matrix_load_scalar_bank(float *);
extern void matrix_transform_point_xyz(Vec3 *, Vec3 *);
extern void vector3_normalize_in_place(Vec3 *);
extern void matrix_pop_and_reload(int);
typedef struct {
    unsigned int words[32];
} StateBlock;
typedef struct {
    char pad[10];
    signed char phase;
    char pad11[13];
    int timer;
    char pad28[0x248 - 28];
    StateBlock block;
} State;
typedef struct {
    int first, second;
} Pair;
typedef struct {
    char pad[0x19c];
    unsigned int alternate, primary;
    char pad1a4[0x1fc - 0x1a4];
    Pair limits;
    char pad204[0x228 - 0x204];
    Vec3 offset;
    char pad234[0x240 - 0x234];
    int extra;
    char tail[0x2f8 - 0x244];
} StateSlot;
extern const StateBlock camera_default_script[1], camera_debug_adjust_script[1];
extern char camera_script_limits_request[];
extern StateSlot camera_slots[4];
extern void camera_script_install(State *, StateBlock *);
extern void camera_script_update_dispatch(State *);
extern void camera_all_slots_apply_request(void *);

typedef struct {
    Vec3 center;
    int base_angle;
    int half_range;
} CamLimit;
typedef struct {
    char pad0[2];
    signed char kind;
    char pad3[40 - 3];
    Vec3 position;
    char pad52[196 - 52];
    char *node196;
    char pad200[212 - 200];
    char *node212;
    char pad216[360 - 216];
    float ground_y;
    char pad16c[0x3714 - 0x16c];
    signed char active;
    char pad3715[0x375d - 0x3715];
    signed char out_flag;
    char pad375e[0x3938 - 0x375e];
} Player;
typedef struct {
    char pad0[0xbc];
    Vec3 vecs[2];
    char pad_d4[0x1a0 - 0xd4];
    int yaw;
} Camera;

extern GameState game_state;
extern int camera_stage_limit_index[][3];
extern CamLimit camera_stage_yaw_limits[];
extern Player player_table[4];
extern StageControl stage_control;
extern int math_atan2_angle16(float, float);
extern float vector3_point_distance(Vec3 *, Vec3 *);

typedef struct {
    int target_pitch, target_yaw;
    char pad420[436 - 420];
    int pitch, yaw;
} Ang;
typedef struct {
    char pad0[380];
    struct {
        int f380, f384;
    } vel;
    char pad388[412 - 388];
    Ang ang;
    char pad444[508 - 444];
    int frames;
    int frames2;
} CamObj;
typedef struct {
    char pad0[24];
    int timer;
    char pad28[188 - 28];
    Vec3 veye[2];
    char pad212[236 - 212];
    Vec3 vlook[2];
    char pad260[508 - 260];
    int frames;
    int frames2;
    char pad516[552 - 516];
    Vec3 offset;
    char pad564[576 - 564];
    Vec3 *target;
} CamF;
void camera_player_marker_framing_tick(CamF *cam);
void camera_default_mode_idle();
void camera_step_yaw_pitch_angles(CamObj *cam);
void camera_default_mode_dispatch(char *obj);
void camera_debug_adjust_dispatch(char *obj);
void camera_script_dispatch_phase(State *state);
void camera_battle_framing_dispatch(char *obj);
void camera_target_focus_framing_tick(CamF *cam);
void camera_solve_frustum_bounds(char *obj, int count, Vec3 *input);
void camera_battle_framing_tick(CamF *cam);
void camera_script_begin_timed_phase(State *state);
void camera_debug_adjust_idle();
void camera_battle_framing_idle();
void camera_debug_adjust_tick(char *obj);
void camera_debug_adjust_begin(char *obj);
void camera_default_mode_begin(char *obj);
void object_substate_advance(signed char *p);
int camera_player_above_floor(int player_idx);
float camera_max_player_focus_dist(Camera *cam);
void camera_clamp_stage_yaw(Camera *cam);

void camera_mode_update_dispatch(char *obj)
{
    switch (B(obj, 6)) {
    case 2:
        stage_camera_heading_follow_tick(obj);
        break;
    case 3:
        stage_camera_mode_preset_pan_tick(obj);
        break;
    case 8:
        stage_camera_preset_pan_tick(obj);
        break;
    case 11:
        stage_camera_player_showcase_tick(obj);
        break;
    case 36:
        stage_camera_two_phase_preset_tick(obj);
        break;
    case 28:
        camera_debug_adjust_dispatch(obj);
        break;
    case 17:
        camera_script_dispatch_phase((State *)obj);
        break;
    case 29:
        camera_battle_framing_dispatch(obj);
        break;
    case 31:
        camera_target_focus_framing_tick((CamF *)obj);
        break;
    case 32:
        camera_aim_bounds_dispatch(obj);
        break;
    case 37:
        camera_player_marker_framing_tick((CamF *)obj);
        break;
    case 34:
        stage_camera_actor_reference_tick(obj);
        break;
    case 35:
        stage_camera_stage_entry_dispatch(obj);
        break;
    case 0:
        camera_default_mode_dispatch(obj);
        break;
    default:
        camera_default_mode_dispatch(obj);
        break;
    }
}

void object_substate_advance(signed char *p)
{
    p[10]++;
}

void camera_default_mode_begin(char *obj)
{
    B(obj, 10)++;
    *(Vec3 *)(obj + 200) = camera_default_mode_offset_200;
    *(Vec3 *)(obj + 248) = camera_default_mode_offset_248;
    I(obj, 384) = 0;
    P(obj, 576) = camera_default_mode_min_offset;
    P(obj, 580) = camera_default_mode_max_offset;
    camera_slot_set_timer(B(obj, 0), -1);
}

void camera_default_mode_idle()
{
}

void camera_default_mode_dispatch(char *obj)
{
    switch (B(obj, 10)) {
    case 0:
        object_substate_advance((signed char *)obj);
    case 1:
        camera_default_mode_begin(obj);
        return;
    default:
        camera_default_mode_idle(obj);
        return;
    }
}

void camera_debug_adjust_begin(char *obj)
{
    B(obj, 10)++;
    ((State *)obj)->block = camera_debug_adjust_script[0];
    camera_script_install((State *)obj, &((State *)obj)->block);
}

void camera_debug_adjust_tick(char *obj)
{
    typedef struct {
        char pad[4];
        Vec3 pos;
        Vec3 scale;
        int pitch;
        int yaw;
        char reserved[8];
        Vec3 offset[2];
    } CameraAdjust;
    CameraAdjust *cam = (CameraAdjust *)(*((char **)(((char *)obj) + 712)));
    float step;
    if (player_pad_inputs[0].held & 0x200) {
        if (player_pad_inputs[0].held & 0x800)
            cam->yaw += 256;
        else if (player_pad_inputs[0].held & 0x400)
            cam->yaw -= 256;
        if (player_pad_inputs[0].held & 0x2000)
            cam->pitch += 256;
        else if (player_pad_inputs[0].held & 0x1000)
            cam->pitch -= 256;
    }
    step = 10.0f;
    if (player_pad_inputs[0].held & 0x100) {
        if (player_pad_inputs[0].held & 0x2000)
            cam->scale.z = cam->scale.z + step;
        else if (player_pad_inputs[0].held & 0x1000)
            cam->scale.z = cam->scale.z - step;
    }
    if (player_pad_inputs[0].held & 0x80) {
        if (player_pad_inputs[0].held & 0x2000)
            cam->offset[1].x += step;
        else if (player_pad_inputs[0].held & 0x1000)
            cam->offset[1].x -= step;
    }
    if (player_pad_inputs[0].held & 0x40) {
        if (player_pad_inputs[0].held & 0x800)
            cam->offset[0].z -= step;
        else if (player_pad_inputs[0].held & 0x400)
            cam->offset[0].z += step;
        if (player_pad_inputs[0].held & 0x2000)
            cam->offset[1].y -= step;
        else if (player_pad_inputs[0].held & 0x1000)
            cam->offset[1].y += step;
    }
    step = 100.0f;
    if (player_pad_inputs[1].held & 0x100) {
        if (player_pad_inputs[1].held & 0x2000)
            cam->scale.z = cam->scale.z + step;
        else if (player_pad_inputs[1].held & 0x1000)
            cam->scale.z = cam->scale.z - step;
    }
    if (player_pad_inputs[1].held & 0x80) {
        if (player_pad_inputs[1].held & 0x2000)
            cam->offset[1].x += step;
        else if (player_pad_inputs[1].held & 0x1000)
            cam->offset[1].x -= step;
    }
    if (player_pad_inputs[1].held & 0x40) {
        if (player_pad_inputs[1].held & 0x800)
            cam->offset[0].z -= step;
        else if (player_pad_inputs[1].held & 0x400)
            cam->offset[0].z += step;
        if (player_pad_inputs[1].held & 0x2000)
            cam->offset[1].y -= step;
        else if (player_pad_inputs[1].held & 0x1000)
            cam->offset[1].y += step;
    }
    camera_script_update_dispatch((State *)obj);
}

void camera_debug_adjust_idle()
{
}

void camera_debug_adjust_dispatch(char *obj)
{
    switch (B(obj, 10)) {
    case 0:
        camera_debug_adjust_begin(obj);
    case 1:
        camera_debug_adjust_tick(obj);
        return;
    default:
        camera_debug_adjust_idle(obj);
        return;
    }
}

void camera_script_install_default(State *state)
{
    state->phase++;
    state->block = camera_default_script[0];
    camera_script_install(state, &state->block);
}

void camera_script_tick_thunk(State *state)
{
    camera_script_update_dispatch(state);
}

void camera_script_idle_callback()
{
}

void camera_script_dispatch_phase(State *state)
{
    switch (state->phase) {
    case 0:
        camera_script_install_default(state);
    case 1:
        camera_script_tick_thunk(state);
        return;
    default:
        /* Keep the argument used by the original callback dispatcher. */
        camera_script_idle_callback(state);
        return;
    }
}

void camera_slots_set_script_limits(unsigned int primary, unsigned int alternate, int limit)
{
    struct {
        unsigned int primary;
        int limit;
        unsigned int alternate;
    } args;
    StateSlot *slot, *end;
    unsigned int stride;
    (void)&args;
    args.primary = primary;
    args.alternate = alternate;
    args.limit = limit;
    camera_all_slots_apply_request(camera_script_limits_request);
    slot = camera_slots;
    stride = sizeof(*slot);
    end = camera_slots + 4;
    do {
        Pair *pair;
        slot->primary = args.primary;
        slot->alternate = args.alternate;
        pair = &slot->limits;
        slot = (StateSlot *)((char *)slot + stride);
        pair->first = pair->second = args.limit;
    } while (slot < end);
}

void camera_script_begin_timed_phase(State *state)
{
    state->phase++;
    state->timer = 1000;
}

void geom_ray_intersect_xz(Vec3 *out, Vec3 *p, Vec3 *d, Vec3 *q, Vec3 *e)
{
    float t = (d->x * (q->z - p->z) + d->z * (p->x - q->x)) / (e->x * d->z - d->x * e->z);
    out->x = q->x + t * e->x;
    out->z = t * e->z + q->z;
}

void geom_ray_intersect_yz(Vec3 *out, Vec3 *p, Vec3 *d, Vec3 *q, Vec3 *e)
{
    float t = (d->z * (q->y - p->y) + d->y * (p->z - q->z)) / (e->z * d->y - d->z * e->y);
    out->z = q->z + t * e->z;
    out->y = t * e->y + q->y;
}

void camera_solve_frustum_bounds(char *obj, int count, Vec3 *input)
{
    Vec3 ray1;
    Vec3 ray2;
    Vec3 candidates[100];
    Vec3 points[10];
    Vec3 vertical;
    Vec3 horizontal[1];
    Vec3 eye;
    float original_matrix[16];
    union {
        float f[16];
        unsigned int u[16];
        char b[64];
    } inverse_matrix;
    float depths[10];
    float best;
    int i;
    int j;
    int n;
    int k;
    int near_index;
    matrix_push_and_load(0);
    matrix_load_extension_identity();
    matrix_rotate_xz_by_angle(((CamObj *)obj)->ang.yaw);
    matrix_rotate_x_axis((-((CamObj *)obj)->ang.pitch) + 65536);
    matrix_store_current(original_matrix);
    matrix_store_current((float *)(&inverse_matrix));
    matrix_invert_lu_in_place((float *)(&inverse_matrix.u));
    matrix_load_extension_identity();
    matrix_load_scalar_bank(inverse_matrix.f);
    for (i = 0; i < count; ++i) {
        Vec3 *pt = &points[i];
        matrix_transform_point_xyz(&input[i], pt);
    }
    ray1 = camera_frustum_ray_left[0];
    {
        Vec3 *r = &ray1;
        vector3_normalize_in_place(r);
    }
    ray2 = camera_frustum_ray_right[0];
    vector3_normalize_in_place(&ray2);
    n = 0;
    for (i = 0; i < count; ++i) {
        for (j = 0; j < count; ++j) {
            if (i == j)
                candidates[n] = points[i];
            else
                geom_ray_intersect_xz(&candidates[n], &points[i], &ray1, &points[j], &ray2);
            ++n;
        }
    }
    k = 0;
    best = candidates[k].z;
    for (i = 1; i < (count * count); ++i) {
        if (candidates[i].z > best) {
            k = i;
            best = candidates[i].z;
        }
    }
    horizontal[0] = candidates[k];
    ray1 = camera_frustum_ray_top[0];
    vector3_normalize_in_place(&ray1);
    ray2 = camera_frustum_ray_bottom[0];
    vector3_normalize_in_place(&ray2);
    n = 0;
    for (i = 0; i < count; ++i) {
        for (j = 0; j < count; ++j) {
            if (i == j)
                candidates[n] = points[i];
            else
                geom_ray_intersect_yz(&candidates[n], &points[i], &ray1, &points[j], &ray2);
            ++n;
        }
    }
    {
        float b1;
        k = 0;
        b1 = candidates[k].z;
        best = b1;
    }
    for (i = 1; i < (count * count); ++i) {
        if (candidates[i].z > best) {
            k = i;
            best = candidates[i].z;
        }
    }
    vertical = candidates[k];
    matrix_load_extension_identity();
    {
        float *ob = original_matrix;
        matrix_load_scalar_bank(ob);
    }
    horizontal[0].y = vertical.y;
    if (horizontal[0].z < vertical.z)
        horizontal[0].z = vertical.z;
    for (i = 0; i < count; ++i)
        depths[i] = horizontal[0].z - points[i].z;
    best = depths[0];
    near_index = 0;
    for (i = 0; i < count; ++i) {
        if (best > depths[i]) {
            near_index = i;
            best = depths[i];
        }
    }
    if (game_state.flag != 0)
        best = (float)camera_frustum_bound_limits[game_state.stage][game_state.position_set][1];
    else
        best = (float)camera_frustum_bound_limits[game_state.stage][game_state.position_set][0];
    if (best > depths[near_index])
        horizontal[0].z += best - depths[near_index];
    eye = horizontal[0];
    eye.z -= 100.0f;
    matrix_transform_point_xyz(&horizontal[0], &((CamF *)obj)->veye[0]);
    matrix_transform_point_xyz(&eye, &((CamF *)obj)->vlook[0]);
    matrix_pop_and_reload(1);
}

void camera_clamp_stage_yaw(Camera *cam)
{
    int idx;
    Vec3 avg, delta;
    int i, count;
    int ang, diff;
    short w;

    if ((idx = camera_stage_limit_index[game_state.stage][game_state.position_set]) != -1) {

        count = 0;
        avg.x = 0.0f;
        avg.z = 0.0f;
        for (i = 0; i < 4; i++) {
            if (player_table[i].active) {
                avg.x += player_table[i].position.x;
                avg.z += player_table[i].position.z;
                count++;
            }
        }
        avg.x /= (float)count;
        avg.z /= (float)count;

        delta.x = avg.x - camera_stage_yaw_limits[idx].center.x;
        delta.z = avg.z - camera_stage_yaw_limits[idx].center.z;
        if (delta.z == 0.0f)
            delta.z = 0.000001f;

        ang = math_atan2_angle16(delta.x, delta.z) & 0xffff;
        diff = (unsigned short)(ang - camera_stage_yaw_limits[idx].base_angle);

        if (diff >= camera_stage_yaw_limits[idx].half_range &&
            diff <= (unsigned short)(0x8000 - camera_stage_yaw_limits[idx].half_range)) {
            cam->yaw = (unsigned short)(camera_stage_yaw_limits[idx].base_angle +
                                        camera_stage_yaw_limits[idx].half_range);
        } else if (diff <= (unsigned short)(-(i = camera_stage_yaw_limits[idx].half_range)) &&
                   diff >= (unsigned short)(0x8000 + i)) {
            cam->yaw = (unsigned short)(camera_stage_yaw_limits[idx].base_angle -
                                        camera_stage_yaw_limits[idx].half_range);
        } else if (diff >
                       (unsigned short)(0x8000 - (w = camera_stage_yaw_limits[idx].half_range)) &&
                   diff < (unsigned short)(0x8000 + w)) {
            cam->yaw = (camera_stage_yaw_limits[idx].base_angle - ang) +
                       camera_stage_yaw_limits[idx].base_angle + 0x8000;
        } else {
            cam->yaw = ang;
        }
    }
}

int camera_player_above_floor(int player_idx)
{
    float limit, alt;
    if (player_table[player_idx].active && !player_table[player_idx].out_flag) {
        if (player_table[player_idx].ground_y <= -40000.0f) {
            if (player_table[player_idx].position.y < stage_control.camera_b - 400.0f)
                return 0;
            return 1;
        } else {
            limit = stage_control.camera_b - 400.0f;
            alt = stage_control.camera_a + 200.0f;
            if (limit > alt)
                limit = alt;
            if (player_table[player_idx].position.y < limit)
                return 0;
            return 1;
        }
    }
    return 0;
}

float camera_max_player_focus_dist(Camera *cam)
{
    int i;
    float max_dist = 0.0f;
    float d;
    for (i = 0; i < 4; i++) {
        if (camera_player_above_floor(i)) {
            d = vector3_point_distance(&player_table[i].position, &cam->vecs[1]);
            if (d > max_dist)
                max_dist = d;
        }
    }
    return max_dist;
}

void camera_step_yaw_pitch_angles(CamObj *cam)
{
    int target;
    int step;
    float distance;
    int bias;
    int turn = 65536;
    {
        Ang *a = &cam->ang;
        target = a->target_yaw;
        if ((target - a->yaw) > 0x8000)
            target -= turn;
    }
    if ((target - cam->ang.yaw) < (-0x8000))
        target += turn;
    step = (target - cam->ang.yaw) / (cam->frames + 1);
    if (cam->frames > 1) {
        if (step > 16)
            step = 16;
        else if (step < (-16))
            step = -16;
    }
    cam->ang.yaw += step;
    cam->ang.yaw &= 0xffff;
    target = cam->ang.target_pitch;
    if ((distance = camera_max_player_focus_dist((Camera *)cam)) > 2000.0f) {
        {
            int b = (int)((((distance - 2000.0f) / 10.0f) * 65536.0f) / 360.0f);
            bias = b;
        }
        if (bias > 546)
            bias = 546;
        target += bias;
    }
    if ((target - cam->ang.pitch) > 0x8000)
        target -= turn;
    if ((target - cam->ang.pitch) < (-0x8000))
        target += turn;
    step = (target - cam->ang.pitch) / (cam->frames + 1);
    if (cam->frames > 1) {
        if (step > 16)
            step = 16;
        else if (step < (-16))
            step = -16;
    }
    cam->ang.pitch += step;
    cam->ang.pitch &= 0xffff;
    goto L1;
L1 : {
    Pair *v = (Pair *)(&cam->vel);
    goto L2;
L2:
    v->first = (v->second = 0);
}
}

void camera_battle_framing_tick(CamF *cam)
{
    Vec3 bounds[10];
    Vec3 *look_target;
    Vec3 *look_current;
    int i;
    int n = 0;
    Player *pl;
    camera_clamp_stage_yaw((Camera *)cam);
    camera_step_yaw_pitch_angles((CamObj *)cam);
    for (i = 0; i < 4; i++) {
        if (!camera_player_above_floor(i))
            continue;
        pl = &player_table[i];
        if (pl->kind == 12) {
            matrix_extract_origin_thunk(pl->node196 + 40, &bounds[n]);
            bounds[n].y = 0.0f;
            n++;
            matrix_extract_origin_thunk(pl->node196 + 40, &bounds[n]);
            bounds[n].y += 350.0f;
            n++;
        } else if (pl->kind == 13) {
            matrix_extract_origin_thunk(pl->node212 + 40, &bounds[n]);
            bounds[n].y = 1800.0f;
            n++;
            matrix_extract_origin_thunk(pl->node196 + 40, &bounds[n]);
            bounds[n].y = 800.0f;
            n += 1;
        } else {
            bounds[n].x = pl->position.x;
            bounds[n].y = pl->position.y + (-50.0f);
            bounds[n].z = pl->position.z;
            n++;
            bounds[n].x = pl->position.x;
            bounds[n].y = pl->position.y + 200.0f;
            bounds[n].z = pl->position.z;
            n++;
        }
    }
    if (n == 0) {
        bounds[n].z = 0.0f;
        bounds[n].x = 0.0f;
        bounds[n].y = stage_control.camera_b;
        n++;
        bounds[n].z = 0.0f;
        bounds[n].x = 0.0f;
        bounds[n].y = stage_control.camera_b + 100.0f;
        n++;
    }
    camera_solve_frustum_bounds((char *)cam, n, bounds);
    cam->veye[1].x += (cam->veye[0].x - cam->veye[1].x) / ((float)(cam->frames + 1));
    cam->veye[1].y += (cam->veye[0].y - cam->veye[1].y) / ((float)(cam->frames + 1));
    cam->veye[1].z += (cam->veye[0].z - cam->veye[1].z) / ((float)(cam->frames + 1));
    look_target = cam->vlook;
    look_current = look_target + 1;
    (*look_current).x += ((*look_target).x - (*look_current).x) / ((float)(cam->frames2 + 1));
    look_target = cam->vlook;
    look_current = look_target + 1;
    (*look_current).y += ((*look_target).y - (*look_current).y) / ((float)(cam->frames2 + 1));
    look_current = (look_target = cam->vlook) + 1;
    (*look_current).z += ((*look_target).z - (*look_current).z) / ((float)(cam->frames2 + 1));
}

void camera_battle_framing_idle()
{
}

void camera_battle_framing_dispatch(char *obj)
{
    switch (B(obj, 10)) {
    case 0:
        camera_script_begin_timed_phase((State *)obj);
    case 1:
        camera_battle_framing_tick((CamF *)obj);
        return;
    default:
        camera_battle_framing_idle(obj);
        return;
    }
}

void camera_target_focus_framing_tick(CamF *cam)
{
    Vec3 points[10];
    int count;
    int i;
    count = 0;
    camera_step_yaw_pitch_angles((CamObj *)cam);
    points[0].x = cam->target->x + cam->offset.x;
    points[0].y = cam->target->y + cam->offset.y;
    points[0].z = cam->target->z + cam->offset.z;
    count++;
    for (i = 0; i < 4; i++) {
        if (camera_player_above_floor(i)) {
            points[count].x = player_table[i].position.x;
            points[count].y = player_table[i].position.y + (-50.0f);
            points[count].z = player_table[i].position.z;
            count++;
            points[count].x = player_table[i].position.x;
            points[count].y = player_table[i].position.y + 200.0f;
            points[count].z = player_table[i].position.z;
            count++;
        }
    }
    cam->timer = 1000;
    camera_solve_frustum_bounds((char *)cam, count, &points[0]);
    cam->veye[1].x += (cam->veye[0].x - cam->veye[1].x) / ((float)(cam->frames + 1));
    cam->veye[1].y += (cam->veye[0].y - cam->veye[1].y) / ((float)(cam->frames + 1));
    cam->veye[1].z += (cam->veye[0].z - cam->veye[1].z) / ((float)(cam->frames + 1));
    cam->vlook[1].x += (cam->vlook[0].x - cam->vlook[1].x) / ((float)(cam->frames2 + 1));
    cam->vlook[1].y += (cam->vlook[0].y - cam->vlook[1].y) / ((float)(cam->frames2 + 1));
    cam->vlook[1].z += (cam->vlook[0].z - cam->vlook[1].z) / ((float)(cam->frames2 + 1));
}
void camera_slots_set_framing_limits(unsigned int primary, unsigned int alternate, int limit,
                                     int extra)
{
    int i;
    camera_all_slots_apply_request(camera_framing_limits_request);
    for (i = 0; i < 4; i++) {
        Pair *pair;
        camera_slots[i].primary = primary;
        camera_slots[i].alternate = alternate;
        (pair = &camera_slots[i].limits)->first = pair->second = limit;
        camera_slots[i].extra = extra;
        camera_slots[i].offset.x = 0.0f;
        camera_slots[i].offset.y = 0.0f;
        camera_slots[i].offset.z = 0.0f;
    }
}
void camera_slots_set_offset_limits(unsigned int primary, unsigned int alternate, int limit,
                                    int extra, Vec3 *offset)
{
    int i;
    camera_all_slots_apply_request(camera_offset_limits_request);
    for (i = 0; i < 4; i++) {
        Pair *pair;
        camera_slots[i].primary = primary;
        camera_slots[i].alternate = alternate;
        pair = &camera_slots[i].limits;
        pair->first = pair->second = limit;
        camera_slots[i].extra = extra;
        camera_slots[i].offset = *offset;
    }
}

extern int camera_extra_framing_point_count;
extern Vec3 camera_extra_framing_points[];
extern float stage_floor_height;

void camera_player_marker_framing_tick(CamF *cam)
{
    Vec3 points[10];
    int count;
    int i;
    int j;
    count = 0;
    camera_step_yaw_pitch_angles((CamObj *)cam);
    for (i = 0; i < 4; i++) {
        if (camera_player_above_floor(i) && player_table[i].kind != 12 &&
            player_table[i].kind != 13) {
            points[count].x = player_table[i].position.x;
            points[count].y = player_table[i].position.y + (-50.0f);
            points[count].z = player_table[i].position.z;
            count++;
            points[count].x = player_table[i].position.x;
            points[count].y = player_table[i].position.y + 200.0f;
            points[count].z = player_table[i].position.z;
            count++;
        }
    }
    for (j = 0; j < camera_extra_framing_point_count; j++) {
        points[count++] = camera_extra_framing_points[j];
    }
    if (count == 0) {
        points[count].x = points[count].z = 0.0f;
        points[count].y = stage_floor_height;
        count++;
    }
    cam->timer = 1000;
    camera_solve_frustum_bounds((char *)cam, count, &points[0]);
    cam->veye[1].x += (cam->veye[0].x - cam->veye[1].x) / ((float)(cam->frames + 1));
    cam->veye[1].y += (cam->veye[0].y - cam->veye[1].y) / ((float)(cam->frames + 1));
    cam->veye[1].z += (cam->veye[0].z - cam->veye[1].z) / ((float)(cam->frames + 1));
    cam->vlook[1].x += (cam->vlook[0].x - cam->vlook[1].x) / ((float)(cam->frames2 + 1));
    cam->vlook[1].y += (cam->vlook[0].y - cam->vlook[1].y) / ((float)(cam->frames2 + 1));
    cam->vlook[1].z += (cam->vlook[0].z - cam->vlook[1].z) / ((float)(cam->frames2 + 1));
}
