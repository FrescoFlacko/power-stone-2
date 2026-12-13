/* @unit 0c0eac58-0c0ead30 @fill 00 @poolalign 4 -extra=a=400 */
typedef struct Actor {
    char pad0[2];
    signed char type;
    char pad3[17];
    signed char phase;
    char pad15[6];
    signed char index;
    short timer;
    char pad1e[22];
    int angle;
    char pad38[108];
    char *point;
    signed char visible;
    char pada9[3];
    short flags;
    char padae[124];
    short rot_x, rot_y, rot_z;
    char pad130[6];
    signed char state;
} Actor;
typedef struct {
    char prefix[100];
    char point[1];
} Anchor;
extern Anchor *stage_anchor_objects[];
extern signed char stage_control_subphase;
void actor_select_stage_animation(Actor *, int);
void object_destroy_and_unlink(Actor *);
void stage_rotating_anchor_tick(Actor *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        p->visible = 1;
        p->flags = 3;
        if (0 <= p->index)
            p->point = stage_anchor_objects[p->index]->point;
        if (p->type) {
            actor_select_stage_animation(p, 1);
            p->rot_x = -17;
            p->rot_z = p->rot_z & (short)0xf3ff;
        }
        /* fall through */
    case 1:
        if (++p->timer >= 60) {
            p->timer = 0;
            p->state = 0;
        }
        p->angle += p->type ? -256 : 256;
        if (stage_control_subphase >= 8 && stage_control_subphase <= 14)
            p->phase++;
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
