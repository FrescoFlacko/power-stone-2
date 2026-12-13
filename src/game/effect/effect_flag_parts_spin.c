/* @unit 0c0d5500-0c0d558c @fill 00 -extra=a=400 */
typedef struct Part {
    char pad[0x80];
    int angle;
} Part;
typedef struct Effect {
    char pad[0x14];
    signed char phase;
    char pad15[0x33 - 0x15];
    char origin[0x79 - 0x33];
    char pad79[0xa8 - 0x79];
    unsigned char visible;
    char pada9[3];
    char vector[0xc0 - 0xac];
    int count;
    Part *parts[2];
} Effect;
extern void actor_build_axis_flags(int, int);

int effect_flag_parts_spin_second(int actor)
{
    Effect *e = (Effect *)actor;
    int i;
    Part *part;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        actor_build_axis_flags((int)e + 0xac, (int)e + 0x34);
        for (i = 0; i < e->count; ++i) {
            if (i != 1) {
                part = e->parts[i];
                actor_build_axis_flags((int)part + 6, (int)part + 0x78);
            }
        }
    case 1:
        e->parts[1]->angle += 0x111;
        return 0x80;
    }
}
