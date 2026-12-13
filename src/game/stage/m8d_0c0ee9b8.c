/* @unit 0c0ee9b8-0c0eea6c @fill 00 */
typedef struct {
    int v[3];
} Vector;
typedef struct Actor Actor;
struct Actor {
    signed char active, player, type, variant;
    char pad4[12];
    Actor *owner;
    signed char phase, subphase;
    char pad16[5];
    signed char owner_index;
    char pad1c[12];
    Vector position;
    char pad34[0xa8 - 0x34];
    signed char visible;
    char pada9[3];
    short transform;
    char padae[0xc4 - 0xae];
    Actor *children[2];
};
int object_destroy_and_unlink(Actor *);
int smoke_puff_spawn_rgb_scaled_accel(Vector *, float, float, float, float, float);
extern Actor *stage_anchor_objects[];
int stage_prop_swap_model_on_owner(Actor *actor, int a5, int a6, int a7)
{
    switch (actor->phase) {
    case 0:
        actor->phase++;
        actor->visible = 1;
        actor->transform = 1;
        if (actor->owner_index >= 0)
            actor->owner = stage_anchor_objects[actor->owner_index];
        actor->children[0]->active = 1;
        actor->children[1]->active = 0;
    case 1:
        switch (actor->subphase) {
        case 0:
            if (actor->owner->subphase >= 3) {
                actor->subphase++;
                actor->children[0]->active = 0;
                actor->children[1]->active = 1;
                return smoke_puff_spawn_rgb_scaled_accel(&actor->position, 1.0f, 1.0f, 1.0f, 30.0f,
                                                         20.0f);
            }
            break;
        }
        break;
    default:
        return object_destroy_and_unlink(actor);
    }
}
