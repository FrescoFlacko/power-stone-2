/* @unit 0c113198-0c113800 @fill 00 -extra=a=400 */
#include "ps2_math.h"
extern char equipment_popup_poses[];
/* Equipment screen: the main panel slides in, shows the four equipped slots (each slot's picture from its
   own item table), keeps the selection cursor on the selected slot, and slides out; the screen's creator;
   and the confirmation pop-up that blends between two 16-byte poses. */
typedef struct EquipPart {
    signed char visible;
    char pad01[0x6c - 1];
    float x, y; /* 0x6c */
    char pad74[0x90 - 0x74];
    float speed; /* 0x90 */
} EquipPart;
typedef struct Screen {
    char pad00;
    signed char slot; /* 0x01 */
    signed char choice; /* 0x02 */
    char pad03;
    void *update; /* 0x04 */
    char pad08[20 - 8];
    signed char phase; /* 0x14 */
    char pad15[28 - 21];
    short timer; /* 0x1c */
    short accept; /* 0x1e */
    char pad20[168 - 32];
    signed char active; /* 0xa8 */
    signed char kind; /* 0xa9 */
    char padaa[2];
    short depth; /* 0xac */
    char padae[176 - 174];
    char pose[196 - 176]; /* 0xb0: interpolated pose */
    EquipPart *part[10]; /* 0xc4 */
} Screen;
extern int equipment_slot_items[4]; /* equipped item per slot, 0: empty */
#define EQUIPPED equipment_slot_items
extern int equipment_slot_cursor;
extern int equipment_slot_options[4][8];
extern int equipment_slot_options_charms[];
extern int equipment_slot_options_armour[];
extern int equipment_slot_options_items[];
#define SELECTED equipment_slot_cursor
#define WEAPONS equipment_slot_options[0]
#define ARMOUR equipment_slot_options_armour
#define CHARMS equipment_slot_options_charms
#define ITEMS equipment_slot_options_items
#define POPUP_POSES (equipment_popup_poses) /* two 16-byte poses */
extern int common_model_bank; /* equipment sprite bank */
void *object_create_with_initializer(int, int, int);
int model_bank_bind_single_part(EquipPart *, int, int, int);
void ui_model_init_tile_uv(EquipPart *, int, int, int);
void ui_object_apply_perspective_scale(Screen *);
void object_destroy_and_unlink(Screen *);
void interp_float4_linear(char *out, char *from, char *to, int t, int n, int mode);

/* the four slot pictures */
#define REFRESH_SLOTS()                                                                        \
    model_bank_bind_single_part(s->part[1], 6, 12, common_model_bank);                         \
    if (EQUIPPED[0])                                                                           \
        ui_model_init_tile_uv(s->part[1], WEAPONS[EQUIPPED[0] - 1] - 1, 0, common_model_bank); \
    model_bank_bind_single_part(s->part[2], 7, 12, common_model_bank);                         \
    if (EQUIPPED[1])                                                                           \
        ui_model_init_tile_uv(s->part[2], ARMOUR[EQUIPPED[1] - 1] - 1, 0, common_model_bank);  \
    model_bank_bind_single_part(s->part[3], 8, 12, common_model_bank);                         \
    if (EQUIPPED[2])                                                                           \
        ui_model_init_tile_uv(s->part[3], CHARMS[EQUIPPED[2] - 1] - 1, 0, common_model_bank);  \
    model_bank_bind_single_part(s->part[4], 9, 12, common_model_bank);                         \
    if (EQUIPPED[3])                                                                           \
    ui_model_init_tile_uv(s->part[4], ITEMS[EQUIPPED[3] - 1] - 1, 0, common_model_bank)
/* the two cursor halves follow the selected slot */
#define PLACE_CURSOR()                 \
    switch (SELECTED) {                \
    case 0:                            \
        s->part[6]->y = s->part[1]->y; \
        s->part[7]->y = s->part[1]->y; \
        break;                         \
    case 1:                            \
        s->part[6]->y = s->part[2]->y; \
        s->part[7]->y = s->part[2]->y; \
        break;                         \
    case 2:                            \
        s->part[6]->y = s->part[3]->y; \
        s->part[7]->y = s->part[3]->y; \
        break;                         \
    case 3:                            \
        s->part[6]->y = s->part[4]->y; \
        s->part[7]->y = s->part[4]->y; \
        break;                         \
    }

void equipment_panel_tick(Screen *s)
{
    unsigned int o;
    unsigned int t;
    EquipPart *part;
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 32 words */

    switch (s->phase) {
    case 0:
        s->phase++;
        s->active = 1;
        s->depth = 31;
        s->kind = 33;
        ui_object_apply_perspective_scale(s);
        model_bank_bind_single_part(s->part[0], 1, 12, common_model_bank);
        REFRESH_SLOTS();
        model_bank_bind_single_part(s->part[6], 2, 12, common_model_bank);
        model_bank_bind_single_part(s->part[7], 3, 12, common_model_bank);
        PLACE_CURSOR();
        for (o = 0; o < 40; o += 4) {
            part = *(EquipPart **)((char *)s->part + o);
            if (0U)
                t = o;
            part->x -= 300.0f;
            part->speed = 18.75f;
        }
        s->part[1]->visible = 0;
        s->part[2]->visible = 0;
        s->part[3]->visible = 0;
        s->part[4]->visible = 0;
        break;
    case 1:
        for (o = 0; o < 40; o += 4) {
            part = *(EquipPart **)((char *)s->part + o);
            if (0U)
                t = o;
            part->x += part->speed;
        }
        if (++s->timer >= 16) {
            s->phase++;
            s->timer = 0;
        }
        break;
    case 2:
        s->part[1]->visible = 1;
        s->part[2]->visible = 1;
        s->part[3]->visible = 1;
        s->part[4]->visible = 1;
        REFRESH_SLOTS();
        PLACE_CURSOR();
        break;
    case 10:
        s->phase++;
        s->part[1]->visible = 0;
        s->part[2]->visible = 0;
        s->part[3]->visible = 0;
        s->part[4]->visible = 0;
        s->timer = 0;
        for (o = 0; o < 40; o += 4) {
            part = *(EquipPart **)((char *)s->part + o);
            part->speed = -18.75f;
            if (0U)
                t = o;
        }
        break;
    case 11:
        for (o = 0; o < 40; o += 4) {
            part = *(EquipPart **)((char *)s->part + o);
            if (0U)
                t = o;
            part->x += part->speed;
        }
        if (++s->timer >= 16)
            object_destroy_and_unlink(s);
        break;
    case 99:
        s->phase = 10;
        if (0U)
            s->accept = 0;
        break;
    }
}

void *equipment_spawn_panel(void)
{
    Screen *s;

    if ((s = object_create_with_initializer(8, 2, 10)) != 0) {
        s->slot = -1;
        s->update = equipment_panel_tick;
        return s;
    }
    return 0;
}

void equipment_confirm_popup_tick(Screen *s)
{

    switch (s->phase) {
    case 0:
        s->phase++;
        s->active = 1;
        s->depth = 1567;
        s->kind = 33;
        ui_object_apply_perspective_scale(s);
        model_bank_bind_single_part(s->part[1], 6, 12, common_model_bank);
        model_bank_bind_single_part(s->part[2], 7, 12, common_model_bank);
        model_bank_bind_single_part(s->part[3], 8, 12, common_model_bank);
        model_bank_bind_single_part(s->part[4], 9, 12, common_model_bank);
        model_bank_bind_single_part(s->part[5], 11, 12, common_model_bank);
        model_bank_bind_single_part(s->part[6], 12, 12, common_model_bank);
        s->part[1]->visible = 0;
        s->part[2]->visible = 0;
        s->part[3]->visible = 0;
        s->part[4]->visible = 0;
        s->part[5]->y = s->part[1 + s->choice]->y;
        s->part[6]->y = s->part[1 + s->choice]->y;
        if (s->accept)
            s->part[5]->visible = 0;
        else
            s->part[6]->visible = 0;
    case 1:
        if (s->timer <= 2) {
            interp_float4_linear(s->pose, POPUP_POSES + 16, POPUP_POSES, s->timer, 2, 0);
            s->timer++;
        } else {
            s->phase++;
            s->timer = 0;
            break;
        }
        break;
    case 2:
        if (s->timer <= 8) {
            interp_float4_linear(s->pose, POPUP_POSES, POPUP_POSES + 16, s->timer, 8, 0);
            s->timer++;
        } else {
            s->phase = 99;
        }
        break;
    case 99:
        object_destroy_and_unlink(s);
        break;
    }
}
