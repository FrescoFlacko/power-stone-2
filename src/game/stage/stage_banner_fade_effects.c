/* @unit 0c0f7a38-0c0f7b60 @fill 00 -extra=a=400 */

typedef struct {
    char pad0[0x18];
    float scale_x;
    float scale_y;
    float scale_z;
} Part;

typedef struct Object Object;
struct Object {
    char pad0;
    signed char state;
    signed char fading_out;
    char pad03;
    void (*update)(Object *);
    char pad08[0xc];
    signed char started;
    char pad15[7];
    short steps;
    char pad1e[0x8a];
    unsigned char visible;
    unsigned char opacity;
    char padaa[2];
    unsigned short timer;
    char padae[0x16];
    Part *parts[2];
};

extern const int stage_banner_part_ids[];
extern int common_model_bank;
extern void stage_round_gate_banner_tick(Object *object);
extern Object *object_create_with_initializer(int kind, int index, int part_count);
extern int model_bank_bind_single_part(Part *part, int flags, int model, int context);
extern void object_destroy_and_unlink(Object *object);

void stage_round_gate_banner_spawn(void)
{
    Object *object;
    int index;
    if ((object = object_create_with_initializer(5, 0, 2)) == 0)
        return;
    for (index = 0; (unsigned int)index < 2; ++index)
        model_bank_bind_single_part(object->parts[index], 0, stage_banner_part_ids[index],
                                    common_model_bank);
    object->visible = 1;
    object->timer = 15;
    object->opacity = 128;
    object->state = -1;
    object->update = stage_round_gate_banner_tick;
}

void stage_banner_scale_fade_tick(Object *object)
{
    Part *part = object->parts[0];

    switch (object->started) {
    case 0:
        ++object->started;
        if (object->fading_out != 0) {
            part->scale_x = part->scale_y = part->scale_z = 1.0f;
        } else {
            part->scale_x = part->scale_y = part->scale_z = 0.0f;
        }
        break;
    }

    if (object->fading_out != 0) {
        part->scale_z -= 1.0f / (float)object->steps;
        if (!(part->scale_z > 0.0f))
            object_destroy_and_unlink(object);
        else
            part->scale_x = part->scale_y = part->scale_z;
    } else {
        part->scale_z += 1.0f / (float)object->steps;
        if (!(part->scale_z < 1.0f))
            object_destroy_and_unlink(object);
        else
            part->scale_x = part->scale_y = part->scale_z;
    }
}
