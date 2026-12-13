/* @unit 0c0ee8d4-0c0ee9b8 @fill 00 -extra=a=400 */
extern void object_destroy_and_unlink(char *);
typedef struct {
    signed char pad0[2];
    signed char kind;
    char pad3[17];
    unsigned char state;
    char pad21[9];
    short direction;
    char pad32[28];
    int position;
    char pad64[104];
    signed char active;
    char pad169[3];
    short mode;
} Sweep;
void stage_angle_oscillator_tick(register Sweep *e)
{
    switch ((signed char)e->state) {
    case 0:
        e->state++;
        e->active = 1;
        e->mode = 57;
        switch (e->kind) {
        case 0:
            e->direction = 1;
            break;
        case 1:
            e->direction = 1;
            break;
        default:
            e->direction = -1;
            break;
        }
    case 1:
        switch (e->kind) {
        case 0:
            if (e->position < -7281)
                e->direction = 1;
            if (e->position > 7281)
                e->direction = -1;
            e->position += e->direction * 24;
            break;
        case 1:
            if (e->position < -9102)
                e->direction = 1;
            if (e->position > 9102)
                e->direction = -1;
            e->position += e->direction * 16;
            break;
        default:
            if (e->position < -10922)
                e->direction = 1;
            if (e->position > 10922)
                e->direction = -1;
            e->position += e->direction * 32;
            break;
        }
        break;
    default:
        object_destroy_and_unlink((char *)e);
        break;
    }
}
