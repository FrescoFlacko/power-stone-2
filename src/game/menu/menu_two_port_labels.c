/* @unit 0c048260-0c04846c @fill 00 -extra=a=400 */

typedef struct {
    signed char visible;
    char pad01[5];
    short limit;
    char pad08[100];
    float x;
    float y;
    float z;
} LabelPart;

typedef struct {
    char pad00;
    signed char owner;
    char pad02[2];
    void (*tick)(char *);
    char pad08[32];
    float x;
    float y;
    float z;
    char pad34[12];
    float scale_x;
    float scale_y;
    float scale_z;
    char pad4c[93];
    signed char layer;
    char padaa[2];
    short limit;
    char padae[22];
    LabelPart *parts[8];
} LabelTask;

extern int common_model_bank;
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_single_part(LabelPart *, int, int, int);
extern void menu_blink_two_port_labels(char *obj);

void menu_create_two_port_labels(void)
{
    LabelTask *obj;
    LabelPart *part;
    register float left_x;
    float row_height;
    model_bank_get_part_count(6, common_model_bank);
    if ((obj = object_create_with_initializer(8, 0, 8)) == 0)
        return;
    obj->tick = menu_blink_two_port_labels;
    obj->owner = -1;
    obj->x /= 320.0f;
    obj->y /= 320.0f;
    obj->z = -2.0f;
    obj->scale_x = obj->scale_y = 0.003125f;
    obj->scale_z = 1.5625e-9f;
    obj->limit = 31;
    obj->layer = 33;

    part = obj->parts[0];
    model_bank_bind_single_part(part, 0, 65, common_model_bank);
    part->visible = 1;
    part->limit = 31;
    part->x = (left_x = -230.0f);
    part->y = -185.0f;
    part->z = -30000.0f;

    part = obj->parts[1];
    model_bank_bind_single_part(part, 0, 65, common_model_bank);
    part->visible = 1;
    part->limit = 31;
    part->x = 230.0f;
    part->y = -185.0f;
    part->z = -30000.0f;

    part = obj->parts[2];
    model_bank_bind_single_part(part, 0, 66, common_model_bank);
    part->visible = 1;
    part->limit = 31;
    part->x = left_x;
    part->y = (row_height = -170.0f);
    part->z = -20000.0f;

    part = obj->parts[3];
    model_bank_bind_single_part(part, 0, 66, common_model_bank);
    part->visible = 1;
    part->limit = 31;
    part->x = 230.0f;
    part->y = row_height;
    part->z = -20000.0f;

    part = obj->parts[4];
    model_bank_bind_single_part(part, 0, 68, common_model_bank);
    part->visible = 1;
    part->limit = 31;
    part->x = left_x;
    part->y = (row_height = -160.0f);
    part->z = -10000.0f;

    part = obj->parts[5];
    model_bank_bind_single_part(part, 0, 69, common_model_bank);
    part->visible = 1;
    part->limit = 31;
    part->x = 230.0f;
    part->y = row_height;
    part->z = -10000.0f;

    part = obj->parts[6];
    model_bank_bind_single_part(part, 0, 40, common_model_bank);
    part->visible = 0;
    part->limit = 31;
    part->x = left_x;
    part->y = -210.0f;

    part = obj->parts[7];
    model_bank_bind_single_part(part, 0, 40, common_model_bank);
    part->visible = 0;
    part->limit = 31;
    part->x = 230.0f;
    part->y = -210.0f;
}
