/* @unit 0c047a18-0c047e10 @fill 00 -extra=a=400 */
#include "ps2_types.h"
#include "ps2_math.h"
#include "ps2_render.h"
/* Menu objects and their child sprite layouts. */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define U(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define S(p, o) (*(short *)((char *)(p) + (o)))
#define W(p, o) (*(unsigned int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
extern int common_model_bank;
#define BANK common_model_bank
typedef ModelPart MenuSprite;
typedef struct {
    signed char active, owner;
    char pad2[2];
    void (*callback)(char *);
    char pad8[12];
    signed char phase;
    char pad21[7];
    short timer, blink;
    char pad32[8];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[92];
    signed char visible, priority;
    char pad170[2];
    short flags;
    char pad174[22];
    MenuSprite *parts[16];
} MenuLabels;
extern int model_bank_bind_single_part(MenuSprite *, int, int, unsigned int);
extern void object_destroy_and_unlink(char *);
extern void model_bank_get_part_count(int, unsigned int);
extern MenuLabels *object_create_with_initializer(int, int, int);

/* manual: follows the timer and alternating visibility, including the mode-dependent sprite. */
void vmu_slot_tick_prompt_icon(char *p);

/* manual: reconstructs the three-way mode selection in the blinking label handler. */
void menu_tick_lower_status_label(char *p);

/* manual: restores both blinking selection markers from the separate selection bytes. */
void menu_tick_port_status_labels(char *p);

/* manual: follows the sibling two-marker handler, using the second selection byte. */
void menu_tick_second_port_icons(char *p);

/* manual: reconstructs the eight-child menu allocation and its explicit sprite layout. */
void menu_spawn_port_status_panel(void);

/* manual: reconstructs the six-child variant and preserves each child's depth and visibility. */
void menu_spawn_port_status_icons(void)
{
    MenuLabels *p;
    MenuSprite *q;
    model_bank_get_part_count(6, BANK);
    if ((p = object_create_with_initializer(8, 0, 6)) == 0)
        return;
    p->callback = menu_tick_second_port_icons;
    p->owner = -1;
    p->position.x /= 320.0f;
    p->position.y = p->position.y / 320.0f;
    p->position.z = -2.0f;
    p->scale.x = p->scale.y = 0.003125f;
    p->scale.z = 1.5625e-9f;
    p->flags = 31;
    p->priority = 33;
    q = p->parts[0];
    model_bank_bind_single_part(q, 0, 39, BANK);
    q->active = 1;
    q->flags = 31;
    q->position.x = -220.0f;
    q->position.y = -180.0f;
    q->position.z = -30000.0f;
    q = p->parts[1];
    model_bank_bind_single_part(q, 0, 39, BANK);
    q->active = 1;
    q->flags = 31;
    q->position.x = 220.0f;
    q->position.y = -180.0f;
    q->position.z = -30000.0f;
    q = p->parts[2];
    model_bank_bind_single_part(q, 0, 68, BANK);
    q->active = 1;
    q->flags = 31;
    q->position.x = -255.0f;
    q->position.y = -215.0f;
    q->position.z = -20000.0f;
    q = p->parts[3];
    model_bank_bind_single_part(q, 0, 69, BANK);
    q->active = 1;
    q->flags = 31;
    q->position.x = 255.0f;
    q->position.y = -215.0f;
    q->position.z = -20000.0f;
    q = p->parts[4];
    model_bank_bind_single_part(q, 0, 40, BANK);
    q->active = 0;
    q->flags = 31;
    q->position.x = -220.0f;
    q->position.y = -180.0f;
    if (0U)
        q->active = 1;
    q = p->parts[5];
    model_bank_bind_single_part(q, 0, 40, BANK);
    q->active = 0;
    q->flags = 31;
    q->position.x = 220.0f;
    q->position.y = -180.0f;
}

extern int vmu_net_slot_mask(void);
extern int vmu_backup_device_switch_step(int);
extern void vmu_player_prefs_load_defaults(int);
extern void vmu_slot_refresh_readiness(void);
extern void vmu_slot_apply_presence_mask(void);

/* manual: preserves the staged device probes, retries and different stage advancement counts. */
void vmu_slot_probe_dual_device_step(void);

extern void item_rank_bonus_box_spawn(void);

/* manual: reconstructs selection completion, timeout arbitration and four-player result propagation. */
void round_stage_select_wait_tick(void);

/* from src/game_c047b98.c */
#define RESOURCE common_model_bank
extern unsigned char vmu_slot_state[4];
extern unsigned char game_country_code;
#define LABEL_MODE ((unsigned char)game_country_code)
extern int model_bank_bind_part_origin(char *, int, int, int);
extern unsigned int strlen(const char *);
extern void ranking_tick_symbol_reveal(char *);
extern void result_screen_symbol_reveal_tick(char *);
void menu_blink_four_port_labels(MenuLabels *labels)
{
    MenuSprite *part;
    int index;
    unsigned char *ports;
    switch (labels->phase) {
    case 0:
        labels->visible = 1;
        labels->timer = 30;
        labels->blink = 0;
        ++labels->phase;
        /* fall through */
    case 1:
        if (--labels->timer != 0)
            return;
        labels->timer = 30;
        switch (labels->blink) {
        case 0:
            labels->blink = 1;
            part = labels->parts[10];
            part->active = 0;
            part = labels->parts[11];
            part->active = 0;
            part = labels->parts[12];
            part->active = 0;
            part = labels->parts[13];
            part->active = 0;
            return;
        case 1:
            labels->blink = 0;

            switch (LABEL_MODE) {
            case 0:
                index = vmu_slot_state[0] + 40;
                break;
            case 1:
                index = vmu_slot_state[0] + 45;
                break;
            default:
                index = vmu_slot_state[0] + 50;
                break;
            }
            part = labels->parts[10];
            model_bank_bind_single_part(part, 0, index, RESOURCE);
            part->active = 1;
            part->flags = 31;
            part->position.x = -230.0f;
            part->position.y = -160.0f;
            switch (LABEL_MODE) {
            case 0:
                index = vmu_slot_state[1] + 40;
                break;
            case 1:
                index = vmu_slot_state[1] + 45;
                break;
            default:
                index = vmu_slot_state[1] + 50;
                break;
            }
            part = labels->parts[11];
            model_bank_bind_single_part(part, 0, index, RESOURCE);
            part->active = 1;
            part->flags = 31;
            part->position.x = -230.0f;
            part->position.y = -210.0f;
            while (0U)
                part->active = 1;
            if (0U)
                part->position.y = -210.0f;
            switch (LABEL_MODE) {
            case 0:
                index = vmu_slot_state[2] + 40;
                break;
            case 1:
                index = vmu_slot_state[2] + 45;
                break;
            default:
                index = vmu_slot_state[2] + 50;
                break;
            }
            part = labels->parts[12];
            model_bank_bind_single_part(part, 0, index, RESOURCE);
            part->active = 1;
            part->flags = 31;
            part->position.x = 230.0f;
            part->position.y = -160.0f;
            switch (LABEL_MODE) {
            case 0:
                index = vmu_slot_state[3] + 40;
                break;
            case 1:
                index = vmu_slot_state[3] + 45;
                break;
            default:
                index = vmu_slot_state[3] + 50;
                break;
            }
            part = labels->parts[13];
            model_bank_bind_single_part(part, 0, index, RESOURCE);
            part->active = 1;
            part->flags = 31;
            part->position.x = 230.0f;
            part->position.y = -210.0f;
            break;
        }
        break;
    default:
        object_destroy_and_unlink((char *)labels);
    }
}
void menu_create_four_port_labels(void);
void menu_blink_two_port_labels(char *obj);
void menu_create_two_port_labels(void);
void ranking_spawn_score_symbols(int unused, int position, int count);
void ranking_tick_text_depth(char *obj);
void result_screen_text_line_spawn(int unused, char *desc);
void result_screen_symbol_sprite_spawn(int unused, int position, int symbol);
