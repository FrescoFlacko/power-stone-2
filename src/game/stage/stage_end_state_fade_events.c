/* @unit 0c04e8cc-0c04ea10 @fill 00 */
typedef struct {
    char pad0[6];
    short flags;
    char pad8[124];
    float opacity, target_opacity;
} Part;

typedef struct Object {
    char pad0;
    signed char lifetime;
    char pad2[2];
    void (*tick)(struct Object *);
    char pad8[12];
    signed char initialized, phase;
    char pad16[5];
    signed char end_state;
    char pad1c[2];
    short duration;
    char pad20[136];
    char visible;
    unsigned char render_flags;
    char padaa[2];
    short render_mode;
    char padae[2];
    float opacity;
    float x, y, z;
    char padc0[4];
    Part *part;
} Object;

extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void object_destroy_and_unlink(Object *);
extern void stage_event_tick_model_fade(Object *);
extern int common_model_bank;
extern unsigned char scene_state_mode8[];

void stage_spawn_event_fade_model(void)
{
    Object *object;
    if ((object = object_create_with_initializer(5, 0, 1)) != 0) {
        Part *part = object->part;
        model_bank_bind_object_parts(object, 12, common_model_bank);
        part->flags = 0x40f;
        part->opacity = part->target_opacity = 1.0f;
        object->visible = 1;
        object->render_mode = 15;
        object->render_flags = 128;
        object->lifetime = -1;
        object->tick = stage_event_tick_model_fade;
    }
}

void stage_tick_end_state_fade(Object *object)
{
    switch (object->initialized) {
    case 0:
        object->initialized++;
        object->x = object->y = object->z = object->opacity = 0.0f;
        break;
    }
    switch (object->phase) {
    case 0:
        object->opacity += 1.0f / object->duration;
        if (!(1.0f > object->opacity))
            object->opacity = 1.0f;
        if (scene_state_mode8[0] >= object->end_state) {
            object_destroy_and_unlink(object);
            return;
        }
        break;
    }
}

void stage_spawn_end_state_fade(int duration, int end_state)
{
    Object *object;
    model_bank_get_part_count(13, common_model_bank);
    if ((object = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_object_parts(object, 13, common_model_bank);
        object->visible = 1;
        object->render_mode = 0x40f;
        object->render_flags = 128;
        object->lifetime = -1;
        object->tick = stage_tick_end_state_fade;
        object->duration = duration;
        object->end_state = end_state;
    }
}
