/* @unit 0c0d6f70-0c0d6fcc */
typedef struct Actor {
    char pad0[2];
    signed char kind;
    char pad3[17];
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[138];
    signed char visible;
    char pada9[125];
    signed char mode;
} Actor;
extern signed char stage_area;
void object_destroy_and_unlink(Actor *);

void stage_item_activation_timer_tick(Actor *e)
{
    switch (e->phase) {
    case 0:
        e->visible = 1;
        e->mode = 2;
        e->phase++;
    case 1:
        if (stage_area > 0) {
            e->timer = 900;
            e->phase++;
        }
        break;
    default:
        if (--e->timer == 0)
            object_destroy_and_unlink(e);
    }
}
