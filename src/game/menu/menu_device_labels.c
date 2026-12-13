/* @unit 0c047e10-0c048260 @fill 00 -extra=a=400 */
#include "ps2_types.h"
#include "ps2_math.h"
/* Four-port device labels and the alternating refresh of a two-port label. */
typedef struct {
    signed char visible;
    char pad01[5];
    short mask;
    char pad08[100];
    Vec3 position;
} Label;
typedef struct Display Display;
struct Display {
    signed char active, player;
    short pad02;
    void (*update)(char *);
    char pad08[12];
    signed char state;
    char pad15[7];
    short timer, blink;
    char pad20[8];
    Vec3 position;
    char pad34[12];
    Vec3 scale;
    char pad4c[92];
    signed char visible, layer;
    char padaa[2];
    short mask;
    char padae[22];
    Label *parts[14];
};
#define U(p, o) (*(u8 *)((char *)(p) + (o)))
#define W(p, o) (*(u32 *)((char *)(p) + (o)))
extern u8 vmu_slot_state[4];
extern u8 game_country_code;
/* The two dead `if (0U) part->mask = 31;` stores emit no code; they weight the
   shared #31 constant so it keeps R13 over the common_model_bank address. */
extern int common_model_bank;
#define RESOURCE common_model_bank
#define PORTS vmu_slot_state
#define LABEL_MODE game_country_code
extern void object_destroy_and_unlink(char *);
extern Display *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_single_part(Label *, int, int, int);

/* manual: reconstructs the four blinking labels, including the mode-dependent resource index. */
void menu_blink_four_port_labels(char *obj);

/* manual: lays out all fourteen components of the four-device label display. */
void menu_create_four_port_labels(void)
{
    Display *obj;
    Label *part;
    float second_row_y;
    model_bank_get_part_count(6, RESOURCE);
    if ((obj = object_create_with_initializer(8, 0, 14)) == 0)
        return;
    obj->update = menu_blink_four_port_labels;
    obj->player = -1;
    obj->position.x /= 320.0f;
    obj->position.y /= 320.0f;
    obj->position.z = -2.0f;
    obj->scale.x = obj->scale.y = 0.003125f;
    obj->scale.z = 1.5625e-9f;
    obj->mask = 31;
    obj->layer = 33;
    part = obj->parts[0];
    model_bank_bind_single_part(part, 0, 65, RESOURCE);
    part->visible = 1;
    part->mask = 31;
    part->position.x = -230.0f;
    part->position.y = -185.0f;
    part->position.z = -30000.0f;
    if (0U)
        part->mask = 31;

    part = obj->parts[1];
    model_bank_bind_single_part(part, 0, 65, RESOURCE);
    part->visible = 1;
    part->mask = 31;
    part->position.x = 230.0f;
    part->position.y = -185.0f;
    part->position.z = -30000.0f;
    if (0U)
        part->mask = 31;

    part = obj->parts[2];
    model_bank_bind_single_part(part, 0, 66, RESOURCE);
    part->visible = 1;
    part->mask = 31;
    part->position.x = -230.0f;
    part->position.y = -170.0f;
    part->position.z = -20000.0f;

    part = obj->parts[3];
    model_bank_bind_single_part(part, 0, 67, RESOURCE);
    part->visible = 1;
    part->mask = 31;
    part->position.x = -230.0f;
    part->position.y = (second_row_y = -200.0f);
    part->position.z = -20000.0f;

    part = obj->parts[4];
    model_bank_bind_single_part(part, 0, 66, RESOURCE);
    part->visible = 1;
    part->mask = 31;
    part->position.x = 230.0f;
    part->position.y = -170.0f;
    part->position.z = -20000.0f;

    part = obj->parts[5];
    model_bank_bind_single_part(part, 0, 67, RESOURCE);
    part->visible = 1;
    part->mask = 31;
    part->position.x = 230.0f;
    part->position.y = second_row_y;
    part->position.z = -20000.0f;

    part = obj->parts[6];
    model_bank_bind_single_part(part, 0, 68, RESOURCE);
    part->visible = 1;
    part->mask = 31;
    part->position.x = -230.0f;
    part->position.y = -160.0f;
    part->position.z = -10000.0f;

    part = obj->parts[7];
    model_bank_bind_single_part(part, 0, 69, RESOURCE);
    part->visible = 1;
    part->mask = 31;
    part->position.x = -230.0f;
    part->position.y = -210.0f;
    part->position.z = -10000.0f;

    part = obj->parts[8];
    model_bank_bind_single_part(part, 0, 70, RESOURCE);
    part->visible = 1;
    part->mask = 31;
    part->position.x = 230.0f;
    part->position.y = -160.0f;
    part->position.z = -10000.0f;

    part = obj->parts[9];
    model_bank_bind_single_part(part, 0, 71, RESOURCE);
    part->visible = 1;
    part->mask = 31;
    part->position.x = 230.0f;
    part->position.y = -210.0f;
    part->position.z = -10000.0f;

    part = obj->parts[10];
    model_bank_bind_single_part(part, 0, 40, RESOURCE);
    part->visible = 0;
    part->mask = 31;
    part->position.x = -230.0f;
    part->position.y = -160.0f;

    part = obj->parts[11];
    model_bank_bind_single_part(part, 0, 40, RESOURCE);
    part->visible = 0;
    part->mask = 31;
    part->position.x = -230.0f;
    part->position.y = -210.0f;

    part = obj->parts[12];
    model_bank_bind_single_part(part, 0, 40, RESOURCE);
    part->visible = 0;
    part->mask = 31;
    part->position.x = 230.0f;
    part->position.y = -160.0f;

    part = obj->parts[13];
    model_bank_bind_single_part(part, 0, 40, RESOURCE);
    part->visible = 0;
    part->mask = 31;
    part->position.x = 230.0f;
    part->position.y = -210.0f;
}

/* manual: follows the two-label timer and its hide/refresh phases. */
void menu_blink_two_port_labels(Display *obj)
{
    Label *part;
    int index;
    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->timer = 30;
        obj->blink = 0;
        ++obj->state;
        /* fall through */
    case 1:
        if (--obj->timer)
            return;
        obj->timer = 30;
        switch (obj->blink) {
        case 0:
            obj->blink = 1;
            part = obj->parts[6];
            part->visible = 0;
            part = obj->parts[7];
            part->visible = 0;
            return;
        case 1:
            obj->blink = 0;
            switch (LABEL_MODE) {
            case 0:
                index = U(PORTS, 0) + 40;
                break;
            case 1:
                index = U(PORTS, 0) + 45;
                break;
            default:
                index = U(PORTS, 0) + 50;
                break;
            }
            part = obj->parts[6];
            model_bank_bind_single_part(part, 0, index, RESOURCE);
            part->visible = 1;
            part->mask = 31;
            part->position.x = -230.0f;
            part->position.y = -210.0f;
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
            part = obj->parts[7];
            model_bank_bind_single_part(part, 0, index, RESOURCE);
            part->visible = 1;
            part->mask = 31;
            part->position.x = 230.0f;
            part->position.y = -210.0f;
            break;
        }
        break;
    default:
        object_destroy_and_unlink((char *)obj);
        break;
    }
}
