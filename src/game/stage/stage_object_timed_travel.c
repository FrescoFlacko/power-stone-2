/* @unit 0c0d843c-0c0d859c @fill 00 -extra=a=400 */
typedef struct Obj {
    char pad0[2];
    signed char variant;
    char pad3[17];
    signed char state;
    char pad21[7];
    short timer;
    char pad1e[10];
    float x, y, z;
    char pad34[116];
    signed char flag;
    char pada9[129];
    short angle;
} Obj;
void object_destroy_and_unlink(int);
void actor_select_stage_animation(int, int);

extern signed char stage_area;
extern signed char stage_control_subphase;
void stage_object_timed_travel(int o)
{
    Obj *p = (Obj *)o;

    if (stage_area == 2) {
        object_destroy_and_unlink((int)p);
        return;
    }
    switch (p->state) {
    case 0:
        actor_select_stage_animation((int)p, 1);
        p->flag = 0;
        p->x = p->y = p->z = 0;
        p->x -= 1400.0f;
        p->x -= 2000.0f;
        if (p->variant)
            p->y += 600.0f;
        p->state++;
        break;
    case 1:
        if (stage_control_subphase == 3) {
            p->timer = 1800;
            p->state++;
        }
        break;
    case 2:
        if (--p->timer == 0) {
            p->angle = -1;
            p->timer = 1200;
            p->state++;
        }
        break;
    case 3:
        p->x += 2.2f;
        if (p->timer % 20 == 0)
            actor_select_stage_animation((int)p, 1);
        if (--p->timer == 0) {
            p->timer = 20;
            p->state++;
        }
        break;
    case 4:
        if (p->timer % 20 == 0)
            actor_select_stage_animation((int)p, 1);
        if (--p->timer == 0) {
            p->timer = 20;
            p->state = 4;
        }
        break;
    }
}
