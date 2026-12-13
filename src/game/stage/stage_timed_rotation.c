/* @unit 0c0d5f44-0c0d60a8 @fill 00 -extra=a=400 */
typedef struct {
    char pad0[6];
    short axis;
    char pad8[112];
    int x, y, z;
} Model;

typedef struct Obj {
    char pad0[2];
    signed char variant;
    char pad3[17];
    signed char state;
    signed char phase;
    char pad22[6];
    short timer;
    char pad30[138];
    signed char flag;
    char pad169[23];
    int count;
    Model *child[4];
} Obj;

typedef struct {
    char pad[1053];
    signed char trigger;
} Controller;
extern unsigned int stage_timed_rotation_controllers[];
void actor_build_axis_flags(int, int);
void audio_send_indexed_command_pair(int, int);

void stage_timed_rotation_tick(Obj *o)
{
    struct {
        unsigned int address;
    } controller;
    short zero = 0;
    int i;
    int enable = 1;

    controller.address = stage_timed_rotation_controllers[0];
    switch (o->state) {
    case 0:
        o->state++;
        o->phase = zero;
        o->flag = enable;
        actor_build_axis_flags((int)o + 172, (int)o + 52);
        {
            int rest_angle;
            i = zero;
            rest_angle = 5;
            while (i < o->count) {
                if (i != zero) {
                    actor_build_axis_flags((int)&o->child[i]->axis, (int)&o->child[i]->x);
                } else {
                    o->child[i]->axis = rest_angle;
                }
                ++i;
            }
        }
        /* fall through */
    case 1:
        switch (o->phase) {
        case 0:
            if (((Controller *)controller.address)->trigger != 1)
                return;
            o->timer = 60;
            if (o->variant == 0)
                audio_send_indexed_command_pair(83, (int)o + 40);
            goto advance;
        case 1: {
            int delta = 273;
            if (o->variant == 0)
                goto turn_0;
            delta = -273;
        turn_0:
            o->child[0]->y += delta;
        }
            if (--o->timer > 0)
                return;
        advance:
            o->phase++;
            return;
        case 2:
            if (((Controller *)controller.address)->trigger == 1)
                return;
            o->phase++;
            o->timer = 90;
            break;
        case 3: {
            int delta = -182;
            if (o->variant == 0)
                goto turn_1;
            delta = 182;
        turn_1:
            o->child[0]->y += delta;
        }
            if (--o->timer <= 0)
                o->phase = zero;
            break;
        }
        break;
    }
}
