/* @unit 0c0472e8-0c047698 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Menu objects and their child sprite layouts. */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define U(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define S(p, o) (*(short *)((char *)(p) + (o)))
#define W(p, o) (*(unsigned int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
extern unsigned char game_country_code;
extern int common_model_bank;
extern unsigned char vmu_slot_state[4];
#define MODE game_country_code
#define BANK common_model_bank
extern int model_bank_bind_single_part(char *, int, int, unsigned int);
extern void object_destroy_and_unlink(char *);
extern void model_bank_get_part_count(int, unsigned int);
extern char *object_create_with_initializer(int, int, int);

typedef ModelPart MenuModel;
typedef struct MenuObject {
    char tag;
    signed char id;
    char pad02[2];
    void (*update)(struct MenuObject *);
    char pad08[12];
    signed char phase;
    char pad21[7];
    short timer;
    short blink;
    char pad32[8];
    Vec3 position;
    char pad34[0x40 - 0x34];
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    unsigned char visible;
    unsigned char kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    MenuModel *models[8];
} MenuObject;


void vmu_slot_tick_prompt_icon(MenuObject *p);
void menu_tick_lower_status_label(MenuObject *p);

void menu_spawn_upper_status_label(void)
{
    MenuObject *created;
    MenuModel *model;

    model_bank_get_part_count(6, BANK);
    if ((created = (MenuObject *)object_create_with_initializer(8, 0, 1)) == 0)
        return;
    created->update = vmu_slot_tick_prompt_icon;
    created->id = -1;
    created->position.x /= 320.0f;
    created->position.y /= 320.0f;
    created->position.z = -2.0f;
    created->scale.x = created->scale.y = 0.003125f;
    created->scale.z = 1.5625e-9f;
    created->flags = 31;
    created->kind = 33;
    model = created->models[0];
    model_bank_bind_single_part((char *)model, 0, 0x74, BANK);
    model->active = 0;
    model->flags = 31;
    model->position.x = -234.0f;
    model->position.y = 192.0f;
}

void menu_tick_lower_status_label(MenuObject *p)
{
    MenuModel *q;
    int resource;
    switch (p->phase) {
    case 0:
        p->visible = 1;
        p->timer = 30;
        p->blink = 0;
        ++p->phase;
    case 1:
        if (--p->timer)
            return;
        p->timer = 30;
        switch (p->blink) {
        case 0:
            p->blink = 1;
            q = p->models[0];
            q->active = 0;
            return;
        case 1:
            p->blink = 0;
            switch (MODE) {
            case 0:
                resource = 40;
                break;
            case 1:
                resource = 45;
                break;
            default:
                resource = 50;
                break;
            }
            q = p->models[0];
            model_bank_bind_single_part((char *)q, 0, resource, BANK);
            q->active = 1;
            q->flags = 31;
            q->position.x = -234.0f;
            q->position.y = -178.0f;
            break;
        }
        break;
    default:
        object_destroy_and_unlink((char *)p);
        break;
    }
}

void menu_spawn_lower_status_label(void)
{
    MenuObject *created;
    MenuModel *model;

    model_bank_get_part_count(6, BANK);
    if ((created = (MenuObject *)object_create_with_initializer(8, 0, 1)) == 0)
        return;
    created->update = menu_tick_lower_status_label;
    created->id = -1;
    created->position.x /= 320.0f;
    created->position.y /= 320.0f;
    created->position.z = -2.0f;
    created->scale.x = created->scale.y = 0.003125f;
    created->scale.z = 1.5625e-9f;
    created->flags = 31;
    created->kind = 33;
    model = created->models[0];
    model_bank_bind_single_part((char *)model, 0, 0x28, BANK);
    model->active = 0;
    model->flags = 31;
    model->position.x = -234.0f;
    model->position.y = -178.0f;
}

void menu_tick_port_status_labels(MenuObject *p)
{
    MenuModel *q;
    int resource;
    switch (p->phase) {
    case 0:
        p->visible = 1;
        p->timer = 30;
        p->blink = 0;
        ++p->phase;
    case 1:
        if (--p->timer)
            return;
        p->timer = 30;
        switch (p->blink) {
        case 0:
            p->blink = 1;
            q = p->models[6];
            q->active = 0;
            q = p->models[7];
            q->active = 0;
            return;
        case 1:
            p->blink = 0;
            switch (MODE) {
            case 0:
                resource = vmu_slot_state[0] + 40;
                break;
            case 1:
                resource = vmu_slot_state[0] + 45;
                break;
            default:
                resource = vmu_slot_state[0] + 50;
                break;
            }
            q = p->models[6];
            model_bank_bind_single_part((char *)q, 0, resource, BANK);
            q->active = 1;
            q->flags = 31;
            q->position.x = -220.0f;
            q->position.y = -180.0f;
            switch (MODE) {
            case 0:
                resource = vmu_slot_state[2] + 40;
                break;
            case 1:
                resource = vmu_slot_state[2] + 45;
                break;
            default:
                resource = vmu_slot_state[2] + 50;
                break;
            }
            q = p->models[7];
            model_bank_bind_single_part((char *)q, 0, resource, BANK);
            q->active = 1;
            q->flags = 31;
            q->position.x = 220.0f;
            q->position.y = -180.0f;
            break;
        }
        break;
    default:
        object_destroy_and_unlink((char *)p);
        break;
    }
}
