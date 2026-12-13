/* @unit 0c10740c-0c108028 @fill 00 -extra=a=400 */
#include "ps2_object.h"
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
/* Mini-game round scripts: the kind 0/1/2 prize and question rounds, the closing choice dialog and the round controller. */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))

typedef ModelBlend Model;
typedef struct Kind2Object {
    char pad0[20];
    signed char state, phase, step;
    char pad17[7];
    short left, wait;
} Kind2Object;
typedef ModelPart Kind0Model;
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
    signed char phase, subphase, step;
    char pad17[5];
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
    Kind0Model *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};
typedef struct {
    char pad0[2];
    signed char choice;
    char pad3[17];
    signed char state;
} Widget;
typedef struct DialogObject {
    char pad0[20];
    signed char state, phase, step;
    char pad17[9];
    short choice, wait;
} DialogObject;
extern Widget
    *menu_widget_slots[]; /* round controller block; slot 29 is the round-control widget */
extern GamePlayer player_table[];
extern int shop_mix_special_effect_index;
extern int shop_mix_result_last_index;
extern int shop_mix_result_items[];
extern int shop_mix_slot_items[];
extern int item_name_strings[];
extern int item_status_flags[];
extern const int quiz_intro_messages[];
extern void audio_voice_play_announcer(int, int);
extern int shop_mix_slot_item1[], shop_mix_slot_item2[];
extern Widget *quiz_prompt_widget;
extern int shop_mix_result_kind;
extern int shop_mix_success_boost_state;
extern int shop_mix_special_recipe_hit;
extern int minigame_quiz_intro_seen;
extern int item_inventory_new_item_flag;
extern int shop_mix_result_flags;
extern int shop_mix_slot_items[];
extern Obj *minigame_panel_widget;
typedef struct QuizObject {
    char pad0[20];
    signed char state, phase, step, question;
    char pad24[4];
    short count, pad30, wait;
} QuizObject;
extern int minigame_quiz_active;
#define FLAG_CF0 minigame_quiz_active
#define FLAG_CE0 item_inventory_new_item_flag
#define FLAG_CFC shop_mix_result_flags
#define CTRL ((char *)menu_widget_slots)
#define SLOT_ID shop_mix_slot_items
#define GAME_KIND shop_mix_result_kind
#define DEMO_TEXT quiz_intro_messages
#define BUTTONS 0x3fcf
#define LIMB_SIZE(v)                                                                \
    (player_table[0].models[0]->blend94 = player_table[0].models[0]->blend98 = (v), \
     ((Model *)player_table[0].models[1])->blend94 =                                \
         ((Model *)player_table[0].models[1])->blend98 = (v))
#define DIALOG_SLOT menu_widget_slots[29]
extern int rand(void);
extern void object_destroy_and_unlink(void *);
extern void *object_create_with_initializer(int, int, int);
extern void audio_voice_play_announcer(int, int);
extern void adxt_ramp_preset_zero_to_one(int, int);
extern void adxt_ramp_preset_one_to_zero(int, int);
extern int mode_menu_find_pad_pressed(int);
extern int menu_input_confirm_pressed(void);
extern int menu_input_cancel_pressed(void);
extern int menu_cursor_step_v_clamp_bank0(int, int);
extern void shop_item_mix_execute(int, int, int);
extern void menu_actor_set_mode(int);
extern void ui_text_box_set_message(int, ...);
extern void ui_text_box_force_message(int, ...);
extern Widget *ui_text_box_spawn(void);
extern int ui_text_box_get_state(void);
extern void ui_prompt_cursor_spawn_sfx(void);
extern void *menu_confirm_flash_spawn_variant(int);
extern Widget *menu_confirm_offset_marker_spawn(void);
extern void item_recipe_mark_discovered(int, int, int, int);
extern int item_catalog_count_by_category(int);

void minigame_kind2_prize_script(Kind2Object *e)
{
    GamePlayer *players = player_table;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->step = 0;
    case 1:
        switch (e->step) {
        case 0:
            e->step++;
            if (shop_mix_special_effect_index == 7)
                ui_text_box_set_message(77);
            else {
                switch (shop_mix_result_last_index) {
                case 0:
                    ui_text_box_set_message(77);
                    break;
                case 1:
                    ui_text_box_set_message(78);
                    break;
                case 2:
                    ui_text_box_set_message(79);
                    break;
                }
            }
            menu_actor_set_mode(6);
            ((Model *)players[0].model)->blend94 = ((Model *)players[0].model)->blend98 = 8.0f;
            ((Model *)players[0].anim2)->blend94 = ((Model *)players[0].anim2)->blend98 = 8.0f;
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->step++;
                e->wait = 0;
            }
            break;
        case 2:
            if (++e->wait > 210) {
                e->step++;
                ui_prompt_cursor_spawn_sfx();
                adxt_ramp_preset_zero_to_one(120, 1);
                return;
            }
            break;
        case 3:
            if (mode_menu_find_pad_pressed(0x3fcf))
                e->phase++;
            break;
        }
        break;
    case 2:
        e->phase++;
        e->left = shop_mix_result_last_index;
    case 3:
        e->phase++;
        e->step = 0;
        item_recipe_mark_discovered(shop_mix_result_items[shop_mix_result_last_index - e->left],
                                    shop_mix_slot_items[0], shop_mix_slot_items[1],
                                    shop_mix_slot_items[2]);
    case 4:
        switch (e->step) {
        case 0:
            e->step++;
            ui_text_box_force_message(
                66, item_name_strings[shop_mix_result_items[shop_mix_result_last_index - e->left]]);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->step++;
                ui_prompt_cursor_spawn_sfx();
                return;
            }
            break;
        case 2:
            if (!mode_menu_find_pad_pressed(0x3fcf))
                break;
            minigame_panel_widget->timer = shop_mix_result_last_index - e->left + 1;
            if (e->left == 0)
                e->state++;
            else {
                e->left--;
                e->phase = 3;
            }
            break;
        }
        break;
    }
}

void minigame_quiz_script_tick(QuizObject *e)
{
    void (*close_text)(void) = ui_prompt_cursor_spawn_sfx;
    GamePlayer *players = player_table;
    int (*text_status)(void) = ui_text_box_get_state;
    int buttons = 0x3fcf;
    int (*pad_pressed)(int) = mode_menu_find_pad_pressed;
    void (*show_question)(int, ...) = ui_text_box_set_message;
    int reset = 0;
    if (0U) {
        mode_menu_find_pad_pressed(buttons);
        pad_pressed = mode_menu_find_pad_pressed;
        pad_pressed(0);
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->step = reset;
        /* fall through */
    case 1:
        switch (e->step) {
        case 0:
            e->step++;
            ui_text_box_force_message(quiz_intro_messages[rand() % 2]);
            menu_actor_set_mode(4);
            ((Model *)players[0].model)->blend94 = ((Model *)players[0].model)->blend98 = 8.0f;
            ((Model *)players[0].anim2)->blend94 = ((Model *)players[0].anim2)->blend98 = 8.0f;
            break;
        case 1:
            if (text_status() < 0) {
                e->step++;
                e->wait = reset;
            }
            break;
        case 2:
            if (++e->wait > 210) {
                e->step++;
                close_text();
                adxt_ramp_preset_zero_to_one(120, 1);
                return;
            }
            break;
        case 3:
            if (pad_pressed(buttons)) {
                e->phase++;
                minigame_quiz_active = 1;
                /* Use the handle cell's 32-bit value for the short-field store. */
                ((ObjectHead *)*(unsigned int *)&minigame_panel_widget)->timer = 1;
                return;
            }
            break;
        }
        break;
    case 2:
        e->phase++;
        e->step = reset;
        /* fall through */
    case 3:
        switch (e->step) {
        case 0:
            if (shop_mix_success_boost_state == 1) {
                shop_mix_success_boost_state = 2;
                shop_mix_slot_item2[0] = -1;
                e->step++;
            } else {
                e->phase++;
            }
            break;
        default:
            break;
        case 1:
            e->step++;
            e->question = reset;
            /* fall through */
        case 2:
            switch (e->question) {
            case 0:
                e->question++;
                show_question(53);
                break;
            case 1:
                if (text_status() < 0) {
                    e->question++;
                    close_text();
                }
                break;
            case 2:
                if (pad_pressed(buttons))
                    e->step++;
                break;
            }
            break;
        case 3:
            if (((QuizObject *)*(int *)&minigame_panel_widget)->state == 1) {
                e->state = 0;
                minigame_quiz_active = 0;
                quiz_prompt_widget->state = 99;
                quiz_prompt_widget = 0;
                shop_item_mix_execute(shop_mix_slot_items[0], shop_mix_slot_item1[0],
                                      shop_mix_slot_item2[0]);
                return;
            }
            break;
        }
        break;
    case 4:
        if (shop_mix_special_recipe_hit == 1) {
            e->phase++;
            return;
        }
        e->phase = 7;
        break;
    case 5:
        e->phase++;
        e->step = reset;
        /* fall through */
    case 6:
        switch (e->step) {
        case 0:
            e->step++;
            show_question(72);
            break;
        case 1:
            if (text_status() < 0) {
                e->step++;
                close_text();
            }
            break;
        case 2:
            if (pad_pressed(buttons))
                e->phase++;
            break;
        }
        break;
    case 7:
        e->phase++;
        e->step = reset;
        /* fall through */
    case 8:
        switch (e->step) {
        case 0:
            e->step++;
            if (minigame_quiz_intro_seen == 1) {
                if (rand() % 2)
                    show_question(74);
                else
                    show_question(75);
            } else {
                minigame_quiz_intro_seen = 1;
                show_question(73);
            }
            break;
        case 1:
            if (text_status() < 0) {
                e->step++;
                close_text();
            }
            break;
        case 2:
            if (pad_pressed(buttons))
                e->phase++;
            break;
        }
        break;
    case 9:
        e->phase++;
        e->step = reset;
        break;
    case 10:
        switch (e->step) {
        case 0:
            e->step++;
            audio_voice_play_announcer(30, 0);
            show_question(76);
            break;
        case 1:
            if (text_status() < 0) {
                e->step++;
                close_text();
            }
            break;
        case 2:
            if (pad_pressed(buttons))
                e->phase++;
            break;
        }
        break;
    case 11:
        e->state++;
        break;
    }
}

void minigame_kind0_prize_script(Obj *e)
{
    int found;
    switch (e->subphase) {
    case 0:
        e->subphase++;
        e->step = 0;
    case 1:
        switch (e->step) {
        case 0:
            e->step++;
            found = 0;
            if (shop_mix_result_items[0] != -1) {
                if ((item_status_flags[shop_mix_result_items[0]] & 0x40000))
                    found = 1;
            }
            if (shop_mix_result_items[1] != -1) {
                if ((item_status_flags[shop_mix_result_items[1]] & 0x40000))
                    found |= 1;
            }
            if (shop_mix_result_items[2] != -1) {
                if ((item_status_flags[shop_mix_result_items[2]] & 0x40000))
                    found |= 1;
            }
            if (found)
                ui_text_box_set_message(64);
            else
                ui_text_box_set_message(65);
            menu_actor_set_mode(5);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->step++;
                e->delay = 0;
            }
            break;
        case 2:
            if (++e->delay > 210) {
                e->step++;
                ui_prompt_cursor_spawn_sfx();
                adxt_ramp_preset_zero_to_one(120, 1);
                return;
            }
            break;
        case 3:
            if (mode_menu_find_pad_pressed(16335))
                e->subphase++;
            break;
        }
        break;
    case 2:
        e->subphase++;
        e->frame = shop_mix_result_last_index;
    case 3:
        e->subphase++;
        e->step = 0;
        item_recipe_mark_discovered(shop_mix_result_items[shop_mix_result_last_index - e->frame],
                                    shop_mix_slot_items[0], shop_mix_slot_items[1],
                                    shop_mix_slot_items[2]);
    case 4:
        switch (e->step) {
        case 0:
            e->step++;
            ui_text_box_force_message(
                66,
                item_name_strings[shop_mix_result_items[shop_mix_result_last_index - e->frame]]);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->step++;
                ui_prompt_cursor_spawn_sfx();
                return;
            }
            break;
        case 2:
            if (!mode_menu_find_pad_pressed(16335))
                break;
            minigame_panel_widget->timer = shop_mix_result_last_index - e->frame + 1;
            if (e->frame == 0)
                e->phase++;
            else {
                e->frame--;
                e->subphase = 3;
            }
            break;
        }
        break;
    }
}

void round_end_choice_dialog_tick(DialogObject *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->step = 0;
        if (item_catalog_count_by_category(259) < 2) {
            e->phase = 2;
            break;
        }
    case 1:
        switch (e->step) {
        case 0:
            e->step++;
            ui_text_box_set_message(67);
            FLAG_CF0 = 1;
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->step++;
                DIALOG_SLOT = menu_confirm_offset_marker_spawn();
                e->choice = 0;
                DIALOG_SLOT->choice = e->choice;
            }
            break;
        case 2:
            e->choice = menu_cursor_step_v_clamp_bank0(e->choice, 1);
            DIALOG_SLOT->choice = e->choice;
            if (menu_input_cancel_pressed()) {
                e->step++;
                e->choice = 1;
                e->wait = 0;
                DIALOG_SLOT->choice = e->choice;
                menu_confirm_flash_spawn_variant(e->choice);
                return;
            }
            if (menu_input_confirm_pressed()) {
                e->step++;
                e->wait = 0;
                menu_confirm_flash_spawn_variant(e->choice);
                return;
            }
            break;
        case 3:
            if (++e->wait > 10)
                e->step++;
            break;
        case 4:
            DIALOG_SLOT->state = 99;
            DIALOG_SLOT = 0;
            switch (e->choice) {
            case 0:
                e->state = 98;
                break;
            case 1:
                e->phase++;
                break;
            }
            break;
        }
        break;
    case 2:
        e->phase++;
        e->step = 0;
    case 3:
        switch (e->step) {
        case 0:
            e->step++;
            if (FLAG_CE0 && FLAG_CFC)
                ui_text_box_set_message(68);
            else
                ui_text_box_set_message(69);
            break;
        case 1:
            if (ui_text_box_get_state() < 0) {
                e->step++;
                ui_prompt_cursor_spawn_sfx();
                return;
            }
            break;
        case 2:
            if (mode_menu_find_pad_pressed(0x3fcf))
                e->state = 99;
            break;
        }
        break;
    }
}

void minigame_result_dialog_tick(QuizObject *e)
{
    signed char *flag = (signed char *)e + 0x41c;
    switch (e->state) {
    case 0:
        e->state++;
        e->count = 0;
        adxt_ramp_preset_one_to_zero(40, 1);
        *flag = 0;
        menu_widget_slots[8]->state = 10;
        break;
    case 1:
        if (++e->count > 700)
            e->state++;
        break;
    case 2:
        e->state++;
        e->phase = 0;
        ui_text_box_set_message(-1);
        menu_widget_slots[3] = ui_text_box_spawn();
        break;
    case 3:
        switch (shop_mix_result_kind) {
        case 0:
            minigame_kind0_prize_script((Obj *)e);
            return;
        case 1:
            minigame_quiz_script_tick(e);
            return;
        case 2:
            minigame_kind2_prize_script((Kind2Object *)e);
            return;
        default:
            break;
        }
        break;
    case 4:
        e->state++;
        e->phase = 0;
    case 5:
        round_end_choice_dialog_tick((DialogObject *)e);
        break;
    case 80:
        menu_widget_slots[3]->state = 99;
        menu_widget_slots[3] = 0;
        shop_mix_slot_items[0] = -1;
        shop_mix_slot_items[1] = -1;
        shop_mix_slot_items[2] = -1;
        object_destroy_and_unlink(e);
        return;
    case 98:
        e->state = 80;
        break;
    case 99:
        e->state = 80;
        break;
    }
}

void *minigame_result_dialog_create(void)
{
    char *o;

    if ((o = object_create_with_initializer(5, 0, 0)) != 0) {
        o[1] = -1;
        *(void (**)(QuizObject *))(o + 4) = minigame_result_dialog_tick;
        return o;
    }
    return 0;
}
