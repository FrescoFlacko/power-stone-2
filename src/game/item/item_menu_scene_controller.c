/* @unit 0c10eef0-0c10f674 @fill 00 -extra=a=400 */
#include "ps2_item.h"
typedef struct MenuObject {
    signed char pad0;
    signed char copy;
    char pad2[2];
    int callback;
    char pad8[12];
    signed char phase;
    signed char subphase;
    char pad16[6];
    short timer;
    short frame;
    char pad20[2];
    short index;
} MenuObject;


typedef struct {
    char pad0[4];
    unsigned char mode[7];
    char padB[15];
    short timer[2];
} MenuIntroState;

typedef ItemInfo ItemCatalogEntry;

extern MenuObject *menu_widget_slots[];
extern MenuIntroState scene_state;
extern int item_menu_category_cursor;
extern int item_menu_category_previous_cursor;
extern int menu_screen_id;
extern int item_menu_page_slots[];
extern int item_menu_page_previous_slots[];
extern int item_menu_category_last_index[];
extern int item_list_ids[];
extern int item_stock_counts[];
extern int item_status_flags[];
extern ItemCatalogEntry item_definitions[];
extern int shop_mix_slot_items[];
#define shop_mix_slot_items ((char *)shop_mix_slot_items) /* this unit's view */
extern int shop_menu_selection;
#define shop_menu_selection ((char *)&shop_menu_selection) /* this unit's view */

extern void shop_scene_begin_open(void);
extern void item_menu_page_turn_create(int);
extern MenuObject *item_menu_prompt_dialog_create(int, int);
extern void adxt_play_track_from_entry(int, int);
extern void adxt_ramp_preset_one_to_zero(int, int);
extern void audio_play_player_sound(int, int);
extern void audio_voice_play_announcer(int, int);
extern int item_catalog_count_by_category(int);
extern MenuObject *item_menu_page_controller_create(void);
extern void *menu_confirm_flash_spawn(int);
extern int menu_input_any_bank0_or_repeat(int);
extern int menu_input_cancel_or_back_pressed(int, int);
extern int mode_menu_find_pad_pressed(int);
extern MenuObject *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(MenuObject *);
extern MenuObject *ui_slide_banner_spawn(void);
extern MenuObject *ui_menu_item_group_spawn(int);

void item_menu_cursor_tick(MenuObject *p);
MenuObject *item_menu_cursor_spawn(void);
void item_menu_scene_tick(void);
void menu_objects_init(void);
void menu_objects_release(void);

#define WIDGETS menu_widget_slots
#define INTRO scene_state
#define CODE_CUR item_menu_category_cursor
#define CODE_LAST item_menu_category_previous_cursor
#define CODE_VAL item_menu_page_slots
#define CODE_OLD item_menu_page_previous_slots
#define CODE_MAX item_menu_category_last_index
#define LIST item_list_ids
#define STOCK item_stock_counts
#define UNLOCKS item_status_flags

void item_menu_cursor_tick(MenuObject *p)
{
    int item;
    switch (p->phase) {
    case 0:
        if (WIDGETS[14]->phase == 22) {
            ++p->phase;
            WIDGETS[15] = item_menu_page_controller_create();
        }
        break;
    case 1:
        ++p->phase;
        break;
    case 2:
        if (menu_input_any_bank0_or_repeat(0x2000)) {
            audio_play_player_sound(0, 6);
            CODE_LAST = CODE_CUR;
            CODE_CUR--;
            if (CODE_CUR < 0)
                CODE_CUR = 4;
        }
        if (menu_input_any_bank0_or_repeat(0x1000)) {
            audio_play_player_sound(0, 6);
            CODE_LAST = CODE_CUR;
            CODE_CUR++;
            if (CODE_CUR > 4)
                CODE_CUR = 0;
        }
        if (menu_input_any_bank0_or_repeat(0x3000))
            if (CODE_CUR < 4) {
                audio_voice_play_announcer(19, 0);
                p->phase = 10;
                CODE_OLD[CODE_CUR] = CODE_VAL[CODE_CUR];
                if (CODE_VAL[CODE_CUR] < 0)
                    CODE_VAL[CODE_CUR] = CODE_MAX[CODE_CUR];
                if (CODE_VAL[CODE_CUR] > CODE_MAX[CODE_CUR])
                    CODE_VAL[CODE_CUR] = 0;
                if (menu_input_any_bank0_or_repeat(0x2000))
                    item_menu_page_turn_create(0);
                else
                    item_menu_page_turn_create(1);
                return;
            }
        if (p->frame > 0)
            p->frame--;
        if (p->frame == 0)
            if (CODE_CUR < 4) {
                if (menu_input_any_bank0_or_repeat(0x800))
                    if (CODE_MAX[CODE_CUR] >= 1) {
                        audio_voice_play_announcer(19, 0);
                        p->phase = 10;
                        CODE_OLD[CODE_CUR] = CODE_VAL[CODE_CUR];
                        CODE_VAL[CODE_CUR]--;
                        if (CODE_VAL[CODE_CUR] < 0) {
                            CODE_VAL[CODE_CUR] = CODE_MAX[CODE_CUR];
                            item_menu_page_turn_create(1);
                        } else {
                            item_menu_page_turn_create(0);
                        }
                        return;
                    }
                if (menu_input_any_bank0_or_repeat(0x400))
                    if (CODE_MAX[CODE_CUR] >= 1) {
                        audio_voice_play_announcer(19, 0);
                        p->phase = 10;
                        CODE_OLD[CODE_CUR] = CODE_VAL[CODE_CUR];
                        CODE_VAL[CODE_CUR]++;
                        if (CODE_VAL[CODE_CUR] > CODE_MAX[CODE_CUR]) {
                            CODE_VAL[CODE_CUR] = 0;
                            item_menu_page_turn_create(0);
                        } else {
                            item_menu_page_turn_create(1);
                        }
                        return;
                    }
                if (menu_input_any_bank0_or_repeat(8))
                    if (CODE_MAX[CODE_CUR] >= 1) {
                        audio_voice_play_announcer(19, 0);
                        p->phase = 10;
                        CODE_OLD[CODE_CUR] = CODE_VAL[CODE_CUR];
                        if (CODE_VAL[CODE_CUR] == 0) {
                            CODE_VAL[CODE_CUR] = CODE_MAX[CODE_CUR];
                            item_menu_page_turn_create(1);
                        } else {
                            CODE_VAL[CODE_CUR] -= 10;
                            if (CODE_VAL[CODE_CUR] < 0)
                                CODE_VAL[CODE_CUR] = 0;
                            item_menu_page_turn_create(0);
                        }
                        return;
                    }
                if (menu_input_any_bank0_or_repeat(4))
                    if (CODE_MAX[CODE_CUR] >= 1) {
                        audio_voice_play_announcer(19, 0);
                        p->phase = 10;
                        CODE_OLD[CODE_CUR] = CODE_VAL[CODE_CUR];
                        if (CODE_VAL[CODE_CUR] == CODE_MAX[CODE_CUR]) {
                            CODE_VAL[CODE_CUR] = 0;
                            item_menu_page_turn_create(0);
                        } else {
                            CODE_VAL[CODE_CUR] += 10;
                            if (CODE_VAL[CODE_CUR] > CODE_MAX[CODE_CUR])
                                CODE_VAL[CODE_CUR] = CODE_MAX[CODE_CUR];
                            item_menu_page_turn_create(1);
                        }
                        return;
                    }
            }
        if (mode_menu_find_pad_pressed(0x101)) {
            switch (CODE_CUR) {
            case 0:
                item = CODE_VAL[CODE_CUR];
                item = LIST[item];
                switch (item_definitions[item + 1].kind) {
                case 2:
                    break;
                default:
                    if (item > 120)
                        break;
                    audio_play_player_sound(0, 3);
                    p->phase = 20;
                    return;
                }
                break;
            default:
                break;
            case 4:
                audio_play_player_sound(0, 3);
                ++p->phase;
                return;
            }
        }
        if (menu_input_cancel_or_back_pressed(CODE_CUR, 4)) {
            if (CODE_CUR >= 4) {
                ++p->phase;
                return;
            } else {
                CODE_LAST = CODE_CUR;
                CODE_CUR = 4;
            }
        }
        break;
    case 3:
        ++p->phase;
        p->timer = 0;
        menu_confirm_flash_spawn(CODE_CUR);
    case 4:
        if (++p->timer > 10) {
            WIDGETS[15]->phase = 99;
            WIDGETS[15] = 0;
            p->phase = 99;
        }
        break;
    case 10:
        ++p->phase;
        p->subphase = 0;
    case 11:
        switch (p->subphase) {
        case 0:
            ++p->subphase;
            p->timer = 0;
            WIDGETS[15]->phase = 99;
            WIDGETS[15] = 0;
        case 1:
            if (++p->timer > 24) {
                ++p->subphase;
                p->frame = 15;
            }
            break;
        case 2:
            WIDGETS[15] = item_menu_page_controller_create();
            p->phase = 2;
            p->subphase = 0;
            break;
        }
        break;
    case 20:
        ++p->phase;
        p->subphase = 0;
    case 21:
        switch (p->subphase) {
        case 0:
            ++p->subphase;
            item = CODE_VAL[CODE_CUR];
            item = LIST[item];
            if (item_catalog_count_by_category(0x4000) >= 5) {
                if (!(UNLOCKS[item] & 32)) {
                    WIDGETS[34] = item_menu_prompt_dialog_create(2, item);
                    break;
                }
            }
            if (STOCK[item] < 1) {
                WIDGETS[34] = item_menu_prompt_dialog_create(3, item);
            } else if (UNLOCKS[item] & 32) {
                WIDGETS[34] = item_menu_prompt_dialog_create(1, item);
            } else {
                WIDGETS[34] = item_menu_prompt_dialog_create(0, item);
            }
            break;
        case 1:
            if (WIDGETS[34]->phase == 99)
                ++p->subphase;
            break;
        case 2:
            p->phase = 2;
            return;
        }
        break;
    case 80:
        object_destroy_and_unlink(p);
        break;
    case 99:
        p->phase = 80;
        p->index = 0;
        break;
    }
}

MenuObject *item_menu_cursor_spawn(void)
{
    MenuObject *t0;
    if ((t0 = object_create_with_initializer(5, 0, 0)) != 0) {
        t0->copy = -1;
        t0->callback = (int)item_menu_cursor_tick;
        return t0;
    }
    return 0;
}

void item_menu_scene_tick(void)
{
    switch (INTRO.mode[5]) {
    case 0:
        ++INTRO.mode[5];
        INTRO.mode[6] = 0;
        menu_objects_init();
        break;
    case 1:
        switch (INTRO.mode[6]) {
        case 0:
            ++INTRO.mode[6];
            INTRO.timer[0] = 0;
            adxt_ramp_preset_one_to_zero(40, 1);
            WIDGETS[32] = item_menu_cursor_spawn();
            break;
        case 1:
            if (INTRO.timer[0] < 50)
                INTRO.timer[0]++;
            if (INTRO.timer[0] == 42)
                adxt_play_track_from_entry(28, 1);
            if (WIDGETS[32]->phase == 99) {
                ++INTRO.mode[6];
                INTRO.timer[0] = 0;
                adxt_ramp_preset_one_to_zero(40, 1);
                WIDGETS[14]->phase = 30;
                menu_objects_release();
            }
            break;
        case 2:
            if (INTRO.timer[0] < 50)
                INTRO.timer[0]++;
            if (INTRO.timer[0] == 42) {
                ++INTRO.mode[5];
                adxt_play_track_from_entry(24, 1);
            }
            break;
        }
        break;
    case 2:
        shop_scene_begin_open();
        break;
    }
}

void menu_objects_init(void)
{
    int *b = (int *)(shop_menu_selection - 0xab0);
    int i;
    int *a = (int *)(shop_mix_slot_items - 0x4c);
    for (i = 0; i < 5; i++) {
        a[i] = 0;
        b[i] = -1;
    }
    WIDGETS[14]->phase = 20;
    menu_screen_id = 4;
    WIDGETS[1] = ui_slide_banner_spawn();
    CODE_CUR = 0;
    WIDGETS[0] = ui_menu_item_group_spawn(2);
}

void menu_objects_release(void)
{
    MenuObject **slot;
    slot = &WIDGETS[1];
    (*slot)->phase = 99;
    *slot = 0;
    slot = &WIDGETS[0];
    (*slot)->phase = 99;
    *slot = 0;
}
