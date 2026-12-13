/* @unit 0c10caec-0c10eef0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef struct {
    char reserved[20];
    signed char mode, stage, substate;
    char pad17[5];
    short slot;
} MenuState;

int menu_mode_three_stage_in_range(MenuState *menu)
{
    if (menu->mode == 3) {
        if (menu->stage >= 3 && menu->stage <= 5)
            return 1;
    }
    return 0;
}

typedef struct {
    char pad0[6];
    short flags;
    char pad8[12];
    Vec4 color;
    char pad24[128 - 36];
    int angle;
} Part;
typedef struct {
    Part *p[20];
} RingParts;
typedef struct {
    signed char tag, player, quarter;
    char pad3[13];
    MenuState *owner;
    signed char state;
    char pad15[147];
    signed char visible, priority;
    char padaa[2];
    short flags;
    char padae[22];
    RingParts pa;
} Ring;
typedef struct {
    unsigned char sizes[8][3];
    signed char first, marked, locked;
    char pad1b[5];
    int row;
} RingLayout;
extern void model_bank_bind_single_part(void *, int, int, int);
extern void object_destroy_and_unlink(void *);
extern void ui_object_apply_perspective_scale(void *);
extern int common_model_bank;
extern Vec4 menu_ring_quarter_colors[];
extern ColorRgba menu_transparent_color;
#define menu_transparent_color (*(Vec4 *)&menu_transparent_color) /* this unit's view */
extern RingLayout menu_ring_layout;
#define LAYOUT menu_ring_layout

void menu_ring_quarter_color_tick(Ring *e)
{
    int i, j, k, n;
    if (e->owner->mode == 5)
        e->state = 99;
    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1;
        e->flags = 31;
        e->priority = 33;
        ui_object_apply_perspective_scale(e);
        for (i = 0; i < 20; i++) {
            model_bank_bind_single_part(e->pa.p[i], 3, 9, common_model_bank);
            e->pa.p[i]->flags |= 0x200;
            switch (e->quarter) {
            case 0:
                e->pa.p[i]->angle =
                    (int)(((float)i * 9.0f + 0.0f) * 65536.0f / 360.0f + 0.5f) & 0xffff;
                break;
            case 1:
                e->pa.p[i]->angle =
                    (int)(((float)i * 9.0f + 180.0f) * 65536.0f / 360.0f + 0.5f) & 0xffff;
                break;
            case 2:
                e->pa.p[i]->angle =
                    (int)(((float)i * 9.0f + 180.0f) * 65536.0f / 360.0f + 0.5f) & 0xffff;
                break;
            case 3:
                e->pa.p[i]->angle =
                    (int)(((float)i * 9.0f + 270.0f) * 65536.0f / 360.0f + 0.5f) & 0xffff;
                break;
            }
        }
        /* fall through */
    case 1:
        for (i = 0; i < 20; i++)
            (&e->pa)->p[i]->color = menu_transparent_color;
        k = LAYOUT.first;
        for (i = 0; i < 8; i++) {
            for (j = 0; j < LAYOUT.sizes[i][0]; j++) {
                n = k % 40;
                if (n == e->owner->slot)
                    LAYOUT.row = i;
                k++;
            }
        }
        k = LAYOUT.first;
        for (i = 0; i < 8; i++) {
            for (j = 0; j < LAYOUT.sizes[i][0]; j++) {
                n = k % 40;
                switch (e->quarter) {
                case 0:
                    if (n >= 0 && n <= 19) {
                        if (LAYOUT.row == i && menu_mode_three_stage_in_range(e->owner))
                            e->pa.p[n]->color = (&menu_ring_quarter_colors[i])[8];
                        else
                            e->pa.p[n]->color = menu_ring_quarter_colors[i];
                    }
                    break;
                case 1:
                    if (n >= 20 && n <= 39) {
                        if (LAYOUT.row == i && menu_mode_three_stage_in_range(e->owner))
                            e->pa.p[n - 20]->color = (&menu_ring_quarter_colors[i])[8];
                        else
                            e->pa.p[n - 20]->color = menu_ring_quarter_colors[i];
                    }
                    break;
                case 2:
                    if (n >= 40 && n <= 59) {
                        if (LAYOUT.row == i && menu_mode_three_stage_in_range(e->owner))
                            e->pa.p[n - 40]->color = (&menu_ring_quarter_colors[i])[8];
                        else
                            e->pa.p[n - 40]->color = menu_ring_quarter_colors[i];
                    }
                    break;
                case 3:
                    if (n >= 60 && n <= 79) {
                        if (LAYOUT.row == i && menu_mode_three_stage_in_range(e->owner))
                            e->pa.p[n - 60]->color = (&menu_ring_quarter_colors[i])[8];
                        else
                            e->pa.p[n - 60]->color = menu_ring_quarter_colors[i];
                    }
                    break;
                }
                k++;
            }
        }
        break;
    case 99:
        object_destroy_and_unlink(e);
        return;
    }
}

typedef ModelPartRgba Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, accel;
    char pad64[0xa8 - 0x64];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Rgba colour;
    int model_count;
    Model *models[16];
};
#define ring menu_ring_layout
#define RING_ANGLE(x) ((int)((float)(x)*360.0f / 40.0f * 65536.0f / 360.0f + 0.5f) & 0xffff)
extern int common_model_bank;
extern Obj *object_create_with_initializer(int, int, int);

void menu_ring_marker_cursor_tick(Obj *e);

void menu_ring_quarter_color_spawn(Obj *owner, int variant)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 0, 20)) != 0) {
        o->id = -1;
        o->callback = (void (*)(Obj *))menu_ring_quarter_color_tick;
        o->owner = owner;
        o->variant = variant;
    }
}

/* Ring of eight markers spaced by the ring state's slot counts, with a cursor on the selected slot. */
void menu_ring_marker_cursor_tick(Obj *e)
{
    int i, sum, a;
    if (e->owner->phase == 5) {
        e->phase = 99;
    }
    if (e->owner->phase == 3 && e->owner->subphase == 1) {
        e->models[8]->active = 1;
    } else {
        e->models[8]->active = 0;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
        i = 0;
        do {
            model_bank_bind_single_part(*(Model **)((char *)e->models + i), 5, 9,
                                        common_model_bank);
        } while ((unsigned int)(i += 4) < 32);
        model_bank_bind_single_part(e->models[8], 6, 9, common_model_bank);
        e->models[8]->active = 0;
    case 1: {
        sum = 0;
        for (i = 0; i < 8; i++) {
            e->models[i]->rotation.z = RING_ANGLE(ring.first);
            sum += ring.sizes[i][0];
            e->models[i]->rotation.z += (a = RING_ANGLE(sum));
            if (i == (unsigned char)ring.marked) {
                e->models[8]->rotation.z = RING_ANGLE(ring.first);
                e->models[8]->rotation.z += a;
            }
        }
    } break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}

void menu_ring_marker_cursor_spawn(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 0, 9)) != 0) {
        o->id = -1;
        o->callback = menu_ring_marker_cursor_tick;
        o->owner = owner;
    }
}

extern void audio_voice_play_announcer(int, int);

void menu_ring_stage_marker_tick(Obj *e)
{
    if (e->owner->phase == 5)
        e->phase = 99;
    if (menu_mode_three_stage_in_range((MenuState *)e->owner))
        e->models[0]->active = 1;
    else
        e->models[0]->active = 0;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->models[0], 4, 9, common_model_bank);
        e->models[0]->active = 0;
        e->timer = e->owner->timer;
    case 1:
        if (e->timer != e->owner->timer)
            audio_voice_play_announcer(23, 0);
        e->timer = e->owner->timer;
        e->models[0]->rotation.z = RING_ANGLE(e->owner->timer);
        e->models[0]->rotation.z &= 0xffff;
        break;
    case 99:
        object_destroy_and_unlink(e);
        return;
    }
}

void menu_ring_stage_marker_spawn(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 0, 1)) != 0) {
        o->id = -1;
        o->callback = menu_ring_stage_marker_tick;
        o->owner = owner;
    }
}

extern Vec3 ring_editor_digit_positions[];
#define DIGIT_POS ring_editor_digit_positions
extern void ui_model_init_tile_uv_reset(Model *, int, int, int);
extern void ui_model_init_tile_uv(Model *, int, int, int);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);

void menu_ring_excess_digits_update(Obj *e, int value)
{
    int number = value;
    int divisor = 10;
    int seen = 0;
    int index;
    for (index = 2; index > 0; index--) {
        int digit = number / divisor;
        Model *object;
        number = number % divisor;
        divisor /= 10;
        model_bank_bind_single_part(e->models[index - 1], digit, 5, common_model_bank);
        object = e->models[index - 1];
        object->position = DIGIT_POS[index - 1];
        if (digit == 0) {
            if (seen != 1) {
                if (index != 1)
                    object->active = 0;
                else
                    object->active = 1;
            } else
                object->active = 1;
        } else {
            seen = 1;
            object->active = 1;
        }
    }
}

typedef struct {
    unsigned char sizes[8][3];
    signed char first, marked;
    char pad1a[2];
    int excess;
    int row;
} RingTotals;

void menu_ring_excess_counter_tick(Obj *e)
{
    int i, sum;
    if (e->owner->phase == 5)
        e->phase = 99;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
    case 1:
        sum = 0;
        for (i = 0; i < 8; i++) {
            if (ring.sizes[i][0] > 5)
                sum += ring.sizes[i][0] - 5;
        }
        ((RingTotals *)&ring)->excess = sum;
        menu_ring_excess_digits_update(e, sum);
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}

void menu_ring_excess_counter_spawn(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 0, 2)) != 0) {
        o->id = -1;
        o->callback = menu_ring_excess_counter_tick;
        o->owner = owner;
    }
}

extern Vec3 ring_editor_row_positions[];
#define ROW_TBL ring_editor_row_positions
extern Vec4 menu_ring_quarter_colors[];

void menu_ring_row_legend_tick(Obj *e)
{
    int i;
    if (e->owner->phase == 5)
        e->phase = 99;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->position = ROW_TBL[4];
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->models[0], 0, 9, common_model_bank);
        model_bank_bind_single_part(e->models[1], 1, 9, common_model_bank);
        model_bank_bind_single_part(e->models[2], 2, 9, common_model_bank);
        for (i = 0; i < 8; i++) {
            if (i < 4) {
                model_bank_bind_single_part(e->models[i + 3], 9, 9, common_model_bank);
                interp_vec3_linear(&e->models[i + 3]->position, &ROW_TBL[1], &ROW_TBL[0], i, 3, 0);
            } else {
                model_bank_bind_single_part(e->models[i + 3], 10, 9, common_model_bank);
                interp_vec3_linear(&e->models[i + 3]->position, &ROW_TBL[3], &ROW_TBL[2], i - 4, 3,
                                   0);
            }
            e->models[i + 3]->flags = 543;
            *(Vec4 *)&e->models[i + 3]->color = menu_ring_quarter_colors[i];
        }
    case 1:
        for (i = 0; i < 8; i++) {
            if (ring.row == i && menu_mode_three_stage_in_range((MenuState *)e->owner))
                *(Vec4 *)&e->models[i + 3]->color = (&menu_ring_quarter_colors[i])[8];
            else
                *(Vec4 *)&e->models[i + 3]->color = menu_ring_quarter_colors[i];
        }
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}

void menu_ring_row_legend_spawn(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 0, 11)) != 0) {
        o->id = -1;
        o->callback = menu_ring_row_legend_tick;
        o->owner = owner;
    }
}

typedef struct {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[8];
    short frame;
    char pad20[8];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, accel;
    char pad64[0xa8 - 0x64];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[22];
    struct {
        Model *p[16];
    } parts;
} Panel;
enum {
    PANEL_FRONT = 0,
    PANEL_BACK = 8
};
extern Vec3 menu_ring_panel_positions[], menu_ring_panel_scale[];
extern ColorRgba menu_highlight_color;
#define menu_highlight_color (*(Vec4 *)&menu_highlight_color) /* this unit's view */
extern int menu_ring_current_preset[];
#define PANEL_RES menu_ring_current_preset

void menu_ring_stage_panel_tick(Panel *e)
{
    int i;
    if (e->owner->phase == 5) {
        e->phase = 99;
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        for (i = 0; i < 8; i++) {
            ui_model_init_tile_uv_reset(e->parts.p[i + PANEL_FRONT], PANEL_RES[i], 0,
                                        common_model_bank);
            e->parts.p[i + PANEL_FRONT]->flags = 543;
            *(Vec4 *)&e->parts.p[i + PANEL_FRONT]->color = menu_highlight_color;
            e->parts.p[i + PANEL_FRONT]->scale = menu_ring_panel_scale[0];
        }
        for (i = 0; i < 8; i++) {
            ui_model_init_tile_uv_reset(e->parts.p[i + PANEL_BACK], PANEL_RES[i], 0,
                                        common_model_bank);
            e->parts.p[i + PANEL_BACK]->flags = 543;
            *(Vec4 *)&e->parts.p[i + PANEL_BACK]->color = menu_transparent_color;
            e->parts.p[i + PANEL_BACK]->scale = menu_ring_panel_scale[0];
        }
        for (i = 0; i < 4; i++)
            interp_vec3_linear(&e->parts.p[i + PANEL_FRONT]->position,
                               &menu_ring_panel_positions[1], &menu_ring_panel_positions[0], i, 3,
                               0);
        for (i = 0; i < 4; i++)
            interp_vec3_linear(&e->parts.p[i + 4 + PANEL_FRONT]->position,
                               &menu_ring_panel_positions[3], &menu_ring_panel_positions[2], i, 3,
                               0);
        for (i = 0; i < 4; i++) {
            interp_vec3_linear(&e->parts.p[i + PANEL_BACK]->position, &menu_ring_panel_positions[1],
                               &menu_ring_panel_positions[0], i, 3, 0);
            vector3_add(&e->parts.p[i + PANEL_BACK]->position,
                        &e->parts.p[i + PANEL_BACK]->position, &menu_ring_panel_positions[5]);
        }
        for (i = 0; i < 4; i++) {
            interp_vec3_linear(&e->parts.p[i + 4 + PANEL_BACK]->position,
                               &menu_ring_panel_positions[3], &menu_ring_panel_positions[2], i, 3,
                               0);
            vector3_add(&e->parts.p[i + 4 + PANEL_BACK]->position,
                        &e->parts.p[i + 4 + PANEL_BACK]->position, &menu_ring_panel_positions[5]);
        }
    case 1:
        if (e->owner->phase == 2) {
            e->phase++;
            e->subphase = 0;
        }
        break;
    case 2:
        for (i = 0; i < 8; i++) {
            ui_model_init_tile_uv(e->parts.p[i + PANEL_FRONT], PANEL_RES[i], 0, common_model_bank);
            e->parts.p[i + PANEL_FRONT]->flags = 543;
        }
        for (i = 0; i < 8; i++) {
            ui_model_init_tile_uv(e->parts.p[i + PANEL_BACK], PANEL_RES[i], 0, common_model_bank);
            e->parts.p[i + PANEL_BACK]->flags = 543;
        }
        e->phase++;
        e->subphase = 0;
        break;
    case 3:
        switch (e->subphase) {
        case 0:
            e->subphase++;
            e->frame = 0;
        case 1:
            e->velocity = menu_ring_panel_positions[4];
            e->position = e->velocity;
            ui_object_apply_perspective_scale(e);
            for (i = 0; i < 16; i++)
                e->parts.p[i + PANEL_FRONT]->scale.y =
                    (float)e->frame * menu_ring_panel_scale[0].y / 30.0f;
            if (++e->frame > 30) {
                e->phase++;
                e->subphase = 0;
            }
            break;
        }
        break;
    case 4:
        if (e->owner->phase == 2) {
            e->phase++;
            e->subphase = 0;
        }
        break;
    case 5:
        switch (e->subphase) {
        case 0:
            e->subphase++;
            e->frame = 0;
        case 1:
            for (i = 0; i < 16; i++) {
                if (e->parts.p[i + PANEL_FRONT]->scale.y > 0.0f)
                    e->parts.p[i + PANEL_FRONT]->scale.y -= menu_ring_panel_scale[0].y / 30.0f;
            }
            if (++e->frame > 30) {
                e->phase = 2;
                e->subphase = 0;
            }
            break;
        }
        break;
    }
}

void menu_ring_stage_panel_spawn(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 2, 16)) != 0) {
        o->id = -1;
        o->callback = (void (*)(Obj *))menu_ring_stage_panel_tick;
        o->owner = owner;
    }
}


#define SIZES ((unsigned char *)LAYOUT.sizes)

typedef struct {
    short pad0, total, left, pos;
} Spinner;

typedef struct MenuScreen {
    char reserved[20];
    signed char mode, stage, substate, step;
    signed char phase;
    char pad25[3];
    short spin;
    char pad30[2];
    short choice, timer;
    char pad36[40];
    float speed;
    char pad80[972];
    Spinner spinner;
} MenuScreen;

typedef struct Widget {
    char pad0[2];
    signed char value;
    char pad3[17];
    signed char state;
} Widget;

typedef struct {
    int words[8];
} StageRecord;

extern Widget *menu_widget_slots[];
extern int menu_ring_editor_active;
extern int shop_currency;
extern StageRecord menu_ring_random_presets[];
extern void ui_text_box_set_message(int, ...);
extern int ui_text_box_get_state(void);
extern void ui_prompt_cursor_spawn_sfx(void);
extern int menu_input_any_bank0_or_repeat(int);
extern int menu_input_confirm_pressed(void);
extern int menu_input_cancel_pressed(void);
extern Widget *menu_confirm_offset_marker_spawn(void);
extern int menu_cursor_step_v_clamp_bank0(int, int);
extern void *menu_confirm_flash_spawn_variant(int);
extern int menu_cursor_h_wrap_rev_bank0(int, int);
extern int mode_menu_any_pad_held(int);
extern void audio_play_player_sound(int, int);
extern int rand(void);

void menu_state_set_stage_one(MenuScreen *e)
{
    e->mode = 1;
    e->stage = 0;
    e->substate = 0;
}

void menu_state_set_stage_two(MenuScreen *e)
{
    e->mode = 2;
    e->stage = 0;
    e->substate = 0;
}

void menu_state_set_stage_three(MenuScreen *e)
{
    e->mode = 3;
    e->stage = 0;
    e->substate = 0;
}

void menu_state_set_stage_four(MenuScreen *e)
{
    e->mode = 4;
    e->stage = 0;
    e->substate = 0;
}

void menu_state_set_stage_five(MenuScreen *e)
{
    e->mode = 5;
    e->stage = 0;
    e->substate = 0;
}

void menu_state_set_stage_six(MenuScreen *e)
{
    e->mode = 6;
    e->stage = 0;
    e->substate = 0;
}

void menu_state_set_stage_seven(MenuScreen *e)
{
    e->mode = 7;
    e->stage = 0;
    e->substate = 0;
}

void menu_ring_editor_init(MenuScreen *menu)
{
    unsigned int i;
    LAYOUT.first = 0;
    LAYOUT.marked = 7;
    LAYOUT.locked = 0;
    for (i = 0; i < 24; i += 3)
        SIZES[i] = 5;
    menu_ring_editor_active = 1;
    menu_ring_row_legend_spawn((Obj *)menu);
    menu_ring_quarter_color_spawn((Obj *)menu, 0);
    menu_ring_quarter_color_spawn((Obj *)menu, 1);
    menu_ring_stage_panel_spawn((Obj *)menu);
    menu_ring_marker_cursor_spawn((Obj *)menu);
    menu_ring_excess_counter_spawn((Obj *)menu);
    menu_ring_stage_marker_spawn((Obj *)menu);
    menu_state_set_stage_one(menu);
}

void menu_ring_intro_message_tick(MenuScreen *menu)
{
    switch (menu->stage) {
    case 0:
        menu->stage++;
        ui_text_box_set_message(226);
        break;
    case 1:
        if (ui_text_box_get_state() < 0) {
            menu->stage++;
            ui_prompt_cursor_spawn_sfx();
        }
        break;
    case 2:
        if (menu_input_any_bank0_or_repeat(0x3fcf))
            menu_state_set_stage_two(menu);
        break;
    }
}

void menu_ring_confirm_exit_tick(MenuScreen *menu)
{
    switch (menu->stage) {
    case 0:
        menu->stage++;
        menu->substate = 0;
    case 1:
        break;
    default:
        return;
    }
    switch (menu->substate) {
    case 0:
        menu->substate++;
        ui_text_box_set_message(244);
        break;
    case 1:
        if (ui_text_box_get_state() < 0) {
            menu->substate++;
            menu->choice = 0;
            menu_widget_slots[29] = menu_confirm_offset_marker_spawn();
            menu_widget_slots[29]->value = menu->choice;
        }
        break;
    case 2:
        menu->choice = menu_cursor_step_v_clamp_bank0(menu->choice, 1);
        menu_widget_slots[29]->value = menu->choice;
        if (menu_input_confirm_pressed()) {
        } else if (menu_input_cancel_pressed()) {
            menu->choice = 1;
            menu_widget_slots[29]->value = menu->choice;
        } else
            break;
        menu_confirm_flash_spawn_variant(menu->choice);
        menu->substate++;
        menu->timer = 0;
        break;
    case 3:
        if (++menu->timer > 10) {
            menu_widget_slots[29]->state = 99;
            menu_widget_slots[29] = 0;
            if (menu->choice == 0)
                menu_state_set_stage_five(menu);
            else
                menu_state_set_stage_three(menu);
        }
        break;
    }
}

void menu_ring_apply_random_preset(MenuScreen *menu)
{
    unsigned int i;
    int count, choice;
    LAYOUT.first = 0;
    LAYOUT.marked = 7;
    LAYOUT.locked = 0;
    for (i = 0; i < 8; i++)
        SIZES[i * 3] = 5;
    for (i = 0;; i++)
        if (*(int *)((char *)menu_ring_random_presets + i * 32) == -1)
            break;
    count = i;
    choice = rand() % count;
    for (i = 0; i < 8; i++)
        PANEL_RES[i] = ((int *)&menu_ring_random_presets[choice])[i];
    menu_state_set_stage_three(menu);
}

void object_state_enter_stage_zero(MenuScreen *e)
{
    e->stage = 0;
    e->substate = 0;
}

void object_state_enter_stage_one(MenuScreen *e)
{
    e->stage = 1;
    e->substate = 0;
}

void object_state_enter_stage_two(MenuScreen *e)
{
    e->stage = 2;
    e->substate = 0;
}

void object_state_enter_stage_three(MenuScreen *e)
{
    e->stage = 3;
    e->substate = 0;
}

void object_state_enter_stage_four(MenuScreen *e)
{
    e->stage = 4;
    e->substate = 0;
}

void object_state_enter_stage_five(MenuScreen *e)
{
    e->stage = 5;
    e->substate = 0;
}

void object_state_enter_stage_six(MenuScreen *e)
{
    e->stage = 6;
    e->substate = 0;
}

void menu_ring_check_gold_and_intro(MenuScreen *menu)
{
    unsigned int i;
    switch (menu->substate) {
    case 0:
        LAYOUT.first = 0;
        LAYOUT.marked = 7;
        for (i = 0; i < 24; i += 3)
            SIZES[i] = 5;
        if (shop_currency >= 5000) {
            object_state_enter_stage_one(menu);
            return;
        }
        menu->substate++;
        menu->step = 0;
        break;
    case 1:
        switch (menu->step) {
        case 0:
            menu->step++;
            ui_text_box_set_message(242);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                menu->step++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (menu_input_any_bank0_or_repeat(0x3fcf))
                object_state_enter_stage_three(menu);
            break;
        }
        break;
    }
}

void menu_ring_adjust_slot_sizes(MenuScreen *menu);

void menu_ring_edit_mode_tick(MenuScreen *menu)
{
    if (menu_input_cancel_pressed()) {
        menu_state_set_stage_six(menu);
        return;
    }
    switch (menu->substate) {
    case 0:
        menu->substate++;
        menu->step = 0;
    case 1:
        switch (menu->step) {
        case 0:
            menu->step++;
            ui_text_box_set_message(228);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                menu->step++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                menu->substate++;
                menu->step = 0;
            }
        }
        break;
    case 2:
        LAYOUT.marked = menu_cursor_h_wrap_rev_bank0((unsigned char)LAYOUT.marked, 7);
        if (menu_input_confirm_pressed()) {
            menu->substate++;
            menu->step = 0;
            menu->choice = 0;
        }
        break;
    case 3:
        menu_ring_adjust_slot_sizes(menu);
        switch (menu->step) {
        case 0:
            if (menu->choice > 0)
                menu->choice--;
            else
                ui_text_box_set_message(228);
            break;
        case 1:
            ui_text_box_set_message(243);
            menu->choice = 120;
            menu->step = 0;
            break;
        case 2:
            ui_text_box_set_message(245);
            menu->choice = 120;
            menu->step = 0;
            break;
        }
        if (!mode_menu_any_pad_held(0x101))
            object_state_enter_stage_two(menu);
        break;
    }
}

void menu_ring_adjust_slot_sizes(MenuScreen *menu)
{
    int saved[8];
    int k, flag, wrap, n, d, v, pos, cnt;
    unsigned i, j;

    if (mode_menu_any_pad_held(0x101)) {
        n = 39;
        if (menu_input_any_bank0_or_repeat(0x400)) {
            k = 0;
            flag = 0;
            pos = (unsigned char)LAYOUT.marked;
            cnt = LAYOUT.first;
            for (i = 0; i < 8; i++)
                saved[i] = LAYOUT.sizes[i][0];
            for (;;) {
                if ((unsigned char)LAYOUT.marked < k)
                    d = (unsigned char)LAYOUT.marked - k + 8;
                else
                    d = (unsigned char)LAYOUT.marked - k;
                if ((d & 7) == 0)
                    flag = 1;
                if (LAYOUT.sizes[d & 7][0] > 1)
                    break;
                k++;
            }
            wrap = 0;
            if (LAYOUT.sizes[0][0] == 1)
                wrap = 1;
            v = LAYOUT.sizes[d & 7][0];
            v--;
            if (v < 0)
                v = n;
            LAYOUT.sizes[d & 7][0] = v;
            LAYOUT.sizes[((unsigned char)LAYOUT.marked + 1) % 8][0]++;
            if ((flag == 1 && wrap == 1) || ((unsigned char)LAYOUT.marked + 1) % 8 == 0)
                LAYOUT.first--;
            n = 0;
            for (i = 0; i < 8; i++)
                if (LAYOUT.sizes[i][0] > 5)
                    n += LAYOUT.sizes[i][0] - 5;
            if (shop_currency < n * 5000) {
                for (i = 0; i < 8; i++) {
                    LAYOUT.marked = pos;
                    LAYOUT.first = cnt;
                    LAYOUT.sizes[i][0] = saved[i];
                }
                menu->step = 2;
                return;
            }
            for (i = 0; i < 8; i++) {
                if (LAYOUT.sizes[i][0] > 17) {
                    for (j = 0; j < 8; j++) {
                        LAYOUT.marked = pos;
                        LAYOUT.first = cnt;
                        LAYOUT.sizes[j][0] = saved[j];
                    }
                    menu->step = 1;
                    return;
                }
            }
            audio_play_player_sound(0, 5);
        }
        if (menu_input_any_bank0_or_repeat(0x800)) {
            pos = (unsigned char)LAYOUT.marked;
            cnt = LAYOUT.first;
            for (i = 0; i < 8; i++)
                saved[i] = LAYOUT.sizes[i][0];
            v = LAYOUT.sizes[(unsigned char)LAYOUT.marked][0];
            v++;
            if (v > n)
                v = 0;
            LAYOUT.sizes[(unsigned char)LAYOUT.marked][0] = v;
            k = 1;
            flag = 0;
            for (;;) {
                if (((unsigned char)LAYOUT.marked + k) % 8 == 0)
                    flag = 1;
                if (LAYOUT.sizes[((unsigned char)LAYOUT.marked + k) % 8][0] > 1)
                    break;
                k++;
            }
            LAYOUT.sizes[((unsigned char)LAYOUT.marked + k) % 8][0]--;
            if (flag)
                LAYOUT.first++;
            n = 0;
            for (i = 0; i < 8; i++)
                if (LAYOUT.sizes[i][0] > 5)
                    n += LAYOUT.sizes[i][0] - 5;
            if (shop_currency < n * 5000) {
                for (i = 0; i < 8; i++) {
                    LAYOUT.marked = pos;
                    LAYOUT.first = cnt;
                    LAYOUT.sizes[i][0] = saved[i];
                }
                menu->step = 2;
                return;
            }
            for (i = 0; i < 8; i++) {
                if (LAYOUT.sizes[i][0] > 17) {
                    for (j = 0; j < 8; j++) {
                        LAYOUT.marked = pos;
                        LAYOUT.first = cnt;
                        LAYOUT.sizes[j][0] = saved[j];
                    }
                    menu->step = 1;
                    return;
                }
            }
            audio_play_player_sound(0, 5);
        }
    }
    if (LAYOUT.first < 0)
        LAYOUT.first = 39;
    else
        LAYOUT.first = LAYOUT.first % 40;
}

extern int item_name_strings[];
extern void audio_voice_play_announcer(int, int);
extern void item_inventory_add_one(int);
extern void item_inventory_remove_one(int);
extern void adxt_ramp_preset_one_to_zero(int, int);
extern void adxt_ramp_preset_zero_to_one(int, int);

void menu_ring_pay_excess_tick(MenuScreen *menu)
{
    switch (menu->substate) {
    case 0:
        if (((RingTotals *)&LAYOUT)->excess == 0) {
            menu->substate = 2;
            menu->step = 0;
            break;
        }
        menu->substate++;
        menu->step = 0;
    case 1:
        switch (menu->step) {
        case 0:
            menu->step++;
            ui_text_box_set_message(230, ((RingTotals *)&LAYOUT)->excess,
                                    ((RingTotals *)&LAYOUT)->excess * 5000);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                menu->step++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                menu->substate++;
                menu->step = 0;
            }
            break;
        }
        break;
    case 2:
        switch (menu->step) {
        case 0:
            menu->step++;
            ui_text_box_set_message(231);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                menu->step++;
                menu->choice = 0;
                menu_widget_slots[29] = menu_confirm_offset_marker_spawn();
                menu_widget_slots[29]->value = menu->choice;
            }
            break;
        case 2:
            menu->substate++;
            menu->step = 0;
            break;
        }
        break;
    case 3:
        menu->choice = menu_cursor_step_v_clamp_bank0(menu->choice, 1);
        menu_widget_slots[29]->value = menu->choice;
        if (menu_input_confirm_pressed()) {
            menu->substate++;
            menu->step = 0;
            if (menu->choice == 0) {
                audio_voice_play_announcer(26, 0);
                shop_currency -= ((RingTotals *)&LAYOUT)->excess * 5000;
                return;
            }
            break;
        } else if (menu_input_cancel_pressed()) {
            menu->substate++;
            menu->step = 0;
            menu->choice = 1;
            menu_widget_slots[29]->value = menu->choice;
            return;
        }
        break;
    case 4:
        switch (menu->step) {
        case 0:
            menu->step++;
            menu->timer = 0;
            menu_confirm_flash_spawn_variant(menu->choice);
            break;
        case 1:
            if (++menu->timer > 10) {
                menu->step++;
                menu_widget_slots[29]->state = 99;
                menu_widget_slots[29] = 0;
            }
            break;
        case 2:
            if (menu->choice == 0)
                object_state_enter_stage_three(menu);
            else
                object_state_enter_stage_zero(menu);
            break;
        }
        break;
    }
}

void menu_ring_spend_items_tick(MenuScreen *menu)
{
    int i;
    switch (menu->substate) {
    case 0:
        menu->substate++;
        menu->step = 0;
        for (i = 0; i < 3; i++)
            item_inventory_remove_one(182);
    case 1:
        switch (menu->step) {
        case 0:
            menu->step++;
            ui_text_box_set_message(232);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                menu->step++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                object_state_enter_stage_four(menu);
                adxt_ramp_preset_one_to_zero(45, 1);
            }
            break;
        }
        break;
    }
}

void menu_ring_roulette_spin_tick(MenuScreen *menu)
{
    Spinner *q;
    q = &menu->spinner;
    switch (menu->substate) {
    case 0:
        menu->substate++;
        menu->step = 0;
        menu->spin = 0;
        q->total = 0;
        q->left = 0;
        q->pos = 0;
        q->left = rand() % 20 + 30;
        menu->speed = 3.0f;
    case 1:
        if (menu_input_confirm_pressed()) {
            menu->substate++;
            menu->step = 0;
            break;
        }
        if (--q->left == 0) {
            q->left = rand() % 20 + 120;
            ui_text_box_set_message(233);
        }
        menu->spin += (int)menu->speed;
        if (menu->spin >= 40)
            menu->spin = 0;
        break;
    case 2:
        menu->substate++;
        menu->step = 0;
        menu->spin += (int)menu->speed;
        q->total = 180;
        q->left = q->total;
        q->pos = menu->spin * 100;
        ui_text_box_set_message(234);
        break;
    case 3:
        q->pos += (int)(menu->speed * (float)q->left * 100.0f / (float)q->total);
        menu->speed -= 2.7f / (float)q->total;
        menu->spin = q->pos / 100;
        if (menu->spin >= 40) {
            menu->spin = 0;
            q->pos = 0;
        }
        if (--q->left == 0)
            object_state_enter_stage_five(menu);
        break;
    }
}

void menu_ring_award_item_tick(MenuScreen *menu)
{
    switch (menu->substate) {
    case 0:
        menu->substate++;
        menu->step = 0;
    case 1:
        if (PANEL_RES[LAYOUT.row] != 186) {
            menu->substate = 2;
            menu->step = 0;
        } else {
            menu->substate = 3;
            menu->step = 0;
        }
        break;
    case 2:
        switch (menu->step) {
        case 0:
            menu->step++;
            menu->phase = 0;
        case 1:
            switch (menu->phase) {
            case 0:
                menu->phase++;
                ui_text_box_set_message(235);
                audio_voice_play_announcer(24, 0);
                break;
            case 1:
                if (ui_text_box_get_state() < 0) {
                    menu->phase++;
                    ui_prompt_cursor_spawn_sfx();
                }
                break;
            case 2:
                if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                    menu->step++;
                    menu->phase = 0;
                }
                break;
            }
            break;
        case 2:
            switch (menu->phase) {
            case 0:
                menu->phase++;
                ui_text_box_set_message(237, item_name_strings[PANEL_RES[LAYOUT.row]]);
                break;
            case 1:
                if (ui_text_box_get_state() < 0) {
                    menu->phase++;
                    ui_prompt_cursor_spawn_sfx();
                }
                break;
            case 2:
                if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                    menu->step++;
                    menu->phase = 0;
                    return;
                }
                break;
            }
            break;
        case 3:
            switch (menu->phase) {
            case 0:
                menu->phase++;
                ui_text_box_set_message(238, item_name_strings[PANEL_RES[LAYOUT.row]]);
                audio_voice_play_announcer(30, 0);
                item_inventory_add_one(PANEL_RES[LAYOUT.row]);
                break;
            case 1:
                if (ui_text_box_get_state() < 0) {
                    menu->phase++;
                    ui_prompt_cursor_spawn_sfx();
                }
                break;
            case 2:
                if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                    menu->substate = 4;
                    menu->step = 0;
                }
                break;
            }
            break;
        }
        break;
    case 3:
        switch (menu->step) {
        case 0:
            menu->step++;
            ui_text_box_set_message(236);
            audio_voice_play_announcer(25, 0);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                menu->step++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (menu_input_any_bank0_or_repeat(0x3fcf)) {
                menu->substate++;
                menu->step = 0;
                return;
            }
            break;
        }
        break;
    case 4:
        object_state_enter_stage_six(menu);
        break;
    }
}

void menu_ring_resume_stage_four(MenuScreen *menu)
{
    adxt_ramp_preset_zero_to_one(45, 1);
    menu_state_set_stage_four(menu);
}

void menu_ring_editor_stage_dispatch(MenuScreen *menu)
{
    switch (menu->stage) {
    case 0:
        menu_ring_check_gold_and_intro(menu);
        break;
    case 1:
        menu_ring_edit_mode_tick(menu);
        break;
    case 2:
        menu_ring_pay_excess_tick(menu);
        break;
    case 3:
        menu_ring_spend_items_tick(menu);
        break;
    case 4:
        menu_ring_roulette_spin_tick(menu);
        break;
    case 5:
        menu_ring_award_item_tick(menu);
        break;
    case 6:
        menu_ring_resume_stage_four(menu);
        break;
    }
}
/* Continue dialogs: offer continue/quit once enough credits remain, otherwise show the game-over message and wait. */
extern int data_0c4743dc[1];
typedef struct {
    char pad0[22];
    signed char phase, step;
} CdOwner;
typedef struct CdObject {
    char pad0[16];
    CdOwner *owner;
    signed char state, phase, step;
    char pad17[9];
    short choice, wait;
} CdObject;

void continue_dialog_update_choice(CdObject *e)
{
    switch (e->phase) {
    case 0:
        if (data_0c4743dc[0] < 3) {
            menu_state_set_stage_five((MenuScreen *)e);
            return;
        }
        e->phase++;
        e->step = 0;
    case 1:
        switch (e->step) {
        case 0:
            e->step++;
            ui_text_box_set_message(239);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->step++;
                e->choice = 0;
                menu_widget_slots[29] = menu_confirm_offset_marker_spawn();
                menu_widget_slots[29]->value = e->choice;
            }
            break;
        case 2:
            e->choice = menu_cursor_step_v_clamp_bank0(e->choice, 1);
            menu_widget_slots[29]->value = e->choice;
            if (menu_input_confirm_pressed())
                goto accept_choice;
            if (!menu_input_cancel_pressed())
                return;
            e->choice = 1;
            menu_widget_slots[29]->value = e->choice;
        accept_choice:
            menu_confirm_flash_spawn_variant(e->choice);
            e->step++;
            e->wait = 0;
            break;
        case 3:
            if (++e->wait > 10) {
                menu_widget_slots[29]->state = 99;
                menu_widget_slots[29] = 0;
                if (e->choice == 0)
                    menu_state_set_stage_two((MenuScreen *)e);
                else
                    menu_state_set_stage_five((MenuScreen *)e);
            }
            break;
        }
        break;
    }
}

void continue_dialog_update_game_over(CdObject *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->step = 0;
    case 1:
        switch (e->step) {
        case 0:
            e->step++;
            ui_text_box_set_message(240);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->step++;
                ui_prompt_cursor_spawn_sfx();
            }
            break;
        case 2:
            if (menu_input_any_bank0_or_repeat(0x3fcf))
                menu_state_set_stage_seven((MenuScreen *)e);
            break;
        }
        break;
    }
}

/* Dispatcher case 7: advance the owner to its next phase, clear the shared flag and free this object. */
void continue_dialog_close_and_advance(CdObject *e)
{
    e->owner->phase++;
    e->owner->step = 0;
    menu_ring_editor_active = 0;
    object_destroy_and_unlink(e);
}

void menu_ring_editor_mode_dispatch(MenuScreen *menu)
{
    switch (menu->mode) {
    case 0:
        menu_ring_editor_init(menu);
        break;
    case 1:
        menu_ring_intro_message_tick(menu);
        break;
    case 2:
        menu_ring_apply_random_preset(menu);
        break;
    case 3:
        menu_ring_editor_stage_dispatch(menu);
        break;
    case 4:
        continue_dialog_update_choice((CdObject *)menu);
        break;
    case 5:
        continue_dialog_update_game_over((CdObject *)menu);
        break;
    case 6:
        menu_ring_confirm_exit_tick(menu);
        break;
    case 7:
        continue_dialog_close_and_advance((CdObject *)menu);
        break;
    }
}

void menu_ring_editor_spawn(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 0, 0)) != 0) {
        o->id = -1;
        o->callback = (void (*)(Obj *))menu_ring_editor_mode_dispatch;
        o->owner = owner;
    }
}
