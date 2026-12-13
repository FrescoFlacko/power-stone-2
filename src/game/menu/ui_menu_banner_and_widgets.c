/* @unit 0c1171f0-0c11846a @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_text.h"
typedef Rgba Color;
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    void *data;
    int w12, w16;
    float alpha, red, green, blue;
    char pad24[72];
    Vec3 position;
    Vec3 rotation;
    Vec3 scale, velocity;
} Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    struct {
        Model *p[16];
    } grp;
};

extern int common_model_bank, menu_screen_id;
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);

void ui_object_apply_perspective_scale(Obj *e)
{
    float q, scale;
    q = e->position.z + 5.0f;
    q = 640.0f / q;
    scale = 1.0f / q;
    e->position.x = e->position.x / q;
    e->position.y = e->position.y / q;
    e->position.z = -e->position.z - 5.0f;
    e->scale.x = scale;
    e->scale.y = scale;
    e->scale.z = scale;
}

void ui_slide_banner_update(Obj *e)
{
    int i;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->grp.p[0], 2, 13, common_model_bank);
        model_bank_bind_single_part(e->grp.p[1], menu_screen_id + 1, 11, common_model_bank);
        for (i = 0; i < 2; i++) {
            Model *m = e->grp.p[i];
            m->position.y += 300.0f;
            m->velocity.y = -18.75f;
        }
    case 1:
        for (i = 0; i < 2; i++) {
            Model *m = e->grp.p[i];
            m->position.y += m->velocity.y;
        }
        if (++e->timer >= 16) {
            e->phase++;
            e->timer = 0;
        }
        break;
    case 2:
        break;
    case 10:
        e->phase++;
        for (i = 0; i < 2; i++) {
            Model *m = e->grp.p[i];
            m->velocity.y = 18.75f;
        }
    case 11:
        for (i = 0; i < 2; i++) {
            Model *m = e->grp.p[i];
            m->position.y += m->velocity.y;
        }
        if (++e->timer >= 16) {
            object_destroy_and_unlink(e);
        }
        break;
    case 99:
        e->phase = 10;
        break;
    }
}

void *ui_slide_banner_spawn(void)
{
    Obj *e;
    if ((e = object_create_with_initializer(8, 1, 2)) != 0) {
        e->id = -1;
        e->head.callback = ui_slide_banner_update;
        return e;
    }
    return 0;
}

typedef struct {
    void *data;
    char pad4[56];
} TexEntry;
typedef struct {
    char pad0[28];
    TexEntry *set;
} TexBank;
typedef struct {
    char pad0[16];
    TexBank bank[1];
} TexRes;
typedef TextBoxMessage TextLine;
typedef Vec2 Pos2;
typedef char *va_list;
#define va_start(ap, param)                                                            \
    (void)((ap) = (int)((char *)&(param) + sizeof(param)) % 4u                         \
                      ? (char *)&(param) + sizeof(param) + (4u - (sizeof(param) % 4u)) \
                      : (char *)&(param) + sizeof(param))

extern void *memcpy(void *, const void *, unsigned int);
extern int vsprintf(char *, const char *, va_list);
extern void stage_fill_pairs_until_done(void *, float *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void interp_float4_linear(Color *, Color *, Color *, int, int, int);
extern void text_bank_reset_current(void);
extern void text_bank_print_line_delayed(int, int, int, int, int, int, const char *, ...);
extern void text_banks_pause(void);
extern void text_banks_hide(void);
extern void text_banks_show(void);
extern void text_banks_resume(void);
extern void text_bank_request_skip(void);
extern int mode_menu_find_pad_pressed(int);
extern int menu_input_any_bank0_or_repeat(int);
extern void adxt_stop_active_stream(int);
extern void audio_play_player_sound(int, int);
extern Vec3 zero_vector;
extern Ang3 menu_zero_rotation;
#define menu_zero_rotation (*(Vec3 *)&menu_zero_rotation) /* this unit's view */
extern float ui_model_tile_uv_rects[][4];
extern int shop_currency;
extern Vec3 ui_score_counter_digit_offsets[], ui_score_counter_offsets[],
    ui_prompt_cursor_frame_offsets[], ui_menu_item_button_offsets[], ui_menu_button_scales[];
extern Color ui_menu_button_alphas[];
extern int ui_menu_item_button_models[][8];
extern int ui_menu_item_group_sizes[];
extern int *ui_menu_item_button_value_ptrs[];
extern int ui_text_box_message_id, ui_text_box_prev_message_id, ui_text_box_state;
extern char ui_text_box_format_buffer[];
extern TextLine *ui_text_box_messages[];
extern Pos2 ui_text_box_origin;
extern char ui_text_box_blank_line[], ui_text_box_string_format[];
void ui_text_box_force_message(int id, ...);
void ui_text_box_update(Obj *e);
void ui_prompt_cursor_update(Obj *e);
void ui_menu_item_button_update(Obj *e);
void ui_menu_item_group_update(Obj *e);

void ui_model_init_tile_uv_reset(Model *arg_m, int tile, int bank, TexRes *res)
{
    Model *m;
    float uv[4][2];
    float *r;
    int q, t;
    q = tile / 18;
    m = arg_m;
    m->data = res->bank[bank].set[q + 1].data;
    m->w12 = 0;
    m->w16 = 0;
    memcpy((void *)(((int)&m->velocity + 4) & ~7), m->data, 248);
    m->data = (void *)(((int)&m->velocity + 4) & ~7);
    m->active = 1;
    m->flags = 15;
    m->position = zero_vector;
    m->rotation = menu_zero_rotation;
    t = tile % 18;
    uv[0][0] = (r = ui_model_tile_uv_rects[t])[0];
    uv[0][1] = r[3];
    uv[1][0] = r[0];
    uv[1][1] = r[1];
    uv[2][0] = r[2];
    uv[2][1] = r[3];
    uv[3][0] = r[2];
    uv[3][1] = r[1];
    stage_fill_pairs_until_done(m->data, &uv[0][0]);
}

void ui_model_init_tile_uv(Model *arg_m, int tile, int bank, TexRes *res)
{
    Model *m;
    float uv[4][2];
    float *r;
    int q, t;
    q = tile / 18;
    m = arg_m;
    m->data = res->bank[bank].set[q + 1].data;
    m->w12 = 0;
    m->w16 = 0;
    memcpy((void *)(((int)&m->velocity + 4) & ~7), m->data, 248);
    m->data = (void *)(((int)&m->velocity + 4) & ~7);
    m->active = 1;
    m->flags = 15;
    t = tile % 18;
    uv[0][0] = (r = ui_model_tile_uv_rects[t])[0];
    uv[0][1] = r[3];
    uv[1][0] = r[0];
    uv[1][1] = r[1];
    uv[2][0] = r[2];
    uv[2][1] = r[3];
    uv[3][0] = r[2];
    uv[3][1] = r[1];
    stage_fill_pairs_until_done(m->data, &uv[0][0]);
}

void ui_score_counter_update_digits(Obj *e)
{
    int value, remaining, divisor, seen, i, digit;
    Model *m;
    value = shop_currency;
    remaining = value;
    divisor = 10000000;
    seen = 0;
    if (value >= 1000)
        e->grp.p[10]->active = 1;
    else
        e->grp.p[10]->active = 0;
    if (shop_currency >= 1000000)
        e->grp.p[11]->active = 1;
    else
        e->grp.p[11]->active = 0;
    for (i = 9; i > 1; i--) {
        digit = remaining / divisor;
        remaining = remaining % divisor;
        divisor /= 10;
        model_bank_bind_single_part(e->grp.p[i], digit, 2, common_model_bank);
        m = e->grp.p[i];
        if (digit == 0) {
            if (seen == 1 || i == 2)
                m->active = 1;
            else
                m->active = 0;
        } else {
            seen = 1;
            m->active = 1;
        }
        vector3_add(&m->position, &ui_score_counter_digit_offsets[i - 2], &e->grp.p[0]->position);
    }
}

void ui_score_counter_update(Obj *e)
{
    Model *m;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->grp.p[0], 3, 13, common_model_bank);
        model_bank_bind_single_part(e->grp.p[1], 10, 2, common_model_bank);
        model_bank_bind_single_part(e->grp.p[10], 11, 2, common_model_bank);
        e->grp.p[10]->active = 0;
        e->grp.p[10]->position = ui_score_counter_offsets[1];
        model_bank_bind_single_part(e->grp.p[11], 11, 2, common_model_bank);
        e->grp.p[11]->active = 0;
        e->grp.p[11]->position = ui_score_counter_offsets[2];
        m = e->grp.p[0];
        m->position.x += 300.0f;
        m->velocity.x = -18.75f;
    case 1:
        m = e->grp.p[0];
        m->position.x += m->velocity.x;
        vector3_add(&e->grp.p[1]->position, &ui_score_counter_offsets[0], &e->grp.p[0]->position);
        vector3_add(&e->grp.p[10]->position, &ui_score_counter_offsets[1], &e->grp.p[0]->position);
        vector3_add(&e->grp.p[11]->position, &ui_score_counter_offsets[2], &e->grp.p[0]->position);
        ui_score_counter_update_digits(e);
        if (++e->timer >= 16) {
            e->phase++;
            e->timer = 0;
        }
        break;
    case 2:
        ui_score_counter_update_digits(e);
        break;
    case 10:
        e->phase++;
        m = e->grp.p[0];
        m->velocity.x = 18.75f;
    case 11:
        m = e->grp.p[0];
        m->position.x += m->velocity.x;
        vector3_add(&e->grp.p[1]->position, &ui_score_counter_offsets[0], &e->grp.p[0]->position);
        vector3_add(&e->grp.p[10]->position, &ui_score_counter_offsets[1], &e->grp.p[0]->position);
        vector3_add(&e->grp.p[11]->position, &ui_score_counter_offsets[2], &e->grp.p[0]->position);
        ui_score_counter_update_digits(e);
        if (++e->timer >= 16) {
            object_destroy_and_unlink(e);
        }
        break;
    case 99:
        e->phase = 10;
        break;
    }
}

Obj *ui_score_counter_spawn(void)
{
    Obj *e;
    if ((e = object_create_with_initializer(8, 1, 18)) != 0) {
        e->id = -1;
        e->head.callback = ui_score_counter_update;
        return e;
    }
    return 0;
}

void ui_text_box_set_message(int id, ...)
{
    va_list ap;
    char *buf, *fmt, *end;
    int i, len;
    buf = ui_text_box_format_buffer;
    ui_text_box_prev_message_id = ui_text_box_message_id;
    ui_text_box_message_id = id;
    if (ui_text_box_prev_message_id == id)
        return;
    text_bank_reset_current();
    if (id == -1) {
        text_bank_print_line_delayed(0, 0, 0, 24, 24, 0, ui_text_box_blank_line);
        return;
    }
    for (i = 0; ui_text_box_messages[id][i].x != -1; i++) {
        fmt = ui_text_box_messages[id][i].fmt;
        va_start(ap, id);
        end = buf;
        len = vsprintf(buf, fmt, ap);
        end += len;
        *end = 0;
        text_bank_print_line_delayed((int)(ui_text_box_origin.x + ui_text_box_messages[id][i].x),
                                     (int)(ui_text_box_origin.y + ui_text_box_messages[id][i].y),
                                     ui_text_box_messages[id][i].w, 24, 24,
                                     ui_text_box_messages[id][i].h, ui_text_box_string_format, buf);
    }
}

void ui_text_box_force_message(int id, ...)
{
    va_list ap;
    char *buf, *fmt, *end;
    int i, len;
    buf = ui_text_box_format_buffer;
    ui_text_box_prev_message_id = ui_text_box_message_id;
    ui_text_box_message_id = id;
    text_bank_reset_current();
    if (id == -1) {
        text_bank_print_line_delayed(0, 0, 0, 24, 24, 0, ui_text_box_blank_line);
        return;
    }
    for (i = 0; ui_text_box_messages[id][i].x != -1; i++) {
        fmt = ui_text_box_messages[id][i].fmt;
        va_start(ap, id);
        end = buf;
        len = vsprintf(buf, fmt, ap);
        end += len;
        *end = 0;
        text_bank_print_line_delayed((int)(ui_text_box_origin.x + ui_text_box_messages[id][i].x),
                                     (int)(ui_text_box_origin.y + ui_text_box_messages[id][i].y),
                                     ui_text_box_messages[id][i].w, 24, 24,
                                     ui_text_box_messages[id][i].h, ui_text_box_string_format, buf);
    }
}

void ui_text_box_update(Obj *e)
{
    Model *m;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        model_bank_bind_single_part(e->grp.p[0], 1, 13, common_model_bank);
        ui_object_apply_perspective_scale(e);
        m = e->grp.p[0];
        m->position.y -= 300.0f;
        m->velocity.y = 18.75f;
        text_banks_pause();
        text_banks_hide();
        break;
    case 1:
        m = e->grp.p[0];
        m->position.y += m->velocity.y;
        if (++e->timer >= 16) {
            e->phase++;
            e->timer = 0;
        }
        break;
    case 2:
        if (++e->timer > 4) {
            e->phase++;
            e->timer = 0;
        }
        break;
    case 3:
        text_banks_show();
        text_banks_resume();
        if (mode_menu_find_pad_pressed(257) && ui_text_box_state != -1) {
            text_bank_request_skip();
        }
        break;
    case 10:
        e->phase++;
        m = e->grp.p[0];
        m->velocity.y = -18.75f;
    case 11:
        m = e->grp.p[0];
        m->position.y += m->velocity.y;
        if (++e->timer >= 16) {
            text_banks_resume();
            object_destroy_and_unlink(e);
        }
        break;
    case 99:
        text_banks_pause();
        text_banks_hide();
        ui_text_box_force_message(-1);
        e->phase = 10;
        break;
    }
}

Obj *ui_text_box_spawn(void)
{
    Obj *e;
    if ((e = object_create_with_initializer(8, 1, 1)) != 0) {
        e->id = -1;
        e->head.callback = ui_text_box_update;
        ui_text_box_prev_message_id = -1;
        ui_text_box_message_id = -1;
        ui_text_box_force_message(-1);
        ui_text_box_update(e);
        return e;
    }
    return 0;
}

int ui_text_box_get_state(void)
{
    return ui_text_box_state;
}

void ui_prompt_cursor_update(Obj *e)
{
    Model *m;
    /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 7 words */
    Vec3 unused;
    if (menu_input_any_bank0_or_repeat(16335)) {
        adxt_stop_active_stream(0);
        e->phase = 99;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->grp.p[0], 10, 13, common_model_bank);
        m = e->grp.p[0];
        m->velocity = m->position;
    case 1:
        if (e->timer % 15 == 0)
            e->frame = 1 - e->frame;
        m = e->grp.p[0];
        vector3_add(&m->position, &m->velocity, &ui_prompt_cursor_frame_offsets[e->frame]);
        e->timer++;
        break;
    case 99:
        if (e->variant)
            audio_play_player_sound(0, 7);
        object_destroy_and_unlink(e);
        break;
    }
}

void ui_prompt_cursor_spawn_sfx(void)
{
    Obj *e;
    if ((e = object_create_with_initializer(8, 1, 1)) != 0) {
        e->id = -1;
        e->head.callback = ui_prompt_cursor_update;
        e->variant = 1;
    }
}

void ui_prompt_cursor_spawn_silent(void)
{
    Obj *e;
    if ((e = object_create_with_initializer(8, 1, 1)) != 0) {
        e->id = -1;
        e->head.callback = ui_prompt_cursor_update;
        e->variant = 0;
    }
}

void ui_menu_item_button_update(Obj *e)
{
    Model *m;
    Vec3 v;
    if (e->owner->phase == 10 && e->subphase == 0) {
        e->subphase++;
        if (e->phase == 2)
            e->timer = 10;
        else
            e->timer = 0;
        e->phase = 99;
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->grp.p[1], 13, 8, common_model_bank);
        m = e->grp.p[1];
        m->flags = 543;
        m->velocity = m->position;
        vector3_add(&m->position, &m->velocity, &ui_menu_item_button_offsets[e->variant]);
        v = m->position;
        if (e->index == 4 && e->variant == 3) {
            model_bank_bind_single_part(e->grp.p[0], 8, 9, common_model_bank);
        } else {
            model_bank_bind_single_part(e->grp.p[0],
                                        ui_menu_item_button_models[e->index][e->variant], 8,
                                        common_model_bank);
        }
        m = e->grp.p[0];
        m->flags = 543;
        m->position.y = v.y;
        m = e->grp.p[0];
        m->position.x -= 300.0f;
        m->velocity.x = 18.75f;
        m = e->grp.p[1];
        m->position.x -= 300.0f;
        m->velocity.x = 18.75f;
        e->owner->grp.p[e->variant]->position = m->position;
        if (*ui_menu_item_button_value_ptrs[e->index] == e->variant)
            e->timer = 8;
        else
            e->timer = 0;
        interp_vec3_linear(&e->grp.p[0]->scale, &ui_menu_button_scales[1],
                           &ui_menu_button_scales[0], e->timer, 8, 0);
        interp_float4_linear((Color *)&e->grp.p[0]->alpha, &ui_menu_button_alphas[1],
                             &ui_menu_button_alphas[0], e->timer, 8, 0);
        interp_vec3_linear(&e->grp.p[1]->scale, &ui_menu_button_scales[1],
                           &ui_menu_button_scales[0], e->timer, 8, 0);
        interp_float4_linear((Color *)&e->grp.p[1]->alpha, &ui_menu_button_alphas[1],
                             &ui_menu_button_alphas[0], e->timer, 8, 0);
    case 1:
        switch (e->variant) {
        case 0:
            if (e->frame > 0)
                e->phase++;
            break;
        case 1:
            if (e->frame > 8)
                e->phase++;
            break;
        case 2:
            if (e->frame > 16)
                e->phase++;
            break;
        case 3:
            if (e->frame > 24)
                e->phase++;
            break;
        case 4:
            if (e->frame > 32)
                e->phase++;
            break;
        case 5:
            if (e->frame > 40)
                e->phase++;
            break;
        }
        e->frame++;
        break;
    case 2:
        m = e->grp.p[0];
        m->position.x += m->velocity.x;
        e->owner->grp.p[e->variant]->position = m->position;
        m = e->grp.p[1];
        m->position.x += m->velocity.x;
        if (++e->delay >= 16)
            e->phase++;
        break;
    case 3:
        interp_vec3_linear(&e->grp.p[0]->scale, &ui_menu_button_scales[1],
                           &ui_menu_button_scales[0], e->timer, 8, 0);
        interp_float4_linear((Color *)&e->grp.p[0]->alpha, &ui_menu_button_alphas[1],
                             &ui_menu_button_alphas[0], e->timer, 8, 0);
        interp_vec3_linear(&e->grp.p[1]->scale, &ui_menu_button_scales[1],
                           &ui_menu_button_scales[0], e->timer, 8, 0);
        interp_float4_linear((Color *)&e->grp.p[1]->alpha, &ui_menu_button_alphas[1],
                             &ui_menu_button_alphas[0], e->timer, 8, 0);
        if (*ui_menu_item_button_value_ptrs[e->index] == e->variant) {
            if (e->timer < 10)
                e->timer++;
        } else {
            if (e->timer > 0)
                e->timer--;
        }
        break;
    case 10:
        m = e->grp.p[0];
        e->owner->grp.p[e->variant]->position = m->position;
        e->phase++;
    case 11:
        m = e->grp.p[0];
        e->owner->grp.p[e->variant]->position = m->position;
        if (--e->timer < 0) {
            e->phase++;
            e->delay = 0;
        }
        break;
    case 12:
        m = e->grp.p[0];
        m->position.x += m->velocity.x;
        e->owner->grp.p[e->variant]->position = m->position;
        m = e->grp.p[1];
        m->position.x += m->velocity.x;
        if (++e->delay >= 16)
            e->phase++;
        break;
    case 13:
        object_destroy_and_unlink(e);
        return;
    case 99:
        e->phase = 10;
        m = e->grp.p[0];
        m->velocity.x = -18.75f;
        e->owner->grp.p[e->variant]->position = m->position;
        m = e->grp.p[1];
        m->velocity.x = -18.75f;
        break;
    }
}

void ui_menu_item_group_update(Obj *e)
{
    Obj *c;
    int i;
    switch (e->phase) {
    case 0:
        e->phase++;
        for (i = 0; i < ui_menu_item_group_sizes[e->index]; i++) {
            if ((c = object_create_with_initializer(8, 1, 2)) != 0) {
                c->id = -1;
                c->head.callback = ui_menu_item_button_update;
                c->variant = i;
                c->owner = e;
                c->index = e->index;
            }
        }
        break;
    case 1:
        break;
    case 10:
        e->phase++;
    case 11:
        if (++e->timer > 31)
            object_destroy_and_unlink(e);
        break;
    case 99:
        e->phase = 10;
        e->timer = 0;
        break;
    }
}

Obj *ui_menu_item_group_spawn(int index)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 10)) != 0) {
        e->id = -1;
        e->head.callback = ui_menu_item_group_update;
        e->index = index;
        return e;
    }
    return 0;
}
