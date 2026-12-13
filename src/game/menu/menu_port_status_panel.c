/* @unit 0c047698-0c047a18 @fill 00 -extra=a=400 */
/* Menu objects and their child sprite layouts. */
#define U(p, o) (*(unsigned char *)((char *)(p) + (o)))
extern int common_model_bank;
extern unsigned char game_country_code;
extern unsigned char vmu_slot_state[4];
#define MODE game_country_code
extern int model_bank_bind_single_part(char *, int, int, unsigned int);
extern void object_destroy_and_unlink(char *);
extern void model_bank_get_part_count(int, unsigned int);
extern char *object_create_with_initializer(int, int, int);

/* manual: follows the timer and alternating visibility, including the mode-dependent sprite. */
void vmu_slot_tick_prompt_icon(char *p);

/* manual: reconstructs the three-way mode selection in the blinking label handler. */
void menu_tick_lower_status_label(char *p);

void menu_tick_port_status_labels(char *p);

typedef struct {
    signed char visible;
    char pad1[5];
    short flags;
    char pad8[100];
    float x, y, z;
} MenuPart;

typedef struct {
    char pad0;
    signed char player;
    char pad2[2];
    void (*update)(char *);
    char pad8[12];
    signed char phase;
    char pad21[7];
    short timer, blink;
    char pad32[8];
    float x, y, z;
    char pad52[12];
    float scale_x, scale_y, scale_z;
    char pad76[92];
    signed char visible, stage;
    char pad170[2];
    short flags;
    char pad174[22];
    MenuPart *parts[8];
} MenuObject;

void menu_spawn_port_status_panel(void)
{
    MenuObject *p;
    MenuPart *q;
    model_bank_get_part_count(6, common_model_bank);
    if ((p = (MenuObject *)object_create_with_initializer(8, 0, 8)) == 0)
        return;
    p->update = menu_tick_port_status_labels;
    p->player = -1;
    p->x /= 320.0f;
    p->y /= 320.0f;
    p->z = -2.0f;
    p->scale_x = p->scale_y = 0.003125f;
    p->scale_z = 1.5625e-9f;
    p->flags = 31;
    p->stage = 33;
    q = p->parts[0];
    model_bank_bind_single_part((char *)q, 0, 39, common_model_bank);
    q->visible = 1;
    q->flags = 31;
    q->x = -220.0f;
    q->y = -180.0f;
    q->z = -30000.0f;
    q = p->parts[1];
    model_bank_bind_single_part((char *)q, 0, 39, common_model_bank);
    q->visible = 1;
    q->flags = 31;
    q->x = 220.0f;
    q->y = -180.0f;
    q->z = -30000.0f;
    q = p->parts[2];
    model_bank_bind_single_part((char *)q, 0, 68, common_model_bank);
    q->visible = 1;
    q->flags = 31;
    q->x = -255.0f;
    q->y = -215.0f;
    q->z = -20000.0f;
    q = p->parts[3];
    model_bank_bind_single_part((char *)q, 0, 69, common_model_bank);
    q->visible = 1;
    q->flags = 31;
    q->x = -185.0f;
    q->y = -215.0f;
    q->z = -20000.0f;
    q = p->parts[4];
    model_bank_bind_single_part((char *)q, 0, 70, common_model_bank);
    q->visible = 1;
    q->flags = 31;
    q->x = 185.0f;
    q->y = -215.0f;
    q->z = -10000.0f;
    q = p->parts[5];
    model_bank_bind_single_part((char *)q, 0, 71, common_model_bank);
    q->visible = 1;
    q->flags = 31;
    q->x = 255.0f;
    q->y = -215.0f;
    q->z = -10000.0f;
    q = p->parts[6];
    model_bank_bind_single_part((char *)q, 0, 40, common_model_bank);
    q->visible = 0;
    q->flags = 31;
    q->x = -220.0f;
    q->y = -180.0f;
    q = p->parts[7];
    model_bank_bind_single_part((char *)q, 0, 40, common_model_bank);
    q->visible = 0;
    q->flags = 31;
    q->x = 220.0f;
    q->y = -180.0f;
}

void menu_tick_second_port_icons(MenuObject *p)
{
    MenuPart *q;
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
            q = p->parts[4];
            q->visible = 0;
            q = p->parts[5];
            q->visible = 0;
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
            q = p->parts[4];
            model_bank_bind_single_part((char *)q, 0, resource, common_model_bank);
            q->visible = 1;
            q->flags = 31;
            q->x = -220.0f;
            q->y = -180.0f;
            switch (MODE) {
            case 0:
                resource = vmu_slot_state[1] + 40;
                break;
            case 1:
                resource = vmu_slot_state[1] + 45;
                break;
            default:
                resource = vmu_slot_state[1] + 50;
                break;
            }
            q = p->parts[5];
            model_bank_bind_single_part((char *)q, 0, resource, common_model_bank);
            q->visible = 1;
            q->flags = 31;
            q->x = 220.0f;
            q->y = -180.0f;
            break;
        }
        break;
    default:
        object_destroy_and_unlink((char *)p);
        break;
    }
}
