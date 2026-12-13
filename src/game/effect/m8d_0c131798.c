/* @unit 0c131798-0c13187c @fill 00 */
typedef struct Actor Actor;
struct Actor {
    char pad0[0x10];
    Actor *owner;
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[10];
    float x, y, z;
    int rx, ry, rz;
    char pad40[0x50 - 0x40];
    float velocity;
    char pad54[8];
    float acceleration;
    char pad60[0xa4 - 0x60];
    void *resource;
    signed char visible;
    char pada9[0x3715 - 0xa9];
    signed char action;
};
int object_destroy_and_unlink(Actor *);
void matrix_extract_translation_vec3(void *, void *);
extern unsigned int game_frame_counter;
int effect_attached_model_pop_off_tick(Actor *actor, int a5, int a6, int a7)
{
    switch (actor->phase) {
    case 0:
        if (++actor->timer >= 75) {
            actor->velocity = 1.0f + 1.0f;
            actor->acceleration = -0.25f;
            actor->timer = 30;
            matrix_extract_translation_vec3(actor->resource, &actor->x);
            actor->resource = 0;
            actor->ry = actor->owner->ry;
            actor->rx = 0xc000;
            actor->rz = 0;
            actor->phase++;
            return;
        }
        if (actor->owner->action != 19)
            actor->phase = 2;
        break;
    case 1:
        if (--actor->timer <= 0) {
            actor->phase = 2;
            return;
        }
        actor->visible = game_frame_counter & 1;
        actor->rx -= 182;
        actor->y += actor->velocity;
        actor->velocity += actor->acceleration;
        break;
    default:
        return object_destroy_and_unlink(actor);
    }
}
