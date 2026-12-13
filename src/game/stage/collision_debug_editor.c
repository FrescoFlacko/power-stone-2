/* @unit 0c16f7fc-0c1717bc @data 0c203eec-0c204118 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_stage.h"
#include "ps2_camera.h"
#include "ps2_menu.h"
typedef Vec3 Vector3;

typedef struct {
    unsigned char reserved[16];
    unsigned short held;
    unsigned short reserved18;
    unsigned short pressed;
    unsigned char tail[18];
} InputSlot;

typedef struct {
    int count;
    int alternate;
} RepeatState;

typedef struct Effect Effect;
struct Effect {
    signed char pad0[4];
    void (*update)(Effect *);
    signed char pad8[12];
    signed char phase;
    unsigned char pad21[9];
    short index;
    unsigned char pad32[8];
    Vec3 position;
    unsigned char pad52[12];
    Vec3 scale;
    unsigned char pad76[92];
    signed char active, type;
    unsigned char pad170[2];
    short kind;
    unsigned char pad174[22];
    signed char *parts[32];
};

typedef struct {
    signed char *parts[32];
} PartList;

typedef struct {
    signed char pad0[2];
    signed char kind;
    signed char pad3[37];
    Vector3 position;
    signed char pad34[0xa8 - 0x34];
    signed char active_a8;
    signed char pada9[0xc4 - 0xa9];
    PartList part_list;
    signed char pad144[0x3714 - 0x144];
    signed char present;
    signed char pad3715[0x371a - 0x3715];
    signed char form;
    signed char pad371b[0x371e - 0x371b];
    signed char slot_flag;
    signed char pad371f[0x3938 - 0x371f];
} PreviewPlayer;

typedef struct {
    int mode;
    int state;
    int page;
    int extra0;
    int extra1;
    int extra2;
    int extra3;
    int extra4;
    int extra5;
    int extra6;
    int menu_action;
    int target;
    int effect;
    int variant;
    int field38;
    int field3c;
    int model_no;
    int part_no;
    int choice;
    int direction;
    int field50;
    unsigned char reserved54[12];
    int sync_mode;
    int paused;
    int anim0_bank;
    int anim0_slot;
    int anim0_index;
    int anim1_bank;
    int anim1_slot;
    int anim1_index;
    int buttons;
    RepeatState repeat;
    PreviewPlayer *owner_left_arr[1];
    Effect *owner_right;
    int pad94;
} DebugMenu;

typedef struct {
    signed char mask, kind, part, count;
    signed char at, d0;
    unsigned char d1;
    signed char d2;
    Vector3 position;
    union {
        Vector3 axis;
        float raw[3];
    } size;
} DebugPrimitive;

typedef struct {
    int words[8];
} MenuRow;
typedef struct {
    unsigned char pad[12];
    int max_count;
} ModelBank;
typedef struct Banks {
    int normal;
    int special;
} Banks;


extern ControllerPadState controller_port_inputs[];
#define controller_port_inputs ((InputSlot *)controller_port_inputs) /* this unit's view */
extern int data_0c5426ec[];
#define data_0c5426ec (*(InputSlot *)&data_0c5426ec) /* this unit's view */
extern DebugMenu collision_debug_selection;
extern PreviewPlayer player_table[];
extern Banks player_model_banks;
extern int common_model_bank, aux_model_bank, effect_model_bank, player_effect_model_banks[];
extern int collision_debug_hit_counts[];
extern int collision_debug_camera_requests[];
extern SceneState scene_state;
extern unsigned char scene_state_mode8[];
extern ScreenRenderState screen_render_state;
extern StageControl stage_control;
extern CameraSlot camera_slots[];
extern signed char debug_camera_selected;
extern struct {
    MenuRow a;
    MenuRow b;
} collision_debug_row_clipboard;
extern MenuRow collision_debug_page_clipboard[2][10];
extern char collision_debug_cylinder_mesh[], collision_debug_sphere_mesh[],
    collision_debug_box_mesh[];

extern void debug_text_set_color(int);
extern void debug_text_set_cursor(int, int);
extern int debug_text_printf(const char *, ...);
extern void player_resource_release_all_char(void);
extern void player_resource_release_slot_char(int);
extern void player_character_archive_load(int);
extern void player_character_archive_reload(int);
extern void player_init_slot(int);
extern void player_reload_form_model(void *);
extern void deform_collect_player_records(void);
extern void resource_release_stage_model_bank(void);
extern void resource_load_stage_model_bank(int);
extern void resource_scene_bank_dispatch(int);
extern int model_bank_get_part_count(int, int);
extern void anim_channel_start_animation(void *, int, int, int, int);
extern void anim_channels_update_playback(void *);
extern DebugPrimitive *collision_shape_group_get(int, int, int);
extern DebugPrimitive *collision_shape_entry_get(int, int, int, int);
extern void collision_point_transform_by_part(int, Vector3 *, int);
extern void collision_shape_scale_to_owner(int, DebugPrimitive *);
extern void object_system_reset_all(void);
extern void object_destroy_and_unlink(Effect *);
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Effect *, int, int);
extern void camera_all_slots_apply_request(int);
extern void collision_debug_grid_style_set(void);
extern void collision_debug_draw_world_grid(void);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void render_light_compose_saved_matrix(void);
extern void render_light_set_direction(float, float, float);
extern void matrix_select_stack(int);
extern void matrix_pop_and_reload(int);
extern void matrix_push_and_load(int);
extern void matrix_load_extension_identity(void);
extern void matrix_translate_by_vector(Vector3 *);
extern void matrix_scale_columns_xyz(float, float, float);
extern void matrix_scale_columns_vector(Vector3 *);
extern void render_color_scale_set_both(float, float, float);
extern void render_projection_set_fov_y_rh(int, float, float, float);
extern void render_set_cull_radius_scale(float);
extern void render_light_dispatch_projected(void *);
extern void *memset(void *, int, unsigned int);

void collision_debug_edit_menu_draw(void);
void collision_debug_anim_mode_update(void);
void collision_debug_editor_init(void);
void collision_debug_clipboard_update(void);
void collision_debug_editor_frame_update(void);
void collision_debug_preview_actor_init(void);
void collision_debug_anim_preview_update(void);
void collision_debug_editor_init_hook(void);
void collision_debug_draw_selected_shapes(void);
Effect *debug_effect_preview_spawn(int bank, int index);

void collision_debug_input_repeat_update(void)
{
    InputSlot *pads = controller_port_inputs;
    InputSlot *p;
    DebugMenu *menu = &collision_debug_selection;
    int max = 20;
    int *count;
    RepeatState *hold, *r;

    hold = &menu->repeat;
    count = &hold->count;
    menu->buttons = (p = (InputSlot *)((unsigned int)pads + 40))->pressed;
    if (p->held & 0x3c00) {
        if (*count < max)
            *count = *count + 1;
    } else {
        *count = 0;
    }
    r = &menu->repeat;
    if (r->count >= max) {
        if ((r->alternate ^= 1) != 0)
            menu->buttons = pads[1].held;
    }
}

int collision_debug_confirm_button(void)
{
    InputSlot *pad = &data_0c5426ec;
    if (pad->pressed & 0x200)
        return 1;
    else if (pad->pressed & 0x100)
        return 2;
    else
        return 0;
}

void collision_debug_menu_item_color(char a, char b)
{
    if (a == b)
        debug_text_set_color(0xffff7f00);
    else
        debug_text_set_color(-1);
}

int collision_debug_step_int(int *value, int low, int high, int step, int wrap)
{
    int buttons = collision_debug_selection.buttons;

    if (wrap == 0) {
        if ((0x800 & buttons) != 0) {
            if ((*value -= step) < low)
                goto set_low;
            return 1;
        } else if ((buttons & 0x400) != 0) {
            if ((*value += step) > high)
                goto set_high;
            return 1;
        }
    } else {
        if ((0x800 & buttons) != 0) {
            if ((*value -= step) < low) {
            set_high:
                *value = high;
            }
            return 1;
        } else if ((buttons & 0x400) != 0) {
            if ((*value += step) > high) {
            set_low:
                *value = low;
            }
            return 1;
        }
    }
    return 0;
}

int collision_debug_step_s8(signed char *value, signed char low, signed char high, int step,
                            int wrap)
{
    int buttons = collision_debug_selection.buttons;

    if (wrap == 0) {
        if ((0x800 & buttons) != 0) {
            if ((*value -= step) < low)
                goto set_low;
            return 1;
        } else if ((buttons & 0x400) != 0) {
            if ((*value += step) > high)
                goto set_high;
            return 1;
        }
    } else {
        if ((0x800 & buttons) != 0) {
            if ((*value -= step) < low) {
            set_high:
                *value = high;
            }
            return 1;
        } else if ((buttons & 0x400) != 0) {
            if ((*value += step) > high) {
            set_low:
                *value = low;
            }
            return 1;
        }
    }
    return 0;
}

int collision_debug_step_u8(unsigned char *value, unsigned char low, unsigned char high, int step,
                            int wrap)
{
    int buttons = collision_debug_selection.buttons;

    if (wrap == 0) {
        if ((0x800 & buttons) != 0) {
            if ((*value -= step) < low)
                goto set_low;
            return 1;
        } else if ((buttons & 0x400) != 0) {
            if ((*value += step) > high)
                goto set_high;
            return 1;
        }
    } else {
        if ((0x800 & buttons) != 0) {
            if ((*value -= step) < low) {
            set_high:
                *value = high;
            }
            return 1;
        } else if ((buttons & 0x400) != 0) {
            if ((*value += step) > high) {
            set_low:
                *value = low;
            }
            return 1;
        }
    }
    return 0;
}

int collision_debug_step_float(float *value, float low, float high, float step, int wrap)
{

    if (wrap == 0) {
        if ((0x800 & collision_debug_selection.buttons) != 0) {
            if ((*value -= step) < low)
                goto set_low;
            return 1;
        } else if ((collision_debug_selection.buttons & 0x400) != 0) {
            if ((*value += step) > high)
                goto set_high;
            return 1;
        }
    } else {
        if ((0x800 & collision_debug_selection.buttons) != 0) {
            if ((*value -= step) < low) {
            set_high:
                *value = high;
            }
            return 1;
        } else if ((collision_debug_selection.buttons & 0x400) != 0) {
            if ((*value += step) > high) {
            set_low:
                *value = low;
            }
            return 1;
        }
    }
    return 0;
}

void collision_debug_apply_effect_target(enable) int enable;
{
    if (enable) {
        player_resource_release_all_char();
        player_character_archive_load(0);
    }
}

void collision_debug_apply_variant_target(int enable, int arg)
{
    if (enable) {
        resource_release_stage_model_bank();
        resource_load_stage_model_bank(arg);
    }
}

void collision_debug_apply_null_target(int enable)
{
    if (enable) {
    }
}

void collision_debug_apply_target(int enable)
{
    DebugMenu *menu = &collision_debug_selection;

    switch (menu->target) {
    case 0:
        collision_debug_apply_effect_target(enable, 0, menu->effect);
        break;
    case 1:
        collision_debug_apply_variant_target(enable, menu->variant);
        break;
    case 2:
        collision_debug_apply_null_target(enable);
        break;
    }
}

void collision_debug_load_prompt(void)
{
    DebugMenu *menu = &collision_debug_selection;
    int *phase = &menu->state;

    switch (*phase) {
    case 0:
        (*phase)++;
        menu->choice = 1;
    case 1:
        collision_debug_step_int(&menu->choice, 0, 1, 1, 1);
        if (menu->buttons & 0x200)
            menu->state++;
        debug_text_set_color(0xffff0000);
        debug_text_set_cursor(20, 2);
        debug_text_printf("load ?\0");
        debug_text_set_cursor(30, 2);
        switch (menu->choice) {
        case 0:
            debug_text_printf("YES");
            break;
        default:
            debug_text_printf("CANCEL\0");
            break;
        }
        break;
    case 2:
        menu->mode = 0;
        switch (menu->choice) {
        case 0:
            collision_debug_apply_target(1);
            menu->field50 = 0;
            menu->field38 = 0;
            break;
        case 1:
            break;
        }
        break;
    }
}

void collision_debug_save_prompt(void)
{
    DebugMenu *menu = &collision_debug_selection;
    int *phase = &menu->state;

    switch (*phase) {
    case 0:
        (*phase)++;
        menu->choice = 2;
    case 1:
        collision_debug_step_int(&menu->choice, 0, 2, 1, 1);
        if (menu->buttons & 0x200)
            menu->state++;
        debug_text_set_color(0xffff0000);
        debug_text_set_cursor(20, 2);
        debug_text_printf("save ?\0");
        debug_text_set_cursor(30, 2);
        switch (menu->choice) {
        case 0:
            debug_text_printf("YES");
            break;
        case 1:
            debug_text_printf("NO ");
            break;
        case 2:
            debug_text_printf("CANCEL\0");
            break;
        }
        break;
    case 2:
        menu->mode = 0;
        switch (menu->choice) {
        case 0:
            collision_debug_apply_target(0);
        case 1:
            switch (menu->page) {
            case 0:
                break;
            case 1:
                if (menu->direction == 0) {
                    if (--menu->target < 0)
                        menu->target = 2;
                } else {
                    if (++menu->target > 2)
                        menu->target = 0;
                }
                break;
            case 2:
                if (menu->direction == 0) {
                    if (menu->target == 0) {
                        if (--menu->effect < 0)
                            menu->effect = 15;
                    } else {
                        if (--menu->variant < 0)
                            menu->variant = 16;
                    }
                } else {
                    if (menu->target == 0) {
                        if (++menu->effect > 15)
                            menu->effect = 0;
                    } else {
                        if (++menu->variant > 16)
                            menu->variant = 0;
                    }
                }
                break;
            }
            collision_debug_apply_target(1);
            menu->field50 = 0;
            menu->field38 = 0;
            break;
        case 2:
            break;
        }
        break;
    }
}

void collision_debug_part_visibility_update(force, bank) int force;
int bank;
{
    int mode = collision_debug_selection.field3c;
    PreviewPlayer *obj;
    int idx;
    int count, i;

    switch (mode) {
    case 0:
        obj = collision_debug_selection.owner_left_arr[0];
        break;
    default:
        obj = (PreviewPlayer *)collision_debug_selection.owner_right;
        break;
    }
    switch (mode) {
    case 0:
        bank = player_model_banks.normal;
        break;
    case 1:
        bank = common_model_bank;
        break;
    case 2:
        bank = aux_model_bank;
        break;
    case 3:
        bank = effect_model_bank;
        break;
    case 4:
        if (player_table[0].kind == 12 || player_table[0].kind == 13)
            bank = player_model_banks.special;
        else
            bank = player_effect_model_banks[0];
        break;
    }
    count = model_bank_get_part_count(collision_debug_selection.model_no, bank);
    if (!force && !collision_debug_step_int(&collision_debug_selection.part_no, -1, count, 1, 1))
        return;
    if (collision_debug_selection.part_no == -1) {
        for (i = 0; i < count; i++)
            *obj->part_list.parts[i] = 1;
    } else {
        for (i = 0; i < count; i++)
            *obj->part_list.parts[i] = 0;
        *obj->part_list.parts[collision_debug_selection.part_no] = 1;
    }
}

void collision_debug_edit_mode_update(void)
{
    DebugPrimitive *page;
    int row, changed, i;
    int bank;
    int *cur;
    int *modep;

    if (controller_port_inputs[1].pressed & 0x40) {
        collision_debug_selection.mode = 3;
        collision_debug_selection.state = 0;
    }
    cur = &collision_debug_selection.page;
    if (!(controller_port_inputs[1].held & 0x200)) {
        if (collision_debug_selection.buttons & 0x2000) {
            if (--(*cur) < 0)
                collision_debug_selection.page = 0;
        } else if (collision_debug_selection.buttons & 0x1000) {
            if (++(*cur) > 136)
                collision_debug_selection.page = 136;
        }
    }
    page = collision_shape_group_get(collision_debug_selection.target + 1, 0,
                                     collision_debug_selection.field38);
    switch ((modep = &collision_debug_selection.mode, collision_debug_selection.page)) {
    case 0:
        collision_debug_step_int(&collision_debug_selection.menu_action, 0, 2, 1, 1);
        if (collision_debug_selection.buttons & 0x200) {
            switch (collision_debug_selection.menu_action) {
            case 0:
                break;
            case 1:
                collision_debug_selection.mode = 1;
                collision_debug_selection.state = 0;
                break;
            case 2:
                collision_debug_selection.mode = 2;
                collision_debug_selection.state = 0;
                break;
            }
        }
        break;
    case 1:
        if ((collision_debug_selection.buttons & 0xc00) && collision_debug_selection.field50) {
            *modep = 1;
            collision_debug_selection.state = 0;
            collision_debug_selection.direction =
                (collision_debug_selection.buttons & 0x800) ? 0 : 1;
        } else if (collision_debug_step_int(&collision_debug_selection.target, 0, 2, 1, 1)) {
            collision_debug_apply_target(1);
            collision_debug_selection.field38 = 0;
            switch (collision_debug_selection.target) {
            case 0:
                collision_debug_selection.field3c = 0;
                break;
            case 1:
                collision_debug_selection.field3c = 1;
                break;
            case 2:
                collision_debug_selection.field3c = 2;
                break;
            }
            collision_debug_selection.model_no = 0;
            object_destroy_and_unlink(collision_debug_selection.owner_right);
            collision_debug_selection.owner_right = debug_effect_preview_spawn(
                collision_debug_selection.field3c, collision_debug_selection.model_no);
            collision_debug_selection.part_no = -1;
            collision_debug_part_visibility_update(1);
        }
        break;
    case 2:
        if (collision_debug_selection.target != 2) {
            if ((collision_debug_selection.buttons & 0xc00) && collision_debug_selection.field50) {
                *modep = 1;
                collision_debug_selection.state = 0;
                collision_debug_selection.direction =
                    (collision_debug_selection.buttons & 0x800) ? 0 : 1;
            } else {
                switch (collision_debug_selection.target) {
                case 0:
                    if (collision_debug_step_int(&collision_debug_selection.effect, 0, 15, 1, 1)) {
                        collision_debug_apply_target(1);
                        collision_debug_selection.field38 = 0;
                        player_table[0].kind = collision_debug_selection.effect;
                        player_character_archive_reload(0);
                        player_init_slot(0);
                        deform_collect_player_records();
                        player_table[0].position.x = 0.0f;
                        player_table[0].position.y = 0.0f;
                        player_table[0].position.z = 0.0f;
                        player_table[0].slot_flag = 1;
                        anim_channel_start_animation(&player_table[0], 0,
                                                     collision_debug_selection.anim0_bank,
                                                     collision_debug_selection.anim0_slot,
                                                     collision_debug_selection.anim0_index);
                        anim_channel_start_animation(&player_table[0], 1,
                                                     collision_debug_selection.anim1_bank,
                                                     collision_debug_selection.anim1_slot,
                                                     collision_debug_selection.anim1_index);
                    }
                    break;
                case 1:
                    if (collision_debug_step_int(&collision_debug_selection.variant, 0, 6, 1, 1)) {
                        collision_debug_apply_target(1);
                        collision_debug_selection.field38 = 0;
                        object_destroy_and_unlink(collision_debug_selection.owner_right);
                        resource_release_stage_model_bank();
                        resource_load_stage_model_bank(collision_debug_selection.variant);
                        collision_debug_selection.owner_right = debug_effect_preview_spawn(
                            collision_debug_selection.field3c, collision_debug_selection.model_no);
                        collision_debug_selection.model_no = 0;
                    }
                    break;
                }
            }
            if (collision_debug_selection.target == 0 &&
                (collision_debug_selection.buttons & 0x8000)) {
                player_table[0].form = 1 - player_table[0].form;
                player_reload_form_model(&player_table[0]);
            }
        }
        break;
    case 3:
        if (!collision_debug_step_int(&collision_debug_selection.field3c, 0, 4, 1, 1))
            break;
        collision_debug_selection.model_no = 0;
        object_destroy_and_unlink(collision_debug_selection.owner_right);
        collision_debug_selection.owner_right = debug_effect_preview_spawn(
            collision_debug_selection.field3c, collision_debug_selection.model_no);
        collision_debug_selection.part_no = -1;
        collision_debug_part_visibility_update(1);
        break;
    case 4:
        switch (collision_debug_selection.field3c) {
        case 0:
            break;
        case 1:
            if (collision_debug_step_int(&collision_debug_selection.model_no, 0,
                                         ((ModelBank *)common_model_bank)->max_count, 1, 1)) {
                object_destroy_and_unlink(collision_debug_selection.owner_right);
                collision_debug_selection.owner_right = debug_effect_preview_spawn(
                    collision_debug_selection.field3c, collision_debug_selection.model_no);
                collision_debug_selection.part_no = -1;
                collision_debug_part_visibility_update(1);
            }
            break;
        case 2:
            if (collision_debug_step_int(&collision_debug_selection.model_no, 0,
                                         ((ModelBank *)aux_model_bank)->max_count, 1, 1)) {
                object_destroy_and_unlink(collision_debug_selection.owner_right);
                collision_debug_selection.owner_right = debug_effect_preview_spawn(
                    collision_debug_selection.field3c, collision_debug_selection.model_no);
                collision_debug_selection.part_no = -1;
                collision_debug_part_visibility_update(1);
            }
            break;
        case 3:
            if (collision_debug_step_int(&collision_debug_selection.model_no, 0,
                                         ((ModelBank *)effect_model_bank)->max_count, 1, 1)) {
                object_destroy_and_unlink(collision_debug_selection.owner_right);
                collision_debug_selection.owner_right = debug_effect_preview_spawn(
                    collision_debug_selection.field3c, collision_debug_selection.model_no);
                collision_debug_selection.part_no = -1;
                collision_debug_part_visibility_update(1);
            }
            break;
        case 4:
            bank = (*((ModelBank **)((player_table[0].kind == 12 || player_table[0].kind == 13)
                                         ? &player_model_banks.special
                                         : &player_effect_model_banks[0])))
                       ->max_count;
            if (collision_debug_step_int(&collision_debug_selection.model_no, 0, bank, 1, 1)) {
                object_destroy_and_unlink(collision_debug_selection.owner_right);
                collision_debug_selection.owner_right = debug_effect_preview_spawn(
                    collision_debug_selection.field3c, collision_debug_selection.model_no);
                collision_debug_selection.part_no = -1;
                collision_debug_part_visibility_update(1);
            }
            break;
        }
        break;
    case 5:
        collision_debug_part_visibility_update(0);
        break;
    case 6:
        collision_debug_step_int(&collision_debug_selection.field38, 0,
                                 collision_debug_hit_counts[collision_debug_selection.target] - 1,
                                 1, 1);
        break;
    default:
        if (controller_port_inputs[1].held & 0x200) {
            row = (collision_debug_selection.page - 7) / 13;
            switch ((collision_debug_selection.page - 7) % 13) {
            case 0:
                changed = collision_debug_step_s8(&page[row].mask, 0, 7, 1, 1);
                break;
            case 1:
                changed = collision_debug_step_s8(&page[row].part, -1, 19, 1, 1);
                break;
            case 2:
                changed = collision_debug_step_s8(&page[row].at, 0, 20, 1, 1);
                break;
            case 3:
                changed = collision_debug_step_s8(&page[row].d0, 0, 2, 1, 1);
                break;
            case 4:
                changed = collision_debug_step_u8(&page[row].d1, 0, 255, 1, 1);
                break;
            case 5:
                changed = collision_debug_step_s8(&page[row].d2, 0, -1, 1, 1);
                break;
            case 6:
                if ((changed = collision_debug_step_s8(&page[row].kind, 0, 2, 1, 1)) != 0)
                    memset(&page[row].position, 0, 24);
                break;
            case 7:
                changed = collision_debug_step_float(
                    &page[row].position.x, -9000.0f, 9000.0f,
                    (controller_port_inputs[1].held & 0x80) ? 100 : 1, 1);
                break;
            case 8:
                changed = collision_debug_step_float(
                    &page[row].position.y, -9000.0f, 9000.0f,
                    (controller_port_inputs[1].held & 0x80) ? 100 : 1, 1);
                break;
            case 9:
                changed = collision_debug_step_float(
                    &page[row].position.z, -9000.0f, 9000.0f,
                    (controller_port_inputs[1].held & 0x80) ? 100 : 1, 1);
                break;
            case 10:
                switch (page[row].kind) {
                case 0:
                    changed = collision_debug_step_float(
                        &page[row].size.axis.x, 0.0f, 5000.0f,
                        (controller_port_inputs[1].held & 0x80) ? 100 : 1, 1);
                    break;
                case 1:
                    changed = collision_debug_step_float(
                        &page[row].size.axis.x, 0.0f, 5000.0f,
                        (controller_port_inputs[1].held & 0x80) ? 100 : 1, 1);
                    break;
                case 2:
                    changed = collision_debug_step_float(
                        &page[row].size.axis.x, 0.0f, 5000.0f,
                        (controller_port_inputs[1].held & 0x80) ? 100 : 1, 1);
                    break;
                }
                break;
            case 11:
                switch (page[row].kind) {
                case 0:
                    break;
                case 1:
                    changed = collision_debug_step_float(
                        &page[row].size.axis.y, 0.0f, 5000.0f,
                        (controller_port_inputs[1].held & 0x80) ? 100 : 1, 1);
                    break;
                case 2:
                    changed = collision_debug_step_float(
                        &page[row].size.axis.y, 0.0f, 5000.0f,
                        (controller_port_inputs[1].held & 0x80) ? 100 : 1, 1);
                    break;
                }
                break;
            case 12:
                switch (page[row].kind) {
                case 0:
                    break;
                case 1:
                    changed = collision_debug_step_float(
                        &page[row].size.axis.z, 0.0f, 5000.0f,
                        (controller_port_inputs[1].held & 0x80) ? 100 : 1, 1);
                    break;
                case 2:
                    break;
                }
                break;
            }
            if (changed)
                collision_debug_selection.field50 = 1;
        }
        break;
    }
    page->count = 0;
    for (i = 0; i < 10; i++)
        if (page[i].mask)
            page->count++;
}

void collision_debug_edit_menu_draw(void)
{
    DebugPrimitive *page;
    int i;

    collision_debug_menu_item_color(collision_debug_selection.page, 0);
    debug_text_set_cursor(5, 1);
    debug_text_printf("MODE   :\0\0\0");
    debug_text_set_cursor(14, 1);
    switch (collision_debug_selection.menu_action) {
    case 0:
        debug_text_printf("EDIT\0\0\0");
        break;
    case 1:
        debug_text_printf("SAVE\0\0\0");
        break;
    case 2:
        debug_text_printf("LOAD\0\0\0");
        break;
    }
    collision_debug_menu_item_color(collision_debug_selection.page, 1);
    debug_text_set_cursor(5, 2);
    debug_text_printf("KIND   :\0\0\0");
    debug_text_set_cursor(14, 2);
    switch (collision_debug_selection.target) {
    case 0:
        debug_text_printf("PLAYER\0");
        break;
    case 1:
        debug_text_printf("STAGE \0");
        break;
    case 2:
        debug_text_printf("COMMON\0");
        break;
    }
    collision_debug_menu_item_color(collision_debug_selection.page, 2);
    debug_text_set_cursor(5, 3);
    switch (collision_debug_selection.target) {
    case 0:
        debug_text_printf("PL_NO  : %02d\0\0", collision_debug_selection.effect);
        break;
    case 1:
        debug_text_printf("STG_NO : %02d\0\0", collision_debug_selection.variant);
        break;
    default:
        debug_text_printf(" ---\0\0\0");
        break;
    }
    collision_debug_menu_item_color(collision_debug_selection.page, 3);
    debug_text_set_cursor(5, 4);
    debug_text_printf("MODEL  :\0\0\0");
    debug_text_set_cursor(14, 4);
    switch (collision_debug_selection.field3c) {
    case 0:
        debug_text_printf("PLAYER\0");
        break;
    case 1:
        debug_text_printf("STAGE \0");
        break;
    case 2:
        debug_text_printf("ITEM\0\0\0");
        break;
    case 3:
        debug_text_printf("CMN EFF");
        break;
    case 4:
        debug_text_printf("PL EFF\0");
        break;
    }
    collision_debug_menu_item_color(collision_debug_selection.page, 4);
    debug_text_set_cursor(5, 5);
    debug_text_printf("MODELNO: %x", collision_debug_selection.model_no);
    collision_debug_menu_item_color(collision_debug_selection.page, 5);
    debug_text_set_cursor(5, 6);
    debug_text_printf("PARTSNO: %d", collision_debug_selection.part_no);
    collision_debug_menu_item_color(collision_debug_selection.page, 6);
    debug_text_set_cursor(5, 7);
    debug_text_printf("HIT_NO : %03x / %03d\0\0\0", collision_debug_selection.field38,
                      collision_debug_hit_counts[collision_debug_selection.target]);
    page = collision_shape_group_get(collision_debug_selection.target + 1, 0,
                                     collision_debug_selection.field38);
    debug_text_set_color(0xffff0000);
    debug_text_set_cursor(5, 8);
    debug_text_printf("num : %d\0\0\0", page->count);
    for (i = 0; i < 10; i++) {
        collision_debug_menu_item_color(collision_debug_selection.page, i * 13 + 7);
        debug_text_set_cursor((i / 5) * 55 + 5, (i % 5) * 10 + 9);
        debug_text_printf("Fl :\0\0\0");
        debug_text_set_cursor((i / 5) * 55 + 10, (i % 5) * 10 + 9);
        switch (page[i].mask) {
        case 0:
            debug_text_printf("---");
            break;
        case 1:
            debug_text_set_color(0xffff0000);
            debug_text_printf("--A");
            break;
        case 2:
            debug_text_set_color(0xff0000ff);
            debug_text_printf("-D-");
            break;
        case 4:
            debug_text_set_color(0xff00ff00);
            debug_text_printf("P--");
            break;
        case 3:
            debug_text_set_color(0xffff00ff);
            debug_text_printf("-DA");
            break;
        case 5:
            debug_text_set_color(-256);
            debug_text_printf("P-A");
            break;
        case 6:
            debug_text_set_color(0xff00ffff);
            debug_text_printf("PD-");
            break;
        case 7:
            debug_text_set_color(-1);
            debug_text_printf("PDA");
            break;
        }
        collision_debug_menu_item_color(collision_debug_selection.page, i * 13 + 8);
        debug_text_set_cursor((i / 5) * 55 + 13, (i % 5) * 10 + 9);
        debug_text_printf("Pa : %02d\0\0", page[i].part);
        collision_debug_menu_item_color(collision_debug_selection.page, i * 13 + 9);
        debug_text_set_cursor((i / 5) * 55 + 5, (i % 5) * 10 + 10);
        debug_text_printf("At : %d", page[i].at);
        collision_debug_menu_item_color(collision_debug_selection.page, i * 13 + 10);
        debug_text_set_cursor((i / 5) * 55 + 13, (i % 5) * 10 + 10);
        debug_text_printf("D0 : %d", page[i].d0);
        collision_debug_menu_item_color(collision_debug_selection.page, i * 13 + 11);
        debug_text_set_cursor((i / 5) * 55 + 5, (i % 5) * 10 + 11);
        debug_text_printf("D0 : %d", page[i].d1);
        collision_debug_menu_item_color(collision_debug_selection.page, i * 13 + 12);
        debug_text_set_cursor((i / 5) * 55 + 13, (i % 5) * 10 + 11);
        debug_text_printf("D0 : %d", page[i].d2);
        collision_debug_menu_item_color(collision_debug_selection.page, i * 13 + 13);
        debug_text_set_cursor((i / 5) * 55 + 5, (i % 5) * 10 + 12);
        debug_text_printf("kind :\0");
        debug_text_set_cursor((i / 5) * 55 + 12, (i % 5) * 10 + 12);
        switch (page[i].kind) {
        case 0:
            debug_text_printf("S\0\0");
            break;
        case 1:
            debug_text_printf("B\0\0");
            break;
        case 2:
            debug_text_printf("P\0\0");
            break;
        }
        collision_debug_menu_item_color(collision_debug_selection.page, i * 13 + 14);
        debug_text_set_cursor((i / 5) * 55 + 5, (i % 5) * 10 + 13);
        debug_text_printf("x : %05d\0\0\0", (int)page[i].position.x);
        collision_debug_menu_item_color(collision_debug_selection.page, i * 13 + 15);
        debug_text_set_cursor((i / 5) * 55 + 5, (i % 5) * 10 + 14);
        debug_text_printf("y : %05d\0\0\0", (int)page[i].position.y);
        collision_debug_menu_item_color(collision_debug_selection.page, i * 13 + 16);
        debug_text_set_cursor((i / 5) * 55 + 5, (i % 5) * 10 + 15);
        debug_text_printf("z : %05d\0\0\0", (int)page[i].position.z);
        collision_debug_menu_item_color(collision_debug_selection.page, i * 13 + 17);
        debug_text_set_cursor((i / 5) * 55 + 5, (i % 5) * 10 + 16);
        switch (page[i].kind) {
        case 0:
            debug_text_printf("r : %05d\0\0\0", (int)page[i].size.axis.x);
            break;
        case 1:
            debug_text_printf("x : %05d\0\0\0", (int)page[i].size.axis.x);
            break;
        case 2:
            debug_text_printf("r : %05d\0\0\0", (int)page[i].size.axis.x);
            break;
        }
        collision_debug_menu_item_color(collision_debug_selection.page, i * 13 + 18);
        debug_text_set_cursor((i / 5) * 55 + 5, (i % 5) * 10 + 17);
        switch (page[i].kind) {
        case 0:
            debug_text_printf(" --");
            break;
        case 1:
            debug_text_printf("y : %05d\0\0\0", (int)page[i].size.axis.y);
            break;
        case 2:
            debug_text_printf("h : %05d\0\0\0", (int)page[i].size.axis.y);
            break;
        }
        collision_debug_menu_item_color(collision_debug_selection.page, i * 13 + 19);
        debug_text_set_cursor((i / 5) * 55 + 5, (i % 5) * 10 + 18);
        switch (page[i].kind) {
        case 0:
            debug_text_printf(" --");
            break;
        case 1:
            debug_text_printf("z : %05d\0\0\0", (int)page[i].size.axis.z);
            break;
        case 2:
            debug_text_printf(" --");
            break;
        }
    }
}

void collision_debug_anim_mode_update(void)
{
    int changed = 0;
    int *cur = &collision_debug_selection.state;

    if (collision_debug_selection.buttons & 0x2000) {
        if (--(*cur) < 0)
            collision_debug_selection.state = 0;
    } else if (collision_debug_selection.buttons & 0x1000) {
        if (++(*cur) > 6)
            collision_debug_selection.state = 6;
    }

    switch (collision_debug_selection.state) {
    case 0:
        collision_debug_step_int(&collision_debug_selection.sync_mode, 0, 1, 1, 1);
        break;
    case 1:
        changed = collision_debug_step_int(&collision_debug_selection.anim0_bank, -1, 0, 1, 1);
        if (collision_debug_selection.sync_mode == 0 && changed != 0)
            collision_debug_selection.anim1_bank = collision_debug_selection.anim0_bank;
        break;
    case 2:
        changed = collision_debug_step_int(&collision_debug_selection.anim0_slot, 0, 6, 1, 1);
        if (collision_debug_selection.sync_mode == 0 && changed != 0)
            collision_debug_selection.anim1_slot = collision_debug_selection.anim0_slot;
        break;
    case 3:
        changed = collision_debug_step_int(&collision_debug_selection.anim0_index, 0, 255, 1, 1);
        if (collision_debug_selection.sync_mode == 0 && changed != 0)
            collision_debug_selection.anim1_index = collision_debug_selection.anim0_index;
        break;
    case 4:
        changed = collision_debug_step_int(&collision_debug_selection.anim1_bank, -1, 0, 1, 1);
        if (collision_debug_selection.sync_mode == 0 && changed != 0)
            collision_debug_selection.anim0_bank = collision_debug_selection.anim1_bank;
        break;
    case 5:
        changed = collision_debug_step_int(&collision_debug_selection.anim1_slot, 0, 6, 1, 1);
        if (collision_debug_selection.sync_mode == 0 && changed != 0)
            collision_debug_selection.anim0_slot = collision_debug_selection.anim1_slot;
        break;
    case 6:
        changed = collision_debug_step_int(&collision_debug_selection.anim1_index, 0, 255, 1, 1);
        if (collision_debug_selection.sync_mode == 0 && changed != 0)
            collision_debug_selection.anim0_index = collision_debug_selection.anim1_index;
        break;
    }

    if (changed) {
        anim_channel_start_animation(&player_table[0], 0, collision_debug_selection.anim0_bank,
                                     collision_debug_selection.anim0_slot,
                                     collision_debug_selection.anim0_index);
        anim_channel_start_animation(&player_table[0], 1, collision_debug_selection.anim1_bank,
                                     collision_debug_selection.anim1_slot,
                                     collision_debug_selection.anim1_index);
    }

    if (controller_port_inputs[1].pressed & 0x40) {
        collision_debug_selection.mode = 0;
        collision_debug_selection.state = 0;
    }
}

void collision_debug_editor_init(void)
{
    scene_state.style++;
    scene_state.substate = 0;
    memset(&collision_debug_selection, 0, sizeof(DebugMenu));
    object_system_reset_all();
    player_table[0].present = 1;
    player_table[1].present = player_table[2].present = player_table[3].present = 0;
    screen_render_state.color[0] = screen_render_state.color[1] = 0xff000080;
    screen_render_state.color[2] = 0xff008080;
    camera_all_slots_apply_request(collision_debug_camera_requests[0]);
    resource_scene_bank_dispatch(1);
    resource_load_stage_model_bank(0);
    collision_debug_grid_style_set();
    collision_debug_preview_actor_init();
    collision_debug_editor_init_hook();
    stage_light_fog_apply_scene_mode(0, 0);
    stage_control.drop_area.x = stage_control.drop_area.z = 0.0f;
    stage_control.drop_area.y = -1.0f;
}

void collision_debug_clipboard_update(void)
{
    DebugMenu *menu = &collision_debug_selection;
    MenuRow *page = (MenuRow *)collision_shape_group_get(menu->target + 1, 0, menu->field38);
    int row = (menu->page - 7) / 13;
    int i;
    InputSlot *pad2 = &controller_port_inputs[2];

    if (pad2->pressed & 0x200)
        collision_debug_row_clipboard.a = page[row];
    else if (pad2->pressed & 0x100) {
        collision_debug_row_clipboard.b = page[row];
        page[row] = *(MenuRow *)&collision_debug_row_clipboard;
    } else if (pad2->pressed & 0x80)
        page[row] = collision_debug_row_clipboard.b;

    if (controller_port_inputs[3].pressed & 0x200) {
        for (i = 0; i < 10; i++)
            collision_debug_page_clipboard[0][i] = page[i];
    } else if (controller_port_inputs[3].pressed & 0x100) {
        for (i = 0; i < 10; i++) {
            collision_debug_page_clipboard[1][i] = page[i];
            page[i] = collision_debug_page_clipboard[0][i];
        }
    } else if (controller_port_inputs[3].pressed & 0x80) {
        for (i = 0; i < 10; i++)
            page[i] = collision_debug_page_clipboard[1][i];
    }
}

void collision_debug_editor_frame_update(void)
{
    CameraSlot *p;

    debug_text_set_cursor(1, 0);
    debug_text_printf("HIT EDIT\n\0\0");
    collision_debug_input_repeat_update();
    switch (((int *)&collision_debug_selection)[0]) {
    case 0:
        collision_debug_edit_mode_update();
        break;
    case 1:
        collision_debug_save_prompt();
        break;
    case 2:
        collision_debug_load_prompt();
        break;
    case 3:
        collision_debug_anim_mode_update();
        break;
    }
    collision_debug_clipboard_update();
    collision_debug_edit_menu_draw();
    collision_debug_anim_preview_update();
    matrix_select_stack(2);
    render_light_compose_saved_matrix();
    matrix_select_stack(1);
    p = &camera_slots[debug_camera_selected];
    render_light_set_direction(p->eye[1].x - p->look[1].x, p->eye[1].y - p->look[1].y,
                               p->eye[1].z - p->look[1].z);
    collision_debug_draw_selected_shapes();
    matrix_select_stack(3);
    matrix_load_extension_identity();
    render_projection_set_fov_y_rh(7464, 1.333333373f, 0.3f, 12000.0f);
    matrix_select_stack(1);
    debug_text_set_color(-1);
    debug_text_set_cursor(10, 0);
    {
        int *w = &collision_debug_selection.mode;
        debug_text_printf("r_no: %d %d %d %d %d %d %d %d %d %d \0\0\0", w[0], w[1], w[2], w[3],
                          w[4], w[5], w[6], w[7], w[8], w[9]);
    }
    collision_debug_draw_world_grid();
}

void collision_debug_editor_scene_tick(void)
{
    switch (scene_state_mode8[0]) {
    case 0:
        collision_debug_editor_init();
        break;
    }
    collision_debug_editor_frame_update();
}

void collision_debug_preview_actor_init(void)
{
    DebugMenu *menu = &collision_debug_selection;
    PreviewPlayer *player = &player_table[0];

    player->kind = menu->effect;
    player_resource_release_slot_char(0);
    player_character_archive_reload(0);
    player_init_slot(0);
    deform_collect_player_records();
    player->position.x = 0.0f;
    player->position.y = 0.0f;
    player->position.z = 0.0f;
    player->slot_flag = 1;
    menu->owner_left_arr[0] = player;
    anim_channel_start_animation(player, 0, menu->anim0_bank, menu->anim0_slot, menu->anim0_index);
    anim_channel_start_animation(player, 1, menu->anim1_bank, menu->anim1_slot, menu->anim1_index);
    menu->owner_right = debug_effect_preview_spawn(0, 0);
}

void collision_debug_anim_preview_update(void)
{

    switch (collision_debug_selection.field3c) {
    case 0:
        collision_debug_selection.owner_left_arr[0]->active_a8 = 1;
        collision_debug_selection.owner_right->active = 0;
        if (collision_debug_selection.mode == 3) {
            debug_text_set_cursor(30, 3);
            collision_debug_menu_item_color(collision_debug_selection.state, 0);
            if (collision_debug_selection.sync_mode == 0)
                debug_text_printf("Multi\n\0");
            else
                debug_text_printf("Single\n");
            collision_debug_menu_item_color(collision_debug_selection.state, 1);
            debug_text_printf("M0.ID   : %02d\n", collision_debug_selection.anim0_bank);
            collision_debug_menu_item_color(collision_debug_selection.state, 2);
            debug_text_printf("M0.KIND : %02d\n", collision_debug_selection.anim0_slot);
            collision_debug_menu_item_color(collision_debug_selection.state, 3);
            debug_text_printf("M0.NO   : %02x\n", collision_debug_selection.anim0_index);
            collision_debug_menu_item_color(collision_debug_selection.state, 4);
            debug_text_printf("M1.ID   : %02d\n", collision_debug_selection.anim1_bank);
            collision_debug_menu_item_color(collision_debug_selection.state, 5);
            debug_text_printf("M1.KIND : %02d\n", collision_debug_selection.anim1_slot);
            collision_debug_menu_item_color(collision_debug_selection.state, 6);
            debug_text_printf("M1.NO   : %02x\n", collision_debug_selection.anim1_index);
        } else {
            debug_text_set_color(-1);
            debug_text_set_cursor(30, 3);
            if (collision_debug_selection.sync_mode == 0)
                debug_text_printf("Multi\n\0");
            else
                debug_text_printf("Single\n");
            debug_text_printf("M0.ID   : %02d\n", collision_debug_selection.anim0_bank);
            debug_text_printf("M0.KIND : %02d\n", collision_debug_selection.anim0_slot);
            debug_text_printf("M0.NO   : %02x\n", collision_debug_selection.anim0_index);
            debug_text_printf("M1.ID   : %02d\n", collision_debug_selection.anim1_bank);
            debug_text_printf("M1.KIND : %02d\n", collision_debug_selection.anim1_slot);
            debug_text_printf("M1.NO   : %02x\n", collision_debug_selection.anim1_index);
        }

        if ((controller_port_inputs[1].pressed & 0x200) &&
            ((int *)&collision_debug_selection)[0] == 3) {
            anim_channel_start_animation(&player_table[0], 0, collision_debug_selection.anim0_bank,
                                         collision_debug_selection.anim0_slot,
                                         collision_debug_selection.anim0_index);
            anim_channel_start_animation(&player_table[0], 1, collision_debug_selection.anim1_bank,
                                         collision_debug_selection.anim1_slot,
                                         collision_debug_selection.anim1_index);
        }
        if (collision_debug_selection.paused == 0)
            anim_channels_update_playback(&player_table[0]);
        else if ((controller_port_inputs[1].pressed & 0x100) &&
                 ((int *)&collision_debug_selection)[0] == 3)
            anim_channels_update_playback(&player_table[0]);
        if ((controller_port_inputs[1].pressed & 0x80) &&
            ((int *)&collision_debug_selection)[0] == 3)
            collision_debug_selection.paused ^= 1;
        break;
    default:
        collision_debug_selection.owner_left_arr[0]->active_a8 = 0;
        collision_debug_selection.owner_right->active = 1;
        break;
    }
}

void collision_debug_editor_init_hook(void)
{
}

void collision_debug_draw_cylinder(Vector3 *position, float height, float radius, Vector3 *color)
{
    matrix_push_and_load(0);
    matrix_load_extension_identity();
    matrix_translate_by_vector(position);
    matrix_scale_columns_xyz(radius, height, radius);
    render_color_scale_set_both(color->x, color->y, color->z);
    if (radius > height)
        render_set_cull_radius_scale(radius);
    else
        render_set_cull_radius_scale(height);
    render_light_dispatch_projected(collision_debug_cylinder_mesh);
    radius = 1.0f;
    render_color_scale_set_both(radius, radius, radius);
    matrix_pop_and_reload(1);
}

void collision_debug_draw_sphere(Vector3 *position, Vector3 *color, float radius)
{
    matrix_push_and_load(0);
    matrix_load_extension_identity();
    matrix_translate_by_vector(position);
    matrix_scale_columns_xyz(radius, radius, radius);
    render_color_scale_set_both(color->x, color->y, color->z);
    render_set_cull_radius_scale(radius);
    render_light_dispatch_projected(collision_debug_sphere_mesh);
    radius = 1.0f;
    render_color_scale_set_both(radius, radius, radius);
    matrix_pop_and_reload(1);
}

void collision_debug_draw_box(Vector3 *position, Vector3 *scale, Vector3 *color)
{
    float unit;
    matrix_push_and_load(0);
    matrix_load_extension_identity();
    matrix_translate_by_vector(position);
    matrix_scale_columns_vector(scale);
    render_color_scale_set_both(color->x, color->y, color->z);
    if (scale->x > scale->y) {
        if (scale->x > scale->z)
            render_set_cull_radius_scale(scale->x);
        else
            goto use_z;
    } else {
        if (scale->y > scale->z)
            render_set_cull_radius_scale(scale->y);
        else {
        use_z:
            render_set_cull_radius_scale(scale->z);
        }
    }
    render_light_dispatch_projected(collision_debug_box_mesh);
    unit = 1.0f;
    render_color_scale_set_both(unit, unit, unit);
    matrix_pop_and_reload(1);
}

void collision_debug_draw_selected_shapes(void)
{
    int i, object;
    Vector3 color;
    DebugPrimitive primitive;
    DebugMenu *selection = &collision_debug_selection;
    switch (selection->field3c) {
    case 0:
        object = (int)selection->owner_left_arr[0];
        break;
    default:
        object = (int)selection->owner_right;
        break;
    }
    for (i = 0; i < 10; ++i) {
        primitive = *collision_shape_entry_get(selection->target + 1, 0, selection->field38, i);
        collision_point_transform_by_part(object, &primitive.position, primitive.part);
        collision_shape_scale_to_owner(object, &primitive);
        if (primitive.mask) {
            switch (primitive.mask) {
            case 0:
                break;
            case 1:
                color.x = 1.0f;
                color.y = 0.0f;
                color.z = 0.0f;
                break;
            case 2:
                color.x = 0.0f;
                color.y = 0.0f;
                color.z = 1.0f;
                break;
            case 4:
                color.x = 0.0f;
                color.y = 1.0f;
                color.z = 0.0f;
                break;
            case 3:
                color.x = 1.0f;
                color.y = 0.0f;
                color.z = 1.0f;
                break;
            case 5:
                color.x = 1.0f;
                color.y = 1.0f;
                color.z = 0.0f;
                break;
            case 6:
                color.x = 0.0f;
                color.y = 1.0f;
                color.z = 1.0f;
                break;
            case 7:
                color.x = 1.0f;
                color.y = 1.0f;
                color.z = 1.0f;
                break;
            }
            switch (primitive.kind) {
            case 0:
                collision_debug_draw_sphere(&primitive.position, &color, primitive.size.axis.x);
                break;
            case 1:
                collision_debug_draw_box(&primitive.position, &primitive.size.axis, &color);
                break;
            case 2:
                collision_debug_draw_cylinder(&primitive.position, primitive.size.axis.y,
                                              primitive.size.raw[0], &color);
                break;
            }
        }
    }
}

void debug_effect_preview_update(Effect *effect)
{
    switch (effect->phase) {
    case 0:
        effect->phase++;
        effect->scale.x = effect->scale.y = effect->scale.z = 1.0f;
        effect->active = 1;
    case 1:
        break;
    default:
        object_destroy_and_unlink(effect);
    }
}
Effect *debug_effect_preview_spawn(int bank, int index)
{
    int resource, count;
    Effect *effect;
    switch (bank) {
    case 0:
        resource = player_model_banks.normal;
        break;
    case 1:
        resource = common_model_bank;
        break;
    case 2:
        resource = aux_model_bank;
        break;
    case 3:
        resource = effect_model_bank;
        break;
    case 4: {
        int stage;
        bank = (int)&player_table;
        stage = ((PreviewPlayer *)bank)->kind;
        if (stage == 12 || stage == 13)
            resource = player_model_banks.special;
        else
            resource = player_effect_model_banks[0];
        break;
    }
    }
    count = model_bank_get_part_count(index, resource);
    if (count < 0) {
        index = 0;
        count = model_bank_get_part_count(index, resource);
    }
    if ((effect = object_create_with_initializer(5, 0, count)) != 0) {
        model_bank_bind_object_parts(effect, index, resource);
        effect->update = debug_effect_preview_update;
        effect->kind = 15;
        effect->type = 33;
        effect->index = index;
        effect->position.x = effect->position.y = effect->position.z = 0.0f;
    }
    return effect;
}
