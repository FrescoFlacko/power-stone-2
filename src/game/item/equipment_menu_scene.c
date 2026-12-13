/* @unit 0c113800-0c115054 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_menu.h"
#include "ps2_actor.h"
#include "ps2_camera.h"
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, mode, step;
    char pad17[5];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Rgba colour;
    int model_count;
    ModelPartMotion *models[16];
};
typedef struct {
    signed char id;
    char pad[7];
} Equip;
typedef struct Player {
    char pad0;
    signed char id, character;
    char pad3[37];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0x118 - 0x4c];
    ModelPartMotion *part_a, *part_b;
    char pad120[0x371e - 0x120];
    signed char palette;
    char pad371f[0x378c - 0x371f];
    float base_scale;
    char pad3790[0x384c - 0x3790];
    Ang3 aim;
    char pad3858[0x386c - 0x3858];
    Equip equip[4];
} Player;
typedef struct {
    int a, b;
} Pair;
typedef struct {
    char pad0[4];
    unsigned char mode[8];
} Stage;

extern Obj *object_create_with_initializer(int, int, int);
extern void equipment_confirm_popup_tick(Obj *);
extern void ui_object_apply_perspective_scale(Obj *);
extern int model_bank_bind_single_part(ModelPartMotion *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void interp_float4_linear(Rgba *, Rgba *, Rgba *, int, int, int);
extern int menu_cursor_step_v_wrap_bank1(int, int);
extern int menu_cursor_step_h_wrap_bank1(int, int);
extern int menu_input_any_bank1_or_repeat(int);
extern int menu_input_any_alt_press(int);
extern int menu_input_confirm_pressed(void);
extern int menu_input_cancel_pressed(void);
extern int menu_input_cancel_or_back_pressed(int, int);
extern Obj *ui_menu_item_group_spawn(int);
extern void menu_confirm_flash_spawn(int);
extern void audio_play_player_sound(int, int);
extern void player_set_present_mask(int);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void player_character_archives_sync_all(void);
extern void player_init_present_slots(void);
extern void actor_set_matched_animation_pair(Player *, int, int, int);
extern unsigned char anim_channels_update_playback(Player *);
extern void anim_blend_active_player_poses(void);
extern void anim_compose_all_player_channels(void);
extern void player_palette_apply(int);
extern void scene_object_set_visible(Player *, int);
extern void heading_step_toward_angle(int *, int, int, int);
extern void vec3_rotate_by_euler_angles(Vec3 *, Ang3 *, Vec3 *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void item_refresh_player_slots(int);
extern Obj *equipment_spawn_panel(void);
extern void item_catalog_build_list_category(int);
extern Obj *equipment_spawn_unlock_prompt(void);
extern Obj *equipment_spawn_prompt_backdrop(void);
extern Obj *ui_slide_banner_spawn(void);
extern void shop_scene_begin_open(void);

extern int common_model_bank;
extern Vec3 shop_preview_slide_positions[];
extern int equipment_character_cursor, equipment_slot_cursor, equipment_palette_cursor;
extern int equipment_slot_items[4];
extern signed char save_hpl_level;
extern Rgba ui_popup_window_fade_colors[2];
extern Vec3 equipment_popup_window_positions[];
extern Rgba shop_icon_popup_fade_colors[2];
extern Player player_table_entry2;
extern Obj *menu_widget_slots[];
extern int equipment_slot_option_groups[];
extern int equipment_slot_option_counts[4];
extern int equipment_slot_options[4][8];
extern int equipment_select_characters[];
extern Pair equipment_character_anim_pairs[];
extern Vec3 equipment_preview_character_positions[];
extern int equipment_preview_character_yaws[];
extern Ang3 menu_zero_rotation;
extern int equipment_preview_cursor, item_list_count, menu_screen_id;
extern int item_list_ids[];
extern const signed char equipment_slot_item_choices[4][8];
extern int item_status_flags[];
extern Stage scene_state;
extern GamePlayer player_table[];
extern MenuPad player_pad_inputs[4];
extern CameraHeading player_camera_headings[];

void shop_preview_slide_tick(Obj *);
void ui_popup_window_fade_tick(Obj *);
void ui_popup_selection_cursor_tick(Obj *);
void shop_icon_popup_tick(Obj *);
void equipment_slot_select_tick(Obj *);
void equipment_character_select_tick(Obj *);
void equipment_palette_select_tick(Obj *);
void equipment_preview_controller_tick(Obj *);
void equipment_menu_hud_enter(void);
void equipment_menu_hud_exit(void);

Obj *shop_preview_slide_create(int variant, int frame)
{
    register Obj *e;
    if ((e = object_create_with_initializer(8, 0, 7)) != 0) {
        e->id = -1;
        e->callback = equipment_confirm_popup_tick;
        e->variant = variant;
        e->frame = frame;
        return e;
    }
    return 0;
}

void shop_preview_slide_tick(Obj *e)
{
    unsigned offset;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->models[0], 4, 12, common_model_bank);
        model_bank_bind_single_part(e->models[1], 15, 12, common_model_bank);
        if (save_hpl_level >= 1)
            model_bank_bind_single_part(e->models[2], 1, 10, common_model_bank);
        else
            model_bank_bind_single_part(e->models[2], 3, 10, common_model_bank);
        e->models[2]->position = shop_preview_slide_positions[6];
        if (save_hpl_level == 2)
            model_bank_bind_single_part(e->models[3], 2, 10, common_model_bank);
        else
            model_bank_bind_single_part(e->models[3], 3, 10, common_model_bank);
        e->models[3]->position = shop_preview_slide_positions[13];
        e->models[1]->position = shop_preview_slide_positions[equipment_character_cursor];
        for (offset = 0;;) {
            ModelPartMotion *m = *(ModelPartMotion **)((char *)&e->models[0] + offset);
            offset = offset + sizeof(ModelPartMotion *);
            m->position.x -= 300.0f;
            m->velocity.x = 18.75f;
            if (offset >= 16)
                break;
        }
    case 1:
        for (offset = 0;;) {
            ModelPartMotion *m = *(ModelPartMotion **)((char *)&e->models[0] + offset);
            offset = offset + sizeof(ModelPartMotion *);
            m->position.x += m->velocity.x;
            if (offset >= 16)
                break;
        }
        if ((++e->timer) >= 16) {
            e->phase++;
            e->timer = 0;
        }
        break;
    case 2:
        e->models[1]->position = shop_preview_slide_positions[equipment_character_cursor];
        break;
    case 10:
        e->phase++;
        e->timer = 0;
        for (offset = 0;;) {
            ModelPartMotion *m = *(ModelPartMotion **)((char *)&e->models[0] + offset);
            offset = offset + sizeof(ModelPartMotion *);
            m->velocity.x = -18.75f;
            if (offset >= 16)
                break;
        }
    case 11:
        for (offset = 0;;) {
            ModelPartMotion *m = *(ModelPartMotion **)((char *)&e->models[0] + offset);
            offset = offset + sizeof(ModelPartMotion *);
            m->position.x += m->velocity.x;
            if (offset >= 16)
                break;
        }
        if ((++e->timer) >= 16)
            object_destroy_and_unlink(e);
        break;
    case 99:
        e->phase = 10;
        break;
    }
}

Obj *ui_popup_window_create(void)
{
    Obj *o;
    if ((o = object_create_with_initializer(8, 1, 4)) != 0) {
        o->id = -1;
        o->callback = shop_preview_slide_tick;
        return o;
    }
    return 0;
}

void ui_popup_window_fade_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 0x61f;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->models[0], 16, 12, common_model_bank);
        e->models[0]->position = equipment_popup_window_positions[e->variant];
    case 1:
        if (e->timer <= 2) {
            interp_float4_linear(&e->colour, &ui_popup_window_fade_colors[1],
                                 &ui_popup_window_fade_colors[0], e->timer, 2, 0);
            e->timer++;
        } else {
            e->phase++;
            e->timer = 0;
            return;
        }
        break;
    case 2:
        if (e->timer <= 8) {
            interp_float4_linear(&e->colour, &ui_popup_window_fade_colors[0],
                                 &ui_popup_window_fade_colors[1], e->timer, 8, 0);
            e->timer++;
        } else {
            e->phase = 99;
        }
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}

Obj *ui_popup_variant_fade_spawn(int variant)
{
    Obj *popup;
    if ((popup = object_create_with_initializer(8, 0, 1)) != 0) {
        popup->id = -1;
        popup->callback = ui_popup_window_fade_tick;
        popup->variant = variant;
        return popup;
    }
    return 0;
}

void ui_popup_selection_cursor_tick(Obj *popup)
{
    unsigned int offset;

    switch (popup->phase) {
    case 0:
        popup->phase++;
        popup->enabled = 1;
        popup->flags = 31;
        popup->kind = 33;
        ui_object_apply_perspective_scale(popup);
        model_bank_bind_single_part(popup->models[0], 1, 12, common_model_bank);
        model_bank_bind_single_part(popup->models[1], 6, 12, common_model_bank);
        model_bank_bind_single_part(popup->models[2], 7, 12, common_model_bank);
        model_bank_bind_single_part(popup->models[3], 8, 12, common_model_bank);
        model_bank_bind_single_part(popup->models[4], 9, 12, common_model_bank);
        model_bank_bind_single_part(popup->models[5], 13, 12, common_model_bank);
        model_bank_bind_single_part(popup->models[8], 10, 12, common_model_bank);
        popup->models[1]->active = 0;
        popup->models[2]->active = 0;
        popup->models[3]->active = 0;
        popup->models[4]->active = 0;
        switch (equipment_palette_cursor) {
        case 0:
            popup->models[5]->position.y = popup->models[1]->position.y;
            break;
        case 1:
            popup->models[5]->position.y = popup->models[2]->position.y;
            break;
        case 2:
            popup->models[5]->position.y = popup->models[3]->position.y;
            break;
        case 3:
            popup->models[5]->position.y = popup->models[4]->position.y;
            break;
        }
        for (offset = 0;;) {
            ModelPartMotion *part = *(ModelPartMotion **)((char *)&popup->models[0] + offset);
            offset += sizeof(ModelPartMotion *);
            part->position.x -= 300.0f;
            part->velocity.x = 18.75f;
            if (offset >= 40)
                break;
        }
    case 1:
        for (offset = 0;;) {
            ModelPartMotion *part = *(ModelPartMotion **)((char *)&popup->models[0] + offset);
            offset += sizeof(ModelPartMotion *);
            part->position.x += part->velocity.x;
            if (offset >= 40)
                break;
        }
        if (++popup->timer >= 16) {
            popup->phase++;
            popup->timer = 0;
        }
        break;
    case 2:
        switch (equipment_palette_cursor) {
        case 0:
            popup->models[5]->position.y = popup->models[1]->position.y;
            break;
        case 1:
            popup->models[5]->position.y = popup->models[2]->position.y;
            break;
        case 2:
            popup->models[5]->position.y = popup->models[3]->position.y;
            break;
        case 3:
            popup->models[5]->position.y = popup->models[4]->position.y;
            break;
        }
        break;
    case 10:
        popup->phase++;
        popup->timer = 0;
        for (offset = 0;;) {
            ModelPartMotion *part = *(ModelPartMotion **)((char *)&popup->models[0] + offset);
            part->velocity.x = -18.75f;
            if ((offset += sizeof(ModelPartMotion *)) >= 40)
                break;
        }
    case 11:
        for (offset = 0;;) {
            ModelPartMotion *part = *(ModelPartMotion **)((char *)&popup->models[0] + offset);
            offset += sizeof(ModelPartMotion *);
            part->position.x += part->velocity.x;
            if (offset >= 40)
                break;
        }
        if (++popup->timer >= 16)
            object_destroy_and_unlink(popup);
        break;
    case 99:
        popup->phase = 10;
        return;
    }
}

Obj *ui_popup_selection_cursor_spawn(void)
{
    Obj *popup;
    if ((popup = object_create_with_initializer(8, 1, 10)) != 0) {
        popup->id = -1;
        popup->callback = ui_popup_selection_cursor_tick;
        return popup;
    }
    return 0;
}

void shop_icon_popup_tick(Obj *popup)
{
    switch (popup->phase) {
    case 0:
        popup->phase++;
        popup->enabled = 1;
        popup->flags = 0x61f;
        popup->kind = 33;
        ui_object_apply_perspective_scale(popup);
        model_bank_bind_single_part(popup->models[0], 14, 12, common_model_bank);
        model_bank_bind_single_part(popup->models[1], 6, 12, common_model_bank);
        model_bank_bind_single_part(popup->models[2], 7, 12, common_model_bank);
        model_bank_bind_single_part(popup->models[3], 8, 12, common_model_bank);
        model_bank_bind_single_part(popup->models[4], 9, 12, common_model_bank);
        popup->models[1]->active = 0;
        popup->models[2]->active = 0;
        popup->models[3]->active = 0;
        popup->models[4]->active = 0;
        popup->models[0]->position.y = popup->models[1 + popup->variant]->position.y;
    case 1:
        if (popup->timer <= 2) {
            interp_float4_linear(&popup->colour, &shop_icon_popup_fade_colors[1],
                                 &shop_icon_popup_fade_colors[0], popup->timer, 2, 0);
            popup->timer++;
            return;
        } else {
            popup->phase++;
            popup->timer = 0;
            return;
        }
    case 2:
        if (popup->timer <= 8) {
            interp_float4_linear(&popup->colour, &shop_icon_popup_fade_colors[0],
                                 &shop_icon_popup_fade_colors[1], popup->timer, 8, 0);
            popup->timer++;
            break;
        }
        popup->phase = 99;
        break;
    case 99:
        object_destroy_and_unlink(popup);
        break;
    }
}

Obj *shop_icon_popup_spawn(int variant)
{
    Obj *popup;
    if ((popup = object_create_with_initializer(8, 0, 5)) != 0) {
        popup->id = -1;
        popup->callback = shop_icon_popup_tick;
        popup->variant = variant;
        return popup;
    }
    return 0;
}

void equipment_slot_select_tick(Obj *m)
{
    Player *pl = &player_table_entry2;
    switch (m->step) {
    case 0:
        equipment_slot_cursor = menu_cursor_step_v_wrap_bank1(equipment_slot_cursor, 3);
        equipment_slot_items[equipment_slot_cursor] = menu_cursor_step_h_wrap_bank1(
            equipment_slot_items[equipment_slot_cursor],
            equipment_slot_option_counts[equipment_slot_option_groups[equipment_slot_cursor]]);
        if (menu_input_any_bank1_or_repeat(0x800))
            shop_preview_slide_create(equipment_slot_cursor, 0);
        if (menu_input_any_bank1_or_repeat(0x400))
            shop_preview_slide_create(equipment_slot_cursor, 1);
        if (equipment_slot_items[0] == 0)
            pl->equip[0].id = 0;
        else
            pl->equip[0].id = equipment_slot_options[0][equipment_slot_items[0] - 1];
        if (equipment_slot_items[1] == 0)
            pl->equip[2].id = 0;
        else
            pl->equip[2].id = equipment_slot_options[2][equipment_slot_items[1] - 1];
        if (equipment_slot_items[2] == 0)
            pl->equip[1].id = 0;
        else
            pl->equip[1].id = equipment_slot_options[1][equipment_slot_items[2] - 1];
        if (equipment_slot_items[3] == 0)
            pl->equip[3].id = 0;
        else
            pl->equip[3].id = equipment_slot_options[3][equipment_slot_items[3] - 1];
        if (menu_input_confirm_pressed()) {
            m->step++;
            m->delay = 0;
        }
        if (menu_input_cancel_pressed()) {
            m->step = 2;
            m->delay = 0;
            menu_widget_slots[34]->phase = 99;
            menu_widget_slots[34] = 0;
            menu_widget_slots[0] = ui_menu_item_group_spawn(3);
        }
        break;
    case 1:
        if (++m->delay > 10)
            m->step = 0;
        break;
    case 2:
        if (++m->delay > 16) {
            m->mode = 0;
            m->step = 0;
        }
        break;
    }
}

void equipment_character_select_tick(Obj *m)
{
    Player *pl = &player_table_entry2;
    int sel;
    switch (m->step) {
    case 0:
        if (menu_input_any_bank1_or_repeat(0xc00)) {
            if (equipment_character_cursor > 6)
                equipment_character_cursor -= 7;
            else
                equipment_character_cursor += 7;
            audio_play_player_sound(0, 5);
        }
        if (menu_input_any_bank1_or_repeat(0x2000)) {
            audio_play_player_sound(0, 6);
            if (equipment_character_cursor == 0)
                equipment_character_cursor = 6;
            else if (equipment_character_cursor == 7)
                equipment_character_cursor = 13;
            else
                equipment_character_cursor--;
        }
        if (menu_input_any_bank1_or_repeat(0x1000)) {
            audio_play_player_sound(0, 6);
            if (equipment_character_cursor == 6)
                equipment_character_cursor = 0;
            else if (equipment_character_cursor == 13)
                equipment_character_cursor = 7;
            else
                equipment_character_cursor++;
        }
        if (menu_input_confirm_pressed()) {
            if (equipment_character_cursor == 6) {
                if (save_hpl_level >= 1)
                    goto ok;
                return;
            }
            if (equipment_character_cursor == 13 && save_hpl_level != 2)
                return;
        ok:
            m->step++;
            m->delay = 0;
            ui_popup_variant_fade_spawn(equipment_character_cursor);
            return;
        }
        if (menu_input_cancel_pressed()) {
            m->mode = 0;
            m->step = 0;
            menu_widget_slots[35]->phase = 99;
            menu_widget_slots[35] = 0;
            menu_widget_slots[0] = ui_menu_item_group_spawn(3);
        }
        break;
    case 1:
        pl->scale.x = (float)(10 - m->delay) / 10.0f * pl->base_scale;
        pl->scale.y = (float)(10 - m->delay) / 10.0f * pl->base_scale;
        pl->scale.z = (float)(10 - m->delay) / 10.0f * pl->base_scale;
        if (++m->delay > 10) {
            m->step++;
            m->delay = 0;
            pl->equip[0].id = 0;
            pl->equip[1].id = 0;
            pl->equip[2].id = 0;
            pl->equip[3].id = 0;
            scene_object_set_visible(pl, 0);
        }
        break;
    case 2:
        if (++m->delay > 3)
            m->step++;
        break;
    case 3:
        m->step++;
        m->delay = 0;
        sel = equipment_character_cursor;
        pl->character = equipment_select_characters[sel];
        player_set_present_mask(4);
        stage_light_fog_apply_scene_mode(11, 0);
        player_character_archives_sync_all();
        pl->scale.x = pl->base_scale;
        pl->scale.y = pl->base_scale;
        pl->scale.z = pl->base_scale;
        player_init_present_slots();
        stage_light_fog_apply_scene_mode(11, 0);
        actor_set_matched_animation_pair(pl, pl->id,
                                         equipment_character_anim_pairs[pl->character].a,
                                         equipment_character_anim_pairs[pl->character].b);
        anim_channels_update_playback(pl);
        pl->scale.x = pl->base_scale;
        pl->scale.y = pl->base_scale;
        pl->scale.z = pl->base_scale;
        anim_blend_active_player_poses();
        anim_compose_all_player_channels();
        pl->palette = equipment_palette_cursor;
        player_palette_apply(pl->id);
        pl->position = equipment_preview_character_positions[pl->character];
        pl->rotation.y = equipment_preview_character_yaws[pl->character];
        scene_object_set_visible(pl, 0);
        break;
    case 4:
        if (++m->delay > 4) {
            m->step++;
            m->delay = 1;
            scene_object_set_visible(pl, 1);
            pl->scale.x = pl->base_scale * (float)m->delay / 10.0f;
            pl->scale.y = pl->base_scale * (float)m->delay / 10.0f;
            pl->scale.z = pl->base_scale * (float)m->delay / 10.0f;
        }
        break;
    case 5:
        if (m->delay <= 10) {
            pl->scale.x = pl->base_scale * (float)m->delay / 10.0f;
            pl->scale.y = pl->base_scale * (float)m->delay / 10.0f;
            pl->scale.z = pl->base_scale * (float)m->delay / 10.0f;
        }
        if (++m->delay > 10)
            m->step++;
        break;
    case 6:
        if (anim_channels_update_playback(pl)) {
            m->step = 0;
            actor_set_matched_animation_pair(pl, pl->id, 0, 0);
            pl->part_a->velocity.y = pl->part_a->velocity.z = 5.0f;
            pl->part_b->velocity.y = pl->part_b->velocity.z = 5.0f;
            pl->palette = equipment_palette_cursor;
            player_palette_apply(pl->id);
        }
        break;
    }
}

void equipment_palette_select_tick(Obj *m)
{
    Player *pl = &player_table_entry2;
    equipment_palette_cursor = menu_cursor_step_v_wrap_bank1(equipment_palette_cursor, 3);
    pl->palette = equipment_palette_cursor;
    player_palette_apply(pl->id);
    switch (m->step) {
    case 0:
        if (menu_input_cancel_pressed()) {
            m->mode = 0;
            m->step = 0;
            menu_widget_slots[36]->phase = 99;
            menu_widget_slots[36] = 0;
            menu_widget_slots[0] = ui_menu_item_group_spawn(3);
        }
        break;
    case 1:
        if (++m->delay > 10)
            m->step = 0;
        break;
    }
}

void equipment_preview_controller_tick(Obj *m)
{
    Player *pl = &player_table_entry2;
    int choice;
    Vec3 displacement;
    Vec3 position;
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 31 words (TU cost 67 vs 36) */
    switch (m->phase) {
    case 0:
        m->phase++;
        pl->palette = equipment_palette_cursor;
        player_palette_apply(pl->id);
        pl->position = equipment_preview_character_positions[pl->character];
        pl->rotation.y = equipment_preview_character_yaws[pl->character];
        actor_set_matched_animation_pair(pl, pl->id, 0, 0);
        pl->aim = menu_zero_rotation;
    case 1:
        if (menu_input_any_alt_press(0x800))
            pl->aim.y -= 0x400;
        pl->aim.y &= 0xffff;
        if (pl->aim.y > 0x8000 && pl->aim.y < 0xc000)
            pl->aim.y = 0xc000;
        if (menu_input_any_alt_press(0x400))
            pl->aim.y += 0x400;
        pl->aim.y &= 0xffff;
        if (pl->aim.y > 0x4000 && pl->aim.y < 0x8000)
            pl->aim.y = 0x4000;
        pl->aim.y &= 0xffff;
        if (!menu_input_any_alt_press(0xc00))
            heading_step_toward_angle(&pl->aim.y, 0, pl->aim.y, 0x400);
        if (menu_input_any_alt_press(0x2000))
            pl->aim.x -= 0x400;
        pl->aim.x &= 0xffff;
        if (pl->aim.x > 0x8000 && pl->aim.x < 0xf000)
            pl->aim.x = 0xf000;
        if (menu_input_any_alt_press(0x1000))
            pl->aim.x += 0x400;
        pl->aim.x &= 0xffff;
        if (pl->aim.x > 0x2000 && pl->aim.x < 0x8000)
            pl->aim.x = 0x2000;
        pl->aim.x &= 0xffff;
        if (!menu_input_any_alt_press(0x3000))
            heading_step_toward_angle(&pl->aim.x, 0, pl->aim.x, 0x400);
        pl->rotation.x = pl->aim.x;
        pl->rotation.y = pl->aim.y + equipment_preview_character_yaws[pl->character];
        displacement.x = 0.0f;
        displacement.y = -100.0f;
        displacement.z = 0.0f;
        vec3_rotate_by_euler_angles(&position, &pl->rotation, &displacement);
        position.y += 100.0f;
        vector3_add(&pl->position, &equipment_preview_character_positions[pl->character],
                    &position);
        choice = equipment_preview_cursor;
        switch (m->mode) {
        case 0:
            switch (m->step) {
            case 0:
                equipment_preview_cursor = menu_cursor_step_v_wrap_bank1(choice, 3);
                if (menu_input_confirm_pressed()) {
                    m->step++;
                    m->delay = 0;
                    menu_confirm_flash_spawn(equipment_preview_cursor);
                    return;
                }
                if (menu_input_cancel_or_back_pressed(equipment_preview_cursor, 3)) {
                    if (equipment_preview_cursor == 3) {
                        m->delay = 0;
                        m->step++;
                        menu_confirm_flash_spawn(equipment_preview_cursor);
                        return;
                    }
                    equipment_preview_cursor = 3;
                    return;
                }
                break;
            case 1:
                if (++m->delay > 10)
                    m->step++;
                break;
            case 2:
                switch (choice) {
                case 0:
                    m->mode++;
                    m->step = 0;
                    menu_widget_slots[0]->phase = 99;
                    menu_widget_slots[0] = 0;
                    menu_widget_slots[34] = equipment_spawn_panel();
                    break;
                case 1:
                    m->mode++;
                    m->step = 0;
                    menu_widget_slots[0]->phase = 99;
                    menu_widget_slots[0] = 0;
                    menu_widget_slots[35] = ui_popup_window_create();
                    break;
                case 2:
                    m->mode++;
                    m->step = 0;
                    menu_widget_slots[0]->phase = 99;
                    menu_widget_slots[0] = 0;
                    menu_widget_slots[36] = ui_popup_selection_cursor_spawn();
                    break;
                case 3:
                    m->phase = 99;
                    return;
                }
                break;
            }
            break;
        case 1:
            switch (choice) {
            case 0:
                equipment_slot_select_tick(m);
                break;
            case 1:
                equipment_character_select_tick(m);
                break;
            case 2:
                equipment_palette_select_tick(m);
                break;
            default:
                break;
            }
            break;
        }
        break;
    case 80:
        object_destroy_and_unlink(m);
        break;
    case 99:
        m->phase = 80;
        break;
    }
    if (equipment_slot_items[0] == 0)
        pl->equip[0].id = 0;
    else
        pl->equip[0].id = equipment_slot_options[0][equipment_slot_items[0] - 1];
    if (equipment_slot_items[1] == 0)
        pl->equip[2].id = 0;
    else
        pl->equip[2].id = equipment_slot_options[2][equipment_slot_items[1] - 1];
    if (equipment_slot_items[2] == 0)
        pl->equip[1].id = 0;
    else
        pl->equip[1].id = equipment_slot_options[1][equipment_slot_items[2] - 1];
    if (equipment_slot_items[3] == 0)
        pl->equip[3].id = 0;
    else
        pl->equip[3].id = equipment_slot_options[3][equipment_slot_items[3] - 1];
    item_refresh_player_slots(pl->id);
    if ((equipment_preview_cursor == 1 && m->step == 6 ? 1 : 0) != 1)
        anim_channels_update_playback(pl);
    anim_blend_active_player_poses();
    anim_compose_all_player_channels();
}

Obj *equipment_preview_controller_spawn(void)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 0)) != 0) {
        o->id = -1;
        o->callback = equipment_preview_controller_tick;
        return o;
    }
    return 0;
}

void equipment_menu_scene_update(void)
{
    int i, j, k;
    switch (scene_state.mode[5]) {
    case 0:
        scene_state.mode[5]++;
        j = 0;
        scene_state.mode[6] = j;
        item_catalog_build_list_category(0x200100);
        k = 0;
        equipment_slot_option_counts[0] = 0;
        equipment_slot_option_counts[1] = 0;
        equipment_slot_option_counts[2] = 0;
        equipment_slot_option_counts[3] = 0;
        for (; k < 4; k++)
            for (j = 0; j < 8; j++)
                equipment_slot_options[k][j] = 0;
        for (i = 0; i < item_list_count; i++)
            for (j = 0; j < 8; j++)
                for (k = 0; k < 4; k++)
                    if (item_list_ids[i] + 1 ==
                        ((unsigned char)equipment_slot_item_choices[k][j])) {
                        equipment_slot_options[k][equipment_slot_option_counts[k]] =
                            ((unsigned char)equipment_slot_item_choices[k][j]);
                        if (equipment_slot_options[k][equipment_slot_option_counts[k]])
                            equipment_slot_option_counts[k]++;
                    }
        item_catalog_build_list_category(0x8100);
        equipment_slot_items[0] = 0;
        if (item_list_count)
            for (i = 0; i < equipment_slot_option_counts[0]; i++)
                if (equipment_slot_options[0][i] == item_list_ids[0] + 1)
                    equipment_slot_items[0] = i + 1;
        item_catalog_build_list_category(0x10100);
        equipment_slot_items[1] = 0;
        if (item_list_count)
            for (i = 0; i < equipment_slot_option_counts[2]; i++)
                if (equipment_slot_options[2][i] == item_list_ids[0] + 1)
                    equipment_slot_items[1] = i + 1;
        item_catalog_build_list_category(0x20100);
        equipment_slot_items[2] = 0;
        if (item_list_count)
            for (i = 0; i < equipment_slot_option_counts[1]; i++)
                if (equipment_slot_options[1][i] == item_list_ids[0] + 1)
                    equipment_slot_items[2] = i + 1;
        item_catalog_build_list_category(0x40100);
        equipment_slot_items[3] = 0;
        if (item_list_count)
            for (i = 0; i < equipment_slot_option_counts[3]; i++)
                if (equipment_slot_options[3][i] == item_list_ids[0] + 1)
                    equipment_slot_items[3] = i + 1;
        for (i = 0; i < 192; i++) {
            item_status_flags[i] &= ~0x40;
            item_status_flags[i] &= ~0x80;
            item_status_flags[i] &= ~0x100;
            item_status_flags[i] &= ~0x200;
        }
        equipment_menu_hud_enter();
        break;
    case 1:
        switch (scene_state.mode[6]) {
        case 0:
            scene_state.mode[6]++;
            menu_widget_slots[32] = equipment_preview_controller_spawn();
            break;
        case 1:
            if (menu_widget_slots[32]->phase == 99) {
                scene_state.mode[5]++;
                scene_state.mode[6] = 0;
            }
            break;
        }
        break;
    case 2:
        switch (scene_state.mode[6]) {
        case 0:
            scene_state.mode[6]++;
            if (equipment_slot_items[0] == 0 && equipment_slot_items[1] == 0 &&
                equipment_slot_items[2] == 0 && equipment_slot_items[3] == 0) {
                scene_state.mode[6] = 2;
                return;
            }
            menu_widget_slots[34] = equipment_spawn_unlock_prompt();
            break;
        case 1:
            if (menu_widget_slots[34]->phase == 99) {
                scene_state.mode[6]++;
                menu_widget_slots[34] = 0;
            }
            break;
        case 2:
            equipment_menu_hud_exit();
            shop_scene_begin_open();
            break;
        }
        break;
    }
}

void equipment_menu_hud_enter(void)
{
    player_table[2].visible = 1;
    player_table[0].present = 0;
    menu_widget_slots[7]->phase = 30;
    menu_widget_slots[8]->phase = 30;
    menu_widget_slots[11] = equipment_spawn_prompt_backdrop();
    equipment_preview_cursor = 0;
    menu_widget_slots[0] = ui_menu_item_group_spawn(3);
    menu_screen_id = 5;
    menu_widget_slots[1] = ui_slide_banner_spawn();
    menu_widget_slots[14]->phase = 50;
}

void equipment_menu_hud_exit(void)
{
    player_table[2].visible = 0;
    player_table[0].present = 1;
    menu_widget_slots[7]->phase = 20;
    menu_widget_slots[8]->phase = 20;
    menu_widget_slots[11]->phase = 99;
    menu_widget_slots[11] = 0;
    menu_widget_slots[0]->phase = 99;
    menu_widget_slots[0] = 0;
    menu_widget_slots[1]->phase = 99;
    menu_widget_slots[1] = 0;
    menu_widget_slots[14]->phase = 40;
}
