/* @unit 0c0eab4c-0c0eac58 @fill 00 -extra=a=400 */
typedef struct {
    char pad[108];
    float height;
} Part;
typedef struct {
    char pad[100];
    char position[1];
} Anchor;
typedef struct Actor {
    char pad0[20];
    signed char phase, subphase;
    char pad16[5];
    signed char index;
    short timer;
    char pad1e[46];
    float baseline;
    char pad50[84];
    char *anchor;
    signed char visible;
    char pada9[3];
    short flags;
    char padae[22];
    Part *part;
    char padc8[100];
    short yaw, pitch;
    char pad130[2];
    signed char hit;
} Actor;
extern Anchor *stage_anchor_objects[];
extern signed char stage_control_subphase;
void audio_send_indexed_command_pair(int, void *);
void object_destroy_and_unlink(Actor *);
void stage_anchor_bob_tick(Actor *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->flags = 1;
        e->visible = 1;
        if (e->index >= 0)
            e->anchor = stage_anchor_objects[e->index]->position;
        e->timer = 0;
        e->baseline = e->part->height;
        e->pitch = 0;
    case 1:
        if (e->timer) {
            e->timer--;
            e->part->height = e->baseline + -24.0f;
        } else
            e->part->height = e->baseline;
        e->yaw = e->timer == 0 ? -17 : 0;
        if (e->hit && e->timer == 0) {
            e->hit = 0;
            e->timer = 30;
            e->subphase ^= 1;
            audio_send_indexed_command_pair(70, (char *)e + 40);
        }
        if (stage_control_subphase >= 8 && stage_control_subphase <= 14)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
