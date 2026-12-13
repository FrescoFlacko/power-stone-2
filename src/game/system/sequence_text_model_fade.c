/* @unit 0c0f81a8-0c0f8298 @fill 00 */
typedef struct Object {
    char unk00;
    signed char lifetime;
    char pad02[2];
    void (*tick)(struct Object *);
    char pad08[12];
    signed char initialized;
    signed char phase;
    char pad16[6];
    short duration;
    char pad1e[138];
    char visible;
    unsigned char render_flags;
    char padaa[2];
    short render_mode;
    char padae[2];
    float opacity;
} Object;

extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void object_destroy_and_unlink(Object *);
extern int common_model_bank;

void sequence_tick_text_model_fade(Object *object)
{
    float step;

    switch (object->initialized) {
    case 0:
        object->initialized++;
        object->opacity = 0.0f;
        break;
    }
    step = 1.0f / 30.0f;
    switch (object->phase) {
    case 0:
        object->opacity += step;
        if (!(1.0f > object->opacity)) {
            object->opacity = 1.0f;
            object->phase++;
        }
        break;
    case 1:
        if (--object->duration <= 0)
            object->phase++;
        break;
    case 2:
        object->opacity -= step;
        if (!(object->opacity > 0.0f))
            object_destroy_and_unlink(object);
        break;
    }
}

void sequence_spawn_text_model(int model, int duration)
{
    Object *object;

    if ((object = object_create_with_initializer(
             5, 0, model_bank_get_part_count(model, common_model_bank))) != 0) {
        model_bank_bind_object_parts(object, model, common_model_bank);
        object->visible = 1;
        object->render_mode = 0x40f;
        object->render_flags = 0x80;
        object->lifetime = -1;
        object->tick = sequence_tick_text_model_fade;
        object->duration = duration;
    }
}
