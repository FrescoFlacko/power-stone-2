/* @unit 0c04cc64-0c04cca0 @fill EE */
typedef struct Object Object;
struct Object {
    char reserved0;
    signed char player;
    char reserved2[2];
    void (*update)(Object *);
    char reserved8[0xa8 - 8];
    unsigned char enabled;
    unsigned char flags;
    char reserved_aa[2];
    unsigned short lifetime;
};
extern Object *object_create_with_initializer(int, int, void (*)(Object *));
extern void stage_ground_effect_ramp_tick(Object *);

void stage_spawn_timed_event_controller(void)
{
    Object *object;
    if ((object = object_create_with_initializer(5, 0, 0)) != 0) {
        object->enabled = 1;
        object->lifetime = 15;
        object->flags = 128;
        object->player = -1;
        object->update = stage_ground_effect_ramp_tick;
    }
}
