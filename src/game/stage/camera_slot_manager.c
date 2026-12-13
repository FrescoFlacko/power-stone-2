/* @unit 0c051c48-0c05282c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage_camera.h"
extern const char debug_camera_eye0_label[];
extern const char debug_camera_eye1_label[];
extern const char debug_camera_tar0_label[];
extern const char debug_camera_tar1_label[];
extern const char debug_camera_angle_x0_label[];
extern const char debug_camera_angle_x1_label[];
extern const char debug_camera_angle_y0_label[];
extern const char debug_camera_angle_y1_label[];
extern const char debug_camera_angle_z0_label[];
extern const char debug_camera_angle_z1_label[];
extern const char debug_camera_dist0_label[];
extern const char debug_camera_dist1_label[];
extern const char debug_camera_pos0_label[];
extern const char debug_camera_pos1_label[];
extern const char debug_camera_angle_label[];
extern const char debug_camera_flags_format[];
extern const char debug_camera_flags2_format[];
extern const char debug_camera_vec_format[];
extern const char debug_camera_hex_format[];
extern const char debug_camera_int_format[];
extern const char debug_camera_stop_format[];
#define SB(p, o) (*(signed char *)((char *)(p) + (o)))
#define B(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))

extern void debug_text_set_char_size(int, int);
extern void debug_text_set_cursor(int, int);
extern int debug_text_printf(const char *, ...);
extern void *memset(void *, int, unsigned int);

typedef struct {
    unsigned char index;
    char pad1;
    signed char flags[8];
    signed char flags2[4];
    char pad14[4];
    signed char cue;
    char pad19;
    int timer;
    char pad24[56 - 24];
    char view_matrix[64];
    char world_matrix[64];
    unsigned char priority;
    char pad185[188 - 185];
    Vec3 angles[3];
    char pad224[236 - 224];
    Vec3 targets[3];
    char pad272[384 - 272];
    int roll;
    char pad388[396 - 388];
    float near_plane, far_plane;
    char pad404[412 - 404];
    int row0[3];
    char pad424[436 - 424];
    int row1[3];
    char pad448[484 - 448];
    int row2[3];
    char pad496[516 - 496];
    float shake;
    int shake_amplitude;
    int shake_speed;
    int shake_left;
    int shake_length;
    int shake_kind;
    int shake_param;
    int shake_angle;
    char pad548[576 - 548];
    Vec3 *eye, *target;
    char pad584[748 - 584];
    int state;
    char pad752[760 - 752];
} DebugCamera;

enum {
    CAM_COUNT = 1,
    CAM_MODE,
    CAM_STEP,
    CAM_B6,
    CAM_B7,
    CAM_B8,
    CAM_B9
};


typedef struct {
    int kind;
    int amplitude;
    int speed;
    int length;
    int param;
} CameraShake;

extern DebugCamera camera_slots[];
extern unsigned char debug_camera_overlay_on[];
extern signed char debug_camera_selected;
extern signed char render_split_view_index;
extern CameraRequest *camera_request_presets[];
extern CameraShake *camera_default_shakes;
extern void camera_aux_mode_enter_noop(DebugCamera *);
extern void camera_aux_mode_tick_noop(DebugCamera *);
extern float vector3_point_distance(Vec3 *, Vec3 *);
extern int math_atan2_angle16(float, float);
extern float math_cos_angle16(int);
extern void matrix_select_stack(int);
extern void matrix_load_extension_identity(void);
extern void matrix_rotate_toward_point(Vec3 *, Vec3 *, int);
extern void matrix_store_current(void *);
extern float matrix_invert_lu_in_place(void *);
void camera_shake_update(DebugCamera *, Vec3 *, Vec3 *);
extern void camera_mode_advance_step(DebugCamera *);
extern void camera_mode_update_dispatch(DebugCamera *);
extern void camera_script_select_start(DebugCamera *);
extern void camera_script_mode_tick(DebugCamera *);

#define LOG_VEC(row, v)              \
    debug_text_set_cursor(col, row); \
    debug_text_printf(debug_camera_vec_format, (short)(v).x, (short)(v).y, (short)(v).z)
#define LOG_INT(row, n)              \
    debug_text_set_cursor(col, row); \
    debug_text_printf(debug_camera_hex_format, n)

void debug_camera_overlay_print(void)
{
    int i, col;
    DebugCamera *cam;
    if (!debug_camera_overlay_on[0])
        return;
    debug_text_set_char_size(8, 8);
    debug_text_set_cursor(5, 15);
    debug_text_printf(debug_camera_eye0_label);
    debug_text_set_cursor(5, 16);
    debug_text_printf(debug_camera_eye1_label);
    debug_text_set_cursor(5, 18);
    debug_text_printf(debug_camera_tar0_label);
    debug_text_set_cursor(5, 19);
    debug_text_printf(debug_camera_tar1_label);
    debug_text_set_cursor(5, 21);
    debug_text_printf(debug_camera_angle_x0_label);
    debug_text_set_cursor(5, 22);
    debug_text_printf(debug_camera_angle_x1_label);
    debug_text_set_cursor(5, 24);
    debug_text_printf(debug_camera_angle_y0_label);
    debug_text_set_cursor(5, 25);
    debug_text_printf(debug_camera_angle_y1_label);
    debug_text_set_cursor(5, 27);
    debug_text_printf(debug_camera_angle_z0_label);
    debug_text_set_cursor(5, 28);
    debug_text_printf(debug_camera_angle_z1_label);
    debug_text_set_cursor(5, 30);
    debug_text_printf(debug_camera_dist0_label);
    debug_text_set_cursor(5, 31);
    debug_text_printf(debug_camera_dist1_label);
    debug_text_set_cursor(5, 33);
    debug_text_printf(debug_camera_pos0_label);
    debug_text_set_cursor(5, 34);
    debug_text_printf(debug_camera_pos1_label);
    debug_text_set_cursor(5, 38);
    debug_text_printf(debug_camera_angle_label);
    for (i = 0; i < 1; i++) {
        cam = &camera_slots[i];
        col = 15 + i * 20;
        debug_text_set_cursor(col, 13);
        debug_text_printf(debug_camera_flags_format, cam->flags[2], cam->flags[3], cam->flags[4],
                          cam->flags[5], cam->flags[6], cam->flags[7]);
        debug_text_set_cursor(col, 14);
        debug_text_printf(debug_camera_flags2_format, cam->flags2[0], cam->flags2[1],
                          cam->flags2[2], cam->flags2[3]);
        LOG_VEC(15, cam->angles[0]);
        LOG_VEC(16, cam->angles[1]);
        LOG_VEC(17, cam->angles[2]);
        LOG_VEC(18, cam->targets[0]);
        LOG_VEC(19, cam->targets[1]);
        LOG_VEC(20, cam->targets[2]);
        LOG_INT(21, cam->row0[0]);
        LOG_INT(22, cam->row1[0]);
        LOG_INT(23, cam->row2[0]);
        LOG_INT(24, cam->row0[1]);
        LOG_INT(25, cam->row1[1]);
        LOG_INT(26, cam->row2[1]);
        LOG_INT(27, cam->row0[2]);
        LOG_INT(28, cam->row1[2]);
        LOG_INT(29, cam->row2[2]);
        debug_text_set_cursor(col, 30);
        debug_text_printf(debug_camera_int_format, (short)cam->near_plane);
        debug_text_set_cursor(col, 31);
        debug_text_printf(debug_camera_int_format, (short)cam->far_plane);
        LOG_VEC(33, *cam->eye);
        LOG_VEC(34, *cam->target);
        debug_text_set_cursor(col, 36);
        debug_text_printf(debug_camera_stop_format, cam->timer);
        LOG_INT(38, cam->state);
    }
}

void debug_camera_slots_init(void)
{
    int index;
    for (index = 0; index < 4; index++) {
        char *camera;
        memset(&camera_slots[index], 0, sizeof(DebugCamera));
        camera = (char *)&camera_slots[index];
        B(camera, 0) = index;
        F(camera, 36) = 640.0f;
        F(camera, 40) = 640.0f;
        F(camera, 44) = 480.0f;
        F(camera, 48) = 320.0f;
        F(camera, 52) = 240.0f;
    }
    debug_camera_selected = 0;
}

void camera_mode_enter_then_tick(DebugCamera *p)
{
    switch (p->flags[CAM_STEP]) {
    case 0:
        camera_mode_advance_step(p);
    }
    camera_mode_update_dispatch(p);
}

void camera_follow_enter_then_tick(DebugCamera *p)
{
    switch (p->flags[CAM_STEP]) {
    case 0:
        camera_script_select_start(p);
    }
    camera_script_mode_tick(p);
}

void camera_aux_mode_enter_then_tick(DebugCamera *cam)
{
    switch (cam->flags[CAM_STEP]) {
    case 0:
        camera_aux_mode_enter_noop(cam);
    }
    camera_aux_mode_tick_noop(cam);
}

int camera_slot_set_mode(int index, int priority, int mode, char b6, char b7, char b8, char b9,
                         Vec3 *eye, Vec3 *target)
{
    DebugCamera *cam = &camera_slots[index];
    if ((priority & 0xff00) == 0 && (unsigned char)priority < cam->priority)
        return 0;
    cam->priority = priority;
    cam->flags[CAM_MODE] = mode;
    cam->flags[CAM_STEP] = 0;
    cam->flags[CAM_B6] = b6;
    cam->flags[CAM_B7] = b7;
    cam->flags[CAM_B8] = b8;
    cam->flags[CAM_B9] = b9;
    if (eye)
        cam->eye = eye;
    if (target)
        cam->target = target;
    cam->timer = 0;
    return 1;
}

void camera_all_slots_set_mode(int priority, int mode, char b6, char b7, char b8, char b9,
                               Vec3 *eye, Vec3 *target)
{
    int i;
    for (i = 0; i < 4; i++)
        camera_slot_set_mode(i, priority, mode, b6, b7, b8, b9, eye, target);
}

int camera_slot_apply_request(int index, CameraRequest *req)
{
    DebugCamera *cam = &camera_slots[index];
    if ((req->priority & 0xff00) == 0) {
        if ((unsigned char)req->priority < cam->priority)
            return 0;
    }
    cam->priority = req->priority;
    cam->flags[CAM_MODE] = req->mode;
    cam->flags[CAM_STEP] = 0;
    cam->flags[CAM_B6] = req->b6;
    cam->flags[CAM_B7] = req->b7;
    cam->flags[CAM_B8] = req->b8;
    cam->flags[CAM_B9] = req->b9;
    if (req->eye)
        cam->eye = req->eye;
    if (req->target)
        cam->target = req->target;
    cam->timer = 0;
    return 1;
}

void camera_all_slots_apply_request(CameraRequest *req)
{
    int i;
    for (i = 0; i < 4; i++)
        camera_slot_apply_request(i, req);
}

int camera_apply_request(DebugCamera *cam, CameraRequest *req)
{
    if ((req->priority & 0xff00) == 0) {
        if ((unsigned char)req->priority < cam->priority)
            return 0;
    }
    cam->priority = req->priority;
    cam->flags[CAM_MODE] = req->mode;
    cam->flags[CAM_STEP] = 0;
    cam->flags[CAM_B6] = req->b6;
    cam->flags[CAM_B7] = req->b7;
    cam->flags[CAM_B8] = req->b8;
    cam->flags[CAM_B9] = req->b9;
    if (req->eye)
        cam->eye = req->eye;
    if (req->target)
        cam->target = req->target;
    cam->timer = 0;
    return 1;
}

void camera_cue_dispatch_noop(DebugCamera *cam)
{
    if (cam->cue & 0xff00) {
        switch ((unsigned char)cam->cue) {
        case 0:
        case 1:
        case 2:
            break;
        }
    }
}

void camera_pre_update_noop(void)
{
}

void camera_post_update_noop(void)
{
}

void camera_slot_set_timer(int index, int timer)
{
    camera_slots[index].timer = timer;
}

void object_step_increment(DebugCamera *cam)
{
    cam->flags[CAM_COUNT]++;
}

void camera_mode_dispatch_and_distance(DebugCamera *cam)
{
    switch (cam->flags[CAM_MODE]) {
    case 0:
        camera_mode_enter_then_tick(cam);
        break;
    case 1:
        camera_follow_enter_then_tick(cam);
        break;
    case 2:
        camera_aux_mode_enter_then_tick(cam);
        break;
    }
    cam->far_plane = vector3_point_distance(&cam->angles[1], &cam->targets[1]);
}

void camera_slot_tick(DebugCamera *cam)
{
    switch (cam->flags[CAM_COUNT]) {
    case 0:
        object_step_increment(cam);
    }
    if (cam->timer != -1) {
        if (cam->timer)
            cam->timer--;
        else {
            camera_mode_dispatch_and_distance(cam);
            camera_cue_dispatch_noop(cam);
        }
    }
}

void camera_build_view_matrices(DebugCamera *cam)
{
    Vec3 eye;
    Vec3 target;
    eye = cam->angles[1];
    target = cam->targets[1];
    camera_shake_update(cam, &eye, &target);
    cam->state = math_atan2_angle16(eye.x - target.x, eye.z - target.z);
    matrix_select_stack(2);
    matrix_load_extension_identity();
    matrix_rotate_toward_point(&eye, &target, cam->roll);
    matrix_store_current(cam->world_matrix);
    matrix_store_current(cam->view_matrix);
    matrix_invert_lu_in_place(cam->world_matrix);
    matrix_select_stack(1);
}

void camera_slots_update_all(void)
{
    int i;
    if (render_split_view_index) {
        for (i = 0; i < 2; i++) {
            camera_slot_tick(&camera_slots[i]);
            camera_build_view_matrices(&camera_slots[i]);
        }
    } else {
        camera_slot_tick(&camera_slots[0]);
        camera_build_view_matrices(&camera_slots[0]);
        camera_slots[1] = camera_slots[0];
    }
    camera_slots[2] = camera_slots[0];
    camera_slots[3] = camera_slots[1];
    camera_slots[0].index = 0;
    camera_slots[1].index = 1;
    camera_slots[2].index = 2;
    camera_slots[3].index = 3;
}

void camera_slot_start_shake(int index, int kind, int amplitude, int speed, int length, int param)
{
    DebugCamera *cam = &camera_slots[index];
    cam->shake_amplitude = amplitude;
    cam->shake_speed = speed;
    if (length != -1 && 360 / speed > length)
        cam->shake_speed = length;
    cam->shake_left = length;
    cam->shake_length = length;
    cam->shake_kind = kind;
    cam->shake_param = param;
    cam->shake_angle = 0;
}

void camera_all_slots_start_shake(int kind, int amplitude, int speed, int length, int param)
{
    int i;
    for (i = 0; i < 4; i++)
        camera_slot_start_shake(i, kind, amplitude, speed, length, param);
}

void camera_slot_apply_shake(int index, CameraShake *shake)
{
    DebugCamera *cam = &camera_slots[index];
    cam->shake_amplitude = shake->amplitude;
    cam->shake_speed = shake->speed;
    cam->shake_left = shake->length;
    cam->shake_length = shake->length;
    cam->shake_kind = shake->kind;
    cam->shake_param = shake->param;
    cam->shake_angle = 0;
}

void camera_all_slots_apply_shake(CameraShake *shake)
{
    int i;
    for (i = 0; i < 4; i++)
        camera_slot_apply_shake(i, shake);
}

void camera_shake_update(DebugCamera *cam, Vec3 *a, Vec3 *b)
{
    int amplitude;
    if (cam->shake_length != -1 && cam->shake_left != 0)
        cam->shake_left--;
    if (cam->shake_left == 0) {
        cam->shake = 0.0f;
        cam->shake_amplitude = 0;
        cam->shake_length = -1;
        cam->shake_kind = 99;
    }
    switch (cam->shake_kind) {
    case 0:
        amplitude = cam->shake_amplitude * cam->shake_left / cam->shake_length;
        cam->shake_speed += 0x8000 / cam->shake_length;
        if (cam->shake_speed > 0x8000)
            cam->shake_speed = 0x8000;
        cam->shake_angle += cam->shake_speed;
        cam->shake_angle &= 0xffff;
        cam->shake = (float)amplitude * math_cos_angle16(cam->shake_angle);
        break;
    case 1:
        amplitude = cam->shake_amplitude * cam->shake_left / cam->shake_length;
        if (cam->shake_speed > 0x8000)
            cam->shake_speed = 0x8000;
        cam->shake_angle += cam->shake_speed;
        cam->shake_angle &= 0xffff;
        cam->shake = (float)amplitude * math_cos_angle16(cam->shake_angle);
        break;
    case 2:
        cam->shake_speed += 0x8000 / cam->shake_length;
        if (cam->shake_speed > 0x8000)
            cam->shake_speed = 0x8000;
        cam->shake_angle += cam->shake_speed;
        cam->shake_angle &= 0xffff;
        cam->shake = (float)cam->shake_amplitude * math_cos_angle16(cam->shake_angle);
        break;
    case 3:
        if (cam->shake_speed > 0x8000)
            cam->shake_speed = 0x8000;
        cam->shake_angle += cam->shake_speed;
        cam->shake_angle &= 0xffff;
        cam->shake = (float)cam->shake_amplitude * math_cos_angle16(cam->shake_angle);
        break;
    case 99:
    default:
        cam->shake = 0.0f;
        cam->shake_amplitude = 0;
        cam->shake_length = -1;
        cam->shake_kind = 99;
        break;
    }
    a->y += cam->shake;
    b->y += cam->shake;
}

void camera_all_slots_reset_defaults(void)
{
    int i;
    CameraRequest **request = camera_request_presets;
    CameraShake **shake = &camera_default_shakes;
    for (i = 0; i < 4; i++) {
        camera_slot_apply_request(i, *request);
        camera_slot_apply_shake(i, *shake);
    }
}
